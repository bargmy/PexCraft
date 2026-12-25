static int jungle_square(int x,int y,int z) {
    for (int dx=0;dx<2;dx++) for (int dz=0;dz<2;dz++)
        if (flat_get_block(x+dx,y,z+dz)!=BLOCK_SAPLING || (flat_get_meta(x+dx,y,z+dz)&3)!=3) return 0;
    return 1;
}

/* Called inside a persistent edit. Remove only the chosen saplings, and
   restore their species if the generator's clearance test fails. */
static int grow_large_plant(int x,int y,int z,JavaRandom *r) {
    int id=flat_get_block(x,y,z), species=flat_get_meta(x,y,z)&3;
    int mushroom=id==BLOCK_RED_MUSHROOM || id==BLOCK_BROWN_MUSHROOM;
    if ((!mushroom && id!=BLOCK_SAPLING) || !fire_region_ready(x,z,8)) return 0;
    int size=1;
    if (!mushroom && species==3) {
        for (int a=0;a>=-1 && size==1;a--) for (int b=0;b>=-1;b--)
            if (jungle_square(x+a,y,z+b)) { x+=a; z+=b; size=2; break; }
    }
    for (int a=0;a<size;a++) for (int b=0;b<size;b++) flat_set_block_raw(x+a,y,z+b,0);
    int ok;
    if (mushroom) {
        /* WorldGenBigMushroom draws a random type before overriding it. */
        (void)jr_next_int_bound(r,2);
        ok=(flat_get_block(x,y-1,z)==BLOCK_MYCELIUM || flat_combined_light(x,y,z)<13) &&
           canvas_place_big_mushroom(NULL,r,x,y,z,id==BLOCK_RED_MUSHROOM);
    }
    else if (species==1) ok=canvas_place_taiga2(NULL,r,x,y,z);
    else if (species==2) ok=canvas_place_forest_tree(NULL,r,x,y,z);
    else if (size==2) ok=canvas_place_huge_jungle_tree(NULL,r,x,y,z,10+jr_next_int_bound(r,20));
    else if (species==3) ok=canvas_place_tree_custom(NULL,r,x,y,z,4+jr_next_int_bound(r,7),3,3,0);
    else if (!jr_next_int_bound(r,10)) {
        BigTreeGen tree;
        bigtree_init(&tree);
        ok=canvas_place_big_tree(NULL,r,&tree,x,y,z);
    } else ok=canvas_place_tree_custom(NULL,r,x,y,z,4,0,0,0);
    if (!ok) for (int a=0;a<size;a++) for (int b=0;b<size;b++) {
        flat_set_block_raw(x+a,y,z+b,id);
        flat_set_meta_raw(x+a,y,z+b,species);
    }
    return ok;
}

static void spread_mushroom(int x,int y,int z,int id,JavaRandom *r) {
    if (jr_next_int_bound(r,25) || !fire_region_ready(x,z,5)) return;
    int left=5;
    for (int a=x-4;a<=x+4;a++) for (int b=z-4;b<=z+4;b++)
        for (int h=y-1;h<=y+1;h++) if (flat_get_block(a,h,b)==id && !--left) return;
    for (int i=0;i<5;i++) {
        int a=x+jr_next_int_bound(r,3)-1;
        int h=y+jr_next_int_bound(r,2);
        h-=jr_next_int_bound(r,2);
        int b=z+jr_next_int_bound(r,3)-1;
        if (!flat_in_bounds(a,h,b) || flat_get_block(a,h,b)) continue;
        int soil=flat_get_block(a,h-1,b);
        if (soil!=BLOCK_MYCELIUM && (flat_combined_light(a,h,b)>=13 || !cv_opaque_id(soil))) continue;
        if (i==4) flat_set_block(a,h,b,id);
        x=a; y=h; z=b;
    }
}

static void trample_farmland(int x,int y,int z,float distance) {
    if (flat_get_block(x,y,z)!=BLOCK_FARMLAND || jr_next_float(&fire_clock)>=distance-.5f) return;
    flat_begin_persistent_edit();
    flat_set_block(x,y,z,BLOCK_DIRT);
    unsupported_block_neighbor_cleanup(x,y,z);
    flat_end_persistent_edit();
}

/* BlockCrops and BlockStem use the same soil and crowding calculation. */
static float crop_growth_rate(int x,int y,int z,int id) {
    float rate=1.f;
    int row=0,column=0,diagonal=0;
    for (int dx=-1;dx<=1;dx++) for (int dz=-1;dz<=1;dz++) {
        if (flat_get_block(x+dx,y-1,z+dz)==BLOCK_FARMLAND) {
            float soil=flat_get_meta(x+dx,y-1,z+dz)>0 ? 3.f : 1.f;
            rate+=(dx || dz) ? soil*.25f : soil;
        }
        if (flat_get_block(x+dx,y,z+dz)!=id) continue;
        if (dx && dz) diagonal=1;
        else if (dx) row=1;
        else if (dz) column=1;
    }
    return diagonal || (row && column) ? rate*.5f : rate;
}

static int farmland_is_wet(int x,int y,int z) {
    for (int a=x-4;a<=x+4;a++) for (int b=z-4;b<=z+4;b++)
        if (block_is_water(flat_get_block(a,y,b)) || block_is_water(flat_get_block(a,y+1,b))) return 1;
    return fire_rain_at(x,y+1,z);
}

static void plant_random_tick(int x,int y,int z,int id,JavaRandom *r) {
    int meta=flat_get_meta(x,y,z);
    int above=flat_get_block(x,y+1,z);
    if (id==BLOCK_SAPLING) {
        int below=flat_get_block(x,y-1,z);
        if ((below!=BLOCK_GRASS && below!=BLOCK_DIRT && below!=BLOCK_FARMLAND) ||
            (flat_combined_light(x,y,z)<8 && !flat_can_block_see_sky_slow(x,y,z))) {
            drop_block_no_particles(x,y,z,1);
            return;
        }
        if (flat_combined_light(x,y+1,z)>=9 && !jr_next_int_bound(r,7)) {
            if (meta&8) grow_large_plant(x,y,z,r);
            else flat_set_meta_raw(x,y,z,meta|8);
        }
    } else if (id==BLOCK_BROWN_MUSHROOM || id==BLOCK_RED_MUSHROOM) {
        spread_mushroom(x,y,z,id,r);
    } else if (id==BLOCK_FARMLAND) {
        if (!fire_region_ready(x,z,4)) return;
        if (farmland_is_wet(x,y,z)) flat_set_meta_raw(x,y,z,7);
        else if (meta>0) flat_set_meta_raw(x,y,z,meta-1);
        else if (above!=BLOCK_CROPS && above!=BLOCK_MELON_STEM && above!=BLOCK_PUMPKIN_STEM)
            flat_set_block(x,y,z,BLOCK_DIRT);
    } else if (id==BLOCK_CACTUS || id==BLOCK_REEDS) {
        if (above || y>=FLAT_WORLD_Y_MAX ||
            (flat_get_block(x,y-1,z)==id && flat_get_block(x,y-2,z)==id)) return;
        if (meta==15) flat_set_block(x,y+1,z,id);
        /* Growth can notify an unsupported root and remove the whole stack.
           Reset age only on a surviving plant. The reset itself notifies
           the new tip, which breaks beside a solid block (cactus farms). */
        if (flat_get_block(x,y,z)==id) {
            flat_set_meta_raw(x,y,z,(meta+1)&15);
            update_column_plant_neighbors(x,y,z);
        }
    } else if (id==BLOCK_NETHER_WART) {
        if (meta<3 && g_current_dimension==PEX_DIM_NETHER && !jr_next_int_bound(r,10))
            flat_set_meta_raw(x,y,z,meta+1);
    } else if (id==BLOCK_GRASS || id==BLOCK_MYCELIUM) {
        int light=flat_combined_light(x,y+1,z);
        if (light<4 && flat_light_opacity_for_id(above)>2) flat_set_block(x,y,z,BLOCK_DIRT);
        else if (light>=9) for (int i=0;i<4;i++) {
            int a=x+jr_next_int_bound(r,3)-1;
            int h=y+jr_next_int_bound(r,5)-3;
            int b=z+jr_next_int_bound(r,3)-1;
            if (flat_get_block(a,h,b)==BLOCK_DIRT && flat_combined_light(a,h+1,b)>=4 &&
                flat_light_opacity_for_id(flat_get_block(a,h+1,b))<=2) flat_set_block(a,h,b,id);
        }
    } else {
        if (flat_combined_light(x,y+1,z)<9 || !fire_region_ready(x,z,1)) return;
        if (id==BLOCK_CROPS && meta>=7) return;
        if (jr_next_int_bound(r,(int)(25.f/crop_growth_rate(x,y,z,id))+1)) return;
        if (meta<7) {
            flat_set_meta_raw(x,y,z,meta+1);
            return;
        }
        int fruit=id==BLOCK_MELON_STEM ? BLOCK_MELON : BLOCK_PUMPKIN;
        const int dx[]={-1,1,0,0},dz[]={0,0,-1,1};
        for (int i=0;i<4;i++) if (flat_get_block(x+dx[i],y,z+dz[i])==fruit) return;
        int dir=jr_next_int_bound(r,4);
        x+=dx[dir]; z+=dz[dir];
        int soil=flat_get_block(x,y-1,z);
        if (!flat_get_block(x,y,z) && (soil==BLOCK_FARMLAND || soil==BLOCK_DIRT || soil==BLOCK_GRASS))
            flat_set_block(x,y,z,fruit);
    }
}
