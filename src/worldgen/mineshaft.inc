/* A layout is built once per source chunk. Population clips its pieces to
   the 16x16 decoration window, including the eight-block offset. */
enum { MINE_ROOM, MINE_TUNNEL, MINE_STAIRS, MINE_CROSS };
typedef struct {
    MinePiece *pieces;
    int count, capacity;
    JavaRandom random;
} MineLayout;

static int mine_intersects(VillageBox125 a, VillageBox125 b) {
    return a.minX <= b.maxX && a.maxX >= b.minX &&
           a.minY <= b.maxY && a.maxY >= b.minY &&
           a.minZ <= b.maxZ && a.maxZ >= b.minZ;
}

static int mine_append(MineLayout *m, MinePiece p) {
    if (m->count == m->capacity) {
        int capacity = m->capacity ? m->capacity * 2 : 32;
        MinePiece *next = realloc(m->pieces, sizeof(*next) * capacity);
        if (!next) return 0;
        m->pieces = next;
        m->capacity = capacity;
    }
    m->pieces[m->count++] = p;
    return 1;
}

static void mine_branch(MineLayout *m, int x, int y, int z, int dir, int depth);

static void mine_exit(MineLayout *m, VillageBox125 b, int dir, int offset, int y, int depth) {
    int x = dir == 1 ? b.minX - 1 : dir == 3 ? b.maxX + 1 : b.minX + offset;
    int z = dir == 2 ? b.minZ - 1 : dir == 0 ? b.maxZ + 1 : b.minZ + offset;
    mine_branch(m,x,y,z,dir,depth);
}

static void mine_branch(MineLayout *m, int x, int y, int z, int dir, int depth) {
    VillageBox125 root = m->pieces[0].box;
    if (depth > 8 || abs(x-root.minX)>80 || abs(z-root.minZ)>80) return;
    JavaRandom *r = &m->random;
    int roll = jr_next_int_bound(r,100);
    int type = roll < 70 ? MINE_TUNNEL : roll < 80 ? MINE_STAIRS : MINE_CROSS;
    int length = type == MINE_TUNNEL ? 5*(2+jr_next_int_bound(r,3)) : type == MINE_STAIRS ? 9 : 5;
    int height = type == MINE_CROSS && jr_next_int_bound(r,4)==0 ? 7 : 3;
    int side = type == MINE_CROSS;
    int low = y - (type == MINE_STAIRS ? 5 : 0);
    VillageBox125 b;
    for (;;) {
        b = (VillageBox125){x,low,z,x,y+height-1,z};
        if (dir & 1) {
            b.minZ -= side;
            b.maxZ += 2+side;
            if (dir==1) b.minX -= length-1;
            else b.maxX += length-1;
        } else {
            b.minX -= side;
            b.maxX += 2+side;
            if (dir==2) b.minZ -= length-1;
            else b.maxZ += length-1;
        }
        int i=0;
        while (i<m->count && !mine_intersects(b,m->pieces[i].box)) ++i;
        if (i==m->count) break;
        if (type!=MINE_TUNNEL || (length-=5)<5) return;
    }
    MinePiece p = {.box=b,.type=type,.direction=dir};
    if (type==MINE_TUNNEL) {
        p.rails = jr_next_int_bound(r,3)==0;
        p.spiders = !p.rails && jr_next_int_bound(r,23)==0;
    }
    if (!mine_append(m,p)) return;
    ++depth;
    if (type==MINE_STAIRS) {
        mine_exit(m,b,dir,0,low,depth);
    } else if (type==MINE_CROSS) {
        static const int order[]={2,0,1,3};
        for (int i=0;i<4;i++) {
            int d=order[i];
            if (d!=(dir^2)) mine_exit(m,b,d,1,y,depth);
        }
        if (height==7) {
            static const int upper[]={2,1,3,0};
            for (int i=0;i<4;i++) if (jr_next(r,1))
                mine_exit(m,b,upper[i],1,y+4,depth);
        }
    } else {
        int next=jr_next_int_bound(r,4);
        int target=next<2 ? dir : (dir&1) ? (next==2 ? 2 : 0) : (next==2 ? 1 : 3);
        int offset=next>=2 && (dir==0 || dir==3) ? length-4 : 0;
        mine_exit(m,b,target,offset,y-1+jr_next_int_bound(r,3),depth);
        if (depth<8) for (int pos=3;pos+3<length;pos+=5) {
            int turn=jr_next_int_bound(r,5);
            if (turn<2) mine_exit(m,b,(dir&1) ? (turn?0:2) : (turn?3:1),pos,y,depth+1);
        }
    }
}

static MineLayout mine_layout(long long seed, int cx, int cz) {
    MineLayout m={0};
    m.random=worldgen_structure_random(seed,cx,cz);
    JavaRandom *r=&m.random;
    jr_next_int_bound(r,100);
    jr_next_int_bound(r,80);
    int x=cx*16+2,z=cz*16+2;
    int w=8+jr_next_int_bound(r,6);
    int h=5+jr_next_int_bound(r,6);
    int l=8+jr_next_int_bound(r,6);
    VillageBox125 room={x,50,z,x+w-1,49+h,z+l-1};
    if (!mine_append(&m,(MinePiece){.type=MINE_ROOM,.box=room})) return m;
    static const int sides[]={2,0,1,3};
    for (int i=0;i<4;i++) {
        int size=i<2?w:l;
        for (int offset=0;offset<size;offset+=4) {
            offset+=jr_next_int_bound(r,size);
            if (offset+3>size) break;
            mine_exit(&m,room,sides[i],offset,51+jr_next_int_bound(r,h-4),0);
        }
    }
    int bottom=50,top=room.maxY;
    for (int i=1;i<m.count;i++) {
        VillageBox125 b=m.pieces[i].box;
        if (b.minY<bottom) bottom=b.minY;
        if (b.maxY>top) top=b.maxY;
    }
    int ceiling=top-bottom+2;
    if (ceiling<53) ceiling+=jr_next_int_bound(r,53-ceiling);
    for (int i=0;i<m.count;i++) {
        m.pieces[i].box.minY+=ceiling-top;
        m.pieces[i].box.maxY+=ceiling-top;
    }
    return m;
}

static void mine_collect(TerrainProvider *tp, GenCanvas *cv, int cx, int cz) {
    MineLayout m=mine_layout(tp->worldSeed,cx,cz);
    VillageBox125 area={cv->minCx*16,0,cv->minCz*16,
        (cv->minCx+cv->chunks)*16-1,127,(cv->minCz+cv->chunks)*16-1};
    for (int i=0;i<m.count;i++) {
        if (!mine_intersects(area,m.pieces[i].box)) continue;
        if (tp->mineCount==tp->mineCapacity) {
            int cap=tp->mineCapacity ? tp->mineCapacity*2 : 32;
            MinePiece *next=realloc(tp->mines,cap*sizeof(*next));
            if (!next) break;
            tp->mines=next;
            tp->mineCapacity=cap;
        }
        tp->mines[tp->mineCount++]=m.pieces[i];
    }
    free(m.pieces);
}

static int mine_inside(VillageBox125 window, int x, int z) {
    return x>=window.minX && x<=window.maxX && z>=window.minZ && z<=window.maxZ;
}

static int mine_flooded(GenCanvas *cv, VillageBox125 b, VillageBox125 window) {
    for (int x=b.minX-1;x<=b.maxX+1;x++) for (int z=b.minZ-1;z<=b.maxZ+1;z++) {
        if (!mine_inside(window,x,z)) continue;
        for (int y=b.minY-1;y<=b.maxY+1;y++) {
            if (x>=b.minX && x<=b.maxX && z>=b.minZ && z<=b.maxZ && y>=b.minY && y<=b.maxY) continue;
            int id=canvas_get(cv,x,y,z);
            if (id>=BLK_WATER && id<=BLK_STILL_LAVA) return 1;
        }
    }
    return 0;
}

static void mine_carve(GenCanvas *cv, MinePiece p, VillageBox125 window) {
    VillageBox125 b=p.box;
    for (int x=b.minX;x<=b.maxX;x++) for (int z=b.minZ;z<=b.maxZ;z++) {
        if (!mine_inside(window,x,z)) continue;
        int low=b.minY,high=b.maxY;
        if (p.type==MINE_ROOM) {
            if (canvas_get(cv,x,low,z)) canvas_set(cv,x,low,z,BLK_DIRT);
            ++low;
            float dx=2.f*(x-b.minX)/(b.maxX-b.minX+1)-1.f;
            float dz=2.f*(z-b.minZ)/(b.maxZ-b.minZ+1)-1.f;
            high=low+2;
            for (int level=low+3;level<=b.maxY;level++) {
                float dy=(float)(level-low-3)/(b.maxY-low-2);
                if (dx*dx+dy*dy+dz*dz<=1.05f) high=level;
            }
        } else if (p.type==MINE_CROSS) {
            int edgeX=x==b.minX || x==b.maxX;
            int edgeZ=z==b.minZ || z==b.maxZ;
            if (edgeX && edgeZ) continue;
            int pillar=(x==b.minX+1 || x==b.maxX-1) && (z==b.minZ+1 || z==b.maxZ-1);
            if (pillar) {
                for (int y=low;y<=high;y++) canvas_set(cv,x,y,z,BLK_WOOD_PLANKS);
                continue;
            }
        } else {
            int distance=p.direction==0 ? z-b.minZ : p.direction==1 ? b.maxX-x :
                         p.direction==2 ? b.maxZ-z : x-b.minX;
            int step=distance<2 ? 0 : distance>6 ? 5 : distance-1;
            high=low+7-step;
            low+=5-step;
            if (distance>=2 && distance<=6) ++high;
        }
        for (int y=low;y<=high;y++) {
            if (p.type==MINE_CROSS && y==low+3 &&
                (x==b.minX || x==b.maxX || z==b.minZ || z==b.maxZ)) continue;
            canvas_set(cv,x,y,z,BLK_AIR);
        }
        if (p.type==MINE_CROSS && !canvas_get(cv,x,low-1,z))
            canvas_set(cv,x,low-1,z,BLK_WOOD_PLANKS);
    }
}

static void mine_position(MinePiece p, int across, int along, int *x, int *z) {
    VillageBox125 b=p.box;
    *x=p.direction==1 ? b.maxX-along : b.minX+(p.direction==3 ? along : across);
    *z=p.direction==2 ? b.maxZ-along : b.minZ+(p.direction==0 ? along : across);
}

static void mine_tunnel(GenCanvas *cv, MinePiece p, VillageBox125 window, JavaRandom *r, DungeonQuery *q) {
    VillageBox125 b=p.box;
    int length=1+((p.direction&1) ? b.maxX-b.minX : b.maxZ-b.minZ);
    int y=b.minY;
    for (int layer=0;layer<=2;layer++) for (int a=0;a<3;a++) for (int t=0;t<length;t++) {
        int x,z;
        mine_position(p,a,t,&x,&z);
        int clear=layer<2 || jr_next_float(r)<=.8f;
        if (clear && mine_inside(window,x,z)) canvas_set(cv,x,y+layer,z,BLK_AIR);
    }
    if (p.spiders) for (int layer=0;layer<2;layer++) for (int a=0;a<3;a++) for (int t=0;t<length;t++) {
        int x,z;
        mine_position(p,a,t,&x,&z);
        if (jr_next_float(r)<=.6f && mine_inside(window,x,z)) canvas_set(cv,x,y+layer,z,BLK_WEB);
    }
    for (int t=2;t<length;t+=5) {
        int beam=jr_next_int_bound(r,4)!=0;
        for (int a=0;a<3;a++) {
            int x,z;
            mine_position(p,a,t,&x,&z);
            if (!mine_inside(window,x,z)) continue;
            if (a!=1) {
                canvas_set(cv,x,y,z,BLK_FENCE);
                canvas_set(cv,x,y+1,z,BLK_FENCE);
            }
            if (beam || a!=1) canvas_set(cv,x,y+2,z,BLK_WOOD_PLANKS);
        }
        for (int i=0;i<10;i++) {
            int x,z;
            int offset=i<4?1:i<8?2:1;
            mine_position(p,i>=8?1:(i%2)*2,t+((i==9 || (i&2))?offset:-offset),&x,&z);
            if (jr_next_float(r)<(i<4?.1f:.05f) && mine_inside(window,x,z))
                canvas_set(cv,x,y+2,z,i<8?BLK_WEB:BLK_TORCH);
        }
        for (int i=0;i<2;i++) if (jr_next_int_bound(r,100)==0) {
            int x,z;
            mine_position(p,i?0:2,t+(i?1:-1),&x,&z);
            if (mine_inside(window,x,z)) {
                struct_set(cv,x,y,z,BLK_CHEST,LOOT_MINE);
                structure_chest_roll(r,LOOT_MINE,x,y,z,q);
            } else jr_next_int_bound(r,4);
        }
        if (p.spiders && t==2) {
            int x,z;
            mine_position(p,1,t-1+jr_next_int_bound(r,3),&x,&z);
            if (mine_inside(window,x,z)) struct_set(cv,x,y,z,BLK_MOB_SPAWNER,SPAWN_CAVE_SPIDER);
        }
    }
    for (int t=0;t<length;t++) for (int a=0;a<3;a++) {
        int x,z;
        mine_position(p,a,t,&x,&z);
        if (!mine_inside(window,x,z)) continue;
        if (!canvas_get(cv,x,y-1,z)) canvas_set(cv,x,y-1,z,BLK_WOOD_PLANKS);
        if (a==1 && p.rails && cv_is_solid_id(canvas_get(cv,x,y-1,z)) && jr_next_float(r)<.7f)
            struct_set(cv,x,y,z,BLK_RAILS,p.direction&1);
    }
}

static void mine_populate(TerrainProvider *tp, GenCanvas *cv, int x, int z, JavaRandom *r, DungeonQuery *q) {
    VillageBox125 window={x,0,z,x+15,127,z+15};
    for (int i=0;i<tp->mineCount;i++) {
        MinePiece p=tp->mines[i];
        if (!mine_intersects(p.box,window) || mine_flooded(cv,p.box,window)) continue;
        if (p.type==MINE_TUNNEL) mine_tunnel(cv,p,window,r,q);
        else mine_carve(cv,p,window);
    }
}
