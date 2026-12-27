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
typedef struct LightningBolt {
    int state,remaining,x,y,z;
    int64_t seed;
    JavaRandom random;
} LightningBolt;
static LightningBolt *bolts;
static size_t bolt_count,bolt_capacity;
static int lightning_flash;
static int rain_sound_counter;

static const int fire_dirs[6][3] = {
    {1,0,0},{-1,0,0},{0,-1,0},{0,1,0},{0,0,-1},{0,0,1}
};
static int passive_current_biome_id_at(int x, int z);

static void fire_reset(void) {
    free(bolts);
    bolts=NULL;
    bolt_count=bolt_capacity=0;
    lightning_flash=rain_sound_counter=0;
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

static void passive_mob_init(PassiveMob *,int,float,float,float);
static int passive_mob_is_fire_immune_125(int);

static int weather_height(int x,int z) {
    for (int y=FLAT_WORLD_Y_MAX;y>=0;y--) {
        int id=flat_get_block(x,y,z);
        if (block_is_liquid(id) || (placement_solid_material(id) && id!=BLOCK_WEB)) return y+1;
    }
    return 0;
}

static void weather_cold_column(int x,int z,float temperature,int raining) {
    if (temperature>.15f) return;
    int y=weather_height(x,z);
    if (!y) return;
    int id=flat_get_block(x,y-1,z);
    if (block_is_water(id) && !flat_get_level(x,y-1,z) && flat_saved_block_light(x,y-1,z)<10) {
        if (!fire_region_ready(x,z,1)) return;
        if (block_is_water(flat_get_block(x-1,y-1,z)) && block_is_water(flat_get_block(x+1,y-1,z)) &&
            block_is_water(flat_get_block(x,y-1,z-1)) && block_is_water(flat_get_block(x,y-1,z+1))) return;
        y--;
        id=BLOCK_ICE;
    } else if (raining && y<=FLAT_WORLD_Y_MAX && id!=BLOCK_ICE && !flat_get_block(x,y,z) &&
               flat_saved_block_light(x,y,z)<10 && flat_snow_layer_can_stay_at(x,y,z)) {
        id=BLOCK_SNOW_LAYER;
    } else return;
    flat_begin_persistent_edit();
    flat_set_block(x,y,z,id);
    flat_end_persistent_edit();
}

static void lightning_hit(int x,int y,int z) {
    PexDamageSource source=pex_damage_source_simple(PEX_DAMAGE_IN_FIRE);
    if (fabsf(g_player_x-x)<3.3f && fabsf(g_player_z-z)<3.3f &&
        g_player_y+.18f>y-3 && g_player_y-1.62f<y+9) {
        player_attack_entity_from(source,5);
        if (g_player_fire_ticks<160 && !player_is_creative()) g_player_fire_ticks=160;
    }
    for (int i=0;i<MAX_PASSIVE_MOBS;i++) {
        PassiveMob *m=&g_passive_mobs[i];
        if (!m->active || m->death_time || fabsf(m->x-x)>=3+m->width*.5f ||
            fabsf(m->z-z)>=3+m->width*.5f || m->y+m->height<=y-3 || m->y>=y+9) continue;
        if (m->type==PASSIVE_MOB_PIG) {
            float yaw=m->yaw;
            passive_mob_init(m,PASSIVE_MOB_PIG_ZOMBIE,m->x,m->y,m->z);
            m->yaw=yaw;
        } else {
            pex_mob_attack_entity_from(m,source,5);
            if (m->type==PASSIVE_MOB_CREEPER) m->species.creeper_powered=1;
            if (!passive_mob_is_fire_immune_125(m->type) && m->burn_time<160) m->burn_time=160;
        }
    }
    g_save_dirty=1;
}

static void lightning_ignite(int x,int y,int z) {
    if (!flat_in_bounds(x,y,z) || flat_get_block(x,y,z) || !fire_supported_125(x,y,z)) return;
    flat_begin_persistent_edit();
    flat_set_block(x,y,z,BLOCK_FIRE);
    block_on_placed(x,y,z,BLOCK_FIRE);
    flat_end_persistent_edit();
}

static int lightning_update(LightningBolt *bolt) {
    int x=bolt->x,y=bolt->y,z=bolt->z;
    if (bolt->state==2) {
        pex_sound_play_at("ambient.weather.thunder",x,y,z,10000,.8f+.2f*jr_next_float(&bolt->random));
        pex_sound_play_at("random.explode",x,y,z,2,.5f+.2f*jr_next_float(&bolt->random));
    }
    if (--bolt->state<0) {
        if (!bolt->remaining) return 0;
        if (bolt->state>=-jr_next_int_bound(&bolt->random,10)) return 1;
        --bolt->remaining;
        bolt->state=1;
        bolt->seed=jr_next_long(&bolt->random);
        if (fire_region_ready(x,z,10)) lightning_ignite(x,y,z);
    }
    lightning_hit(x,y,z);
    lightning_flash=2;
    return 1;
}

static void lightning_tick(void) {
    if (lightning_flash>0) --lightning_flash;
    size_t kept=0;
    for (size_t i=0;i<bolt_count;i++) {
        if (!lightning_update(&bolts[i])) continue;
        if (kept!=i) bolts[kept]=bolts[i];
        ++kept;
    }
    bolt_count=kept;
}

static void lightning_spawn(int x,int y,int z) {
    if (bolt_count==bolt_capacity) {
        size_t capacity=bolt_capacity ? bolt_capacity*2 : 4;
        LightningBolt *grown=realloc(bolts,capacity*sizeof(*bolts));
        if (!grown) return;
        bolts=grown;
        bolt_capacity=capacity;
    }
    LightningBolt *bolt=&bolts[bolt_count++];
    /* Reflashes and sound pitch belong to this entity, independently
       of the world tick RNG and any overlapping strikes. */
    jr_set_seed(&bolt->random,jr_next_long(&fire_clock));
    bolt->state=2;
    bolt->x=x; bolt->y=y; bolt->z=z;
    bolt->seed=jr_next_long(&bolt->random);
    bolt->remaining=1+jr_next_int_bound(&bolt->random,3);
    if ((g_opts.difficulty&3)>=2 && fire_region_ready(x,z,10)) {
        lightning_ignite(x,y,z);
        for (int i=0;i<4;i++) {
            int u=x+jr_next_int_bound(&bolt->random,3)-1;
            int h=y+jr_next_int_bound(&bolt->random,3)-1;
            lightning_ignite(u,h,z+jr_next_int_bound(&bolt->random,3)-1);
        }
    }
}

static void weather_chunk(int a,int b) {
    if (g_current_dimension) return;
    int raining=local_weather.rain_strength>.2f;
    if (!jr_next_int_bound(&fire_clock,100000) && raining &&
        local_weather.rain_strength*local_weather.thunder_strength>.9f) {
        fire_lcg=fire_lcg*3u+1013904223u;
        int x=a*16+((fire_lcg>>2)&15),z=b*16+((fire_lcg>>10)&15);
        int y=weather_height(x,z);
        if (y>0 && y<=FLAT_WORLD_Y_MAX && fire_rain_at(x,y,z)) {
            lightning_spawn(x,y,z);
        }
    }
    if (!jr_next_int_bound(&fire_clock,16) && g_world_type) {
        fire_lcg=fire_lcg*3u+1013904223u;
        int x=a*16+((fire_lcg>>2)&15),z=b*16+((fire_lcg>>10)&15);
        world_biomes_init();
        weather_cold_column(x,z,world_biome_list[passive_current_biome_id_at(x,z)].temperature,raining);
    }
}

static void add_splash_particle(float,float,float,float,float,float);
static void add_smoke_particle(float,float,float,float,float,float,float);

static int weather_fancy_rain(void) {
    return g_opts.sf_rain==SF_FANCY || (g_opts.sf_rain==SF_DEFAULT && g_opts.fancy_graphics);
}

static void weather_rain_effects(void) {
    if (!g_opts.sf_weather || g_opts.sf_rain==SF_OFF || !g_opts.sf_rain_splash ||
        local_weather.rain_strength<=0 || g_opts.sf_particles==2) return;
    JavaRandom r;
    jr_set_seed(&r,(int64_t)g_ingame_ticks*0x12a7ce5f);
    int cx=(int)floorf(g_player_x),cy=(int)floorf(g_player_y),cz=(int)floorf(g_player_z);
    float strength=local_weather.rain_strength;
    if (!weather_fancy_rain()) strength*=.5f;
    int tries=(int)(100*strength*strength),hits=0;
    if (g_opts.sf_particles==1) tries/=2;
    float sx=0,sy=0,sz=0;
    world_biomes_init();
    for (int i=0;i<tries;i++) {
        int x=cx+jr_next_int_bound(&r,10);
        x-=jr_next_int_bound(&r,10);
        int z=cz+jr_next_int_bound(&r,10);
        z-=jr_next_int_bound(&r,10);
        if (!flat_chunk_generated_at_block(x,z)) continue;
        int y=weather_height(x,z);
        if (!y || abs(y-cy)>10) continue;
        WorldBiome *b=&world_biome_list[g_world_type?passive_current_biome_id_at(x,z):BIOME_PLAINS];
        if (b->rainfall<=0 || b->enableSnow || b->temperature<=.2f) continue;
        float px=x+jr_next_float(&r),pz=z+jr_next_float(&r),py=y+.1f;
        if (block_is_lava(flat_get_block(x,y-1,z))) {
            add_smoke_particle(px,py,pz,0,0,0,1);
            continue;
        }
        /* Reservoir sampling gives every valid impact equal sound probability. */
        if (!jr_next_int_bound(&r,++hits)) { sx=px; sy=py; sz=pz; }
        add_splash_particle(px,py,pz,0,0,0);
    }
    if (hits && jr_next_int_bound(&r,3)<rain_sound_counter++) {
        rain_sound_counter=0;
        int roof=sy>g_player_y+1 && weather_height(cx,cz)>cy;
        pex_sound_play_at("ambient.weather.rain",sx,sy,sz,roof?.1f:.2f,roof?.5f:1.f);
    }
}

static void fire_random_ticks(void) {
    int plant_edit=0;
    int cx=floor_div16((int)floorf(g_player_x));
    int cz=floor_div16((int)floorf(g_player_z));
    int radius=active_world_sim_radius()/16;
    for (int a=cx-radius; a<=cx+radius; ++a) for (int b=cz-radius; b<=cz+radius; ++b) {
        if (!flat_chunk_generated_at_block(a*16,b*16)) continue;
        weather_chunk(a,b);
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
        /* World.calculateInitialWeather rebuilds the fades from the saved flags. */
        w.rain_strength=w.rain;
        w.thunder_strength=w.rain && w.thunder;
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
    lightning_tick();
    weather_rain_effects();
}
