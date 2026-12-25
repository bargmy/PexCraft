/* Included by inventory.c after the redstone source and support helpers. */
static int piston_powered(int x,int y,int z,int face) {
    for (int h=0;h<=1;h++) for (int d=0;d<6;d++) {
        if ((!h && d==face) || (h && d==0)) continue;
        int a=x+piston_dx[d], b=y+h+piston_dy[d], c=z+piston_dz[d];
        if (wire_powers(a,b,c,x,y+h,z) || redstone_source_to(a,b,c,x,y+h,z) ||
            powered_cube(a,b,c)) return 1;
    }
    return 0;
}

enum { PUSH_MOVE, PUSH_BREAK, PUSH_STOP };
static int piston_reaction(int id,int meta) {
    switch (id) {
        case BLOCK_PISTON: case BLOCK_STICKY_PISTON: return (meta&8) ? PUSH_STOP : PUSH_MOVE;
        case BLOCK_BEDROCK: case BLOCK_OBSIDIAN: case BLOCK_PISTON_EXTENSION:
        case BLOCK_PISTON_MOVING: case BLOCK_DISPENSER: case BLOCK_NOTE_BLOCK:
        case BLOCK_CHEST: case BLOCK_FURNACE: case BLOCK_FURNACE_LIT:
        case BLOCK_SIGN_POST: case BLOCK_WALL_SIGN: case BLOCK_MOB_SPAWNER:
        case BLOCK_JUKEBOX: case BLOCK_PORTAL: case BLOCK_END_PORTAL:
        case BLOCK_END_PORTAL_FRAME: case BLOCK_ENCHANTMENT_TABLE:
        case BLOCK_BREWING_STAND: return PUSH_STOP;
        case BLOCK_SAPLING: case BLOCK_LEAVES: case BLOCK_BED: case BLOCK_WEB:
        case BLOCK_TALL_GRASS: case BLOCK_DEAD_BUSH: case BLOCK_YELLOW_FLOWER:
        case BLOCK_RED_ROSE: case BLOCK_BROWN_MUSHROOM: case BLOCK_RED_MUSHROOM:
        case BLOCK_TORCH: case BLOCK_FIRE: case BLOCK_REDSTONE_WIRE: case BLOCK_CROPS:
        case BLOCK_WOOD_DOOR: case BLOCK_IRON_DOOR: case BLOCK_LADDER: case BLOCK_LEVER:
        case BLOCK_STONE_PRESSURE_PLATE: case BLOCK_WOOD_PRESSURE_PLATE:
        case BLOCK_REDSTONE_TORCH_OFF: case BLOCK_REDSTONE_TORCH_ON:
        case BLOCK_STONE_BUTTON: case BLOCK_SNOW_LAYER: case BLOCK_CACTUS:
        case BLOCK_REEDS: case BLOCK_PUMPKIN: case BLOCK_JACK_O_LANTERN: case BLOCK_CAKE:
        case BLOCK_REDSTONE_REPEATER_OFF: case BLOCK_REDSTONE_REPEATER_ON:
        case BLOCK_MELON: case BLOCK_PUMPKIN_STEM: case BLOCK_MELON_STEM: case BLOCK_VINE:
        case BLOCK_LILY_PAD: case BLOCK_NETHER_WART: case BLOCK_DRAGON_EGG: return PUSH_BREAK;
        default: return block_is_liquid(id) ? PUSH_BREAK : PUSH_MOVE;
    }
}

/* Block events run after the current neighbor pass, before the next
   scheduled redstone tick. Nested changes append instead of recursing. */
static CircuitTick piston_events[MAX_CIRCUIT_TICKS];
static int piston_event_count, piston_dispatching;
static void piston_check(int x,int y,int z,int id) {
    int m=flat_get_meta(x,y,z), d=m&7;
    if (d>=6 || piston_powered(x,y,z,d)==!!(m&8)) return;
    for (int i=0;i<piston_event_count;i++) {
        CircuitTick t=piston_events[i];
        if (t.x==x && t.y==y && t.z==z && t.id==id) return;
    }
    if (piston_event_count<MAX_CIRCUIT_TICKS)
        piston_events[piston_event_count++]=(CircuitTick){x,y,z,id,0};
    else circuit_schedule(x,y,z,id,1);
}

static void redstone_update_near(int,int,int);
static void drop_block_no_particles(int,int,int,int);
static void remove_other_bed_half(int,int,int,int);

/* Clip each incremental push against the next wall or ceiling. */
static void piston_displace(FlatAABB cell,int d,float step,float *x,float *y,float *z,
                            float radius,float bottom,float top) {
    FlatAABB body={*x-radius,*y-bottom,*z-radius,*x+radius,*y+top,*z+radius};
    if (!flat_aabb_intersects_aabb(&body,&cell)) return;
    float dx=step*piston_dx[d],dy=step*piston_dy[d],dz=step*piston_dz[d];
    FlatAABB sweep=body, obstacles[64];
    if (dx<0) sweep.minx+=dx; else sweep.maxx+=dx;
    if (dy<0) sweep.miny+=dy; else sweep.maxy+=dy;
    if (dz<0) sweep.minz+=dz; else sweep.maxz+=dz;
    int count=flat_get_collision_boxes(&sweep,obstacles,ARRAY_COUNT(obstacles));
    for (int i=0;i<count;i++) {
        dx=aabb_clip_x(&obstacles[i],&body,dx);
        dy=aabb_clip_y(&obstacles[i],&body,dy);
        dz=aabb_clip_z(&obstacles[i],&body,dz);
    }
    *x+=dx; *y+=dy; *z+=dz;
}

static void piston_push_entities(PistonMotion *p,float cut,float step) {
    int d=p->dir;
    FlatAABB cell=piston_swept_box(p,cut);
    if (!g_player_dead) piston_displace(cell,d,step,&g_player_x,&g_player_y,&g_player_z,.3f,1.62f,.18f);
    for (int i=0;i<MAX_PASSIVE_MOBS;i++) {
        PassiveMob *m=&g_passive_mobs[i];
        if (m->active && !m->death_time)
            piston_displace(cell,d,step,&m->x,&m->y,&m->z,m->width*.5f,0,m->height);
    }
    for (int i=0;i<MAX_DROP_ENTITIES;i++) {
        FlatDroppedItem *e=&g_drops[i];
        if (e->active) piston_displace(cell,d,step,&e->x,&e->y,&e->z,.125f,.125f,.125f);
    }
    for (int i=0;i<MAX_FALLING_BLOCK_ENTITIES;i++) {
        FlatFallingBlock *f=&g_falling_blocks[i];
        if (f->active) piston_displace(cell,d,step,&f->x,&f->y,&f->z,.49f,.49f,.49f);
    }
    for (int i=0;i<MAX_VEHICLE_ENTITIES;i++) {
        FlatVehicle *v=&g_vehicles[i];
        if (!v->active) continue;
        int boat = v->type == FLAT_VEHICLE_BOAT;
        float half_height = vehicle_half_height(v->type);
        piston_displace(cell,d,step,&v->x,&v->y,&v->z,boat ? .75f : .49f,half_height,half_height);
    }
    for (int i=0;i<MAX_XP_ORBS;i++) {
        FlatXPOrb *o=&g_xp_orbs[i];
        if (o->active) piston_displace(cell,d,step,&o->x,&o->y,&o->z,.25f,.25f,.25f);
    }
}

static void piston_move(int x,int y,int z,int id,int meta,int d,int extend,int base) {
    flat_set_block(x,y,z,BLOCK_PISTON_MOVING);
    flat_set_meta_raw(x,y,z,meta);
    piston_moves[piston_count++]=(PistonMotion){x,y,z,id,meta,d,extend,base,0};
}

static void piston_finish(PistonMotion *p) {
    PistonMotion m=*p;
    *p=piston_moves[--piston_count];
    if (flat_get_block(m.x,m.y,m.z)!=BLOCK_PISTON_MOVING) return;
    flat_set_block(m.x,m.y,m.z,m.id);
    flat_set_meta_raw(m.x,m.y,m.z,m.meta);
}

static void piston_advance(void) {
    if (!piston_count) return;
    flat_begin_persistent_edit();
    /* Finish the current batch before notifying neighbors. A piston
       started by these notifications must begin with progress zero. */
    static CircuitTick done[MAX_CIRCUIT_TICKS];
    int count=0;
    for (int i=0;i<piston_count;) {
        PistonMotion *p=&piston_moves[i];
        if (!flat_chunk_generated_at_block(p->x,p->z)) { ++i; continue; }
        if (flat_get_block(p->x,p->y,p->z)!=BLOCK_PISTON_MOVING) {
            *p=piston_moves[--piston_count];
        } else if (p->age<2) {
            ++p->age;
            if (p->extending) piston_push_entities(p,1-.5f*p->age,.5625f);
            ++i;
        } else {
            piston_push_entities(p,0,.25f);
            done[count++]=(CircuitTick){p->x,p->y,p->z,p->id,0};
            piston_finish(p);
        }
    }
    for (int i=0;i<count;i++) {
        CircuitTick t=done[i];
        unsupported_block_neighbor_cleanup(t.x,t.y,t.z);
        redstone_update_near(t.x,t.y,t.z);
    }
    flat_end_persistent_edit();
}

static void piston_act(int x,int y,int z,int id,int meta) {
    int d=meta&7, sticky=id==BLOCK_STICKY_PISTON;
    if (d>=6 || piston_powered(x,y,z,d)==!!(meta&8)) return;
    int dx=piston_dx[d],dy=piston_dy[d],dz=piston_dz[d];
    int a=x+dx,b=y+dy,c=z+dz, n=1, extend=!(meta&8);
    /* Validate the entire push before writing anything. Never treat an
       unloaded chunk as empty space at the end of the line. */
    for (;;) {
        if (b<=0 || b>=255) return;
        if (!flat_in_bounds(a,b,c) || !flat_chunk_has_render_data_at_block(a,c) ||
            (!extend && sticky && !flat_chunk_has_render_data_at_block(a+dx,c+dz))) {
            circuit_schedule(x,y,z,id,1);
            return;
        }
        int target=flat_get_block(a,b,c);
        if (!extend) {
            PistonMotion *head=piston_at(a,b,c);
            if (target==BLOCK_PISTON_MOVING && head && head->id==BLOCK_PISTON_EXTENSION &&
                head->dir==d && head->extending) {
                if (piston_count==MAX_CIRCUIT_TICKS) { circuit_schedule(x,y,z,id,1); return; }
                flat_begin_persistent_edit();
                piston_finish(head);
                /* A sticky piston reversing mid-extension releases the
                   moving payload instead of immediately pulling it back. */
                PistonMotion *block=piston_at(a+dx,b+dy,c+dz);
                if (sticky && block && block->extending && block->dir==d) {
                    piston_finish(block);
                    sticky=0;
                    redstone_update_near(a+dx,b+dy,c+dz);
                }
                flat_end_persistent_edit();
            } else if (target!=BLOCK_PISTON_EXTENSION || (flat_get_meta(a,b,c)&7)!=d) return;
            if (sticky && flat_chunk_has_render_data_at_block(a+dx,c+dz) &&
                flat_get_block(a+dx,b+dy,c+dz) &&
                piston_reaction(flat_get_block(a+dx,b+dy,c+dz),flat_get_meta(a+dx,b+dy,c+dz))==PUSH_MOVE)
                n=2;
            break;
        }
        int reaction=piston_reaction(target,flat_get_meta(a,b,c));
        if (!target || reaction==PUSH_BREAK) break;
        if (reaction==PUSH_STOP || n>12) return;
        ++n; a+=dx; b+=dy; c+=dz;
    }
    if (piston_count+n>MAX_CIRCUIT_TICKS) { circuit_schedule(x,y,z,id,1); return; }
    flat_begin_persistent_edit();
    if (extend) {
        int end=flat_get_block(a,b,c);
        if (end==BLOCK_BED) remove_other_bed_half(a,b,c,flat_get_meta(a,b,c));
        if (block_is_door_id(end)) door_break_at(a,b,c,1);
        else if (end) drop_block_no_particles(a,b,c,!block_is_liquid(end) && end!=BLOCK_FIRE);
        for (int i=n;i>1;i--) {
            int m=flat_get_meta(a-dx,b-dy,c-dz);
            piston_move(a,b,c,flat_get_block(a-dx,b-dy,c-dz),m,d,1,0);
            a-=dx; b-=dy; c-=dz;
        }
        piston_move(a,b,c,BLOCK_PISTON_EXTENSION,d|(sticky?8:0),d,1,0);
        flat_set_meta_raw(x,y,z,meta|8);
    } else {
        int pull=n==2 ? flat_get_block(a+dx,b+dy,c+dz) : 0;
        int m=pull ? flat_get_meta(a+dx,b+dy,c+dz) : 0;
        flat_set_block(a,b,c,0);
        piston_move(x,y,z,id,d,d,0,1);
        if (pull) {
            flat_set_block(a+dx,b+dy,c+dz,0);
            piston_move(a,b,c,pull,m,d,0,0);
        }
    }
    pex_sound_play_at(extend?"tile.piston.out":"tile.piston.in",x+.5f,y+.5f,z+.5f,.5f,
                      .6f+pex_rand_float01()*(extend?.25f:.15f));
    for (int i=n;i>=0;i--) {
        a=x+i*dx; b=y+i*dy; c=z+i*dz;
        unsupported_block_neighbor_cleanup(a,b,c);
        redstone_update_near(a,b,c);
    }
    flat_end_persistent_edit();
}

static void piston_dispatch(void) {
    if (piston_dispatching || !piston_event_count) return;
    piston_dispatching=1;
    for (int i=0;i<piston_event_count;i++) {
        CircuitTick t=piston_events[i];
        if (flat_get_block(t.x,t.y,t.z)==t.id)
            piston_act(t.x,t.y,t.z,t.id,flat_get_meta(t.x,t.y,t.z));
    }
    piston_event_count=piston_dispatching=0;
}
