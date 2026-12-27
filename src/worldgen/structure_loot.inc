typedef struct {
    int id, damage, minimum, maximum, weight;
} StructureLoot;

static void structure_loot(JavaRandom *r, int kind, WorldgenLootItem *slots) {
    static const StructureLoot mine[]={
        {265,0,1,5,10},{266,0,1,3,5},{331,0,4,9,5},{351,4,4,9,5},
        {264,0,1,2,3},{263,0,3,8,10},{297,0,1,3,15},{257,0,1,1,1},
        {66,0,4,8,1},{362,0,2,4,10},{361,0,2,4,10}
    };
    static const StructureLoot library[]={
        {340,0,1,3,20},{339,0,2,7,20},{358,0,1,1,1},{345,0,1,1,1}
    };
    static const StructureLoot hall[]={
        {368,0,1,1,10},{264,0,1,3,3},{265,0,1,5,10},{266,0,1,3,5},
        {331,0,4,9,5},{297,0,1,3,15},{260,0,1,3,15},{257,0,1,1,5},
        {267,0,1,1,5},{307,0,1,1,5},{306,0,1,1,5},{308,0,1,1,5},
        {309,0,1,1,5},{322,0,1,1,1}
    };
    static const StructureLoot cross[]={
        {265,0,1,5,10},{266,0,1,3,5},{331,0,4,9,5},{263,0,3,8,10},
        {297,0,1,3,15},{260,0,1,3,15},{257,0,1,1,1}
    };
    static const StructureLoot smith[]={
        {264,0,1,3,3},{265,0,1,5,10},{266,0,1,3,5},{297,0,1,3,15},
        {260,0,1,3,15},{257,0,1,1,5},{267,0,1,1,5},{307,0,1,1,5},
        {306,0,1,1,5},{308,0,1,1,5},{309,0,1,1,5},{49,0,3,7,5},{6,0,3,7,5}
    };
    const StructureLoot *table;
    int size, base=1, range=4;
    switch (kind) {
        case LOOT_MINE: table=mine; size=sizeof(mine)/sizeof(*mine); base=3; break;
        case LOOT_HALL: table=hall; size=sizeof(hall)/sizeof(*hall); base=2; range=2; break;
        case LOOT_CROSS: table=cross; size=sizeof(cross)/sizeof(*cross); break;
        case LOOT_SMITH: table=smith; size=sizeof(smith)/sizeof(*smith); base=3; range=6; break;
        default: table=library; size=sizeof(library)/sizeof(*library); break;
    }
    int total=0;
    for (int i=0;i<size;i++) total+=table[i].weight;
    int rolls=base+jr_next_int_bound(r,range);
    for (int i=0;i<rolls;i++) {
        int value=jr_next_int_bound(r,total);
        const StructureLoot *item=table;
        while (value>=item->weight) {
            value-=item->weight;
            ++item;
        }
        int count=item->minimum+jr_next_int_bound(r,item->maximum-item->minimum+1);
        int slot=jr_next_int_bound(r,27);
        if (slots) slots[slot]=(WorldgenLootItem){slot,item->id,count,item->damage};
    }
}

static void structure_chest_roll(JavaRandom *r, int kind, int x, int y, int z, DungeonQuery *q) {
    int match=q && q->x==x && q->y==y && q->z==z;
    if (match) q->found=1;
    structure_loot(r,kind,match ? q->slots : NULL);
}
