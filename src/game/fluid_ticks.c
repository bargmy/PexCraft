/* Local updates keep absolute coordinates across terrain window shifts.
   The discovery pass handles loaded chunks and overflow one slice at a time. */
#if defined(PEX_PLATFORM_PSP)
enum { FLUID_TICK_MAX=1024 };
#else
enum { FLUID_TICK_MAX=8192 };
#endif
typedef struct { int x,y,z,due,id; } FluidTickCell;
static FluidTickCell fluid_pending[FLUID_TICK_MAX];
static unsigned short fluid_head[FLUID_TICK_MAX],fluid_next[FLUID_TICK_MAX];
static int fluid_count;

static void fluid_reset(void) {
    memset(fluid_head,0,sizeof(fluid_head));
    fluid_count=0;
}

static unsigned fluid_bucket(int x,int y,int z) {
    return ((unsigned)x*73856093u ^ (unsigned)y*19349663u ^ (unsigned)z*83492791u)%FLUID_TICK_MAX;
}

static void fluid_enqueue(FluidTickCell t) {
    unsigned bucket=fluid_bucket(t.x,t.y,t.z);
    fluid_next[fluid_count]=fluid_head[bucket];
    fluid_pending[fluid_count++]=t;
    fluid_head[bucket]=(unsigned short)fluid_count;
}

static void fluid_schedule_at(int x,int y,int z,int id,int due) {
    if (g_mp_connected || (id!=BLOCK_WATER && id!=BLOCK_LAVA)) return;
    unsigned bucket=fluid_bucket(x,y,z);
    for (int link=fluid_head[bucket];link;link=fluid_next[link-1]) {
        FluidTickCell *t=&fluid_pending[link-1];
        if (t->x!=x || t->y!=y || t->z!=z) continue;
        if (t->id!=id || due<t->due) { t->due=due; t->id=id; }
        return;
    }
    if (fluid_count<FLUID_TICK_MAX) fluid_enqueue((FluidTickCell){x,y,z,due,id});
}

static void fluid_schedule(int x,int y,int z,int id) {
    fluid_schedule_at(x,y,z,id,g_ingame_ticks+(id==BLOCK_WATER ? 5 : 30));
}

static int fluid_ready(FluidTickCell *ready,int limit,int x0,int x1,int y0,int y1,int z0,int z1) {
    int count=fluid_count,n=0;
    if (!count) return 0;
    fluid_reset();
    for (int i=0;i<count;i++) {
        FluidTickCell t=fluid_pending[i];
        if (t.x<x0 || t.x>x1 || t.y<y0 || t.y>y1 || t.z<z0 || t.z>z1) { fluid_enqueue(t); continue; }
        if (t.due<=g_ingame_ticks && n<limit) ready[n++]=t;
        else fluid_enqueue(t);
    }
    return n;
}
