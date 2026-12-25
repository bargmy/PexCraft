/* Local fire updates. Coordinates are absolute so a streaming ring shift
   cannot move an outstanding update to another block. */
typedef struct FireUpdate { int x,y,z,due; } FireUpdate;
static FireUpdate fire_updates[4096];
static int fire_count;
/* One-based indices keep zero-initialized buckets empty. Saved fires are
   rediscovered on fluid scans, so duplicate checks must stay inexpensive. */
static unsigned short fire_heads[4096], fire_next[4096];

static unsigned short *fire_link(int x,int y,int z) {
    unsigned hash=(unsigned)x*73856093u ^ (unsigned)y*19349663u ^ (unsigned)z*83492791u;
    unsigned short *link=&fire_heads[hash%ARRAY_COUNT(fire_heads)];
    while (*link) {
        FireUpdate *u=&fire_updates[*link-1];
        if (u->x==x && u->y==y && u->z==z) break;
        link=&fire_next[*link-1];
    }
    return link;
}

static void fire_unschedule(int i) {
    FireUpdate u=fire_updates[i];
    *fire_link(u.x,u.y,u.z)=fire_next[i];
    if (i==--fire_count) return;
    u=fire_updates[fire_count];
    *fire_link(u.x,u.y,u.z)=(unsigned short)(i+1);
    fire_updates[i]=u;
    fire_next[i]=fire_next[fire_count];
}
static unsigned fire_lcg;

static const int fire_dirs[6][3] = {
    {1,0,0},{-1,0,0},{0,-1,0},{0,1,0},{0,0,-1},{0,0,1}
};
static int passive_current_biome_id_at(int x, int z);

static void fire_reset(void) {
    fire_count = 0;
    memset(fire_heads,0,sizeof(fire_heads));
    fire_lcg=(unsigned)g_world_seed;
    jr_set_seed(&fire_clock,g_world_seed);
}

static void fire_schedule(int x, int y, int z) {
    if (g_mp_connected || fire_count >= (int)ARRAY_COUNT(fire_updates)) return;
    unsigned short *link=fire_link(x,y,z);
    if (*link) return;
    *link=(unsigned short)(fire_count+1);
    fire_next[fire_count]=0;
    fire_updates[fire_count++] = (FireUpdate){x,y,z,g_ingame_ticks+30+jr_next_int_bound(&fire_clock,10)};
}

static int fire_rain_at(int x, int y, int z) {
    if (g_current_dimension!=0 || (local_weather.rain==g_local_downfall ?
            local_weather.rain_strength<=.2 : !g_local_downfall)) return 0;
    world_biomes_init();
    WorldBiome *b = &world_biome_list[g_world_type==0 ? BIOME_PLAINS : passive_current_biome_id_at(x,z)];
    if (b->enableSnow || b->rainfall <= 0) return 0;
    for (int h=y; h<=FLAT_WORLD_Y_MAX; ++h) {
        int id = flat_get_block(x,h,z);
        if ((placement_solid_material(id) && id!=BLOCK_WEB) || block_is_liquid(id)) return 0;
    }
    return 1;
}

static int fire_wet(int x,int y,int z,int origin_z) {
    /* The west exposure check in 1.2.5 keeps the original Z. */
    return fire_rain_at(x,y,z) || fire_rain_at(x-1,y,origin_z) || fire_rain_at(x+1,y,z) ||
           fire_rain_at(x,y,z-1) || fire_rain_at(x,y,z+1);
}

static int fire_encouragement(int x,int y,int z) {
    int best=0;
    for (int i=0; i<6; ++i) {
        const int *d=fire_dirs[i];
        int value=fire_fuel_125(flat_get_block(x+d[0],y+d[1],z+d[2]));
        if (value>best) best=value;
    }
    return best;
}

static void fire_ignite(int x,int y,int z,int age,JavaRandom *r) {
    int child_age=age+jr_next_int_bound(r,5)/4;
    flat_set_block(x,y,z,BLOCK_FIRE);
    flat_set_meta_raw(x,y,z,child_age>15 ? 15 : child_age);
    block_on_placed(x,y,z,BLOCK_FIRE);
}

static void fire_mark_leaves(int x,int y,int z,int radius) {
    for (int u=x-radius; u<=x+radius; ++u)
    for (int v=y-radius; v<=y+radius; ++v)
    for (int w=z-radius; w<=z+radius; ++w) {
        if (flat_get_block(u,v,w)!=BLOCK_LEAVES) continue;
        int meta=flat_get_meta(u,v,w);
        if (!(meta&8)) flat_set_meta_raw(u,v,w,meta|8);
    }
}

/* A leaf survives if connected through at most four face-adjacent
   steps to a log. The bounded search never crosses unloaded terrain. */
static int fire_leaf_connected(int x,int y,int z,int distance) {
    for (int i=0; i<6; ++i) {
        const int *d=fire_dirs[i];
        int u=x+d[0],v=y+d[1],w=z+d[2];
        int id=flat_get_block(u,v,w);
        if (id==BLOCK_LOG || (id==BLOCK_LEAVES && distance>1 && fire_leaf_connected(u,v,w,distance-1))) return 1;
    }
    return 0;
}

static int fire_region_ready(int x,int z,int r) {
    return flat_chunk_generated_at_block(x-r,z-r) && flat_chunk_generated_at_block(x+r,z+r) &&
           flat_chunk_generated_at_block(x+r,z-r) && flat_chunk_generated_at_block(x-r,z+r);
}

/* Lava tests the material's burn flag, which differs from fire spread. */
static int lava_fuel(int id) {
    return furnace_is_wood_material_block(id) || id==BLOCK_LEAVES || id==BLOCK_BED ||
           id==BLOCK_TALL_GRASS || id==BLOCK_DEAD_BUSH || id==BLOCK_WOOL || id==BLOCK_TNT || id==BLOCK_VINE;
}

static void lava_ignite(int x,int y,int z) {
    if (!flat_in_bounds(x,y,z)) return;
    flat_set_block(x,y,z,BLOCK_FIRE);
    block_on_placed(x,y,z,BLOCK_FIRE);
}

static void lava_fire_tick(int x,int y,int z,JavaRandom *r) {
    int steps=jr_next_int_bound(r,3);
    if (!steps) {
        for (int i=0; i<3; ++i) {
            int u=x+jr_next_int_bound(r,3)-1;
            int w=z+jr_next_int_bound(r,3)-1;
            if (!flat_get_block(u,y+1,w) && lava_fuel(flat_get_block(u,y,w))) lava_ignite(u,y+1,w);
        }
        return;
    }
    for (int i=0; i<steps; ++i) {
        x+=jr_next_int_bound(r,3)-1;
        y++;
        z+=jr_next_int_bound(r,3)-1;
        int id=flat_get_block(x,y,z);
        if (id) {
            if (placement_solid_material(id) && id!=BLOCK_WEB) return;
            continue;
        }
        for (int n=0; n<6; ++n) {
            const int *d=fire_dirs[n];
            if (lava_fuel(flat_get_block(x+d[0],y+d[1],z+d[2]))) {
                lava_ignite(x,y,z);
                return;
            }
        }
    }
}

static void fire_tick(int x,int y,int z,JavaRandom *r,int humid,FireUpdate *pending) {
    int base=flat_get_block(x,y-1,z);
    int eternal=base==BLOCK_NETHERRACK || (g_current_dimension==1 && base==BLOCK_BEDROCK);
    if (!fire_supported_125(x,y,z) || (!eternal && fire_wet(x,y,z,z))) {
        flat_set_block(x,y,z,0);
        return;
    }
    int age=flat_get_meta(x,y,z)&15;
    if (age<15) flat_set_meta_raw(x,y,z,age+jr_next_int_bound(r,3)/2);
    int delay=30+jr_next_int_bound(r,10);
    if (pending) pending->due=g_ingame_ticks+delay;
    if (!eternal && !fire_encouragement(x,y,z)) {
        if (age>3 || !block_is_normal_cube_125(base)) flat_set_block(x,y,z,0);
        return;
    }
    if (!eternal && !fire_fuel_125(base) && age==15 && !jr_next_int_bound(r,4)) {
        flat_set_block(x,y,z,0);
        return;
    }
    for (int i=0; i<6; ++i) {
        const int *d=fire_dirs[i];
        int u=x+d[0],v=y+d[1],w=z+d[2];
        int id=flat_get_block(u,v,w);
        int bound=(d[1] ? 250 : 300)-(humid ? 50 : 0);
        if (jr_next_int_bound(r,bound)>=fire_materials[(unsigned char)id].flammability) continue;
        int ignite=jr_next_int_bound(r,age+10)<5 && !fire_rain_at(u,v,w);
        if (id==BLOCK_TNT && !prime_tnt(u,v,w,0)) continue;
        if (ignite) fire_ignite(u,v,w,age,r);
        else flat_set_block(u,v,w,0);
        if (id==BLOCK_LOG || id==BLOCK_LEAVES) fire_mark_leaves(u,v,w,id==BLOCK_LOG ? 4 : 1);
        unsupported_block_neighbor_cleanup(u,v,w);
        redstone_update_near(u,v,w);
    }
    for (int u=x-1; u<=x+1; ++u) for (int w=z-1; w<=z+1; ++w)
    for (int v=y-1; v<=y+4; ++v) {
        if ((u==x && v==y && w==z) || !flat_in_bounds(u,v,w) || flat_get_block(u,v,w)) continue;
        int fuel=fire_encouragement(u,v,w);
        if (!fuel) continue;
        int chance=(fuel+40)/(age+30);
        if (humid) chance/=2;
        int bound=v>y+1 ? 100*(v-y) : 100;
        if (chance && jr_next_int_bound(r,bound)<=chance && !fire_wet(u,v,w,z))
            fire_ignite(u,v,w,age,r);
    }
}

static int fire_humid(int x,int z) {
    world_biomes_init();
    return g_current_dimension==0 && g_world_type!=0 &&
           world_biome_list[passive_current_biome_id_at(x,z)].rainfall>.85f;
}

#include "growth.c"

static void fire_random_ticks(void) {
    int plant_edit=0;
    int cx=floor_div16((int)floorf(g_player_x));
    int cz=floor_div16((int)floorf(g_player_z));
    int radius=active_world_sim_radius()/16;
    for (int a=cx-radius; a<=cx+radius; ++a) for (int b=cz-radius; b<=cz+radius; ++b) {
        if (!flat_chunk_generated_at_block(a*16,b*16)) continue;
        unsigned mask=g_flat_chunk_section_non_empty_mask[flat_local_chunk_z(b*16)][flat_local_chunk_x(a*16)];
        for (int sy=0; mask; ++sy,mask>>=1) {
            if (!(mask&1)) continue;
            for (int i=0; i<3; ++i) {
                fire_lcg=fire_lcg*3u+1013904223u;
                unsigned bits=fire_lcg>>2;
                int x=a*16+(int)(bits&15), z=b*16+(int)((bits>>8)&15);
                int y=sy*16+(int)((bits>>16)&15);
                int id=flat_get_block(x,y,z);
                if (id==BLOCK_REDSTONE_ORE_GLOWING) {
                    if (!plant_edit) { flat_begin_persistent_edit(); plant_edit=1; }
                    flat_set_block(x,y,z,BLOCK_REDSTONE_ORE);
                } else if (id==BLOCK_SAPLING || id==BLOCK_BROWN_MUSHROOM || id==BLOCK_RED_MUSHROOM ||
                    id==BLOCK_FARMLAND || id==BLOCK_CROPS || id==BLOCK_PUMPKIN_STEM ||
                    id==BLOCK_MELON_STEM || id==BLOCK_REEDS || id==BLOCK_CACTUS ||
                    id==BLOCK_NETHER_WART || id==BLOCK_GRASS || id==BLOCK_MYCELIUM) {
                    if (!plant_edit) { flat_begin_persistent_edit(); plant_edit=1; }
                    plant_random_tick(x,y,z,id,&fire_clock);
                } else if (id==BLOCK_LEAVES) {
                    int meta=flat_get_meta(x,y,z);
                    if ((meta&12)!=8 || !fire_region_ready(x,z,5)) continue;
                    flat_begin_persistent_edit();
                    if (fire_leaf_connected(x,y,z,4)) flat_set_meta_raw(x,y,z,meta&7);
                    else {
                        drop_block_no_particles(x,y,z,1);
                        fire_mark_leaves(x,y,z,1);
                        unsupported_block_neighbor_cleanup(x,y,z);
                        redstone_update_near(x,y,z);
                    }
                    flat_end_persistent_edit();
                } else if ((id==BLOCK_STILL_LAVA || id==BLOCK_FIRE) && fire_region_ready(x,z,3)) {
                    flat_begin_persistent_edit();
                    if (id==BLOCK_STILL_LAVA) lava_fire_tick(x,y,z,&fire_clock);
                    else {
                        fire_schedule(x,y,z);
                        fire_tick(x,y,z,&fire_clock,fire_humid(x,z),NULL);
                    }
                    flat_end_persistent_edit();
                }
            }
        }
    }
    if (plant_edit) flat_end_persistent_edit();
}

static void update_fire(void) {
    if (g_mp_connected) return;
    int editing=0;
    for (int i=fire_count-1; i>=0; --i) {
        FireUpdate u=fire_updates[i];
        if (!flat_chunk_generated_at_block(u.x,u.z)) continue;
        if (flat_get_block(u.x,u.y,u.z)!=BLOCK_FIRE) {
            fire_unschedule(i);
            continue;
        }
        if (u.due>g_ingame_ticks || !fire_region_ready(u.x,u.z,2)) continue;
        if (!editing) { flat_begin_persistent_edit(); editing=1; }
        fire_tick(u.x,u.y,u.z,&fire_clock,fire_humid(u.x,u.z),&fire_updates[i]);
    }
    if (editing) flat_end_persistent_edit();
    fire_random_ticks();
}

static float passive_rand_gaussian_125(void);

static void dispense_item(ChestTile *tile) {
    int x=tile->x,y=tile->y,z=tile->z;
    int face=flat_get_meta(x,y,z);
    int dx=(face==5)-(face==4), dz=(face==3)-(face==2);
    ItemStack *stack=NULL;
    int choices=0;
    for (int i=0;i<9;++i)
        if (!stack_empty(&tile->slots[i]) && rand()%++choices==0) stack=&tile->slots[i];
    if (!stack) {
        pex_sound_play_at("random.click",x+.5f,y+.5f,z+.5f,1.f,1.2f);
        return;
    }
    int type = 0;
    switch (stack->id) {
        case ITEM_ARROW: type=FLAT_PROJECTILE_ARROW; break;
        case ITEM_SNOWBALL: type=FLAT_PROJECTILE_SNOWBALL; break;
        case ITEM_EGG: type=FLAT_PROJECTILE_EGG; break;
        case ITEM_EXP_BOTTLE: type=FLAT_PROJECTILE_XP_BOTTLE; break;
        case ITEM_POTION: if (stack->damage & 16384) type=FLAT_PROJECTILE_POTION; break;
    }
    if (type) {
        int i=0;
        while (i<MAX_PROJECTILE_ENTITIES && g_projectiles[i].active) ++i;
        if (i==MAX_PROJECTILE_ENTITIES) return;
        FlatProjectile *p=&g_projectiles[i];
        *p=(FlatProjectile){.active=1,.type=type,.owner_type=3,.owner_mob_index=-1};
        if (type==FLAT_PROJECTILE_ARROW) {
            p->player_arrow=1;
            p->damage=2;
            p->tile_x=p->tile_y=p->tile_z=-1;
        }
        if (type==FLAT_PROJECTILE_POTION) p->item_damage=stack->damage;
        p->x=p->prev_x=x+.5f+dx*.6f;
        p->y=p->prev_y=y+.5f;
        p->z=p->prev_z=z+.5f+dz*.6f;
        int bottle=type==FLAT_PROJECTILE_POTION || type==FLAT_PROJECTILE_XP_BOTTLE;
        float speed=bottle ? 1.375f : 1.1f, spread=.0075f*(bottle ? 3 : 6);
        float len=sqrtf(dx*dx+.01f+dz*dz);
        p->mx=(dx/len+spread*passive_rand_gaussian_125())*speed;
        p->my=(.1f/len+spread*passive_rand_gaussian_125())*speed;
        p->mz=(dz/len+spread*passive_rand_gaussian_125())*speed;
        p->yaw=p->prev_yaw=atan2f(p->mx,p->mz)*57.29578f;
        p->pitch=p->prev_pitch=atan2f(p->my,sqrtf(p->mx*p->mx+p->mz*p->mz))*57.29578f;
        pex_sound_play_at("random.bow",x+.5f,y+.5f,z+.5f,1.f,1.2f);
    } else if (stack->id==ITEM_MONSTER_PLACER) {
        if (!passive_mobs_spawn_from_egg_damage(stack->damage,x+.5f+dx*.9f,y+.2f,z+.5f+dz*.9f)) return;
    } else if (stack->id==ITEM_FIREBALL_CHARGE) {
        int i=0;
        while (i<MAX_PROJECTILE_ENTITIES && g_projectiles[i].active) ++i;
        if (i==MAX_PROJECTILE_ENTITIES) return;
        FlatProjectile *p=&g_projectiles[i];
        memset(p,0,sizeof(*p));
        p->active=1;
        p->type=FLAT_PROJECTILE_SMALL_FIREBALL;
        p->owner_type=3;
        p->owner_mob_index=-1;
        p->damage=5;
        p->x=p->prev_x=x+.5f+dx*.9f;
        p->y=p->prev_y=y+.5f;
        p->z=p->prev_z=z+.5f+dz*.9f;
        float a=dx+.05f*passive_rand_gaussian_125();
        float b=.05f*passive_rand_gaussian_125();
        float c=dz+.05f*passive_rand_gaussian_125();
        float scale=.095f/sqrtf(a*a+b*b+c*c);
        p->mx=a*scale; p->my=b*scale; p->mz=c*scale;
        /* Event 1009 has no sound handler in the 1.2.5 client. */
    } else {
        /* Flint and steel is ejected intact in this version. */
        ItemStack one=*stack;
        one.count=1;
        int i=0;
        while (i<MAX_DROP_ENTITIES && g_drops[i].active) ++i;
        if (i==MAX_DROP_ENTITIES || !spawn_item_stack(x+.5f+dx*.6f,y+.2f,z+.5f+dz*.6f,one,1)) return;
        float speed=.2f+pex_rand_float01()*.1f;
        g_drops[i].mx=dx*speed+.045f*passive_rand_gaussian_125();
        g_drops[i].my=.2f+.045f*passive_rand_gaussian_125();
        g_drops[i].mz=dz*speed+.045f*passive_rand_gaussian_125();
        pex_sound_play_at("random.click",x+.5f,y+.5f,z+.5f,1.f,1.f);
    }
    if (--stack->count<=0) stack_clear(stack);
    g_save_dirty=1;
    for (int i=0;i<10;++i) {
        float speed=.01f+.2f*pex_rand_float01();
        add_smoke_particle(x+.5f+dx*.6f,y+.5f,z+.5f+dz*.6f,dx*speed,
                           -.03f+.06f*pex_rand_float01(),dz*speed,1.f);
    }
}

static void update_dispensers(void) {
    for (int i=0;i<MAX_CHEST_TILES;++i) {
        if (!dispenser_due[i] || dispenser_due[i]>g_ingame_ticks) continue;
        ChestTile *tile=&g_chest_tiles[i];
        if (tile->active && !flat_chunk_has_render_data_at_block(tile->x,tile->z)) continue;
        dispenser_due[i]=0;
        if (!tile->active || flat_get_block(tile->x,tile->y,tile->z)!=BLOCK_DISPENSER) continue;
        dispenser_powered[i]=redstone_receives_power(tile->x,tile->y,tile->z,2);
        if (dispenser_powered[i]) dispense_item(tile);
    }
}

/* Only copy remaining delays into the save worker's immutable snapshot. */
static int snapshot_environment(PexSaveSnapshot *ss) {
    if (piston_count) {
        ss->moving=malloc(sizeof(PistonMotion)*piston_count);
        if (!ss->moving) return 0;
        memcpy(ss->moving,piston_moves,sizeof(PistonMotion)*piston_count);
        ss->moving_count=piston_count;
    }
    ss->weather=local_weather;
    ss->weather.rain=g_local_downfall;
    ss->scheduled_count=fluid_count+fire_count;
    if (!ss->scheduled_count) return 1;
    ss->scheduled=malloc(sizeof(CircuitTick)*ss->scheduled_count);
    if (!ss->scheduled) return 0;
    for (int i=0;i<fluid_count;i++) {
        FluidTickCell t=fluid_pending[i];
        ss->scheduled[i]=(CircuitTick){t.x,t.y,t.z,t.id,t.due>g_ingame_ticks ? t.due-g_ingame_ticks : 0};
    }
    for (int i=0;i<fire_count;i++) {
        FireUpdate t=fire_updates[i];
        ss->scheduled[fluid_count+i]=(CircuitTick){t.x,t.y,t.z,BLOCK_FIRE,t.due>g_ingame_ticks ? t.due-g_ingame_ticks : 0};
    }
    return 1;
}

static int restore_environment(FILE *f,int present,int include_weather) {
    fluid_reset();
    fire_reset();
    if (include_weather) {
        LocalWeather w={0};
        if (present && fread(&w,sizeof(w),1,f)!=1) return 0;
        if ((unsigned)w.rain>1 || (unsigned)w.thunder>1 ||
            (unsigned)w.rain_time>=180000 || (unsigned)w.thunder_time>=180000) return 0;
        if (!(w.rain_strength>=0 && w.rain_strength<=1 && w.thunder_strength>=0 && w.thunder_strength<=1)) return 0;
        local_weather=w;
        g_local_downfall=w.rain;
    }
    if (!present) return 1;
    int count;
    if (fread(&count,sizeof(int),1,f)!=1 || count<0 || count>FLUID_TICK_MAX+4096) return 0;
    for (int i=0;i<count;i++) {
        CircuitTick t;
        if (fread(&t,sizeof(t),1,f)!=1 || (unsigned)t.remaining>1000 ||
            llabs((long long)t.x)>30000000 || llabs((long long)t.z)>30000000 ||
            t.y<FLAT_WORLD_Y_MIN || t.y>FLAT_WORLD_Y_MAX) return 0;
        int due=g_ingame_ticks+t.remaining;
        if (t.id==BLOCK_FIRE) {
            unsigned short *link=fire_link(t.x,t.y,t.z);
            if (*link || fire_count>=4096) return 0;
            *link=(unsigned short)(fire_count+1);
            fire_updates[fire_count++]=(FireUpdate){t.x,t.y,t.z,due};
        } else {
            if ((t.id!=BLOCK_WATER && t.id!=BLOCK_LAVA) || fluid_count>=FLUID_TICK_MAX) return 0;
            fluid_enqueue((FluidTickCell){t.x,t.y,t.z,due,t.id});
        }
    }
    if (fread(&count,sizeof(int),1,f)!=1 || count<0 || count>MAX_CIRCUIT_TICKS) return 0;
    for (int i=0;i<count;i++) {
        PistonMotion m;
        if (fread(&m,sizeof(m),1,f)!=1 || (unsigned)m.age>2 || (unsigned)m.dir>5 ||
            (unsigned)m.extending>1 || (unsigned)m.base>1 || m.id<=0 || m.id>124 ||
            m.id==BLOCK_PISTON_MOVING || (unsigned)m.meta>15 ||
            m.y<FLAT_WORLD_Y_MIN || m.y>FLAT_WORLD_Y_MAX ||
            llabs((long long)m.x)>30000000 || llabs((long long)m.z)>30000000) return 0;
        piston_moves[piston_count++]=m;
    }
    return 1;
}

static void tick_local_weather(void) {
    if (g_mp_connected || g_current_dimension!=PEX_DIM_OVERWORLD) return;
    LocalWeather *w=&local_weather;
    if (w->rain!=g_local_downfall) { w->rain=g_local_downfall; w->rain_time=0; }
    if (!w->thunder_time)
        w->thunder_time=w->thunder ? 3600+jr_next_int_bound(&fire_clock,12000) : 12000+jr_next_int_bound(&fire_clock,168000);
    else if (!--w->thunder_time) w->thunder^=1;
    if (!w->rain_time)
        w->rain_time=12000+jr_next_int_bound(&fire_clock,w->rain ? 12000 : 168000);
    else if (!--w->rain_time) w->rain^=1;
    w->rain_strength=fminf(1,fmaxf(0,(float)(w->rain_strength+(w->rain ? .01 : -.01))));
    w->thunder_strength=fminf(1,fmaxf(0,(float)(w->thunder_strength+(w->thunder ? .01 : -.01))));
    g_local_downfall=w->rain;
}
