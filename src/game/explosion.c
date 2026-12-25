/* Included by inventory.c. Resolve exposure against the intact terrain. */
static float blast_resistance(int id) {
    static const float resistance[] = {
        /*   0 */ 0.0f, 6.0f, 0.6f, 0.5f, 6.0f, 3.0f, 0.0f, 3600000.0f, 100.0f, 100.0f,
        /*  10 */ 0.0f, 100.0f, 0.5f, 0.6f, 3.0f, 3.0f, 3.0f, 2.0f, 0.2f, 0.6f,
        /*  20 */ 0.3f, 3.0f, 3.0f, 3.5f, 0.8f, 0.8f, 0.2f, 0.7f, 0.7f, 0.5f,
        /*  30 */ 4.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.8f, 0.0f, 0.0f, 0.0f, 0.0f,
        /*  40 */ 0.0f, 6.0f, 6.0f, 6.0f, 6.0f, 6.0f, 0.0f, 1.5f, 6.0f, 1200.0f,
        /*  50 */ 0.0f, 0.0f, 5.0f, 3.0f, 2.5f, 0.0f, 3.0f, 6.0f, 2.5f, 0.0f,
        /*  60 */ 0.6f, 3.5f, 3.5f, 1.0f, 3.0f, 0.4f, 0.7f, 6.0f, 1.0f, 0.5f,
        /*  70 */ 0.5f, 5.0f, 0.5f, 3.0f, 3.0f, 0.0f, 0.0f, 0.5f, 0.1f, 0.5f,
        /*  80 */ 0.2f, 0.4f, 0.6f, 0.0f, 6.0f, 3.0f, 1.0f, 0.4f, 0.5f, 0.3f,
        /*  90 */ 0.0f, 1.0f, 0.5f, 0.0f, 0.0f, 0.0f, 3.0f, 0.75f, 6.0f, 0.2f,
        /* 100 */ 0.2f, 6.0f, 0.3f, 1.0f, 0.0f, 0.0f, 0.2f, 3.0f, 6.0f, 6.0f,
        /* 110 */ 0.6f, 0.0f, 6.0f, 6.0f, 6.0f, 0.0f, 1200.0f, 0.5f, 2.0f, 3600000.0f,
        /* 120 */ 3600000.0f, 9.0f, 9.0f, 0.3f, 0.3f,
    };
    return (unsigned)id < ARRAY_COUNT(resistance) ? resistance[id] : 3600000.f;
}

/* Largest local strength is 6. Even through air a ray travels < 11 blocks. */
enum { BLAST_R=11, BLAST_N=2*BLAST_R+1 };
typedef struct {
    int x,y,z;
    unsigned char hit[BLAST_N][BLAST_N][BLAST_N];
} BlastArea;

static void blast_trace(BlastArea *area, float x,float y,float z,float strength,JavaRandom *rng) {
    memset(area,0,sizeof(*area));
    area->x=(int)floorf(x)-BLAST_R;
    area->y=(int)floorf(y)-BLAST_R;
    area->z=(int)floorf(z)-BLAST_R;
    for (int i=0;i<16;i++) for (int j=0;j<16;j++) for (int k=0;k<16;k++) {
        if (i && j && k && i<15 && j<15 && k<15) continue;
        double dx=i/15.f*2-1, dy=j/15.f*2-1, dz=k/15.f*2-1;
        double len=sqrt(dx*dx+dy*dy+dz*dz);
        dx=dx/len*.3f; dy=dy/len*.3f; dz=dz/len*.3f;
        double u=x,v=y,w=z;
        float energy=strength*(.7f+jr_next_float(rng)*.6f);
        for (;energy>0;energy-=.3f*.75f,u+=dx,v+=dy,w+=dz) {
            int a=(int)floor(u),b=(int)floor(v),c=(int)floor(w);
            if ((unsigned)(a-area->x)>=BLAST_N || (unsigned)(b-area->y)>=BLAST_N ||
                (unsigned)(c-area->z)>=BLAST_N) break;
            int id=flat_get_block(a,b,c);
            if (id) energy-=(blast_resistance(id)+.3f)*.3f;
            if (energy>0) area->hit[b-area->y][a-area->x][c-area->z]=1;
        }
    }
}

static float blast_exposure(const FlatProjectile *p,float x,float feet,float z,float width,float height) {
    int clear=0,total=0;
    float horizontal=1.f/(2*width+1), vertical=1.f/(2*height+1);
    for (float a=0;a<=1;a+=horizontal) for (float b=0;b<=1;b+=vertical)
        for (float c=0;c<=1;c+=horizontal) {
            float start[]={x+(a-.5f)*width,feet+b*height,z+(c-.5f)*width};
            float dir[]={p->x-start[0],p->y-start[1],p->z-start[2]};
            if (!block_ray(start,dir,1.f,0).hit) clear++;
            total++;
        }
    return (float)clear/total;
}

static int blast_impact(const FlatProjectile *p,float radius,float x,float y,float z,float feet,
                        float width,float height,float *mx,float *my,float *mz) {
    float dx=x-p->x,dy=y-p->y,dz=z-p->z;
    float dist=sqrtf(dx*dx+dy*dy+dz*dz);
    if (dist>radius) return 0;
    float impact=(1-dist/radius)*blast_exposure(p,x,feet,z,width,height);
    if (dist>0) {
        *mx+=dx/dist*impact;
        *my+=dy/dist*impact;
        *mz+=dz/dist*impact;
    }
    return (int)((impact*impact+impact)*4*radius+1);
}

static void pex_local_explosion(const FlatProjectile *p,float strength,int incendiary,PexDamageSource source) {
    if (!p || g_mp_connected) return;
    BlastArea area;
    JavaRandom rng;
    jr_set_seed(&rng,rand());
    blast_trace(&area,p->x,p->y,p->z,strength,&rng);
    float radius=2*strength;
    if (!g_player_dead) {
        int damage=blast_impact(p,radius,g_player_x,g_player_y,g_player_z,g_player_y-1.62f,
            .6f,1.8f,&g_player_motion_x,&g_player_motion_y,&g_player_motion_z);
        if (damage) player_attack_entity_from(source,damage);
    }
    /* Process existing drops before mob and terrain damage creates new ones. */
    for (int i=0;i<MAX_DROP_ENTITIES;i++) {
        FlatDroppedItem *d=&g_drops[i];
        if (!d->active) continue;
        int damage=blast_impact(p,radius,d->x,d->y,d->z,d->y-.125f,.25f,.25f,&d->mx,&d->my,&d->mz);
        if (damage && (d->health-=damage)<=0) d->active=0;
    }
    for (int i=0;i<MAX_XP_ORBS;i++) {
        FlatXPOrb *o=&g_xp_orbs[i];
        if (!o->active) continue;
        int damage=blast_impact(p,radius,o->x,o->y,o->z,o->y-.25f,.5f,.5f,&o->mx,&o->my,&o->mz);
        if (damage && (o->health-=damage)<=0) o->active=0;
    }
    for (int i=0;i<MAX_VEHICLE_ENTITIES;++i) {
        FlatVehicle *v=&g_vehicles[i];
        if (!v->active) continue;
        float h=vehicle_half_height(v->type), w=v->type==FLAT_VEHICLE_BOAT ? 1.5f : .98f;
        int damage=blast_impact(p,radius,v->x,v->y,v->z,v->y-h,w,2*h,&v->mx,&v->my,&v->mz);
        if (damage) damage_vehicle(v,damage);
    }
    for (int i=0;i<MAX_PASSIVE_MOBS;i++) {
        PassiveMob *m=&g_passive_mobs[i];
        if (!m->active || m->death_time>0 || (p->type==0 && p->owner_type==1 && i==p->owner_mob_index)) continue;
        int damage=blast_impact(p,radius,m->x,m->y,m->z,m->y,m->width,m->height,&m->mx,&m->my,&m->mz);
        if (damage) pex_mob_attack_entity_from(m,source,damage);
    }
    for (int i=0;i<MAX_FALLING_BLOCK_ENTITIES;i++) {
        FlatFallingBlock *fb=&g_falling_blocks[i];
        if (fb->active) blast_impact(p,radius,fb->x,fb->y,fb->z,fb->y-.49f,.98f,.98f,&fb->mx,&fb->my,&fb->mz);
    }
    pex_sound_play_at("random.explode",p->x,p->y,p->z,4.f,
                      .7f*(1.f+(pex_rand_float01()-pex_rand_float01())*.2f));
    flat_begin_persistent_edit();
    for (int j=0;j<BLAST_N;j++) for (int i=0;i<BLAST_N;i++) for (int k=0;k<BLAST_N;k++) {
        if (!area.hit[j][i][k]) continue;
        int x=area.x+i,y=area.y+j,z=area.z+k;
        int id=flat_get_block(x,y,z);
        if (!id) continue;
        if (id==BLOCK_TNT) { prime_tnt(x,y,z,1); continue; }
        if (id==BLOCK_CHEST || id==BLOCK_DISPENSER || id==BLOCK_BREWING_STAND) chest_drop_contents(x,y,z);
        if (id==BLOCK_BED) remove_other_bed_half(x,y,z,flat_get_meta(x,y,z));
        area.hit[j][i][k]=2;
        add_explode_particle(x+.5f,y+.5f,z+.5f,(x+.5f-p->x)*.1f,(y+.5f-p->y)*.1f,(z+.5f-p->z)*.1f);
        drop_block_no_particles(x,y,z,pex_rand_float01()<=.3f);
        unsupported_block_neighbor_cleanup(x,y,z);
    }
    if (incendiary) {
        /* Only after destruction can the blast expose new fire supports. */
        for (int j=0;j<BLAST_N;j++) for (int i=0;i<BLAST_N;i++) for (int k=0;k<BLAST_N;k++) {
            if (!area.hit[j][i][k]) continue;
            int x=area.x+i,y=area.y+j,z=area.z+k;
            if (!flat_in_bounds(x,y,z) || flat_get_block(x,y,z) ||
                !block_opaque_cube_125(flat_get_block(x,y-1,z)) || jr_next_int_bound(&rng,3)) continue;
            flat_set_block(x,y,z,BLOCK_FIRE);
            block_on_placed(x,y,z,BLOCK_FIRE);
        }
    }
    for (int j=0;j<BLAST_N;j++) for (int i=0;i<BLAST_N;i++) for (int k=0;k<BLAST_N;k++)
        if (area.hit[j][i][k]==2) redstone_update_near(area.x+i,area.y+j,area.z+k);
    flat_end_persistent_edit();
    g_save_dirty=1;
}
