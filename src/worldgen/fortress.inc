/* Release fortress layout. Bounds include both endpoints. The same layout
   drives terrain and monster eligibility without inspecting player blocks. */
enum { NF_BRIDGE,NF_JUNCTION,NF_CROSS,NF_STAIRS,NF_THRONE,NF_GATE,
       NF_HALL,NF_INTERSECTION,NF_RIGHT,NF_LEFT,NF_DESCENT,NF_BALCONY,NF_FARM,NF_END };
typedef struct { int offset,base,width,height,length,weight,limit,repeat; } FortRule;
static const FortRule fort_rules[]={
    {1,3,5,10,19,30,0,1},{8,3,19,10,19,10,4,0},{2,0,7,9,7,10,4,0},
    {2,0,7,11,7,10,3,0},{2,0,7,8,9,5,2,0},{5,3,13,14,13,5,1,0},
    {1,0,5,7,5,25,0,1},{1,0,5,7,5,15,5,0},{1,0,5,7,5,5,10,0},
    {1,0,5,7,5,5,10,0},{1,7,5,14,10,10,3,1},{3,0,9,7,9,7,2,0},
    {5,3,13,14,13,5,2,0},{1,3,5,10,8,0,0,0}
};
typedef struct { int dir,x,y,z,X,Y,Z,kind,depth,seed; } FortPiece;
typedef struct {
    FortPiece p[512];
    int n,queue[512],waiting,used[NF_END],last;
    JavaRandom rng;
} Fortress;

static int fort_candidate(Fortress *f,int kind,int dir,int x,int y,int z,int depth,int discard) {
    const FortRule *r=fort_rules+kind;
    int a=x-(dir&1 ? (dir==1 ? r->length-1 : 0) : r->offset);
    int b=z-(dir&1 ? r->offset : (dir==2 ? r->length-1 : 0));
    int h=y-r->base;
    if (h<=10 || f->n>=ARRAY_COUNT(f->p)) return 0;
    FortPiece next={dir,a,h,b,a+(dir&1?r->length:r->width)-1,h+r->height-1,
                    b+(dir&1?r->width:r->length)-1,kind,depth,0};
    for (int i=0;i<f->n;i++) {
        FortPiece *p=f->p+i;
        if (p->x<=next.X && p->X>=a && p->y<=next.Y && p->Y>=h && p->z<=next.Z && p->Z>=b) return 0;
    }
    if (kind==NF_END) next.seed=jr_next_int(&f->rng);
    if (!discard) {
        f->queue[f->waiting++]=f->n;
        f->p[f->n++]=next;
    }
    return 1;
}

static void fort_link(Fortress *f,FortPiece *p,int side,int offset,int dy,int indoor) {
    int dir=side==0 ? p->dir : (p->dir&1 ? (side<0?2:0) : (side<0?1:3));
    int x=dir==1?p->x-1:dir==3?p->X+1:p->x+offset;
    int z=dir==2?p->z-1:dir==0?p->Z+1:p->z+offset;
    int y=p->y+dy,depth=p->depth+1;
    int outside_radius=abs(x-f->p->x)>112 || abs(z-f->p->z)>112;
    int first=indoor?NF_HALL:NF_BRIDGE,limit=indoor?NF_END:NF_HALL;
    int total=0,limited=0;
    for (int i=first;i<limit;i++) {
        const FortRule *r=fort_rules+i;
        if (r->limit && f->used[i]>=r->limit) continue;
        total+=r->weight;
        limited+=r->limit;
    }
    for (int trial=0;!outside_radius && limited && depth<=30 && trial<5;trial++) {
        int ticket=jr_next_int_bound(&f->rng,total);
        for (int i=first;i<limit;i++) {
            const FortRule *r=fort_rules+i;
            if (r->limit && f->used[i]>=r->limit) continue;
            if ((ticket-=r->weight)>=0) continue;
            if (i==f->last && !r->repeat) break;
            if (!fort_candidate(f,i,dir,x,y,z,depth,0)) continue;
            f->used[i]++;
            f->last=i;
            return;
        }
    }
    fort_candidate(f,NF_END,dir,x,y,z,depth,outside_radius);
}

static int fort_layout(Fortress *f,int64_t seed,int a,int b) {
    f->n=f->waiting=0;
    f->last=-1;
    memset(f->used,0,sizeof(f->used));
    JavaRandom *r=&f->rng;
    jr_set_seed(r,seed^(int32_t)((uint32_t)a^((uint32_t)b<<4)));
    jr_next_int(r);
    if (jr_next_int_bound(r,3)) return 0;
    int x=(a*16+4+jr_next_int_bound(r,8))*16+2;
    int z=(b*16+4+jr_next_int_bound(r,8))*16+2;
    f->p[f->n++]=(FortPiece){jr_next_int_bound(r,4),x,64,z,x+18,73,z+18,NF_JUNCTION,0,0};
    f->queue[f->waiting++]=0;
    int low=64,high=73;
    while (f->waiting) {
        int q=f->n==1 ? 0 : jr_next_int_bound(r,f->waiting);
        FortPiece *p=f->p+f->queue[q];
        --f->waiting;
        memmove(f->queue+q,f->queue+q+1,(f->waiting-q)*sizeof(int));
        if (p->y<low) low=p->y;
        if (p->Y>high) high=p->Y;
        const FortRule *rule=fort_rules+p->kind;
        int offset=rule->offset;
        switch (p->kind) {
        case NF_BRIDGE: case NF_HALL: case NF_DESCENT:
            fort_link(f,p,0,offset,p->kind==NF_BRIDGE?3:0,p->kind!=NF_BRIDGE);
            break;
        case NF_JUNCTION: case NF_CROSS: case NF_INTERSECTION:
            for (int i=0;i<3;i++) fort_link(f,p,i==1?-1:i==2?1:0,offset,rule->base,p->kind==NF_INTERSECTION);
            break;
        case NF_STAIRS: fort_link(f,p,1,2,6,0); break;
        case NF_GATE: case NF_FARM:
            fort_link(f,p,0,5,3,1);
            if (p->kind==NF_FARM) fort_link(f,p,0,5,11,1);
            break;
        case NF_LEFT: case NF_RIGHT: fort_link(f,p,p->kind==NF_LEFT?-1:1,1,0,1); break;
        case NF_BALCONY:
            offset=p->dir==1 || p->dir==2 ? 5 : 1;
            for (int i=-1;i<=1;i+=2) fort_link(f,p,i,offset,0,jr_next_int_bound(r,8)>0);
            break;
        }
    }
    int slack=22-(high-low);
    int shift=48-low+(slack>1 ? jr_next_int_bound(r,slack) : 0);
    for (int i=0;i<f->n;i++) { f->p[i].y+=shift; f->p[i].Y+=shift; }
    return f->n;
}

typedef struct { unsigned char *blocks,*meta; int cx,cz; } FortChunk;

static void fort_column(FortChunk *c,int x,int z,int lo,int hi,int id,int meta) {
    if (x<0 || x>=16 || z<0 || z>=16) return;
    if (lo<0) lo=0;
    for (int y=lo;y<=hi && y<128;y++) {
        int i=chunk_index(x,y,z);
        c->blocks[i]=(unsigned char)id;
        if (c->meta) set_nibble(c->meta,i,meta);
    }
}

static void fort_draw(FortChunk *c,const FortPiece *p) {
    int k=p->kind,w=fort_rules[k].width,len=fort_rules[k].length;
    int brick=BLK_NETHER_BRICK,fence=BLK_NETHER_BRICK_FENCE;
    int broken[5][6]={{0}};
    if (k==NF_END) {
        JavaRandom r; jr_set_seed(&r,p->seed);
        for (int u=0;u<5;u++) for (int i=3;i<=4;i++) broken[u][i]=jr_next_int_bound(&r,8);
        broken[0][5]=jr_next_int_bound(&r,8); broken[4][5]=jr_next_int_bound(&r,8);
        for (int u=0;u<5;u++) broken[u][2]=jr_next_int_bound(&r,5);
        for (int u=0;u<5;u++) for (int i=0;i<2;i++) broken[u][i]=jr_next_int_bound(&r,3);
    }
    for (int u=0;u<w;u++) for (int v=0;v<len;v++) {
        int x=(p->dir==1?p->X-v:p->x+(p->dir==3?v:u))-c->cx*16;
        int z=(p->dir==2?p->Z-v:p->z+(p->dir==0?v:u))-c->cz*16;
        if ((unsigned)x>=16 || (unsigned)z>=16) continue;
        int a=u<w-1-u?u:w-1-u,b=v<len-1-v?v:len-1-v;
        int support=1;
#define NF_FILL(lo,hi,id) fort_column(c,x,z,p->y+(lo),p->y+(hi),id,0)
        if (k==NF_END) {
            for (int h=0;h<=5;h++)
                if ((h<5 || !a) && v<=broken[u][h]) NF_FILL(h,h,brick);
            continue;
        }
        if (k==NF_BRIDGE || k==NF_JUNCTION) {
            if (k==NF_JUNCTION) {
                if (a<7 && b<7) continue;
                if (a<b) { int tmp=a; a=b; b=tmp; }
                a-=7;
            }
            support=b<=2;
            NF_FILL(b<=3?0:b<=5?2:3,4,brick);
            if (a) NF_FILL(5,7,BLK_AIR);
            else {
                NF_FILL(5,5,brick);
                if (k==NF_BRIDGE && (b==1 || b==4)) NF_FILL(b==1?1:3,4,fence);
            }
        } else if (k==NF_GATE || k==NF_FARM) {
            support=(a>=4 && b<3) || (b>=4 && a<3);
            NF_FILL((a>=4 || b>=4) ? (a<=3 || b<=3 ? 0 : 2) : 3,4,brick);
            NF_FILL(5,13,BLK_AIR);
            if (a<=1 || b<=1) {
                NF_FILL(5,12,brick);
                if (a>=5) NF_FILL(5,8,BLK_AIR);
                if (a==1 && b>=3 && (v&1)) NF_FILL(7,8,fence);
                if (k==NF_GATE && !v && a>=5) NF_FILL(8,8,fence);
                if ((!a && (v&1)) || (!b && (u&1))) NF_FILL(10,11,fence);
                if (!a || !b) NF_FILL(13,13,(u+v)&1?brick:fence);
            } else NF_FILL(11,12,brick);
            if (k==NF_GATE && abs(u-6)<=1 && abs(v-6)<=1) {
                NF_FILL(5,5,brick);
                if (u==6 && v==6) { NF_FILL(0,0,brick); NF_FILL(1,4,BLK_AIR); NF_FILL(5,5,BLK_LAVA); }
            }
            if (k==NF_FARM && (a==3 || a==4) && b>=4) {
                NF_FILL(4,4,BLK_SOUL_SAND); NF_FILL(5,5,BLK_NETHER_WART);
            }
            if (k==NF_FARM && a>=2 && a<=4 && b>=2) {
                if (a==2 || (a==3 && b<4)) NF_FILL(5,5,brick);
                if (a==4 && b<4) {
                    int facing=(p->dir&1 ? 2 : 0)+(u==4);
                    fort_column(c,x,z,p->y+5,p->y+5,BLK_NETHER_BRICK_STAIRS,facing);
                }
            }
            if (k==NF_FARM && a>=5 && v>=4) {
                if (v==12) NF_FILL(13,13,BLK_AIR);
                else {
                    int h=v+1;
                    if (v<=10) NF_FILL(v>=9?8:5,h-1,brick);
                    if (v>=5 && v<=10) NF_FILL(h+1,h+4,BLK_AIR);
                    if (v==7 && a==5) NF_FILL(6,7,fence);
                    static const int up[]={2,1,3,0};
                    fort_column(c,x,z,p->y+h,p->y+h,BLK_NETHER_BRICK_STAIRS,up[p->dir]);
                }
            }
        } else if (k==NF_THRONE) {
            if (v<8) NF_FILL(2,7,BLK_AIR);
            if (a && v<8) NF_FILL(0,v<3?v+1:4,brick);
            if (a==1 && v<4) NF_FILL(2,v<2?4:5,brick);
            if ((!a && v>=3) || v==8) {
                NF_FILL(5,5,brick);
                NF_FILL(6,v==8 && a ? (a>=2?8:7) : 6,fence);
            }
            if (a==1 && v==3) NF_FILL(6,6,fence);
            if (u==3 && v==5) NF_FILL(5,5,BLK_MOB_SPAWNER);
            support=v<7;
        } else if (k==NF_STAIRS || k==NF_CROSS) {
            NF_FILL(0,1,brick); NF_FILL(2,k==NF_STAIRS?10:7,BLK_AIR);
            if (k==NF_CROSS && (!a || !b)) {
                NF_FILL(6,6,brick);
                if (a<2 && b<2) NF_FILL(2,5,brick);
                else NF_FILL(5,5,fence);
            } else if (k==NF_STAIRS) {
                if (!a || v==6 || (!v && a<2)) NF_FILL(2,8,brick);
                if (!a && b>=2 && !(u==6 && v==3)) NF_FILL(3,5,fence);
                if (!v && a>=2) { NF_FILL(5,5,fence); NF_FILL(6,8,brick); }
                if (v==1 && a) NF_FILL(7,7,brick);
                if (v==5 && a) NF_FILL(2,7-u,brick);
                if (v>=2 && v<=4 && u>=1) NF_FILL(7,7,brick);
                if (u==6 && b>=2) NF_FILL(8,10,BLK_AIR);
            }
        } else if (k==NF_DESCENT) {
            int floor=v<7?7-v:1,roof=14-v;
            if (roof>13) roof=13;
            if (roof<floor+5) roof=floor+5;
            NF_FILL(0,roof,brick);
            if (a) {
                NF_FILL(floor+1,roof-1,BLK_AIR);
                static const int down[]={3,0,2,1};
                if (v<=6) fort_column(c,x,z,p->y+floor+1,p->y+floor+1,BLK_NETHER_BRICK_STAIRS,down[p->dir]);
            } else if (!(v&1)) NF_FILL(floor+2,floor+3,fence);
        } else if (k==NF_BALCONY) {
            NF_FILL(0,1,brick); NF_FILL(2,5,BLK_AIR);
            if (v<=5) NF_FILL(6,6,brick);
            if ((!v && a<=2) || (!a && (v==4 || v==5))) NF_FILL(2,5,brick);
            if (!v && a==1) NF_FILL(3,4,fence);
            if (v>=4) NF_FILL(2,2,brick);
            if (v==8 || (!a && v>=6)) NF_FILL(3,3,fence);
            if (a==1 || a==2) {
                if (v==4) NF_FILL(1,2,BLK_AIR);
                if (v==5) { NF_FILL(3,5,brick); if (a==1) NF_FILL(4,5,fence); }
            }
            support=v<=5;
        } else {
            NF_FILL(0,6,brick);
            int wall=(!a && !b) || (!a && k==NF_HALL) || (!u && k==NF_RIGHT) ||
                     (u==4 && k==NF_LEFT) || (v==4 && (k==NF_RIGHT || k==NF_LEFT));
            if (!wall) NF_FILL(2,5,BLK_AIR);
            else if ((u+v)&1) NF_FILL(3,4,fence);
        }
#undef NF_FILL
        if (support) for (int y=p->y-1;y>1;y--) {
            int id=get_block_local(c->blocks,x,y,z);
            if (id && !cv_is_liquid_id(id)) break;
            set_block_local(c->blocks,x,y,z,brick);
        }
    }
}

/* Every candidate starts 4..11 chunks into its region and can reach at
   most 112 blocks plus a final piece. Bound queries to nearby regions. */
static int fort_query(int64_t seed,int x,int y,int z,FortChunk *c) {
    int extent=c?15:0;
    int found=0;
    /* Only the simulation queries points. Terrain workers use private scratch. */
    static struct { int valid,a,b; int64_t seed; Fortress layout; } cache[16];
    Fortress *scratch=c ? malloc(sizeof(*scratch)) : NULL;
    if (c && !scratch) return 0;
    for (int a=wg_floor_div16(wg_floor_div16(x-144));a<=wg_floor_div16(wg_floor_div16(x+extent+144));a++)
    for (int b=wg_floor_div16(wg_floor_div16(z-144));b<=wg_floor_div16(wg_floor_div16(z+extent+144));b++) {
        Fortress *f=scratch;
        if (c) fort_layout(f,seed,a,b);
        else {
            int slot=(a&3)+4*(b&3);
            f=&cache[slot].layout;
            if (!cache[slot].valid || cache[slot].seed!=seed || cache[slot].a!=a || cache[slot].b!=b) {
                fort_layout(f,seed,a,b);
                cache[slot].seed=seed;
                cache[slot].a=a;
                cache[slot].b=b;
                cache[slot].valid=1;
            }
        }
        for (int i=0;i<f->n;i++) {
            FortPiece *p=f->p+i;
            if (p->X<x || p->x>x+extent || p->Z<z || p->z>z+extent) continue;
            if (c) fort_draw(c,p);
            else if (y>=p->y && y<=p->Y) { found=1; goto done; }
        }
    }
done:
    free(scratch);
    return found;
}
