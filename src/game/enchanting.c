/* Release 1.2.5 table rules, measured with the local client. Each level
   advances both ends of the inclusive power interval independently. */
enum { EN_ARMOR=1, EN_HEAD, EN_FEET, EN_SWORD, EN_TOOL, EN_BOW };
typedef struct {
    int id, category, weight, levels, low, high, low_step, high_step;
} EnchantRule;

static const EnchantRule enchant_rules[] = {
    {0,EN_ARMOR,10,4,1,21,16,16}, {1,EN_ARMOR,5,4,10,22,8,8},
    {2,EN_FEET,5,4,5,15,6,6}, {3,EN_ARMOR,2,4,5,17,8,8},
    {4,EN_ARMOR,5,4,3,18,6,6}, {5,EN_HEAD,2,3,10,40,10,10},
    {6,EN_HEAD,2,1,1,41,0,0},
    {16,EN_SWORD,10,5,1,21,16,16}, {17,EN_SWORD,5,5,5,25,8,8},
    {18,EN_SWORD,5,5,5,25,8,8}, {19,EN_SWORD,5,2,5,61,20,10},
    {20,EN_SWORD,2,2,10,61,20,10}, {21,EN_SWORD,2,3,20,61,12,10},
    {32,EN_TOOL,10,5,1,61,15,10}, {33,EN_TOOL,1,1,25,61,0,0},
    {34,EN_TOOL,5,3,5,61,10,10}, {35,EN_TOOL,2,3,20,61,12,10},
    {48,EN_BOW,10,5,1,16,10,10}, {49,EN_BOW,2,2,12,37,20,20},
    {50,EN_BOW,2,1,20,50,0,0}, {51,EN_BOW,1,1,20,50,0,0}
};

static int enchantability(int id, int *category) {
    if (id==ITEM_BOW) { *category=EN_BOW; return 1; }
    if (id>=298 && id<=317) {
        static const int armor[]={15,12,9,10,25};
        int slot=(id-298)%4;
        *category=slot==0 ? EN_HEAD : slot==3 ? EN_FEET : EN_ARMOR;
        return armor[(id-298)/4];
    }
    if (id>=256 && id<=258) { *category=EN_TOOL; return 14; }
    if (id==267) { *category=EN_SWORD; return 14; }
    if ((id>=268 && id<=279) || (id>=283 && id<=286)) {
        int base=id>=283 ? 283 : 268;
        *category=(id-base)%4==0 ? EN_SWORD : EN_TOOL;
        return id>=283 ? 22 : id>=276 ? 10 : id>=272 ? 5 : 15;
    }
    return 0;
}

static int enchant_cost(JavaRandom *rng, int row, int shelves) {
    if (shelves>30) shelves=30;
    int power=1+shelves/2+jr_next_int_bound(rng,shelves+1);
    power+=jr_next_int_bound(rng,5);
    return row==0 ? power/2+1 : row==1 ? power*2/3+1 : power;
}

static int enchant_conflict(int a, int b) {
    if (a==b) return 1;
    if (a<5 && b<5) return a!=2 && b!=2;
    if (a>=16 && a<=18 && b>=16 && b<=18) return 1;
    return (a==33 && b==35) || (a==35 && b==33);
}

static int enchant_roll(JavaRandom *rng, ItemStack *stack, int cost) {
    int category=0, skill=enchantability(stack->id,&category);
    if (!skill || stack_empty(stack) || item_stack_has_enchants_125(stack)) return 0;
    int bound=skill/2+1;
    int base=cost+1+jr_next_int_bound(rng,bound);
    base+=jr_next_int_bound(rng,bound);
    float noise=jr_next_float(rng);
    noise=(noise+jr_next_float(rng)-1.f)*.25f;
    int power=(int)(base*(1.f+noise)+.5f);
    int levels[ARRAY_COUNT(enchant_rules)]={0}, total=0;
    for (int i=0;i<ARRAY_COUNT(enchant_rules);i++) {
        const EnchantRule *r=&enchant_rules[i];
        if (r->category!=category && !(r->category==EN_ARMOR && category<=EN_FEET)) continue;
        for (int n=0;n<r->levels;n++)
            if (power>=r->low+n*r->low_step && power<=r->high+n*r->high_step) levels[i]=n+1;
        if (levels[i]) total+=r->weight;
    }
    if (!total) return 0;
    int remaining=power/2;
    do {
        if (total) {
            int pick=jr_next_int_bound(rng,total), chosen=-1;
            for (int i=0;i<ARRAY_COUNT(enchant_rules);i++)
                if (levels[i] && (pick-=enchant_rules[i].weight)<0) { chosen=i; break; }
            if (chosen<0) break;
            int id=enchant_rules[chosen].id;
            item_stack_set_enchant_125(stack,id,levels[chosen]);
            for (int i=0;i<ARRAY_COUNT(enchant_rules);i++)
                if (levels[i] && enchant_conflict(id,enchant_rules[i].id)) {
                    total-=enchant_rules[i].weight;
                    levels[i]=0;
                }
        }
        if (jr_next_int_bound(rng,50)>remaining) break;
        remaining/=2;
    } while (1);
    return 1;
}

static int protection_points(PexDamageSource source) {
    if (source.creative_allowed) return 0;
    int points=0;
    for (int i=0;i<4;i++) for (int id=0;id<5;id++) {
        int level=item_stack_enchant_level_125(&g_armor_inventory[i],id);
        if (!level || (id==1 && !source.fire_damage) || (id==2 && source.type!=PEX_DAMAGE_FALL) ||
            (id==3 && source.type!=PEX_DAMAGE_EXPLOSION) || (id==4 && !source.projectile)) continue;
        if (level>7) return 25;
        points+=(6+level*level)/2*(id==2 ? 2 : 1);
    }
    return points>25 ? 25 : points;
}

static int apply_enchanted_protection(int damage, PexDamageSource source) {
    int points=protection_points(source);
    if (!points || damage<=0) return damage;
    int reduction=(points+1)/2+rand()%(points/2+1);
    if (reduction>20) reduction=20;
    int scaled=damage*(25-reduction)+g_player_damage_remainder;
    g_player_damage_remainder=scaled%25;
    return scaled/25;
}

/* The table shares the workbench's transient inventory and close/drop path.
   Only slot 300 is exposed while the table is active. */
static struct {
    int active,x,y,z,cost[3];
    JavaRandom rng, page_rng;
    ItemStack last_stack;
    int64_t name_seed;
    float open,open_prev,page,page_prev,page_target,page_speed;
} g_enchant;

static int enchant_shelves(int x,int y,int z) {
    int count=0;
    for (int dz=-1;dz<=1;dz++) for (int dx=-1;dx<=1;dx++) {
        if ((!dx && !dz) || flat_get_block(x+dx,y,z+dz) || flat_get_block(x+dx,y+1,z+dz)) continue;
        for (int h=y;h<=y+1;h++) {
            count+=flat_get_block(x+2*dx,h,z+2*dz)==BLOCK_BOOKSHELF;
            if (dx && dz) {
                count+=flat_get_block(x+dx,h,z+2*dz)==BLOCK_BOOKSHELF;
                count+=flat_get_block(x+2*dx,h,z+dz)==BLOCK_BOOKSHELF;
            }
        }
    }
    return count;
}

static void enchant_refresh(void) {
    ItemStack *s=g_workbench_grid;
    int category;
    memset(g_enchant.cost,0,sizeof(g_enchant.cost));
    if (stack_empty(s) || item_stack_has_enchants_125(s) || !enchantability(s->id,&category)) return;
    g_enchant.name_seed=jr_next_long(&g_enchant.rng);
    int shelves=enchant_shelves(g_enchant.x,g_enchant.y,g_enchant.z);
    for (int i=0;i<3;i++) g_enchant.cost[i]=enchant_cost(&g_enchant.rng,i,shelves);
}

static int enchant_in_range(void) {
    float dx=g_player_x-g_enchant.x-.5f, dy=g_player_y-g_enchant.y-.5f, dz=g_player_z-g_enchant.z-.5f;
    return dx*dx+dy*dy+dz*dz<=64 && flat_get_block(g_enchant.x,g_enchant.y,g_enchant.z)==BLOCK_ENCHANTMENT_TABLE;
}

static void enchant_open(int x,int y,int z) {
    memset(&g_enchant,0,sizeof(g_enchant));
    g_enchant.active=1;
    g_enchant.x=x; g_enchant.y=y; g_enchant.z=z;
    jr_set_seed(&g_enchant.rng,((int64_t)rand()<<32) | rand());
    jr_set_seed(&g_enchant.page_rng,(int64_t)(now_seconds()*1000000));
    enchant_refresh();
    set_screen(SCREEN_WORKBENCH);
}

static int enchant_select(int row) {
    if (row<0 || row>=3 || !g_enchant.active || !enchant_in_range()) return 0;
    int cost=g_enchant.cost[row];
    if (!cost || (g_player_xp_level<cost && !player_is_creative())) return 0;
    if (!enchant_roll(&g_enchant.rng,g_workbench_grid,cost)) return 0;
    player_remove_experience(cost);
    enchant_refresh();
    g_save_dirty=1;
    return 1;
}

static void enchant_tick(void) {
    if (!enchant_in_range()) { set_screen(SCREEN_INGAME); return; }
    ItemStack *last=&g_enchant.last_stack, *slot=g_workbench_grid;
    if (stack_empty(last)!=stack_empty(slot) ||
        (!stack_empty(slot) && (slot->count!=last->count || !stack_same_item(last,slot)))) {
        *last=*slot;
        do {
            int advance=jr_next_int_bound(&g_enchant.page_rng,4);
            g_enchant.page_target+=advance-jr_next_int_bound(&g_enchant.page_rng,4);
        } while (fabsf(g_enchant.page_target-g_enchant.page)<=1);
    }
    g_enchant.open_prev=g_enchant.open;
    g_enchant.open=fmaxf(0,fminf(1,g_enchant.open+((g_enchant.cost[0] || g_enchant.cost[1] || g_enchant.cost[2]) ? .2f : -.2f)));
    g_enchant.page_prev=g_enchant.page;
    float speed=fmaxf(-.2f,fminf(.2f,(g_enchant.page_target-g_enchant.page)*.4f));
    g_enchant.page_speed+=(speed-g_enchant.page_speed)*.9f;
    g_enchant.page+=g_enchant.page_speed;
}
