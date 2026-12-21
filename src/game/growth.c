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
    if (id==BLOCK_FARMLAND) {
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
