/* StructureStrongholdPieces. Build the complete graph before clipping to a
   generation canvas. Geometry and decoration must not consume layout RNG. */
enum { SH_HALL,SH_PRISON,SH_LEFT,SH_RIGHT,SH_ROOM,SH_FLIGHT,SH_STAIRS,
       SH_CROSS,SH_CHEST,SH_LIBRARY,SH_PORTAL,SH_LINK,SH_START };
static const struct { int weight,limit,w,h,l,off,rise; } sh_rules[]={
    {40,0,5,5,7,1,1},{5,5,9,5,11,1,1},{20,0,5,5,5,1,1},{20,0,5,5,5,1,1},
    {10,6,11,7,11,4,1},{5,5,5,11,8,1,7},{5,5,5,11,5,1,7},{5,4,10,9,11,4,3},
    {5,4,5,5,7,1,1},{10,2,14,11,15,4,1},{20,1,11,8,16,4,1},{0,0,5,5,4,1,1},
    {0,0,5,11,5,1,7}
};
typedef struct {
    int x,y,z,X,Y,Z,kind,dir,depth,flags,door;
} StrongPiece;
#define SH_CAP 512
typedef struct {
    StrongPiece parts[SH_CAP];
    int pending[SH_CAP],n,left,counts[11],last,portal;
    JavaRandom rng;
} StrongPlan;

static int sh_intersection(const StrongPlan *p,StrongPiece b) {
    for (int i=0;i<p->n;i++) {
        const StrongPiece *a=&p->parts[i];
        if (a->x<=b.X && a->X>=b.x && a->y<=b.Y && a->Y>=b.y && a->z<=b.Z && a->Z>=b.z) return i;
    }
    return -1;
}

static StrongPiece sh_box(int k,int x,int y,int z,int d,int depth,int length) {
    int w=sh_rules[k].w;
    y-=sh_rules[k].rise;
    if (d&1) z-=sh_rules[k].off; else x-=sh_rules[k].off;
    if (d==1) x-=length-1;
    if (d==2) z-=length-1;
    return (StrongPiece){x,y,z,x+((d&1)?length:w)-1,y+sh_rules[k].h-1,
                         z+((d&1)?w:length)-1,k,d,depth,0,0};
}

static void sh_append(StrongPlan *p,StrongPiece a) {
    JavaRandom *r=&p->rng;
    if (a.kind<SH_PORTAL) a.door=jr_next_int_bound(r,5);
    if (a.kind==SH_HALL) {
        a.flags=jr_next_int_bound(r,2)==0;
        if (!jr_next_int_bound(r,2)) a.flags|=2;
    } else if (a.kind==SH_CROSS) {
        for (int i=0;i<3;i++) if (jr_next_int_bound(r,2)) a.flags|=1<<i;
        if (jr_next_int_bound(r,3)) a.flags|=8;
    } else if (a.kind==SH_ROOM) a.flags=jr_next_int_bound(r,5);
    if (a.kind==SH_PORTAL) p->portal=p->n;
    p->pending[p->left++]=p->n;
    p->parts[p->n++]=a;
}

static void sh_child(StrongPlan *p,const StrongPiece *a,int side,int offset,int dy) {
    int d=a->dir,x=a->x,y=a->y+dy,z=a->z,depth=a->depth+1;
    if (side) d=(d&1) ? (side<0 ? 2 : 0) : (side<0 ? 1 : 3);
    if (d&1) { z+=offset; x=d==1 ? x-1 : a->X+1; }
    else { x+=offset; z=d==2 ? z-1 : a->Z+1; }
    if (p->n>=SH_CAP || depth>51 || abs(x-p->parts[0].x)>112 || abs(z-p->parts[0].z)>112) return;
    if (a->kind==SH_START) {
        sh_append(p,sh_box(SH_CROSS,x,y,z,d,depth,11));
        return;
    }
    int total=0,limited=0;
    for (int k=0;k<11;k++) {
        if (sh_rules[k].limit && p->counts[k]>=sh_rules[k].limit) continue;
        total+=sh_rules[k].weight;
        limited|=sh_rules[k].limit;
    }
    if (!limited) return;
    for (int tries=0;tries<5;tries++) {
        int roll=jr_next_int_bound(&p->rng,total);
        for (int k=0;k<11;k++) {
            if (sh_rules[k].limit && p->counts[k]>=sh_rules[k].limit) continue;
            roll-=sh_rules[k].weight;
            if (roll>=0) continue;
            if (k==p->last || (k==SH_LIBRARY && depth<=4) || (k==SH_PORTAL && depth<=5)) break;
            StrongPiece b=sh_box(k,x,y,z,d,depth,sh_rules[k].l);
            if (b.y<=10) continue;
            if (sh_intersection(p,b)>=0) {
                if (k!=SH_LIBRARY) continue;
                b.Y=b.y+5;
                if (sh_intersection(p,b)>=0) continue;
            }
            p->last=k;
            if (k==SH_RIGHT) b.kind=SH_LEFT; /* ku inherits the oi factory. */
            p->counts[k]++;
            sh_append(p,b);
            return;
        }
    }
    StrongPiece b=sh_box(SH_LINK,x,y,z,d,depth,4);
    int hit=sh_intersection(p,b);
    if (hit<0 || p->parts[hit].y!=b.y || b.y<=1) return;
    for (int len=3;len>=1;len--) {
        StrongPiece t=sh_box(SH_LINK,x,y,z,d,depth,len-1), u=p->parts[hit];
        if (t.x>u.X || t.X<u.x || t.z>u.Z || t.Z<u.z) {
            sh_append(p,sh_box(SH_LINK,x,y,z,d,depth,len));
            break;
        }
    }
}

static void sh_expand(StrongPlan *p,StrongPiece *a) {
    int k=a->kind,rev=a->dir==1 || a->dir==2;
    if (k==SH_LEFT || k==SH_RIGHT) {
        sh_child(p,a,((a->dir>=2)==(k==SH_LEFT))?-1:1,1,1);
    } else if (k==SH_ROOM) {
        sh_child(p,a,0,4,1); sh_child(p,a,-1,4,1); sh_child(p,a,1,4,1);
    } else if (k==SH_CROSS) {
        sh_child(p,a,0,5,1);
        for (int i=0;i<4;i++) if (a->flags&(1<<i))
            sh_child(p,a,i<2?-1:1,(i&1)?7:1,((i&1)^rev)?5:3);
    } else if (k==SH_START || k<SH_LIBRARY) {
        sh_child(p,a,0,1,1);
        if (k==SH_HALL && (a->flags&1)) sh_child(p,a,-1,2,1);
        if (k==SH_HALL && (a->flags&2)) sh_child(p,a,1,2,1);
    }
}

static StrongPlan *sh_plan(long long seed,int cx,int cz) {
    StrongPlan *p=calloc(1,sizeof(*p));
    if (!p) return NULL;
    p->rng=worldgen_structure_random(seed,cx,cz);
    do {
        p->n=p->left=p->portal=0; p->last=-1;
        memset(p->counts,0,sizeof(p->counts));
        int x=cx*16+2,z=cz*16+2;
        StrongPiece start={x,64,z,x+4,74,z+4,SH_START,jr_next_int_bound(&p->rng,4),0,0,0};
        p->parts[p->n++]=start;
        sh_expand(p,&start);
        while (p->left) {
            int pick=jr_next_int_bound(&p->rng,p->left), index=p->pending[pick];
            p->left--;
            memmove(&p->pending[pick],&p->pending[pick+1],(p->left-pick)*sizeof(int));
            sh_expand(p,&p->parts[index]);
        }
        int lo=64,hi=74;
        for (int i=1;i<p->n;i++) {
            if (p->parts[i].y<lo) lo=p->parts[i].y;
            if (p->parts[i].Y>hi) hi=p->parts[i].Y;
        }
        int top=hi-lo+2;
        if (top<53) top+=jr_next_int_bound(&p->rng,53-top);
        for (int i=0;i<p->n;i++) { p->parts[i].y+=top-hi; p->parts[i].Y+=top-hi; }
    } while (!p->portal);
    return p;
}

static int sh_x(const StrongPiece *a,int x,int z) {
    return a->dir==1 ? a->X-z : a->x+(a->dir==3 ? z : x);
}
static int sh_z(const StrongPiece *a,int x,int z) {
    return a->dir==2 ? a->Z-z : a->z+((a->dir&1) ? x : z);
}
static void sh_set(GenCanvas *cv,const StrongPiece *a,int x,int y,int z,int id,int meta) {
    struct_set(cv,sh_x(a,x,z),a->y+y,sh_z(a,x,z),id,meta);
}
static void sh_fill(GenCanvas *cv,const StrongPiece *a,int x,int y,int z,int X,int Y,int Z,int id) {
    for (int j=y;j<=Y;j++) for (int k=z;k<=Z;k++) for (int i=x;i<=X;i++)
        sh_set(cv,a,i,j,k,id,0);
}

static void sh_portal(GenCanvas *cv,const StrongPiece *a,JavaRandom *r) {
    for (int side=0;side<2;side++) {
        int x=side?9:1;
        sh_fill(cv,a,x,6,1,x,6,14,BLK_STONE_BRICK);
        sh_fill(cv,a,2,6,side?14:1,8,6,side?14:1,BLK_STONE_BRICK);
        sh_fill(cv,a,side?8:1,1,1,side?9:2,1,4,BLK_STONE_BRICK);
        sh_fill(cv,a,x,1,1,x,1,3,BLK_LAVA);
        for (int z=3;z<14;z+=2) sh_fill(cv,a,side*10,3,z,side*10,4,z,BLK_IRON_BARS);
    }
    for (int x=2;x<9;x+=2) sh_fill(cv,a,x,3,15,x,4,15,BLK_IRON_BARS);
    sh_fill(cv,a,3,1,8,7,1,12,BLK_STONE_BRICK);
    sh_fill(cv,a,4,1,9,6,1,11,BLK_LAVA);
    static const int stairs[]={2,1,3,0};
    for (int y=1;y<=3;y++) {
        sh_fill(cv,a,4,y,4+y,6,y,7,BLK_STONE_BRICK);
        for (int x=4;x<=6;x++) sh_set(cv,a,x,y,y+3,BLK_STONE_BRICK_STAIRS,stairs[a->dir]);
    }
    for (int side=0;side<4;side++) for (int i=0;i<3;i++) {
        int x=side<2 ? 4+i : side==2 ? 3 : 7;
        int z=side<2 ? 8+side*4 : 9+i;
        int face=side<2 ? a->dir : (a->dir&1) ? 0 : 3;
        if (side&1) face^=2;
        sh_set(cv,a,x,3,z,BLK_END_PORTAL_FRAME,face+(jr_next_float(r)>.9f ? 4 : 0));
    }
    sh_set(cv,a,5,3,6,BLK_MOB_SPAWNER,SPAWN_SILVERFISH);
}

static void sh_library(GenCanvas *cv,const StrongPiece *a,JavaRandom *r) {
    int tall=a->Y-a->y>5;
    for (int z=1;z<=13;z++) {
        int post=(z-1)%4==0;
        for (int x=1;x<=12;x+=11) {
            sh_fill(cv,a,x,1,z,x,4,z,post?BLK_WOOD_PLANKS:BLK_BOOKSHELF);
            if (post) sh_set(cv,a,x==1?2:11,3,z,BLK_TORCH,x==1?1:2);
            if (tall) sh_fill(cv,a,x,6,z,x,9,z,post?BLK_WOOD_PLANKS:BLK_BOOKSHELF);
        }
        if (!(z&1)) for (int x=3;x<=9;x+=3) sh_fill(cv,a,x,1,z,x+1,3,z,BLK_BOOKSHELF);
        for (int x=2;x<=11;x++) if (jr_next_float(r)<.07f) sh_set(cv,a,x,4,z,BLK_WEB,0);
    }
    sh_set(cv,a,3,3,5,BLK_CHEST,LOOT_LIBRARY);
    if (!tall) return;
    for (int x=1;x<=12;x++) for (int z=1;z<=13;z++) {
        if (x<=3 || x>=10 || z<=3 || z>=11) sh_set(cv,a,x,5,z,BLK_WOOD_PLANKS,0);
        if (((x==3 || x==10) && z>=3 && z<=11) || ((z==3 || z==11) && x>=3 && x<=10))
            sh_set(cv,a,x,6,z,BLK_FENCE,0);
    }
    static const int ladder[]={2,5,3,4};
    for (int y=1;y<=7;y++) sh_set(cv,a,10,y,13,BLK_LADDER,ladder[a->dir]);
    sh_set(cv,a,12,8,1,BLK_AIR,0);
    sh_set(cv,a,12,7,1,BLK_CHEST,LOOT_LIBRARY);
}

static void sh_build(GenCanvas *cv,const StrongPiece *a,JavaRandom *r) {
    int k=a->kind, length=((a->dir&1)?a->X-a->x:a->Z-a->z)+1;
    struct_hollow_box_random_stone(cv,r,a->x,a->y,a->z,a->X,a->Y,a->Z);
    int x0=sh_rules[k].off, y0=sh_rules[k].rise;
    sh_fill(cv,a,x0,y0,0,x0+2,y0+2,0,BLK_AIR);
    int door=k==SH_PORTAL ? 3 : a->door;
    if (door>=2) {
        int bars=door==3 ? BLK_IRON_BARS : BLK_STONE_BRICK;
        for (int x=x0;x<=x0+2;x++) for (int y=y0;y<=y0+2;y++)
            if (x!=x0+1 || y==y0+2) sh_set(cv,a,x,y,0,bars,0);
        if (door!=3) {
            int id=door==2 ? BLK_WOOD_DOOR : BLK_IRON_DOOR;
            sh_set(cv,a,x0+1,y0,0,id,(a->dir+1)&3);
            sh_set(cv,a,x0+1,y0+1,0,id,8);
            if (door==4) {
                static const int face[]={3,2,4,1};
                sh_set(cv,a,x0+2,y0+1,1,77,face[a->dir]);
                sh_set(cv,a,x0+2,y0+1,-1,77,face[a->dir^2]);
            }
        }
    }
    if (k==SH_PORTAL) { sh_portal(cv,a,r); return; }
    if (k==SH_LIBRARY) { sh_library(cv,a,r); return; }
    if (k==SH_LEFT || k==SH_RIGHT) {
        int x=a->dir>=2 ? 0 : 4;
        sh_fill(cv,a,x,1,1,x,3,3,BLK_AIR);
        return;
    }
    int out=k==SH_ROOM ? 4 : k==SH_CROSS ? 5 : 1;
    sh_fill(cv,a,out,1,length-1,out+2,3,length-1,BLK_AIR);
    if (k==SH_START || k==SH_STAIRS) {
        static const int steps[][4]={
            {2,6,1,0},{1,5,1,0},{1,6,1,1},{1,5,2,0},{1,4,3,0},{1,5,3,1},
            {2,4,3,0},{3,3,3,0},{3,4,3,1},{3,3,2,0},{3,2,1,0},{3,3,1,1},
            {2,2,1,0},{1,1,1,0},{1,2,1,1},{1,1,2,0},{1,1,3,1}};
        for (unsigned i=0;i<sizeof(steps)/sizeof(*steps);i++)
            sh_set(cv,a,steps[i][0],steps[i][1],steps[i][2],steps[i][3]?BLK_SLAB:BLK_STONE_BRICK,0);
    } else if (k==SH_FLIGHT) {
        static const int down[]={3,0,2,1};
        for (int z=1;z<=6;z++) for (int x=1;x<=3;x++) {
            sh_set(cv,a,x,7-z,z,BLK_COBBLE_STAIRS,down[a->dir]);
            if (z<6) sh_set(cv,a,x,6-z,z,BLK_STONE_BRICK,0);
        }
    } else if (k==SH_HALL) {
        if (a->flags&1) sh_fill(cv,a,0,1,2,0,3,4,BLK_AIR);
        if (a->flags&2) sh_fill(cv,a,4,1,2,4,3,4,BLK_AIR);
        for (int z=1;z<=5;z+=4) for (int x=1;x<=3;x+=2)
            if (jr_next_float(r)<.1f) sh_set(cv,a,x,2,z,BLK_TORCH,x==1?1:2);
    } else if (k==SH_CHEST) {
        sh_fill(cv,a,3,1,2,3,1,4,BLK_STONE_BRICK);
        sh_set(cv,a,3,2,3,BLK_CHEST,g_java_terrain>=2 ? LOOT_HALL : LOOT_LIBRARY);
    } else if (k==SH_PRISON) {
        sh_fill(cv,a,4,1,1,4,3,9,BLK_IRON_BARS);
        for (int z=1;z<=9;z+=2) if (z!=5)
            sh_fill(cv,a,4,1,z,4,3,z,BLK_STONE_BRICK);
        sh_fill(cv,a,5,1,5,7,3,5,BLK_IRON_BARS);
        for (int z=2;z<=8;z+=6) {
            sh_set(cv,a,4,1,z,BLK_IRON_DOOR,(a->dir&1)?1:0);
            sh_set(cv,a,4,2,z,BLK_IRON_DOOR,8);
        }
    } else if (k==SH_ROOM) {
        for (int x=0;x<=10;x+=10) sh_fill(cv,a,x,1,4,x,3,6,BLK_AIR);
        if (a->flags==0) {
            sh_fill(cv,a,5,1,5,5,3,5,BLK_STONE_BRICK);
            sh_set(cv,a,5,4,5,BLK_TORCH,5);
        } else if (a->flags==1) {
            for (int x=3;x<=7;x++) for (int z=3;z<=7;z++)
                if (x==3 || x==7 || z==3 || z==7) sh_set(cv,a,x,1,z,BLK_STONE_BRICK,0);
            sh_fill(cv,a,5,1,5,5,3,5,BLK_STONE_BRICK);
            sh_set(cv,a,5,4,5,BLK_WATER,0);
        } else if (a->flags==2) {
            sh_fill(cv,a,1,3,1,9,3,3,BLK_WOOD_PLANKS);
            sh_set(cv,a,3,4,2,BLK_CHEST,g_java_terrain>=2 ? LOOT_CROSS : LOOT_LIBRARY);
        }
    } else if (k==SH_CROSS) {
        for (int i=0;i<4;i++) if (a->flags&(1<<i)) {
            int x=i<2?0:9, z=i&1?7:1, y=i&1?5:3;
            sh_fill(cv,a,x,y,z,x,y+2,z+2,BLK_AIR);
        }
        sh_fill(cv,a,1,2,1,8,2,6,BLK_STONE_BRICK);
        for (int x=4;x<=8;x+=4) {
            sh_fill(cv,a,x,1,5,x,4,9,BLK_STONE_BRICK);
            sh_fill(cv,a,x,5,7,x,5,9,BLK_SLAB);
        }
        sh_fill(cv,a,1,4,7,3,4,9,BLK_STONE_BRICK);
        sh_fill(cv,a,1,3,5,3,3,6,BLK_STONE_BRICK);
        sh_fill(cv,a,1,3,4,3,3,4,BLK_SLAB);
        sh_fill(cv,a,1,4,6,3,4,6,BLK_SLAB);
        sh_fill(cv,a,5,1,7,7,1,8,BLK_STONE_BRICK);
        sh_fill(cv,a,5,1,9,7,1,9,BLK_SLAB);
        sh_fill(cv,a,5,2,7,7,2,7,BLK_SLAB);
        sh_fill(cv,a,5,5,7,7,5,9,BLK_DOUBLE_SLAB);
        static const int torch[]={4,1,3,2};
        sh_set(cv,a,6,5,6,BLK_TORCH,torch[a->dir]);
    }
}

static void struct_place_stronghold(GenCanvas *cv,long long seed,int cx,int cz) {
    StrongPlan *p=sh_plan(seed,cx,cz);
    if (!p) return;
    for (int i=0;i<p->n;i++) {
        StrongPiece *a=&p->parts[i];
        if (a->X+1<cv->minCx*16 || a->x-1>=(cv->minCx+cv->chunks)*16 ||
            a->Z+1<cv->minCz*16 || a->z-1>=(cv->minCz+cv->chunks)*16) continue;
        JavaRandom r=worldgen_structure_random(seed,a->x,a->z);
        sh_build(cv,a,&r);
    }
    free(p);
}
