/* Split from original monolithic main.c. Included by src/main.c unity build. */

static int stack_empty(const ItemStack *s) { return !s || s->id <= 0 || s->count <= 0; }

static void stack_clear(ItemStack *s) { if (s) memset(s, 0, sizeof(*s)); }

static int item_stack_enchant_level_125(const ItemStack *s, int enchant_id) {
    if (!s || s->id <= 0 || !valid_enchantment_id(enchant_id)) return 0;
    int best = 0;
    for (int i = 0; i < PEX_ITEMSTACK_ENCHANT_MAX; ++i) {
        if (s->enchant_id[i] == enchant_id && s->enchant_level[i] > best) best = s->enchant_level[i];
    }
    return best;
}

static int item_stack_set_enchant_125(ItemStack *s, int enchant_id, int level) {
    if (!s || s->id <= 0 || !valid_enchantment_id(enchant_id) || level <= 0) return 0;
    int free_i = -1;
    for (int i = 0; i < PEX_ITEMSTACK_ENCHANT_MAX; ++i) {
        if (s->enchant_level[i] > 0 && s->enchant_id[i] == enchant_id) { s->enchant_level[i] = level; return 1; }
        if (s->enchant_level[i] <= 0 && free_i < 0) free_i = i;
    }
    if (free_i < 0) return 0;
    s->enchant_id[free_i] = enchant_id;
    s->enchant_level[free_i] = level;
    return 1;
}

static int item_stack_has_enchants_125(const ItemStack *s) {
    if (!s || s->id <= 0) return 0;
    for (int i = 0; i < PEX_ITEMSTACK_ENCHANT_MAX; ++i) {
        if (valid_enchantment_id(s->enchant_id[i]) && s->enchant_level[i] > 0) return 1;
    }
    return 0;
}

static int stack_is_dear_memories_book(const ItemStack *s) { return s && s->id == ITEM_BOOK && s->damage == PEX_DEAR_MEMORIES_BOOK_DAMAGE && s->count > 0; }

static int stack_same_item(const ItemStack *a, const ItemStack *b) {
    if (!a || !b || stack_empty(a) || stack_empty(b)) return 0;
    if (a->id != b->id || a->damage != b->damage) return 0;
    if (a->has_custom_color != b->has_custom_color) return 0;
    if (a->has_custom_color && a->custom_color != b->custom_color) return 0;
    for (int i = 0; i < PEX_ITEMSTACK_ENCHANT_MAX; ++i) {
        if (a->enchant_level[i] <= 0 && b->enchant_level[i] <= 0) continue;
        if (a->enchant_id[i] != b->enchant_id[i] ||
            a->enchant_level[i] != b->enchant_level[i]) return 0;
    }
    return 1;
}

static int stack_limit_for_id(int id) {
    if (id == ITEM_WOODEN_SWORD || id == ITEM_WOODEN_SHOVEL || id == ITEM_WOODEN_PICKAXE || id == ITEM_WOODEN_AXE ||
        id == ITEM_STONE_SWORD || id == ITEM_STONE_SHOVEL || id == ITEM_STONE_PICKAXE || id == ITEM_STONE_AXE ||
        id == ITEM_IRON_SWORD || id == ITEM_IRON_SHOVEL || id == ITEM_IRON_PICKAXE || id == ITEM_IRON_AXE ||
        id == ITEM_DIAMOND_SWORD || id == ITEM_DIAMOND_SHOVEL || id == ITEM_DIAMOND_PICKAXE || id == ITEM_DIAMOND_AXE ||
        id == ITEM_GOLD_SWORD || id == ITEM_GOLD_SHOVEL || id == ITEM_GOLD_PICKAXE || id == ITEM_GOLD_AXE ||
        id == ITEM_WOODEN_HOE || id == ITEM_STONE_HOE || id == ITEM_IRON_HOE || id == ITEM_DIAMOND_HOE || id == ITEM_GOLD_HOE ||
        id == ITEM_BOW || id == ITEM_FLINT_AND_IRON ||
        id == ITEM_LEATHER_CAP || id == ITEM_LEATHER_CHESTPLATE || id == ITEM_LEATHER_LEGGINGS || id == ITEM_LEATHER_BOOTS ||
        id == ITEM_CHAIN_HELMET || id == ITEM_CHAIN_CHESTPLATE || id == ITEM_CHAIN_LEGGINGS || id == ITEM_CHAIN_BOOTS ||
        id == ITEM_IRON_HELMET || id == ITEM_IRON_CHESTPLATE || id == ITEM_IRON_LEGGINGS || id == ITEM_IRON_BOOTS ||
        id == ITEM_DIAMOND_HELMET || id == ITEM_DIAMOND_CHESTPLATE || id == ITEM_DIAMOND_LEGGINGS || id == ITEM_DIAMOND_BOOTS ||
        id == ITEM_GOLD_HELMET || id == ITEM_GOLD_CHESTPLATE || id == ITEM_GOLD_LEGGINGS || id == ITEM_GOLD_BOOTS ||
        id == ITEM_MINECART || id == ITEM_MINECART_CRATE || id == ITEM_MINECART_POWERED || id == ITEM_BOAT ||
        id == ITEM_SADDLE || id == ITEM_WOOD_DOOR || id == ITEM_IRON_DOOR || id == ITEM_SIGN ||
        id == ITEM_BUCKET_EMPTY || id == ITEM_WATER_BUCKET || id == ITEM_LAVA_BUCKET || id == ITEM_MILK ||
        id == ITEM_MUSHROOM_STEW || id == ITEM_CAKE || id == ITEM_BED || id == ITEM_MAP ||
        id == ITEM_SHEARS || id == ITEM_POTION || id == ITEM_FISHING_ROD ||
        id == ITEM_RECORD13 || id == ITEM_RECORD_CAT || id == ITEM_RECORD_BLOCKS || id == ITEM_RECORD_CHIRP ||
        id == ITEM_RECORD_FAR || id == ITEM_RECORD_MALL || id == ITEM_RECORD_MELLOHI || id == ITEM_RECORD_STAL ||
        id == ITEM_RECORD_STRAD || id == ITEM_RECORD_WARD || id == ITEM_RECORD_11 || id == ITEM_RECORD_TWOFACE) return 1;
    if (id == ITEM_SNOWBALL || id == ITEM_EGG || id == ITEM_ENDER_PEARL) return 16;
    (void)id;
    return ITEM_MAX_STACK;
}

static ItemStack make_stack(int id, int count, int damage) { ItemStack s; memset(&s, 0, sizeof(s)); s.id = id; s.count = count; s.damage = damage; return s; }
static int spawn_item_stack(float x, float y, float z, ItemStack st, int random_spread);
static void unsupported_block_neighbor_cleanup(int x, int y, int z);
static void damage_held_item(ItemStack *held, int amount);
static int jukebox_eject_record(int x, int y, int z);
static int passive_mobs_spawn_from_egg_damage(int egg_damage, float x, float y, float z);
static int passive_mobs_apply_dye_to_target(int dye_damage);
static int passive_dragon_segment_part_hit_125(const PassiveMob *dragon,
                                                float x0, float y0, float z0,
                                                float dx, float dy, float dz,
                                                float max_t, float expand,
                                                float *out_t, int *out_part);
static int g_passive_projectile_dragon_part_125 = -1;
static void passive_mobs_on_block_broken_125(int block_id, int meta, int x, int y, int z);
static void passive_mob_spawner_note_tile_125(int x, int y, int z);
static int spawn_flat_vehicle(int type, float x, float y, float z, float yaw);

typedef struct CreativeItemDef { int id; int damage; } CreativeItemDef;

/* Minecraft Java 1.2.5 ContainerCreative ordering.  The creative container is
   eight columns wide, nine rows tall, with a 72-slot temporary inventory and
   the player's hotbar at y=184.  Do not sort this table by PexCraft IDs: Java
   deliberately groups blocks before iterating Item.itemsList. */
static const CreativeItemDef g_creative_blocks_125[] = {
    {BLOCK_COBBLESTONE,0}, {BLOCK_STONE,0}, {BLOCK_DIAMOND_ORE,0}, {BLOCK_GOLD_ORE,0}, {BLOCK_IRON_ORE,0}, {BLOCK_COAL_ORE,0}, {BLOCK_LAPIS_ORE,0}, {BLOCK_REDSTONE_ORE,0},
    {BLOCK_STONE_BRICK,0}, {BLOCK_STONE_BRICK,1}, {BLOCK_STONE_BRICK,2}, {BLOCK_STONE_BRICK,3}, {BLOCK_CLAY,0}, {BLOCK_DIAMOND_BLOCK,0}, {BLOCK_GOLD_BLOCK,0}, {BLOCK_IRON_BLOCK,0},
    {BLOCK_BEDROCK,0}, {BLOCK_LAPIS_BLOCK,0}, {BLOCK_BRICK,0}, {BLOCK_MOSSY_COBBLESTONE,0}, {BLOCK_SLAB,0}, {BLOCK_SLAB,1}, {BLOCK_SLAB,2}, {BLOCK_SLAB,3},
    {BLOCK_SLAB,4}, {BLOCK_SLAB,5}, {BLOCK_OBSIDIAN,0}, {BLOCK_NETHERRACK,0}, {BLOCK_SOUL_SAND,0}, {BLOCK_GLOWSTONE,0}, {BLOCK_LOG,0}, {BLOCK_LOG,1},
    {BLOCK_LOG,2}, {BLOCK_LOG,3}, {BLOCK_LEAVES,0}, {BLOCK_LEAVES,1}, {BLOCK_LEAVES,2}, {BLOCK_LEAVES,3}, {BLOCK_DIRT,0}, {BLOCK_GRASS,0},
    {BLOCK_SAND,0}, {BLOCK_SANDSTONE,0}, {BLOCK_SANDSTONE,1}, {BLOCK_SANDSTONE,2}, {BLOCK_GRAVEL,0}, {BLOCK_WEB,0}, {BLOCK_PLANKS,0}, {BLOCK_PLANKS,1},
    {BLOCK_PLANKS,2}, {BLOCK_PLANKS,3}, {BLOCK_SAPLING,0}, {BLOCK_SAPLING,1}, {BLOCK_SAPLING,2}, {BLOCK_SAPLING,3}, {BLOCK_DEAD_BUSH,0}, {BLOCK_SPONGE,0},
    {BLOCK_ICE,0}, {BLOCK_SNOW_BLOCK,0}, {BLOCK_YELLOW_FLOWER,0}, {BLOCK_RED_ROSE,0}, {BLOCK_BROWN_MUSHROOM,0}, {BLOCK_RED_MUSHROOM,0}, {BLOCK_CACTUS,0}, {BLOCK_MELON,0},
    {BLOCK_PUMPKIN,0}, {BLOCK_JACK_O_LANTERN,0}, {BLOCK_VINE,0}, {BLOCK_IRON_BARS,0}, {BLOCK_GLASS_PANE,0}, {BLOCK_NETHER_BRICK,0}, {BLOCK_NETHER_BRICK_FENCE,0}, {BLOCK_NETHER_BRICK_STAIRS,0},
    {BLOCK_END_STONE,0}, {BLOCK_MYCELIUM,0}, {BLOCK_LILY_PAD,0}, {BLOCK_TALL_GRASS,1}, {BLOCK_TALL_GRASS,2}, {BLOCK_CHEST,0}, {BLOCK_CRAFTING_TABLE,0}, {BLOCK_GLASS,0},
    {BLOCK_TNT,0}, {BLOCK_BOOKSHELF,0}, {BLOCK_WOOL,0}, {BLOCK_WOOL,1}, {BLOCK_WOOL,2}, {BLOCK_WOOL,3}, {BLOCK_WOOL,4}, {BLOCK_WOOL,5},
    {BLOCK_WOOL,6}, {BLOCK_WOOL,7}, {BLOCK_WOOL,8}, {BLOCK_WOOL,9}, {BLOCK_WOOL,10}, {BLOCK_WOOL,11}, {BLOCK_WOOL,12}, {BLOCK_WOOL,13},
    {BLOCK_WOOL,14}, {BLOCK_WOOL,15}, {BLOCK_DISPENSER,0}, {BLOCK_FURNACE,0}, {BLOCK_NOTE_BLOCK,0}, {BLOCK_JUKEBOX,0}, {BLOCK_STICKY_PISTON,0}, {BLOCK_PISTON,0},
    {BLOCK_FENCE,0}, {BLOCK_FENCE_GATE,0}, {BLOCK_LADDER,0}, {BLOCK_RAILS,0}, {BLOCK_POWERED_RAIL,0}, {BLOCK_DETECTOR_RAIL,0}, {BLOCK_TORCH,0}, {BLOCK_WOOD_STAIRS,0},
    {BLOCK_COBBLE_STAIRS,0}, {BLOCK_BRICK_STAIRS,0}, {BLOCK_STONE_BRICK_STAIRS,0}, {BLOCK_LEVER,0}, {BLOCK_STONE_PRESSURE_PLATE,0}, {BLOCK_WOOD_PRESSURE_PLATE,0}, {BLOCK_REDSTONE_TORCH_ON,0}, {BLOCK_STONE_BUTTON,0},
    {BLOCK_TRAPDOOR,0}, {BLOCK_ENCHANTMENT_TABLE,0}, {BLOCK_REDSTONE_LAMP_OFF,0}
};

static const int g_creative_items_125[] = {
    ITEM_SHOVEL_IRON, ITEM_PICKAXE_IRON, ITEM_AXE_IRON, ITEM_FLINT_AND_IRON, ITEM_APPLE_RED, ITEM_BOW, ITEM_ARROW, ITEM_COAL,
    ITEM_DIAMOND, ITEM_INGOT_IRON, ITEM_INGOT_GOLD, ITEM_SWORD_IRON, ITEM_WOODEN_SWORD, ITEM_WOODEN_SHOVEL, ITEM_WOODEN_PICKAXE, ITEM_WOODEN_AXE,
    ITEM_STONE_SWORD, ITEM_STONE_SHOVEL, ITEM_STONE_PICKAXE, ITEM_STONE_AXE, ITEM_SWORD_DIAMOND, ITEM_SHOVEL_DIAMOND, ITEM_PICKAXE_DIAMOND, ITEM_AXE_DIAMOND,
    ITEM_STICK, ITEM_BOWL_EMPTY, ITEM_BOWL_SOUP, ITEM_SWORD_GOLD, ITEM_SHOVEL_GOLD, ITEM_PICKAXE_GOLD, ITEM_AXE_GOLD, ITEM_STRING,
    ITEM_FEATHER, ITEM_GUNPOWDER, ITEM_HOE_WOOD, ITEM_HOE_STONE, ITEM_HOE_IRON, ITEM_HOE_DIAMOND, ITEM_HOE_GOLD, ITEM_SEEDS,
    ITEM_WHEAT, ITEM_BREAD, ITEM_HELMET_LEATHER, ITEM_PLATE_LEATHER, ITEM_LEGS_LEATHER, ITEM_BOOTS_LEATHER, ITEM_HELMET_CHAIN, ITEM_PLATE_CHAIN,
    ITEM_LEGS_CHAIN, ITEM_BOOTS_CHAIN, ITEM_HELMET_IRON, ITEM_PLATE_IRON, ITEM_LEGS_IRON, ITEM_BOOTS_IRON, ITEM_HELMET_DIAMOND, ITEM_PLATE_DIAMOND,
    ITEM_LEGS_DIAMOND, ITEM_BOOTS_DIAMOND, ITEM_HELMET_GOLD, ITEM_PLATE_GOLD, ITEM_LEGS_GOLD, ITEM_BOOTS_GOLD, ITEM_FLINT, ITEM_PORK_RAW,
    ITEM_PORK_COOKED, ITEM_PAINTING, ITEM_APPLE_GOLD, ITEM_SIGN, ITEM_DOOR_WOOD, ITEM_BUCKET_EMPTY, ITEM_BUCKET_WATER, ITEM_BUCKET_LAVA,
    ITEM_MINECART_EMPTY, ITEM_SADDLE, ITEM_DOOR_IRON, ITEM_REDSTONE, ITEM_SNOWBALL, ITEM_BOAT, ITEM_LEATHER, ITEM_BUCKET_MILK,
    ITEM_BRICK, ITEM_CLAY, ITEM_REED, ITEM_PAPER, ITEM_BOOK, ITEM_SLIME_BALL, ITEM_MINECART_CRATE, ITEM_MINECART_POWERED,
    ITEM_EGG, ITEM_COMPASS, ITEM_FISHING_ROD, ITEM_CLOCK, ITEM_GLOWSTONE_DUST, ITEM_FISH_RAW, ITEM_FISH_COOKED, ITEM_DYE_POWDER,
    ITEM_BONE, ITEM_SUGAR, ITEM_CAKE, ITEM_BED, ITEM_REDSTONE_REPEATER, ITEM_COOKIE, ITEM_MAP, ITEM_SHEARS,
    ITEM_MELON, ITEM_PUMPKIN_SEEDS, ITEM_MELON_SEEDS, ITEM_BEEF_RAW, ITEM_BEEF_COOKED, ITEM_CHICKEN_RAW, ITEM_CHICKEN_COOKED, ITEM_ROTTEN_FLESH,
    ITEM_ENDER_PEARL, ITEM_BLAZE_ROD, ITEM_GHAST_TEAR, ITEM_GOLD_NUGGET, ITEM_NETHER_WART, ITEM_GLASS_BOTTLE, ITEM_SPIDER_EYE, ITEM_FERMENTED_SPIDER_EYE,
    ITEM_BLAZE_POWDER, ITEM_MAGMA_CREAM, ITEM_BREWING_STAND, ITEM_CAULDRON, ITEM_EYE_OF_ENDER, ITEM_SPECKLED_MELON, ITEM_EXP_BOTTLE, ITEM_FIREBALL_CHARGE,
    ITEM_RECORD13, ITEM_RECORD_CAT, ITEM_RECORD_BLOCKS, ITEM_RECORD_CHIRP, ITEM_RECORD_FAR, ITEM_RECORD_MALL, ITEM_RECORD_MELLOHI, ITEM_RECORD_STAL,
    ITEM_RECORD_STRAD, ITEM_RECORD_WARD, ITEM_RECORD_11
};

static const int g_creative_spawn_egg_damage_125[] = {
    /* The release container iterates a map. Use the observed client order. */
    96, 98, 50, 51, 52, 54, 55, 56, 120, 57, 58, 90, 59, 91, 60, 92, 61, 93, 62, 94, 95
};

/* Preserve existing PexCraft extras after the standard catalog. */
static const CreativeItemDef creative_extras[] = {
    {BLOCK_END_PORTAL_FRAME,0}, {ITEM_RECORD_TWOFACE,0},
    {ITEM_MONSTER_PLACER,53}, {ITEM_MONSTER_PLACER,63},
    {ITEM_MONSTER_PLACER,97}, {ITEM_MONSTER_PLACER,99}
};

#define CREATIVE_COLS 8
#define CREATIVE_ROWS 9
#define CREATIVE_XSIZE 176
#define CREATIVE_YSIZE 208

static int creative_catalog_count(void) {
    return (int)(sizeof(g_creative_blocks_125) / sizeof(g_creative_blocks_125[0])) +
           (int)(sizeof(g_creative_items_125) / sizeof(g_creative_items_125[0])) +
           15 + (int)(sizeof(creative_extras) / sizeof(creative_extras[0])) +
           (int)(sizeof(g_creative_spawn_egg_damage_125) / sizeof(g_creative_spawn_egg_damage_125[0]));
}

static int creative_total_rows(void) {
    return (creative_catalog_count() + CREATIVE_COLS - 1) / CREATIVE_COLS;
}

static int creative_max_row_scroll(void) {
    int max = creative_total_rows() - CREATIVE_ROWS;
    return max > 0 ? max : 0;
}

static void creative_scroll_to_row(int row) {
    int max = creative_max_row_scroll();
    if (row < 0) row = 0;
    if (row > max) row = max;
    g_creative_scroll_row = row;
    g_creative_scroll = max > 0 ? (float)row / (float)max : 0.0f;
}

static void creative_scroll_by(int rows) {
    creative_scroll_to_row(g_creative_scroll_row + rows);
}

static void creative_scroll_page(int delta) {
    creative_scroll_by(delta * CREATIVE_ROWS);
}

static void creative_set_scroll_fraction(float f) {
    if (f < 0.0f) f = 0.0f;
    if (f > 1.0f) f = 1.0f;
    int max = creative_max_row_scroll();
    g_creative_scroll = f;
    g_creative_scroll_row = (int)((double)(f * (float)max) + 0.5);
    if (g_creative_scroll_row < 0) g_creative_scroll_row = 0;
    if (g_creative_scroll_row > max) g_creative_scroll_row = max;
}

static void creative_mouse_drag(int my) {
    if (!g_creative_dragging_scroll) return;
    int x = (g_gui_w - CREATIVE_XSIZE) / 2;
    int y = (g_gui_h - CREATIVE_YSIZE) / 2;
    (void)x;
    int track_top = y + 17;
    int track_bottom = y + 17 + 160 + 2;
    float f = (float)(my - (track_top + 8)) / ((float)(track_bottom - track_top) - 16.0f);
    creative_set_scroll_fraction(f);
}

static ItemStack creative_stack_for_index(int idx) {
    if (idx < 0 || idx >= creative_catalog_count()) return make_stack(0, 0, 0);
    int nblocks = (int)(sizeof(g_creative_blocks_125) / sizeof(g_creative_blocks_125[0]));
    if (idx < nblocks) return make_stack(g_creative_blocks_125[idx].id, 1, g_creative_blocks_125[idx].damage);
    idx -= nblocks;
    int nitems = (int)(sizeof(g_creative_items_125) / sizeof(g_creative_items_125[0]));
    if (idx < nitems) return make_stack(g_creative_items_125[idx], 1, 0);
    idx -= nitems;
    if (idx < 15) return make_stack(ITEM_DYE_POWDER, 1, idx + 1);
    idx -= 15;
    int neggs = (int)(sizeof(g_creative_spawn_egg_damage_125) / sizeof(g_creative_spawn_egg_damage_125[0]));
    if (idx < neggs) return make_stack(ITEM_MONSTER_PLACER, 1, g_creative_spawn_egg_damage_125[idx]);
    idx -= neggs;
    return make_stack(creative_extras[idx].id, 1, creative_extras[idx].damage);
}

static int creative_item_index_at(int mx, int my) {
    int x = (g_gui_w - CREATIVE_XSIZE) / 2;
    int y = (g_gui_h - CREATIVE_YSIZE) / 2;
    int grid_x = x + 8;
    int grid_y = y + 18;
    if (mx < grid_x || my < grid_y || mx >= grid_x + CREATIVE_COLS * 18 || my >= grid_y + CREATIVE_ROWS * 18) return -1;
    int col = (mx - grid_x) / 18;
    int row = (my - grid_y) / 18;
    int idx = (g_creative_scroll_row + row) * CREATIVE_COLS + col;
    return (idx >= 0 && idx < creative_catalog_count()) ? idx : -1;
}

static int creative_hotbar_slot_at(int mx, int my) {
    int x = (g_gui_w - CREATIVE_XSIZE) / 2;
    int y = (g_gui_h - CREATIVE_YSIZE) / 2;
    int hx = x + 8;
    int hy = y + 184;
    if (mx < hx || my < hy || mx >= hx + 9 * 18 || my >= hy + 18) return -1;
    return (mx - hx) / 18;
}

static int creative_scrollbar_hit(int mx, int my) {
    int x = (g_gui_w - CREATIVE_XSIZE) / 2;
    int y = (g_gui_h - CREATIVE_YSIZE) / 2;
    int sx = x + 155;
    int sy = y + 17;
    return mx >= sx && mx < sx + 14 && my >= sy && my < sy + 162;
}

static void creative_click_hotbar_slot(int hotbar, int button) {
    if (hotbar < 0 || hotbar >= 9) return;
    ItemStack *s = &g_inventory[hotbar];
    if (button == 0) {
        if (stack_empty(&g_carried_stack)) {
            if (!stack_empty(s)) { g_carried_stack = *s; stack_clear(s); }
        } else if (stack_empty(s)) {
            *s = g_carried_stack; stack_clear(&g_carried_stack); s->pop_time = 5;
        } else if (stack_same_item(s, &g_carried_stack) && s->count < stack_limit_for_id(s->id)) {
            int room = stack_limit_for_id(s->id) - s->count;
            int move = g_carried_stack.count < room ? g_carried_stack.count : room;
            s->count += move;
            g_carried_stack.count -= move;
            s->pop_time = 5;
            if (g_carried_stack.count <= 0) stack_clear(&g_carried_stack);
        } else {
            ItemStack tmp = *s; *s = g_carried_stack; g_carried_stack = tmp; s->pop_time = 5;
        }
    } else {
        if (stack_empty(&g_carried_stack)) {
            if (!stack_empty(s)) {
                int take = (s->count + 1) / 2;
                g_carried_stack = *s;
                g_carried_stack.count = take;
                s->count -= take;
                if (s->count <= 0) stack_clear(s);
            }
        } else if (stack_empty(s)) {
            *s = g_carried_stack;
            s->count = 1;
            s->pop_time = 5;
            if (--g_carried_stack.count <= 0) stack_clear(&g_carried_stack);
        } else if (stack_same_item(s, &g_carried_stack) && s->count < stack_limit_for_id(s->id)) {
            s->count++;
            s->pop_time = 5;
            if (--g_carried_stack.count <= 0) stack_clear(&g_carried_stack);
        } else {
            ItemStack tmp = *s; *s = g_carried_stack; g_carried_stack = tmp; s->pop_time = 5;
        }
    }
    if (g_mp_connected) pex_net_send_creative_slot(hotbar, s);
    g_save_dirty = 1;
}

static void creative_mouse_click(int mx, int my, int button) {
    if (button == 0 && creative_scrollbar_hit(mx, my)) {
        g_creative_dragging_scroll = 1;
        creative_mouse_drag(my);
        return;
    }

    int idx = creative_item_index_at(mx, my);
    if (idx >= 0) {
        ItemStack clicked = creative_stack_for_index(idx);
        int shift = key_down_vk(VK_SHIFT);
        if (stack_same_item(&g_carried_stack, &clicked)) {
            if (button == 0) {
                if (shift) g_carried_stack.count = stack_limit_for_id(g_carried_stack.id);
                else if (g_carried_stack.count < stack_limit_for_id(g_carried_stack.id)) g_carried_stack.count++;
            } else {
                if (g_carried_stack.count <= 1) stack_clear(&g_carried_stack);
                else g_carried_stack.count--;
            }
        } else if (!stack_empty(&g_carried_stack)) {
            stack_clear(&g_carried_stack);
        } else if (stack_empty(&clicked)) {
            stack_clear(&g_carried_stack);
        } else {
            g_carried_stack = clicked;
            if (shift) g_carried_stack.count = stack_limit_for_id(g_carried_stack.id);
        }
        return;
    }

    int hotbar = creative_hotbar_slot_at(mx, my);
    if (hotbar >= 0) {
        creative_click_hotbar_slot(hotbar, button);
        return;
    }

    int x = (g_gui_w - CREATIVE_XSIZE) / 2;
    int y = (g_gui_h - CREATIVE_YSIZE) / 2;
    if (mx < x || my < y || mx >= x + CREATIVE_XSIZE || my >= y + CREATIVE_YSIZE) {
        if (!stack_empty(&g_carried_stack)) {
            ItemStack drop = g_carried_stack;
            if (button != 0) drop.count = 1;
            if (g_mp_connected) pex_net_send_drop_item(drop);
            else if (!spawn_item_stack(g_player_x, g_player_y - 0.30f, g_player_z, drop, 0)) return;
            if (button == 0) stack_clear(&g_carried_stack);
            else if (--g_carried_stack.count <= 0) stack_clear(&g_carried_stack);
        }
    }
}

static int armor_stack_type(int id) {
    if (id == ITEM_HELMET_LEATHER || id == ITEM_HELMET_CHAIN || id == ITEM_HELMET_IRON || id == ITEM_HELMET_DIAMOND || id == ITEM_HELMET_GOLD) return 0;
    if (id == ITEM_PLATE_LEATHER || id == ITEM_PLATE_CHAIN || id == ITEM_PLATE_IRON || id == ITEM_PLATE_DIAMOND || id == ITEM_PLATE_GOLD) return 1;
    if (id == ITEM_LEGS_LEATHER || id == ITEM_LEGS_CHAIN || id == ITEM_LEGS_IRON || id == ITEM_LEGS_DIAMOND || id == ITEM_LEGS_GOLD) return 2;
    if (id == ITEM_BOOTS_LEATHER || id == ITEM_BOOTS_CHAIN || id == ITEM_BOOTS_IRON || id == ITEM_BOOTS_DIAMOND || id == ITEM_BOOTS_GOLD) return 3;
    return -1;
}

static int armor_slot_index_for_type(int armor_type) {
    /* Matches Java InventoryPlayer: armorInventory[0]=boots, [1]=legs, [2]=chest, [3]=helmet. */
    if (armor_type < 0 || armor_type > 3) return -1;
    return 3 - armor_type;
}

static int armor_stack_material_index(int id) {
    if (id == ITEM_HELMET_LEATHER || id == ITEM_PLATE_LEATHER || id == ITEM_LEGS_LEATHER || id == ITEM_BOOTS_LEATHER) return 0;
    if (id == ITEM_HELMET_CHAIN || id == ITEM_PLATE_CHAIN || id == ITEM_LEGS_CHAIN || id == ITEM_BOOTS_CHAIN) return 1;
    if (id == ITEM_HELMET_IRON || id == ITEM_PLATE_IRON || id == ITEM_LEGS_IRON || id == ITEM_BOOTS_IRON) return 2;
    if (id == ITEM_HELMET_DIAMOND || id == ITEM_PLATE_DIAMOND || id == ITEM_LEGS_DIAMOND || id == ITEM_BOOTS_DIAMOND) return 3;
    if (id == ITEM_HELMET_GOLD || id == ITEM_PLATE_GOLD || id == ITEM_LEGS_GOLD || id == ITEM_BOOTS_GOLD) return 4;
    return -1;
}

static int armor_stack_max_damage(int id) {
    static const int base_by_type[] = {11, 16, 15, 13};
    static const int durability[] = {5, 15, 15, 33, 7};
    int type = armor_stack_type(id), material = armor_stack_material_index(id);
    return type < 0 || material < 0 ? 0 : base_by_type[type] * durability[material];
}

static int armor_stack_damage_reduce_amount(int id) {
    static const int points[][4] = {
        {1,3,2,1}, {2,5,4,1}, {2,6,5,2}, {3,8,6,3}, {2,5,3,1}
    };
    int type = armor_stack_type(id), material = armor_stack_material_index(id);
    return type < 0 || material < 0 ? 0 : points[material][type];
}

static int armor_slot_is_armor(int slot) { return slot >= 110 && slot < 114; }

static int armor_inventory_index_for_slot(int slot) {
    if (!armor_slot_is_armor(slot)) return -1;
    return 3 - (slot - 110);
}

static int armor_slot_type_for_slot(int slot) {
    if (!armor_slot_is_armor(slot)) return -1;
    return slot - 110;
}

static int armor_stack_valid_for_slot(const ItemStack *st, int slot) {
    if (slot == 110 && st && st->id == BLOCK_PUMPKIN) return 1;
    int required_type = armor_slot_type_for_slot(slot);
    int type = st ? armor_stack_type(st->id) : -1;
    return required_type >= 0 && type == required_type && st->count == 1;
}

static int armor_total_value(void) {
    int total_reduce = 0;
    for (int i = 0; i < 4; ++i) {
        const ItemStack *s = &g_armor_inventory[i];
        if (!stack_empty(s)) total_reduce += armor_stack_damage_reduce_amount(s->id);
    }
    return total_reduce;
}

static void armor_sync_player_armor(void) {
    g_player_armor = armor_total_value();
    if (g_player_armor < 0) g_player_armor = 0;
    if (g_player_armor > 20) g_player_armor = 20;
}

static void armor_damage_equipped(int amount) {
    if (amount <= 0) return;
    for (int i = 0; i < 4; i++) {
        ItemStack *s = &g_armor_inventory[i];
        if (stack_empty(s) || armor_stack_type(s->id) < 0) continue;
        int max_damage = armor_stack_max_damage(s->id);
        s->damage += amount;
        if (s->damage > max_damage) {
            stack_clear(s);
        }
    }
    armor_sync_player_armor();
}

static int armor_apply_damage_reduction(int incoming) {
    if (incoming <= 0) return 0;
    int armor = armor_total_value();
    int scaled = incoming * (25 - armor) + g_player_damage_remainder;
    armor_damage_equipped(incoming < 4 ? 1 : incoming / 4);
    int out = scaled / 25;
    g_player_damage_remainder = scaled % 25;
    if (out < 0) out = 0;
    return out;
}

static int flat_index(int coord) { return coord - g_flat_world_origin_x; }
static int flat_z_index(int coord) { return coord - g_flat_world_origin_z; }
/* Physical voxel/light storage is addressed by absolute world coordinates.
   Keep flat_index()/flat_z_index() as logical-window indexes for chunk metadata. */
static int flat_storage_index(int coord) { return flat_storage_x_world(coord); }
static int flat_storage_z_index(int coord) { return flat_storage_z_world(coord); }
static int floor_div16(int v);
static int stream_world_chunk_in_window(int wcx, int wcz, int origin_x, int origin_z);
static int stream_local_chunk_x(int wcx);
static int stream_local_chunk_z(int wcz);
static void flat_mark_chunks_dirty_near(int x, int z);
static void flat_mark_sections_dirty_near_block(int x, int y, int z);
static void flat_mark_light_sections_dirty_near_block(int x, int y, int z);
static void flat_mark_generated_section(int lcx, int lcz, int sy);
static void flat_mark_section_dirty(int cx, int cz, int sy);
static void flat_mark_edit_section_dirty(int cx, int cz, int sy);
static void flat_mark_section_light_dirty(int cx, int cz, int sy);
static int flat_section_has_blocks(int lcx, int lcz, int sy);
static void flat_mark_light_dirty_region(int x0, int z0, int x1, int z1);
static void stream_queue_one_chunk_light_validation(int lcx, int lcz);
static int flat_current_dimension_has_sky(void);
static void flat_bump_light_version(int lcx, int lcz);
static void flat_publish_light_ready(int lcx, int lcz, int ready, int dirty_sections);
static int flat_chunk_light_ready(int lcx, int lcz);
static void flat_reset_sky_light(int lcx, int lcz);
static void flat_apply_environment_light(int lcx, int lcz);
static int flat_sky_light_needs_rebuild(int lcx, int lcz);
static int flat_sky_light_needs_rebuild_at_block(int x, int z);
static void flat_queue_light_repair_at_block(int x, int z);
static void mark_flat_chunk_modified_at(int x, int z);
static int g_flat_persistent_edit_depth = 0;
static void flat_flush_pending_lighting(void);
static void flat_preview_pending_lighting(void);
static void flat_lighting_worker_ensure(void);
static void flat_lighting_worker_wake(void);
static void flat_lighting_worker_shutdown(void);
static int flat_lighting_pending_dirty(void);
static volatile int g_stream_remap_in_progress = 0;
/* Protect the logical origin and all local-indexed chunk/section metadata while
   the streaming service slides the active window.  The large voxel volumes are
   absolute-coordinate rings and do not need this lock. */
static CRITICAL_SECTION g_flat_world_map_cs;
static int g_flat_world_map_cs_initialized = 0;
static void flat_world_map_lock_ensure(void) {
    if (g_flat_world_map_cs_initialized) return;
    InitializeCriticalSection(&g_flat_world_map_cs);
    g_flat_world_map_cs_initialized = 1;
}
static void flat_world_map_enter(void) {
    if (g_flat_world_map_cs_initialized) EnterCriticalSection(&g_flat_world_map_cs);
}
static void flat_world_map_leave(void) {
    if (g_flat_world_map_cs_initialized) LeaveCriticalSection(&g_flat_world_map_cs);
}
/* The light worker computes into private buffers, then briefly commits the
   finished result to the live light arrays.  Mesh jobs must not snapshot during
   that copy; if they do, their light version will also be rejected on install,
   but this flag prevents most mixed-light snapshots from being queued at all. */
static volatile int g_flat_light_commit_in_progress = 0;
/* Per-chunk validation state: 0=idle, 1=queued/in flight, 2=run once more.
   This keeps neighbor-perfect repair enabled without enqueueing the same full-height
   chunk solve once for every adjacent streamed result. */
static LONG g_flat_chunk_light_repair_state[FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
/* Keep visible light-only mesh replacements moving for a short period after each
   commit, even after the terrain streaming queue itself has gone idle. */
static LONG g_flat_light_mesh_boost_frames = 0;
static volatile LONG g_flat_emitter_revision;
static CRITICAL_SECTION g_flat_light_commit_cs;
static int g_flat_light_commit_cs_initialized = 0;
static int g_stream_suffocation_grace_until_tick = 0;
static void flat_light_commit_lock_ensure(void) {
    if (g_flat_light_commit_cs_initialized) return;
    InitializeCriticalSection(&g_flat_light_commit_cs);
    g_flat_light_commit_cs_initialized = 1;
}
static int flat_light_commit_busy(void) { return g_flat_light_commit_in_progress ? 1 : 0; }
static void flat_begin_persistent_edit(void) { g_flat_persistent_edit_depth++; }
static void flat_end_persistent_edit(void) {
    if (g_flat_persistent_edit_depth > 0) g_flat_persistent_edit_depth--;
    /* Full-height terrain and sky repairs stay on the lighting worker. */
    if (g_flat_persistent_edit_depth == 0) flat_lighting_worker_wake();
}
static int flat_persistent_edit_active(void) { return g_flat_persistent_edit_depth > 0; }
static int flat_block_intersects_player(int bx, int by, int bz);
static int spawn_item_stack(float x, float y, float z, ItemStack st, int random_spread);
static int passive_mobs_spawn_from_egg_damage(int egg_damage, float x, float y, float z);
static int passive_mobs_apply_dye_to_target(int dye_damage);
static int stream_world_chunk_in_window(int wcx, int wcz, int origin_x, int origin_z);
static int stream_local_chunk_x(int wcx);
static int stream_local_chunk_z(int wcz);
static void stream_mark_chunk_dirty(int lcx, int lcz);
static void stream_mark_chunk_generated(int lcx, int lcz);
static void stream_queue_add_chunk(int wcx, int wcz);
static void stream_queue_chunk_safety(int base_cx, int base_cz, int pcx, int pcz, int radius);
static int stream_queue_visible_chunks(void);
static void process_stream_generation_queue(void);
static void flat_run_initial_light_settle(void);
static int stream_generation_active(void);
static int stream_generation_near_player_pending(int radius);
static int psp_player_terrain_ready_or_hold(void);
static void wake_neighbor_liquids(int x, int y, int z);
static void fluid_check_for_harden(int x, int y, int z);
static void flat_place_fluid_source(int x, int y, int z, int id);

static int flat_y_index(int y) { return y - FLAT_WORLD_Y_MIN; }

static int flat_in_bounds(int x, int y, int z) {
    return y >= FLAT_WORLD_Y_MIN && y <= FLAT_WORLD_Y_MAX &&
           x >= g_flat_world_origin_x && x < g_flat_world_origin_x + FLAT_WORLD_SIZE &&
           z >= g_flat_world_origin_z && z < g_flat_world_origin_z + FLAT_WORLD_SIZE;
}

static int flat_local_chunk_x(int x) { return flat_index(x) / FLAT_RENDER_CHUNK; }
static int flat_local_chunk_z(int z) { return flat_z_index(z) / FLAT_RENDER_CHUNK; }
static int flat_section_y_for_world(int y) { return (y - FLAT_WORLD_Y_MIN) / FLAT_RENDER_SECTION; }

static int flat_local_chunk_valid(int lcx, int lcz) {
    return lcx >= 0 && lcx < FLAT_RENDER_CHUNKS && lcz >= 0 && lcz < FLAT_RENDER_CHUNKS;
}

static int flat_chunk_generated_at_block(int x, int z) {
    if (x < g_flat_world_origin_x || x >= g_flat_world_origin_x + FLAT_WORLD_SIZE ||
        z < g_flat_world_origin_z || z >= g_flat_world_origin_z + FLAT_WORLD_SIZE) return 0;
    int lcx = flat_local_chunk_x(x);
    int lcz = flat_local_chunk_z(z);
    if (!flat_local_chunk_valid(lcx, lcz) || !g_flat_world_chunk_generated[lcz][lcx]) return 0;
    return g_flat_chunk_world_cx[lcz][lcx] == floor_div16(x) &&
           g_flat_chunk_world_cz[lcz][lcx] == floor_div16(z);
}

static int flat_java_default_sky_light(void) {
    return flat_current_dimension_has_sky() ? 15 : 0;
}

static int flat_chunk_has_render_data_at_block(int x, int z) {
    /* Java 1.2.5 World/ChunkCache returns EnumSkyBlock.defaultLightValue
       for missing chunks instead of reading zeroed chunk storage.  The C port
       keeps a fixed streaming window whose arrays are memset to zero; without
       this guard, in-window but not-yet-generated neighbor chunks become black
       when a section mesh samples its 1-block border. */
    return flat_chunk_generated_at_block(x, z);
}

static int flat_player_columns_generated_at(float px, float pz) {
    float xs[3] = { px, px - 0.30f, px + 0.30f };
    float zs[3] = { pz, pz - 0.30f, pz + 0.30f };
    for (int iz = 0; iz < 3; iz++) {
        for (int ix = 0; ix < 3; ix++) {
            int x = (int)floorf(xs[ix]);
            int z = (int)floorf(zs[iz]);
            if (!flat_chunk_generated_at_block(x, z)) return 0;
        }
    }
    return 1;
}

static int flat_section_index_valid(int sy) {
    return sy >= 0 && sy < FLAT_RENDER_SECTIONS_Y;
}

static int flat_scan_section_nonempty(int lcx, int lcz, int sy) {
    if (!flat_local_chunk_valid(lcx, lcz) || !flat_section_index_valid(sy)) return 0;
    int x0 = lcx * FLAT_RENDER_CHUNK;
    int z0 = lcz * FLAT_RENDER_CHUNK;
    int y0 = FLAT_WORLD_Y_MIN + sy * FLAT_RENDER_SECTION;
    int y1 = y0 + FLAT_RENDER_SECTION;
    if (y1 > FLAT_WORLD_Y_MAX + 1) y1 = FLAT_WORLD_Y_MAX + 1;
    for (int y = y0; y < y1; y++) {
        int yi = flat_y_index(y);
        for (int z = z0; z < z0 + FLAT_RENDER_CHUNK; z++) {
            for (int x = x0; x < x0 + FLAT_RENDER_CHUNK; x++) {
                if (g_flat_blocks[yi][flat_storage_z_local(z)][flat_storage_x_local(x)] != 0) return 1;
            }
        }
    }
    return 0;
}

static int flat_refresh_section_occupancy(int lcx, int lcz, int sy) {
    if (!flat_local_chunk_valid(lcx, lcz) || !flat_section_index_valid(sy)) return 0;
    unsigned short bit = (unsigned short)(1u << sy);
    int nonempty = flat_scan_section_nonempty(lcx, lcz, sy);
    if (nonempty) g_flat_chunk_section_non_empty_mask[lcz][lcx] |= bit;
    else g_flat_chunk_section_non_empty_mask[lcz][lcx] &= (unsigned short)~bit;
    return nonempty;
}

static unsigned short flat_refresh_chunk_occupancy(int lcx, int lcz) {
    if (!flat_local_chunk_valid(lcx, lcz)) return 0;
    unsigned short mask = 0;
    for (int sy = 0; sy < FLAT_RENDER_SECTIONS_Y; sy++) {
        if (flat_scan_section_nonempty(lcx, lcz, sy)) mask |= (unsigned short)(1u << sy);
    }
    g_flat_chunk_section_non_empty_mask[lcz][lcx] = mask;
    return mask;
}

static void flat_update_section_after_block_change(int x, int y, int z, int new_id) {
    if (!flat_in_bounds(x, y, z)) return;
    int lcx = flat_local_chunk_x(x);
    int lcz = flat_local_chunk_z(z);
    int sy = flat_section_y_for_world(y);
    if (!flat_local_chunk_valid(lcx, lcz) || !flat_section_index_valid(sy)) return;
    unsigned short bit = (unsigned short)(1u << sy);
    if (new_id != 0) {
        g_flat_chunk_section_non_empty_mask[lcz][lcx] |= bit;
    } else if (g_flat_chunk_section_non_empty_mask[lcz][lcx] & bit) {
        if (!flat_refresh_section_occupancy(lcx, lcz, sy) && sy>g_flat_retained_section[lcz][lcx])
            g_flat_retained_section[lcz][lcx]=(unsigned char)sy;
    }
}

static int flat_get_block(int x, int y, int z) {
    if (g_async_mesh_blocks) {
        if (x < g_async_mesh_x0 || y < g_async_mesh_y0 || z < g_async_mesh_z0 ||
            x >= g_async_mesh_x0 + g_async_mesh_w ||
            y >= g_async_mesh_y0 + g_async_mesh_h ||
            z >= g_async_mesh_z0 + g_async_mesh_d) return 0;
        int ix = x - g_async_mesh_x0;
        int iy = y - g_async_mesh_y0;
        int iz = z - g_async_mesh_z0;
        return g_async_mesh_blocks[((iy * g_async_mesh_d) + iz) * g_async_mesh_w + ix];
    }
    if (!flat_in_bounds(x, y, z)) return 0;
    if (!flat_chunk_has_render_data_at_block(x, z)) return 0;
    return g_flat_blocks[flat_y_index(y)][flat_storage_z_index(z)][flat_storage_index(x)];
}

static int flat_get_meta(int x, int y, int z) {
    if (g_async_mesh_meta) {
        if (x < g_async_mesh_x0 || y < g_async_mesh_y0 || z < g_async_mesh_z0 ||
            x >= g_async_mesh_x0 + g_async_mesh_w ||
            y >= g_async_mesh_y0 + g_async_mesh_h ||
            z >= g_async_mesh_z0 + g_async_mesh_d) return 0;
        int ix = x - g_async_mesh_x0;
        int iy = y - g_async_mesh_y0;
        int iz = z - g_async_mesh_z0;
        return g_async_mesh_meta[((iy * g_async_mesh_d) + iz) * g_async_mesh_w + ix];
    }
    if (!flat_in_bounds(x, y, z)) return 0;
    if (!flat_chunk_has_render_data_at_block(x, z)) return 0;
    return g_flat_meta[flat_y_index(y)][flat_storage_z_index(z)][flat_storage_index(x)];
}

/* Fluid level metadata (Beta): 0 source, 1-7 flow decay, bit 0x8 = falling.
   g_flat_meta mirrors this only for liquid blocks so existing chunk-delta saves
   preserve fluid state without losing door/stairs/chest metadata. */
#define FLUID_LEVEL_MAX 7
#define FLUID_FALLING 0x8
static int block_is_liquid(int id);
static int block_is_water(int id);
static int block_is_lava(int id);
static int block_is_flowing_liquid(int id);
static int flat_get_level(int x, int y, int z) {
    if (g_async_mesh_levels) {
        if (x < g_async_mesh_x0 || y < g_async_mesh_y0 || z < g_async_mesh_z0 ||
            x >= g_async_mesh_x0 + g_async_mesh_w ||
            y >= g_async_mesh_y0 + g_async_mesh_h ||
            z >= g_async_mesh_z0 + g_async_mesh_d) return 0;
        int ix = x - g_async_mesh_x0;
        int iy = y - g_async_mesh_y0;
        int iz = z - g_async_mesh_z0;
        return g_async_mesh_levels[((iy * g_async_mesh_d) + iz) * g_async_mesh_w + ix];
    }
    if (!flat_in_bounds(x, y, z)) return 0;
    if (!flat_chunk_has_render_data_at_block(x, z)) return 0;
    return g_flat_levels[flat_y_index(y)][flat_storage_z_index(z)][flat_storage_index(x)];
}


static int flat_section_has_storage_at_block(int x, int y, int z) {
    if (!flat_in_bounds(x, y, z)) return 0;
    if (!flat_chunk_has_render_data_at_block(x, z)) return 0;
    int lcx = flat_local_chunk_x(x);
    int lcz = flat_local_chunk_z(z);
    int sy = flat_section_y_for_world(y);
    if (!flat_local_chunk_valid(lcx, lcz) || !flat_section_index_valid(sy)) return 0;
    return (g_flat_chunk_section_non_empty_mask[lcz][lcx] & (unsigned short)(1u << sy)) != 0;
}

static int flat_get_sky_light(int x, int y, int z) {
    if (g_async_mesh_sky_light) {
        if (x < g_async_mesh_x0 || y < g_async_mesh_y0 || z < g_async_mesh_z0 ||
            x >= g_async_mesh_x0 + g_async_mesh_w ||
            y >= g_async_mesh_y0 + g_async_mesh_h ||
            z >= g_async_mesh_z0 + g_async_mesh_d) return flat_java_default_sky_light();
        int ix = x - g_async_mesh_x0;
        int iy = y - g_async_mesh_y0;
        int iz = z - g_async_mesh_z0;
        return g_async_mesh_sky_light[((iy * g_async_mesh_d) + iz) * g_async_mesh_w + ix] & 15;
    }
    if (y < FLAT_WORLD_Y_MIN) return 0;
    if (y > FLAT_WORLD_Y_MAX) return flat_java_default_sky_light();
    if (!flat_in_bounds(x, y, z)) return flat_java_default_sky_light();
    if (!flat_section_has_storage_at_block(x, y, z)) return flat_java_default_sky_light();
    return g_flat_sky_light[flat_y_index(y)][flat_storage_z_index(z)][flat_storage_index(x)] & 15;
}

static int flat_get_block_light(int x, int y, int z) {
    if (g_async_mesh_block_light) {
        if (x < g_async_mesh_x0 || y < g_async_mesh_y0 || z < g_async_mesh_z0 ||
            x >= g_async_mesh_x0 + g_async_mesh_w ||
            y >= g_async_mesh_y0 + g_async_mesh_h ||
            z >= g_async_mesh_z0 + g_async_mesh_d) return 0;
        int ix = x - g_async_mesh_x0;
        int iy = y - g_async_mesh_y0;
        int iz = z - g_async_mesh_z0;
        return g_async_mesh_block_light[((iy * g_async_mesh_d) + iz) * g_async_mesh_w + ix] & 15;
    }
    if (!flat_in_bounds(x, y, z)) return 0;
    /* Chunk.setLightValue can allocate light storage even in pure air. */
    if (!flat_chunk_has_render_data_at_block(x, z)) return 0;
    return g_flat_block_light[flat_y_index(y)][flat_storage_z_index(z)][flat_storage_index(x)] & 15;
}

static int flat_light_opacity_for_id(int id) {
    /* Mirrors Java 1.2.5 Block.lightOpacity[] for the block ids this C port has.
       This is intentionally separate from collision/render occlusion: glass does
       not block light, leaves block one level, and water/ice block three levels. */
    if (id == 0) return 0;
    if (id == BLOCK_WATER || id == BLOCK_STILL_WATER) return g_opts.sf_clear_water ? 1 : 3;
    if (id == BLOCK_ICE) return 3;
    if (id == BLOCK_LEAVES || id == BLOCK_WEB) return 1;
    if (id == BLOCK_GLASS || id == BLOCK_GLASS_PANE || id == BLOCK_IRON_BARS ||
        id == BLOCK_SNOW_LAYER || id == BLOCK_END_PORTAL || id == BLOCK_END_PORTAL_FRAME) return 0;
    if (id == BLOCK_SAPLING || id == BLOCK_YELLOW_FLOWER || id == BLOCK_RED_ROSE ||
        id == BLOCK_BROWN_MUSHROOM || id == BLOCK_RED_MUSHROOM || id == BLOCK_TORCH ||
        id == BLOCK_FIRE || id == BLOCK_REDSTONE_WIRE || id == BLOCK_REDSTONE_TORCH_OFF ||
        id == BLOCK_REDSTONE_TORCH_ON || id == BLOCK_REEDS || id == BLOCK_LADDER ||
        id == BLOCK_RAILS || id == BLOCK_SIGN_POST || id == BLOCK_WALL_SIGN ||
        id == BLOCK_LEVER || id == BLOCK_STONE_BUTTON || id == BLOCK_WOOD_DOOR ||
        id == BLOCK_IRON_DOOR || id == BLOCK_PORTAL || id == BLOCK_CROPS ||
        id == BLOCK_TALL_GRASS || id == BLOCK_DEAD_BUSH || id == BLOCK_VINE ||
        id == BLOCK_LILY_PAD || id == BLOCK_NETHER_WART || id == BLOCK_PUMPKIN_STEM ||
        id == BLOCK_MELON_STEM || id == BLOCK_STONE_PRESSURE_PLATE ||
        id == BLOCK_WOOD_PRESSURE_PLATE || id == BLOCK_CHEST || id == BLOCK_FENCE ||
        id == BLOCK_NETHER_BRICK_FENCE || id == BLOCK_FENCE_GATE || id == BLOCK_CACTUS) return 0;
    if (id == BLOCK_BED || id == BLOCK_POWERED_RAIL || id == BLOCK_DETECTOR_RAIL ||
        id == BLOCK_STICKY_PISTON || id == BLOCK_PISTON || id == BLOCK_PISTON_EXTENSION ||
        id == BLOCK_PISTON_MOVING || id == BLOCK_MOB_SPAWNER || id == BLOCK_CAKE ||
        id == BLOCK_REDSTONE_REPEATER_OFF || id == BLOCK_REDSTONE_REPEATER_ON ||
        id == BLOCK_TRAPDOOR || id == BLOCK_ENCHANTMENT_TABLE || id == BLOCK_BREWING_STAND ||
        id == BLOCK_CAULDRON || id == BLOCK_DRAGON_EGG) return 0;
    /* Java slabs/stairs/farmland still have lightOpacity 255; they get smooth
       visible light from Block.useNeighborBrightness instead of opacity hacks. */
    return 255;
}

static int flat_block_light_value_for_id(int id) {
    /* Mirrors Java 1.2.5 Block.lightValue[] = (int)(15.0F * setLightValue()). */
    switch (id) {
        case BLOCK_LAVA:
        case BLOCK_STILL_LAVA:
        case BLOCK_FIRE:
        case BLOCK_GLOWSTONE:
        case BLOCK_JACK_O_LANTERN:
        case BLOCK_LOCKED_CHEST:
        case BLOCK_END_PORTAL:
        case BLOCK_REDSTONE_LAMP_ON:
            return 15;
        case BLOCK_TORCH:
            return 14; /* 15/16 */
        case BLOCK_FURNACE_LIT:
            return 13; /* 14/16 */
        case BLOCK_REDSTONE_TORCH_ON:
            return 7;  /* 1/2 */
        case BLOCK_REDSTONE_ORE_GLOWING:
        case BLOCK_REDSTONE_REPEATER_ON:
            return 9;  /* 10/16 */
        case BLOCK_PORTAL:
            return 11; /* 12/16 */
        case BLOCK_BROWN_MUSHROOM:
        case BLOCK_BREWING_STAND:
        case BLOCK_END_PORTAL_FRAME:
        case BLOCK_DRAGON_EGG:
            return 1;  /* 2/16 */
        default:
            return 0;
    }
}

static int flat_sky_light_after_block(int incoming, int id) {
    if (incoming <= 0) return 0;
    if (incoming > 15) incoming = 15;
    int opacity = flat_light_opacity_for_id(id);
    /* Only unfiltered sky travels down through air without decay. */
    if (opacity <= 0) return incoming == 15 ? 15 : incoming - 1;
    if (opacity >= 255) return 0;
    incoming -= opacity;
    if (incoming < 0) incoming = 0;
    return incoming;
}

static float flat_light_level_brightness_base(int level, float base) {
    if (level < 0) level = 0;
    if (level > 15) level = 15;
    /* WorldProvider.generateLightBrightnessTable(); base=0.0 overworld, 0.1 nether. */
    float inv = 1.0f - (float)level / 15.0f;
    return (1.0f - inv) / (inv * 3.0f + 1.0f) * (1.0f - base) + base;
}

static int flat_dimension_has_sky(int dimension) {
    return dimension == PEX_DIM_OVERWORLD;
}

static int flat_current_dimension_has_sky(void) {
    return flat_dimension_has_sky(g_current_dimension);
}

static float flat_light_table_base_for_dimension(int dimension) {
    /* Java-style provider brightness: Nether has no skylight, but it is not
       pitch black.  Its WorldProvider uses a 0.1F base brightness table. */
    return (dimension == PEX_DIM_NETHER) ? 0.1f : 0.0f;
}

static float flat_light_table_base(void) {
    return flat_light_table_base_for_dimension(g_current_dimension);
}

static float flat_light_level_brightness(int level) {
    return flat_light_level_brightness_base(level, flat_light_table_base());
}
static float flat_light_sun_angle(void) {
    int t = (int)(g_world_time % 24000LL);
    if (t < 0) t += 24000;
    float a = ((float)t + 1.0f) / 24000.0f - 0.25f;
    if (a < 0.0f) a += 1.0f;
    if (a > 1.0f) a -= 1.0f;
    {
        float raw = a;
        a = 1.0f - (float)((cos((double)a * M_PI) + 1.0) / 2.0);
        a = raw + (a - raw) / 3.0f;
    }
    return a;
}

static int flat_skylight_subtracted(void) {
    /* World.calculateSkylightSubtracted uses separate rain and thunder factors. */
    float a = flat_light_sun_angle();
    float v = 1.0f - (cosf(a * (float)M_PI * 2.0f) * 2.0f + 0.5f);
    if (v < 0.0f) v = 0.0f;
    if (v > 1.0f) v = 1.0f;
    v = 1.0f - v;
    if (!g_current_dimension) {
        float rain=local_weather.rain_strength;
        v*=(1-rain*5/16)*(1-rain*local_weather.thunder_strength*5/16);
    }
    v = 1.0f - v;
    return (int)(v * 11.0f);
}


static int flat_block_can_block_grass_java(int id) {
    /* Java Block.canBlockGrass[] is true for blocks whose Material does NOT block
       grass (air/plants/circuits/snow/fire/portal), and false for normal solids,
       glass, water, leaves, cactus, doors, etc.  RenderBlocks uses it to decide
       whether diagonal AO corner samples are valid. */
    if (id == 0) return 1;
    if (id == BLOCK_SAPLING || id == BLOCK_YELLOW_FLOWER || id == BLOCK_RED_ROSE ||
        id == BLOCK_BROWN_MUSHROOM || id == BLOCK_RED_MUSHROOM || id == BLOCK_TORCH ||
        id == BLOCK_FIRE || id == BLOCK_REDSTONE_WIRE || id == BLOCK_REDSTONE_TORCH_OFF ||
        id == BLOCK_REDSTONE_TORCH_ON || id == BLOCK_REEDS || id == BLOCK_LADDER ||
        id == BLOCK_RAILS || id == BLOCK_POWERED_RAIL || id == BLOCK_DETECTOR_RAIL ||
        id == BLOCK_LEVER || id == BLOCK_STONE_BUTTON || id == BLOCK_SNOW_LAYER ||
        id == BLOCK_PORTAL || id == BLOCK_CROPS || id == BLOCK_END_PORTAL ||
        id == BLOCK_TALL_GRASS || id == BLOCK_DEAD_BUSH || id == BLOCK_VINE ||
        id == BLOCK_REDSTONE_REPEATER_OFF || id == BLOCK_REDSTONE_REPEATER_ON ||
        id == BLOCK_PUMPKIN_STEM || id == BLOCK_MELON_STEM ||
        id == BLOCK_LILY_PAD || id == BLOCK_NETHER_WART) return 1;
    return 0;
}

static int flat_uses_neighbor_brightness(int id) {
    if (id == 0) return 0; /* Java Block.useNeighborBrightness[0] remains false. */
    if (id == BLOCK_SLAB || id == BLOCK_DOUBLE_SLAB || id == BLOCK_FARMLAND ||
        id == BLOCK_BRICK_STAIRS || id == BLOCK_STONE_BRICK_STAIRS || id == BLOCK_NETHER_BRICK_STAIRS ||
        id == BLOCK_WOOD_STAIRS || id == BLOCK_COBBLE_STAIRS) return 1;
    if (flat_block_can_block_grass_java(id)) return 1;
    return 0;
}

static int flat_saved_sky_light(int x, int y, int z) {
    return flat_get_sky_light(x, y, z);
}

static int flat_saved_block_light(int x, int y, int z) {
    return flat_get_block_light(x, y, z);
}

static int flat_sample_sky_light(int x, int y, int z, int use_neighbor) {
    if (!use_neighbor || !flat_uses_neighbor_brightness(flat_get_block(x, y, z))) {
        return flat_saved_sky_light(x, y, z);
    }
    int best = flat_saved_sky_light(x, y + 1, z);
    int v = flat_saved_sky_light(x + 1, y, z); if (v > best) best = v;
    v = flat_saved_sky_light(x - 1, y, z); if (v > best) best = v;
    v = flat_saved_sky_light(x, y, z + 1); if (v > best) best = v;
    v = flat_saved_sky_light(x, y, z - 1); if (v > best) best = v;
    return best;
}

static int flat_sample_block_light(int x, int y, int z, int use_neighbor) {
    if (!use_neighbor || !flat_uses_neighbor_brightness(flat_get_block(x, y, z))) {
        return flat_saved_block_light(x, y, z);
    }
    int best = flat_saved_block_light(x, y + 1, z);
    int v = flat_saved_block_light(x + 1, y, z); if (v > best) best = v;
    v = flat_saved_block_light(x - 1, y, z); if (v > best) best = v;
    v = flat_saved_block_light(x, y, z + 1); if (v > best) best = v;
    v = flat_saved_block_light(x, y, z - 1); if (v > best) best = v;
    return best;
}

static int flat_pack_sky_block_light(int x, int y, int z, int min_block_light) {
    /* Java 1.2.5 World.getLightBrightnessForSkyBlocks(): pack saved sky and
       block light independently.  Day/night darkening belongs in the lightmap
       (`EntityRenderer.updateLightmap`), not by destructively subtracting from
       the packed sky channel. */
    int sky = flat_sample_sky_light(x, y, z, 1);
    int block = flat_sample_block_light(x, y, z, 1);
    if (block < min_block_light) block = min_block_light;
    if (sky < 0) sky = 0;
    if (sky > 15) sky = 15;
    if (block < 0) block = 0;
    if (block > 15) block = 15;
    return (sky << 20) | (block << 4);
}

static int flat_daylight_adjusted_light(int x, int y, int z, int min_block_light) {
    /* Java World/Chunk.getBlockLightValue(..., skylightSubtracted) path used for
       gameplay tests such as passive-mob spawning: sky is reduced by current
       skylightSubtracted, then compared against block light. */
    int sky = flat_sample_sky_light(x, y, z, 1) - flat_skylight_subtracted();
    int block = flat_sample_block_light(x, y, z, 1);
    if (block < min_block_light) block = min_block_light;
    if (sky < 0) sky = 0;
    if (sky > 15) sky = 15;
    if (block < 0) block = 0;
    if (block > 15) block = 15;
    return (sky > block) ? sky : block;
}

static int flat_block_mixed_brightness(int id, int x, int y, int z) {
    return flat_pack_sky_block_light(x, y, z, flat_block_light_value_for_id(id));
}

static int flat_combined_light(int x, int y, int z) {
    return flat_daylight_adjusted_light(x, y, z, 0);
}

static float flat_light_sun_brightness(float partial) {
    /* World.func_35464_b(float) */
    float a = flat_light_sun_angle();
    (void)partial;
    float v = 1.0f - (cosf(a * (float)M_PI * 2.0f) * 2.0f + 0.2f);
    if (v < 0.0f) v = 0.0f;
    if (v > 1.0f) v = 1.0f;
    v = 1.0f - v;
    if (!g_current_dimension) {
        float rain=local_weather.rain_strength;
        v*=(1-rain*5/16)*(1-rain*local_weather.thunder_strength*5/16);
    }
    return v * 0.8f + 0.2f;
}

static float world_lightmap_dark_factor(void) {
    /* Debug-only readout of the Java 1.2.5 sun-brightness darkening used by the
       CPU lightmap path.  This value is not used as a screen/world overlay. */
    float alpha = 1.0f - flat_light_sun_brightness(1.0f);
    if (alpha < 0.0f) alpha = 0.0f;
    if (alpha > 1.0f) alpha = 1.0f;
    return alpha;
}

static unsigned int flat_current_lightmap_version(void) {
    /* Draw-time CPU lightmap cache key only.  Java keeps chunk mesh/light
       coordinates stable and updates EntityRenderer's lightmap texture when the
       sun changes; this must never be used to dirty or invalidate sections. */
    int sun = (int)(flat_light_sun_brightness(1.0f) * 32.0f + 0.5f);
    int gamma = (int)(g_opts.sf_gamma * 255.0f + 0.5f);
    if (sun < 0) sun = 0;
    if (sun > 32) sun = 32;
    if (gamma < 0) gamma = 0;
    if (gamma > 255) gamma = 255;
    return (unsigned int)(1 + sun + gamma * 33 + (g_current_dimension + 1) * 8448);
}

static void flat_lightmap_texel(int packed, float *r, float *g, float *b) {
    /* CPU-side equivalent of EntityRenderer.updateLightmap() for the normal
       overworld, torchFlickerX=0, no lightning.  Java/StivuFine apply gamma by
       blending each channel toward 1.0 - (1.0 - channel)^4, then applying the
       final 0.96 + 0.03 pass.  This renderer still bakes the current lightmap
       result into section vertex colors, so lightmap changes refresh draw-time
       colors without invalidating geometry on CPU-mesh backends. */
    int sky = (packed >> 20) & 15;
    int block = (packed >> 4) & 15;
    float sun = flat_light_sun_brightness(1.0f);
    float light_sky = flat_light_level_brightness(sky) * (sun * 0.95f + 0.05f);
    float light_block = flat_light_level_brightness(block) * 1.5f;
    float sky_rg = light_sky * (sun * 0.65f + 0.35f);
    float torch_g = light_block * ((light_block * 0.6f + 0.4f) * 0.6f + 0.4f);
    float torch_b = light_block * (light_block * light_block * 0.6f + 0.4f);
    float rr = sky_rg + light_block;
    float gg = sky_rg + torch_g;
    float bb = light_sky + torch_b;
    rr = rr * 0.96f + 0.03f;
    gg = gg * 0.96f + 0.03f;
    bb = bb * 0.96f + 0.03f;
    if (g_current_dimension == 1) {
        rr = 0.22f + light_block * 0.75f;
        gg = 0.28f + torch_g * 0.75f;
        bb = 0.25f + torch_b * 0.75f;
    }
    if (rr > 1.0f) rr = 1.0f; if (gg > 1.0f) gg = 1.0f; if (bb > 1.0f) bb = 1.0f;
    {
        float gamma = g_opts.sf_gamma;
        float ir = 1.0f - rr;
        float ig = 1.0f - gg;
        float ib = 1.0f - bb;
        if (gamma < 0.0f) gamma = 0.0f;
        if (gamma > 1.0f) gamma = 1.0f;
        ir = 1.0f - ir * ir * ir * ir;
        ig = 1.0f - ig * ig * ig * ig;
        ib = 1.0f - ib * ib * ib * ib;
        rr = rr * (1.0f - gamma) + ir * gamma;
        gg = gg * (1.0f - gamma) + ig * gamma;
        bb = bb * (1.0f - gamma) + ib * gamma;
    }
    rr = rr * 0.96f + 0.03f;
    gg = gg * 0.96f + 0.03f;
    bb = bb * 0.96f + 0.03f;
    if (rr > 1.0f) rr = 1.0f; if (gg > 1.0f) gg = 1.0f; if (bb > 1.0f) bb = 1.0f;
    if (rr < 0.0f) rr = 0.0f; if (gg < 0.0f) gg = 0.0f; if (bb < 0.0f) bb = 0.0f;
    *r = rr; *g = gg; *b = bb;
}

/* The GL lightmap samples texel centers with linear filtering. Particle
   channels can contain fractions of a light level even in a uniform cell. */
static void flat_lightmap_color(int packed, float *r, float *g, float *b) {
    int x = packed & 255, y = (packed >> 16) & 255;
    if (x > 240) x = 240;
    if (y > 240) y = 240;
    if (!((x | y) & 15)) {
        flat_lightmap_texel((y << 16) | x,r,g,b);
        return;
    }
    float fx=(x&15)/16.f, fy=(y&15)/16.f;
    *r=*g=*b=0;
    for (int j=0;j<=!!fy;j++) for (int k=0;k<=!!fx;k++) {
        float a,c,d, weight=(j?fy:1-fy)*(k?fx:1-fx);
        flat_lightmap_texel(((y/16+j)<<20)|((x/16+k)<<4),&a,&c,&d);
        *r+=weight*a; *g+=weight*c; *b+=weight*d;
    }
}

static float flat_packed_light_brightness(int packed) {
    float r, g, b;
    flat_lightmap_color(packed, &r, &g, &b);
    /* Scalar fallback for AO/particles where this renderer still has a single
       brightness channel.  Weighted luminance keeps night closer to Java's blue
       lightmap than max(sky, block) did. */
    return r * 0.30f + g * 0.59f + b * 0.11f;
}

static void flat_light_color(int x, int y, int z, float *r, float *g, float *b) {
    flat_lightmap_color(flat_pack_sky_block_light(x, y, z, 0), r, g, b);
}

static float flat_light_brightness(int x, int y, int z) {
    return flat_packed_light_brightness(flat_pack_sky_block_light(x, y, z, 0));
}

typedef struct FlatLightQueueCell { short x, y, z; } FlatLightQueueCell;

static void flat_light_enqueue(FlatLightQueueCell *q, int *tail, int cap, int x, int y, int z,
                               int x0, int y0, int z0) {
    if (*tail >= cap) return;
    q[*tail].x = (short)(x - x0);
    q[*tail].y = (short)(y - y0);
    q[*tail].z = (short)(z - z0);
    (*tail)++;
}

static void flat_propagate_light_region(unsigned char *arr, int x0, int y0, int z0, int x1, int y1, int z1,
                                        FlatLightQueueCell *q, int head, int tail) {
    int w = x1 - x0 + 1;
    int h = y1 - y0 + 1;
    int d = z1 - z0 + 1;
    const int dx[6] = { 1, -1, 0, 0, 0, 0 };
    const int dy[6] = { 0, 0, 1, -1, 0, 0 };
    const int dz[6] = { 0, 0, 0, 0, 1, -1 };
    while (head < tail) {
        int lx = q[head].x, ly = q[head].y, lz = q[head].z;
        head++;
        int idx = ((ly * d) + lz) * w + lx;
        int src = arr[idx] & 15;
        if (src <= 1) continue;
        int wx = x0 + lx, wy = y0 + ly, wz = z0 + lz;
        for (int i = 0; i < 6; ++i) {
            int nx = wx + dx[i], ny = wy + dy[i], nz = wz + dz[i];
            if (nx < x0 || nx > x1 || ny < y0 || ny > y1 || nz < z0 || nz > z1) continue;
            /* A flood cannot cross an unloaded chunk and re-enter a cave. */
            if ((((wx ^ nx) | (wz ^ nz)) & ~15) && !flat_chunk_generated_at_block(nx, nz)) continue;
            int opacity = flat_light_opacity_for_id(flat_get_block(nx, ny, nz));
            if (opacity < 1) opacity = 1;
            int nv = src - opacity;
            if (nv <= 0) continue;
            int nlx = nx - x0, nly = ny - y0, nlz = nz - z0;
            int nidx = ((nly * d) + nlz) * w + nlx;
            if (nv > (arr[nidx] & 15)) {
                arr[nidx] = (unsigned char)nv;
                if (tail < w * h * d) {
                    q[tail].x = (short)nlx;
                    q[tail].y = (short)nly;
                    q[tail].z = (short)nlz;
                    tail++;
                }
            }
        }
    }
}

static void flat_relight_region(int rx0, int rz0, int rx1, int rz1, int margin, int propagate_sky) {
    if (rx1 < rx0) { int t = rx0; rx0 = rx1; rx1 = t; }
    if (rz1 < rz0) { int t = rz0; rz0 = rz1; rz1 = t; }
    if (margin < 0) margin = 0;
    if (margin > 16) margin = 16;

    /* Inner commit rectangle: only this area is allowed to publish changed light
       and dirty render sections.  The surrounding margin is a private influence
       buffer used to import boundary light, so a repair does not repaint a huge
       expanded rectangle or create delayed black/white patches. */
    int cx0 = rx0, cx1 = rx1;
    int cz0 = rz0, cz1 = rz1;
    if (cx0 < g_flat_world_origin_x) cx0 = g_flat_world_origin_x;
    if (cz0 < g_flat_world_origin_z) cz0 = g_flat_world_origin_z;
    if (cx1 >= g_flat_world_origin_x + FLAT_WORLD_SIZE) cx1 = g_flat_world_origin_x + FLAT_WORLD_SIZE - 1;
    if (cz1 >= g_flat_world_origin_z + FLAT_WORLD_SIZE) cz1 = g_flat_world_origin_z + FLAT_WORLD_SIZE - 1;
    if (cx1 < cx0 || cz1 < cz0) return;

    int x0 = rx0 - margin, x1 = rx1 + margin;
    int z0 = rz0 - margin, z1 = rz1 + margin;
    if (x0 < g_flat_world_origin_x) x0 = g_flat_world_origin_x;
    if (z0 < g_flat_world_origin_z) z0 = g_flat_world_origin_z;
    if (x1 >= g_flat_world_origin_x + FLAT_WORLD_SIZE) x1 = g_flat_world_origin_x + FLAT_WORLD_SIZE - 1;
    if (z1 >= g_flat_world_origin_z + FLAT_WORLD_SIZE) z1 = g_flat_world_origin_z + FLAT_WORLD_SIZE - 1;
    int y0 = FLAT_WORLD_Y_MIN, y1 = FLAT_WORLD_Y_MAX;
    if (x1 < x0 || z1 < z0) return;

    LONG emitter_stamp = InterlockedCompareExchange(&g_flat_emitter_revision,0,0);
    int origin_x_stamp = g_flat_world_origin_x;
    int origin_z_stamp = g_flat_world_origin_z;
    unsigned int terrain_stamp[FLAT_RENDER_SECTIONS_Y][FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    memcpy(terrain_stamp, g_flat_section_mesh_version, sizeof(terrain_stamp));

    int w = x1 - x0 + 1;
    int h = y1 - y0 + 1;
    int d = z1 - z0 + 1;
    int cap = w * h * d;
    int has_sky = flat_current_dimension_has_sky();
    unsigned char *sky = (unsigned char*)calloc((size_t)cap, 1);
    unsigned char *block = (unsigned char*)calloc((size_t)cap, 1);
    FlatLightQueueCell *q = (FlatLightQueueCell*)malloc(sizeof(FlatLightQueueCell) * (size_t)cap);
    if (!sky || !block || !q) {
        pex_logf("lighting region failed alloc x=%d..%d z=%d..%d cap=%d", x0, x1, z0, z1, cap);
        free(sky); free(block); free(q); return;
    }

    unsigned char changed_sections[FLAT_RENDER_SECTIONS_Y][FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    unsigned char changed_chunks[FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    memset(changed_sections, 0, sizeof(changed_sections));
    memset(changed_chunks, 0, sizeof(changed_chunks));
    int changed_section_count = 0;

    /* Exact direct sunlight math.  Open-sky air remains 15; water/leaves reduce by
       their Java light opacity; full opaque blocks stop direct sky. */
    for (int z = z0; z <= z1; ++z) {
        for (int x = x0; x <= x1; ++x) {
            /* Missing chunks look like air to the renderer. They must never
               seed sunlight into the persistent light field of a loaded cave. */
            if (!flat_chunk_generated_at_block(x, z)) continue;
            int light = has_sky ? 15 : 0;
            for (int y = y1; y >= y0; --y) {
                int idx = (((y - y0) * d) + (z - z0)) * w + (x - x0);
                int bid = flat_get_block(x, y, z);
                light = flat_sky_light_after_block(light, bid);
                sky[idx] = (unsigned char)(light & 15);
            }
        }
    }

    /* Boundary import.  A region-local solve without border light is mathematically
       wrong: light entering from neighboring chunks gets cut off, which is exactly
       how repaired areas became a little too dark.  Import the saved boundary into
       the private buffer, then propagate inward. */
    int tail = 0;
    for (int z = z0; z <= z1; ++z) {
        for (int x = x0; x <= x1; ++x) {
            if (x != x0 && x != x1 && z != z0 && z != z1) continue;
            if (!flat_chunk_generated_at_block(x, z)) continue;
            for (int y = y0; y <= y1; ++y) {
                int idx = (((y - y0) * d) + (z - z0)) * w + (x - x0);
                int bid = flat_get_block(x, y, z);
                int opaque_stop = (flat_light_opacity_for_id(bid) >= 255 && flat_block_light_value_for_id(bid) <= 0);
                if (!opaque_stop) {
                    int sv = flat_saved_sky_light(x, y, z);
                    if (sv > (sky[idx] & 15)) sky[idx] = (unsigned char)(sv & 15);
                    int bv = flat_saved_block_light(x, y, z);
                    if (bv > (block[idx] & 15)) block[idx] = (unsigned char)(bv & 15);
                }
            }
        }
    }

    if (propagate_sky && has_sky) {
        tail = 0;
        for (int z = z0; z <= z1; ++z) {
            for (int x = x0; x <= x1; ++x) {
                for (int y = y0; y <= y1; ++y) {
                    int idx = (((y - y0) * d) + (z - z0)) * w + (x - x0);
                    int v = sky[idx] & 15;
                    if (v <= 1) continue;
                    /* Open air dominates a full-height solve. A sky cell
                       cannot brighten a neighbor already at v-1 or higher. */
                    int stride = w*d;
                    if ((x==x0 || sky[idx-1]>=v-1) && (x==x1 || sky[idx+1]>=v-1) &&
                        (z==z0 || sky[idx-w]>=v-1) && (z==z1 || sky[idx+w]>=v-1) &&
                        (y==y0 || sky[idx-stride]>=v-1) && (y==y1 || sky[idx+stride]>=v-1)) continue;
                    int bid = flat_get_block(x, y, z);
                    if (flat_light_opacity_for_id(bid) >= 255 && flat_block_light_value_for_id(bid) <= 0) continue;
                    flat_light_enqueue(q, &tail, cap, x, y, z, x0, y0, z0);
                }
            }
        }
        if (tail > 0) flat_propagate_light_region(sky, x0, y0, z0, x1, y1, z1, q, 0, tail);
    }

    tail = 0;
    for (int z = z0; z <= z1; ++z) {
        for (int x = x0; x <= x1; ++x) {
            for (int y = y0; y <= y1; ++y) {
                int v = flat_block_light_value_for_id(flat_get_block(x, y, z));
                if (v <= 0) continue;
                int idx = (((y - y0) * d) + (z - z0)) * w + (x - x0);
                if (v > (block[idx] & 15)) block[idx] = (unsigned char)(v & 15);
                flat_light_enqueue(q, &tail, cap, x, y, z, x0, y0, z0);
            }
        }
    }
    /* Also enqueue imported boundary block light after sources were seeded. */
    for (int z = z0; z <= z1; ++z) {
        for (int x = x0; x <= x1; ++x) {
            if (!(x == x0 || x == x1 || z == z0 || z == z1)) continue;
            for (int y = y0; y <= y1; ++y) {
                int idx = (((y - y0) * d) + (z - z0)) * w + (x - x0);
                if ((block[idx] & 15) > 1) flat_light_enqueue(q, &tail, cap, x, y, z, x0, y0, z0);
            }
        }
    }
    if (tail > 0) flat_propagate_light_region(block, x0, y0, z0, x1, y1, z1, q, 0, tail);

    /* If terrain/remap changed while the worker was solving, do not publish a
       buffer computed from old blocks.  Requeue the inner area and let a fresh job
       recompute it from the new terrain state. */
    int stale_terrain = 0;
    if (origin_x_stamp != g_flat_world_origin_x || origin_z_stamp != g_flat_world_origin_z) stale_terrain = 1;
    int lcx0 = flat_local_chunk_x(cx0), lcx1 = flat_local_chunk_x(cx1);
    int lcz0 = flat_local_chunk_z(cz0), lcz1 = flat_local_chunk_z(cz1);
    for (int lcz = lcz0; !stale_terrain && lcz <= lcz1; ++lcz) {
        for (int lcx = lcx0; !stale_terrain && lcx <= lcx1; ++lcx) {
            if (!flat_local_chunk_valid(lcx, lcz)) { stale_terrain = 1; break; }
            for (int sy = 0; sy < FLAT_RENDER_SECTIONS_Y; ++sy) {
                if (terrain_stamp[sy][lcz][lcx] != g_flat_section_mesh_version[sy][lcz][lcx]) {
                    stale_terrain = 1;
                    break;
                }
            }
        }
    }
    int calc_lcx0 = flat_local_chunk_x(x0), calc_lcx1 = flat_local_chunk_x(x1);
    int calc_lcz0 = flat_local_chunk_z(z0), calc_lcz1 = flat_local_chunk_z(z1);
    if (stale_terrain) {
        free(sky); free(block); free(q);
        flat_mark_light_dirty_region(cx0, cz0, cx1, cz1);
        pex_logf_trace("lighting region discarded stale terrain x=%d..%d z=%d..%d", cx0, cx1, cz0, cz1);
        return;
    }

    flat_light_commit_lock_ensure();
    EnterCriticalSection(&g_flat_light_commit_cs);
    int stale_commit = emitter_stamp != g_flat_emitter_revision;
    if (origin_x_stamp != g_flat_world_origin_x || origin_z_stamp != g_flat_world_origin_z) stale_commit = 1;
    for (int lcz = lcz0; !stale_commit && lcz <= lcz1; ++lcz) {
        for (int lcx = lcx0; !stale_commit && lcx <= lcx1; ++lcx) {
            if (!flat_local_chunk_valid(lcx, lcz)) { stale_commit = 1; break; }
            for (int sy = 0; sy < FLAT_RENDER_SECTIONS_Y; ++sy) {
                if (terrain_stamp[sy][lcz][lcx] != g_flat_section_mesh_version[sy][lcz][lcx]) { stale_commit = 1; break; }
            }
        }
    }
    for (int lcz = calc_lcz0; !stale_commit && lcz <= calc_lcz1; ++lcz) {
        for (int lcx = calc_lcx0; !stale_commit && lcx <= calc_lcx1; ++lcx) {
            if (!flat_local_chunk_valid(lcx, lcz)) stale_commit = 1;
        }
    }
    if (stale_commit) {
        LeaveCriticalSection(&g_flat_light_commit_cs);
        free(sky); free(block); free(q);
        flat_mark_light_dirty_region(cx0, cz0, cx1, cz1);
        pex_logf_trace("lighting region discarded stale before commit x=%d..%d z=%d..%d", cx0, cx1, cz0, cz1);
        return;
    }
    g_flat_light_commit_in_progress = 1;
    for (int z = cz0; z <= cz1; ++z) {
        int fz = flat_z_index(z);
        int pz = flat_storage_z_index(z);
        int lcz = fz / FLAT_RENDER_CHUNK;
        for (int x = cx0; x <= cx1; ++x) {
            int fx = flat_index(x);
            if (!flat_chunk_generated_at_block(x, z)) continue;
            int px = flat_storage_index(x);
            int lcx = fx / FLAT_RENDER_CHUNK;
            for (int y = y0; y <= y1; ++y) {
                int yi = flat_y_index(y);
                int idx = (((y - y0) * d) + (z - z0)) * w + (x - x0);
                unsigned char new_sky = (unsigned char)(sky[idx] & 15);
                unsigned char new_block = (unsigned char)(block[idx] & 15);
                if ((g_flat_sky_light[yi][pz][px] & 15) != new_sky ||
                    (g_flat_block_light[yi][pz][px] & 15) != new_block) {
                    int lsy = yi / FLAT_RENDER_SECTION;
                    if (flat_section_index_valid(lsy) && flat_local_chunk_valid(lcx, lcz)) {
                        if (!changed_sections[lsy][lcz][lcx]) {
                            changed_sections[lsy][lcz][lcx] = 1;
                            changed_section_count++;
                        }
                        changed_chunks[lcz][lcx] = 1;
                        if ((fx & (FLAT_RENDER_CHUNK - 1)) == 0 && flat_local_chunk_valid(lcx - 1, lcz) && !changed_sections[lsy][lcz][lcx - 1]) { changed_sections[lsy][lcz][lcx - 1] = 1; changed_section_count++; }
                        if ((fx & (FLAT_RENDER_CHUNK - 1)) == FLAT_RENDER_CHUNK - 1 && flat_local_chunk_valid(lcx + 1, lcz) && !changed_sections[lsy][lcz][lcx + 1]) { changed_sections[lsy][lcz][lcx + 1] = 1; changed_section_count++; }
                        if ((fz & (FLAT_RENDER_CHUNK - 1)) == 0 && flat_local_chunk_valid(lcx, lcz - 1) && !changed_sections[lsy][lcz - 1][lcx]) { changed_sections[lsy][lcz - 1][lcx] = 1; changed_section_count++; }
                        if ((fz & (FLAT_RENDER_CHUNK - 1)) == FLAT_RENDER_CHUNK - 1 && flat_local_chunk_valid(lcx, lcz + 1) && !changed_sections[lsy][lcz + 1][lcx]) { changed_sections[lsy][lcz + 1][lcx] = 1; changed_section_count++; }
                        if (((y - FLAT_WORLD_Y_MIN) & (FLAT_RENDER_SECTION - 1)) == 0 && flat_section_index_valid(lsy - 1) && !changed_sections[lsy - 1][lcz][lcx]) { changed_sections[lsy - 1][lcz][lcx] = 1; changed_section_count++; }
                        if (((y - FLAT_WORLD_Y_MIN) & (FLAT_RENDER_SECTION - 1)) == FLAT_RENDER_SECTION - 1 && flat_section_index_valid(lsy + 1) && !changed_sections[lsy + 1][lcz][lcx]) { changed_sections[lsy + 1][lcz][lcx] = 1; changed_section_count++; }
                    }
                    g_flat_sky_light[yi][pz][px] = new_sky;
                    g_flat_block_light[yi][pz][px] = new_block;
                }
            }
        }
    }
    g_flat_light_commit_in_progress = 0;
    LeaveCriticalSection(&g_flat_light_commit_cs);

    for (int lcz = 0; lcz < FLAT_RENDER_CHUNKS; ++lcz) {
        for (int lcx = 0; lcx < FLAT_RENDER_CHUNKS; ++lcx) {
            if (changed_chunks[lcz][lcx] && g_flat_world_chunk_generated[lcz][lcx]) {
                g_flat_chunk_light_ready[lcz][lcx] = 1;
                flat_bump_light_version(lcx, lcz);
            }
        }
    }
    for (int lcz = lcz0; lcz <= lcz1; ++lcz) {
        for (int lcx = lcx0; lcx <= lcx1; ++lcx) {
            if (!flat_local_chunk_valid(lcx, lcz) || !g_flat_world_chunk_generated[lcz][lcx]) continue;
            g_flat_chunk_light_ready[lcz][lcx] = 1;

            /* A validation request represents a complete 16x16 chunk solve.  Partial
               edit-light tiles must not accidentally claim that the whole chunk is
               neighbor-perfect. */
            int wcx = floor_div16(g_flat_world_origin_x) + lcx;
            int wcz = floor_div16(g_flat_world_origin_z) + lcz;
            int wx0 = wcx * FLAT_RENDER_CHUNK;
            int wz0 = wcz * FLAT_RENDER_CHUNK;
            int fully_covered = (cx0 <= wx0 && cx1 >= wx0 + FLAT_RENDER_CHUNK - 1 &&
                                 cz0 <= wz0 && cz1 >= wz0 + FLAT_RENDER_CHUNK - 1);
            if (!fully_covered) continue;

            for (;;) {
                LONG state = InterlockedCompareExchange(&g_flat_chunk_light_repair_state[lcz][lcx], 0, 0);
                if (state == 0) {
                    g_flat_chunk_light_valid[lcz][lcx] = 1;
                    break;
                }
                if (state == 1) {
                    /* Publish validity before releasing the state.  A request racing
                       after the successful CAS will set validity back to zero and queue
                       itself; a request racing before it changes state to 2. */
                    g_flat_chunk_light_valid[lcz][lcx] = 1;
                    if (InterlockedCompareExchange(&g_flat_chunk_light_repair_state[lcz][lcx], 0, 1) == 1) break;
                    g_flat_chunk_light_valid[lcz][lcx] = 0;
                    continue;
                }
                /* At least one boundary changed while this solve was queued/running.
                   Collapse every such request into exactly one follow-up solve. */
                g_flat_chunk_light_valid[lcz][lcx] = 0;
                if (InterlockedCompareExchange(&g_flat_chunk_light_repair_state[lcz][lcx], 1, 2) == 2) {
                    stream_queue_one_chunk_light_validation(lcx, lcz);
                    break;
                }
            }
        }
    }
    for (int sy = 0; sy < FLAT_RENDER_SECTIONS_Y; ++sy) {
        for (int lcz = 0; lcz < FLAT_RENDER_CHUNKS; ++lcz) {
            for (int lcx = 0; lcx < FLAT_RENDER_CHUNKS; ++lcx) {
                if (!changed_sections[sy][lcz][lcx]) continue;
                if (flat_section_has_blocks(lcx, lcz, sy)) {
                    flat_mark_section_light_dirty(lcx, lcz, sy);
                } else {
                    g_flat_section_mesh_light_version[sy][lcz][lcx] = g_flat_chunk_light_version[lcz][lcx];
                    g_flat_section_dirty[sy][lcz][lcx] = 0;
                    g_flat_section_valid[sy][lcz][lcx] = 1;
                    g_flat_section_skip_pass[sy][lcz][lcx][0] = 1;
                    g_flat_section_skip_pass[sy][lcz][lcx][1] = 1;
                }
            }
        }
    }
    if (changed_section_count > 0) InterlockedExchange(&g_flat_light_mesh_boost_frames, 45);
    pex_logf_trace("lighting region committed inner x=%d..%d z=%d..%d calc=%d..%d,%d..%d sky_spread=%d changed_sections=%d", cx0, cx1, cz0, cz1, x0, x1, z0, z1, propagate_sky, changed_section_count);
    (void)changed_section_count;
    free(sky); free(block); free(q);
}

static void flat_recalculate_lighting_region(int rx0, int rz0, int rx1, int rz1) {
    /* The edit already includes its influence radius. Import one more
       ring for light arriving from unaffected neighbors. */
    flat_relight_region(rx0, rz0, rx1, rz1, 1, 1);
}

#ifndef FLAT_CHUNK_BLOCK_COUNT
#define FLAT_CHUNK_BLOCK_COUNT (FLAT_RENDER_CHUNK * FLAT_RENDER_CHUNK * FLAT_WORLD_HEIGHT)
#endif
static int flat_chunk_buf_index(int lx, int y, int lz);
static void flat_mark_light_dirty_region(int x0, int z0, int x1, int z1);

static void flat_relight_fast_surface_chunk(int cx, int cz) {
    int x0 = cx * 16, z0 = cz * 16;
    int x1 = x0 + 15, z1 = z0 + 15;
    if (x0 < g_flat_world_origin_x) x0 = g_flat_world_origin_x;
    if (z0 < g_flat_world_origin_z) z0 = g_flat_world_origin_z;
    if (x1 >= g_flat_world_origin_x + FLAT_WORLD_SIZE) x1 = g_flat_world_origin_x + FLAT_WORLD_SIZE - 1;
    if (z1 >= g_flat_world_origin_z + FLAT_WORLD_SIZE) z1 = g_flat_world_origin_z + FLAT_WORLD_SIZE - 1;
    flat_light_commit_lock_ensure();
    EnterCriticalSection(&g_flat_light_commit_cs);
    g_flat_light_commit_in_progress = 1;
    for (int z = z0; z <= z1; ++z) {
        int fz = flat_storage_z_index(z);
        for (int x = x0; x <= x1; ++x) {
            int fx = flat_storage_index(x);
            int light = flat_current_dimension_has_sky() ? 15 : 0;
            for (int y = FLAT_WORLD_Y_MAX; y >= FLAT_WORLD_Y_MIN; --y) {
                int yi = flat_y_index(y);
                int id = g_flat_blocks[yi][fz][fx];
                light = flat_sky_light_after_block(light, id);
                g_flat_sky_light[yi][fz][fx] = (unsigned char)(light & 15);
                g_flat_block_light[yi][fz][fx] = (unsigned char)(flat_block_light_value_for_id(id) & 15);
            }
        }
    }
    g_flat_light_commit_in_progress = 0;
    LeaveCriticalSection(&g_flat_light_commit_cs);
    int lcx = stream_local_chunk_x(cx);
    int lcz = stream_local_chunk_z(cz);
    if (flat_local_chunk_valid(lcx, lcz)) {
        flat_publish_light_ready(lcx, lcz, 1, 1);
    }
    pex_logf("lighting fast surface chunk=%d,%d local=%d,%d", cx, cz, lcx, lcz);
}


static void flat_compute_chunk_light(const unsigned char *buf, unsigned char *sky, unsigned char *block, int dimension) {
    if (!buf || !sky || !block) return;
    /* Chunk buffers are Y/Z/X. Walk contiguous planes, carrying skylight
       from the previous plane. No sky propagation in the Nether or End. */
    unsigned char emission[256];
    for (int id = 0; id < 256; ++id) emission[id] = flat_block_light_value_for_id(id);
    for (int i = 0; i < FLAT_CHUNK_BLOCK_COUNT; ++i) block[i] = emission[buf[i]];
    if (!flat_dimension_has_sky(dimension)) {
        memset(sky, 0, FLAT_CHUNK_BLOCK_COUNT);
        return;
    }
    const int plane = FLAT_RENDER_CHUNK * FLAT_RENDER_CHUNK;
    for (int i = FLAT_CHUNK_BLOCK_COUNT - 1; i >= 0; --i) {
        int light = i >= FLAT_CHUNK_BLOCK_COUNT - plane ? 15 : sky[i + plane];
        sky[i] = flat_sky_light_after_block(light, buf[i]);
    }
}

static int flat_id_is_light_source(int id) {
    return flat_block_light_value_for_id(id) > 0;
}

static int flat_chunk_buffer_has_light_source(const unsigned char *buf) {
    if (!buf) return 0;
    for (int lx = 0; lx < 16; lx++) {
        for (int lz = 0; lz < 16; lz++) {
            for (int y = FLAT_WORLD_Y_MIN; y <= FLAT_WORLD_Y_MAX; y++) {
                if (flat_id_is_light_source(buf[flat_chunk_buf_index(lx, y, lz)])) return 1;
            }
        }
    }
    return 0;
}

static void flat_mark_chunk_block_light_dirty(int cx, int cz) {
    int x0 = cx * 16;
    int z0 = cz * 16;
    flat_mark_light_dirty_region(x0 - 15, z0 - 15, x0 + 30, z0 + 30);
}

static void flat_copy_light_buffers_to_world(int cx, int cz, const unsigned char *sky, const unsigned char *block) {
    if (!sky || !block) return;

    int x0 = cx * 16 - g_flat_world_origin_x;
    int z0 = cz * 16 - g_flat_world_origin_z;
    int px0 = flat_storage_x_world(cx * FLAT_RENDER_CHUNK);
    if (x0 >= 0 && z0 >= 0 && x0 + 16 <= FLAT_WORLD_SIZE && z0 + 16 <= FLAT_WORLD_SIZE) {
        /* Fast streaming commit path: copied chunks are full 16x16 columns inside
           the active terrain window.  The old triple-loop recomputed world x/z/y
           indexes for every cell and became the unprofiled 600ms+ "stream_worker"
           time while terrain itself was only ~60ms. */
        for (int yi = 0; yi < FLAT_WORLD_HEIGHT; ++yi) {
            const unsigned char *src_sky_y = sky + yi * (FLAT_RENDER_CHUNK * FLAT_RENDER_CHUNK);
            const unsigned char *src_blk_y = block + yi * (FLAT_RENDER_CHUNK * FLAT_RENDER_CHUNK);
            for (int lz = 0; lz < FLAT_RENDER_CHUNK; ++lz) {
                int pz = flat_storage_z_world(cz * FLAT_RENDER_CHUNK + lz);
                unsigned char *dst_sky = &g_flat_sky_light[yi][pz][px0];
                unsigned char *dst_blk = &g_flat_block_light[yi][pz][px0];
                const unsigned char *ss = src_sky_y + lz * FLAT_RENDER_CHUNK;
                const unsigned char *sb = src_blk_y + lz * FLAT_RENDER_CHUNK;
                for (int lx = 0; lx < FLAT_RENDER_CHUNK; ++lx) {
                    dst_sky[lx] = ss[lx] & 15;
                    dst_blk[lx] = sb[lx] & 15;
                }
            }
        }
    } else {
        for (int lx = 0; lx < 16; lx++) {
            int wx = cx * 16 + lx;
            if (wx < g_flat_world_origin_x || wx >= g_flat_world_origin_x + FLAT_WORLD_SIZE) continue;
            int fx = flat_storage_index(wx);
            for (int lz = 0; lz < 16; lz++) {
                int wz = cz * 16 + lz;
                if (wz < g_flat_world_origin_z || wz >= g_flat_world_origin_z + FLAT_WORLD_SIZE) continue;
                int fz = flat_storage_z_index(wz);
                for (int y = FLAT_WORLD_Y_MIN; y <= FLAT_WORLD_Y_MAX; y++) {
                    int bi = flat_chunk_buf_index(lx, y, lz);
                    int yi = flat_y_index(y);
                    g_flat_sky_light[yi][fz][fx] = sky[bi] & 15;
                    g_flat_block_light[yi][fz][fx] = block[bi] & 15;
                }
            }
        }
    }
    int lcx = stream_local_chunk_x(cx);
    int lcz = stream_local_chunk_z(cz);
    if (flat_local_chunk_valid(lcx, lcz)) {
        /* Do not dirty all chunk sections here.  stream_mark_chunk_generated()
           owns the single generated-section dirty pass.  Dirtying here as well
           made every streamed result bump light/version and mesh state twice. */
        flat_publish_light_ready(lcx, lcz, 1, 0);
    }
}

static int g_flat_chunk_environment_light_due[FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];

static void flat_reset_sky_light(int lcx, int lcz) {
    if (!flat_local_chunk_valid(lcx, lcz)) return;
    flat_publish_light_ready(lcx, lcz, 0, 0);
    int x0 = lcx * FLAT_RENDER_CHUNK;
    int z0 = lcz * FLAT_RENDER_CHUNK;
    for (int y = FLAT_WORLD_Y_MIN; y <= FLAT_WORLD_Y_MAX; ++y) {
        int yi = flat_y_index(y);
        for (int lz = 0; lz < FLAT_RENDER_CHUNK; ++lz) {
            int fz = flat_storage_z_local(z0 + lz);
            for (int lx = 0; lx < FLAT_RENDER_CHUNK; ++lx) {
                int fx = flat_storage_x_local(x0 + lx);
                int id = g_flat_blocks[yi][fz][fx];
                g_flat_sky_light[yi][fz][fx] = flat_current_dimension_has_sky() ? 15 : 0;
                g_flat_block_light[yi][fz][fx] = (unsigned char)(flat_block_light_value_for_id(id) & 15);
            }
        }
    }
}

static void flat_apply_environment_light(int lcx, int lcz) {
    if (!flat_local_chunk_valid(lcx, lcz)) return;
    if (!g_flat_world_chunk_generated[lcz][lcx]) return;
    int wcx = floor_div16(g_flat_world_origin_x) + lcx;
    int wcz = floor_div16(g_flat_world_origin_z) + lcz;
    pex_logf_trace("lighting immediate environment pass local=%d,%d world=%d,%d", lcx, lcz, wcx, wcz);
    flat_relight_region(wcx * 16, wcz * 16, wcx * 16 + 15, wcz * 16 + 15, 16, 1);
}

static int flat_sky_light_needs_rebuild(int lcx, int lcz) {
    if (!flat_current_dimension_has_sky()) return 0;
    if (!flat_local_chunk_valid(lcx, lcz)) return 0;
    if (!g_flat_world_chunk_generated[lcz][lcx]) return 0;
    int x0 = g_flat_world_origin_x + lcx * FLAT_RENDER_CHUNK;
    int z0 = g_flat_world_origin_z + lcz * FLAT_RENDER_CHUNK;

    /* Exact direct-sun validator.  The old validator tolerated "a little dark"
       sunlight, so repaired chunks could remain visibly wrong forever.  Direct sky
       is deterministic: if a non-opaque open column cell should receive 15/14/etc,
       saved sky may be brighter because of lateral light, but it must never be
       below the direct-column value. */
    for (int lz = 0; lz < FLAT_RENDER_CHUNK; lz++) {
        int wz = z0 + lz;
        int fz = flat_z_index(wz);
        for (int lx = 0; lx < FLAT_RENDER_CHUNK; lx++) {
            int wx = x0 + lx;
            int fx = flat_index(wx);
            int direct = 15;
            for (int y = FLAT_WORLD_Y_MAX; y >= FLAT_WORLD_Y_MIN; --y) {
                int yi = flat_y_index(y);
                int id = g_flat_blocks[yi][fz][fx];
                int expected_here = flat_sky_light_after_block(direct, id);
                int have = g_flat_sky_light[yi][fz][fx] & 15;
                if (flat_light_opacity_for_id(id) < 255 && have < expected_here) return 1;
                direct = expected_here;
            }
        }
    }
    return 0;
}

static int flat_sky_light_needs_rebuild_at_block(int x, int z) {
    if (x < g_flat_world_origin_x || x >= g_flat_world_origin_x + FLAT_WORLD_SIZE ||
        z < g_flat_world_origin_z || z >= g_flat_world_origin_z + FLAT_WORLD_SIZE) return 0;
    int lcx = flat_local_chunk_x(x);
    int lcz = flat_local_chunk_z(z);
    if (!flat_local_chunk_valid(lcx, lcz)) return 0;
    return flat_sky_light_needs_rebuild(lcx, lcz);
}

static void flat_queue_light_repair_at_block(int x, int z) {
    if (x < g_flat_world_origin_x || x >= g_flat_world_origin_x + FLAT_WORLD_SIZE ||
        z < g_flat_world_origin_z || z >= g_flat_world_origin_z + FLAT_WORLD_SIZE) return;
    int lcx = flat_local_chunk_x(x);
    int lcz = flat_local_chunk_z(z);
    if (!flat_local_chunk_valid(lcx, lcz) || !g_flat_world_chunk_generated[lcz][lcx]) return;
    int wcx = floor_div16(g_flat_world_origin_x) + lcx;
    int wcz = floor_div16(g_flat_world_origin_z) + lcz;
    flat_mark_light_dirty_region(wcx * 16, wcz * 16, wcx * 16 + 15, wcz * 16 + 15);
}

static void flat_relight_chunk(int cx, int cz) {
    flat_recalculate_lighting_region(cx * 16, cz * 16, cx * 16 + 15, cz * 16 + 15);
}


#define FLAT_JAVA_LIGHT_QUEUE_CAP 32768
#define FLAT_JAVA_LIGHT_KIND_SKY 0
#define FLAT_JAVA_LIGHT_KIND_BLOCK 1

static int flat_light_chunks_ready_near(int x, int y, int z, int radius) {
    (void)y;
    int cx0 = floor_div16(x - radius);
    int cx1 = floor_div16(x + radius);
    int cz0 = floor_div16(z - radius);
    int cz1 = floor_div16(z + radius);
    for (int cz = cz0; cz <= cz1; ++cz) {
        for (int cx = cx0; cx <= cx1; ++cx) {
            int lcx = stream_local_chunk_x(cx);
            int lcz = stream_local_chunk_z(cz);
            if (!flat_local_chunk_valid(lcx, lcz)) return 0;
            if (!g_flat_world_chunk_generated[lcz][lcx]) return 0;
        }
    }
    return 1;
}

static int flat_light_saved_value_kind(int kind, int x, int y, int z) {
    return (kind == FLAT_JAVA_LIGHT_KIND_SKY) ?
        flat_saved_sky_light(x, y, z) :
        flat_saved_block_light(x, y, z);
}

static void flat_mark_light_cell_changed(int x, int y, int z) {
    if (!flat_in_bounds(x, y, z)) return;
    int fx = flat_index(x);
    int fz = flat_z_index(z);
    int lcx = fx / FLAT_RENDER_CHUNK;
    int lcz = fz / FLAT_RENDER_CHUNK;
    if (flat_local_chunk_valid(lcx, lcz)) {
        g_flat_chunk_light_ready[lcz][lcx] = g_flat_world_chunk_generated[lcz][lcx] ? 1 : 0;
        g_flat_chunk_light_valid[lcz][lcx] = 0;
    }
    /* STRICT RENDER STATE:
       A changed light cell updates the saved light cache only.  It must not bump
       the render light epoch and must not dirty section meshes.  Otherwise a
       background flood-fill can repeatedly rebuild an already-rendered chunk and
       install stale/different-light snapshots out of order. */
}

static void flat_set_light_value_kind(int kind, int x, int y, int z, int value) {
    if (value < 0) value = 0;
    if (value > 15) value = 15;
    if (!flat_in_bounds(x, y, z)) return;
    int yi = flat_y_index(y);
    int zi = flat_storage_z_index(z);
    int xi = flat_storage_index(x);
    unsigned char *dst = (kind == FLAT_JAVA_LIGHT_KIND_SKY) ?
        &g_flat_sky_light[yi][zi][xi] :
        &g_flat_block_light[yi][zi][xi];
    if ((*dst & 15) == value) return;
    *dst = (unsigned char)value;
    flat_mark_light_cell_changed(x, y, z);
}

static int flat_can_block_see_sky_slow(int x, int y, int z) {
    if (!flat_in_bounds(x, y, z)) return 1;
    for (int yy = y + 1; yy <= FLAT_WORLD_Y_MAX; ++yy) {
        if (flat_light_opacity_for_id(flat_get_block(x, yy, z)) >= 255) return 0;
    }
    return 1;
}

static int flat_compute_light_value_kind(int kind, int x, int y, int z) {
    if (kind == FLAT_JAVA_LIGHT_KIND_SKY && !flat_current_dimension_has_sky()) return 0;
    int id = flat_get_block(x, y, z);
    int opacity = flat_light_opacity_for_id(id);
    if (opacity == 0) opacity = 1;

    if (kind == FLAT_JAVA_LIGHT_KIND_SKY && flat_can_block_see_sky_slow(x, y, z)) {
        return 15;
    }

    int best = (kind == FLAT_JAVA_LIGHT_KIND_BLOCK) ? flat_block_light_value_for_id(id) : 0;
    int v;

    v = flat_light_saved_value_kind(kind, x - 1, y, z) - opacity; if (v > best) best = v;
    v = flat_light_saved_value_kind(kind, x + 1, y, z) - opacity; if (v > best) best = v;
    v = flat_light_saved_value_kind(kind, x, y - 1, z) - opacity; if (v > best) best = v;
    v = flat_light_saved_value_kind(kind, x, y + 1, z) - opacity; if (v > best) best = v;
    v = flat_light_saved_value_kind(kind, x, y, z - 1) - opacity; if (v > best) best = v;
    v = flat_light_saved_value_kind(kind, x, y, z + 1) - opacity; if (v > best) best = v;

    if (best < 0) best = 0;
    if (best > 15) best = 15;
    return best;
}

static void flat_update_light_now(int kind, int x, int y, int z) {
    if (y < FLAT_WORLD_Y_MIN || y > FLAT_WORLD_Y_MAX) return;
    if (!flat_light_chunks_ready_near(x, y, z, 17)) {
        flat_mark_light_dirty_region(x - 15, z - 15, x + 15, z + 15);
        return;
    }

    int *queue = (int*)malloc(sizeof(int) * FLAT_JAVA_LIGHT_QUEUE_CAP);
    if (!queue) {
        flat_mark_light_dirty_region(x - 15, z - 15, x + 15, z + 15);
        return;
    }

    int head = 0;
    int tail = 0;
    int old_value = flat_light_saved_value_kind(kind, x, y, z);
    int new_value = flat_compute_light_value_kind(kind, x, y, z);

    if (new_value > old_value) {
        queue[tail++] = 133152;
    } else if (new_value < old_value) {
        queue[tail++] = 133152 + (old_value << 18);
        while (head < tail) {
            int code = queue[head++];
            int wx = (code & 63) - 32 + x;
            int wy = ((code >> 6) & 63) - 32 + y;
            int wz = ((code >> 12) & 63) - 32 + z;
            int level = (code >> 18) & 15;
            int saved = flat_light_saved_value_kind(kind, wx, wy, wz);
            if (saved != level) continue;

            flat_set_light_value_kind(kind, wx, wy, wz, 0);
            if (level <= 0) continue;

            int dx = wx - x; if (dx < 0) dx = -dx;
            int dy = wy - y; if (dy < 0) dy = -dy;
            int dz = wz - z; if (dz < 0) dz = -dz;
            if (dx + dy + dz >= 17) continue;

            static const int ox[6] = {-1, 1, 0, 0, 0, 0};
            static const int oy[6] = {0, 0, -1, 1, 0, 0};
            static const int oz[6] = {0, 0, 0, 0, -1, 1};
            for (int i = 0; i < 6 && tail < FLAT_JAVA_LIGHT_QUEUE_CAP; ++i) {
                int nx = wx + ox[i], ny = wy + oy[i], nz = wz + oz[i];
                int n_saved = flat_light_saved_value_kind(kind, nx, ny, nz);
                int n_opacity = flat_light_opacity_for_id(flat_get_block(nx, ny, nz));
                if (n_opacity == 0) n_opacity = 1;
                if (n_saved == level - n_opacity) {
                    queue[tail++] = nx - x + 32 + ((ny - y + 32) << 6) +
                                    ((nz - z + 32) << 12) + ((level - n_opacity) << 18);
                }
            }
        }
        head = 0;
    }

    while (head < tail) {
        int code = queue[head++];
        int wx = (code & 63) - 32 + x;
        int wy = ((code >> 6) & 63) - 32 + y;
        int wz = ((code >> 12) & 63) - 32 + z;
        int saved = flat_light_saved_value_kind(kind, wx, wy, wz);
        int computed = flat_compute_light_value_kind(kind, wx, wy, wz);
        if (computed == saved) continue;

        flat_set_light_value_kind(kind, wx, wy, wz, computed);
        if (computed <= saved) continue;

        int dx = wx - x; if (dx < 0) dx = -dx;
        int dy = wy - y; if (dy < 0) dy = -dy;
        int dz = wz - z; if (dz < 0) dz = -dz;
        if (dx + dy + dz >= 17 || tail >= FLAT_JAVA_LIGHT_QUEUE_CAP - 6) continue;

        if (flat_light_saved_value_kind(kind, wx - 1, wy, wz) < computed) queue[tail++] = wx - 1 - x + 32 + ((wy - y + 32) << 6) + ((wz - z + 32) << 12);
        if (flat_light_saved_value_kind(kind, wx + 1, wy, wz) < computed) queue[tail++] = wx + 1 - x + 32 + ((wy - y + 32) << 6) + ((wz - z + 32) << 12);
        if (flat_light_saved_value_kind(kind, wx, wy - 1, wz) < computed) queue[tail++] = wx - x + 32 + ((wy - 1 - y + 32) << 6) + ((wz - z + 32) << 12);
        if (flat_light_saved_value_kind(kind, wx, wy + 1, wz) < computed) queue[tail++] = wx - x + 32 + ((wy + 1 - y + 32) << 6) + ((wz - z + 32) << 12);
        if (flat_light_saved_value_kind(kind, wx, wy, wz - 1) < computed) queue[tail++] = wx - x + 32 + ((wy - y + 32) << 6) + ((wz - 1 - z + 32) << 12);
        if (flat_light_saved_value_kind(kind, wx, wy, wz + 1) < computed) queue[tail++] = wx - x + 32 + ((wy - y + 32) << 6) + ((wz + 1 - z + 32) << 12);
    }

    free(queue);
}

static void flat_mark_visual_light_changed(int x, int y, int z) {
    if (!flat_in_bounds(x, y, z)) return;
    int lcx = flat_local_chunk_x(x);
    int lcz = flat_local_chunk_z(z);
    int sy = flat_section_y_for_world(y);
    if (!flat_local_chunk_valid(lcx, lcz) || !flat_section_index_valid(sy)) return;

    /* Preview light is purely visual.  Dirty the affected section, but do not
       put it into the edit-priority queue; the real edited block section is
       already queued by flat_set_block_raw(). */
    flat_mark_section_light_dirty(lcx, lcz, sy);
}

static void flat_set_preview_light_kind(int kind, int x, int y, int z, int value, int only_raise) {
    if (value < 0) value = 0;
    if (value > 15) value = 15;
    if (!flat_in_bounds(x, y, z)) return;
    int yi = flat_y_index(y);
    int zi = flat_storage_z_index(z);
    int xi = flat_storage_index(x);
    unsigned char *dst = (kind == FLAT_JAVA_LIGHT_KIND_SKY) ?
        &g_flat_sky_light[yi][zi][xi] :
        &g_flat_block_light[yi][zi][xi];
    int old = *dst & 15;
    if (only_raise && old >= value) return;
    if (old == value) return;
    *dst = (unsigned char)(value & 15);
    flat_mark_visual_light_changed(x, y, z);
}

/* A tiled repair imports light from the tile next door. On removal that
   neighbor can still contain the same lamp's light. Rebuild just the
   affected volume first, importing only from outside the lamp's reach.
   A step costs at least one, so even glowstone stops before distance 15. */
static void flat_remove_emitter_light(int x, int y, int z, int radius) {
    int w = 2*radius+1;
    int x0=x-radius, y0=y-radius, z0=z-radius;
    int ymin=y0 < FLAT_WORLD_Y_MIN ? FLAT_WORLD_Y_MIN : y0;
    int ymax=y+radius > FLAT_WORLD_Y_MAX ? FLAT_WORLD_Y_MAX : y+radius;
    int cap = w*w*(ymax-ymin+1);
    unsigned char *light = calloc((size_t)cap,1);
    FlatLightQueueCell *queue = malloc((size_t)cap*sizeof(*queue));
    if (!light || !queue) {
        free(light); free(queue);
        flat_update_light_now(FLAT_JAVA_LIGHT_KIND_BLOCK,x,y,z);
        return;
    }
    int tail=0;
    flat_light_commit_lock_ensure();
    EnterCriticalSection(&g_flat_light_commit_cs);
    for (int wz=z0; wz<=z+radius; ++wz) for (int wx=x0; wx<=x+radius; ++wx) {
        if (!flat_chunk_generated_at_block(wx,wz)) continue;
        int reach=radius-abs(wx-x)-abs(wz-z);
        for (int wy=y-reach; wy<=y+reach; ++wy) {
            if (wy<ymin || wy>ymax) continue;
            int value=flat_block_light_value_for_id(flat_get_block(wx,wy,wz));
            if (abs(wy-y)==reach) {
                int outside=g_flat_block_light[flat_y_index(wy)][flat_storage_z_index(wz)][flat_storage_index(wx)] & 15;
                if (outside>value) value=outside;
            }
            if (!value) continue;
            light[((wy-ymin)*w+wz-z0)*w+wx-x0]=(unsigned char)value;
            flat_light_enqueue(queue,&tail,cap,wx,wy,wz,x0,ymin,z0);
        }
    }
    flat_propagate_light_region(light,x0,ymin,z0,x+radius,ymax,z+radius,queue,0,tail);
    int changed=0;
    for (int wz=z0; wz<=z+radius; ++wz) for (int wx=x0; wx<=x+radius; ++wx) {
        if (!flat_chunk_generated_at_block(wx,wz)) continue;
        int reach=radius-abs(wx-x)-abs(wz-z);
        for (int wy=y-reach+1; wy<y+reach; ++wy) {
            if (wy<ymin || wy>ymax) continue;
            unsigned char *dst=&g_flat_block_light[flat_y_index(wy)][flat_storage_z_index(wz)][flat_storage_index(wx)];
            unsigned char value=light[((wy-ymin)*w+wz-z0)*w+wx-x0];
            if (*dst==value) continue;
            *dst=value;
            changed=1;
        }
    }
    /* Reject in-flight tile solves that sampled the old glow at their edge. */
    InterlockedExchange(&g_flat_emitter_revision, (LONG)((unsigned)g_flat_emitter_revision+1u));
    LeaveCriticalSection(&g_flat_light_commit_cs);
    free(light); free(queue);
    if (!changed) return;
    /* Include the two-cell mesh sampling border, even across a corner. */
    for (int cz=flat_local_chunk_z(z0-1); cz<=flat_local_chunk_z(z+radius+1); ++cz)
    for (int cx=flat_local_chunk_x(x0-1); cx<=flat_local_chunk_x(x+radius+1); ++cx) {
        if (!flat_local_chunk_valid(cx,cz) || !g_flat_world_chunk_generated[cz][cx]) continue;
        flat_bump_light_version(cx,cz);
        for (int sy=flat_section_y_for_world(ymin-1); sy<=flat_section_y_for_world(ymax+1); ++sy)
            if (flat_section_has_blocks(cx,cz,sy)) flat_mark_section_light_dirty(cx,cz,sy);
    }
    InterlockedExchange(&g_flat_light_mesh_boost_frames,45);
}

static void flat_seed_edit_visual_block_light(int x, int y, int z, int old_light, int new_light) {
    if (new_light > old_light) {
        /* Seed the source first, then its two nearest shells. Each step
           sees real opacity, so a new torch cannot flash through a wall. */
        flat_set_preview_light_kind(FLAT_JAVA_LIGHT_KIND_BLOCK, x, y, z, new_light, 1);
        for (int radius = 1; radius <= 2; ++radius) {
            for (int dy = -radius; dy <= radius; ++dy)
            for (int dz = -radius; dz <= radius; ++dz)
            for (int dx = -radius; dx <= radius; ++dx) {
                if (abs(dx) + abs(dy) + abs(dz) != radius) continue;
                int nx = x + dx, ny = y + dy, nz = z + dz;
                if (!flat_in_bounds(nx, ny, nz)) continue;
                int v = flat_compute_light_value_kind(FLAT_JAVA_LIGHT_KIND_BLOCK, nx, ny, nz);
                flat_set_preview_light_kind(FLAT_JAVA_LIGHT_KIND_BLOCK, nx, ny, nz, v, 1);
            }
        }
    }
}

static int flat_estimate_neighbor_sky_light(int x, int y, int z) {
    /* Only the column above can supply direct sun. Starting at 15
       made every underground edit briefly look like open sky. */
    int id = flat_get_block(x,y,z);
    int best = flat_sky_light_after_block(flat_saved_sky_light(x, y + 1, z),id);
    int side = flat_saved_sky_light(x + 1, y, z);
    int v = flat_saved_sky_light(x - 1, y, z); if (v > side) side = v;
    v = flat_saved_sky_light(x, y, z + 1); if (v > side) side = v;
    v = flat_saved_sky_light(x, y, z - 1); if (v > side) side = v;
    int opacity = flat_light_opacity_for_id(id);
    side -= opacity > 0 ? opacity : 1;
    if (side > best) best = side;
    return best;
}

static void flat_seed_edit_visual_sky_light(int x, int y, int z, int old_opacity, int new_opacity) {
    if (!flat_current_dimension_has_sky()) return;
    if (old_opacity == new_opacity) return;

    /* Do not run the full Java sky flood here.  Keep the edited mesh from going
       black by seeding the cells that its faces/AO sample, then let the worker
       do the exact column/sideways propagation. */
    int self_sky = flat_estimate_neighbor_sky_light(x, y, z);
    flat_set_preview_light_kind(FLAT_JAVA_LIGHT_KIND_SKY, x, y, z, self_sky, 0);

    static const int ox[6] = {0, 0, 0, 0, -1, 1};
    static const int oy[6] = {-1, 1, 0, 0, 0, 0};
    static const int oz[6] = {0, 0, -1, 1, 0, 0};
    for (int i = 0; i < 6; ++i) {
        int nx = x + ox[i], ny = y + oy[i], nz = z + oz[i];
        if (!flat_in_bounds(nx, ny, nz)) continue;
        int v = flat_estimate_neighbor_sky_light(nx, ny, nz);

        /* Brightening is urgent; darkening can settle later.  When placing an
           opaque block, only force the edited cell darker and leave neighboring
           cells at their old value if that is brighter. */
        flat_set_preview_light_kind(FLAT_JAVA_LIGHT_KIND_SKY, nx, ny, nz, v, new_opacity >= old_opacity);
    }
}

enum { FLAT_EDIT_LIGHT_RADIUS = 14, FLAT_EDIT_LIGHT_SPAN = 2*FLAT_EDIT_LIGHT_RADIUS+3 };

static int flat_update_edit_light_now(int x, int y, int z, int old_id, int new_id) {
    if (g_stream_remap_in_progress) return 0;
    if (!flat_persistent_edit_active()) return 0;

    int old_light = flat_block_light_value_for_id(old_id);
    int new_light = flat_block_light_value_for_id(new_id);
    int old_opacity = flat_light_opacity_for_id(old_id);
    int new_opacity = flat_light_opacity_for_id(new_id);
    if (old_light == new_light && old_opacity == new_opacity) return 1;

    /* Geometry is already dirty. Preview newly placed sources while the
       worker computes the full lighting field. */
    flat_seed_edit_visual_sky_light(x, y, z, old_opacity, new_opacity);
    flat_seed_edit_visual_block_light(x, y, z, old_light, new_light);

    /* A doorway can redirect either light channel. After 15 lateral
       steps even full sunlight is exhausted. Keep the whole affected
       area together so its import border lies outside the old path. */
    int radius = FLAT_EDIT_LIGHT_RADIUS;
    flat_mark_light_dirty_region(x - radius, z - radius, x + radius, z + radius);
    return 1;
}


static int g_flat_light_dirty = 0; /* pending rectangle count, kept as int for Loggy */
static int g_flat_light_x0 = 0, g_flat_light_z0 = 0, g_flat_light_x1 = 0, g_flat_light_z1 = 0;
static CRITICAL_SECTION g_flat_light_dirty_cs;
static int g_flat_light_dirty_cs_initialized = 0;

#define FLAT_LIGHT_DIRTY_QUEUE_MAX 256
typedef struct FlatLightDirtyRegion { int x0, z0, x1, z1; } FlatLightDirtyRegion;
static FlatLightDirtyRegion g_flat_light_dirty_regions[FLAT_LIGHT_DIRTY_QUEUE_MAX];

static long long flat_light_region_area(int x0, int z0, int x1, int z1) {
    long long w = (long long)x1 - (long long)x0 + 1;
    long long d = (long long)z1 - (long long)z0 + 1;
    if (w < 1) w = 1;
    if (d < 1) d = 1;
    return w * d;
}

static int flat_light_regions_touch_or_overlap(const FlatLightDirtyRegion *r, int x0, int z0, int x1, int z1) {
    /* Merge true overlap, but keep adjacent chunk-sized repairs independent.
       Treating a one-block gap as overlap caused a complete render-radius ring
       to collapse back into one enormous rectangle before the worker could
       apply its 16x16 latency cap. */
    const int gap = 0;
    if (!r) return 0;
    return !(x1 + gap < r->x0 || x0 - gap > r->x1 ||
             z1 + gap < r->z0 || z0 - gap > r->z1);
}

static void flat_light_dirty_recompute_bounds_unlocked(void) {
    if (g_flat_light_dirty <= 0) {
        g_flat_light_x0 = g_flat_light_z0 = g_flat_light_x1 = g_flat_light_z1 = 0;
        return;
    }
    g_flat_light_x0 = g_flat_light_dirty_regions[0].x0;
    g_flat_light_z0 = g_flat_light_dirty_regions[0].z0;
    g_flat_light_x1 = g_flat_light_dirty_regions[0].x1;
    g_flat_light_z1 = g_flat_light_dirty_regions[0].z1;
    for (int i = 1; i < g_flat_light_dirty; ++i) {
        FlatLightDirtyRegion *r = &g_flat_light_dirty_regions[i];
        if (r->x0 < g_flat_light_x0) g_flat_light_x0 = r->x0;
        if (r->z0 < g_flat_light_z0) g_flat_light_z0 = r->z0;
        if (r->x1 > g_flat_light_x1) g_flat_light_x1 = r->x1;
        if (r->z1 > g_flat_light_z1) g_flat_light_z1 = r->z1;
    }
}

static void flat_light_dirty_lock(void) {
    if (g_flat_light_dirty_cs_initialized) return;
    InitializeCriticalSection(&g_flat_light_dirty_cs);
    g_flat_light_dirty_cs_initialized = 1;
}

static int flat_lighting_pending_dirty(void) {
    int pending = 0;
    flat_light_dirty_lock();
    EnterCriticalSection(&g_flat_light_dirty_cs);
    pending = g_flat_light_dirty > 0 ? 1 : 0;
    LeaveCriticalSection(&g_flat_light_dirty_cs);
    return pending;
}

static int flat_light_edit_sized(int x0, int z0, int x1, int z1) {
    return x1-x0 >= 2*FLAT_EDIT_LIGHT_RADIUS && x1-x0 < FLAT_EDIT_LIGHT_SPAN &&
           z1-z0 >= 2*FLAT_EDIT_LIGHT_RADIUS && z1-z0 < FLAT_EDIT_LIGHT_SPAN;
}

static void flat_mark_light_dirty_region(int x0, int z0, int x1, int z1) {
    if (x1 < x0) { int t = x0; x0 = x1; x1 = t; }
    if (z1 < z0) { int t = z0; z0 = z1; z1 = t; }
    flat_light_dirty_lock();
    EnterCriticalSection(&g_flat_light_dirty_cs);

    for (int i = 0; i < g_flat_light_dirty; ++i) {
        FlatLightDirtyRegion *r = &g_flat_light_dirty_regions[i];
        if (flat_light_regions_touch_or_overlap(r, x0, z0, x1, z1)) {
            /* Don't split an edit across jobs by merging it into a large
               streaming repair. Adjacent edits can share a bounded solve. */
            int merged_w = (x1 > r->x1 ? x1 : r->x1) - (x0 < r->x0 ? x0 : r->x0) + 1;
            int merged_d = (z1 > r->z1 ? z1 : r->z1) - (z0 < r->z0 ? z0 : r->z0) + 1;
            if ((merged_w > FLAT_EDIT_LIGHT_SPAN || merged_d > FLAT_EDIT_LIGHT_SPAN) &&
                (flat_light_edit_sized(x0,z0,x1,z1) || flat_light_edit_sized(r->x0,r->z0,r->x1,r->z1))) continue;
            if (x0 < r->x0) r->x0 = x0;
            if (z0 < r->z0) r->z0 = z0;
            if (x1 > r->x1) r->x1 = x1;
            if (z1 > r->z1) r->z1 = z1;
            flat_light_dirty_recompute_bounds_unlocked();
            LeaveCriticalSection(&g_flat_light_dirty_cs);
            if (!flat_persistent_edit_active()) flat_lighting_worker_wake();
            return;
        }
    }

    if (g_flat_light_dirty < FLAT_LIGHT_DIRTY_QUEUE_MAX) {
        FlatLightDirtyRegion *r = &g_flat_light_dirty_regions[g_flat_light_dirty++];
        r->x0 = x0; r->z0 = z0; r->x1 = x1; r->z1 = z1;
    } else {
        /* Queue overflow should be rare.  Merge into the region whose area grows the
           least instead of expanding one global rectangle across unrelated chunks. */
        int best = 0;
        long long best_grow = 0x7fffffffffffffffLL;
        for (int i = 0; i < g_flat_light_dirty; ++i) {
            FlatLightDirtyRegion *r = &g_flat_light_dirty_regions[i];
            int nx0 = r->x0 < x0 ? r->x0 : x0;
            int nz0 = r->z0 < z0 ? r->z0 : z0;
            int nx1 = r->x1 > x1 ? r->x1 : x1;
            int nz1 = r->z1 > z1 ? r->z1 : z1;
            long long grow = flat_light_region_area(nx0, nz0, nx1, nz1) - flat_light_region_area(r->x0, r->z0, r->x1, r->z1);
            if (grow < best_grow) { best_grow = grow; best = i; }
        }
        FlatLightDirtyRegion *r = &g_flat_light_dirty_regions[best];
        if (x0 < r->x0) r->x0 = x0;
        if (z0 < r->z0) r->z0 = z0;
        if (x1 > r->x1) r->x1 = x1;
        if (z1 > r->z1) r->z1 = z1;
    }

    flat_light_dirty_recompute_bounds_unlocked();
    LeaveCriticalSection(&g_flat_light_dirty_cs);
    if (!flat_persistent_edit_active()) flat_lighting_worker_wake();
}

static void flat_mark_light_dirty_around_block(int x, int y, int z) {
    (void)y;
    flat_mark_light_dirty_region(x, z, x, z);
}

static void flat_mark_light_dirty_for_change(int x, int y, int z, int old_id, int new_id) {
    int old_light = flat_block_light_value_for_id(old_id);
    int new_light = flat_block_light_value_for_id(new_id);
    int old_opacity = flat_light_opacity_for_id(old_id);
    int new_opacity = flat_light_opacity_for_id(new_id);

    if (old_light > 0 || new_light > 0 || old_opacity != new_opacity) {
        if (old_light > new_light && !g_stream_remap_in_progress && flat_chunk_generated_at_block(x,z))
            flat_remove_emitter_light(x,y,z,old_light);
        if (flat_update_edit_light_now(x, y, z, old_id, new_id)) return;

        /* Non-player/batched updates use the same bounded rule: emitters need
           radius 15; simple opacity edits repair only the edited column plus
           immediate neighbors.  Huge exact sweeps are reserved for explicit
           validation/self-heal, not every block click. */
        int radius = (old_light > 0 || new_light > 0) ? 15 : 1;
        flat_mark_light_dirty_region(x - radius, z - radius, x + radius, z + radius);
    } else {
        /* Same light value and same opacity cannot change sky/block light.  The
           old code still queued a background relight for every harmless state
           change, and independent tiny edits were merged into a huge rectangle. */
        (void)x; (void)y; (void)z;
        return;
    }
}

static void flat_preview_pending_lighting(void) {
    /* No synchronous relight preview.  Even a 7x7 full-height repair can be
       visible on low-end systems when called from render/tick paths.  Player
       edits already seed tiny per-cell visual light; the exact repair is handled
       by the lighting workers. */
}

static int flat_light_dirty_push_unlocked(int x0, int z0, int x1, int z1) {
    if (x1 < x0 || z1 < z0) return 1;
    if (g_flat_light_dirty >= FLAT_LIGHT_DIRTY_QUEUE_MAX) return 0;
    FlatLightDirtyRegion *r = &g_flat_light_dirty_regions[g_flat_light_dirty++];
    r->x0 = x0; r->z0 = z0; r->x1 = x1; r->z1 = z1;
    return 1;
}

static int flat_take_pending_light_region(int *x0, int *z0, int *x1, int *z1) {
    if (g_stream_remap_in_progress) return 0;
    flat_light_dirty_lock();
    EnterCriticalSection(&g_flat_light_dirty_cs);
    if (g_flat_light_dirty <= 0 || g_stream_remap_in_progress) {
        LeaveCriticalSection(&g_flat_light_dirty_cs);
        return 0;
    }

    FlatLightDirtyRegion r = g_flat_light_dirty_regions[0];
    if (g_flat_light_dirty > 1) {
        memmove(g_flat_light_dirty_regions, g_flat_light_dirty_regions + 1,
                (size_t)(g_flat_light_dirty - 1) * sizeof(g_flat_light_dirty_regions[0]));
    }
    g_flat_light_dirty--;

    /* Keep an edit with its full influence radius intact. Larger
       streaming repairs still yield between 16x16 tiles. */
    const int max_span = flat_light_edit_sized(r.x0,r.z0,r.x1,r.z1) ? FLAT_EDIT_LIGHT_SPAN : 16;
    *x0 = r.x0;
    *z0 = r.z0;
    *x1 = r.x1 < r.x0 + max_span - 1 ? r.x1 : r.x0 + max_span - 1;
    *z1 = r.z1 < r.z0 + max_span - 1 ? r.z1 : r.z0 + max_span - 1;

    /* Requeue the right strip and lower strip.  They remain independent tiles so
       the worker yields between them and render/input wins scheduling. */
    if (*x1 < r.x1) flat_light_dirty_push_unlocked(*x1 + 1, r.z0, r.x1, *z1);
    if (*z1 < r.z1) flat_light_dirty_push_unlocked(r.x0, *z1 + 1, r.x1, r.z1);

    flat_light_dirty_recompute_bounds_unlocked();
    LeaveCriticalSection(&g_flat_light_dirty_cs);
    return 1;
}

static void flat_flush_pending_lighting(void) {
    int x0 = 0, z0 = 0, x1 = 0, z1 = 0;
    if (!flat_take_pending_light_region(&x0, &z0, &x1, &z1)) return;
    pex_logf_trace("lighting flush pending x=%d..%d z=%d..%d", x0, x1, z0, z1);
    flat_recalculate_lighting_region(x0, z0, x1, z1);
}

static void flat_set_level_raw(int x, int y, int z, int level) {
    if (!flat_in_bounds(x, y, z)) return;
    int yi = flat_y_index(y), zi = flat_storage_z_index(z), xi = flat_storage_index(x);
    g_flat_levels[yi][zi][xi] = (unsigned char)(level & 15);
    if (block_is_liquid(g_flat_blocks[yi][zi][xi])) g_flat_meta[yi][zi][xi] = (unsigned char)(level & 15);
}

static float fluid_decay_height(int level) {
    if (level >= 8) level = 0;
    if (level < 0) level = 0;
    return (float)(level + 1) / 9.0f;
}

static void flat_set_meta_raw(int x, int y, int z, int meta) {
    if (!flat_in_bounds(x, y, z)) return;
    unsigned char *cell = &g_flat_meta[flat_y_index(y)][flat_storage_z_index(z)][flat_storage_index(x)];
    if (*cell != (unsigned char)(meta & 255)) {
        *cell = (unsigned char)(meta & 255);
        int id=flat_get_block(x,y,z);
        if (block_is_liquid(id)) {
            g_flat_levels[flat_y_index(y)][flat_storage_z_index(z)][flat_storage_index(x)] = (unsigned char)(meta & 15);
        }
        /* Flame geometry depends on neighboring fuel, never its age. */
        if (id!=BLOCK_FIRE) flat_mark_sections_dirty_near_block(x, y, z);
        if (flat_persistent_edit_active()) {
            mark_flat_chunk_modified_at(x, z);
            g_save_dirty = 1;
        }
    }
}

static int block_is_door_id(int id) { return id == BLOCK_WOOD_DOOR || id == BLOCK_IRON_DOOR; }
static int door_meta_is_upper(int meta) { return (meta & 8) != 0; }
static int door_meta_is_open(int meta) { return (meta & 4) != 0; }
static int door_collision_state_from_meta(int meta) { return (meta & 4) == 0 ? ((meta - 1) & 3) : (meta & 3); }

static int door_lower_y_at(int x, int y, int z) {
    int id = flat_get_block(x, y, z);
    if (!block_is_door_id(id)) return y;
    return door_meta_is_upper(flat_get_meta(x, y, z)) ? y - 1 : y;
}


static int flat_chunk_buf_index(int lx, int y, int lz) {
    return flat_y_index(y) * (FLAT_RENDER_CHUNK * FLAT_RENDER_CHUNK) + lz * FLAT_RENDER_CHUNK + lx;
}

static void flat_build_chunk_delta_path(int cx, int cz, char *out, size_t cap, int create_dir) {
#if defined(PEX_PLATFORM_PSP) && defined(PEX_PSP_MEMORY_ONLY) && PEX_PSP_MEMORY_ONLY
    (void)cx; (void)cz; (void)create_dir; if (cap) out[0] = 0; return;
#endif
#if defined(PEX_PLATFORM_WII)
    if (!g_wii_fat_ready || strncmp(g_loaded_world_dir, "memory:", 7) == 0) { (void)cx; (void)cz; (void)create_dir; if (cap) out[0] = 0; return; }
#endif
    if (!g_loaded_world_dir[0]) {
        if (cap) out[0] = 0;
        return;
    }
    char bx[32], bz[32];
    base36_i32(cx, bx, sizeof(bx));
    base36_i32(cz, bz, sizeof(bz));
    char dir[MAX_PATHBUF];
    if (g_current_dimension == -1)
        snprintf(dir, sizeof(dir), "%s\\DIM-1\\chunks", g_loaded_world_dir);
    else if (g_current_dimension == 1)
        snprintf(dir, sizeof(dir), "%s\\DIM1\\chunks", g_loaded_world_dir);
    else
        snprintf(dir, sizeof(dir), "%s\\chunks", g_loaded_world_dir);
    if (create_dir) make_dir_recursive(dir);
    snprintf(out, cap, "%s\\c.%s.%s.dat", dir, bx, bz);
}

static void flat_legacy_chunk_delta_path(int cx, int cz, char *out, size_t cap) {
#if defined(PEX_PLATFORM_PSP) && defined(PEX_PSP_MEMORY_ONLY) && PEX_PSP_MEMORY_ONLY
    (void)cx; (void)cz; if (cap) out[0] = 0; return;
#endif
#if defined(PEX_PLATFORM_WII)
    if (!g_wii_fat_ready || strncmp(g_loaded_world_dir, "memory:", 7) == 0) { (void)cx; (void)cz; if (cap) out[0] = 0; return; }
#endif
    if (!g_loaded_world_dir[0]) {
        if (cap) out[0] = 0;
        return;
    }
    char bx[32], bz[32];
    base36_i32(cx, bx, sizeof(bx));
    base36_i32(cz, bz, sizeof(bz));
    snprintf(out, cap, "%s\\pexcraft_modified_chunks\\c.%s.%s.pcd", g_loaded_world_dir, bx, bz);
}

static void flat_chunk_delta_path(int cx, int cz, char *out, size_t cap) {
    flat_build_chunk_delta_path(cx, cz, out, cap, 1);
}

static void mark_flat_chunk_modified_at(int x, int z) {
    if (x < g_flat_world_origin_x || x >= g_flat_world_origin_x + FLAT_WORLD_SIZE ||
        z < g_flat_world_origin_z || z >= g_flat_world_origin_z + FLAT_WORLD_SIZE) return;
    int lcx = flat_index(x) / FLAT_RENDER_CHUNK;
    int lcz = flat_z_index(z) / FLAT_RENDER_CHUNK;
    if (lcx >= 0 && lcx < FLAT_RENDER_CHUNKS && lcz >= 0 && lcz < FLAT_RENDER_CHUNKS) {
        g_flat_world_chunk_modified[lcz][lcx] = 1;
    }
}

static TerrainProvider *beta_stream_provider(void);

#if (defined(PEX_PLATFORM_PSP) && !(defined(PEX_PSP_REAL_BETA_GEN) && PEX_PSP_REAL_BETA_GEN)) || defined(PEX_PLATFORM_WII)
/* PSP/Wii-safe "normal" terrain: the exact Beta generator allocates and populates a
   3x3 chunk canvas for every streamed chunk.  That is too heavy for PSP and was
   closing PPSSPP during normal-world generation.  This keeps the normal-world
   look but is deterministic, chunk-local, and cheap enough for cooperative
   streaming. */
static unsigned int psp_safe_terrain_hash(int x, int z, int salt, long long seed) {
    unsigned int h = (unsigned int)(x * 374761393u + z * 668265263u + salt * 1442695041u + (unsigned int)seed);
    h ^= (unsigned int)((unsigned long long)seed >> 32);
    h = (h ^ (h >> 13)) * 1274126177u;
    return h ^ (h >> 16);
}
static float psp_safe_noise(int x, int z, int scale, int salt, long long seed) {
    int gx = (x >= 0) ? x / scale : (x - scale + 1) / scale;
    int gz = (z >= 0) ? z / scale : (z - scale + 1) / scale;
    unsigned int h = psp_safe_terrain_hash(gx, gz, salt, seed);
    return ((float)(h & 65535u) / 65535.0f) * 2.0f - 1.0f;
}
static int psp_safe_height_at(int x, int z, long long seed) {
    float n1 = psp_safe_noise(x, z, 18, 1, seed) * 10.0f;
    float n2 = psp_safe_noise(x, z, 7, 2, seed) * 4.0f;
    float n3 = psp_safe_noise(x, z, 37, 3, seed) * 14.0f;
    int h = 32 + (int)(n1 + n2 + n3);
    if (h < 8) h = 8;
    int max_h = FLAT_WORLD_Y_MAX - 5;
    if (max_h < 12) max_h = 12;
    if (h > max_h) h = max_h;
    return h;
}
#endif

/* Keep octave tables and scratch arrays private to each terrain worker.
   The per-chunk RNG is reseeded inside each fill routine. Streaming uses
   neither the export heightmap nor the temporary packed skylight array. */
typedef struct DimensionTerrain {
    long long seed;
    int dimension;
    union { NetherProvider nether; EndProvider end; } provider;
    unsigned char blocks[32768],metadata[16384];
} DimensionTerrain;

static void dimension_terrain_reset(DimensionTerrain *terrain) {
    if (terrain->dimension == PEX_DIM_NETHER) nether_provider_free(&terrain->provider.nether);
    if (terrain->dimension == PEX_DIM_END) end_provider_free(&terrain->provider.end);
    terrain->dimension = PEX_DIM_OVERWORLD;
}

static void dimension_terrain_chunk(DimensionTerrain *terrain, long long seed, int dimension,
                                    int cx, int cz, unsigned char *out, unsigned char *meta) {
    if (terrain->dimension != dimension || terrain->seed != seed) {
        dimension_terrain_reset(terrain);
        terrain->dimension = dimension;
        terrain->seed = seed;
        if (dimension == PEX_DIM_NETHER) nether_provider_init(&terrain->provider.nether, seed);
        else end_provider_init(&terrain->provider.end, seed);
    }
    memset(terrain->blocks, 0, sizeof(terrain->blocks));
    if (dimension == PEX_DIM_NETHER) {
        memset(terrain->metadata,0,sizeof(terrain->metadata));
        nether_fill_blocks(&terrain->provider.nether, seed, cx, cz, terrain->blocks,terrain->metadata);
    }
    else end_fill_blocks(&terrain->provider.end, cx, cz, terrain->blocks);
    memset(out, 0, FLAT_CHUNK_BLOCK_COUNT);
    memset(meta, 0, FLAT_CHUNK_BLOCK_COUNT);
    /* Preserve fortress stair directions and mark local blaze spawners. */
    for (int x = 0; x < 16; ++x) for (int z = 0; z < 16; ++z) {
        for (int y = 0; y < 128 && y <= FLAT_WORLD_Y_MAX; ++y) {
            int id = terrain->blocks[chunk_index(x, y, z)];
            int bi = flat_chunk_buf_index(x, y, z);
            out[bi] = id;
            if (id == BLOCK_MOB_SPAWNER && dimension == PEX_DIM_NETHER) meta[bi] = SPAWN_BLAZE;
            else if (dimension==PEX_DIM_NETHER && id==BLOCK_NETHER_BRICK_STAIRS) {
                int i=chunk_index(x,y,z);
                meta[bi]=(terrain->metadata[i>>1]>>((i&1)*4))&15;
            }
        }
        int bottom = flat_chunk_buf_index(x, 0, z);
        if (!out[bottom]) out[bottom] = BLOCK_BEDROCK;
    }
}

static void generate_chunk_with_loot(int cx, int cz, unsigned char *out, unsigned char *out_meta, int world_type, long long seed, TerrainProvider *reuse_tp, int dimension,DungeonQuery *query) {
    if (!out) return;
    memset(out, 0, FLAT_CHUNK_BLOCK_COUNT);
    if (out_meta) memset(out_meta, 0, FLAT_CHUNK_BLOCK_COUNT);

    if (dimension != PEX_DIM_OVERWORLD) {
        unsigned char *beta_blocks = (unsigned char*)calloc(32768u, 1);
        unsigned char *beta_data = (unsigned char*)calloc(16384u, 1);
        unsigned char heightmap[256];
        unsigned char biome_array[256];
        memset(heightmap, 0, sizeof(heightmap));
        memset(biome_array, 0, sizeof(biome_array));

        if (beta_blocks && beta_data) {
            worldgen_generate_dimension_chunk_arrays(seed, dimension, cx, cz, beta_blocks, beta_data, heightmap, biome_array);
            for (int lx = 0; lx < 16; lx++) {
                for (int lz = 0; lz < 16; lz++) {
                    for (int y = FLAT_WORLD_Y_MIN; y <= FLAT_WORLD_Y_MAX && y < 128; y++) {
                        int id = get_block_local(beta_blocks, lx, y, lz);
                        int bi = flat_chunk_buf_index(lx, y, lz);
                        out[bi] = (unsigned char)id;
                        if (out_meta && id==BLOCK_MOB_SPAWNER && dimension==PEX_DIM_NETHER) out_meta[bi]=SPAWN_BLAZE;
                        else if (out_meta && y < 128) {
                            int idx = chunk_index(lx, y, lz);
                            unsigned char packed = beta_data[idx >> 1];
                            out_meta[bi] = (unsigned char)((idx & 1) ? ((packed >> 4) & 15) : (packed & 15));
                        }
                    }
                    if (out[flat_chunk_buf_index(lx, 0, lz)] == 0) {
                        out[flat_chunk_buf_index(lx, 0, lz)] = BLOCK_BEDROCK;
                    }
                }
            }
        }
        free(beta_blocks);
        free(beta_data);
        return;
    }

    if (world_type != 0) {
#if (defined(PEX_PLATFORM_PSP) && !(defined(PEX_PSP_REAL_BETA_GEN) && PEX_PSP_REAL_BETA_GEN)) || defined(PEX_PLATFORM_WII)
        for (int lx = 0; lx < 16; lx++) {
            int wx = cx * 16 + lx;
            for (int lz = 0; lz < 16; lz++) {
                int wz = cz * 16 + lz;
                int h = psp_safe_height_at(wx, wz, seed);
                for (int y = FLAT_WORLD_Y_MIN; y <= FLAT_WORLD_Y_MAX; y++) {
                    int id = 0;
                    if (y == 0) id = BLOCK_BEDROCK;
                    else if (y < h - 4) {
                        unsigned int oh = psp_safe_terrain_hash(wx, wz, y * 31 + 7, seed);
                        if (y < 18 && (oh % 900u) < 4u) id = BLOCK_DIAMOND_ORE;
                        else if (y < 32 && (oh % 360u) < 4u) id = BLOCK_GOLD_ORE;
                        else if (y < 45 && (oh % 180u) < 5u) id = BLOCK_IRON_ORE;
                        else if (y < 58 && (oh % 115u) < 6u) id = BLOCK_COAL_ORE;
                        else id = BLOCK_STONE;
                    } else if (y < h) id = BLOCK_DIRT;
                    else if (y == h) id = BLOCK_GRASS;
                    else if (y <= 30 && h < 30) id = (y == 30) ? BLOCK_STILL_WATER : BLOCK_WATER;
                    out[flat_chunk_buf_index(lx, y, lz)] = (unsigned char)id;
                }
            }
        }
#else
        /* Real Beta-style generator path.  Keep the extracted 16x128x16 chunk
           on the heap so PSP worker threads do not lose half their stack to a
           32KB local array. */
        unsigned char *beta_blocks = (unsigned char*)calloc(32768u, 1);
        unsigned char *beta_data = out_meta ? (unsigned char*)calloc(16384u, 1) : NULL;

        TerrainProvider *local_tp = NULL;
        TerrainProvider *tp = reuse_tp;
        if (!tp) {
            local_tp = (TerrainProvider*)calloc(1, sizeof(*local_tp));
            if (local_tp) {
                terrain_provider_init(local_tp, (int64_t)seed);
                tp = local_tp;
            }
        }

        GenCanvas cv;
        cv.minCx = cx - 1;
        cv.minCz = cz - 1;
        cv.chunks = 3;
        cv.blocks = (beta_blocks && tp) ? (unsigned char*)calloc((size_t)cv.chunks * (size_t)cv.chunks * 32768u, 1) : NULL;
        cv.meta = (cv.blocks && out_meta) ? (unsigned char*)calloc((size_t)cv.chunks * (size_t)cv.chunks * 32768u, 1) : NULL;
        if (cv.blocks) {
            for (int dz = 0; dz < cv.chunks; dz++) {
                for (int dx = 0; dx < cv.chunks; dx++) {
                    generate_canvas_chunk(tp, &cv, cv.minCx + dx, cv.minCz + dz);
                }
            }
            /* Structures are part of the chunk provider, not only the offline
               hash/dump path.  Missing this call made /traceplace locate a
               legal village/stronghold start while normal in-game chunks had
               only terrain and decoration. */
            worldgen_place_structure_blocks(tp, &cv, cx, cz);
            for (int pz = cz - 1; pz <= cz; pz++) {
                for (int px = cx - 1; px <= cx; px++) {
                    populate_with_loot(tp, &cv, px, pz,query);
                }
            }
            extract_canvas_chunk(&cv, cx, cz, beta_blocks, beta_data);
            free(cv.blocks);
            free(cv.meta);
        }
        if (local_tp) { terrain_provider_free(local_tp); free(local_tp); }

        for (int lx = 0; lx < 16; lx++) {
            for (int lz = 0; lz < 16; lz++) {
                for (int y = FLAT_WORLD_Y_MIN; y <= FLAT_WORLD_Y_MAX; y++) {
                    int id = 0;
                    if (beta_blocks && y < 128) {
                        id = get_block_local(beta_blocks, lx, y, lz);
                    }
                    int bi = flat_chunk_buf_index(lx, y, lz);
                    out[bi] = (unsigned char)id;
                    if (out_meta && beta_data && y < 128) {
                        int idx = chunk_index(lx, y, lz);
                        unsigned char packed = beta_data[idx >> 1];
                        out_meta[bi] = (unsigned char)((idx & 1) ? ((packed >> 4) & 15) : (packed & 15));
                    }
                }
                if (out[flat_chunk_buf_index(lx, 0, lz)] == 0) {
                    out[flat_chunk_buf_index(lx, 0, lz)] = BLOCK_BEDROCK;
                }
            }
        }
        free(beta_blocks);
        free(beta_data);
#endif
    } else {
        for (int lx = 0; lx < 16; lx++) {
            for (int lz = 0; lz < 16; lz++) {
                out[flat_chunk_buf_index(lx, 0, lz)] = BLOCK_BEDROCK;
                out[flat_chunk_buf_index(lx, 1, lz)] = BLOCK_DIRT;
                out[flat_chunk_buf_index(lx, 2, lz)] = BLOCK_DIRT;
                out[flat_chunk_buf_index(lx, 3, lz)] = BLOCK_GRASS;
            }
        }
    }
}

static void flat_generate_chunk_base_with_meta(int cx,int cz,unsigned char *out,unsigned char *meta,int type,long long seed,TerrainProvider *tp,int dimension) {
    generate_chunk_with_loot(cx,cz,out,meta,type,seed,tp,dimension,NULL);
}

static void flat_generate_chunk_base(int cx, int cz, unsigned char *out, int world_type, long long seed, TerrainProvider *reuse_tp) {
    flat_generate_chunk_base_with_meta(cx, cz, out, NULL, world_type, seed, reuse_tp, g_current_dimension);
}

static TerrainProvider *flat_current_terrain_provider(void) {
#if (defined(PEX_PLATFORM_PSP) && !(defined(PEX_PSP_REAL_BETA_GEN) && PEX_PSP_REAL_BETA_GEN)) || defined(PEX_PLATFORM_WII)
    return NULL;
#else
    return (g_world_type && g_current_dimension == PEX_DIM_OVERWORLD) ? beta_stream_provider() : NULL;
#endif
}

static void flat_generate_chunk_base_to_buffer(int cx, int cz, unsigned char *out) {
    TerrainProvider *reuse = flat_current_terrain_provider();
    flat_generate_chunk_base(cx, cz, out, g_world_type, g_world_seed, reuse);
}

static void flat_copy_chunk_buffer(int cx, int cz, const unsigned char *buf) {
    if (!buf) return;
    for (int lx = 0; lx < 16; lx++) {
        int wx = cx * 16 + lx;
        if (wx < g_flat_world_origin_x || wx >= g_flat_world_origin_x + FLAT_WORLD_SIZE) continue;
        int fx = flat_storage_index(wx);
        for (int lz = 0; lz < 16; lz++) {
            int wz = cz * 16 + lz;
            if (wz < g_flat_world_origin_z || wz >= g_flat_world_origin_z + FLAT_WORLD_SIZE) continue;
            int fz = flat_storage_z_index(wz);
            for (int y = FLAT_WORLD_Y_MIN; y <= FLAT_WORLD_Y_MAX; y++) {
                g_flat_blocks[flat_y_index(y)][fz][fx] = buf[flat_chunk_buf_index(lx, y, lz)];
                g_flat_meta[flat_y_index(y)][fz][fx] = 0;
                g_flat_levels[flat_y_index(y)][fz][fx] = 0;
            }
        }
    }
    int lcx = stream_local_chunk_x(cx);
    int lcz = stream_local_chunk_z(cz);
    if (flat_local_chunk_valid(lcx, lcz)) flat_refresh_chunk_occupancy(lcx, lcz);
    flat_relight_fast_surface_chunk(cx, cz);
    if (flat_chunk_buffer_has_light_source(buf)) flat_mark_chunk_block_light_dirty(cx, cz);
#if defined(PEX_PLATFORM_PSP) && defined(PEX_PSP_FAST_WORLD) && PEX_PSP_FAST_WORLD
    psp_fast_surface_mark_dirty(cx * 16 + 8, cz * 16 + 8);
#endif
}

/* A powered plate in an older chunk may have no matching scheduled update.
   Preserve any saved deadline. Otherwise schedule the Java occupancy check. */
static void restore_plate_check(int x,int y,int z) {
    if (g_mp_connected) return;
    PressurePlateTimer *slot=NULL;
    for (int i=0;i<MAX_PRESSURE_PLATE_TIMERS;++i) {
        PressurePlateTimer *t=&g_pressure_plate_timers[i];
        if (!t->active) { if (!slot) slot=t; continue; }
        if (t->x==x && t->y==y && t->z==z) return;
    }
    if (slot) *slot=(PressurePlateTimer){1,x,y,z,20};
}

static void flat_load_chunk_delta(int cx, int cz) {
#if defined(PEX_PLATFORM_PSP) && defined(PEX_PSP_MEMORY_ONLY) && PEX_PSP_MEMORY_ONLY
    (void)cx; (void)cz; return;
#endif
#if defined(PEX_PLATFORM_WII)
    if (!g_wii_fat_ready || strncmp(g_loaded_world_dir, "memory:", 7) == 0) { (void)cx; (void)cz; return; }
#endif
    if (!g_loaded_world_dir[0]) return;
    char path[MAX_PATHBUF];
    flat_build_chunk_delta_path(cx, cz, path, sizeof(path), 0);
    FILE *f = fopen(path, "rb");
    if (!f && g_current_dimension==PEX_DIM_OVERWORLD) {
        flat_legacy_chunk_delta_path(cx, cz, path, sizeof(path));
        f = fopen(path, "rb");
    }
    if (!f) return;
    char magic[8];
    int rcx = 0, rcz = 0, count = 0;
    if (fread(magic, 1, 8, f) != 8 ||
        fread(&rcx, sizeof(rcx), 1, f) != 1 ||
        fread(&rcz, sizeof(rcz), 1, f) != 1 ||
        fread(&count, sizeof(count), 1, f) != 1) {
        fclose(f);
        return;
    }
    unsigned char *buf = (unsigned char*)malloc(FLAT_CHUNK_BLOCK_COUNT);
    unsigned char *meta = (unsigned char*)calloc(FLAT_CHUNK_BLOCK_COUNT, 1);
    if (!buf || !meta) { free(buf); free(meta); fclose(f); return; }
    int ok = chunk_delta_read_payload(f, magic, rcx, rcz, count, cx, cz, buf, meta);
    fclose(f);
    if (ok) {
        flat_copy_chunk_buffer(cx, cz, buf);
        {
            for (int lx = 0; lx < 16; lx++) {
                int wx = cx * 16 + lx;
                if (wx < g_flat_world_origin_x || wx >= g_flat_world_origin_x + FLAT_WORLD_SIZE) continue;
                int fx = flat_storage_index(wx);
                for (int lz = 0; lz < 16; lz++) {
                    int wz = cz * 16 + lz;
                    if (wz < g_flat_world_origin_z || wz >= g_flat_world_origin_z + FLAT_WORLD_SIZE) continue;
                    int fz = flat_storage_z_index(wz);
                    for (int y = FLAT_WORLD_Y_MIN; y <= FLAT_WORLD_Y_MAX; y++) {
                        int bi = flat_chunk_buf_index(lx, y, lz);
                        int id = g_flat_blocks[flat_y_index(y)][fz][fx];
                        g_flat_meta[flat_y_index(y)][fz][fx] = meta[bi];
                        if ((meta[bi]&1) && (id==BLOCK_STONE_PRESSURE_PLATE || id==BLOCK_WOOD_PRESSURE_PLATE))
                            restore_plate_check(wx,y,wz);
                        g_flat_levels[flat_y_index(y)][fz][fx] = block_is_liquid(id) ? (meta[bi] & 15) : 0;
                    }
                }
            }
        }
    }
    flat_relight_fast_surface_chunk(cx, cz);
    free(buf);
    free(meta);
}


static void flat_chunk_delta_path_for_dimension_dir(const char *world_dir, int dimension, int cx, int cz, char *out, size_t cap, int create_dir) {
    if (!world_dir || !world_dir[0]) {
        if (cap) out[0] = 0;
        return;
    }
    char bx[32], bz[32];
    base36_i32(cx, bx, sizeof(bx));
    base36_i32(cz, bz, sizeof(bz));
    char dir[MAX_PATHBUF];
    if (dimension == PEX_DIM_NETHER)
        snprintf(dir, sizeof(dir), "%s\\DIM-1\\chunks", world_dir);
    else if (dimension == PEX_DIM_END)
        snprintf(dir, sizeof(dir), "%s\\DIM1\\chunks", world_dir);
    else
        snprintf(dir, sizeof(dir), "%s\\chunks", world_dir);
    if (create_dir) make_dir_recursive(dir);
    snprintf(out, cap, "%s\\c.%s.%s.dat", dir, bx, bz);
}

static void flat_chunk_delta_path_for_dir(const char *world_dir, int cx, int cz, char *out, size_t cap, int create_dir) {
    flat_chunk_delta_path_for_dimension_dir(world_dir, g_current_dimension, cx, cz, out, cap, create_dir);
}

static void flat_legacy_chunk_delta_path_for_dir(const char *world_dir, int cx, int cz, char *out, size_t cap) {
    if (!world_dir || !world_dir[0]) {
        if (cap) out[0] = 0;
        return;
    }
    char bx[32], bz[32];
    base36_i32(cx, bx, sizeof(bx));
    base36_i32(cz, bz, sizeof(bz));
    snprintf(out, cap, "%s\\pexcraft_modified_chunks\\c.%s.%s.pcd", world_dir, bx, bz);
}

static void flat_load_chunk_delta_for_dimension_dir(const char *world_dir, int dimension, int cx, int cz,
                                                                          unsigned char *buf, unsigned char *meta) {
#if defined(PEX_PLATFORM_PSP) && defined(PEX_PSP_MEMORY_ONLY) && PEX_PSP_MEMORY_ONLY
    (void)world_dir; (void)dimension; (void)cx; (void)cz; (void)buf; (void)meta; return;
#endif
    if (!world_dir || !world_dir[0] || !buf || !meta) return;
    char path[MAX_PATHBUF];
    flat_chunk_delta_path_for_dimension_dir(world_dir, dimension, cx, cz, path, sizeof(path), 0);
    FILE *f = fopen(path, "rb");
    if (!f && dimension==PEX_DIM_OVERWORLD) {
        flat_legacy_chunk_delta_path_for_dir(world_dir, cx, cz, path, sizeof(path));
        f = fopen(path, "rb");
    }
    if (!f) return;
    char magic[8];
    int rcx = 0, rcz = 0, count = 0;
    if (fread(magic, 1, 8, f) != 8 ||
        fread(&rcx, sizeof(rcx), 1, f) != 1 ||
        fread(&rcz, sizeof(rcz), 1, f) != 1 ||
        fread(&count, sizeof(count), 1, f) != 1) {
        fclose(f);
        return;
    }
    /* A failed second read must not leave the generated chunk half replaced. */
    unsigned char *staging=malloc(2u*FLAT_CHUNK_BLOCK_COUNT);
    if (staging && chunk_delta_read_payload(f,magic,rcx,rcz,count,cx,cz,
                                            staging,staging+FLAT_CHUNK_BLOCK_COUNT)) {
        memcpy(buf,staging,FLAT_CHUNK_BLOCK_COUNT);
        memcpy(meta,staging+FLAT_CHUNK_BLOCK_COUNT,FLAT_CHUNK_BLOCK_COUNT);
    } else {
        pex_logf("Rejected incomplete chunk delta at %d,%d in dimension %d",cx,cz,dimension);
    }
    free(staging);
    fclose(f);
}

static void flat_load_chunk_delta_for_dir(const char *world_dir, int cx, int cz,
                                                                unsigned char *buf, unsigned char *meta) {
    flat_load_chunk_delta_for_dimension_dir(world_dir, g_current_dimension, cx, cz, buf, meta);
}

static int g_copy_chunk_skip_main_light = 0;
static void flat_copy_chunk_buffers(int cx, int cz, const unsigned char *buf, const unsigned char *meta) {
    if (!buf) return;

    int lcx = stream_local_chunk_x(cx);
    int lcz = stream_local_chunk_z(cz);
    int x0 = cx * 16 - g_flat_world_origin_x;
    int z0 = cz * 16 - g_flat_world_origin_z;
    int px0 = flat_storage_x_world(cx * FLAT_RENDER_CHUNK);
    unsigned short nonempty_mask = 0;

    if (x0 >= 0 && z0 >= 0 && x0 + 16 <= FLAT_WORLD_SIZE && z0 + 16 <= FLAT_WORLD_SIZE) {
        /* Hot streamed-chunk commit path.  On PC the active world is 512x256x512;
           one chunk copy is 65,536 blocks.  The old code called flat_index(),
           flat_z_index(), flat_y_index(), and flat_chunk_buf_index() for every
           cell, then scanned the entire chunk again for occupancy.  With 40-60
           completed results this was the real missing 600ms+ service time. */
        for (int yi = 0; yi < FLAT_WORLD_HEIGHT; ++yi) {
            unsigned short bit = (unsigned short)(1u << (yi / FLAT_RENDER_SECTION));
            const unsigned char *src_b_y = buf + yi * (FLAT_RENDER_CHUNK * FLAT_RENDER_CHUNK);
            const unsigned char *src_m_y = meta ? (meta + yi * (FLAT_RENDER_CHUNK * FLAT_RENDER_CHUNK)) : NULL;
            for (int lz = 0; lz < FLAT_RENDER_CHUNK; ++lz) {
                int pz = flat_storage_z_world(cz * FLAT_RENDER_CHUNK + lz);
                unsigned char *dst_b = &g_flat_blocks[yi][pz][px0];
                unsigned char *dst_m = &g_flat_meta[yi][pz][px0];
                unsigned char *dst_l = &g_flat_levels[yi][pz][px0];
                const unsigned char *sb = src_b_y + lz * FLAT_RENDER_CHUNK;
                const unsigned char *sm = src_m_y ? (src_m_y + lz * FLAT_RENDER_CHUNK) : NULL;
                for (int lx = 0; lx < FLAT_RENDER_CHUNK; ++lx) {
                    int id = sb[lx];
                    unsigned char m = sm ? sm[lx] : 0;
                    dst_b[lx] = (unsigned char)id;
                    dst_m[lx] = m;
                    if ((m&1) && (id==BLOCK_STONE_PRESSURE_PLATE || id==BLOCK_WOOD_PRESSURE_PLATE))
                        restore_plate_check(cx*16+lx,yi+FLAT_WORLD_Y_MIN,cz*16+lz);
                    dst_l[lx] = block_is_liquid(id) ? (m & 15) : 0;
                    if (id) nonempty_mask |= bit;
                }
            }
        }
        if (flat_local_chunk_valid(lcx, lcz)) g_flat_chunk_section_non_empty_mask[lcz][lcx] = nonempty_mask;
    } else {
        for (int lx = 0; lx < 16; lx++) {
            int wx = cx * 16 + lx;
            if (wx < g_flat_world_origin_x || wx >= g_flat_world_origin_x + FLAT_WORLD_SIZE) continue;
            int fx = flat_storage_index(wx);
            for (int lz = 0; lz < 16; lz++) {
                int wz = cz * 16 + lz;
                if (wz < g_flat_world_origin_z || wz >= g_flat_world_origin_z + FLAT_WORLD_SIZE) continue;
                int fz = flat_storage_z_index(wz);
                for (int y = FLAT_WORLD_Y_MIN; y <= FLAT_WORLD_Y_MAX; y++) {
                    int bi = flat_chunk_buf_index(lx, y, lz);
                    int yi = flat_y_index(y);
                    int id = buf[bi];
                    unsigned char m = meta ? meta[bi] : 0;
                    g_flat_blocks[yi][fz][fx] = (unsigned char)id;
                    g_flat_meta[yi][fz][fx] = m;
                    if ((m&1) && (id==BLOCK_STONE_PRESSURE_PLATE || id==BLOCK_WOOD_PRESSURE_PLATE))
                        restore_plate_check(wx,y,wz);
                    g_flat_levels[yi][fz][fx] = block_is_liquid(id) ? (m & 15) : 0;
                }
            }
        }
        if (flat_local_chunk_valid(lcx, lcz)) flat_refresh_chunk_occupancy(lcx, lcz);
    }

    if (!g_copy_chunk_skip_main_light) flat_relight_fast_surface_chunk(cx, cz);
    if (!g_copy_chunk_skip_main_light && flat_chunk_buffer_has_light_source(buf)) flat_mark_chunk_block_light_dirty(cx, cz);
}

static int save_one_modified_flat_chunk(int lcx, int lcz) {
#if defined(PEX_PLATFORM_PSP) && defined(PEX_PSP_MEMORY_ONLY) && PEX_PSP_MEMORY_ONLY
    if (lcz >= 0 && lcz < FLAT_RENDER_CHUNKS && lcx >= 0 && lcx < FLAT_RENDER_CHUNKS) g_flat_world_chunk_modified[lcz][lcx] = 0;
    return 1;
#endif
    if (!g_loaded_world_dir[0]) return 1;
    if (lcx < 0 || lcx >= FLAT_RENDER_CHUNKS || lcz < 0 || lcz >= FLAT_RENDER_CHUNKS) return 1;
    if (!g_flat_world_chunk_modified[lcz][lcx]) return 1;

    int cx = floor_div16(g_flat_world_origin_x) + lcx;
    int cz = floor_div16(g_flat_world_origin_z) + lcz;
    unsigned char *cur = (unsigned char*)malloc(FLAT_CHUNK_BLOCK_COUNT);
    unsigned char *cur_meta = (unsigned char*)malloc(FLAT_CHUNK_BLOCK_COUNT);
    if (!cur || !cur_meta) { free(cur); free(cur_meta); return 0; }

    copy_save_chunk(cx, cz, cur, cur_meta);
    char path[MAX_PATHBUF];
    flat_chunk_delta_path(cx, cz, path, sizeof(path));
    TerrainProvider *reuse = flat_current_terrain_provider();
    int ok = save_chunk_if_changed(path, cx, cz, cur, cur_meta, g_world_type, g_world_seed,
                                   g_current_dimension, reuse);
    if (ok) g_flat_world_chunk_modified[lcz][lcx] = 0;
    free(cur);
    free(cur_meta);
    return ok;
}

static int save_modified_flat_chunks_sync(void) {
#if defined(PEX_PLATFORM_PSP) && defined(PEX_PSP_MEMORY_ONLY) && PEX_PSP_MEMORY_ONLY
    memset(g_flat_world_chunk_modified, 0, sizeof(g_flat_world_chunk_modified));
    return 1;
#endif
    if (!g_loaded_world_dir[0]) return 1;
    int ok = 1;
    for (int lcz = 0; lcz < FLAT_RENDER_CHUNKS; lcz++) {
        for (int lcx = 0; lcx < FLAT_RENDER_CHUNKS; lcx++) {
            if (!save_one_modified_flat_chunk(lcx, lcz)) ok = 0;
        }
    }
    return ok;
}

static void save_modified_flat_chunks(void) {
    request_chunk_save_async();
}


static void flat_note_section_mesh_changed(int sy, int cz, int cx) {
    if (sy < 0 || sy >= FLAT_RENDER_SECTIONS_Y || cz < 0 || cz >= FLAT_RENDER_CHUNKS || cx < 0 || cx >= FLAT_RENDER_CHUNKS) return;
    g_flat_section_mesh_version[sy][cz][cx]++;
    if (g_flat_section_mesh_version[sy][cz][cx] == 0) g_flat_section_mesh_version[sy][cz][cx] = 1;
    g_flat_section_mesh_building[sy][cz][cx] = 0;
    g_flat_section_building_mesh_version[sy][cz][cx] = 0;
    g_flat_section_building_light_version[sy][cz][cx] = 0;
}

static void flat_mark_all_chunks_dirty(void) {
    for (int cz = 0; cz < FLAT_RENDER_CHUNKS; cz++) {
        for (int cx = 0; cx < FLAT_RENDER_CHUNKS; cx++) {
            if (g_flat_world_chunk_generated[cz][cx]) flat_refresh_chunk_occupancy(cx, cz);
            g_flat_world_chunk_dirty[cz][cx] = 1;
            g_flat_world_chunk_valid[cz][cx] = 0;
            g_flat_world_chunk_has_liquid[cz][cx] = 0;
            for (int sy = 0; sy < FLAT_RENDER_SECTIONS_Y; sy++) {
                flat_mark_generated_section(cx, cz, sy);
            }
        }
    }
    g_flat_renderer_sort_dirty = 1;
    g_flat_world_geometry_dirty = 0;
    g_flat_section_geometry_dirty = 0;
}

static void stivufine_update_water_opacity(void) {
    /* StivuFine 1.2.5 updateWaterOpacity():
       - vanilla water light opacity is 3;
       - Clear Water sets moving/still water light opacity to 1;
       - loaded chunks have their skylight regenerated;
       - renderers are reloaded.
       PexCraft derives opacity from flat_light_opacity_for_id(), so changing
       g_opts.sf_clear_water is enough for future lighting.  This pass
       regenerates the active generated chunks now and invalidates their meshes,
       matching the Java visible-world refresh behavior. */
    int base_cx = floor_div16(g_flat_world_origin_x);
    int base_cz = floor_div16(g_flat_world_origin_z);
    int any = 0;
    for (int lcz = 0; lcz < FLAT_RENDER_CHUNKS; ++lcz) {
        for (int lcx = 0; lcx < FLAT_RENDER_CHUNKS; ++lcx) {
            if (!g_flat_world_chunk_generated[lcz][lcx]) continue;
            flat_relight_fast_surface_chunk(base_cx + lcx, base_cz + lcz);
            any = 1;
        }
    }
    if (any) {
        flat_mark_light_dirty_region(base_cx * 16, base_cz * 16,
                                     (base_cx + FLAT_RENDER_CHUNKS) * 16 - 1,
                                     (base_cz + FLAT_RENDER_CHUNKS) * 16 - 1);
    }
    flat_mark_all_chunks_dirty();
}

static void flat_mark_chunks_dirty_near(int x, int z) {
    if (!flat_in_bounds(x, FLAT_WORLD_Y_MIN, z)) return;
    int fx = flat_index(x);
    int fz = flat_z_index(z);
    int cx0 = fx / FLAT_RENDER_CHUNK;
    int cz0 = fz / FLAT_RENDER_CHUNK;

    for (int dz = -1; dz <= 1; dz++) {
        for (int dx = -1; dx <= 1; dx++) {
            int cx = cx0 + dx;
            int cz = cz0 + dz;
            if (cx >= 0 && cx < FLAT_RENDER_CHUNKS && cz >= 0 && cz < FLAT_RENDER_CHUNKS) {
                g_flat_world_chunk_dirty[cz][cx] = 1;
                for (int sy = 0; sy < FLAT_RENDER_SECTIONS_Y; sy++) {
                    g_flat_section_dirty[sy][cz][cx] = 1;
                    flat_note_section_mesh_changed(sy, cz, cx);
                }
            }
        }
    }
    g_flat_renderer_sort_dirty = 1;
}


#define FLAT_EDIT_PRIORITY_QUEUE_MAX 96
static int g_flat_edit_priority_count = 0;
static unsigned char g_flat_edit_priority_sy[FLAT_EDIT_PRIORITY_QUEUE_MAX];
static unsigned char g_flat_edit_priority_cx[FLAT_EDIT_PRIORITY_QUEUE_MAX];
static unsigned char g_flat_edit_priority_cz[FLAT_EDIT_PRIORITY_QUEUE_MAX];

static void flat_note_edit_priority_section(int cx, int cz, int sy) {
    if (!flat_local_chunk_valid(cx, cz) || !flat_section_index_valid(sy)) return;
    /* Only near-world edits need urgent visible feedback.  Background stream
       chunk dirties must not enter this queue or they will bury the player's
       own block placement behind terrain filling. */
    float wx = (float)(g_flat_world_origin_x + cx * FLAT_RENDER_CHUNK + 8);
    float wz = (float)(g_flat_world_origin_z + cz * FLAT_RENDER_CHUNK + 8);
    float dx = wx - g_player_x;
    float dz = wz - g_player_z;
    if ((dx * dx + dz * dz) > (96.0f * 96.0f)) return;

    for (int i = 0; i < g_flat_edit_priority_count; ++i) {
        if (g_flat_edit_priority_sy[i] == (unsigned char)sy &&
            g_flat_edit_priority_cx[i] == (unsigned char)cx &&
            g_flat_edit_priority_cz[i] == (unsigned char)cz) return;
    }
    if (g_flat_edit_priority_count >= FLAT_EDIT_PRIORITY_QUEUE_MAX) {
        /* Drop the oldest entry.  If an old edit still needs a mesh, the normal
           dirty-section scan will catch it; the newest edit is what must feel
           instant under the cursor. */
        memmove(g_flat_edit_priority_sy, g_flat_edit_priority_sy + 1, FLAT_EDIT_PRIORITY_QUEUE_MAX - 1);
        memmove(g_flat_edit_priority_cx, g_flat_edit_priority_cx + 1, FLAT_EDIT_PRIORITY_QUEUE_MAX - 1);
        memmove(g_flat_edit_priority_cz, g_flat_edit_priority_cz + 1, FLAT_EDIT_PRIORITY_QUEUE_MAX - 1);
        g_flat_edit_priority_count = FLAT_EDIT_PRIORITY_QUEUE_MAX - 1;
    }
    g_flat_edit_priority_sy[g_flat_edit_priority_count] = (unsigned char)sy;
    g_flat_edit_priority_cx[g_flat_edit_priority_count] = (unsigned char)cx;
    g_flat_edit_priority_cz[g_flat_edit_priority_count] = (unsigned char)cz;
    g_flat_edit_priority_count++;
    if (g_loggy_enabled) g_loggy_mesh_edit_priority_queued++;
}

static int flat_take_edit_priority_section(int *sy, int *cx, int *cz) {
    if (g_flat_edit_priority_count <= 0) return 0;
    if (sy) *sy = g_flat_edit_priority_sy[0];
    if (cx) *cx = g_flat_edit_priority_cx[0];
    if (cz) *cz = g_flat_edit_priority_cz[0];
    if (g_flat_edit_priority_count > 1) {
        memmove(g_flat_edit_priority_sy, g_flat_edit_priority_sy + 1, (size_t)(g_flat_edit_priority_count - 1));
        memmove(g_flat_edit_priority_cx, g_flat_edit_priority_cx + 1, (size_t)(g_flat_edit_priority_count - 1));
        memmove(g_flat_edit_priority_cz, g_flat_edit_priority_cz + 1, (size_t)(g_flat_edit_priority_count - 1));
    }
    g_flat_edit_priority_count--;
    g_loggy_mesh_edit_priority_left = g_flat_edit_priority_count;
    if (g_loggy_enabled) g_loggy_mesh_edit_priority_drained++;
    return 1;
}

static void flat_mark_edit_section_dirty(int cx, int cz, int sy) {
    flat_mark_section_dirty(cx, cz, sy);
    if (flat_local_chunk_valid(cx, cz) && flat_section_index_valid(sy)) {
        /* Edits must not wait behind a stale in-flight worker build of the same
           section.  The version bump from flat_mark_section_dirty() makes the
           old result disposable; clearing the building flag lets the priority
           worker pool snapshot the newest block data immediately. */
        g_flat_section_mesh_building[sy][cz][cx] = 0;
        g_flat_section_building_mesh_version[sy][cz][cx] = 0;
        g_flat_section_building_light_version[sy][cz][cx] = 0;
    }
    flat_note_edit_priority_section(cx, cz, sy);
}

static void flat_mark_section_dirty(int cx, int cz, int sy) {
    if (!flat_local_chunk_valid(cx, cz) || !flat_section_index_valid(sy)) return;
    g_flat_section_dirty[sy][cz][cx] = 1;
    flat_note_section_mesh_changed(sy, cz, cx);
    g_flat_world_chunk_dirty[cz][cx] = 1;
    g_flat_renderer_sort_dirty = 1;
}

static void flat_mark_section_light_dirty(int cx, int cz, int sy) {
    if (!flat_local_chunk_valid(cx, cz) || !flat_section_index_valid(sy)) return;
    if (!g_flat_world_chunk_generated[cz][cx]) return;
    /* Lighting repaint only: never bump terrain revision and never uninstall the
       current mesh.  The old mesh stays drawable until an async mesh for the
       new light revision is accepted. */
    g_flat_section_dirty[sy][cz][cx] = 1;
    if (g_flat_section_mesh_building[sy][cz][cx] &&
        (g_flat_section_building_mesh_version[sy][cz][cx] != g_flat_section_mesh_version[sy][cz][cx] ||
         g_flat_section_building_light_version[sy][cz][cx] != g_flat_chunk_light_version[cz][cx])) {
        g_flat_section_mesh_building[sy][cz][cx] = 0;
        g_flat_section_building_mesh_version[sy][cz][cx] = 0;
        g_flat_section_building_light_version[sy][cz][cx] = 0;
    }
    g_flat_world_chunk_dirty[cz][cx] = 1;
    g_flat_renderer_sort_dirty = 1;
}

static void flat_mark_light_sections_dirty_near_block(int x, int y, int z) {
    if (!flat_in_bounds(x, y, z)) return;
    int fx = flat_index(x);
    int fz = flat_z_index(z);
    int cx0 = fx / FLAT_RENDER_CHUNK;
    int cz0 = fz / FLAT_RENDER_CHUNK;
    int sy0 = (y - FLAT_WORLD_Y_MIN) / FLAT_RENDER_SECTION;

    flat_mark_section_light_dirty(cx0, cz0, sy0);
    if ((fx & (FLAT_RENDER_CHUNK - 1)) == 0) flat_mark_section_light_dirty(cx0 - 1, cz0, sy0);
    if ((fx & (FLAT_RENDER_CHUNK - 1)) == FLAT_RENDER_CHUNK - 1) flat_mark_section_light_dirty(cx0 + 1, cz0, sy0);
    if ((fz & (FLAT_RENDER_CHUNK - 1)) == 0) flat_mark_section_light_dirty(cx0, cz0 - 1, sy0);
    if ((fz & (FLAT_RENDER_CHUNK - 1)) == FLAT_RENDER_CHUNK - 1) flat_mark_section_light_dirty(cx0, cz0 + 1, sy0);
    if (((y - FLAT_WORLD_Y_MIN) & (FLAT_RENDER_SECTION - 1)) == 0) flat_mark_section_light_dirty(cx0, cz0, sy0 - 1);
    if (((y - FLAT_WORLD_Y_MIN) & (FLAT_RENDER_SECTION - 1)) == FLAT_RENDER_SECTION - 1) flat_mark_section_light_dirty(cx0, cz0, sy0 + 1);
}

static void flat_mark_sections_dirty_near_block(int x, int y, int z) {
    if (!flat_in_bounds(x, y, z)) return;
    /* A player/block edit should be visible quickly.  Java adds the touched
       WorldRenderer(s) to worldRenderersToUpdate immediately; keep the heavy
       mesh rebuild off-thread, but tell the render side to prioritize adopting
       nearby completed edit meshes over background streaming results. */
    g_flat_recent_block_mesh_dirty_tick = g_ingame_ticks;
    int fx = flat_index(x);
    int fz = flat_z_index(z);
    int cx0 = fx / FLAT_RENDER_CHUNK;
    int cz0 = fz / FLAT_RENDER_CHUNK;
    int sy0 = (y - FLAT_WORLD_Y_MIN) / FLAT_RENDER_SECTION;

    /* Java 1.5.2 marks the 16^3 WorldRenderer containing the changed block
       and only crosses into adjacent renderers when the block touches their
       shared boundary.  The previous implementation dirtied the full 3x3x3
       neighborhood for every edit/liquid/falling-block update, causing 27
       sections to be rebuilt for many single-block changes. */
    flat_mark_edit_section_dirty(cx0, cz0, sy0);
    if ((fx & (FLAT_RENDER_CHUNK - 1)) == 0) flat_mark_edit_section_dirty(cx0 - 1, cz0, sy0);
    if ((fx & (FLAT_RENDER_CHUNK - 1)) == FLAT_RENDER_CHUNK - 1) flat_mark_edit_section_dirty(cx0 + 1, cz0, sy0);
    if ((fz & (FLAT_RENDER_CHUNK - 1)) == 0) flat_mark_edit_section_dirty(cx0, cz0 - 1, sy0);
    if ((fz & (FLAT_RENDER_CHUNK - 1)) == FLAT_RENDER_CHUNK - 1) flat_mark_edit_section_dirty(cx0, cz0 + 1, sy0);
    if (((y - FLAT_WORLD_Y_MIN) & (FLAT_RENDER_SECTION - 1)) == 0) flat_mark_edit_section_dirty(cx0, cz0, sy0 - 1);
    if (((y - FLAT_WORLD_Y_MIN) & (FLAT_RENDER_SECTION - 1)) == FLAT_RENDER_SECTION - 1) flat_mark_edit_section_dirty(cx0, cz0, sy0 + 1);
}


#define FLAT_VISUAL_EDIT_MAX 48
typedef struct FlatVisualEditBlock {
    int x, y, z;
    int id;
    int tick;
} FlatVisualEditBlock;
static FlatVisualEditBlock g_flat_visual_edits[FLAT_VISUAL_EDIT_MAX];
static int g_flat_visual_edit_count = 0;

static void flat_note_visual_edit_block(int x, int y, int z, int id) {
    if (id <= 0 || !flat_in_bounds(x, y, z)) return;
    /* This is not correctness lighting or a mesh cache.  It is a one-block
       visual receipt so the click is visible before the slow GL/display-list
       section mesh catches up. */
    for (int i = 0; i < g_flat_visual_edit_count; ++i) {
        if (g_flat_visual_edits[i].x == x && g_flat_visual_edits[i].y == y && g_flat_visual_edits[i].z == z) {
            g_flat_visual_edits[i].id = id;
            g_flat_visual_edits[i].tick = g_ingame_ticks;
            return;
        }
    }
    if (g_flat_visual_edit_count >= FLAT_VISUAL_EDIT_MAX) {
        memmove(g_flat_visual_edits, g_flat_visual_edits + 1, sizeof(g_flat_visual_edits[0]) * (FLAT_VISUAL_EDIT_MAX - 1));
        g_flat_visual_edit_count = FLAT_VISUAL_EDIT_MAX - 1;
    }
    g_flat_visual_edits[g_flat_visual_edit_count].x = x;
    g_flat_visual_edits[g_flat_visual_edit_count].y = y;
    g_flat_visual_edits[g_flat_visual_edit_count].z = z;
    g_flat_visual_edits[g_flat_visual_edit_count].id = id;
    g_flat_visual_edits[g_flat_visual_edit_count].tick = g_ingame_ticks;
    g_flat_visual_edit_count++;
}

static void flat_prune_visual_edit_index(int i) {
    if (i < 0 || i >= g_flat_visual_edit_count) return;
    if (i + 1 < g_flat_visual_edit_count) {
        memmove(g_flat_visual_edits + i, g_flat_visual_edits + i + 1,
                sizeof(g_flat_visual_edits[0]) * (size_t)(g_flat_visual_edit_count - i - 1));
    }
    g_flat_visual_edit_count--;
}

static int flat_section_has_blocks(int lcx, int lcz, int sy) {
    if (!flat_local_chunk_valid(lcx, lcz) || !flat_section_index_valid(sy)) return 0;
    return (g_flat_chunk_section_non_empty_mask[lcz][lcx] & (unsigned short)(1u << sy)) != 0;
}

static void flat_bump_light_version(int lcx, int lcz) {
    if (!flat_local_chunk_valid(lcx, lcz)) return;
    g_flat_chunk_light_version[lcz][lcx]++;
    if (g_flat_chunk_light_version[lcz][lcx] == 0) g_flat_chunk_light_version[lcz][lcx] = 1;
}

static int flat_chunk_light_ready(int lcx, int lcz) {
    if (!flat_local_chunk_valid(lcx, lcz)) return 0;
    /* Strict renderer rule: generated terrain is not drawable until a light
       buffer was explicitly published for that chunk.  Drawing terrain before
       this is what produced black/ghost chunk patches. */
    int wcx = floor_div16(g_flat_world_origin_x) + lcx;
    int wcz = floor_div16(g_flat_world_origin_z) + lcz;
    return (g_flat_world_chunk_generated[lcz][lcx] &&
            g_flat_chunk_world_cx[lcz][lcx] == wcx &&
            g_flat_chunk_world_cz[lcz][lcx] == wcz &&
            g_flat_chunk_light_ready[lcz][lcx]) ? 1 : 0;
}

static void flat_publish_light_ready(int lcx, int lcz, int ready, int dirty_sections) {
    if (!flat_local_chunk_valid(lcx, lcz)) return;
    int old_ready = g_flat_chunk_light_ready[lcz][lcx];
    int new_ready = ready ? 1 : 0;
    g_flat_chunk_light_ready[lcz][lcx] = new_ready;
    if (!new_ready) g_flat_chunk_light_valid[lcz][lcx] = 0;

    /* Strict light ownership: a light revision changes only on explicit publish.
       That makes lighting self-heal possible without random renderer churn. */
    if (old_ready != new_ready || (new_ready && dirty_sections)) {
        flat_bump_light_version(lcx, lcz);
    }

    if (!dirty_sections) return;
    for (int sy = 0; sy < FLAT_RENDER_SECTIONS_Y; ++sy) {
        if (!flat_section_has_blocks(lcx, lcz, sy)) {
            g_flat_section_mesh_building[sy][lcz][lcx] = 0;
            g_flat_section_building_mesh_version[sy][lcz][lcx] = 0;
            g_flat_section_building_light_version[sy][lcz][lcx] = 0;
            g_flat_section_mesh_light_version[sy][lcz][lcx] = g_flat_chunk_light_version[lcz][lcx];
            continue;
        }
        if (!new_ready) {
            g_flat_section_dirty[sy][lcz][lcx] = 1;
            g_flat_section_valid[sy][lcz][lcx] = 0;
            g_flat_section_mesh_building[sy][lcz][lcx] = 0;
            g_flat_section_building_mesh_version[sy][lcz][lcx] = 0;
            g_flat_section_building_light_version[sy][lcz][lcx] = 0;
        } else if (!g_flat_section_valid[sy][lcz][lcx]) {
            flat_mark_generated_section(lcx, lcz, sy);
        } else {
            flat_mark_section_light_dirty(lcx, lcz, sy);
        }
    }
}

static void flat_mark_generated_section(int lcx, int lcz, int sy) {
    if (!flat_local_chunk_valid(lcx, lcz) || !flat_section_index_valid(sy)) return;
    if (!flat_chunk_light_ready(lcx, lcz) && g_flat_world_chunk_generated[lcz][lcx]) {
        g_flat_section_dirty[sy][lcz][lcx] = 1;
        g_flat_section_valid[sy][lcz][lcx] = 0;
        flat_note_section_mesh_changed(sy, lcz, lcx);
        g_flat_world_chunk_dirty[lcz][lcx] = 1;
        return;
    }
    if (flat_section_has_blocks(lcx, lcz, sy)) {
        g_flat_section_dirty[sy][lcz][lcx] = 1;
        flat_note_section_mesh_changed(sy, lcz, lcx);
        g_flat_section_valid[sy][lcz][lcx] = 0;
        g_flat_section_skip_pass[sy][lcz][lcx][0] = 1;
        g_flat_section_skip_pass[sy][lcz][lcx][1] = 1;
        g_flat_world_chunk_dirty[lcz][lcx] = 1;
        g_flat_world_chunk_valid[lcz][lcx] = 0;
    } else {
        /* Empty 16-high sections do not need a display-list/native-mesh rebuild.
           The section-existence mask makes this O(1), like Java's empty
           ExtendedBlockStorage sections, instead of a 4096-block scan. */
        g_flat_section_dirty[sy][lcz][lcx] = 0;
        g_flat_section_mesh_building[sy][lcz][lcx] = 0;
        g_flat_section_valid[sy][lcz][lcx] = 1;
        g_flat_section_skip_pass[sy][lcz][lcx][0] = 1;
        g_flat_section_skip_pass[sy][lcz][lcx][1] = 1;
        g_flat_section_mesh_light_version[sy][lcz][lcx] = g_flat_chunk_light_version[lcz][lcx];
    }
}

static int stream_generated_border_has_blocks(int cx, int cz, int sy, int dir) {
    if (!flat_local_chunk_valid(cx, cz) || !flat_section_index_valid(sy)) return 0;
    int x0 = cx * FLAT_RENDER_CHUNK;
    int z0 = cz * FLAT_RENDER_CHUNK;
    int y0 = sy * FLAT_RENDER_SECTION;
    int y1 = y0 + FLAT_RENDER_SECTION;
    if (y1 > FLAT_WORLD_HEIGHT) y1 = FLAT_WORLD_HEIGHT;

    int bx0 = x0, bx1 = x0 + FLAT_RENDER_CHUNK;
    int bz0 = z0, bz1 = z0 + FLAT_RENDER_CHUNK;
    if (dir == 0) { bx0 = x0; bx1 = x0 + 1; }
    else if (dir == 1) { bx0 = x0 + FLAT_RENDER_CHUNK - 1; bx1 = x0 + FLAT_RENDER_CHUNK; }
    else if (dir == 2) { bz0 = z0; bz1 = z0 + 1; }
    else { bz0 = z0 + FLAT_RENDER_CHUNK - 1; bz1 = z0 + FLAT_RENDER_CHUNK; }

    for (int y = y0; y < y1; ++y) {
        for (int z = bz0; z < bz1; ++z) {
            for (int x = bx0; x < bx1; ++x) {
                if (g_flat_blocks[y][flat_storage_z_local(z)][flat_storage_x_local(x)] != 0) return 1;
            }
        }
    }
    return 0;
}

static void stream_mark_neighbor_dirty_if_border_changed(int src_cx, int src_cz, int nx, int nz, int sy, int dir) {
    if (!flat_local_chunk_valid(nx, nz) || !flat_section_index_valid(sy)) return;
    if (!g_flat_world_chunk_generated[nz][nx]) return;
    if (!flat_section_has_blocks(nx, nz, sy)) return;
    if (!stream_generated_border_has_blocks(src_cx, src_cz, sy, dir)) return;
    flat_mark_section_dirty(nx, nz, sy);
}

/* Runtime streamed chunks already arrive with per-column/per-block light buffers
   computed on the worker (StreamAsyncResult.sky/blocklight).  The old runtime
   install path still marked every installed chunk as "light not ready" and
   merged all streamed chunks into one global dirty rectangle.  With 40-60
   completed results waiting, that produced light_worker spikes around 1s+ and
   left generated chunks visually/gameplay-delayed even though terrain generation
   had already finished. */
static int g_stream_runtime_chunk_light_repair = 1;

static void stream_queue_one_chunk_light_validation(int lcx, int lcz) {
    if (!flat_local_chunk_valid(lcx, lcz) || !g_flat_world_chunk_generated[lcz][lcx]) return;
    int wcx = floor_div16(g_flat_world_origin_x) + lcx;
    int wcz = floor_div16(g_flat_world_origin_z) + lcz;
    if (g_flat_chunk_world_cx[lcz][lcx] != wcx || g_flat_chunk_world_cz[lcz][lcx] != wcz) return;
    flat_mark_light_dirty_region(wcx * FLAT_RENDER_CHUNK,
                                 wcz * FLAT_RENDER_CHUNK,
                                 wcx * FLAT_RENDER_CHUNK + FLAT_RENDER_CHUNK - 1,
                                 wcz * FLAT_RENDER_CHUNK + FLAT_RENDER_CHUNK - 1);
}

static void stream_request_one_chunk_light_validation(int lcx, int lcz) {
    if (!flat_local_chunk_valid(lcx, lcz) || !g_flat_world_chunk_generated[lcz][lcx]) return;
    int wcx = floor_div16(g_flat_world_origin_x) + lcx;
    int wcz = floor_div16(g_flat_world_origin_z) + lcz;
    if (g_flat_chunk_world_cx[lcz][lcx] != wcx || g_flat_chunk_world_cz[lcz][lcx] != wcz) return;

    g_flat_chunk_light_valid[lcz][lcx] = 0;
    for (;;) {
        LONG state = InterlockedCompareExchange(&g_flat_chunk_light_repair_state[lcz][lcx], 0, 0);
        if (state == 0) {
            if (InterlockedCompareExchange(&g_flat_chunk_light_repair_state[lcz][lcx], 1, 0) == 0) {
                stream_queue_one_chunk_light_validation(lcx, lcz);
                return;
            }
            continue;
        }
        if (state == 1) {
            /* One repair is already queued or running.  Remember only that one
               follow-up is needed; do not enqueue another duplicate rectangle. */
            (void)InterlockedCompareExchange(&g_flat_chunk_light_repair_state[lcz][lcx], 2, 1);
        }
        return;
    }
}

static void stream_queue_chunk_light_validation(int lcx, int lcz) {
    if (!flat_local_chunk_valid(lcx, lcz)) return;

    /* A newly published chunk changes the light boundary for itself and each
       already-present horizontal neighbor.  Keep all five correctness repairs,
       but coalesce repeated requests while a chunk is queued/in flight. */
    static const int dx[5] = {0, -1, 1, 0, 0};
    static const int dz[5] = {0, 0, 0, -1, 1};
    for (int i = 0; i < 5; ++i) {
        stream_request_one_chunk_light_validation(lcx + dx[i], lcz + dz[i]);
    }
}

static void stream_mark_chunk_generated(int lcx, int lcz) {
    if (!flat_local_chunk_valid(lcx, lcz)) return;
    int wcx = floor_div16(g_flat_world_origin_x) + lcx;
    int wcz = floor_div16(g_flat_world_origin_z) + lcz;
    pex_logf_trace("chunk generated mark local=%d,%d world=%d,%d", lcx, lcz, wcx, wcz);
    g_flat_world_chunk_generated[lcz][lcx] = 1;
    g_flat_chunk_world_cx[lcz][lcx] = wcx;
    g_flat_chunk_world_cz[lcz][lcx] = wcz;
    /* Disk chunks hold a safe final block. Only resume a matching motion,
       so a newer chunk edit wins over a stale world snapshot. */
    for (int i=0;i<piston_count;i++) {
        PistonMotion p=piston_moves[i];
        if (floor_div16(p.x)!=wcx || floor_div16(p.z)!=wcz) continue;
        if (flat_get_block(p.x,p.y,p.z)==p.id && flat_get_meta(p.x,p.y,p.z)==p.meta)
            g_flat_blocks[flat_y_index(p.y)][flat_storage_z_index(p.z)][flat_storage_index(p.x)]=BLOCK_PISTON_MOVING;
    }
    g_flat_chunk_initial_preload[lcz][lcx] = g_stream_generation_keep_completed ? 1 : 0;

    if (g_stream_generation_keep_completed) {
        /* Publish the worker's direct-light seed immediately, then validate the
           chunk and its available neighbors through the bounded 16x16 lighting
           queue.  Seeded light remains drawable, but it is no longer silently
           treated as neighbor-perfect final light. */
        flat_publish_light_ready(lcx, lcz, 1, 1);
        g_flat_chunk_light_valid[lcz][lcx] = 0;
        stream_queue_chunk_light_validation(lcx, lcz);
    } else {
        /* Runtime streaming installs light buffers that were generated with the
           chunk.  Do NOT enqueue one dirty light region per streamed chunk here.
           flat_mark_light_dirty_region() coalesces by expanding a single bounding
           rectangle, so a ring of streamed chunks becomes one huge relight job.
           That is exactly what the log showed: terrain ~60ms, pushwait ~0ms, but
           light_worker ~1000ms and result backlog still high.

           Neighbor-perfect light repairs can be explicitly re-enabled for testing
           with g_stream_runtime_chunk_light_repair, but the default path must make
           generated terrain visible immediately like Java's chunk render update. */
        flat_publish_light_ready(lcx, lcz, 1, 0);
        g_flat_chunk_light_valid[lcz][lcx] = 0;
        if (g_stream_runtime_chunk_light_repair) stream_queue_chunk_light_validation(lcx, lcz);
    }

    /* Recompute one chunk's 16-bit occupancy mask once, then use O(1) tests.
       This replaces the old 3x3x16 section scan performed for every installed
       streamed chunk.  Only the new chunk gets invalidated; existing neighbor
       meshes stay drawable and are dirtied only on shared borders. */
    unsigned short mask = g_flat_chunk_section_non_empty_mask[lcz][lcx];
    g_flat_world_chunk_dirty[lcz][lcx] = 1;
    g_flat_world_chunk_valid[lcz][lcx] = 0;
    g_flat_renderer_sort_dirty = 1;
    for (int sy = 0; sy < FLAT_RENDER_SECTIONS_Y; sy++) {
        flat_mark_generated_section(lcx, lcz, sy);
        if (mask & (unsigned short)(1u << sy)) {
            stream_mark_neighbor_dirty_if_border_changed(lcx, lcz, lcx - 1, lcz, sy, 0);
            stream_mark_neighbor_dirty_if_border_changed(lcx, lcz, lcx + 1, lcz, sy, 1);
            stream_mark_neighbor_dirty_if_border_changed(lcx, lcz, lcx, lcz - 1, sy, 2);
            stream_mark_neighbor_dirty_if_border_changed(lcx, lcz, lcx, lcz + 1, sy, 3);
        }
    }
}


static int flat_block_blocks_snow(int id) {
    if (id == 0 || id == BLOCK_WATER || id == BLOCK_STILL_WATER ||
        id == BLOCK_LAVA || id == BLOCK_STILL_LAVA) return 0;
    if (id == BLOCK_SNOW_LAYER || id == BLOCK_ICE || id == BLOCK_GLASS) return 0;
    if (id == BLOCK_SAPLING || id == BLOCK_YELLOW_FLOWER || id == BLOCK_RED_ROSE ||
        id == BLOCK_BROWN_MUSHROOM || id == BLOCK_RED_MUSHROOM ||
        id == BLOCK_TORCH || id == BLOCK_FIRE || id == BLOCK_REDSTONE_WIRE ||
        id == BLOCK_REDSTONE_TORCH_OFF || id == BLOCK_REDSTONE_TORCH_ON ||
        id == BLOCK_REEDS || id == BLOCK_LADDER || id == BLOCK_RAILS ||
        id == BLOCK_SIGN_POST || id == BLOCK_WALL_SIGN || id == BLOCK_LEVER ||
        id == BLOCK_STONE_BUTTON || id == BLOCK_WOOD_DOOR || id == BLOCK_IRON_DOOR ||
        id == BLOCK_PORTAL) return 0;
    return 1;
}

static int flat_snow_layer_can_stay_at(int x, int y, int z) {
    if (!flat_in_bounds(x, y, z) || y <= FLAT_WORLD_Y_MIN) return 0;
    return snow_support_125(flat_get_block(x, y - 1, z));
}

#include "fluid_ticks.c"
static void fire_reset(void);
static void fire_schedule(int x, int y, int z);
static void flat_set_block_raw(int x, int y, int z, int id) {
    if (!flat_in_bounds(x, y, z)) return;
    int yi = flat_y_index(y), zi = flat_storage_z_index(z), xi = flat_storage_index(x);
    unsigned char *cell = &g_flat_blocks[yi][zi][xi];
    int old_id = *cell;
    /* Plain block writes clear both general metadata and liquid metadata.
       The fluid simulation uses flat_set_fluid() to update id + level together. */
    g_flat_levels[yi][zi][xi] = 0;
    if (*cell != id) {
        *cell = (unsigned char)id;
        g_flat_meta[yi][zi][xi] = 0;
        flat_update_section_after_block_change(x, y, z, id);
        flat_mark_sections_dirty_near_block(x, y, z);
        if (flat_persistent_edit_active() && id > 0) flat_note_visual_edit_block(x, y, z, id);
        if (flat_light_opacity_for_id(old_id) != flat_light_opacity_for_id(id) ||
            flat_block_light_value_for_id(old_id) != flat_block_light_value_for_id(id)) {
            flat_mark_light_dirty_for_change(x, y, z, old_id, id);
        }
#if defined(PEX_PLATFORM_PSP) && defined(PEX_PSP_FAST_WORLD) && PEX_PSP_FAST_WORLD
        psp_fast_surface_mark_dirty(x, z);
        psp_fast_surface_note_edit_block(x, y, z);
#endif
        if (flat_persistent_edit_active()) {
            mark_flat_chunk_modified_at(x, z);
            g_save_dirty = 1;
        }
    }
    if (block_is_liquid(id)) fluid_check_for_harden(x, y, z);
}

static void wake_falling_blocks_around(int x, int y, int z);

static void drop_block_no_particles(int x, int y, int z, int drop_ok);

static void update_column_plant_neighbors(int x,int y,int z);

static void flat_set_fluid(int x, int y, int z, int id, int level) {
    if (!flat_in_bounds(x, y, z)) return;
    int yi = flat_y_index(y), zi = flat_storage_z_index(z), xi = flat_storage_index(x);
    unsigned char *cell = &g_flat_blocks[yi][zi][xi];
    int old_id = *cell;
    unsigned char *lvl = &g_flat_levels[yi][zi][xi];
    unsigned char want_level = (unsigned char)(level & 15);
    int level_changed = *lvl != want_level;
    if (*cell != (unsigned char)id || level_changed || g_flat_meta[yi][zi][xi] != want_level) {
        *cell = (unsigned char)id;
        *lvl = want_level;
        g_flat_meta[yi][zi][xi] = want_level;
        flat_update_section_after_block_change(x, y, z, id);
        flat_mark_sections_dirty_near_block(x, y, z);
        if (flat_light_opacity_for_id(old_id) != flat_light_opacity_for_id(id) ||
            flat_block_light_value_for_id(old_id) != flat_block_light_value_for_id(id)) {
            flat_mark_light_dirty_for_change(x, y, z, old_id, id);
        }
#if defined(PEX_PLATFORM_PSP) && defined(PEX_PSP_FAST_WORLD) && PEX_PSP_FAST_WORLD
        psp_fast_surface_mark_dirty(x, z);
        psp_fast_surface_note_edit_block(x, y, z);
#endif
        if (flat_persistent_edit_active()) {
            mark_flat_chunk_modified_at(x, z);
            g_save_dirty = 1;
        }
    }
    if (!g_mp_connected && (old_id != id || level_changed)) update_column_plant_neighbors(x,y,z);
    if (!g_mp_connected && (want_level || !block_is_water(id)) &&
        flat_get_block(x,y+1,z) == BLOCK_LILY_PAD)
        drop_block_no_particles(x,y+1,z,1);
    fluid_schedule(x,y,z,id);
    fluid_check_for_harden(x, y, z);
    wake_falling_blocks_around(x, y, z);
}

static void flat_place_fluid_source(int x, int y, int z, int id) {
    flat_set_fluid(x, y, z, id, 0);
    wake_neighbor_liquids(x, y, z);
}

static int block_is_rail_id(int id);

static int redstone_receives_power(int,int,int,int);
/* Shape bits describe the track axis, independently of the power flag. */
static void rail_refresh_shape(int x, int y, int z) {
    int id = flat_get_block(x,y,z);
    if (!block_is_rail_id(id)) return;
    static const int dx[] = {0,0,-1,1}, dz[] = {-1,1,0,0};
    int links = 0, up = 0;
    for (int i = 0; i < 4; ++i) {
        int nx = x + dx[i], nz = z + dz[i];
        if (block_is_rail_id(flat_get_block(nx,y+1,nz))) up |= 1 << i;
        if ((up & (1 << i)) || block_is_rail_id(flat_get_block(nx,y,nz)) ||
            block_is_rail_id(flat_get_block(nx,y-1,nz))) links |= 1 << i;
    }
    int old = flat_get_meta(x,y,z);
    int shape = (links & 12) ? 1 : 0;
    if (id == BLOCK_RAILS) {
        if (links == 10) shape = 6;
        if (links == 6) shape = 7;
        if (links == 5) shape = 8;
        if (links == 9) shape = 9;
        /* Three-way switches prefer south and east when unpowered.
           A four-way crossing keeps the bend selected at placement. */
        if (links==7 || links==11 || links==13 || links==14) {
            int powered=redstone_receives_power(x,y,z,1);
            if (links==7) shape=powered?8:7;
            if (links==11) shape=powered?9:6;
            if (links==13) shape=powered?8:9;
            if (links==14) shape=powered?7:6;
        } else if (links==15) shape=(old>=6 && old<=9) ? old : 6;
    }
    if (shape == 0 && (up & 3)) shape = (up & 2) ? 5 : 4;
    if (shape == 1 && (up & 12)) shape = (up & 4) ? 3 : 2;
    flat_set_meta_raw(x,y,z,shape | (id == BLOCK_RAILS ? 0 : old & 8));
}

static int note_index(int x, int y, int z) {
    for (int i = 0; i < g_note_count; ++i) {
        PexNote *n = &g_notes[i];
        if (n->x == x && n->y == y && n->z == z && n->dimension == g_current_dimension) return i;
    }
    return -1;
}

static const char *note_instrument(int id) {
    /* Material groups in the original numeric block registry. */
    switch (id) {
    case 1: case 4: case 7: case 14: case 15: case 16: case 21: case 22: case 23:
    case 24: case 43: case 44: case 45: case 48: case 49: case 52: case 56: case 61:
    case 62: case 67: case 70: case 73: case 74: case 87: case 98: case 108: case 109:
    case 112: case 113: case 114: case 116: case 121: return "note.bd";
    case 12: case 13: case 88: return "note.snare";
    case 20: case 89: case 102: case 120: return "note.hat";
    case 5: case 17: case 25: case 47: case 53: case 54: case 58: case 63: case 64:
    case 68: case 72: case 84: case 85: case 95: case 96: case 99: case 100:
    case 107: return "note.bassattack";
    default: return "note.harp";
    }
}

static void play_note_block(int x, int y, int z, int tune) {
    int i = note_index(x,y,z);
    int pitch = i < 0 ? 0 : g_notes[i].pitch;
    if (tune) {
        g_save_dirty = 1;
        pitch = (pitch + 1) % 25;
        if (i >= 0 && !pitch) g_notes[i] = g_notes[--g_note_count];
        else if (i >= 0) g_notes[i].pitch = pitch;
        else if (g_note_count < PEX_MAX_NOTES) {
            PexNote n = {x,y,z,g_current_dimension,pitch};
            g_notes[g_note_count++] = n;
        } else return;
    }
    if (flat_get_block(x,y+1,z) != 0) return;
    pex_sound_play_at(note_instrument(flat_get_block(x,y-1,z)), x+0.5f,y+0.5f,z+0.5f,
                      3.0f, powf(2.0f, (pitch-12)/12.0f));
}

static void update_rail_and_plant_support(int x, int y, int z, int id);

static const int piston_dx[]={0,0,0,0,-1,1}, piston_dy[]={-1,1,0,0,0,0}, piston_dz[]={0,0,-1,1,0,0};
static int piston_base(int id) { return id==BLOCK_PISTON || id==BLOCK_STICKY_PISTON; }

static void flat_set_block(int x, int y, int z, int id) {
    if (!flat_in_bounds(x, y, z)) return;

    if (g_note_count && id != BLOCK_NOTE_BLOCK && flat_get_block(x,y,z) == BLOCK_NOTE_BLOCK) {
        int i = note_index(x,y,z);
        if (i >= 0) g_notes[i] = g_notes[--g_note_count];
    }
    int previous = flat_get_block(x,y,z);
    if (!g_mp_connected && previous!=id && piston_base(previous)) {
        int m=flat_get_meta(x,y,z), d=m&7;
        if ((m&8) && d<6) {
            int a=x+piston_dx[d], b=y+piston_dy[d], c=z+piston_dz[d];
            int front=flat_get_block(a,b,c);
            PistonMotion *moving=front==BLOCK_PISTON_MOVING ? piston_at(a,b,c) : NULL;
            if ((front==BLOCK_PISTON_EXTENSION && (flat_get_meta(a,b,c)&7)==d) ||
                (moving && moving->id==BLOCK_PISTON_EXTENSION && moving->dir==d))
                flat_set_block(a,b,c,0);
        }
    }
    if (previous==BLOCK_PISTON_MOVING && previous!=id) {
        PistonMotion *p=piston_at(x,y,z);
        if (p) *p=piston_moves[--piston_count];
    }
    int rail_edit = block_is_rail_id(id) || block_is_rail_id(previous);
    flat_set_block_raw(x, y, z, id);
    if (!g_mp_connected && previous != id) update_rail_and_plant_support(x,y,z,id);
    if (rail_edit && !g_mp_connected) {
        rail_refresh_shape(x,y,z);
        for (int h = y-1; h <= y+1; ++h) {
            rail_refresh_shape(x-1,h,z); rail_refresh_shape(x+1,h,z);
            rail_refresh_shape(x,h,z-1); rail_refresh_shape(x,h,z+1);
        }
    }


    /* Beta snow is a dependent layer.  If the supporting block is removed or
       replaced by something snow cannot sit on, neighbor update deletes the
       layer above.  This is not a player harvest, so no snowball is dropped. */
    if (y < FLAT_WORLD_Y_MAX && flat_get_block(x, y + 1, z) == BLOCK_SNOW_LAYER &&
        !flat_snow_layer_can_stay_at(x, y + 1, z)) {
        flat_set_block_raw(x, y + 1, z, 0);
    }

    wake_neighbor_liquids(x, y, z);
    wake_falling_blocks_around(x, y, z);
}




static int floor_div16(int v) {
    return v >= 0 ? v / 16 : -((15 - v) / 16);
}

static int stream_render_radius(void) {
    int chunks = g_opts.render_distance;
    if (chunks < 2) chunks = 2;
#if defined(PEX_PLATFORM_ANDROID) || defined(PEX_PLATFORM_ANDROID_TV)
    /* Keep one complete hidden-neighbor ring around the maximum visible area.
       The Android active window is 20 chunks wide, so seven visible chunks is
       the largest symmetric radius that still leaves safe edge storage. */
    int max_chunks = (FLAT_RENDER_CHUNKS / 2) - 3;
#else
    int max_chunks = (FLAT_RENDER_CHUNKS / 2) - 2;
#endif
    if (max_chunks < 2) max_chunks = 2;
    if (chunks > max_chunks) chunks = max_chunks;
    return chunks;
}

static int stream_load_radius(void) {
    /* Rendering can be tiny, but the engine still needs invisible neighboring
       chunks for 18x18 mesh snapshots, cross-chunk light propagation, collision
       queries and the world-loading handoff. Previously distance 2 requested and
       generated only a 5x5 island; Xiaomi devices exposed the resulting race/edge
       accesses while distance 7 happened to keep enough neighbors resident. */
    int chunks = stream_render_radius() + 1;
#if defined(PEX_PLATFORM_ANDROID) || defined(PEX_PLATFORM_ANDROID_TV)
    if (chunks < 4) chunks = 4;
#endif
    int max_chunks = (FLAT_RENDER_CHUNKS / 2) - 2;
    if (max_chunks < 2) max_chunks = 2;
    if (chunks > max_chunks) chunks = max_chunks;
    return chunks;
}

static int stream_window_margin_blocks(void) {
    int margin = stream_load_radius() * FLAT_RENDER_CHUNK + FLAT_RENDER_CHUNK;
    int max_margin = FLAT_WORLD_SIZE / 2 - FLAT_RENDER_CHUNK;
    if (max_margin < FLAT_RENDER_CHUNK * 3) max_margin = FLAT_RENDER_CHUNK * 3;
    if (margin > max_margin) margin = max_margin;
    if (margin < FLAT_RENDER_CHUNK * 3) margin = FLAT_RENDER_CHUNK * 3;
    return margin;
}

/* Streaming terrain generation used to rebuild the full Beta TerrainProvider for
   every newly-exposed chunk.  That made walking into new chunks hammer the CPU.
   Keep one provider per seed and reuse its octave/noise buffers instead. */
static TerrainProvider g_beta_stream_tp;
static int g_beta_stream_tp_valid = 0;
static long long g_beta_stream_tp_seed = 0;

static TerrainProvider *beta_stream_provider(void) {
    if (!g_beta_stream_tp_valid || g_beta_stream_tp_seed != g_world_seed || g_beta_stream_tp.javaTerrain != g_java_terrain) {
        if (g_beta_stream_tp_valid) terrain_provider_free(&g_beta_stream_tp);
        terrain_provider_init(&g_beta_stream_tp, (int64_t)g_world_seed);
        g_beta_stream_tp_seed = g_world_seed;
        g_beta_stream_tp_valid = 1;
    }
    return &g_beta_stream_tp;
}

#if defined(PEX_PLATFORM_WII)
static int wii_copy_chunk_to_flat(int cx, int cz) {
    if (!stream_world_chunk_in_window(cx, cz, g_flat_world_origin_x, g_flat_world_origin_z)) return 0;
    int lcx = stream_local_chunk_x(cx);
    int lcz = stream_local_chunk_z(cz);
    if (!flat_local_chunk_valid(lcx, lcz)) return 0;
    wii_debug_logf("wii direct terrain begin wc=%d,%d local=%d,%d type=%d", cx, cz, lcx, lcz, g_world_type);

    for (int lx = 0; lx < FLAT_RENDER_CHUNK; ++lx) {
        int wx = cx * FLAT_RENDER_CHUNK + lx;
        if (wx < g_flat_world_origin_x || wx >= g_flat_world_origin_x + FLAT_WORLD_SIZE) continue;
        int fx = flat_storage_index(wx);
        for (int lz = 0; lz < FLAT_RENDER_CHUNK; ++lz) {
            int wz = cz * FLAT_RENDER_CHUNK + lz;
            if (wz < g_flat_world_origin_z || wz >= g_flat_world_origin_z + FLAT_WORLD_SIZE) continue;
            int fz = flat_storage_z_index(wz);
            int h = 3;
            if (g_world_type != 0) h = psp_safe_height_at(wx, wz, g_world_seed);
            if (h < 3) h = 3;
            if (h > FLAT_WORLD_Y_MAX - 2) h = FLAT_WORLD_Y_MAX - 2;

            for (int y = FLAT_WORLD_Y_MIN; y <= FLAT_WORLD_Y_MAX; ++y) {
                int id = 0;
                if (y == FLAT_WORLD_Y_MIN) id = BLOCK_BEDROCK;
                else if (g_world_type != 0) {
                    if (y < h - 4) {
                        unsigned int oh = psp_safe_terrain_hash(wx, wz, y * 31 + 7, g_world_seed);
                        if (y < 18 && (oh % 900u) < 4u) id = BLOCK_DIAMOND_ORE;
                        else if (y < 32 && (oh % 360u) < 4u) id = BLOCK_GOLD_ORE;
                        else if (y < 45 && (oh % 180u) < 5u) id = BLOCK_IRON_ORE;
                        else if (y < 58 && (oh % 115u) < 6u) id = BLOCK_COAL_ORE;
                        else id = BLOCK_STONE;
                    } else if (y < h) id = BLOCK_DIRT;
                    else if (y == h) id = BLOCK_GRASS;
                    else if (y <= 30 && h < 30) id = (y == 30) ? BLOCK_STILL_WATER : BLOCK_WATER;
                } else {
                    if (y == 1 || y == 2) id = BLOCK_DIRT;
                    else if (y == 3) id = BLOCK_GRASS;
                }
                int yi = flat_y_index(y);
                g_flat_blocks[yi][fz][fx] = (unsigned char)id;
                g_flat_meta[yi][fz][fx] = 0;
                g_flat_levels[yi][fz][fx] = block_is_liquid(id) ? 0 : 0;
            }

            int light = 15;
            for (int y = FLAT_WORLD_Y_MAX; y >= FLAT_WORLD_Y_MIN; --y) {
                int yi = flat_y_index(y);
                int id = g_flat_blocks[yi][fz][fx];
                light = flat_sky_light_after_block(light, id);
                g_flat_sky_light[yi][fz][fx] = (unsigned char)(light & 15);
                g_flat_block_light[yi][fz][fx] = (unsigned char)(flat_block_light_value_for_id(id) & 15);
            }
        }
    }

    flat_refresh_chunk_occupancy(lcx, lcz);
    for (int sy = 0; sy < FLAT_RENDER_SECTIONS_Y; ++sy) flat_mark_section_dirty(lcx, lcz, sy);
    g_flat_world_chunk_dirty[lcz][lcx] = 1;
    g_flat_world_chunk_valid[lcz][lcx] = 1;
    wii_debug_logf("wii direct terrain end wc=%d,%d", cx, cz);
    return 1;
}
#endif

static int beta_preview_copy_chunk_to_flat(int cx, int cz) {
#if defined(PEX_PLATFORM_WII)
    return wii_copy_chunk_to_flat(cx, cz);
#endif
    unsigned char *buf = (unsigned char*)malloc(FLAT_CHUNK_BLOCK_COUNT);
    unsigned char *meta = (unsigned char*)calloc(FLAT_CHUNK_BLOCK_COUNT, 1);
    if (!buf || !meta) { free(buf); free(meta); return 0; }
    TerrainProvider *reuse = (g_world_type != 0) ? beta_stream_provider() : NULL;
    flat_generate_chunk_base_with_meta(cx, cz, buf, meta, g_world_type, g_world_seed, reuse, g_current_dimension);
    flat_copy_chunk_buffers(cx, cz, buf, meta);
    /* Overlay only gameplay edits.  Unchanged chunks live only as seed + coords. */
    flat_load_chunk_delta_for_dir(g_loaded_world_dir, cx, cz, buf, meta);
    flat_copy_chunk_buffers(cx, cz, buf, meta);
    free(buf);
    free(meta);
    return 1;
}


static void beta_preview_generate_world(void) {
    FLAT_CLEAR_ARRAY(g_flat_blocks);
    FLAT_CLEAR_ARRAY(g_flat_meta);
    FLAT_CLEAR_ARRAY(g_flat_levels);
    memset(g_flat_retained_section,0,sizeof(g_flat_retained_section));
    memset(g_flat_chunk_section_non_empty_mask, 0, sizeof(g_flat_chunk_section_non_empty_mask));

    int min_cx = floor_div16(g_flat_world_origin_x);
    int max_cx = floor_div16(g_flat_world_origin_x + FLAT_WORLD_SIZE - 1);
    int min_cz = floor_div16(g_flat_world_origin_z);
    int max_cz = floor_div16(g_flat_world_origin_z + FLAT_WORLD_SIZE - 1);

#if defined(PEX_PLATFORM_WII) || (defined(PEX_PSP_1000_TARGET) && PEX_PSP_1000_TARGET && !(defined(PEX_PSP_REAL_BETA_GEN) && PEX_PSP_REAL_BETA_GEN))
    /* Wii/PSP safety: never allocate the full active-window Beta canvas.
       Generate one chunk at a time using the PSP-safe chunk-local generator. */
    for (int cz = min_cz; cz <= max_cz; cz++) {
        for (int cx = min_cx; cx <= max_cx; cx++) {
            beta_preview_copy_chunk_to_flat(cx, cz);
        }
    }
    return;
#endif

    /* Fast startup path: build one shared Beta canvas for the whole active
       in-memory window plus a 1-chunk population border.  The earlier per-chunk
       path recreated the terrain provider and a 3x3 canvas for every visible
       chunk, which is why opening a world paused for seconds.
       Keep TerrainProvider on the heap; it is far too large for PSP stacks. */
    TerrainProvider *tp = (TerrainProvider*)calloc(1, sizeof(*tp));
    if (!tp) {
        for (int cz = min_cz; cz <= max_cz; cz++) {
            for (int cx = min_cx; cx <= max_cx; cx++) {
                beta_preview_copy_chunk_to_flat(cx, cz);
            }
        }
        return;
    }
    terrain_provider_init(tp, (int64_t)g_world_seed);

    GenCanvas cv;
    cv.minCx = min_cx - 1;
    cv.minCz = min_cz - 1;
    int chunks_x = (max_cx - min_cx + 1) + 2;
    int chunks_z = (max_cz - min_cz + 1) + 2;
    cv.chunks = chunks_x; /* active window is square, so one dimension field is enough here */
    cv.blocks = NULL;
    cv.meta = NULL;

    if (chunks_x == chunks_z) {
        cv.blocks = (unsigned char*)calloc((size_t)cv.chunks * (size_t)cv.chunks * 32768u, 1);
        cv.meta = cv.blocks ? (unsigned char*)calloc((size_t)cv.chunks * (size_t)cv.chunks * 32768u, 1) : NULL;
    }

    if (cv.blocks) {
        for (int cz = cv.minCz; cz < cv.minCz + cv.chunks; cz++) {
            for (int cx = cv.minCx; cx < cv.minCx + cv.chunks; cx++) {
                generate_canvas_chunk(tp, &cv, cx, cz);
            }
        }

        worldgen_place_batch_structures(tp, &cv);
        for (int cz = min_cz - 1; cz <= max_cz; cz++) {
            for (int cx = min_cx - 1; cx <= max_cx; cx++) {
                qm_populate_canvas(tp, &cv, cx, cz);
            }
        }

        static unsigned char beta_blocks[32768];
        static unsigned char beta_data[16384];
        for (int cz = min_cz; cz <= max_cz; cz++) {
            for (int cx = min_cx; cx <= max_cx; cx++) {
                memset(beta_blocks, 0, sizeof(beta_blocks));
                memset(beta_data, 0, sizeof(beta_data));
                extract_canvas_chunk(&cv, cx, cz, beta_blocks, beta_data);
                for (int lx = 0; lx < 16; lx++) {
                    int wx = cx * 16 + lx;
                    if (wx < g_flat_world_origin_x || wx >= g_flat_world_origin_x + FLAT_WORLD_SIZE) continue;
                    int fx = flat_storage_index(wx);
                    for (int lz = 0; lz < 16; lz++) {
                        int wz = cz * 16 + lz;
                        if (wz < g_flat_world_origin_z || wz >= g_flat_world_origin_z + FLAT_WORLD_SIZE) continue;
                        int fz = flat_storage_z_index(wz);
                        for (int y = FLAT_WORLD_Y_MIN; y <= FLAT_WORLD_Y_MAX; y++) {
                            int id = (y < 128) ? get_block_local(beta_blocks, lx, y, lz) : 0;
                            g_flat_blocks[flat_y_index(y)][fz][fx] = (unsigned char)id;
                            if (y < 128) {
                                int idx = chunk_index(lx, y, lz);
                                unsigned char packed = beta_data[idx >> 1];
                                g_flat_meta[flat_y_index(y)][fz][fx] = (unsigned char)((idx & 1) ? ((packed >> 4) & 15) : (packed & 15));
                                g_flat_levels[flat_y_index(y)][fz][fx] = block_is_liquid(id) ? (g_flat_meta[flat_y_index(y)][fz][fx] & 15) : 0;
                            }
                        }
                        if (g_flat_blocks[flat_y_index(0)][fz][fx] == 0) g_flat_blocks[flat_y_index(0)][fz][fx] = BLOCK_BEDROCK;
                    }
                }
                flat_load_chunk_delta(cx, cz);
                int lcx = stream_local_chunk_x(cx);
                int lcz = stream_local_chunk_z(cz);
                if (flat_local_chunk_valid(lcx, lcz)) flat_refresh_chunk_occupancy(lcx, lcz);
            }
        }
        free(cv.blocks);
        free(cv.meta);
    } else {
        /* Low-memory fallback keeps the old safe path. */
        for (int cz = min_cz; cz <= max_cz; cz++) {
            for (int cx = min_cx; cx <= max_cx; cx++) {
                beta_preview_copy_chunk_to_flat(cx, cz);
            }
        }
    }

    terrain_provider_free(tp);
    free(tp);
}


static unsigned int normal_world_hash(int x, int z, int salt) {
    unsigned int h = (unsigned int)(x * 374761393u + z * 668265263u + salt * 1442695041u + (unsigned int)g_world_seed);
    h = (h ^ (h >> 13)) * 1274126177u;
    return h ^ (h >> 16);
}

static float normal_value_noise(int x, int z, int scale, int salt) {
    int gx = (x >= 0) ? x / scale : (x - scale + 1) / scale;
    int gz = (z >= 0) ? z / scale : (z - scale + 1) / scale;
    unsigned int h = normal_world_hash(gx, gz, salt);
    return ((float)(h & 65535) / 65535.0f) * 2.0f - 1.0f;
}

static int normal_ore_at(int x, int y, int z) {
    if (y < 5) return 0;
    unsigned int h = normal_world_hash(x, z, y * 31 + 7);
    if (y < 18 && (h % 900) < 4) return BLOCK_DIAMOND_ORE;
    if (y < 28 && (h % 420) < 5) return BLOCK_REDSTONE_ORE;
    if (y < 32 && (h % 360) < 4) return BLOCK_GOLD_ORE;
    if (y < 45 && (h % 180) < 5) return BLOCK_IRON_ORE;
    if (y < 58 && (h % 115) < 6) return BLOCK_COAL_ORE;
    return 0;
}

static int normal_world_height_at(int x, int z) {
    /* Local b1.0-style preview: layered value noise, sea level 32, dirt/grass skin.
       Save folder still gets chunks from the existing Beta generator code. */
    float n1 = normal_value_noise(x, z, 18, 1) * 10.0f;
    float n2 = normal_value_noise(x, z, 7, 2) * 4.0f;
    float n3 = normal_value_noise(x, z, 37, 3) * 14.0f;
    int h = 32 + (int)(n1 + n2 + n3);
    if (h < 8) h = 8;
    if (h > 58) h = 58;
    return h;
}

static void flat_center_origin_near(float px, float pz) {
    int pcx = floor_div16((int)floorf(px));
    int pcz = floor_div16((int)floorf(pz));
    int base_cx = pcx - (FLAT_RENDER_CHUNKS / 2);
    int base_cz = pcz - (FLAT_RENDER_CHUNKS / 2);
    g_flat_world_origin_x = base_cx * FLAT_RENDER_CHUNK;
    g_flat_world_origin_z = base_cz * FLAT_RENDER_CHUNK;
    g_stream_last_center_chunk_x = 999999;
    g_stream_last_center_chunk_z = 999999;
}

static void flat_prepare_initial_generation(void) {
    FLAT_CLEAR_ARRAY(g_flat_blocks);
    FLAT_CLEAR_ARRAY(g_flat_meta);
    FLAT_CLEAR_ARRAY(g_flat_levels);
    FLAT_CLEAR_ARRAY(g_flat_sky_light);
    FLAT_CLEAR_ARRAY(g_flat_block_light);
    g_flat_light_dirty = 0;
    memset(g_flat_world_chunk_modified, 0, sizeof(g_flat_world_chunk_modified));
    memset(g_flat_world_chunk_generated, 0, sizeof(g_flat_world_chunk_generated));
    memset(g_flat_chunk_light_ready, 0, sizeof(g_flat_chunk_light_ready));
    memset(g_flat_chunk_light_valid, 0, sizeof(g_flat_chunk_light_valid));
    memset(g_flat_chunk_light_repair_state, 0, sizeof(g_flat_chunk_light_repair_state));
    memset(g_flat_chunk_light_version, 0, sizeof(g_flat_chunk_light_version));
    memset(g_flat_chunk_initial_preload, 0, sizeof(g_flat_chunk_initial_preload));
    memset(g_flat_section_mesh_light_version, 0, sizeof(g_flat_section_mesh_light_version));
    memset(g_flat_section_building_mesh_version, 0, sizeof(g_flat_section_building_mesh_version));
    memset(g_flat_section_building_light_version, 0, sizeof(g_flat_section_building_light_version));
    memset(g_flat_retained_section,0,sizeof(g_flat_retained_section));
    memset(g_flat_chunk_section_non_empty_mask, 0, sizeof(g_flat_chunk_section_non_empty_mask));
    stream_generation_queue_clear();
    for (int cz = 0; cz < FLAT_RENDER_CHUNKS; cz++) {
        for (int cx = 0; cx < FLAT_RENDER_CHUNKS; cx++) {
            g_flat_world_chunk_dirty[cz][cx] = 1;
            g_flat_world_chunk_valid[cz][cx] = 0;
            g_flat_world_chunk_has_liquid[cz][cx] = 0;
            for (int sy = 0; sy < FLAT_RENDER_SECTIONS_Y; sy++) {
                g_flat_section_dirty[sy][cz][cx] = 0;
                g_flat_section_mesh_version[sy][cz][cx] = 1;
                g_flat_section_mesh_building[sy][cz][cx] = 0;
                g_flat_section_valid[sy][cz][cx] = 1;
                g_flat_section_skip_pass[sy][cz][cx][0] = 1;
                g_flat_section_skip_pass[sy][cz][cx][1] = 1;
            }
        }
    }
    g_flat_world_geometry_dirty = 0;
    g_flat_section_geometry_dirty = 0;
}

static int stream_initial_load_radius(void) {
#if defined(PEX_PLATFORM_WII)
    return 1;
#elif defined(PEX_PSP_1000_TARGET) && PEX_PSP_1000_TARGET
    return 2;
#elif defined(PEX_PLATFORM_PSP)
    return 3;
#elif defined(PEX_PLATFORM_ANDROID) || defined(PEX_PLATFORM_ANDROID_TV)
    int r = stream_load_radius();
    if (r > 4) r = 4;
    return r;
#else
    /* Desktop root-cause fix: the old loader used a hard-coded target of 50
       chunks, and the complete-ring queue logic actually stopped at 49 (rings
       0..3).  Immediately after entering gameplay, update_infinite_world_streaming
       then queued the *real* render-distance area, which is why Loggy showed
       installed=49 followed by gen_queue totals like 132/312, dozens of async
       results, and long "world is still catching up" delays.

       Preload the same radius that gameplay will render, so the loading screen
       pays that cost before control is handed to the player instead of pushing a
       second hidden terrain build into chat/pause/ingame. */
    return stream_render_radius();
#endif
}

static volatile int g_stream_initial_light_settle_requested = 0;
static volatile int g_stream_initial_light_settle_running = 0;
static volatile int g_stream_initial_light_settle_done = 0;
static volatile int g_stream_initial_light_settle_progress = 0;
/* Loading-screen terrain generation may run as one Beta canvas batch on the
   stream service thread.  Keep it visible to worldgen_tick/stream_generation_active
   so the progress screen does not advance to lighting while the batch is still
   extracting/publishing chunks. */
static volatile int g_stream_initial_batch_running = 0;
static volatile int g_stream_initial_batch_done_units = 0;
static volatile int g_stream_initial_batch_total_units = 0;

typedef struct StreamInitialBetaBatchState {
    int active;
    int phase;
    int min_cx, min_cz, max_cx, max_cz;
    int chunks_x, chunks_z, canvas_chunks;
    int gen_index;
    int populate_index;
    int extract_index;
    TerrainProvider *tp;
    unsigned char *buf;
    unsigned char *meta;
    unsigned char *sky;
    unsigned char *blocklight;
    GenCanvas cv;
} StreamInitialBetaBatchState;

static StreamInitialBetaBatchState g_stream_initial_beta_batch;

static void stream_initial_beta_batch_free(void) {
    StreamInitialBetaBatchState *s = &g_stream_initial_beta_batch;
    if (s->tp) {
        terrain_provider_free(s->tp);
        free(s->tp);
    }
    free(s->cv.blocks);
    free(s->cv.meta);
    free(s->buf);
    free(s->meta);
    free(s->sky);
    free(s->blocklight);
    memset(s, 0, sizeof(*s));
    g_stream_initial_batch_running = 0;
}

static void stream_reset_initial_batch(void) {
    stream_initial_beta_batch_free();
    g_stream_initial_batch_done_units = 0;
    g_stream_initial_batch_total_units = 0;
}

static void queue_initial_terrain(void) {
    int base_cx = floor_div16(g_flat_world_origin_x);
    int base_cz = floor_div16(g_flat_world_origin_z);
    int player_wcx = floor_div16((int)floorf(g_player_x));
    int player_wcz = floor_div16((int)floorf(g_player_z));
    int pcx = player_wcx - base_cx;
    int pcz = player_wcz - base_cz;
    if (pcx < 0) pcx = 0;
    if (pcz < 0) pcz = 0;
    if (pcx >= FLAT_RENDER_CHUNKS) pcx = FLAT_RENDER_CHUNKS - 1;
    if (pcz >= FLAT_RENDER_CHUNKS) pcz = FLAT_RENDER_CHUNKS - 1;

    /* Local respawn requests 128 blocks in each direction, independent of
       view distance. Smaller terrain windows must still fit a complete square. */
    if (g_dimension_loading == TRAVEL_RESPAWN) {
        int radius = 128 / FLAT_RENDER_CHUNK;
        if (radius >= FLAT_RENDER_CHUNKS / 2) radius = FLAT_RENDER_CHUNKS / 2 - 1;
        for (int dx = -radius; dx <= radius; ++dx)
            for (int dz = -radius; dz <= radius; ++dz)
                stream_queue_add_chunk(player_wcx + dx, player_wcz + dz);
        return;
    }

    int target_radius = stream_initial_load_radius();
    /* Keep the complete 128-block portal search area available even on Tiny. */
    if ((g_dimension_loading == TRAVEL_NETHER || g_dimension_loading == TRAVEL_HOME) && target_radius < 9)
        target_radius = 9;
    if (target_radius < 0) target_radius = 0;
    if (target_radius > (FLAT_RENDER_CHUNKS / 2) - 1) target_radius = (FLAT_RENDER_CHUNKS / 2) - 1;
    for (int ring = 0; ring <= target_radius; ring++) {
        /* Release 1.2.5 preloads a square/ring around spawn.  Do not seed the
           loading-screen queue with the in-game directional corridor: that can
           create holes inside the preload bounds, and those holes make the final
           skylight settle treat missing chunks as air.  Keep only complete rings
           so the first visible world is a stable, contiguous spawn island. */
        for (int dz = -ring; dz <= ring; dz++) {
            for (int dx = -ring; dx <= ring; dx++) {
                if (ring != 0 && abs(dx) != ring && abs(dz) != ring) continue;
                int lcx = pcx + dx;
                int lcz = pcz + dz;
                if (lcx < 0 || lcx >= FLAT_RENDER_CHUNKS || lcz < 0 || lcz >= FLAT_RENDER_CHUNKS) continue;
                stream_queue_add_chunk(base_cx + lcx, base_cz + lcz);
            }
        }
    }
}

static void flat_begin_initial_generation(void) {
    stream_generation_queue_clear();
    g_stream_generation_keep_completed = 1;
    g_stream_initial_light_settle_requested = 0;
    g_stream_initial_light_settle_running = 0;
    g_stream_initial_light_settle_done = 0;
    g_stream_initial_light_settle_progress = 0;
    stream_reset_initial_batch();

    queue_initial_terrain();

    /* Java 1.2.5 preloads chunks while repeatedly updating the loading screen.
       PexCraft keeps the same visible-progress behavior without moving terrain
       generation onto the main/render thread: the background stream service owns
       generation and commit while worldgen_tick only polls counters. */
    world_stream_service_ensure();
}

static void flat_continue_initial_generation(void) {
#if defined(PEX_PLATFORM_WASM)
    /* The browser has no stream worker. Advance one bounded cooperative slice
       from the 20 Hz loading-screen tick, then finish the lightweight settle. */
    if (stream_generation_active()) process_stream_generation_queue();
    else if (g_stream_initial_light_settle_requested && !g_stream_initial_light_settle_done)
        flat_run_initial_light_settle();
#else
    world_stream_service_ensure();
#endif
}

static int flat_initial_generation_active(void) {
    return stream_generation_active();
}

static int flat_initial_generation_total(void) {
    if (g_stream_generation_keep_completed && g_world_type != 0 && g_stream_initial_batch_total_units > 0) {
        return g_stream_initial_batch_total_units;
    }
    return g_stream_gen_queue_count;
}

static int flat_initial_generation_done(void) {
    if (g_stream_generation_keep_completed && g_world_type != 0 && g_stream_initial_batch_total_units > 0) {
        int done = g_stream_initial_batch_done_units;
        int total = g_stream_initial_batch_total_units;
        if (done < 0) done = 0;
        if (done > total) done = total;
        return done;
    }
    return g_stream_gen_queue_installed_count;
}

static void flat_begin_initial_light_settle(void) {
    if (g_stream_initial_light_settle_done || g_stream_initial_light_settle_running) return;
    g_stream_initial_light_settle_requested = 1;
}

static int flat_initial_light_settle_done(void) {
    return g_stream_initial_light_settle_done;
}

static int flat_initial_light_settle_progress(void) {
    int p = g_stream_initial_light_settle_progress;
    if (p < 0) p = 0;
    if (p > 100) p = 100;
    return p;
}

static void flat_finish_initial_generation(void) {
    g_stream_generation_keep_completed = 0;
    g_stream_initial_light_settle_requested = 0;
    g_stream_initial_light_settle_running = 0;
    g_stream_initial_light_settle_done = 0;
    g_stream_initial_light_settle_progress = 0;
    stream_reset_initial_batch();
    stream_generation_queue_clear();
    g_flat_world_geometry_dirty = 0;
    g_flat_section_geometry_dirty = 0;
}

static void flat_generate_origin_blocks(void) {
    FLAT_CLEAR_ARRAY(g_flat_blocks);
    FLAT_CLEAR_ARRAY(g_flat_meta);
    FLAT_CLEAR_ARRAY(g_flat_levels);
    FLAT_CLEAR_ARRAY(g_flat_sky_light);
    FLAT_CLEAR_ARRAY(g_flat_block_light);
    g_flat_light_dirty = 0;
    memset(g_flat_world_chunk_modified, 0, sizeof(g_flat_world_chunk_modified));
    memset(g_flat_world_chunk_generated, 0, sizeof(g_flat_world_chunk_generated));
    memset(g_flat_chunk_light_ready, 0, sizeof(g_flat_chunk_light_ready));
    memset(g_flat_chunk_light_valid, 0, sizeof(g_flat_chunk_light_valid));
    memset(g_flat_chunk_light_repair_state, 0, sizeof(g_flat_chunk_light_repair_state));
    memset(g_flat_chunk_light_version, 0, sizeof(g_flat_chunk_light_version));
    memset(g_flat_chunk_initial_preload, 0, sizeof(g_flat_chunk_initial_preload));
    memset(g_flat_section_mesh_light_version, 0, sizeof(g_flat_section_mesh_light_version));
    memset(g_flat_section_building_mesh_version, 0, sizeof(g_flat_section_building_mesh_version));
    memset(g_flat_section_building_light_version, 0, sizeof(g_flat_section_building_light_version));
    memset(g_flat_retained_section,0,sizeof(g_flat_retained_section));
    memset(g_flat_chunk_section_non_empty_mask, 0, sizeof(g_flat_chunk_section_non_empty_mask));
    stream_generation_queue_clear();

    if (g_world_type != 0 && g_current_dimension == PEX_DIM_OVERWORLD) {
        /* Exact same Beta 1.0 generator as before.  The difference is that the
           result is not saved unless gameplay edits the chunk.  Only use this
           Overworld batch path in the Overworld; Nether/End chunks must go
           through flat_generate_chunk_base_to_buffer(), which dispatches to the
           dimension generator. */
        beta_preview_generate_world();
        for (int lcz = 0; lcz < FLAT_RENDER_CHUNKS; lcz++)
            for (int lcx = 0; lcx < FLAT_RENDER_CHUNKS; lcx++) {
                stream_mark_chunk_generated(lcx, lcz);
            }
    } else {
        int min_cx = floor_div16(g_flat_world_origin_x);
        int max_cx = floor_div16(g_flat_world_origin_x + FLAT_WORLD_SIZE - 1);
        int min_cz = floor_div16(g_flat_world_origin_z);
        int max_cz = floor_div16(g_flat_world_origin_z + FLAT_WORLD_SIZE - 1);
        unsigned char *buf = (unsigned char*)malloc(FLAT_CHUNK_BLOCK_COUNT);
        if (buf) {
            for (int cz = min_cz; cz <= max_cz; cz++) {
                for (int cx = min_cx; cx <= max_cx; cx++) {
                    flat_generate_chunk_base_to_buffer(cx, cz, buf);
                    flat_copy_chunk_buffer(cx, cz, buf);
                    flat_load_chunk_delta(cx, cz);
                    int lcx = stream_local_chunk_x(cx);
                    int lcz = stream_local_chunk_z(cz);
                    if (lcx >= 0 && lcx < FLAT_RENDER_CHUNKS && lcz >= 0 && lcz < FLAT_RENDER_CHUNKS) {
                        stream_mark_chunk_generated(lcx, lcz);
                    }
                }
            }
            free(buf);
        }
    }

    flat_mark_all_chunks_dirty();
}

/* Debug/QA teleport helper: build only the destination neighborhood instead of
   calling flat_generate_origin_blocks().  The normal world-type-1 preload path is
   intentionally queue based; forcing that path from /traceplace left the window
   marked as generated before any real terrain/structures were copied in, so the
   command could land the player in an empty/flat-looking area with no village. */
static void flat_generate_traceplace_area(int center_wcx, int center_wcz, int radius_chunks) {
    if (radius_chunks < 2) radius_chunks = 2;
    if (radius_chunks > 6) radius_chunks = 6;

    FLAT_CLEAR_ARRAY(g_flat_blocks);
    FLAT_CLEAR_ARRAY(g_flat_meta);
    FLAT_CLEAR_ARRAY(g_flat_levels);
    FLAT_CLEAR_ARRAY(g_flat_sky_light);
    FLAT_CLEAR_ARRAY(g_flat_block_light);
    g_flat_light_dirty = 0;
    memset(g_flat_world_chunk_modified, 0, sizeof(g_flat_world_chunk_modified));
    memset(g_flat_world_chunk_generated, 0, sizeof(g_flat_world_chunk_generated));
    memset(g_flat_chunk_light_ready, 0, sizeof(g_flat_chunk_light_ready));
    memset(g_flat_chunk_light_valid, 0, sizeof(g_flat_chunk_light_valid));
    memset(g_flat_chunk_light_repair_state, 0, sizeof(g_flat_chunk_light_repair_state));
    memset(g_flat_chunk_light_version, 0, sizeof(g_flat_chunk_light_version));
    memset(g_flat_chunk_initial_preload, 0, sizeof(g_flat_chunk_initial_preload));
    memset(g_flat_section_mesh_light_version, 0, sizeof(g_flat_section_mesh_light_version));
    memset(g_flat_section_building_mesh_version, 0, sizeof(g_flat_section_building_mesh_version));
    memset(g_flat_section_building_light_version, 0, sizeof(g_flat_section_building_light_version));
    memset(g_flat_retained_section,0,sizeof(g_flat_retained_section));
    memset(g_flat_chunk_section_non_empty_mask, 0, sizeof(g_flat_chunk_section_non_empty_mask));
    stream_reset_initial_batch();
    stream_generation_queue_clear();

    int min_cx = center_wcx - radius_chunks;
    int max_cx = center_wcx + radius_chunks;
    int min_cz = center_wcz - radius_chunks;
    int max_cz = center_wcz + radius_chunks;
    int base_cx = floor_div16(g_flat_world_origin_x);
    int base_cz = floor_div16(g_flat_world_origin_z);
    int window_max_cx = base_cx + FLAT_RENDER_CHUNKS - 1;
    int window_max_cz = base_cz + FLAT_RENDER_CHUNKS - 1;
    if (min_cx < base_cx) min_cx = base_cx;
    if (min_cz < base_cz) min_cz = base_cz;
    if (max_cx > window_max_cx) max_cx = window_max_cx;
    if (max_cz > window_max_cz) max_cz = window_max_cz;

    unsigned char *buf = (unsigned char*)malloc(FLAT_CHUNK_BLOCK_COUNT);
    unsigned char *meta = (unsigned char*)calloc(FLAT_CHUNK_BLOCK_COUNT, 1);
    TerrainProvider *reuse = NULL;
#if !(defined(PEX_PLATFORM_PSP) || defined(PEX_PLATFORM_WII))
    reuse = (g_world_type != 0) ? beta_stream_provider() : NULL;
#endif
    if (buf && meta) {
        for (int cz = min_cz; cz <= max_cz; ++cz) {
            for (int cx = min_cx; cx <= max_cx; ++cx) {
                flat_generate_chunk_base_with_meta(cx, cz, buf, meta, g_world_type, g_world_seed, reuse, g_current_dimension);
                flat_load_chunk_delta_for_dir(g_loaded_world_dir, cx, cz, buf, meta);
                flat_copy_chunk_buffers(cx, cz, buf, meta);
                stream_mark_chunk_generated(stream_local_chunk_x(cx), stream_local_chunk_z(cz));
            }
        }
    }
    free(buf);
    free(meta);

    flat_mark_all_chunks_dirty();
    flat_lighting_worker_wake();
}

typedef struct { int x,y,z,tick; } TorchChange;
static TorchChange torch_changes[MAX_CIRCUIT_TICKS];
static int torch_change_count;

static void flat_world_reset_blocks(void) {
    flat_center_origin_near(g_player_x, g_player_z);
    g_stream_gen_queue_count = 0;
    g_stream_gen_queue_index = 0;

    flat_generate_origin_blocks();

    FLAT_CLEAR_ARRAY(g_flat_levels);
    memset(g_drops, 0, sizeof(g_drops));
    g_pending_drop_count = 0;
    g_view_drop=g_prev_view_drop=0;
    g_ridden_boat = NULL;
    memset(g_vehicles, 0, sizeof(g_vehicles));
    g_note_count = 0;
    memset(g_jukebox_tiles, 0, sizeof(g_jukebox_tiles));
    memset(g_player_potion_effects, 0, sizeof(g_player_potion_effects));
    memset(g_map_data, 0, sizeof(g_map_data));
    g_next_map_id = 0;
    memset(g_projectiles, 0, sizeof(g_projectiles));
    memset(g_xp_orbs, 0, sizeof(g_xp_orbs));
    g_circuit_count=piston_count=0;
    torch_change_count=0;
    fluid_reset();
    fire_reset();
    gravity_count=0;
    memset(g_falling_blocks, 0, sizeof(g_falling_blocks));
    memset(g_button_timers, 0, sizeof(g_button_timers));
    memset(g_pressure_plate_timers, 0, sizeof(g_pressure_plate_timers));
    memset(g_dig_particles, 0, sizeof(g_dig_particles));
    g_next_dig_particle = 0;
}

/* Tear down the in-memory ownership of the current world without generating a
   replacement world.  Save-and-quit calls this only after every simulation,
   streaming, lighting, and mesh worker has been joined, so these arrays cannot
   be repopulated behind the title screen.  The large ring buffers are static;
   clearing their validity/ownership maps makes their old bytes unreachable and
   lets the next world overwrite them normally. */
static void flat_world_unload_state(void) {
    stream_reset_initial_batch();
    stream_generation_queue_clear();
    g_stream_initial_light_settle_requested = 0;
    g_stream_initial_light_settle_running = 0;
    g_stream_initial_light_settle_done = 0;
    g_stream_initial_light_settle_progress = 0;
    g_stream_remap_in_progress = 0;
    g_flat_light_dirty = 0;
    g_flat_light_commit_in_progress = 0;
    g_flat_persistent_edit_depth = 0;

    memset(g_flat_world_chunk_generated, 0, sizeof(g_flat_world_chunk_generated));
    memset(g_flat_world_chunk_modified, 0, sizeof(g_flat_world_chunk_modified));
    memset(g_flat_world_chunk_valid, 0, sizeof(g_flat_world_chunk_valid));
    memset(g_flat_world_chunk_dirty, 0, sizeof(g_flat_world_chunk_dirty));
    memset(g_flat_world_chunk_has_liquid, 0, sizeof(g_flat_world_chunk_has_liquid));
    memset(g_flat_chunk_world_cx, 0, sizeof(g_flat_chunk_world_cx));
    memset(g_flat_chunk_world_cz, 0, sizeof(g_flat_chunk_world_cz));
    memset(g_flat_chunk_light_ready, 0, sizeof(g_flat_chunk_light_ready));
    memset(g_flat_chunk_light_valid, 0, sizeof(g_flat_chunk_light_valid));
    memset(g_flat_chunk_light_repair_state, 0, sizeof(g_flat_chunk_light_repair_state));
    memset(g_flat_chunk_light_version, 0, sizeof(g_flat_chunk_light_version));
    memset(g_flat_chunk_initial_preload, 0, sizeof(g_flat_chunk_initial_preload));
    memset(g_flat_chunk_environment_light_due, 0, sizeof(g_flat_chunk_environment_light_due));
    memset(g_flat_retained_section,0,sizeof(g_flat_retained_section));
    memset(g_flat_chunk_section_non_empty_mask, 0, sizeof(g_flat_chunk_section_non_empty_mask));
    memset(g_flat_section_dirty, 0, sizeof(g_flat_section_dirty));
    memset(g_flat_section_valid, 0, sizeof(g_flat_section_valid));
    memset(g_flat_section_mesh_building, 0, sizeof(g_flat_section_mesh_building));
    memset(g_flat_section_building_mesh_version, 0, sizeof(g_flat_section_building_mesh_version));
    memset(g_flat_section_building_light_version, 0, sizeof(g_flat_section_building_light_version));
    memset(g_flat_section_mesh_light_version, 0, sizeof(g_flat_section_mesh_light_version));
    memset(g_flat_section_skip_pass, 0, sizeof(g_flat_section_skip_pass));

    FLAT_CLEAR_ARRAY(g_flat_levels);
    memset(g_drops, 0, sizeof(g_drops));
    g_pending_drop_count = 0;
    g_view_drop=g_prev_view_drop=0;
    g_ridden_boat = NULL;
    memset(g_vehicles, 0, sizeof(g_vehicles));
    g_note_count = 0;
    memset(g_jukebox_tiles, 0, sizeof(g_jukebox_tiles));
    memset(g_player_potion_effects, 0, sizeof(g_player_potion_effects));
    memset(g_map_data, 0, sizeof(g_map_data));
    g_next_map_id = 0;
    memset(g_projectiles, 0, sizeof(g_projectiles));
    memset(g_xp_orbs, 0, sizeof(g_xp_orbs));
    g_circuit_count=piston_count=0;
    torch_change_count=0;
    fluid_reset();
    fire_reset();
    gravity_count=0;
    memset(g_falling_blocks, 0, sizeof(g_falling_blocks));
    memset(g_button_timers, 0, sizeof(g_button_timers));
    memset(g_pressure_plate_timers, 0, sizeof(g_pressure_plate_timers));
    memset(g_dig_particles, 0, sizeof(g_dig_particles));
    g_next_dig_particle = 0;
    chest_clear_all_tiles();
    furnace_clear_all_tiles();

    g_flat_world_geometry_dirty = 0;
    g_flat_section_geometry_dirty = 0;
    g_flat_renderer_sort_dirty = 1;
}


static int block_is_liquid(int id) {
    return id == BLOCK_WATER || id == BLOCK_STILL_WATER ||
           id == BLOCK_LAVA || id == BLOCK_STILL_LAVA;
}

static int block_is_water(int id) {
    return id == BLOCK_WATER || id == BLOCK_STILL_WATER;
}

static int block_is_lava(int id) {
    return id == BLOCK_LAVA || id == BLOCK_STILL_LAVA;
}

static int block_is_source_liquid(int id) {
    return id == BLOCK_STILL_WATER || id == BLOCK_STILL_LAVA;
}

static int block_is_flowing_liquid(int id) {
    return id == BLOCK_WATER || id == BLOCK_LAVA;
}

static int fluid_flow_id(int is_water) {
    return is_water ? BLOCK_WATER : BLOCK_LAVA;
}

static int fluid_still_id(int is_water) {
    return is_water ? BLOCK_STILL_WATER : BLOCK_STILL_LAVA;
}

static int block_material_blocks_liquid(int id) {
    if (id == 0 || block_is_liquid(id)) return 0;
    if (id == BLOCK_WOOD_DOOR || id == BLOCK_IRON_DOOR || id == BLOCK_SIGN_POST ||
        id == BLOCK_WALL_SIGN || id == BLOCK_LADDER || id == BLOCK_REEDS) return 1;
    if (id == BLOCK_SAPLING || id == BLOCK_YELLOW_FLOWER || id == BLOCK_RED_ROSE ||
        id == BLOCK_BROWN_MUSHROOM || id == BLOCK_RED_MUSHROOM || id == BLOCK_TORCH ||
        id == BLOCK_FIRE || id == BLOCK_REDSTONE_WIRE || id == BLOCK_REDSTONE_TORCH_OFF ||
        id == BLOCK_REDSTONE_TORCH_ON || id == BLOCK_SNOW_LAYER || id == BLOCK_CROPS ||
        id == BLOCK_TALL_GRASS || id == BLOCK_DEAD_BUSH || id == BLOCK_VINE ||
        id == BLOCK_LILY_PAD || id == BLOCK_NETHER_WART || id == BLOCK_PUMPKIN_STEM ||
        id == BLOCK_MELON_STEM || id == BLOCK_RAILS || id == BLOCK_POWERED_RAIL ||
        id == BLOCK_DETECTOR_RAIL || id == BLOCK_LEVER || id == BLOCK_STONE_BUTTON ||
        id == BLOCK_WEB || id == BLOCK_REDSTONE_REPEATER_OFF || id == BLOCK_REDSTONE_REPEATER_ON) return 0;
    return 1;
}

static void fluid_wake_at(int x, int y, int z) {
    if (!flat_in_bounds(x, y, z)) return;
    int id = flat_get_block(x, y, z);
    if (id == BLOCK_STILL_WATER || id == BLOCK_STILL_LAVA) {
        int level = flat_get_level(x, y, z);
        int yi = flat_y_index(y), zi = flat_storage_z_index(z), xi = flat_storage_index(x);
        g_flat_blocks[yi][zi][xi] = (unsigned char)(id == BLOCK_STILL_WATER ? BLOCK_WATER : BLOCK_LAVA);
        fluid_schedule(x,y,z,id==BLOCK_STILL_WATER ? BLOCK_WATER : BLOCK_LAVA);
        g_flat_levels[yi][zi][xi] = (unsigned char)(level & 15);
        g_flat_meta[yi][zi][xi] = (unsigned char)(level & 15);
        flat_mark_sections_dirty_near_block(x, y, z);
        if (flat_persistent_edit_active()) {
            mark_flat_chunk_modified_at(x, z);
            g_save_dirty = 1;
        }
    }
}

static void wake_neighbor_liquids(int x, int y, int z) {
    fluid_wake_at(x - 1, y, z);
    fluid_wake_at(x + 1, y, z);
    fluid_wake_at(x, y, z - 1);
    fluid_wake_at(x, y, z + 1);
    fluid_wake_at(x, y - 1, z);
    fluid_wake_at(x, y + 1, z);
}

static void fluid_fizz(int x,int y,int z) {
    pex_sound_play_at("random.fizz",x+.5f,y+.5f,z+.5f,.5f,2.6f+(pex_rand_float01()-pex_rand_float01())*.8f);
    for (int i=0;i<8;i++) add_smoke_particle(x+pex_rand_float01(),y+1.2f,z+pex_rand_float01(),0,0,0,2.5f);
}

static void fluid_check_for_harden(int x, int y, int z) {
    int id = flat_get_block(x, y, z);
    if (block_is_water(id)) {
        /* Water arriving beside or above stationary lava must react immediately. */
        static const int offsets[5][3] = {{1,0,0},{-1,0,0},{0,0,1},{0,0,-1},{0,-1,0}};
        for (int i = 0; i < 5; ++i) {
            int nx = x + offsets[i][0], ny = y + offsets[i][1], nz = z + offsets[i][2];
            if (block_is_lava(flat_get_block(nx, ny, nz))) fluid_check_for_harden(nx, ny, nz);
        }
        return;
    }
    if (!block_is_lava(id)) return;

    int touches_water =
        block_is_water(flat_get_block(x - 1, y, z)) ||
        block_is_water(flat_get_block(x + 1, y, z)) ||
        block_is_water(flat_get_block(x, y, z - 1)) ||
        block_is_water(flat_get_block(x, y, z + 1)) ||
        block_is_water(flat_get_block(x, y + 1, z));
    if (!touches_water) return;

    int level = flat_get_level(x, y, z);
    if (level > 4) return;
    flat_set_block(x, y, z, level == 0 ? BLOCK_OBSIDIAN : BLOCK_COBBLESTONE);
    fluid_fizz(x,y,z);
}

static int flat_block_is_solid(int id) {
    return id != 0 && !block_is_liquid(id) &&
           id != BLOCK_SAPLING && id != BLOCK_YELLOW_FLOWER && id != BLOCK_RED_ROSE &&
           id != BLOCK_BROWN_MUSHROOM && id != BLOCK_RED_MUSHROOM &&
           id != BLOCK_TORCH && id != BLOCK_FIRE && id != BLOCK_REDSTONE_WIRE &&
           id != BLOCK_REDSTONE_TORCH_OFF && id != BLOCK_REDSTONE_TORCH_ON &&
           id != BLOCK_CROPS && id != BLOCK_REEDS && id != BLOCK_SNOW_LAYER && id != BLOCK_LADDER &&
           id != BLOCK_TALL_GRASS && id != BLOCK_DEAD_BUSH && id != BLOCK_VINE &&
           id != BLOCK_WEB && id != BLOCK_FENCE_GATE && id != BLOCK_BED &&
           id != BLOCK_SOUL_SAND && id != BLOCK_CAKE && id != BLOCK_ENCHANTMENT_TABLE &&
           id != BLOCK_BREWING_STAND && id != BLOCK_LILY_PAD && id != BLOCK_NETHER_WART && id != BLOCK_PUMPKIN_STEM &&
           id != BLOCK_MELON_STEM && id != BLOCK_RAILS && id != BLOCK_POWERED_RAIL &&
           id != BLOCK_DETECTOR_RAIL && id != BLOCK_LEVER && id != BLOCK_STONE_BUTTON &&
           id != BLOCK_STONE_PRESSURE_PLATE && id != BLOCK_WOOD_PRESSURE_PLATE &&
           id != BLOCK_GLASS_PANE && id != BLOCK_IRON_BARS && id != BLOCK_END_PORTAL && id != BLOCK_PORTAL &&
           id != BLOCK_BREWING_STAND && id != BLOCK_CAULDRON && id != BLOCK_TRAPDOOR &&
           id != BLOCK_SIGN_POST && id != BLOCK_WALL_SIGN && !block_is_door_id(id);
}

static int door_is_open_at(int x, int y, int z) {
    int id = flat_get_block(x, y, z);
    if (!block_is_door_id(id)) return 0;
    int ly = door_lower_y_at(x, y, z);
    return door_meta_is_open(flat_get_meta(x, ly, z));
}

static int aabb_intersects_box(float minx, float maxx, float miny, float maxy, float minz, float maxz,
                                float x0, float y0, float z0, float x1, float y1, float z1) {
    return maxx > x0 && minx < x1 && maxy > y0 && miny < y1 && maxz > z0 && minz < z1;
}

static int door_thin_aabb_intersects(float minx, float maxx, float miny, float maxy, float minz, float maxz, int x, int y, int z) {
    int ly = door_lower_y_at(x, y, z);
    int dir = door_collision_state_from_meta(flat_get_meta(x, ly, z));
    float t = 3.0f / 16.0f;
    float x0 = (float)x, x1 = (float)(x + 1);
    float z0 = (float)z, z1 = (float)(z + 1);
    if (dir == 0) z1 = z0 + t;          /* north */
    else if (dir == 2) z0 = z1 - t;     /* south */
    else if (dir == 1) x0 = x1 - t;     /* east */
    else x1 = x0 + t;                   /* west */
    return aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x0, (float)y, z0, x1, (float)(y + 1), z1);
}

static int ladder_thin_aabb_intersects(float minx, float maxx, float miny, float maxy, float minz, float maxz,
                                       int x, int y, int z, float inflate) {
    int meta = flat_get_meta(x, y, z);
    if (meta < 2 || meta > 5) meta = 3;
    float t = 2.0f / 16.0f;
    float x0 = (float)x, x1 = (float)(x + 1);
    float z0 = (float)z, z1 = (float)(z + 1);
    if (meta == 2) z0 = z1 - t;
    else if (meta == 3) z1 = z0 + t;
    else if (meta == 4) x0 = x1 - t;
    else if (meta == 5) x1 = x0 + t;
    x0 -= inflate; x1 += inflate; z0 -= inflate; z1 += inflate;
    return aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x0, (float)y, z0, x1, (float)(y + 1), z1);
}

static int flat_block_occludes_for_support(int id);

static int block_custom_collision_intersects(int id, float minx, float maxx, float miny, float maxy, float minz, float maxz, int x, int y, int z) {
    if (id == BLOCK_LADDER) return ladder_thin_aabb_intersects(minx, maxx, miny, maxy, minz, maxz, x, y, z, 0.0f);
    if (id == BLOCK_SLAB) {
        int top = (flat_get_meta(x, y, z) & 8) != 0;
        float y0 = top ? y + 0.5f : (float)y;
        float y1 = top ? y + 1.0f : y + 0.5f;
        return aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x, y0, z, x + 1.0f, y1, z + 1.0f);
    }
    if (id == BLOCK_BED)
        return aabb_intersects_box(minx,maxx,miny,maxy,minz,maxz,x,y,z,x+1.0f,y+0.5625f,z+1.0f);
    if (id == BLOCK_SOUL_SAND)
        return aabb_intersects_box(minx,maxx,miny,maxy,minz,maxz,x,y,z,x+1.0f,y+0.875f,z+1.0f);
    if (id == BLOCK_ENCHANTMENT_TABLE)
        return aabb_intersects_box(minx,maxx,miny,maxy,minz,maxz,x,y,z,x+1.0f,y+0.75f,z+1.0f);
    if (id == BLOCK_CAKE) {
        int bites=flat_get_meta(x,y,z)&7;
        if(bites>6)bites=6;
        float x0=x+(1.0f+(float)bites*2.0f)/16.0f;
        return aabb_intersects_box(minx,maxx,miny,maxy,minz,maxz,x0,y,z+0.0625f,x+0.9375f,y+0.5f,z+0.9375f);
    }
    if (id == BLOCK_BREWING_STAND) {
        if(aabb_intersects_box(minx,maxx,miny,maxy,minz,maxz,x+0.4375f,y,z+0.4375f,x+0.5625f,y+0.875f,z+0.5625f))return 1;
        return aabb_intersects_box(minx,maxx,miny,maxy,minz,maxz,x,y,z,x+1.0f,y+0.125f,z+1.0f);
    }
    if (id == BLOCK_SNOW_LAYER) {
        /* Protocol 47 carpet uses the otherwise-unused sentinel metadata 15.
           Vanilla snow collision uses (layers - 1) / 8 while carpet is 1/16. */
        int raw_meta = flat_get_meta(x, y, z);
        int meta = raw_meta & 7;
        float h = (raw_meta == 15) ? (1.0f / 16.0f) : ((float)meta / 8.0f);
        if (h <= 0.0f) return 0;
        return aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x, y, z, x + 1.0f, y + h, z + 1.0f);
    }
    if (id == BLOCK_CHEST) return aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x, y, z, x + 1, y + 1, z + 1);
    if (id == BLOCK_CACTUS) return aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x + 1.0f/16.0f, y, z + 1.0f/16.0f, x + 15.0f/16.0f, y + 15.0f/16.0f, z + 15.0f/16.0f);
    if (id == BLOCK_WOOD_STAIRS || id == BLOCK_COBBLE_STAIRS || id == BLOCK_BRICK_STAIRS ||
        id == BLOCK_STONE_BRICK_STAIRS || id == BLOCK_NETHER_BRICK_STAIRS) {
        int meta = flat_get_meta(x, y, z);
        int dir = meta & 3;
        int upside = (meta & 4) != 0;
        float base0 = upside ? y + 0.5f : (float)y;
        float base1 = upside ? y + 1.0f : y + 0.5f;
        if (aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x, base0, z, x + 1.0f, base1, z + 1.0f)) return 1;
        float part0 = upside ? (float)y : y + 0.5f;
        float part1 = upside ? y + 0.5f : y + 1.0f;
        if (dir == 0) return aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x + 0.5f, part0, z, x + 1.0f, part1, z + 1.0f);
        if (dir == 1) return aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x, part0, z, x + 0.5f, part1, z + 1.0f);
        if (dir == 2) return aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x, part0, z + 0.5f, x + 1.0f, part1, z + 1.0f);
        return aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x, part0, z, x + 1.0f, part1, z + 0.5f);
    }
    if (id == BLOCK_FENCE || id == BLOCK_NETHER_BRICK_FENCE) {
        if (aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x + 0.375f, y, z + 0.375f, x + 0.625f, y + 1.5f, z + 0.625f)) return 1;
        if (flat_block_is_solid(flat_get_block(x - 1, y, z)) || flat_get_block(x - 1, y, z) == BLOCK_FENCE || flat_get_block(x - 1, y, z) == BLOCK_NETHER_BRICK_FENCE)
            if (aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x, y, z + 0.375f, x + 0.5f, y + 1.5f, z + 0.625f)) return 1;
        if (flat_block_is_solid(flat_get_block(x + 1, y, z)) || flat_get_block(x + 1, y, z) == BLOCK_FENCE || flat_get_block(x + 1, y, z) == BLOCK_NETHER_BRICK_FENCE)
            if (aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x + 0.5f, y, z + 0.375f, x + 1.0f, y + 1.5f, z + 0.625f)) return 1;
        if (flat_block_is_solid(flat_get_block(x, y, z - 1)) || flat_get_block(x, y, z - 1) == BLOCK_FENCE || flat_get_block(x, y, z - 1) == BLOCK_NETHER_BRICK_FENCE)
            if (aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x + 0.375f, y, z, x + 0.625f, y + 1.5f, z + 0.5f)) return 1;
        if (flat_block_is_solid(flat_get_block(x, y, z + 1)) || flat_get_block(x, y, z + 1) == BLOCK_FENCE || flat_get_block(x, y, z + 1) == BLOCK_NETHER_BRICK_FENCE)
            if (aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x + 0.375f, y, z + 0.5f, x + 0.625f, y + 1.5f, z + 1.0f)) return 1;
        return 0;
    }
    if (id == BLOCK_FENCE_GATE) {
        int meta = flat_get_meta(x, y, z);
        if (meta & 4) return 0;
        int dir = meta & 3;
        if (dir == 0 || dir == 2)
            return aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x, y, z + 0.375f, x + 1.0f, y + 1.5f, z + 0.625f);
        return aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x + 0.375f, y, z, x + 0.625f, y + 1.5f, z + 1.0f);
    }
    if (id == BLOCK_LILY_PAD) return aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x, y, z, x + 1.0f, y + 0.0625f, z + 1.0f);
    if (id == BLOCK_GLASS_PANE || id == BLOCK_IRON_BARS) {
        if (aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x + 0.4375f, y, z + 0.4375f, x + 0.5625f, y + 1.0f, z + 0.5625f)) return 1;
        if (flat_block_occludes_for_support(flat_get_block(x - 1, y, z)) || flat_get_block(x - 1, y, z) == id)
            if (aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x, y, z + 0.4375f, x + 0.5f, y + 1.0f, z + 0.5625f)) return 1;
        if (flat_block_occludes_for_support(flat_get_block(x + 1, y, z)) || flat_get_block(x + 1, y, z) == id)
            if (aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x + 0.5f, y, z + 0.4375f, x + 1.0f, y + 1.0f, z + 0.5625f)) return 1;
        if (flat_block_occludes_for_support(flat_get_block(x, y, z - 1)) || flat_get_block(x, y, z - 1) == id)
            if (aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x + 0.4375f, y, z, x + 0.5625f, y + 1.0f, z + 0.5f)) return 1;
        if (flat_block_occludes_for_support(flat_get_block(x, y, z + 1)) || flat_get_block(x, y, z + 1) == id)
            if (aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x + 0.4375f, y, z + 0.5f, x + 0.5625f, y + 1.0f, z + 1.0f)) return 1;
        return 0;
    }
    if (id == BLOCK_END_PORTAL_FRAME) return aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz, x, y, z, x + 1.0f, y + 13.0f/16.0f, z + 1.0f);
    if (id == BLOCK_TRAPDOOR) {
        int meta = flat_get_meta(x, y, z);
        const float t = 3.0f / 16.0f;
        if (meta & 4) {
            switch (meta & 3) {
                case 0: return aabb_intersects_box(minx,maxx,miny,maxy,minz,maxz,x,y,z+1.0f-t,x+1.0f,y+1.0f,z+1.0f);
                case 1: return aabb_intersects_box(minx,maxx,miny,maxy,minz,maxz,x,y,z,x+1.0f,y+1.0f,z+t);
                case 2: return aabb_intersects_box(minx,maxx,miny,maxy,minz,maxz,x+1.0f-t,y,z,x+1.0f,y+1.0f,z+1.0f);
                default:return aabb_intersects_box(minx,maxx,miny,maxy,minz,maxz,x,y,z,x+t,y+1.0f,z+1.0f);
            }
        }
        float y0=(meta&8)?y+1.0f-t:(float)y;
        return aabb_intersects_box(minx,maxx,miny,maxy,minz,maxz,x,y0,z,x+1.0f,y0+t,z+1.0f);
    }
    if (id == BLOCK_CAULDRON) {
        if (aabb_intersects_box(minx,maxx,miny,maxy,minz,maxz,x,y,z,x+1.0f,y+0.3125f,z+1.0f)) return 1;
        if (aabb_intersects_box(minx,maxx,miny,maxy,minz,maxz,x,y,z,x+0.125f,y+1.0f,z+1.0f)) return 1;
        if (aabb_intersects_box(minx,maxx,miny,maxy,minz,maxz,x+0.875f,y,z,x+1.0f,y+1.0f,z+1.0f)) return 1;
        if (aabb_intersects_box(minx,maxx,miny,maxy,minz,maxz,x,y,z,x+1.0f,y+1.0f,z+0.125f)) return 1;
        return aabb_intersects_box(minx,maxx,miny,maxy,minz,maxz,x,y,z+0.875f,x+1.0f,y+1.0f,z+1.0f);
    }
    return 0;
}

static int block_has_custom_collision(int id) {
    return id == BLOCK_LADDER || id == BLOCK_SLAB || id == BLOCK_BED || id == BLOCK_SOUL_SAND ||
           id == BLOCK_CAKE || id == BLOCK_ENCHANTMENT_TABLE || id == BLOCK_BREWING_STAND ||
           id == BLOCK_SNOW_LAYER || id == BLOCK_CHEST || id == BLOCK_CACTUS ||
           id == BLOCK_WOOD_STAIRS || id == BLOCK_COBBLE_STAIRS || id == BLOCK_BRICK_STAIRS ||
           id == BLOCK_STONE_BRICK_STAIRS || id == BLOCK_NETHER_BRICK_STAIRS ||
           id == BLOCK_FENCE || id == BLOCK_NETHER_BRICK_FENCE || id == BLOCK_FENCE_GATE || id == BLOCK_GLASS_PANE ||
           id == BLOCK_IRON_BARS || id == BLOCK_LILY_PAD || id == BLOCK_END_PORTAL_FRAME ||
           id == BLOCK_TRAPDOOR || id == BLOCK_CAULDRON;
}

static int flat_player_in_ladder(void) {
    /* Climbing depends on the block at the feet, independent of which
       side of the thin ladder model the player touches. */
    int id = flat_get_block((int)floorf(g_player_x), (int)floorf(g_player_y - 1.62f),
                            (int)floorf(g_player_z));
    return id == BLOCK_LADDER || id == BLOCK_VINE;
}

static int flat_solid_for_spawn(int id) {
    return flat_block_is_solid(id);
}

#if defined(PEX_PLATFORM_PSP) || defined(PEX_PLATFORM_WII)
static int psp_spawn_surface_marked_at(int x, int y, int z) {
    if (!g_psp_spawn_surface_guard_active) return 0;
    if (y != g_psp_spawn_surface_ground_y) return 0;
    if (x < g_psp_spawn_surface_x0 || x > g_psp_spawn_surface_x1 ||
        z < g_psp_spawn_surface_z0 || z > g_psp_spawn_surface_z1) return 0;
    return flat_get_block(x, y, z) == BLOCK_GRASS &&
           (flat_get_meta(x, y, z) & 15) == PSP_SPAWN_SURFACE_META;
}

static int psp_spawn_surface_intersects(float minx, float maxx, float miny, float maxy,
                                        float minz, float maxz, int x, int y, int z) {
    if (!psp_spawn_surface_marked_at(x, y, z)) return 0;
    return aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz,
                               (float)x, (float)y, (float)z,
                               (float)(x + 1), (float)(y + 1), (float)(z + 1));
}

static void psp_set_spawn_surface_guard(int cx, int ground_y, int cz, int radius) {
    if (ground_y < FLAT_WORLD_Y_MIN + 1) ground_y = FLAT_WORLD_Y_MIN + 1;
    if (ground_y > FLAT_WORLD_Y_MAX - 4) ground_y = FLAT_WORLD_Y_MAX - 4;
    if (radius < 1) radius = 1;
    g_psp_spawn_surface_guard_active = 1;
    g_psp_spawn_surface_x0 = cx - radius;
    g_psp_spawn_surface_x1 = cx + radius;
    g_psp_spawn_surface_z0 = cz - radius;
    g_psp_spawn_surface_z1 = cz + radius;
    g_psp_spawn_surface_ground_y = ground_y;
}

static void psp_make_spawn_surface(int cx, int ground_y, int cz, int radius) {
    if (ground_y < FLAT_WORLD_Y_MIN + 1) ground_y = FLAT_WORLD_Y_MIN + 1;
    if (ground_y > FLAT_WORLD_Y_MAX - 4) ground_y = FLAT_WORLD_Y_MAX - 4;
    if (radius < 1) radius = 1;
    if (radius > 4) radius = 4;

    psp_set_spawn_surface_guard(cx, ground_y, cz, radius);

    for (int dz = -radius; dz <= radius; dz++) {
        for (int dx = -radius; dx <= radius; dx++) {
            int x = cx + dx;
            int z = cz + dz;
            if (!flat_in_bounds(x, ground_y, z)) continue;

            /* Build a real, flat, solid top block and tag it with metadata so
               the PSP spawn/collision path knows this is the safety floor. */
            flat_set_block_raw(x, ground_y, z, BLOCK_GRASS);
            flat_set_meta_raw(x, ground_y, z, PSP_SPAWN_SURFACE_META);

            for (int y = ground_y - 1; y >= ground_y - 3 && y >= FLAT_WORLD_Y_MIN; y--) {
                int id = flat_get_block(x, y, z);
                if (id == 0 || block_is_liquid(id) || id == BLOCK_LEAVES) flat_set_block_raw(x, y, z, BLOCK_DIRT);
            }
            for (int y = ground_y + 1; y <= ground_y + 3 && y <= FLAT_WORLD_Y_MAX; y++) {
                int id = flat_get_block(x, y, z);
                if (id == BLOCK_LEAVES || block_is_liquid(id) || flat_block_is_solid(id)) {
                    flat_set_block_raw(x, y, z, 0);
                }
            }
        }
    }

    flat_mark_chunks_dirty_near(cx, cz);
    flat_mark_light_dirty_region(cx - radius - 1, cz - radius - 1, cx + radius + 1, cz + radius + 1);
}

static int psp_highest_surface_foot_y(int x, int z, int *out_foot_y) {
    if (!flat_chunk_generated_at_block(x, z)) return 0;
    for (int y = FLAT_WORLD_Y_MAX - 3; y >= FLAT_WORLD_Y_MIN; y--) {
        int id = flat_get_block(x, y, z);
        if (!flat_solid_for_spawn(id) || id == BLOCK_LEAVES || block_is_liquid(id)) continue;
        int ok = 1;
        for (int ay = y + 1; ay <= y + 3 && ay <= FLAT_WORLD_Y_MAX; ay++) {
            int above = flat_get_block(x, ay, z);
            if (above != 0 && above != BLOCK_SNOW_LAYER && !block_is_liquid(above)) { ok = 0; break; }
        }
        if (!ok) continue;
        *out_foot_y = y + 1;
        return 1;
    }
    return 0;
}

static void psp_ensure_spawn_surface(float *px, float *py, float *pz, int force_emergency) {
    int cx = (int)floorf(*px);
    int cz = (int)floorf(*pz);
    int foot_y = (int)floorf(*py - 1.62f + 0.001f);

    if (force_emergency || foot_y < FLAT_WORLD_Y_MIN + 2 || foot_y > FLAT_WORLD_Y_MAX - 3) {
        foot_y = 64;
        if (foot_y > FLAT_WORLD_Y_MAX - 3) foot_y = FLAT_WORLD_Y_MAX - 3;
        if (foot_y < FLAT_WORLD_Y_MIN + 2) foot_y = FLAT_WORLD_Y_MIN + 2;
    } else {
        int better_foot_y = 0;
        if (psp_highest_surface_foot_y(cx, cz, &better_foot_y)) foot_y = better_foot_y;
    }

    psp_make_spawn_surface(cx, foot_y - 1, cz, 3);
    *px = (float)cx + 0.5f;
    *py = (float)foot_y + 1.62f;
    *pz = (float)cz + 0.5f;
}
#endif

static int block_drop_id(int block_id) {
    switch (block_id) {
        case BLOCK_GLASS: case BLOCK_GLASS_PANE: case BLOCK_ICE: case BLOCK_FIRE:
        case BLOCK_PORTAL: case BLOCK_END_PORTAL: case BLOCK_END_PORTAL_FRAME:
        case BLOCK_MOB_SPAWNER: case BLOCK_CAKE: case BLOCK_VINE:
        case BLOCK_PISTON_EXTENSION: case BLOCK_PISTON_MOVING: return 0;
        case BLOCK_BED: return ITEM_BED;
        case BLOCK_FARMLAND: return BLOCK_DIRT;
        case BLOCK_WEB: return ITEM_STRING;
        case BLOCK_LAPIS_ORE: return ITEM_DYE_POWDER;
        case BLOCK_DOUBLE_SLAB: return BLOCK_SLAB;
        case BLOCK_BOOKSHELF: return ITEM_BOOK;
        case BLOCK_REDSTONE_WIRE: return ITEM_REDSTONE;
        case BLOCK_REDSTONE_TORCH_OFF: return BLOCK_REDSTONE_TORCH_ON;
        case BLOCK_REDSTONE_REPEATER_OFF: case BLOCK_REDSTONE_REPEATER_ON: return ITEM_REDSTONE_REPEATER;
        case BLOCK_REDSTONE_LAMP_ON: return BLOCK_REDSTONE_LAMP_OFF;
        case BLOCK_SNOW_BLOCK: return ITEM_SNOWBALL;
        case BLOCK_MELON: return ITEM_MELON;
        case BLOCK_BREWING_STAND: return ITEM_BREWING_STAND;
        case BLOCK_CAULDRON: return ITEM_CAULDRON;
        case BLOCK_CROPS: case BLOCK_MELON_STEM: case BLOCK_PUMPKIN_STEM: return 0;
        case BLOCK_NETHER_WART: return ITEM_NETHER_WART;
        case BLOCK_GRAVEL: return rand() % 10 == 0 ? ITEM_FLINT : BLOCK_GRAVEL;
    }
    if (block_id == BLOCK_GRASS || block_id == BLOCK_MYCELIUM) return BLOCK_DIRT;
    if (block_id == BLOCK_SNOW_LAYER) return ITEM_SNOWBALL;
    if (block_id == BLOCK_TALL_GRASS) return rand() % 8 == 0 ? ITEM_SEEDS : 0;
    if (block_id == BLOCK_LEAVES || block_id == BLOCK_DEAD_BUSH) return 0;
    if (block_is_liquid(block_id)) return 0;
    if (block_id == BLOCK_STONE) return BLOCK_COBBLESTONE;
    if (block_id == BLOCK_COAL_ORE) return ITEM_COAL;
    if (block_id == BLOCK_DIAMOND_ORE) return ITEM_DIAMOND;
    if (block_id == BLOCK_REDSTONE_ORE || block_id == BLOCK_REDSTONE_ORE_GLOWING) return ITEM_REDSTONE;
    if (block_id == BLOCK_CLAY) return ITEM_CLAY;
    if (block_id == BLOCK_GLOWSTONE) return ITEM_GLOWSTONE_DUST;
    if (block_id == BLOCK_REEDS) return ITEM_REED;
    if (block_id == BLOCK_SIGN_POST || block_id == BLOCK_WALL_SIGN) return ITEM_SIGN;
    if (block_id == BLOCK_FURNACE_LIT) return BLOCK_FURNACE;
    if (block_id == BLOCK_BEDROCK) return 0;
    if (block_id == BLOCK_SILVERFISH) return 0; /* BlockSilverfish.quantityDropped(Random) == 0. */
    return block_id;
}

typedef enum PexHarvestRule188 {
    PEX_HARVEST_NONE = 0,
    PEX_HARVEST_PICKAXE_WOOD,
    PEX_HARVEST_PICKAXE_STONE,
    PEX_HARVEST_PICKAXE_IRON,
    PEX_HARVEST_PICKAXE_DIAMOND,
    PEX_HARVEST_SHOVEL,
    PEX_HARVEST_SWORD_OR_SHEARS,
    PEX_HARVEST_UNBREAKABLE
} PexHarvestRule188;

enum {
    PEX_TOOL_EFFECTIVE_PICKAXE = 1 << 0,
    PEX_TOOL_EFFECTIVE_SHOVEL  = 1 << 1,
    PEX_TOOL_EFFECTIVE_AXE     = 1 << 2
};

typedef struct PexBlockBreakProfile188 {
    float hardness;
    unsigned char effective_tools;
    unsigned char harvest_rule;
    float sword_speed;
    float shears_speed;
} PexBlockBreakProfile188;

/* Java Edition 1.8.8 block hardness, tool effectiveness and harvest rules for
   every block ID represented by PexCraft's 1.2.5-era world model.  Keeping
   these properties together prevents a new block from silently falling back
   to hardness 1.0 or the wrong tool class. */
static const PexBlockBreakProfile188 g_block_break_profiles_188[125] = {
    [BLOCK_STONE] = {1.500f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Stone */
    [BLOCK_GRASS] = {0.600f, PEX_TOOL_EFFECTIVE_SHOVEL, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Grass Block */
    [BLOCK_DIRT] = {0.500f, PEX_TOOL_EFFECTIVE_SHOVEL, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Dirt */
    [BLOCK_COBBLESTONE] = {2.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Cobblestone */
    [BLOCK_PLANKS] = {2.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Oak/Wood Planks */
    [BLOCK_SAPLING] = {0.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.5f, 1.0f}, /* Sapling */
    [BLOCK_BEDROCK] = {-1.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_UNBREAKABLE, 1.0f, 1.0f}, /* Bedrock */
    [BLOCK_WATER] = {100.000f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Flowing Water */
    [BLOCK_STILL_WATER] = {100.000f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Water */
    [BLOCK_LAVA] = {0.000f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Flowing Lava */
    [BLOCK_STILL_LAVA] = {100.000f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Lava */
    [BLOCK_SAND] = {0.500f, PEX_TOOL_EFFECTIVE_SHOVEL, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Sand */
    [BLOCK_GRAVEL] = {0.600f, PEX_TOOL_EFFECTIVE_SHOVEL, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Gravel */
    [BLOCK_GOLD_ORE] = {3.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_IRON, 1.0f, 1.0f}, /* Gold Ore */
    [BLOCK_IRON_ORE] = {3.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_STONE, 1.0f, 1.0f}, /* Iron Ore */
    [BLOCK_COAL_ORE] = {3.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Coal Ore */
    [BLOCK_LOG] = {2.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Log */
    [BLOCK_LEAVES] = {0.200f, 0, PEX_HARVEST_NONE, 1.5f, 15.0f}, /* Leaves */
    [BLOCK_SPONGE] = {0.600f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Sponge */
    [BLOCK_GLASS] = {0.300f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Glass */
    [BLOCK_LAPIS_ORE] = {3.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_STONE, 1.0f, 1.0f}, /* Lapis Lazuli Ore */
    [BLOCK_LAPIS_BLOCK] = {3.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_STONE, 1.0f, 1.0f}, /* Lapis Lazuli Block */
    [BLOCK_DISPENSER] = {3.500f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Dispenser */
    [BLOCK_SANDSTONE] = {0.800f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Sandstone */
    [BLOCK_NOTE_BLOCK] = {0.800f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Note Block */
    [BLOCK_BED] = {0.200f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Bed */
    [BLOCK_POWERED_RAIL] = {0.700f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Powered Rail */
    [BLOCK_DETECTOR_RAIL] = {0.700f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Detector Rail */
    [BLOCK_STICKY_PISTON] = {0.500f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Sticky Piston */
    [BLOCK_WEB] = {4.000f, 0, PEX_HARVEST_SWORD_OR_SHEARS, 15.0f, 15.0f}, /* Cobweb */
    [BLOCK_TALL_GRASS] = {0.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.5f, 1.0f}, /* Tall Grass */
    [BLOCK_DEAD_BUSH] = {0.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.5f, 1.0f}, /* Dead Bush */
    [BLOCK_PISTON] = {0.500f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Piston */
    [BLOCK_PISTON_EXTENSION] = {0.500f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Piston Head */
    [BLOCK_WOOL] = {0.800f, 0, PEX_HARVEST_NONE, 1.0f, 5.0f}, /* Wool */
    [BLOCK_PISTON_MOVING] = {-1.000f, 0, PEX_HARVEST_UNBREAKABLE, 1.0f, 1.0f}, /* Moving Piston */
    [BLOCK_YELLOW_FLOWER] = {0.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.5f, 1.0f}, /* Dandelion */
    [BLOCK_RED_ROSE] = {0.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.5f, 1.0f}, /* Poppy / Flowers */
    [BLOCK_BROWN_MUSHROOM] = {0.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.5f, 1.0f}, /* Brown Mushroom */
    [BLOCK_RED_MUSHROOM] = {0.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.5f, 1.0f}, /* Red Mushroom */
    [BLOCK_GOLD_BLOCK] = {3.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_IRON, 1.0f, 1.0f}, /* Gold Block */
    [BLOCK_IRON_BLOCK] = {5.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_STONE, 1.0f, 1.0f}, /* Iron Block */
    [BLOCK_DOUBLE_SLAB] = {2.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Double Stone Slab */
    [BLOCK_SLAB] = {2.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Stone Slab */
    [BLOCK_BRICK] = {2.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Bricks */
    [BLOCK_TNT] = {0.000f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* TNT */
    [BLOCK_BOOKSHELF] = {1.500f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Bookshelf */
    [BLOCK_MOSSY_COBBLESTONE] = {2.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Mossy Cobblestone */
    [BLOCK_OBSIDIAN] = {50.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_DIAMOND, 1.0f, 1.0f}, /* Obsidian */
    [BLOCK_TORCH] = {0.000f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Torch */
    [BLOCK_FIRE] = {0.000f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Fire */
    [BLOCK_MOB_SPAWNER] = {5.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Monster Spawner */
    [BLOCK_WOOD_STAIRS] = {2.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Oak Stairs */
    [BLOCK_CHEST] = {2.500f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Chest */
    [BLOCK_REDSTONE_WIRE] = {0.000f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Redstone Wire */
    [BLOCK_DIAMOND_ORE] = {3.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_IRON, 1.0f, 1.0f}, /* Diamond Ore */
    [BLOCK_DIAMOND_BLOCK] = {5.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_IRON, 1.0f, 1.0f}, /* Diamond Block */
    [BLOCK_CRAFTING_TABLE] = {2.500f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Crafting Table */
    [BLOCK_CROPS] = {0.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.5f, 1.0f}, /* Wheat Crops */
    [BLOCK_FARMLAND] = {0.600f, PEX_TOOL_EFFECTIVE_SHOVEL, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Farmland */
    [BLOCK_FURNACE] = {3.500f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Furnace */
    [BLOCK_FURNACE_LIT] = {3.500f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Burning Furnace */
    [BLOCK_SIGN_POST] = {1.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Standing Sign */
    [BLOCK_WOOD_DOOR] = {3.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Wooden Door */
    [BLOCK_LADDER] = {0.400f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Ladder */
    [BLOCK_RAILS] = {0.700f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Rail */
    [BLOCK_COBBLE_STAIRS] = {2.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Cobblestone Stairs */
    [BLOCK_WALL_SIGN] = {1.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Wall Sign */
    [BLOCK_LEVER] = {0.500f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Lever */
    [BLOCK_STONE_PRESSURE_PLATE] = {0.500f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Stone Pressure Plate */
    [BLOCK_IRON_DOOR] = {5.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Iron Door */
    [BLOCK_WOOD_PRESSURE_PLATE] = {0.500f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Wooden Pressure Plate */
    [BLOCK_REDSTONE_ORE] = {3.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_IRON, 1.0f, 1.0f}, /* Redstone Ore */
    [BLOCK_REDSTONE_ORE_GLOWING] = {3.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_IRON, 1.0f, 1.0f}, /* Glowing Redstone Ore */
    [BLOCK_REDSTONE_TORCH_OFF] = {0.000f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Redstone Torch (Off) */
    [BLOCK_REDSTONE_TORCH_ON] = {0.000f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Redstone Torch (On) */
    [BLOCK_STONE_BUTTON] = {0.500f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Stone Button */
    [BLOCK_SNOW_LAYER] = {0.100f, PEX_TOOL_EFFECTIVE_SHOVEL, PEX_HARVEST_SHOVEL, 1.0f, 1.0f}, /* Snow Layer */
    [BLOCK_ICE] = {0.500f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Ice */
    [BLOCK_SNOW_BLOCK] = {0.200f, PEX_TOOL_EFFECTIVE_SHOVEL, PEX_HARVEST_SHOVEL, 1.0f, 1.0f}, /* Snow Block */
    [BLOCK_CACTUS] = {0.400f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Cactus */
    [BLOCK_CLAY] = {0.600f, PEX_TOOL_EFFECTIVE_SHOVEL, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Clay */
    [BLOCK_REEDS] = {0.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.5f, 1.0f}, /* Sugar Cane */
    [BLOCK_JUKEBOX] = {2.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Jukebox */
    [BLOCK_FENCE] = {2.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Fence */
    [BLOCK_PUMPKIN] = {1.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.5f, 1.0f}, /* Pumpkin */
    [BLOCK_NETHERRACK] = {0.400f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Netherrack */
    [BLOCK_SOUL_SAND] = {0.500f, PEX_TOOL_EFFECTIVE_SHOVEL, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Soul Sand */
    [BLOCK_GLOWSTONE] = {0.300f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Glowstone */
    [BLOCK_PORTAL] = {-1.000f, 0, PEX_HARVEST_UNBREAKABLE, 1.0f, 1.0f}, /* Nether Portal */
    [BLOCK_JACK_O_LANTERN] = {1.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.5f, 1.0f}, /* Jack o'Lantern */
    [BLOCK_CAKE] = {0.500f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Cake */
    [BLOCK_REDSTONE_REPEATER_OFF] = {0.000f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Repeater (Off) */
    [BLOCK_REDSTONE_REPEATER_ON] = {0.000f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Repeater (On) */
    [BLOCK_LOCKED_CHEST] = {0.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* local locked chest; Java stained glass is translated to BLOCK_GLASS */
    [BLOCK_TRAPDOOR] = {3.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Trapdoor */
    [BLOCK_SILVERFISH] = {0.750f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Monster Egg */
    [BLOCK_STONE_BRICK] = {1.500f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Stone Bricks */
    [BLOCK_BROWN_MUSHROOM_CAP] = {0.200f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Brown Mushroom Block */
    [BLOCK_RED_MUSHROOM_CAP] = {0.200f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Red Mushroom Block */
    [BLOCK_IRON_BARS] = {5.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Iron Bars */
    [BLOCK_GLASS_PANE] = {0.300f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Glass Pane */
    [BLOCK_MELON] = {1.000f, 0, PEX_HARVEST_NONE, 1.5f, 1.0f}, /* Melon */
    [BLOCK_PUMPKIN_STEM] = {0.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.5f, 1.0f}, /* Pumpkin Stem */
    [BLOCK_MELON_STEM] = {0.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.5f, 1.0f}, /* Melon Stem */
    [BLOCK_VINE] = {0.200f, 0, PEX_HARVEST_NONE, 1.5f, 1.0f}, /* Vines */
    [BLOCK_FENCE_GATE] = {2.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Fence Gate */
    [BLOCK_BRICK_STAIRS] = {2.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Brick Stairs */
    [BLOCK_STONE_BRICK_STAIRS] = {1.500f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Stone Brick Stairs */
    [BLOCK_MYCELIUM] = {0.600f, PEX_TOOL_EFFECTIVE_SHOVEL, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Mycelium */
    [BLOCK_LILY_PAD] = {0.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.5f, 1.0f}, /* Lily Pad */
    [BLOCK_NETHER_BRICK] = {2.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Nether Bricks */
    [BLOCK_NETHER_BRICK_FENCE] = {2.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Nether Brick Fence */
    [BLOCK_NETHER_BRICK_STAIRS] = {2.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Nether Brick Stairs */
    [BLOCK_NETHER_WART] = {0.000f, PEX_TOOL_EFFECTIVE_AXE, PEX_HARVEST_NONE, 1.5f, 1.0f}, /* Nether Wart */
    [BLOCK_ENCHANTMENT_TABLE] = {5.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Enchanting Table */
    [BLOCK_BREWING_STAND] = {0.500f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Brewing Stand */
    [BLOCK_CAULDRON] = {2.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* Cauldron */
    [BLOCK_END_PORTAL] = {-1.000f, 0, PEX_HARVEST_UNBREAKABLE, 1.0f, 1.0f}, /* End Portal */
    [BLOCK_END_PORTAL_FRAME] = {-1.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_UNBREAKABLE, 1.0f, 1.0f}, /* End Portal Frame */
    [BLOCK_END_STONE] = {3.000f, PEX_TOOL_EFFECTIVE_PICKAXE, PEX_HARVEST_PICKAXE_WOOD, 1.0f, 1.0f}, /* End Stone */
    [BLOCK_DRAGON_EGG] = {3.000f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Dragon Egg */
    [BLOCK_REDSTONE_LAMP_OFF] = {0.300f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Redstone Lamp */
    [BLOCK_REDSTONE_LAMP_ON] = {0.300f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f}, /* Lit Redstone Lamp */
};

static const PexBlockBreakProfile188 *block_break_profile_188(int block_id) {
    static const PexBlockBreakProfile188 fallback = {1.0f, 0, PEX_HARVEST_NONE, 1.0f, 1.0f};
    if (block_id > 0 && block_id < (int)(sizeof(g_block_break_profiles_188) / sizeof(g_block_break_profiles_188[0]))) {
        return &g_block_break_profiles_188[block_id];
    }
    return &fallback;
}

static int held_is_pickaxe(int held_id) {
    return held_id == ITEM_WOODEN_PICKAXE || held_id == ITEM_STONE_PICKAXE ||
           held_id == ITEM_PICKAXE_IRON || held_id == ITEM_PICKAXE_DIAMOND ||
           held_id == ITEM_PICKAXE_GOLD;
}

static int held_is_shovel(int held_id) {
    return held_id == ITEM_WOODEN_SHOVEL || held_id == ITEM_STONE_SHOVEL ||
           held_id == ITEM_SHOVEL_IRON || held_id == ITEM_SHOVEL_DIAMOND ||
           held_id == ITEM_SHOVEL_GOLD;
}

static int held_is_axe(int held_id) {
    return held_id == ITEM_WOODEN_AXE || held_id == ITEM_STONE_AXE ||
           held_id == ITEM_AXE_IRON || held_id == ITEM_AXE_DIAMOND ||
           held_id == ITEM_AXE_GOLD;
}

static int held_is_sword(int held_id) {
    return held_id == ITEM_WOODEN_SWORD || held_id == ITEM_STONE_SWORD ||
           held_id == ITEM_SWORD_IRON || held_id == ITEM_SWORD_DIAMOND ||
           held_id == ITEM_SWORD_GOLD;
}

static int held_is_shears(int held_id) {
    return held_id == ITEM_SHEARS;
}

static int held_tool_harvest_level_188(int held_id) {
    switch (held_id) {
        case ITEM_WOODEN_PICKAXE: case ITEM_WOODEN_SHOVEL: case ITEM_WOODEN_AXE:
        case ITEM_PICKAXE_GOLD: case ITEM_SHOVEL_GOLD: case ITEM_AXE_GOLD:
            return 0;
        case ITEM_STONE_PICKAXE: case ITEM_STONE_SHOVEL: case ITEM_STONE_AXE:
            return 1;
        case ITEM_PICKAXE_IRON: case ITEM_SHOVEL_IRON: case ITEM_AXE_IRON:
            return 2;
        case ITEM_PICKAXE_DIAMOND: case ITEM_SHOVEL_DIAMOND: case ITEM_AXE_DIAMOND:
            return 3;
        default:
            return -1;
    }
}

static float held_tool_efficiency_188(int held_id) {
    switch (held_id) {
        case ITEM_WOODEN_PICKAXE: case ITEM_WOODEN_SHOVEL: case ITEM_WOODEN_AXE:
            return 2.0f;
        case ITEM_STONE_PICKAXE: case ITEM_STONE_SHOVEL: case ITEM_STONE_AXE:
            return 4.0f;
        case ITEM_PICKAXE_IRON: case ITEM_SHOVEL_IRON: case ITEM_AXE_IRON:
            return 6.0f;
        case ITEM_PICKAXE_DIAMOND: case ITEM_SHOVEL_DIAMOND: case ITEM_AXE_DIAMOND:
            return 8.0f;
        case ITEM_PICKAXE_GOLD: case ITEM_SHOVEL_GOLD: case ITEM_AXE_GOLD:
            return 12.0f;
        default:
            return 1.0f;
    }
}

static int held_item_can_harvest_block_id(int held_id, int block_id) {
    const PexBlockBreakProfile188 *profile = block_break_profile_188(block_id);
    int level = held_tool_harvest_level_188(held_id);
    switch ((PexHarvestRule188)profile->harvest_rule) {
        case PEX_HARVEST_NONE:
            return 1;
        case PEX_HARVEST_PICKAXE_WOOD:
            return held_is_pickaxe(held_id) && level >= 0;
        case PEX_HARVEST_PICKAXE_STONE:
            return held_is_pickaxe(held_id) && level >= 1;
        case PEX_HARVEST_PICKAXE_IRON:
            return held_is_pickaxe(held_id) && level >= 2;
        case PEX_HARVEST_PICKAXE_DIAMOND:
            return held_is_pickaxe(held_id) && level >= 3;
        case PEX_HARVEST_SHOVEL:
            return held_is_shovel(held_id);
        case PEX_HARVEST_SWORD_OR_SHEARS:
            return held_is_sword(held_id) || held_is_shears(held_id);
        case PEX_HARVEST_UNBREAKABLE:
        default:
            return 0;
    }
}

static float held_item_strength_vs_block(int held_id, int block_id) {
    const PexBlockBreakProfile188 *profile = block_break_profile_188(block_id);
    if (held_is_pickaxe(held_id) && (profile->effective_tools & PEX_TOOL_EFFECTIVE_PICKAXE)) {
        return held_tool_efficiency_188(held_id);
    }
    if (held_is_shovel(held_id) && (profile->effective_tools & PEX_TOOL_EFFECTIVE_SHOVEL)) {
        return held_tool_efficiency_188(held_id);
    }
    if (held_is_axe(held_id) && (profile->effective_tools & PEX_TOOL_EFFECTIVE_AXE)) {
        return held_tool_efficiency_188(held_id);
    }
    if (held_is_shears(held_id)) return profile->shears_speed;
    if (held_is_sword(held_id)) return block_id == BLOCK_WEB ? 15.0f : 1.5f;
    return 1.0f;
}

static float mining_strength_125(int block_id, int effects) {
    if (player_is_creative()) return 1.0f;
    const PexBlockBreakProfile188 *profile = block_break_profile_188(block_id);
    float hardness = profile->hardness;
    if (hardness < 0.0f || profile->harvest_rule == PEX_HARVEST_UNBREAKABLE) return 0.0f;
    if (hardness == 0.0f) return 1.0f;

    ItemStack *held = &g_inventory[g_selected_hotbar_slot];
    int held_id = stack_empty(held) ? 0 : held->id;
    if (!held_item_can_harvest_block_id(held_id, block_id)) return 1.0f / hardness / 100.0f;
    float speed = held_item_strength_vs_block(held_id, block_id);
    int efficiency = item_stack_enchant_level_125(held, PEX_ENCHANT_EFFICIENCY);
    if (efficiency > 0) speed += (float)(efficiency * efficiency + 1);
    if (!effects) return speed / hardness / 30.0f;
    if (player_has_potion(PEX_POTION_HASTE)) {
        speed *= 1.0f + 0.20f * (float)(player_potion_amplifier(PEX_POTION_HASTE) + 1);
    }
    if (player_has_potion(PEX_POTION_MINING_FATIGUE)) {
        int amplifier = player_potion_amplifier(PEX_POTION_MINING_FATIGUE);
        speed *= fmaxf(0.f, 1.f - .20f * (amplifier+1));
    }
    if (flat_player_head_in_water() &&
        item_stack_enchant_level_125(&g_armor_inventory[3], PEX_ENCHANT_AQUA_AFFINITY) <= 0) {
        speed /= 5.0f;
    }
    if (!g_player_on_ground) speed /= 5.0f;
    return speed / hardness / 30.0f;
}

static float block_relative_strength(int id) { return mining_strength_125(id,0); }
static float block_relative_strength_with_player_effects_188(int id) {
    return mining_strength_125(id,1);
}

static int hand_swing_duration(void) {
    if (player_has_potion(PEX_POTION_HASTE)) {
        int duration = 6 - (player_potion_amplifier(PEX_POTION_HASTE) + 1);
        return duration > 0 ? duration : 1;
    }
    if (player_has_potion(PEX_POTION_MINING_FATIGUE))
        return 6 + 2 * (player_potion_amplifier(PEX_POTION_MINING_FATIGUE) + 1);
    return 6;
}

static void restart_hand_swing(void) {
    if (g_hand_swing_active && g_hand_swing_ticks < hand_swing_duration() / 2) return;
    /* Queue the next cycle. Preserve the prior pose until the next tick so
       interpolation can finish the return stroke instead of snapping to rest. */
    g_hand_swing_active = 1;
    g_hand_swing_ticks = -1;
}

static void advance_hand_swing(void) {
    if (g_break_swing_holding) restart_hand_swing();
    if (!g_hand_swing_active) return;
    int duration = hand_swing_duration();
    if (++g_hand_swing_ticks >= duration) {
        g_hand_swing_ticks = 0;
        g_hand_swing_active = 0;
    }
    g_hand_swing = (float)g_hand_swing_ticks / duration;
}

static float interpolated_hand_swing(float partial) {
    float delta = g_hand_swing - g_prev_hand_swing;
    if (delta < 0.0f) delta += 1.0f;
    return g_prev_hand_swing + delta * partial;
}

static void trigger_hand_swing(void) {
    if (!g_hand_swing_active) restart_hand_swing();
}

static int player_collision_query(float px, float py, float pz, int moving) {
    float feet = py - 1.62f;
    float minx = px - 0.30f, maxx = px + 0.30f;
    float miny = feet + 0.001f, maxy = feet + 1.80f - 0.001f;
    float minz = pz - 0.30f, maxz = pz + 0.30f;
    /* Enumerate every cell touched by the half-open box. Subtracting a
       fixed epsilon let a tiny incursion become an ignored starting overlap
       on the next axis or tick, allowing sustained diagonal input through walls. */
    int x0 = (int)floorf(minx), x1 = (int)ceilf(maxx) - 1;
    int y0 = (int)floorf(miny), y1 = (int)ceilf(maxy) - 1;
    int z0 = (int)floorf(minz), z1 = (int)ceilf(maxz) - 1;
    int collided = 0;

    /* Origin/local chunk metadata can slide on the stream-service thread.
       Ring-addressed voxel storage itself is stable, but collision must see the
       origin and generated-slot table from the same publication.  The remap now
       only moves small metadata tables, so this lock is normally held for well
       under a millisecond instead of the old hundreds-of-MiB copy duration. */
    flat_world_map_enter();
    for (int y = y0 - 1; y <= y1; y++) {
        for (int z = z0; z <= z1; z++) {
            for (int x = x0; x <= x1; x++) {
                /* Do not let the player step/fall into an async chunk that has
                   not been installed yet.  Treat only the column under/at the
                   feet as a temporary collision plane; head/body space stays
                   non-solid so this cannot trap the player inside invisible
                   chunk walls. */
                if (!flat_chunk_generated_at_block(x, z) && y <= (int)floorf(feet)) {
                    collided = 1;
                    goto done;
                }
#if defined(PEX_PLATFORM_PSP)
                if (psp_spawn_surface_intersects(minx, maxx, miny, maxy, minz, maxz, x, y, z)) {
                    collided = 1;
                    goto done;
                }
#endif
                int bid = flat_get_block(x, y, z);
                if (block_is_door_id(bid)) {
                    if (door_thin_aabb_intersects(minx, maxx, miny, maxy, minz, maxz, x, y, z)) {
                        collided = 1;
                        goto done;
                    }
                } else if (block_has_custom_collision(bid)) {
                    if (block_custom_collision_intersects(bid, minx, maxx, miny, maxy, minz, maxz, x, y, z)) {
                        collided = 1;
                        goto done;
                    }
                } else if (flat_block_is_solid(bid)) {
                    /* A newly settled block can overlap the starting box.
                       Clip against new obstacles, never against that overlap. */
                    if (moving && aabb_intersects_box(g_player_x-.30f,g_player_x+.30f,
                        g_player_y-1.62f+.001f,g_player_y-1.62f+1.80f-.001f,g_player_z-.30f,g_player_z+.30f,
                        x,y,z,x+1,y+1,z+1)) continue;
                    if (aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz,
                                            (float)x, (float)y, (float)z,
                                            (float)(x + 1), (float)(y + 1), (float)(z + 1))) {
                        collided = 1;
                        goto done;
                    }
                }
            }
        }
    }
done:
    flat_world_map_leave();
    return collided;
}


static int flat_player_aabb_collides(float px, float py, float pz) {
    return player_collision_query(px,py,pz,0);
}

static int flat_block_intersects_player(int bx, int by, int bz) {
    float feet = g_player_y - 1.62f;
    float minx = g_player_x - 0.30f, maxx = g_player_x + 0.30f;
    float miny = feet + 0.001f, maxy = feet + 1.80f - 0.001f;
    float minz = g_player_z - 0.30f, maxz = g_player_z + 0.30f;
    return maxx > (float)bx && minx < (float)(bx + 1) &&
           maxy > (float)by && miny < (float)(by + 1) &&
           maxz > (float)bz && minz < (float)(bz + 1);
}

static int flat_item_aabb_collides(float px, float py, float pz) {
    float minx = px - 0.125f, maxx = px + 0.125f;
    float miny = py - 0.125f, maxy = py + 0.125f;
    float minz = pz - 0.125f, maxz = pz + 0.125f;
    int x0 = (int)floorf(minx), x1 = (int)floorf(maxx - 0.001f);
    int y0 = (int)floorf(miny), y1 = (int)floorf(maxy - 0.001f);
    int z0 = (int)floorf(minz), z1 = (int)floorf(maxz - 0.001f);
    for (int y = y0 - 1; y <= y1; y++) {
        for (int z = z0; z <= z1; z++) {
            for (int x = x0; x <= x1; x++) {
                int bid = flat_get_block(x, y, z);
                if (block_is_door_id(bid)) {
                    if (door_thin_aabb_intersects(minx, maxx, miny, maxy, minz, maxz, x, y, z)) return 1;
                } else if (block_has_custom_collision(bid)) {
                    if (block_custom_collision_intersects(bid, minx, maxx, miny, maxy, minz, maxz, x, y, z)) return 1;
                } else if (flat_block_is_solid(bid)) {
                    if (aabb_intersects_box(minx, maxx, miny, maxy, minz, maxz,
                                            (float)x, (float)y, (float)z,
                                            (float)(x + 1), (float)(y + 1), (float)(z + 1))) return 1;
                }
            }
        }
    }
    return 0;
}


typedef struct FlatAABB { float minx, miny, minz, maxx, maxy, maxz; } FlatAABB;

static int flat_aabb_intersects_aabb(const FlatAABB *a, const FlatAABB *b) {
    return a->maxx > b->minx && a->minx < b->maxx &&
           a->maxy > b->miny && a->miny < b->maxy &&
           a->maxz > b->minz && a->minz < b->maxz;
}

static void flat_add_collision_box(FlatAABB *boxes, int *count, int max_boxes, const FlatAABB *query,
                                   float minx, float miny, float minz, float maxx, float maxy, float maxz) {
    if (*count >= max_boxes) return;
    FlatAABB b = { minx, miny, minz, maxx, maxy, maxz };
    if (!flat_aabb_intersects_aabb(query, &b)) return;
    boxes[(*count)++] = b;
}

/* Local coordinates shared by the collision and terrain meshes. */
static FlatAABB piston_box(int d,int head,int extended,int rod) {
    float inset=rod ? .375f : 0;
    float lo[]={inset,inset,inset}, hi[]={1-inset,1-inset,1-inset};
    int axis=d<2 ? 1 : d<4 ? 2 : 0;
    float back=rod ? -.25f : head ? .75f : 0;
    float front=rod || (!head && extended) ? .75f : 1;
    lo[axis]=(d&1) ? back : 1-front;
    hi[axis]=(d&1) ? front : 1-back;
    return (FlatAABB){lo[0],lo[1],lo[2],hi[0],hi[1],hi[2]};
}

/* Moving collision clips the advancing face to the destination cell.
   Entity displacement samples current progress, collision uses the prior tick. */
static FlatAABB piston_swept_box(const PistonMotion *p,float cut) {
    int d=p->dir;
    float dx=cut*piston_dx[d],dy=cut*piston_dy[d],dz=cut*piston_dz[d];
    return (FlatAABB){p->x-fminf(dx,0),p->y-fminf(dy,0),p->z-fminf(dz,0),
                      p->x+1-fmaxf(dx,0),p->y+1-fmaxf(dy,0),p->z+1-fmaxf(dz,0)};
}

static void flat_block_add_collision_boxes(int id, int x, int y, int z, int state, const FlatAABB *query, FlatAABB *boxes, int *count, int max_boxes) {
    if (id <= 0 || block_is_liquid(id) || id == BLOCK_WEB || id == BLOCK_LADDER) return;
    if (id==BLOCK_PISTON_MOVING) {
        PistonMotion *p=piston_at(x,y,z);
        if (!p) return;
        float prev=p->age==2 ? .5f : 0;
        FlatAABB box=piston_swept_box(p,p->extending ? 1-prev : prev);
        flat_add_collision_box(boxes,count,max_boxes,query,box.minx,box.miny,box.minz,
                               box.maxx,box.maxy,box.maxz);
        return;
    }
    if (piston_base(id) || id==BLOCK_PISTON_EXTENSION) {
        int head=id==BLOCK_PISTON_EXTENSION;
        for (int rod=0;rod<=head;rod++) {
            FlatAABB b=piston_box(state&7,head,state&8,rod);
            flat_add_collision_box(boxes,count,max_boxes,query,x+b.minx,y+b.miny,z+b.minz,
                                   x+b.maxx,y+b.maxy,z+b.maxz);
        }
        return;
    }
    if (block_is_door_id(id)) {
        int m = state;
        int lower_y = door_meta_is_upper(m) ? y - 1 : y;
        int lm = flat_get_meta(x, lower_y, z);
        int dir = door_collision_state_from_meta(lm);
        const float t = 3.0f / 16.0f;
        if (dir == 0) flat_add_collision_box(boxes, count, max_boxes, query, x, y, z, x + 1.0f, y + 1.0f, z + t);
        else if (dir == 1) flat_add_collision_box(boxes, count, max_boxes, query, x + 1.0f - t, y, z, x + 1.0f, y + 1.0f, z + 1.0f);
        else if (dir == 2) flat_add_collision_box(boxes, count, max_boxes, query, x, y, z + 1.0f - t, x + 1.0f, y + 1.0f, z + 1.0f);
        else flat_add_collision_box(boxes, count, max_boxes, query, x, y, z, x + t, y + 1.0f, z + 1.0f);
        return;
    }
    if (id == BLOCK_REDSTONE_REPEATER_OFF || id == BLOCK_REDSTONE_REPEATER_ON) {
        flat_add_collision_box(boxes,count,max_boxes,query,x,y,z,x+1,y+0.125f,z+1);
        return;
    }
    if (id == BLOCK_SLAB) {
        int top=(state&8)!=0;
        flat_add_collision_box(boxes,count,max_boxes,query,x,top?y+0.5f:(float)y,z,x+1.0f,top?y+1.0f:y+0.5f,z+1.0f);
        return;
    }
    if(id==BLOCK_FARMLAND){flat_add_collision_box(boxes,count,max_boxes,query,x,y,z,x+1.0f,y+0.9375f,z+1.0f);return;}
    if(id==BLOCK_BED){flat_add_collision_box(boxes,count,max_boxes,query,x,y,z,x+1.0f,y+0.5625f,z+1.0f);return;}
    if(id==BLOCK_SOUL_SAND){flat_add_collision_box(boxes,count,max_boxes,query,x,y,z,x+1.0f,y+0.875f,z+1.0f);return;}
    if(id==BLOCK_ENCHANTMENT_TABLE){flat_add_collision_box(boxes,count,max_boxes,query,x,y,z,x+1.0f,y+0.75f,z+1.0f);return;}
    if(id==BLOCK_CAKE){int bites=state&7;if(bites>6)bites=6;float x0=x+(1.0f+(float)bites*2.0f)/16.0f;flat_add_collision_box(boxes,count,max_boxes,query,x0,y,z+0.0625f,x+0.9375f,y+0.5f,z+0.9375f);return;}
    if(id==BLOCK_BREWING_STAND){flat_add_collision_box(boxes,count,max_boxes,query,x+0.4375f,y,z+0.4375f,x+0.5625f,y+0.875f,z+0.5625f);flat_add_collision_box(boxes,count,max_boxes,query,x,y,z,x+1.0f,y+0.125f,z+1.0f);return;}
    if (id == BLOCK_SNOW_LAYER) {
        int raw_meta=state,meta=raw_meta&7;
        float h=(raw_meta==15)?1.0f/16.0f:(float)meta/8.0f;
        if(h>0.0f)flat_add_collision_box(boxes,count,max_boxes,query,x,y,z,x+1.0f,y+h,z+1.0f);
        return;
    }
    if (id == BLOCK_CHEST) { flat_add_collision_box(boxes, count, max_boxes, query, x, y, z, x + 1, y + 1, z + 1); return; }
    if (id == BLOCK_CACTUS) { flat_add_collision_box(boxes, count, max_boxes, query, x + 1.0f/16.0f, y, z + 1.0f/16.0f, x + 15.0f/16.0f, y + 15.0f/16.0f, z + 15.0f/16.0f); return; }
    if (id == BLOCK_WOOD_STAIRS || id == BLOCK_COBBLE_STAIRS || id == BLOCK_BRICK_STAIRS || id == BLOCK_STONE_BRICK_STAIRS || id == BLOCK_NETHER_BRICK_STAIRS) {
        int meta=state,dir=meta&3,upside=(meta&4)!=0;
        float b0=upside?y+0.5f:(float)y,b1=upside?y+1.0f:y+0.5f;
        float p0=upside?(float)y:y+0.5f,p1=upside?y+0.5f:y+1.0f;
        flat_add_collision_box(boxes,count,max_boxes,query,x,b0,z,x+1.0f,b1,z+1.0f);
        if(dir==0)flat_add_collision_box(boxes,count,max_boxes,query,x+0.5f,p0,z,x+1.0f,p1,z+1.0f);
        else if(dir==1)flat_add_collision_box(boxes,count,max_boxes,query,x,p0,z,x+0.5f,p1,z+1.0f);
        else if(dir==2)flat_add_collision_box(boxes,count,max_boxes,query,x,p0,z+0.5f,x+1.0f,p1,z+1.0f);
        else flat_add_collision_box(boxes,count,max_boxes,query,x,p0,z,x+1.0f,p1,z+0.5f);
        return;
    }
    if (id == BLOCK_FENCE || id == BLOCK_NETHER_BRICK_FENCE) {
        flat_add_collision_box(boxes,count,max_boxes,query,x+0.375f,y,z+0.375f,x+0.625f,y+1.5f,z+0.625f);
        if(flat_block_is_solid(flat_get_block(x-1,y,z))||flat_get_block(x-1,y,z)==BLOCK_FENCE||flat_get_block(x-1,y,z)==BLOCK_NETHER_BRICK_FENCE)flat_add_collision_box(boxes,count,max_boxes,query,x,y,z+0.375f,x+0.5f,y+1.5f,z+0.625f);
        if(flat_block_is_solid(flat_get_block(x+1,y,z))||flat_get_block(x+1,y,z)==BLOCK_FENCE||flat_get_block(x+1,y,z)==BLOCK_NETHER_BRICK_FENCE)flat_add_collision_box(boxes,count,max_boxes,query,x+0.5f,y,z+0.375f,x+1.0f,y+1.5f,z+0.625f);
        if(flat_block_is_solid(flat_get_block(x,y,z-1))||flat_get_block(x,y,z-1)==BLOCK_FENCE||flat_get_block(x,y,z-1)==BLOCK_NETHER_BRICK_FENCE)flat_add_collision_box(boxes,count,max_boxes,query,x+0.375f,y,z,x+0.625f,y+1.5f,z+0.5f);
        if(flat_block_is_solid(flat_get_block(x,y,z+1))||flat_get_block(x,y,z+1)==BLOCK_FENCE||flat_get_block(x,y,z+1)==BLOCK_NETHER_BRICK_FENCE)flat_add_collision_box(boxes,count,max_boxes,query,x+0.375f,y,z+0.5f,x+0.625f,y+1.5f,z+1.0f);
        return;
    }
    if(id==BLOCK_FENCE_GATE){int meta=state;if(meta&4)return;if((meta&3)==0||(meta&3)==2)flat_add_collision_box(boxes,count,max_boxes,query,x,y,z+0.375f,x+1.0f,y+1.5f,z+0.625f);else flat_add_collision_box(boxes,count,max_boxes,query,x+0.375f,y,z,x+0.625f,y+1.5f,z+1.0f);return;}
    if(id==BLOCK_GLASS_PANE||id==BLOCK_IRON_BARS){
        flat_add_collision_box(boxes,count,max_boxes,query,x+0.4375f,y,z+0.4375f,x+0.5625f,y+1.0f,z+0.5625f);
        if(flat_block_occludes_for_support(flat_get_block(x-1,y,z))||flat_get_block(x-1,y,z)==id)flat_add_collision_box(boxes,count,max_boxes,query,x,y,z+0.4375f,x+0.5f,y+1.0f,z+0.5625f);
        if(flat_block_occludes_for_support(flat_get_block(x+1,y,z))||flat_get_block(x+1,y,z)==id)flat_add_collision_box(boxes,count,max_boxes,query,x+0.5f,y,z+0.4375f,x+1.0f,y+1.0f,z+0.5625f);
        if(flat_block_occludes_for_support(flat_get_block(x,y,z-1))||flat_get_block(x,y,z-1)==id)flat_add_collision_box(boxes,count,max_boxes,query,x+0.4375f,y,z,x+0.5625f,y+1.0f,z+0.5f);
        if(flat_block_occludes_for_support(flat_get_block(x,y,z+1))||flat_get_block(x,y,z+1)==id)flat_add_collision_box(boxes,count,max_boxes,query,x+0.4375f,y,z+0.5f,x+0.5625f,y+1.0f,z+1.0f);
        return;
    }
    if(id==BLOCK_LILY_PAD){flat_add_collision_box(boxes,count,max_boxes,query,x,y,z,x+1.0f,y+0.0625f,z+1.0f);return;}
    if(id==BLOCK_END_PORTAL_FRAME){flat_add_collision_box(boxes,count,max_boxes,query,x,y,z,x+1.0f,y+13.0f/16.0f,z+1.0f);return;}
    if(id==BLOCK_TRAPDOOR){int meta=state;const float t=3.0f/16.0f;if(meta&4){if((meta&3)==0)flat_add_collision_box(boxes,count,max_boxes,query,x,y,z+1.0f-t,x+1.0f,y+1.0f,z+1.0f);else if((meta&3)==1)flat_add_collision_box(boxes,count,max_boxes,query,x,y,z,x+1.0f,y+1.0f,z+t);else if((meta&3)==2)flat_add_collision_box(boxes,count,max_boxes,query,x+1.0f-t,y,z,x+1.0f,y+1.0f,z+1.0f);else flat_add_collision_box(boxes,count,max_boxes,query,x,y,z,x+t,y+1.0f,z+1.0f);}else{float y0=(meta&8)?y+1.0f-t:(float)y;flat_add_collision_box(boxes,count,max_boxes,query,x,y0,z,x+1.0f,y0+t,z+1.0f);}return;}
    if(id==BLOCK_CAULDRON){flat_add_collision_box(boxes,count,max_boxes,query,x,y,z,x+1.0f,y+0.3125f,z+1.0f);flat_add_collision_box(boxes,count,max_boxes,query,x,y,z,x+0.125f,y+1.0f,z+1.0f);flat_add_collision_box(boxes,count,max_boxes,query,x+0.875f,y,z,x+1.0f,y+1.0f,z+1.0f);flat_add_collision_box(boxes,count,max_boxes,query,x,y,z,x+1.0f,y+1.0f,z+0.125f);flat_add_collision_box(boxes,count,max_boxes,query,x,y,z+0.875f,x+1.0f,y+1.0f,z+1.0f);return;}
    if (flat_block_is_solid(id)) flat_add_collision_box(boxes, count, max_boxes, query, x, y, z, x + 1.0f, y + 1.0f, z + 1.0f);
}

static int flat_get_collision_boxes(const FlatAABB *query, FlatAABB *boxes, int max_boxes) {
    int count = 0;
    int x0 = (int)floorf(query->minx);
    int x1 = (int)floorf(query->maxx + 1.0f);
    int y0 = (int)floorf(query->miny);
    int y1 = (int)floorf(query->maxy + 1.0f);
    int z0 = (int)floorf(query->minz);
    int z1 = (int)floorf(query->maxz + 1.0f);
    for (int x = x0; x < x1; ++x) {
        for (int z = z0; z < z1; ++z) {
            for (int y = y0 - 1; y < y1; ++y) {
                int id = flat_get_block(x,y,z);
                if (id) flat_block_add_collision_boxes(id,x,y,z,flat_get_meta(x,y,z),query,boxes,&count,max_boxes);
            }
        }
    }
    return count;
}

/* Keep dynamic hulls out of terrain-only queries (placement, AI maps,
   lighting) and add them to movement sweeps only. */
static int movement_boxes(const FlatAABB *query, FlatAABB *boxes, int capacity, const FlatVehicle *self) {
    int count=flat_get_collision_boxes(query,boxes,capacity);
    if (g_mp_connected) return count;
    for (int i=0;i<MAX_VEHICLE_ENTITIES;++i) {
        const FlatVehicle *v=&g_vehicles[i];
        if (!v->active || v==self || v->type!=FLAT_VEHICLE_BOAT) continue;
        flat_add_collision_box(boxes,&count,capacity,query,v->x-.75f,v->y-.3f,v->z-.75f,
                               v->x+.75f,v->y+.3f,v->z+.75f);
    }
    if (self && self->type==FLAT_VEHICLE_BOAT) {
        if (self!=g_ridden_boat && !g_player_dead)
            flat_add_collision_box(boxes,&count,capacity,query,g_player_x-.3f,g_player_y-1.62f,g_player_z-.3f,
                                   g_player_x+.3f,g_player_y+.18f,g_player_z+.3f);
        for (int i=0;i<MAX_PASSIVE_MOBS && count<capacity;++i) {
            const PassiveMob *m=&g_passive_mobs[i];
            if (!m->active || m->death_time) continue;
            float w=m->width*.5f;
            flat_add_collision_box(boxes,&count,capacity,query,m->x-w,m->y,m->z-w,m->x+w,m->y+m->height,m->z+w);
        }
    }
    return count;
}

static int flat_player_has_sneak_support(float x, float eye, float z) {
    float feet = eye - 1.62f;
    FlatAABB query = {x-.30f,feet-1.f+.001f,z-.30f,x+.30f,feet+.80f-.001f,z+.30f}, support;
    flat_world_map_enter();
    int found = flat_get_collision_boxes(&query,&support,1);
    flat_world_map_leave();
    return found > 0;
}

static float aabb_clip_x(const FlatAABB *b, const FlatAABB *a, float dx) {
    if (a->maxy <= b->miny || a->miny >= b->maxy || a->maxz <= b->minz || a->minz >= b->maxz) return dx;
    if (dx > 0.0f && a->maxx <= b->minx) { float v = b->minx - a->maxx; if (v < dx) dx = v; }
    if (dx < 0.0f && a->minx >= b->maxx) { float v = b->maxx - a->minx; if (v > dx) dx = v; }
    return dx;
}
static float aabb_clip_y(const FlatAABB *b, const FlatAABB *a, float dy) {
    if (a->maxx <= b->minx || a->minx >= b->maxx || a->maxz <= b->minz || a->minz >= b->maxz) return dy;
    if (dy > 0.0f && a->maxy <= b->miny) { float v = b->miny - a->maxy; if (v < dy) dy = v; }
    if (dy < 0.0f && a->miny >= b->maxy) { float v = b->maxy - a->miny; if (v > dy) dy = v; }
    return dy;
}
static float aabb_clip_z(const FlatAABB *b, const FlatAABB *a, float dz) {
    if (a->maxx <= b->minx || a->minx >= b->maxx || a->maxy <= b->miny || a->miny >= b->maxy) return dz;
    if (dz > 0.0f && a->maxz <= b->minz) { float v = b->minz - a->maxz; if (v < dz) dz = v; }
    if (dz < 0.0f && a->minz >= b->maxz) { float v = b->maxz - a->minz; if (v > dz) dz = v; }
    return dz;
}

static void aabb_offset(FlatAABB *a, float dx, float dy, float dz) {
    a->minx += dx; a->maxx += dx;
    a->miny += dy; a->maxy += dy;
    a->minz += dz; a->maxz += dz;
}

static int flat_entity_push_out_025(float *x, float *y, float *z, float *mx, float *my, float *mz) {
    int bx = (int)floorf(*x), by = (int)floorf(*y), bz = (int)floorf(*z);
    if (!flat_block_is_solid(flat_get_block(bx, by, bz)) || !flat_item_aabb_collides(*x, *y, *z)) return 0;
    float fx = *x - (float)bx, fy = *y - (float)by, fz = *z - (float)bz;
    int best = -1;
    float d = 999.0f;
#define PEX_PUSH_FACE(face, dist, nx, ny, nz) do {     int tx = bx + (nx), ty = by + (ny), tz = bz + (nz);     if (!flat_block_is_solid(flat_get_block(tx, ty, tz)) && (dist) < d) { d=(dist); best=(face); } } while (0)
    PEX_PUSH_FACE(0, fx, -1, 0, 0);
    PEX_PUSH_FACE(1, 1.0f-fx, 1, 0, 0);
    PEX_PUSH_FACE(2, fy, 0, -1, 0);
    PEX_PUSH_FACE(3, 1.0f-fy, 0, 1, 0);
    PEX_PUSH_FACE(4, fz, 0, 0, -1);
    PEX_PUSH_FACE(5, 1.0f-fz, 0, 0, 1);
#undef PEX_PUSH_FACE
    float kick = 0.10f + pex_rand_float01() * 0.20f;
    switch (best) {
        case 0: *mx = -kick; break; case 1: *mx = kick; break;
        case 2: *my = -kick; break; case 3: *my = kick; break;
        case 4: *mz = -kick; break; case 5: *mz = kick; break;
        default: return 0;
    }
    return 1;
}

static void dropped_item_move_entity(FlatDroppedItem *e, float dx, float dy, float dz) {
    FlatAABB box = { e->x - 0.125f, e->y - 0.125f, e->z - 0.125f, e->x + 0.125f, e->y + 0.125f, e->z + 0.125f };
    FlatAABB sweep = box;
    if (dx < 0) sweep.minx += dx; else sweep.maxx += dx;
    if (dy < 0) sweep.miny += dy; else sweep.maxy += dy;
    if (dz < 0) sweep.minz += dz; else sweep.maxz += dz;
    FlatAABB boxes[128];
    int n = movement_boxes(&sweep, boxes, 128, NULL);
    float odx = dx, ody = dy, odz = dz;
    for (int i = 0; i < n; ++i) dy = aabb_clip_y(&boxes[i], &box, dy);
    aabb_offset(&box, 0.0f, dy, 0.0f);
    for (int i = 0; i < n; ++i) dx = aabb_clip_x(&boxes[i], &box, dx);
    aabb_offset(&box, dx, 0.0f, 0.0f);
    for (int i = 0; i < n; ++i) dz = aabb_clip_z(&boxes[i], &box, dz);
    aabb_offset(&box, 0.0f, 0.0f, dz);
    e->x = (box.minx + box.maxx) * 0.5f;
    e->y = (box.miny + box.maxy) * 0.5f;
    e->z = (box.minz + box.maxz) * 0.5f;
    e->on_ground = (ody != dy && ody < 0.0f) ? 1 : 0;
    if (odx != dx) e->mx = 0.0f;
    if (ody != dy) e->my = 0.0f;
    if (odz != dz) e->mz = 0.0f;
}

static void inventory_reset(void) {
    memset(g_inventory, 0, sizeof(g_inventory));
    memset(g_armor_inventory, 0, sizeof(g_armor_inventory));
    armor_sync_player_armor();
    g_player_damage_remainder = 0;
    memset(g_craft_grid, 0, sizeof(g_craft_grid));
    memset(g_workbench_grid, 0, sizeof(g_workbench_grid));
    memset(g_chest_slots, 0, sizeof(g_chest_slots));
    g_legacy_global_chest_pending = 0;
    chest_clear_all_tiles();
    furnace_clear_all_tiles();
    stack_clear(&g_carried_stack);

    if (player_is_creative()) {
        g_inventory[0] = make_stack(BLOCK_STONE, 64, 0);
        g_inventory[1] = make_stack(BLOCK_GRASS, 64, 0);
        g_inventory[2] = make_stack(BLOCK_PLANKS, 64, 0);
        g_inventory[3] = make_stack(BLOCK_GLASS, 64, 0);
        g_inventory[4] = make_stack(BLOCK_TORCH, 64, 0);
        g_inventory[5] = make_stack(BLOCK_CHEST, 64, 0);
        g_inventory[6] = make_stack(ITEM_PICKAXE_DIAMOND, 1, 0);
        g_inventory[7] = make_stack(ITEM_BUCKET_WATER, 1, 0);
        g_inventory[8] = make_stack(ITEM_BUCKET_LAVA, 1, 0);
        g_equipped_item = g_inventory[g_selected_hotbar_slot];
        g_equipped_slot = g_selected_hotbar_slot;
        g_equipped_progress = g_prev_equipped_progress = 1.0f;
        return;
    }

    if (g_world_type != PEX_WORLD_DEBUG || g_mp_connected) {
        stack_clear(&g_equipped_item);
        g_equipped_slot = g_selected_hotbar_slot;
        g_equipped_progress = g_prev_equipped_progress = 1.0f;
        return;
    }

    /* Start hotbar stone tool set. Only the stone shovel gets the dirt/grass
       mining boost; sword/pickaxe/axe are added as usable visible items only. */
    g_inventory[0] = make_stack(ITEM_STONE_SWORD, 1, 0);
    g_inventory[1] = make_stack(ITEM_STONE_PICKAXE, 1, 0);
    g_inventory[2] = make_stack(ITEM_STONE_AXE, 1, 0);
    g_inventory[3] = make_stack(ITEM_STONE_SHOVEL, 1, 0);
    g_inventory[4] = make_stack(BLOCK_GRASS, 64, 0);
    g_inventory[5] = make_stack(BLOCK_LOG, 64, 0);
    g_inventory[6] = make_stack(BLOCK_TORCH, 64, 0);

    /* Keep the earlier requested reserve of 10 stone shovels in the main inventory. */
    for (int i = 0; i < 10; i++) {
        g_inventory[9 + i] = make_stack(ITEM_STONE_SHOVEL, 1, 0);
    }

    /* One starter stack of stone in main inventory, not hotbar. Stone drops cobblestone. */
    g_inventory[19] = make_stack(BLOCK_STONE, 64, 0);
    g_inventory[20] = make_stack(BLOCK_FURNACE, 1, 0); /* test furnace for prepared furnace UI */
    g_inventory[21] = make_stack(BLOCK_SAND, 64, 0);
    g_inventory[22] = make_stack(BLOCK_GRAVEL, 64, 0);
    g_inventory[23] = make_stack(BLOCK_CHEST, 1, 0);
    g_inventory[24] = make_stack(ITEM_BUCKET_EMPTY, 1, 0); /* passive mob test: cow milking */
    g_inventory[25] = make_stack(ITEM_SADDLE, 1, 0);       /* passive mob test: pig saddle */
    g_equipped_item = g_inventory[g_selected_hotbar_slot];
    g_equipped_slot = g_selected_hotbar_slot;
    g_equipped_progress = g_prev_equipped_progress = 1.0f;
}

static int inventory_add_stack(ItemStack st) {
    if (stack_empty(&st)) return 1;
    for (int i = 0; i < 36 && st.count > 0; i++) {
        if (stack_same_item(&g_inventory[i], &st) && g_inventory[i].count < stack_limit_for_id(st.id)) {
            int room = stack_limit_for_id(st.id) - g_inventory[i].count;
            int move = st.count < room ? st.count : room;
            g_inventory[i].count += move;
            g_inventory[i].pop_time = 5;
            st.count -= move;
        }
    }
    for (int i = 0; i < 36 && st.count > 0; i++) {
        if (stack_empty(&g_inventory[i])) {
            int move = st.count < stack_limit_for_id(st.id) ? st.count : stack_limit_for_id(st.id);
            g_inventory[i] = st;
            g_inventory[i].count = move;
            g_inventory[i].pop_time = 5;
            st.count -= move;
        }
    }
    return st.count <= 0;
}

/* Java InventoryPlayer.addItemStackToInventory mutates the source stack.  EntityItem
   therefore keeps only the remainder when the inventory has partial room. */
static int inventory_add_stack_partial(ItemStack *st) {
    if (!st || stack_empty(st)) return 0;
    int before = st->count;
    for (int i = 0; i < 36 && st->count > 0; ++i) {
        if (stack_same_item(&g_inventory[i], st) && g_inventory[i].count < stack_limit_for_id(st->id)) {
            int room = stack_limit_for_id(st->id) - g_inventory[i].count;
            int move = st->count < room ? st->count : room;
            g_inventory[i].count += move;
            g_inventory[i].pop_time = 5;
            st->count -= move;
        }
    }
    for (int i = 0; i < 36 && st->count > 0; ++i) {
        if (stack_empty(&g_inventory[i])) {
            int move = st->count < stack_limit_for_id(st->id) ? st->count : stack_limit_for_id(st->id);
            g_inventory[i] = *st;
            g_inventory[i].count = move;
            g_inventory[i].pop_time = 5;
            st->count -= move;
        }
    }
    if (st->count <= 0) stack_clear(st);
    else if (st->count == before && player_is_creative()) stack_clear(st);
    return before - (st->count > 0 ? st->count : 0);
}

static int dear_memories_text_matches(const char *text) {
    if (!text) return 0;
    while (*text == ' ' || *text == '\t' || *text == '\r' || *text == '\n') ++text;
    char buf[64];
    snprintf(buf, sizeof(buf), "%s", text);
    size_t len = strlen(buf);
    while (len > 0 && (buf[len - 1] == ' ' || buf[len - 1] == '\t' || buf[len - 1] == '\r' || buf[len - 1] == '\n')) buf[--len] = 0;
    return strcmp(buf, "Dear Memories") == 0;
}

static int dear_memories_try_trigger(const char *text) {
    if (!dear_memories_text_matches(text)) return 0;
    if (g_mp_connected || pex_net_is_connecting()) return 0;
    if (g_resource_pack_cache_revision != 0) return 1;

    ItemStack book = make_stack(ITEM_BOOK, 1, PEX_DEAR_MEMORIES_BOOK_DAMAGE);
    if (!inventory_add_stack(book)) return 1;
    g_resource_pack_cache_revision = 1;
    save_options();
    g_save_dirty = 1;
    return 1;
}

static int dear_memories_use_book(ItemStack *held) {
    if (g_mp_connected || pex_net_is_connecting()) return 0;
    if (!stack_is_dear_memories_book(held)) return 0;

    hud_add_chat("It was a fun time. Time flied so fast");
    hud_add_chat("i couldnt even ask his name, but does");
    hud_add_chat("it matter? did it matter at all? he");
    hud_add_chat("was gonna leave someday anyway. but if");
    hud_add_chat("you ever decided to read this, remember");
    hud_add_chat("me, so i wouldnt be your forgotten");
    hud_add_chat("memories.");
    hud_add_chat(" ");
    hud_add_chat("With love,");
    hud_add_chat("Dear Memories");

    held->count--;
    if (held->count <= 0) stack_clear(held);
    g_resource_pack_cache_revision = 2;
    save_options();
    g_save_dirty = 1;
    restart_hand_swing();
    return 1;
}

static void inventory_tick(void) {
    for (int i = 0; i < 36; i++) if (g_inventory[i].pop_time > 0) g_inventory[i].pop_time--;
}

static void player_look_vector(float *dx, float *dy, float *dz) {
    float yaw = g_player_yaw * (float)M_PI / 180.0f;
    float pitch = g_player_pitch * (float)M_PI / 180.0f;
    float cp = cosf(pitch);
    *dx = -sinf(yaw) * cp;
    *dy = -sinf(pitch);
    *dz =  cosf(yaw) * cp;
}

static void pex_touch_aware_look_vector(float *dx, float *dy, float *dz) {
#ifdef PEX_PLATFORM_ANDROID
    if (g_android_touch_pick_active) {
        *dx = g_android_touch_ray_dx;
        *dy = g_android_touch_ray_dy;
        *dz = g_android_touch_ray_dz;
        return;
    }
#endif
    player_look_vector(dx, dy, dz);
}

static int spawn_item_stack(float x, float y, float z, ItemStack st, int random_spread) {
    if (stack_empty(&st)) return 0;
    int slot = -1;
    for (int i = 0; i < MAX_DROP_ENTITIES; i++) if (!g_drops[i].active) { slot = i; break; }
    FlatDroppedItem *e;
    if (slot >= 0) e = &g_drops[slot];
    else {
        /* Voluntary tosses can simply stay in the player's hand. */
        if (!random_spread || g_mp_connected || !reserve_pending_drops(g_pending_drop_count+1)) return 0;
        e = &g_pending_drops[g_pending_drop_count++];
    }
    memset(e, 0, sizeof(*e));
    e->active = 1;
    e->stack = st;
    e->x = e->prev_x = x;
    e->y = e->prev_y = y;
    e->z = e->prev_z = z;
    e->rot = pex_rand_float01() * (float)M_PI * 2.0f;
    e->pickup_delay = random_spread ? 10 : 40;
    e->health = 5;
    g_save_dirty = 1;
    if (random_spread) {
        e->mx = ((float)rand() / (float)RAND_MAX) * 0.2f - 0.1f;
        e->my = 0.2f;
        e->mz = ((float)rand() / (float)RAND_MAX) * 0.2f - 0.1f;
    } else {
        float lx, ly, lz;
        pex_touch_aware_look_vector(&lx, &ly, &lz);
        float angle = pex_rand_float01() * 2.0f * (float)M_PI;
        float spread = pex_rand_float01() * 0.02f;
        e->mx = lx * 0.3f + cosf(angle) * spread;
        e->my = 0.1f + ly * 0.3f + (pex_rand_float01() - pex_rand_float01()) * 0.1f;
        e->mz = lz * 0.3f + sinf(angle) * spread;
    }
    return 1;
}


static int chest_find_tile(int x, int y, int z) {
    for (int i = 0; i < MAX_CHEST_TILES; i++) {
        if (g_chest_tiles[i].active && g_chest_tiles[i].x == x && g_chest_tiles[i].y == y && g_chest_tiles[i].z == z) return i;
    }
    return -1;
}

static int chest_slots_have_items(const ItemStack *slots, int n) {
    for (int i = 0; i < n; i++) if (!stack_empty(&slots[i])) return 1;
    return 0;
}

static int generated_chest_fill(ChestTile *ct,int kind) {
    int x=ct->x,y=ct->y,z=ct->z,cx=wg_floor_div16(x),cz=wg_floor_div16(z);
    if (kind==LOOT_DUNGEON || g_java_terrain>=2) {
        /* Replay population once on first use to recover the exact loot RNG
           without sharing mutable tile arrays with generation workers. */
        DungeonQuery q={.x=x,.y=y,.z=z};
        unsigned char *blocks=malloc(FLAT_CHUNK_BLOCK_COUNT);
        if (!blocks) return 0;
        generate_chunk_with_loot(cx,cz,blocks,NULL,1,g_world_seed,NULL,PEX_DIM_OVERWORLD,&q);
        free(blocks);
        if (!q.found) return 0;
        for (int i=0;i<27;i++) if (q.slots[i].id)
            ct->slots[i]=make_stack(q.slots[i].id,q.slots[i].count,q.slots[i].damage);
    } else {
#if !(defined(PEX_PLATFORM_PSP) && defined(PEX_PSP_MULTIPLAYER_ONLY) && PEX_PSP_MULTIPLAYER_ONLY)
        WorldgenLootItem loot[16];
        int n=worldgen_make_loot(kind==LOOT_SMITH ? 4 : kind==LOOT_MINE ? 2 : 1,g_world_seed,cx,cz,x,y,z,loot);
        for (int i=0;i<n;i++) ct->slots[loot[i].slot]=make_stack(loot[i].id,loot[i].count,loot[i].damage);
#endif
    }
    g_save_dirty=1;
    return 1;
}

static int chest_alloc_tile(int x, int y, int z) {
    int existing = chest_find_tile(x, y, z);
    if (existing >= 0) return existing;

    int free_i = -1;
    for (int i = 0; i < MAX_CHEST_TILES; i++) {
        if (!g_chest_tiles[i].active) { free_i = i; break; }
    }
    if (free_i < 0) return -1;

    ChestTile *ct = &g_chest_tiles[free_i];
    memset(&g_chest_lids[free_i], 0, sizeof(ChestLid));
    memset(ct, 0, sizeof(*ct));
    ct->active = 1;
    ct->x = x; ct->y = y; ct->z = z;
    flat_mark_sections_dirty_near_block(x, y, z);

    /* One-time rescue path for worlds saved by the old broken global chest
       implementation.  It had no coordinates, so the first real chest opened
       after upgrading receives that old inventory instead of silently losing it. */
    if (flat_get_block(x,y,z)==BLOCK_CHEST && g_legacy_global_chest_pending && !chest_slots_have_items(ct->slots, 27)) {
        memcpy(ct->slots, g_chest_slots, sizeof(ct->slots));
        memset(g_chest_slots, 0, sizeof(g_chest_slots));
        g_legacy_global_chest_pending = 0;
        g_save_dirty = 1;
    }
    else if (!g_mp_connected && flat_get_block(x,y,z)==BLOCK_CHEST) {
        int kind=flat_get_meta(x,y,z);
        if (kind>=LOOT_DUNGEON && kind<=LOOT_CROSS && !generated_chest_fill(ct,kind)) {
            ct->active=0;
            return -1;
        }
    }
    return free_i;
}

static void chest_tick_lids(void) {
    for (int i = 0; i < MAX_CHEST_TILES; ++i) {
        ChestLid *lid = &g_chest_lids[i];
        int open = g_screen == SCREEN_CHEST && g_open_chest_rows>=3 && g_open_chest_count > 0 &&
                   g_open_chest_indices[0] == i;
        lid->prev = lid->current;
        if (!open && lid->current == 0) continue;
        ChestTile *ct = &g_chest_tiles[i];
        if (!ct->active) { lid->prev = lid->current = 0; continue; }
        lid->current = open ? fminf(1, lid->prev + .1f) : fmaxf(0, lid->prev - .1f);
        if ((open && lid->prev == 0) || (lid->prev >= .5f && lid->current < .5f)) {
            float x = ct->x + .5f, z = ct->z + .5f;
            if (flat_get_block(ct->x+1,ct->y,ct->z) == BLOCK_CHEST) x += .5f;
            if (flat_get_block(ct->x,ct->y,ct->z+1) == BLOCK_CHEST) z += .5f;
            pex_sound_play_at(open ? "random.chestopen" : "random.chestclosed",
                              x, ct->y + .5f, z, .5f, .9f + .1f * pex_rand_float01());
        }
    }
}

static float chest_lid_angle(int i, float partial) {
    ChestLid lid = g_chest_lids[i];
    float remaining = 1 - (lid.prev + (lid.current - lid.prev) * partial);
    return -90.f * (1 - remaining * remaining * remaining);
}

static void chest_clear_all_tiles(void) {
    memset(dispenser_due,0,sizeof(dispenser_due));
    memset(dispenser_powered,0,sizeof(dispenser_powered));
    memset(g_chest_lids, 0, sizeof(g_chest_lids));
    memset(g_chest_tiles, 0, sizeof(g_chest_tiles));
    g_open_chest_indices[0] = g_open_chest_indices[1] = -1;
    g_open_chest_count = 0;
    g_open_chest_rows = 3;
    snprintf(g_open_chest_title, sizeof(g_open_chest_title), "Chest");
}

static void chest_close_open_inventory(void) {
    g_open_chest_indices[0] = g_open_chest_indices[1] = -1;
    g_open_chest_count = 0;
    g_open_chest_rows = 3;
    snprintf(g_open_chest_title, sizeof(g_open_chest_title), "Chest");
}

static void chest_remove_tile_index(int idx) {
    if (idx < 0 || idx >= MAX_CHEST_TILES) return;
    dispenser_due[idx]=dispenser_powered[idx]=0;
    memset(&g_chest_tiles[idx], 0, sizeof(g_chest_tiles[idx]));
    for (int i = 0; i < 2; i++) {
        if (g_open_chest_indices[i] == idx) chest_close_open_inventory();
    }
    g_save_dirty = 1;
}

static int flat_block_blocks_chest(int id) {
    return flat_block_blocks_snow(id);
}

static int chest_neighbor_count_at(int x, int y, int z) {
    int n = 0;
    if (flat_get_block(x - 1, y, z) == BLOCK_CHEST) n++;
    if (flat_get_block(x + 1, y, z) == BLOCK_CHEST) n++;
    if (flat_get_block(x, y, z - 1) == BLOCK_CHEST) n++;
    if (flat_get_block(x, y, z + 1) == BLOCK_CHEST) n++;
    return n;
}

static int chest_has_neighbor_chest(int x, int y, int z) {
    if (flat_get_block(x, y, z) != BLOCK_CHEST) return 0;
    return chest_neighbor_count_at(x, y, z) > 0;
}

static int chest_can_place_at(int x, int y, int z) {
    int neighbors = chest_neighbor_count_at(x, y, z);
    if (neighbors > 1) return 0;
    if (chest_has_neighbor_chest(x - 1, y, z)) return 0;
    if (chest_has_neighbor_chest(x + 1, y, z)) return 0;
    if (chest_has_neighbor_chest(x, y, z - 1)) return 0;
    if (chest_has_neighbor_chest(x, y, z + 1)) return 0;
    return 1;
}

static int chest_blocked_above(int x, int y, int z) {
    if (y >= FLAT_WORLD_Y_MAX) return 0;
    return flat_block_blocks_chest(flat_get_block(x, y + 1, z));
}

static int chest_open_at(int x, int y, int z) {
    if (flat_get_block(x, y, z) != BLOCK_CHEST) return 0;
    if (chest_blocked_above(x, y, z)) return 1;
    if (flat_get_block(x - 1, y, z) == BLOCK_CHEST && chest_blocked_above(x - 1, y, z)) return 1;
    if (flat_get_block(x + 1, y, z) == BLOCK_CHEST && chest_blocked_above(x + 1, y, z)) return 1;
    if (flat_get_block(x, y, z - 1) == BLOCK_CHEST && chest_blocked_above(x, y, z - 1)) return 1;
    if (flat_get_block(x, y, z + 1) == BLOCK_CHEST && chest_blocked_above(x, y, z + 1)) return 1;

    int self = chest_alloc_tile(x, y, z);
    if (self < 0) return 1;
    g_open_chest_indices[0] = self;
    g_open_chest_indices[1] = -1;
    g_open_chest_count = 1;
    g_open_chest_rows = 3;
    snprintf(g_open_chest_title, sizeof(g_open_chest_title), "Chest");

    int other = -1;
    if (flat_get_block(x - 1, y, z) == BLOCK_CHEST) {
        other = chest_alloc_tile(x - 1, y, z);
        g_open_chest_indices[0] = other;
        g_open_chest_indices[1] = self;
    } else if (flat_get_block(x + 1, y, z) == BLOCK_CHEST) {
        other = chest_alloc_tile(x + 1, y, z);
        g_open_chest_indices[0] = self;
        g_open_chest_indices[1] = other;
    } else if (flat_get_block(x, y, z - 1) == BLOCK_CHEST) {
        other = chest_alloc_tile(x, y, z - 1);
        g_open_chest_indices[0] = other;
        g_open_chest_indices[1] = self;
    } else if (flat_get_block(x, y, z + 1) == BLOCK_CHEST) {
        other = chest_alloc_tile(x, y, z + 1);
        g_open_chest_indices[0] = self;
        g_open_chest_indices[1] = other;
    }

    if (other >= 0) {
        g_open_chest_count = 2;
        g_open_chest_rows = 6;
        snprintf(g_open_chest_title, sizeof(g_open_chest_title), "Large chest");
    }

    set_screen(SCREEN_CHEST);
    if (g_mp_connected) pex_net_send_chest_open();
    return 1;
}

/* Shared local container storage. The stand has three single-bottle
   slots and one ingredient slot, with no fuel slot in this version. */
static int brewing_open(void) {
    return !g_mp_connected && g_screen==SCREEN_CHEST && g_open_chest_rows==2;
}

static int brewing_slot_x(int n) { return n==3 ? 79 : 56+23*n; }
static int brewing_slot_y(int n) { return n==3 ? 17 : n==1 ? 53 : 46; }

static int brewing_result(int damage,int ingredient) {
    /* PotionHelper ingredient bit operations, including the &4 and &13 gates. */
    int base=0;
    switch(ingredient) {
        case ITEM_NETHER_WART: return damage|16;
        case ITEM_REDSTONE: return (damage&~160)|64;
        case ITEM_GLOWSTONE_DUST: return (damage&~192)|32;
        case ITEM_GUNPOWDER: return damage&8192 ? (damage|16384)&~8192 : 0;
        case ITEM_FERMENTED_SPIDER_EYE: return (damage&~17)|8200;
        case ITEM_GHAST_TEAR: base=1; break;
        case ITEM_SUGAR: base=2; break;
        case ITEM_MAGMA_CREAM: base=3; break;
        case ITEM_SPIDER_EYE: base=4; break;
        case ITEM_SPECKLED_MELON: base=5; break;
        case ITEM_BLAZE_POWDER: base=9; break;
        default: return -1;
    }
    return 8192 | ((damage&16) ? (damage&~31)|base : 0);
}

static int chest_open_slot_count(void) {
    if (brewing_open()) return 4;
    int java_slots = pex_java47_open_container_slot_count();
    if (java_slots > 0) return java_slots;
    if (!g_mp_connected && g_open_chest_rows==1 && g_open_chest_count==1) return 9;
    return g_open_chest_count * 27;
}

static ItemStack *chest_get_open_slot_ptr(int local_slot) {
    ItemStack *java_slot = pex_java47_get_open_container_slot(local_slot);
    if (java_slot) return java_slot;
    if (local_slot < 0 || local_slot >= chest_open_slot_count()) return NULL;
    int chest_part = local_slot / 27;
    int slot = local_slot % 27;
    int idx = g_open_chest_indices[chest_part];
    if (idx < 0 || idx >= MAX_CHEST_TILES || !g_chest_tiles[idx].active) return NULL;
    return &g_chest_tiles[idx].slots[slot];
}

static void chest_spawn_stack_like_java(int x, int y, int z, ItemStack st) {
    if (stack_empty(&st)) return;
    float ox = ((float)rand() / (float)RAND_MAX) * 0.8f + 0.1f;
    float oy = ((float)rand() / (float)RAND_MAX) * 0.8f + 0.1f;
    float oz = ((float)rand() / (float)RAND_MAX) * 0.8f + 0.1f;
    int left = st.count;
    while (left > 0) {
        int take = (rand() % 21) + 10;
        if (take > left) take = left;
        left -= take;
        st.count = take;
        spawn_item_stack((float)x + ox, (float)y + oy, (float)z + oz, st, 1);
    }
}

static void chest_drop_contents(int x, int y, int z) {
    int idx = chest_find_tile(x, y, z);
    if (idx<0 && flat_get_block(x,y,z)==BLOCK_CHEST && flat_get_meta(x,y,z)>=LOOT_DUNGEON)
        idx=chest_alloc_tile(x,y,z);
    if (idx >= 0) {
        ChestTile *ct = &g_chest_tiles[idx];
        for (int i = 0; i < 27; i++) {
            if (!stack_empty(&ct->slots[i])) {
                chest_spawn_stack_like_java(x, y, z, ct->slots[i]);
                stack_clear(&ct->slots[i]);
            }
        }
        chest_remove_tile_index(idx);
    }
}


static int furnace_find_tile(int x, int y, int z) {
    for (int i = 0; i < MAX_FURNACE_TILES; i++) {
        if (g_furnace_tiles[i].active && g_furnace_tiles[i].x == x && g_furnace_tiles[i].y == y && g_furnace_tiles[i].z == z) return i;
    }
    return -1;
}

static int furnace_alloc_tile(int x, int y, int z) {
    int existing = furnace_find_tile(x, y, z);
    if (existing >= 0) return existing;

    int free_i = -1;
    for (int i = 0; i < MAX_FURNACE_TILES; i++) {
        if (!g_furnace_tiles[i].active) { free_i = i; break; }
    }
    if (free_i < 0) return -1;

    FurnaceTile *ft = &g_furnace_tiles[free_i];
    memset(ft, 0, sizeof(*ft));
    ft->active = 1;
    ft->x = x; ft->y = y; ft->z = z;
    return free_i;
}

static void furnace_clear_all_tiles(void) {
    memset(g_furnace_tiles, 0, sizeof(g_furnace_tiles));
    g_open_furnace_index = -1;
}

static void furnace_close_open_inventory(void) {
    g_open_furnace_index = -1;
}

static FurnaceTile *furnace_open_tile(void) {
    if (g_open_furnace_index < 0 || g_open_furnace_index >= MAX_FURNACE_TILES) return NULL;
    if (!g_furnace_tiles[g_open_furnace_index].active) return NULL;
    return &g_furnace_tiles[g_open_furnace_index];
}

static ItemStack *furnace_get_slot_ptr(int local_slot) {
    FurnaceTile *ft = furnace_open_tile();
    if (!ft || local_slot < 0 || local_slot >= 3) return NULL;
    return &ft->slots[local_slot];
}

static void furnace_remove_tile_index(int idx) {
    if (idx < 0 || idx >= MAX_FURNACE_TILES) return;
    memset(&g_furnace_tiles[idx], 0, sizeof(g_furnace_tiles[idx]));
    if (g_open_furnace_index == idx) furnace_close_open_inventory();
    g_save_dirty = 1;
}

static int furnace_smelting_result(int id) {
    if (id == BLOCK_IRON_ORE) return ITEM_INGOT_IRON;
    if (id == BLOCK_GOLD_ORE) return ITEM_INGOT_GOLD;
    if (id == BLOCK_DIAMOND_ORE) return ITEM_DIAMOND;
    if (id == BLOCK_SAND) return BLOCK_GLASS;
    if (id == ITEM_PORK_RAW) return ITEM_PORK_COOKED;
    if (id == ITEM_BEEF_RAW) return ITEM_BEEF_COOKED;
    if (id == ITEM_CHICKEN_RAW) return ITEM_CHICKEN_COOKED;
    if (id == ITEM_FISH_RAW) return ITEM_FISH_COOKED;
    if (id == BLOCK_COBBLESTONE) return BLOCK_STONE;
    if (id == ITEM_CLAY) return ITEM_BRICK;
    if (id == BLOCK_LOG || id == BLOCK_COAL_ORE) return ITEM_COAL;
    if (id == BLOCK_CACTUS || id == BLOCK_LAPIS_ORE) return ITEM_DYE_POWDER;
    if (id == BLOCK_REDSTONE_ORE) return ITEM_REDSTONE;
    return -1;
}

static ItemStack furnace_output(int id) {
    int meta = id == BLOCK_LOG ? 1 : id == BLOCK_CACTUS ? 2 : id == BLOCK_LAPIS_ORE ? 4 : 0;
    int result = furnace_smelting_result(id);
    return result < 0 ? make_stack(0, 0, 0) : make_stack(result, 1, meta);
}

static int furnace_is_wood_material_block(int id) {
    switch (id) {
        case BLOCK_PLANKS:
        case BLOCK_LOG:
        case BLOCK_BOOKSHELF:
        case BLOCK_CHEST:
        case BLOCK_CRAFTING_TABLE:
        case BLOCK_WOOD_STAIRS:
        case BLOCK_FENCE:
        case BLOCK_JUKEBOX:
        case BLOCK_SIGN_POST:
        case BLOCK_WALL_SIGN:
        case BLOCK_WOOD_DOOR:
        case BLOCK_NOTE_BLOCK:
        case BLOCK_WOOD_PRESSURE_PLATE:
        case BLOCK_LOCKED_CHEST:
        case BLOCK_TRAPDOOR:
        case BLOCK_BROWN_MUSHROOM_CAP:
        case BLOCK_RED_MUSHROOM_CAP:
        case BLOCK_FENCE_GATE:
            return 1;
        default:
            return 0;
    }
}

static int furnace_item_burn_time(const ItemStack *fuel) {
    if (stack_empty(fuel)) return 0;
    int id = fuel->id;
    if (id < 256 && furnace_is_wood_material_block(id)) return 300;
    if (id == ITEM_STICK || id == BLOCK_SAPLING) return 100;
    if (id == ITEM_BLAZE_ROD) return 2400;
    if (id == ITEM_COAL) return 1600;
    if (id == ITEM_LAVA_BUCKET) return 20000;
    return 0;
}

static int furnace_can_smelt(const FurnaceTile *ft) {
    if (!ft || stack_empty(&ft->slots[0])) return 0;
    ItemStack result = furnace_output(ft->slots[0].id);
    if (stack_empty(&result)) return 0;
    const ItemStack *out = &ft->slots[2];
    return stack_empty(out) || (stack_same_item(out, &result) &&
           out->count < stack_limit_for_id(result.id));
}

static void furnace_smelt_item(FurnaceTile *ft) {
    if (!furnace_can_smelt(ft)) return;
    if (stack_empty(&ft->slots[2])) ft->slots[2] = furnace_output(ft->slots[0].id);
    else ft->slots[2].count++;

    ft->slots[0].count--;
    if (ft->slots[0].count <= 0) stack_clear(&ft->slots[0]);
}

static void furnace_set_lit_at(FurnaceTile *ft, int lit) {
    if (!ft) return;
    int cur = flat_get_block(ft->x, ft->y, ft->z);
    int want = lit ? BLOCK_FURNACE_LIT : BLOCK_FURNACE;
    if ((cur == BLOCK_FURNACE || cur == BLOCK_FURNACE_LIT) && cur != want) {
        int meta = flat_get_meta(ft->x, ft->y, ft->z);
        flat_begin_persistent_edit();
        flat_set_block(ft->x, ft->y, ft->z, want);
        flat_set_meta_raw(ft->x, ft->y, ft->z, meta);
        flat_end_persistent_edit();
        /* flat_end_persistent_edit() already did the tiny responsive preview;
           the full light flood-fill stays pending for the stream service. */
    }
}

static void furnace_tick_tile(FurnaceTile *ft) {
    if (!ft || !ft->active) return;
    int block = flat_get_block(ft->x, ft->y, ft->z);
    if (block != BLOCK_FURNACE && block != BLOCK_FURNACE_LIT) return;

    int was_burning = ft->burn_time > 0;
    int changed = 0;

    if (ft->burn_time > 0) {
        ft->burn_time--;
        changed = 1;
    }

    if (ft->burn_time == 0 && furnace_can_smelt(ft)) {
        ft->current_item_burn_time = ft->burn_time = furnace_item_burn_time(&ft->slots[1]);
        if (ft->burn_time > 0) {
            changed = 1;
            if (!stack_empty(&ft->slots[1])) {
                ft->slots[1].count--;
                if (ft->slots[1].count <= 0) stack_clear(&ft->slots[1]);
            }
        }
    }

    if (ft->burn_time > 0 && furnace_can_smelt(ft)) {
        ft->cook_time++;
        changed = 1;
        if (ft->cook_time >= 200) {
            ft->cook_time = 0;
            furnace_smelt_item(ft);
        }
    } else if (ft->cook_time != 0) {
        ft->cook_time = 0;
        changed = 1;
    }

    if (was_burning != (ft->burn_time > 0)) {
        furnace_set_lit_at(ft, ft->burn_time > 0);
        changed = 1;
    }

    if (changed) g_save_dirty = 1;
}

static void furnace_tick_all(void) {
    /* Container properties and slot contents are supplied by the server in
       multiplayer.  Advancing cook/burn timers locally races those packets and
       can display outputs or lit-state changes the server never accepted. */
    if (g_mp_connected) return;
    for (int i = 0; i < MAX_FURNACE_TILES; i++) {
        if (g_furnace_tiles[i].active) furnace_tick_tile(&g_furnace_tiles[i]);
    }
}

static int furnace_burn_scaled(int pixels) {
    FurnaceTile *ft = furnace_open_tile();
    if (!ft) return 0;
    if (ft->current_item_burn_time == 0) ft->current_item_burn_time = 200;
    return ft->burn_time * pixels / ft->current_item_burn_time;
}

static int furnace_cook_scaled(int pixels) {
    FurnaceTile *ft = furnace_open_tile();
    if (!ft) return 0;
    return ft->cook_time * pixels / 200;
}

static void furnace_on_block_placed(int x, int y, int z) {
    int id = flat_get_block(x, y, z);
    if (id == BLOCK_FURNACE || id == BLOCK_FURNACE_LIT) {
        furnace_alloc_tile(x, y, z);
        g_save_dirty = 1;
    }
}

static int furnace_open_at(int x, int y, int z) {
    int id = flat_get_block(x, y, z);
    if (id != BLOCK_FURNACE && id != BLOCK_FURNACE_LIT) return 0;
    int idx = furnace_alloc_tile(x, y, z);
    if (idx < 0) return 1;
    g_open_furnace_index = idx;
    set_screen(SCREEN_FURNACE);
    return 1;
}

static void furnace_drop_contents(int x, int y, int z) {
    int idx = furnace_find_tile(x, y, z);
    if (idx >= 0) {
        FurnaceTile *ft = &g_furnace_tiles[idx];
        for (int i = 0; i < 3; i++) {
            if (!stack_empty(&ft->slots[i])) {
                chest_spawn_stack_like_java(x, y, z, ft->slots[i]);
                stack_clear(&ft->slots[i]);
            }
        }
        furnace_remove_tile_index(idx);
    }
}

static void inventory_drop_selected_one(void) {
    ItemStack *s = &g_inventory[g_selected_hotbar_slot];
    if (stack_empty(s)) return;
    ItemStack one = *s;
    one.count = 1;
    if (g_mp_connected) pex_net_send_drop_item(one);
    else if (!spawn_item_stack(g_player_x, g_player_y - 0.30f, g_player_z, one, 0)) return;
    /* Throwing transfers one item from the hotbar in both game modes. */
    if (--s->count <= 0) stack_clear(s);
    pex_stats_add_general(PEX_STAT_DROPS, 1);
    restart_hand_swing();
}



typedef struct { int id, meta; } CraftIngredient;
typedef struct {
    int id, count, meta, width, height, occupied;
    CraftIngredient inputs[9];
} CraftRecipe;

#define CRAFT_GAP {0,0}
#define CRAFT_ONE(id) {id,0}
#define CRAFT_SUB(id,meta) {id,meta}
#define CRAFT_ANY(id) {id,-1}
static const CraftRecipe craft_recipes[] = {
#include "crafting_recipes.inc"
};
#undef CRAFT_GAP
#undef CRAFT_ONE
#undef CRAFT_SUB
#undef CRAFT_ANY

static int item_max_damage_for_gameplay(int id);

static int ingredient_matches(CraftIngredient want, const ItemStack *s) {
    return want.id == s->id && (want.meta < 0 || want.meta == s->damage);
}

/* Check occupied cells only. Equal counts and one-to-one matching guarantee
   that no ingredient is missing and all required gaps are empty. */
static int craft_matches(const CraftRecipe *r, const ItemStack *grid, int gw,
                         const int *slots, int left, int top, int mirror) {
    unsigned used = 0;
    for (int i = 0; i < r->occupied; ++i) {
        int pos = slots[i];
        if (r->width) {
            int x = pos % gw - left, y = pos / gw - top;
            if (x >= r->width || y >= r->height) return 0;
            if (mirror) x = r->width - 1 - x;
            if (!ingredient_matches(r->inputs[y * r->width + x], &grid[pos])) return 0;
        } else {
            /* Unordered recipes in this registry have exact subtypes. */
            int j = 0;
            while (j < r->occupied && ((used & (1u << j)) ||
                   !ingredient_matches(r->inputs[j], &grid[pos]))) ++j;
            if (j == r->occupied) return 0;
            used |= 1u << j;
        }
    }
    return 1;
}

static ItemStack crafting_output_for_grid(const ItemStack *grid, int gw, int gh) {
    ItemStack empty = {0};
    int slots[9], n = 0, left = gw, top = gh;
    if (!grid || gw < 1 || gh < 1 || gw > 3 || gh > 3) return empty;
    for (int i = 0; i < gw * gh; ++i) {
        if (stack_empty(&grid[i])) continue;
        if (stack_is_dear_memories_book(&grid[i])) return empty;
        slots[n++] = i;
        if (i % gw < left) left = i % gw;
        if (i / gw < top) top = i / gw;
    }
    if (!n) return empty;
    if (n == 2) {
        const ItemStack *a = &grid[slots[0]], *b = &grid[slots[1]];
        int limit = item_max_damage_for_gameplay(a->id);
        if (limit && a->id == b->id && a->count == 1 && b->count == 1) {
            int damage = a->damage + b->damage - limit - limit / 10;
            return make_stack(a->id, 1, damage > 0 ? damage : 0);
        }
    }
    for (size_t i = 0; i < sizeof(craft_recipes) / sizeof(craft_recipes[0]); ++i) {
        const CraftRecipe *r = &craft_recipes[i];
        if (n != r->occupied || left + r->width > gw || top + r->height > gh) continue;
        if (craft_matches(r, grid, gw, slots, left, top, 0) ||
            (r->width > 1 && craft_matches(r, grid, gw, slots, left, top, 1)))
            return make_stack(r->id, r->count, r->meta);
    }
    return empty;
}

#include "enchanting.c"

static ItemStack workbench_crafting_output(void) {
    return crafting_output_for_grid(g_workbench_grid, 3, 3);
}

static ItemStack inventory_crafting_output(void) {
    return crafting_output_for_grid(g_craft_grid, 2, 2);
}

static ItemStack current_crafting_output(void) {
    if (g_screen == SCREEN_WORKBENCH) return workbench_crafting_output();
    return inventory_crafting_output();
}

static void inventory_consume_recipe(ItemStack out) {
    int workbench = g_screen == SCREEN_WORKBENCH;
    ItemStack *grid = workbench ? g_workbench_grid : g_craft_grid;
    for (int i = 0; i < (workbench ? 9 : 4); ++i) {
        if (stack_empty(&grid[i])) continue;
        int milk = grid[i].id == ITEM_BUCKET_MILK;
        if (--grid[i].count <= 0) stack_clear(&grid[i]);
        if (milk) {
            ItemStack bucket = make_stack(ITEM_BUCKET_EMPTY, 1, 0);
            if (!inventory_add_stack(bucket)) grid[i] = bucket;
        }
    }
    pex_achievement_on_crafted(out.id, out.count);
    g_save_dirty = 1;
}

static int inventory_take_crafting_output(void) {
    ItemStack out = current_crafting_output();
    if (stack_empty(&out)) return 0;

    if (g_mp_connected) {
        int output_slot = (g_screen == SCREEN_WORKBENCH) ? 309 : 104;
        if (pex_net_send_inventory_click(output_slot, 0, 0, &out)) return 1;
        if (!stack_empty(&g_carried_stack)) {
            hud_add_chat("Server crafting needs an empty cursor.");
            return 0;
        }
        pex_net_send_craft_request();
        if (g_screen == SCREEN_WORKBENCH) memset(g_workbench_grid, 0, sizeof(g_workbench_grid));
        else memset(g_craft_grid, 0, sizeof(g_craft_grid));
        return 1;
    }

    if (out.id == ITEM_MAP) {
        /* ItemMap.onCreated runs on pickup, never while drawing the recipe. */
        if (!stack_empty(&g_carried_stack) || g_next_map_id < 0 || g_next_map_id > 32767) return 0;
        out.damage = g_next_map_id;
        if (!pex_map_find(out.damage, 1)) return 0;
    }
    if (stack_empty(&g_carried_stack)) {
        g_carried_stack = out;
    } else if (stack_same_item(&g_carried_stack, &out) &&
               g_carried_stack.count + out.count <= stack_limit_for_id(out.id)) {
        g_carried_stack.count += out.count;
    } else {
        return 0;
    }

    inventory_consume_recipe(out);
    return 1;
}

static ItemStack *inventory_slot_ptr(int slot) {
    if (slot >= 0 && slot < 36) return &g_inventory[slot];
    if (armor_slot_is_armor(slot)) return &g_armor_inventory[armor_inventory_index_for_slot(slot)];
    if (slot >= 100 && slot < 104) return &g_craft_grid[slot - 100];
    if (slot >= 300 && slot < 309) return &g_workbench_grid[slot - 300];
    if (slot >= 200 && slot < 254) return chest_get_open_slot_ptr(slot - 200);
    if (slot >= 400 && slot < 403) return furnace_get_slot_ptr(slot - 400);
    return NULL;
}

static int inventory_slot_allows_place(int slot) {
    /* Java furnace output slot is take-only; players cannot place or swap
       arbitrary items into the smelt result slot. */
    return slot != 402;
}

static int inventory_slot_accepts_stack(int slot, const ItemStack *st) {
    if (!inventory_slot_allows_place(slot)) return 0;
    if (brewing_open() && slot>=200 && slot<=203)
        return slot==203 ? brewing_result(0,st->id)>=0 : st->id==ITEM_POTION || st->id==ITEM_GLASS_BOTTLE;
    if (armor_slot_is_armor(slot)) return armor_stack_valid_for_slot(st, slot);
    return 1;
}

static int inventory_slot_at(int mx, int my) {
    int container_h = (g_screen == SCREEN_CHEST && g_open_chest_rows == 6) ? 222 : 166;
    int inv_x = (g_gui_w - 176) / 2;
    int inv_y = (g_gui_h - container_h) / 2;
    int rx = mx - inv_x;
    int ry = my - inv_y;

    if (g_screen == SCREEN_WORKBENCH && g_enchant.active) {
        if (rx>=24 && rx<42 && ry>=46 && ry<64) return 300;
    } else if (g_screen == SCREEN_WORKBENCH) {
        for (int row = 0; row < 3; row++) for (int col = 0; col < 3; col++) {
            int sx = 30 + col * 18;
            int sy = 17 + row * 18;
            if (rx >= sx - 1 && rx < sx + 17 && ry >= sy - 1 && ry < sy + 17) return 300 + col + row * 3;
        }
        if (rx >= 124 && rx < 142 && ry >= 35 && ry < 53) return 309;
    }

    if (g_screen == SCREEN_CHEST) {
        int rows = (g_open_chest_rows == 6) ? 6 : 3;
        int inv_slots_y = (rows == 6) ? 140 : 84;
        int hotbar_y = (rows == 6) ? 198 : 142;
        int cols=!g_mp_connected && g_open_chest_rows==1 ? 3 : 9;
        if (brewing_open()) {
            for (int n=0;n<4;n++) {
                int dx=rx-brewing_slot_x(n),dy=ry-brewing_slot_y(n);
                if (dx>=-1 && dx<17 && dy>=-1 && dy<17) return 200+n;
            }
        } else for (int row = 0; row < rows; row++) for (int col = 0; col < cols; col++) {
            int sx = (cols==3 ? 62 : 8) + col * 18;
            int sy = (cols==3 ? 17 : 18) + row * 18;
            if (rx >= sx - 1 && rx < sx + 17 && ry >= sy - 1 && ry < sy + 17) return 200 + col + row * cols;
        }
        for (int row = 0; row < 3; row++) for (int col = 0; col < 9; col++) {
            int sx = 8 + col * 18;
            int sy = inv_slots_y + row * 18;
            if (rx >= sx - 1 && rx < sx + 17 && ry >= sy - 1 && ry < sy + 17) return 9 + col + row * 9;
        }
        for (int col = 0; col < 9; col++) {
            int sx = 8 + col * 18;
            int sy = hotbar_y;
            if (rx >= sx - 1 && rx < sx + 17 && ry >= sy - 1 && ry < sy + 17) return col;
        }
        return -1;
    }

    if (g_screen == SCREEN_FURNACE) {
        if (rx >= 56 - 1 && rx < 56 + 17 && ry >= 17 - 1 && ry < 17 + 17) return 400;
        if (rx >= 56 - 1 && rx < 56 + 17 && ry >= 53 - 1 && ry < 53 + 17) return 401;
        if (rx >= 116 - 1 && rx < 116 + 17 && ry >= 35 - 1 && ry < 35 + 17) return 402;
        for (int row = 0; row < 3; row++) for (int col = 0; col < 9; col++) {
            int sx = 8 + col * 18;
            int sy = 84 + row * 18;
            if (rx >= sx - 1 && rx < sx + 17 && ry >= sy - 1 && ry < sy + 17) return 9 + col + row * 9;
        }
        for (int col = 0; col < 9; col++) {
            int sx = 8 + col * 18;
            int sy = 142;
            if (rx >= sx - 1 && rx < sx + 17 && ry >= sy - 1 && ry < sy + 17) return col;
        }
        return -1;
    }

    if (g_screen == SCREEN_INVENTORY) {
        for (int row = 0; row < 4; row++) {
            int sx = 8;
            int sy = 8 + row * 18;
            if (rx >= sx - 1 && rx < sx + 17 && ry >= sy - 1 && ry < sy + 17) return 110 + row;
        }

        /* 2x2 crafting grid, matching gui_inventory.mcrw layout. */
        for (int row = 0; row < 2; row++) {
            for (int col = 0; col < 2; col++) {
                int sx = 88 + col * 18;
                int sy = 26 + row * 18;
                if (rx >= sx - 1 && rx < sx + 17 && ry >= sy - 1 && ry < sy + 17) return 100 + col + row * 2;
            }
        }

        /* Crafting output slot. */
        if (rx >= 144 - 1 && rx < 144 + 17 && ry >= 36 - 1 && ry < 36 + 17) return 104;
    }
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 9; col++) {
            int sx = 8 + col * 18;
            int sy = 84 + row * 18;
            if (rx >= sx - 1 && rx < sx + 17 && ry >= sy - 1 && ry < sy + 17) return 9 + col + row * 9;
        }
    }
    for (int col = 0; col < 9; col++) {
        int sx = 8 + col * 18;
        int sy = 142;
        if (rx >= sx - 1 && rx < sx + 17 && ry >= sy - 1 && ry < sy + 17) return col;
    }
    return -1;
}

/* Java container order is main storage followed by the hotbar. Merge
   matching stacks before looking for an empty slot, in either direction. */
static int inventory_transfer(ItemStack *src, int first, int count, int reverse, int preview) {
    int left = src->count;
    for (int pass = 0; pass < 2 && left; ++pass) {
        for (int i = 0; i < count && left; ++i) {
            int slot = first + (reverse ? count - 1 - i : i);
            ItemStack *dst = inventory_slot_ptr(first == 9 ? slot % 36 : slot);
            if (!dst || dst == src || !inventory_slot_accepts_stack(first==9 ? slot%36 : slot,src)) continue;
            int empty = stack_empty(dst);
            if (empty != pass || (!empty && !stack_same_item(dst, src))) continue;
            int limit=brewing_open() && slot>=200 && slot<203 ? 1 : stack_limit_for_id(src->id);
            int room = limit - (empty ? 0 : dst->count);
            if (room <= 0) continue;
            int move = left < room ? left : room;
            if (!preview) {
                if (empty) { *dst = *src; dst->count = 0; }
                dst->count += move;
            }
            left -= move;
        }
    }
    int moved = src->count - left;
    if (!preview) {
        src->count = left;
        if (!left) stack_clear(src);
    }
    return moved;
}

static void inventory_shift_click(int slot) {
    if (slot == 104 || slot == 309) {
        for (;;) {
            ItemStack result = current_crafting_output();
            if (stack_empty(&result) || inventory_transfer(&result, 9, 36, 1, 1) != result.count) break;
            if (result.id == ITEM_MAP) {
                if (g_next_map_id < 0 || g_next_map_id > 32767) break;
                result.damage = g_next_map_id;
                if (!pex_map_find(result.damage, 1)) break;
            }
            /* Reserve the output before returning milk buckets. */
            ItemStack transfer = result;
            inventory_transfer(&transfer, 9, 36, 1, 0);
            inventory_consume_recipe(result);
        }
        return;
    }
    ItemStack *src = inventory_slot_ptr(slot);
    if (stack_empty(src)) return;
    int id = src->id, damage=src->damage, moved;
    if (slot >= 100) {
        moved = inventory_transfer(src, 9, 36, slot == 402 || (slot >= 200 && slot < 254), 0);
    } else if (brewing_open()) {
        /* ContainerBrewingStand only shifts between main and hotbar. */
        moved=slot<9 ? inventory_transfer(src,9,27,0,0) : inventory_transfer(src,0,9,0,0);
    } else if (g_screen == SCREEN_CHEST) {
        moved = inventory_transfer(src, 200, chest_open_slot_count(), 0, 0);
    } else if (g_screen == SCREEN_FURNACE && furnace_smelting_result(id) > 0) {
        moved = inventory_transfer(src, 400, 1, 0, 0);
    } else if (g_screen == SCREEN_FURNACE && furnace_item_burn_time(src)) {
        moved = inventory_transfer(src, 401, 1, 0, 0);
    } else {
        moved = slot < 9 ? inventory_transfer(src, 9, 27, 0, 0) : inventory_transfer(src, 0, 9, 0, 0);
    }
    if (!moved) return;
    if (brewing_open() && slot>=200 && slot<203 && id==ITEM_POTION && damage>0)
        pex_achievement_on_potion_taken();
    if (slot == 402) pex_achievement_on_furnace_taken(id, moved);
    if (armor_slot_is_armor(slot)) armor_sync_player_armor();
    g_save_dirty = 1;
}

/* Container.onCraftGuiClosed drops the cursor first. ContainerPlayer and
   ContainerWorkbench then drop the transient grid, leaving tile slots alone. */
static void inventory_close_local(ScreenId screen) {
    ItemStack *grid=screen==SCREEN_WORKBENCH ? g_workbench_grid : g_craft_grid;
    int count=screen==SCREEN_WORKBENCH ? 9 : screen==SCREEN_INVENTORY ? 4 : 0;
    for (int i=-1;i<count;i++) {
        ItemStack *s=i<0 ? &g_carried_stack : &grid[i];
        if (stack_empty(s)) continue;
        if (spawn_item_stack(g_player_x,g_player_y-.3f,g_player_z,*s,0) ||
            spawn_item_stack(g_player_x,g_player_y-.3f,g_player_z,*s,1)) stack_clear(s);
    }
}

static void inventory_mouse_click(int mx, int my, int button) {
    int enchanting=g_screen==SCREEN_WORKBENCH && g_enchant.active;
    if (enchanting) {
        int x=mx-(g_gui_w-176)/2-60, y=my-(g_gui_h-166)/2-14;
        if (x>=0 && x<108 && y>=0 && y<57) { enchant_select(y/19); return; }
    }
    int sync_chest_after = (g_mp_connected && g_screen == SCREEN_CHEST);
    int container_h = (g_screen == SCREEN_CHEST && g_open_chest_rows == 6) ? 222 : 166;
    int inv_x = (g_gui_w - 176) / 2;
    int inv_y = (g_gui_h - container_h) / 2;
    int outside = (mx < inv_x || my < inv_y || mx >= inv_x + 176 || my >= inv_y + container_h);
    int slot = inventory_slot_at(mx, my);
    int armor_slot_touched = armor_slot_is_armor(slot);
    if (outside && !stack_empty(&g_carried_stack)) {
        if (g_mp_connected && pex_net_send_inventory_click(-999, button, 0, NULL)) return;
        ItemStack drop = g_carried_stack;
        if (button != 0) drop.count = 1;
        if (!spawn_item_stack(g_player_x, g_player_y - 0.30f, g_player_z, drop, 0)) return;
        g_carried_stack.count -= drop.count;
        if (g_carried_stack.count <= 0) stack_clear(&g_carried_stack);
        return;
    }
    if (slot < 0) return;

    if (!g_mp_connected && key_down_vk(VK_SHIFT)) {
        if (enchanting) {
            if (slot==300 && inventory_transfer(g_workbench_grid,9,36,1,0)) {
                enchant_refresh();
                g_save_dirty=1;
            }
        } else inventory_shift_click(slot);
        return;
    }
    if (slot == 104 || slot == 309) {
        inventory_take_crafting_output();
        return;
    }

    ItemStack *s = inventory_slot_ptr(slot);
    if (!s) return;
    ItemStack pex_slot_before = *s;

    if (stack_empty(&g_carried_stack)) {
        if (stack_empty(s)) return;
        int take = button == 0 ? s->count : (s->count + 1) / 2;
        g_carried_stack = *s;
        g_carried_stack.count = take;
        s->count -= take;
        if (!s->count) stack_clear(s);
    } else if (!inventory_slot_allows_place(slot)) {
        /* A matching cursor takes the entire result or leaves it alone. */
        if (!stack_same_item(s, &g_carried_stack) ||
            s->count + g_carried_stack.count > stack_limit_for_id(s->id)) return;
        g_carried_stack.count += s->count;
        stack_clear(s);
    } else {
        if (!inventory_slot_accepts_stack(slot, &g_carried_stack)) return;
        int limit = (enchanting && slot==300) || armor_slot_touched || (brewing_open() && slot>=200 && slot<203) ? 1 : stack_limit_for_id(g_carried_stack.id);
        if (stack_empty(s) || stack_same_item(s, &g_carried_stack)) {
            int used = stack_empty(s) ? 0 : s->count;
            int move = button == 0 ? g_carried_stack.count : 1;
            if (move > limit - used) move = limit - used;
            if (move <= 0) return;
            if (!used) *s = g_carried_stack;
            s->count = used + move;
            g_carried_stack.count -= move;
            if (!g_carried_stack.count) stack_clear(&g_carried_stack);
        } else {
            if (g_carried_stack.count > limit) return;
            ItemStack tmp = *s; *s = g_carried_stack; g_carried_stack = tmp;
        }
    }
    if (brewing_open() && slot>=200 && slot<203 && pex_slot_before.id==ITEM_POTION &&
        pex_slot_before.damage>0 && !stack_same_item(s,&pex_slot_before)) pex_achievement_on_potion_taken();
    if (slot == 402 && !stack_empty(&pex_slot_before)) {
        int remaining = stack_empty(s) ? 0 : s->count;
        int taken = pex_slot_before.count - remaining;
        if (taken > 0) pex_achievement_on_furnace_taken(pex_slot_before.id, taken);
    }
    if (enchanting && slot==300) enchant_refresh();
    if (armor_slot_touched) armor_sync_player_armor();
    if (g_mp_connected && pex_net_send_inventory_click(slot, button, 0, &pex_slot_before)) sync_chest_after = 0;
    if (sync_chest_after) pex_net_send_chest_update();
    g_save_dirty = 1;
}

typedef struct BlockBounds {
    float x0, y0, z0, x1, y1, z1;
} BlockBounds;

static int block_is_rail_id(int id) {
    return id == BLOCK_RAILS || id == BLOCK_POWERED_RAIL || id == BLOCK_DETECTOR_RAIL;
}

/* Full, opaque support in the release block registry. Collision alone
   would allow rails on ice, glass and other unsupported surfaces. */
static int block_is_normal_cube_125(int id) {
    switch (id) {
        case BLOCK_STONE: case BLOCK_GRASS: case BLOCK_DIRT: case BLOCK_COBBLESTONE:
        case BLOCK_PLANKS: case BLOCK_BEDROCK: case BLOCK_SAND: case BLOCK_GRAVEL:
        case BLOCK_GOLD_ORE: case BLOCK_IRON_ORE: case BLOCK_COAL_ORE: case BLOCK_LOG:
        case BLOCK_SPONGE: case BLOCK_LAPIS_ORE: case BLOCK_LAPIS_BLOCK: case BLOCK_DISPENSER:
        case BLOCK_SANDSTONE: case BLOCK_NOTE_BLOCK: case BLOCK_WOOL: case BLOCK_GOLD_BLOCK:
        case BLOCK_IRON_BLOCK: case BLOCK_DOUBLE_SLAB: case BLOCK_BRICK: case BLOCK_BOOKSHELF:
        case BLOCK_MOSSY_COBBLESTONE: case BLOCK_OBSIDIAN: case BLOCK_MOB_SPAWNER: case BLOCK_DIAMOND_ORE:
        case BLOCK_DIAMOND_BLOCK: case BLOCK_CRAFTING_TABLE: case BLOCK_FURNACE: case BLOCK_FURNACE_LIT:
        case BLOCK_REDSTONE_ORE: case BLOCK_REDSTONE_ORE_GLOWING: case BLOCK_SNOW_BLOCK: case BLOCK_CLAY:
        case BLOCK_JUKEBOX: case BLOCK_PUMPKIN: case BLOCK_NETHERRACK: case BLOCK_SOUL_SAND:
        case BLOCK_JACK_O_LANTERN: case BLOCK_LOCKED_CHEST: case BLOCK_SILVERFISH: case BLOCK_STONE_BRICK:
        case BLOCK_BROWN_MUSHROOM_CAP: case BLOCK_RED_MUSHROOM_CAP: case BLOCK_MELON: case BLOCK_MYCELIUM:
        case BLOCK_NETHER_BRICK: case BLOCK_END_STONE: case BLOCK_REDSTONE_LAMP_OFF: case BLOCK_REDSTONE_LAMP_ON:
            return 1;
        default: return 0;
    }
}

static int fence_connects_to(int fence, int neighbor) {
    return neighbor == fence || neighbor == BLOCK_FENCE_GATE ||
           (neighbor != BLOCK_PUMPKIN && neighbor != BLOCK_JACK_O_LANTERN && block_is_normal_cube_125(neighbor));
}

static BlockBounds block_bounds_for_selection(int id, int x, int y, int z) {
    BlockBounds b = {(float)x, (float)y, (float)z, (float)x + 1.0f, (float)y + 1.0f, (float)z + 1.0f};
    int meta = flat_get_meta(x, y, z);
    if (id == BLOCK_SNOW_LAYER) b.y1 = y + ((meta & 7) + 1) / 8.0f;
    else if (id == BLOCK_SLAB) {
        if (meta & 8) b.y0 += 0.5f;
        else b.y1 -= 0.5f;
    } else if (id == BLOCK_BED) b.y1 = y + 9.0f / 16;
    else if (id == BLOCK_FARMLAND) b.y1 = y + 15.0f / 16;
    else if (id == BLOCK_CROPS || id == BLOCK_NETHER_WART) b.y1 = y + 0.25f;
    else if (id == BLOCK_ENCHANTMENT_TABLE) b.y1 = y + 0.75f;
    else if (id == BLOCK_LILY_PAD) b.y1 = y + 1.0f / 64;
    else if (id == BLOCK_REDSTONE_REPEATER_OFF || id == BLOCK_REDSTONE_REPEATER_ON) b.y1 = y + 0.125f;
    else if (id == BLOCK_REDSTONE_WIRE || id == BLOCK_END_PORTAL) b.y1 = y + 0.0625f;
    else if (id == BLOCK_CAKE) {
        b.x0 += (1 + 2 * (meta > 5 ? 5 : meta)) / 16.0f;
        b.x1 -= 0.0625f; b.z0 += 0.0625f; b.z1 -= 0.0625f; b.y1 -= 0.5f;
    } else if (id == BLOCK_PISTON_EXTENSION ||
               ((id == BLOCK_PISTON || id == BLOCK_STICKY_PISTON) && (meta & 8))) {
        int face = meta & 7;
        int head = id == BLOCK_PISTON_EXTENSION;
        float cut = head ? 0.75f : 0.25f;
        if (face < 6) {
            switch (face ^ head) {
                case 0: b.y0 += cut; break;
                case 1: b.y1 -= cut; break;
                case 2: b.z0 += cut; break;
                case 3: b.z1 -= cut; break;
                case 4: b.x0 += cut; break;
                case 5: b.x1 -= cut; break;
            }
        }
    } else if (id == BLOCK_VINE) {
        if (meta == 1) b.z0 += 0.9375f;
        if (meta == 2) b.x1 -= 0.9375f;
        if (meta == 4) b.z1 -= 0.9375f;
        if (meta == 8) b.x0 += 0.9375f;
        if (!meta && block_is_normal_cube_125(flat_get_block(x,y+1,z))) b.y0 += 0.9375f;
    } else if (id == BLOCK_FENCE || id == BLOCK_NETHER_BRICK_FENCE) {
        if (!fence_connects_to(id, flat_get_block(x-1,y,z))) b.x0 += 0.375f;
        if (!fence_connects_to(id, flat_get_block(x+1,y,z))) b.x1 -= 0.375f;
        if (!fence_connects_to(id, flat_get_block(x,y,z-1))) b.z0 += 0.375f;
        if (!fence_connects_to(id, flat_get_block(x,y,z+1))) b.z1 -= 0.375f;
    } else if (id == BLOCK_FENCE_GATE) {
        if (meta & 1) { b.x0 += 0.375f; b.x1 -= 0.375f; }
        else { b.z0 += 0.375f; b.z1 -= 0.375f; }
    } else if (id == BLOCK_TRAPDOOR) {
        float t = 3.0f / 16;
        if (!(meta & 4)) b.y1 = y + t;
        else if ((meta & 3) == 0) b.z0 = b.z1 - t;
        else if ((meta & 3) == 1) b.z1 = b.z0 + t;
        else if ((meta & 3) == 2) b.x0 = b.x1 - t;
        else b.x1 = b.x0 + t;
    } else if (id == BLOCK_SAPLING || id == BLOCK_TALL_GRASS || id == BLOCK_DEAD_BUSH ||
               id == BLOCK_RED_ROSE || id == BLOCK_YELLOW_FLOWER || id == BLOCK_BROWN_MUSHROOM ||
               id == BLOCK_RED_MUSHROOM || id == BLOCK_PUMPKIN_STEM || id == BLOCK_MELON_STEM || id == BLOCK_REEDS) {
        float inset = 0.1f, height = 0.8f;
        if (id == BLOCK_RED_ROSE || id == BLOCK_YELLOW_FLOWER) { inset = 0.3f; height = 0.6f; }
        if (id == BLOCK_BROWN_MUSHROOM || id == BLOCK_RED_MUSHROOM) { inset = 0.3f; height = 0.4f; }
        if (id == BLOCK_REEDS) { inset = 0.125f; height = 1; }
        if (id == BLOCK_PUMPKIN_STEM || id == BLOCK_MELON_STEM) { inset = 0.375f; height = ((meta & 7) + 1) / 8.0f; }
        b.x0 += inset; b.x1 -= inset; b.z0 += inset; b.z1 -= inset; b.y1 = y + height;
    }
    else if (id == BLOCK_STONE_PRESSURE_PLATE || id == BLOCK_WOOD_PRESSURE_PLATE) {
        float e = 1.0f / 16.0f;
        b.x0 = (float)x + e; b.x1 = (float)x + 1.0f - e;
        b.z0 = (float)z + e; b.z1 = (float)z + 1.0f - e;
        b.y1 = (float)y + ((meta & 1) ? (1.0f / 32.0f) : (1.0f / 16.0f));
    } else if (block_is_rail_id(id)) {
        /* Selection uses raw metadata, unlike the mesh shape. */
        b.y1 = y + (meta >= 2 && meta <= 5 ? 0.625f : 0.125f);
    } else if (id == BLOCK_CACTUS) {
        b.x0 = (float)x + 0.0625f; b.x1 = (float)x + 0.9375f;
        b.z0 = (float)z + 0.0625f; b.z1 = (float)z + 0.9375f;
    } else if (block_is_door_id(id)) {
        int ly = door_meta_is_upper(meta) ? (y - 1) : y;
        int lower_meta = flat_get_meta(x, ly, z);
        int state = ((lower_meta & 4) == 0) ? ((lower_meta - 1) & 3) : (lower_meta & 3);
        float t = 3.0f / 16.0f;
        if (state == 0) b.z1 = (float)z + t;
        else if (state == 1) b.x0 = (float)x + 1.0f - t;
        else if (state == 2) b.z0 = (float)z + 1.0f - t;
        else b.x1 = (float)x + t;
    } else if (id == BLOCK_TORCH || id == BLOCK_REDSTONE_TORCH_OFF || id == BLOCK_REDSTONE_TORCH_ON) {
        int side = meta & 7;
        float r = 0.15f;
        if (side == 1) { b.x0 = (float)x; b.x1 = (float)x + r * 2.0f; b.y0 = (float)y + 0.2f; b.y1 = (float)y + 0.8f; b.z0 = (float)z + 0.5f - r; b.z1 = (float)z + 0.5f + r; }
        else if (side == 2) { b.x0 = (float)x + 1.0f - r * 2.0f; b.x1 = (float)x + 1.0f; b.y0 = (float)y + 0.2f; b.y1 = (float)y + 0.8f; b.z0 = (float)z + 0.5f - r; b.z1 = (float)z + 0.5f + r; }
        else if (side == 3) { b.x0 = (float)x + 0.5f - r; b.x1 = (float)x + 0.5f + r; b.y0 = (float)y + 0.2f; b.y1 = (float)y + 0.8f; b.z0 = (float)z; b.z1 = (float)z + r * 2.0f; }
        else if (side == 4) { b.x0 = (float)x + 0.5f - r; b.x1 = (float)x + 0.5f + r; b.y0 = (float)y + 0.2f; b.y1 = (float)y + 0.8f; b.z0 = (float)z + 1.0f - r * 2.0f; b.z1 = (float)z + 1.0f; }
        else { r = 0.1f; b.x0 = (float)x + 0.5f - r; b.x1 = (float)x + 0.5f + r; b.y1 = (float)y + 0.6f; b.z0 = (float)z + 0.5f - r; b.z1 = (float)z + 0.5f + r; }
    } else if (id == BLOCK_STONE_BUTTON) {
        int side = meta & 7;
        float t = (meta & 8) ? (1.0f / 16.0f) : (2.0f / 16.0f);
        b.y0 = (float)y + 6.0f / 16.0f; b.y1 = (float)y + 10.0f / 16.0f;
        if (side == 1) { b.x0 = (float)x; b.x1 = (float)x + t; b.z0 = (float)z + 0.5f - 3.0f/16.0f; b.z1 = (float)z + 0.5f + 3.0f/16.0f; }
        else if (side == 2) { b.x0 = (float)x + 1.0f - t; b.x1 = (float)x + 1.0f; b.z0 = (float)z + 0.5f - 3.0f/16.0f; b.z1 = (float)z + 0.5f + 3.0f/16.0f; }
        else if (side == 3) { b.x0 = (float)x + 0.5f - 3.0f/16.0f; b.x1 = (float)x + 0.5f + 3.0f/16.0f; b.z0 = (float)z; b.z1 = (float)z + t; }
        else { b.x0 = (float)x + 0.5f - 3.0f/16.0f; b.x1 = (float)x + 0.5f + 3.0f/16.0f; b.z0 = (float)z + 1.0f - t; b.z1 = (float)z + 1.0f; }
    } else if (id == BLOCK_LADDER || id == BLOCK_WALL_SIGN) {
        int side = meta;
        float e = 0.125f;
        if (id == BLOCK_WALL_SIGN && side >= 2 && side <= 5) { b.y0 += 0.28125f; b.y1 -= 0.21875f; }
        if (side == 2) { b.z0 = (float)z + 1.0f - e; }
        else if (side == 3) { b.z1 = (float)z + e; }
        else if (side == 4) { b.x0 = (float)x + 1.0f - e; }
        else if (side == 5) { b.x1 = (float)x + e; }
    } else if (id == BLOCK_LEVER) {
        int side = meta & 7;
        if (side >= 1 && side <= 4) {
            b.y0 += 0.2f; b.y1 -= 0.2f;
            if (side <= 2) { b.z0 += 0.3125f; b.z1 -= 0.3125f; }
            else { b.x0 += 0.3125f; b.x1 -= 0.3125f; }
            if (side == 1) b.x1 -= 0.625f;
            if (side == 2) b.x0 += 0.625f;
            if (side == 3) b.z1 -= 0.625f;
            if (side == 4) b.z0 += 0.625f;
        } else {
            b.x0 += 0.25f; b.x1 -= 0.25f; b.z0 += 0.25f; b.z1 -= 0.25f;
            b.y1 = y + 0.6f;
        }
    } else if (id == BLOCK_SIGN_POST) {
        b.x0 = (float)x + 0.25f; b.x1 = (float)x + 0.75f;
        b.z0 = (float)z + 0.25f; b.z1 = (float)z + 0.75f;
    }
    return b;
}

/* Picking, the outline and damage overlay all use the same selection box.
   Return the entering face, or the exit face if the eye starts inside. */
static int selection_ray_hit(BlockBounds box, const float origin[3], const float dir[3],
                             float reach, float *distance, int *face) {
    const float lo[] = {box.x0, box.y0, box.z0}, hi[] = {box.x1, box.y1, box.z1};
    const int low_face[] = {4, 0, 2};
    float enter = -1e30f, leave = 1e30f;
    int near_face = 0, far_face = 0;
    for (int i = 0; i < 3; ++i) {
        if (fabsf(dir[i]) < 1e-7f) {
            if (origin[i] < lo[i] || origin[i] > hi[i]) return 0;
            continue;
        }
        int reverse = dir[i] < 0;
        float a = ((reverse ? hi[i] : lo[i]) - origin[i]) / dir[i];
        float b = ((reverse ? lo[i] : hi[i]) - origin[i]) / dir[i];
        if (a > enter) { enter = a; near_face = low_face[i] + reverse; }
        if (b < leave) { leave = b; far_face = low_face[i] + !reverse; }
        if (enter > leave) return 0;
    }
    *distance = enter >= 0 ? enter : leave;
    *face = enter >= 0 ? near_face : far_face;
    return *distance >= 0 && *distance <= reach;
}

static int arrow_block_has_collision(int id, int x, int y, int z) {
    FlatAABB cell = {x,y,z,x+1,y+1,z+1}, box;
    int count = 0;
    flat_block_add_collision_boxes(id,x,y,z,flat_get_meta(x,y,z),&cell,&box,&count,1);
    return count != 0;
}

static FlatRayHit trace_blocks(const float origin[3], const float dir[3], float reach, int check_players, int sources, int arrow) {
    FlatRayHit h = {0};
    h.face = 1;
    float next[3], delta[3];
    int cell[3], step[3];
    /* Visit each crossed cell once, including thin shapes between samples. */
    for (int i = 0; i < 3; ++i) {
        cell[i] = (int)floorf(origin[i]);
        step[i] = dir[i] > 0 ? 1 : -1;
        if (fabsf(dir[i]) < 1e-7f) {
            next[i] = delta[i] = 1e30f;
        } else {
            delta[i] = 1.0f / fabsf(dir[i]);
            next[i] = (cell[i] + (step[i] > 0) - origin[i]) / dir[i];
        }
    }
    for (;;) {
        int x = cell[0], y = cell[1], z = cell[2];
        int id = flat_get_block(x, y, z);
        float t;
        int face;
        if (id && id != BLOCK_FIRE && (!block_is_liquid(id) || (sources && !flat_get_level(x,y,z))) &&
            (!arrow || arrow_block_has_collision(id,x,y,z)) &&
            selection_ray_hit(block_bounds_for_selection(id, x, y, z), origin, dir, reach, &t, &face)) {
            float player_t = 9999.0f;
            if (check_players && pex_net_player_ray_distance(t, &player_t) && player_t < t - 0.02f) return h;
            h.hit = 1; h.bx = x; h.by = y; h.bz = z; h.face = face;
            h.hx = origin[0] + dir[0] * t;
            h.hy = origin[1] + dir[1] * t;
            h.hz = origin[2] + dir[2] * t;
            return h;
        }
        int axis = next[0] < next[1] ? 0 : 1;
        if (next[2] <= next[axis]) axis = 2;
        if (next[axis] > reach) break;
        cell[axis] += step[axis];
        next[axis] += delta[axis];
    }
    return h;
}

static FlatRayHit block_ray(const float origin[3], const float dir[3], float reach, int check_players) {
    return trace_blocks(origin, dir, reach, check_players, 0, 0);
}

/* EntityPlayerSP sets ySize to .2 before moveEntity damps it by .4.
   The stored player position keeps its standing eye for collision physics. */
static float player_view_drop(int riding_boat) {
    return !g_sleep_ticks && !riding_boat && g_screen == SCREEN_INGAME &&
           key_down_vk(g_opts.keys[5]) ? .2f * .4f : 0.f;
}

static void tick_view_drop(void) {
    g_prev_view_drop=g_view_drop;
    g_view_drop=player_view_drop(g_ridden_boat!=NULL);
    if (!g_view_drop && !g_ridden_boat && !g_sleep_ticks)
        g_view_drop=g_prev_view_drop*.4f;
}

static float player_pick_y(void) {
    return g_player_y - g_view_drop;
}

static FlatRayHit player_block_ray(float reach, int sources) {
    const float origin[] = {g_player_x, player_pick_y(), g_player_z};
    float dir[3];
    pex_touch_aware_look_vector(&dir[0], &dir[1], &dir[2]);
    return trace_blocks(origin, dir, reach, !sources, sources, 0);
}

static float local_entity_reach(void) {
    return player_is_creative() ? 6.f : 3.f;
}

/* The controller traces blocks first. A nearer entity replaces the block
   target for attacking, continued mining, activation and the outline. */
static float local_entity_limit(FlatRayHit block) {
    float reach = local_entity_reach();
    if (!block.hit) return reach;
    float x = block.hx - g_player_x, y = block.hy - player_pick_y(), z = block.hz - g_player_z;
    return fminf(reach, sqrtf(x*x + y*y + z*z));
}

static PassiveMob *passive_mob_raycast(float max_dist, float *out_t);
static float local_nonliving_pick(float limit, int attack, FlatVehicle **picked);

static float projectile_half_width(int type) {
    if (type == FLAT_PROJECTILE_LARGE_FIREBALL) return .5f;
    if (type == FLAT_PROJECTILE_SMALL_FIREBALL) return .15625f;
    return type == FLAT_PROJECTILE_ARROW ? .25f : .125f;
}

static float vehicle_half_height(int type) {
    return type == FLAT_VEHICLE_BOAT ? .3f : .35f;
}

static FlatRayHit flat_raycast(void) {
    FlatRayHit block = player_block_ray(player_is_creative() ? 5.f : 4.f, 0);
    if (!g_mp_connected && block.hit) {
        float limit = local_entity_limit(block);
        if (passive_mob_raycast(limit, NULL) || local_nonliving_pick(limit, 0, NULL) < limit)
            block.hit = 0;
    }
    return block;
}

static int ingame_has_context_use_target(void) {
    if (g_screen != SCREEN_INGAME || g_player_dead) return 0;
    if (passive_mobs_player_can_interact()) return 1;

    FlatRayHit hit = flat_raycast();
    if (!hit.hit) return 0;
    if (g_mp_connected && key_down_vk(g_opts.keys[5])) return 0;

    int target_id = flat_get_block(hit.bx, hit.by, hit.bz);
    if (target_id == BLOCK_ENCHANTMENT_TABLE || target_id == BLOCK_CRAFTING_TABLE ||
        target_id == BLOCK_FURNACE || target_id == BLOCK_FURNACE_LIT ||
        target_id == BLOCK_CHEST || target_id == BLOCK_DISPENSER || block_is_door_id(target_id) ||
        target_id == BLOCK_STONE_BUTTON || target_id == BLOCK_LEVER) return 1;
    if (target_id == BLOCK_JUKEBOX && flat_get_meta(hit.bx, hit.by, hit.bz) != 0) return 1;
    return 0;
}

/* Ray that can land on a liquid SOURCE block (the normal raycast passes through
   liquids). Stops at the first solid block. Only level-0 sources are pickable. */
static int flat_raycast_liquid_source(int *ox, int *oy, int *oz) {
    FlatRayHit h = player_block_ray(g_mp_connected && !player_is_creative() ? 4.f : 5.f, 1);
    if (!h.hit || !block_is_liquid(flat_get_block(h.bx,h.by,h.bz))) return 0;
    *ox = h.bx; *oy = h.by; *oz = h.bz;
    return 1;
}

static void start_air_swing_once(void) {
    if (g_air_swing_consumed) return;
    g_air_swing_consumed = 1;
    trigger_hand_swing();
}

static void reset_breaking_state(void) {
    if (g_mp_connected && g_breaking_block) {
        net_send_action_progress(PEX_ACTION_MINE_HIT, g_break_x, g_break_y, g_break_z, g_break_face, 0, -1);
    }
    g_breaking_block = 0;
    g_break_damage = 0.0f;
    g_prev_break_damage = 0.0f;
    g_break_sound_counter = 0.0f;
    g_last_sent_mine_stage = -1;
}

static int held_item_can_harvest_drop(int block_id) {
    ItemStack *held = &g_inventory[g_selected_hotbar_slot];
    int held_id = stack_empty(held) ? 0 : held->id;
    return held_item_can_harvest_block_id(held_id, block_id);
}

static int door_item_for_block(int id) {
    if (id == BLOCK_WOOD_DOOR) return ITEM_DOOR_WOOD;
    if (id == BLOCK_IRON_DOOR) return ITEM_DOOR_IRON;
    return id;
}

static int door_direction_from_yaw(void) {
    /* Java ItemDoor: floor((yaw + 180) * 4 / 360 - 0.5) & 3.
       The older +0.5 formula rotated placed doors by one quadrant, which also
       made the door texture flip rules look wrong. */
    int d = (int)floorf((g_player_yaw + 180.0f) * 4.0f / 360.0f - 0.5f) & 3;
    return d;
}

static int stair_direction_from_yaw(void) {
    /* Match Beta BlockStairs.onBlockPlacedBy instead of reusing door metadata. */
    int d = (int)floorf(g_player_yaw * 4.0f / 360.0f + 0.5f) & 3;
    if (d == 0) return 2;
    if (d == 1) return 1;
    if (d == 2) return 3;
    return 0;
}

static int furnace_facing_from_yaw(void) {
    int d = (int)floorf(g_player_yaw * 4.0f / 360.0f + 0.5f) & 3;
    if (d == 0) return 2;
    if (d == 1) return 5;
    if (d == 2) return 3;
    return 4;
}

/* The release opaque cube registry differs from attachment support.
   Chest placement uses the registry default even with fancy leaves. */
static int block_opaque_cube_125(int id) {
    if (id == BLOCK_LEAVES || id == BLOCK_GLOWSTONE || id == BLOCK_TNT) return 1;
    return id != BLOCK_MOB_SPAWNER && block_is_normal_cube_125(id);
}

static int chest_wall_at(int x, int y, int z) {
    return block_opaque_cube_125(flat_get_block(x,y,z));
}

static void chest_on_block_placed(int x, int y, int z) {
    if (flat_get_block(x,y,z) != BLOCK_CHEST) return;
    chest_alloc_tile(x,y,z);
    g_save_dirty = 1;
    int facing = furnace_facing_from_yaw();
    static const int offsets[4][2] = {{-1,0},{1,0},{0,-1},{0,1}};
    for (int i=0; i<4; ++i) {
        int nx=x+offsets[i][0], nz=z+offsets[i][1];
        if (flat_get_block(nx,y,nz) != BLOCK_CHEST) continue;
        /* A pair can only face across the join. When placing from an
           end, keep the first latch direction unless a wall forces it. */
        int dx = nx == x, dz = nz == z;
        int negative = dx ? 4 : 2, positive = negative+1;
        if (facing != negative && facing != positive) {
            int neg_wall = chest_wall_at(x-dx,y,z-dz) || chest_wall_at(nx-dx,y,nz-dz);
            int pos_wall = chest_wall_at(x+dx,y,z+dz) || chest_wall_at(nx+dx,y,nz+dz);
            if (neg_wall != pos_wall) facing = pos_wall ? negative : positive;
            else facing = flat_get_meta(nx,y,nz) == negative ? negative : positive;
        }
        if (flat_get_meta(nx,y,nz)>=LOOT_DUNGEON && chest_alloc_tile(nx,y,nz)<0) continue;
        flat_set_meta_raw(nx,y,nz,facing);
        break;
    }
    flat_set_meta_raw(x,y,z,facing);
}

static void door_toggle_at_ex(int x, int y, int z, int player_action) {
    int id = flat_get_block(x, y, z);
    if (!block_is_door_id(id)) return;
    if (id == BLOCK_IRON_DOOR) return; /* Java iron doors ignore player click; redstone toggles them. */
    int ly = door_lower_y_at(x, y, z);
    int meta = flat_get_meta(x, ly, z);
    meta ^= 4;
    if (!g_mp_connected) flat_begin_persistent_edit();
    flat_set_meta_raw(x, ly, z, meta);
    if (flat_get_block(x, ly + 1, z) == id) flat_set_meta_raw(x, ly + 1, z, meta + 8);
    if (!g_mp_connected) flat_end_persistent_edit();
    pex_sound_play_at((meta & 4) ? "random.door_open" : "random.door_close", (float)x + 0.5f, (float)ly + 0.5f, (float)z + 0.5f, 1.0f, 0.9f+0.1f*pex_rand_float01());
    /* Only a local player click reaches PlayerController and swings the hand.
       Villager AI and other world-side door changes must not impersonate an
       input action or emit a client block-action packet. */
    if (player_action && g_mp_connected && !pex_net_send_block_interact(x, ly, z, 1))
        pex_net_send_block_action(PEX_BLOCK_PLACE, x, ly, z, 0, id);
    if (player_action) restart_hand_swing();
}

static void door_toggle_at(int x, int y, int z) {
    door_toggle_at_ex(x, y, z, 1);
}

static void door_break_at(int x, int y, int z, int drop_item) {
    int id = flat_get_block(x, y, z);
    if (!block_is_door_id(id)) return;
    int ly = door_lower_y_at(x, y, z);
    spawn_block_destroy_particles(x, ly, z, id);
    if (flat_get_block(x, ly + 1, z) == id) spawn_block_destroy_particles(x, ly + 1, z, id);
    flat_begin_persistent_edit();
    flat_set_block(x, ly + 1, z, 0);
    flat_set_block(x, ly, z, 0);
    flat_end_persistent_edit();
    if (drop_item) spawn_item_stack((float)x + 0.5f, (float)ly + 0.7f, (float)z + 0.5f, make_stack(door_item_for_block(id), 1, 0), 1);
}

static int place_door_from_item(int item_id, int x, int y, int z) {
    int block_id = (item_id == ITEM_DOOR_IRON) ? BLOCK_IRON_DOOR : BLOCK_WOOD_DOOR;
    if (y < FLAT_WORLD_Y_MIN || y + 1 > FLAT_WORLD_Y_MAX) return 0;
    if (!block_is_normal_cube_125(flat_get_block(x, y - 1, z))) return 0;
    if (flat_get_block(x, y, z) != 0 || flat_get_block(x, y + 1, z) != 0) return 0;
    if (flat_block_intersects_player(x, y, z) || flat_block_intersects_player(x, y + 1, z)) return 0;
    int dir = door_direction_from_yaw();

    int dx = 0, dz = 0;
    if (dir == 0) dz = 1;
    else if (dir == 1) dx = -1;
    else if (dir == 2) dz = -1;
    else dx = 1;

    int left_solid = (flat_block_blocks_snow(flat_get_block(x - dx, y, z - dz)) ? 1 : 0) +
                     (flat_block_blocks_snow(flat_get_block(x - dx, y + 1, z - dz)) ? 1 : 0);
    int right_solid = (flat_block_blocks_snow(flat_get_block(x + dx, y, z + dz)) ? 1 : 0) +
                      (flat_block_blocks_snow(flat_get_block(x + dx, y + 1, z + dz)) ? 1 : 0);
    int left_door = flat_get_block(x - dx, y, z - dz) == block_id || flat_get_block(x - dx, y + 1, z - dz) == block_id;
    int right_door = flat_get_block(x + dx, y, z + dz) == block_id || flat_get_block(x + dx, y + 1, z + dz) == block_id;
    if ((left_door && !right_door) || right_solid > left_solid) {
        dir = (dir - 1) & 3;
        dir += 4;
    }

    if (!g_mp_connected) flat_begin_persistent_edit();
    flat_set_block(x, y, z, block_id);
    flat_set_meta_raw(x, y, z, dir & 7);
    flat_set_block(x, y + 1, z, block_id);
    flat_set_meta_raw(x, y + 1, z, (dir & 7) + 8);
    if (!g_mp_connected) flat_end_persistent_edit();
    return 1;
}

static int flat_block_occludes_for_support(int id);

static int block_is_torch_id(int id) {
    return id == BLOCK_TORCH || id == BLOCK_REDSTONE_TORCH_OFF || id == BLOCK_REDSTONE_TORCH_ON;
}

static int placement_stairs(int id) {
    return id == BLOCK_WOOD_STAIRS || id == BLOCK_COBBLE_STAIRS || id == BLOCK_BRICK_STAIRS ||
           id == BLOCK_STONE_BRICK_STAIRS || id == BLOCK_NETHER_BRICK_STAIRS;
}

static int torch_can_stay_with_meta(int x, int y, int z, int meta) {
    switch (meta & 7) {
        case 1: return block_is_normal_cube_125(flat_get_block(x-1,y,z));
        case 2: return block_is_normal_cube_125(flat_get_block(x+1,y,z));
        case 3: return block_is_normal_cube_125(flat_get_block(x,y,z-1));
        case 4: return block_is_normal_cube_125(flat_get_block(x,y,z+1));
        default: {
            int id = flat_get_block(x,y-1,z);
            return block_is_normal_cube_125(id) || id == BLOCK_FENCE || id == BLOCK_NETHER_BRICK_FENCE ||
                   id == BLOCK_GLASS || (placement_stairs(id) && (flat_get_meta(x,y-1,z) & 4));
        }
    }
}

static int torch_meta_from_placement_face(int x, int y, int z, int face) {
    int preferred = 6 - face;
    if (face >= 1 && face <= 5 && torch_can_stay_with_meta(x,y,z,preferred)) return preferred;
    for (int m = 1; m <= 5; ++m) if (torch_can_stay_with_meta(x,y,z,m)) return m;
    return 0;
}

static int torch_can_place_at(int x, int y, int z) {
    return torch_meta_from_placement_face(x,y,z,1) != 0;
}

/* Encouragement controls spread into air. Flammability controls destruction. */
typedef struct FireFuel { unsigned char encouragement, flammability; } FireFuel;
static const FireFuel fire_materials[256] = {
    [BLOCK_PLANKS]={5,20}, [BLOCK_FENCE]={5,20}, [BLOCK_WOOD_STAIRS]={5,20},
    [BLOCK_LOG]={5,5}, [BLOCK_LEAVES]={30,60}, [BLOCK_BOOKSHELF]={30,20},
    [BLOCK_TNT]={15,100}, [BLOCK_TALL_GRASS]={60,100}, [BLOCK_WOOL]={30,60},
    [BLOCK_VINE]={15,100}
};

static int fire_fuel_125(int id) {
    return fire_materials[(unsigned char)id].encouragement;
}

static int fire_ground_125(int x, int y, int z) {
    int below = flat_get_block(x,y-1,z);
    return block_is_normal_cube_125(below) || fire_fuel_125(below);
}

static int fire_supported_125(int x, int y, int z) {
    return fire_ground_125(x,y,z) || fire_fuel_125(flat_get_block(x,y+1,z)) ||
        fire_fuel_125(flat_get_block(x-1,y,z)) || fire_fuel_125(flat_get_block(x+1,y,z)) ||
        fire_fuel_125(flat_get_block(x,y,z-1)) || fire_fuel_125(flat_get_block(x,y,z+1));
}

static int ladder_supported(int x, int y, int z, int face) {
    if (face < 2 || face > 5) return 0;
    return block_is_normal_cube_125(flat_get_block(x+(face==4)-(face==5),y,z+(face==2)-(face==3)));
}

static int ladder_orientation(int x, int y, int z, int clicked) {
    if (ladder_supported(x,y,z,clicked)) return clicked;
    for (int face=2; face<=5; ++face)
        if (ladder_supported(x,y,z,face)) return face;
    return 0;
}

static int ladder_can_attach_to_face(int face) {
    return face >= 2 && face <= 5;
}

static int block_is_pressure_plate(int id) {
    return id == BLOCK_STONE_PRESSURE_PLATE || id == BLOCK_WOOD_PRESSURE_PLATE;
}

static int block_is_button_or_lever(int id) {
    return id == BLOCK_STONE_BUTTON || id == BLOCK_LEVER;
}

static int flat_block_occludes_for_support(int id) {
    if (id == 0 || block_is_liquid(id)) return 0;
    if (id == BLOCK_SLAB || id == BLOCK_WOOD_STAIRS || id == BLOCK_COBBLE_STAIRS ||
        id == BLOCK_BRICK_STAIRS || id == BLOCK_STONE_BRICK_STAIRS || id == BLOCK_NETHER_BRICK_STAIRS ||
        id == BLOCK_FENCE || id == BLOCK_NETHER_BRICK_FENCE || id == BLOCK_GLASS_PANE ||
        id == BLOCK_IRON_BARS || id == BLOCK_CACTUS || block_is_door_id(id) ||
        id == BLOCK_LADDER || id == BLOCK_RAILS || id == BLOCK_POWERED_RAIL ||
        id == BLOCK_DETECTOR_RAIL || block_is_pressure_plate(id) || id == BLOCK_STONE_BUTTON ||
        id == BLOCK_LEVER || id == BLOCK_TORCH || id == BLOCK_REDSTONE_TORCH_OFF ||
        id == BLOCK_REDSTONE_TORCH_ON || id == BLOCK_SNOW_LAYER || id == BLOCK_REDSTONE_WIRE ||
        id == BLOCK_TALL_GRASS || id == BLOCK_DEAD_BUSH || id == BLOCK_VINE ||
        id == BLOCK_LILY_PAD || id == BLOCK_NETHER_WART || id == BLOCK_END_PORTAL ||
        id == BLOCK_SIGN_POST || id == BLOCK_WALL_SIGN) return 0;
    return 1;
}

static int block_supports_attached_side(int x, int y, int z, int side_meta) {
    if (side_meta == 1) return block_is_normal_cube_125(flat_get_block(x - 1, y, z));
    if (side_meta == 2) return block_is_normal_cube_125(flat_get_block(x + 1, y, z));
    if (side_meta == 3) return block_is_normal_cube_125(flat_get_block(x, y, z - 1));
    if (side_meta == 4) return block_is_normal_cube_125(flat_get_block(x, y, z + 1));
    return 0;
}

static int side_meta_from_placement_face(int face) {
    if (face == 5) return 1; /* support is west of the new block */
    if (face == 4) return 2; /* support is east */
    if (face == 3) return 3; /* support is north */
    if (face == 2) return 4; /* support is south */
    return 0;
}

static int lever_meta_from_placement_face(int face) {
    if (face == 1) {
        int yaw4 = (int)floorf(g_player_yaw * 4.0f / 360.0f + 0.5f) & 3;
        return (yaw4 & 1) ? 5 : 6;
    }
    return side_meta_from_placement_face(face);
}

static int lever_can_stay_with_meta(int x, int y, int z, int meta) {
    int side = meta & 7;
    if (side == 5 || side == 6) return block_is_normal_cube_125(flat_get_block(x, y - 1, z));
    return block_supports_attached_side(x, y, z, side);
}

static int redstone_active_source_at(int x, int y, int z) {
    int id = flat_get_block(x, y, z);
    int meta = flat_get_meta(x, y, z);
    if (id == BLOCK_STONE_BUTTON || id==BLOCK_DETECTOR_RAIL) return (meta & 8) ? 15 : 0;
    if (id == BLOCK_LEVER) return (meta & 8) ? 15 : 0;
    if (block_is_pressure_plate(id)) return (meta & 1) ? 15 : 0;
    if (id == BLOCK_REDSTONE_TORCH_ON) return 15;
    return 0;
}

static int attached_source_powers_block(int sx, int sy, int sz, int x, int y, int z) {
    int id = flat_get_block(sx, sy, sz);
    int meta = flat_get_meta(sx, sy, sz);
    if ((id != BLOCK_STONE_BUTTON && id != BLOCK_LEVER) || !(meta & 8)) return 0;
    int side = meta & 7;
    if (side == 1) return x == sx - 1 && y == sy && z == sz;
    if (side == 2) return x == sx + 1 && y == sy && z == sz;
    if (side == 3) return x == sx && y == sy && z == sz - 1;
    if (side == 4) return x == sx && y == sy && z == sz + 1;
    if (side == 5 || side == 6) return x == sx && y == sy - 1 && z == sz;
    return 0;
}

static const int circuit_dx[]={0,1,0,-1}, circuit_dz[]={-1,0,1,0};

static int repeater_points_to(int x,int y,int z,int tx,int ty,int tz) {
    int dir=flat_get_meta(x,y,z)&3;
    return y==ty && x+circuit_dx[dir]==tx && z+circuit_dz[dir]==tz;
}

static int torch_support(int meta,int *x,int *y,int *z) {
    switch (meta&7) {
        case 1: --*x; break;
        case 2: ++*x; break;
        case 3: --*z; break;
        case 4: ++*z; break;
        default: --*y; break;
    }
    return flat_get_block(*x,*y,*z);
}

static int redstone_source_to(int x,int y,int z,int tx,int ty,int tz) {
    int id=flat_get_block(x,y,z);
    if (id==BLOCK_REDSTONE_REPEATER_ON) return repeater_points_to(x,y,z,tx,ty,tz);
    if (id==BLOCK_REDSTONE_TORCH_ON) {
        torch_support(flat_get_meta(x,y,z),&x,&y,&z);
        return x!=tx || y!=ty || z!=tz;
    }
    return redstone_active_source_at(x,y,z)>0;
}

static int redstone_is_strongly_powered(int x, int y, int z) {
    if (!flat_in_bounds(x, y, z)) return 0;
    int above=flat_get_block(x,y+1,z);
    if ((block_is_pressure_plate(above) && (flat_get_meta(x,y+1,z)&1)) ||
        (above==BLOCK_DETECTOR_RAIL && (flat_get_meta(x,y+1,z)&8))) return 1;

    static const int d[6][3] = {{1,0,0},{-1,0,0},{0,0,1},{0,0,-1},{0,1,0},{0,-1,0}};
    for (int i = 0; i < 6; i++) {
        int sx = x + d[i][0], sy = y + d[i][1], sz = z + d[i][2];
        if (attached_source_powers_block(sx, sy, sz, x, y, z)) return 1;
        int id=flat_get_block(sx,sy,sz);
        if (id==BLOCK_REDSTONE_TORCH_ON && sy==y-1) return 1;
        if (id==BLOCK_REDSTONE_REPEATER_ON && repeater_points_to(sx,sy,sz,x,y,z)) return 1;
    }
    return 0;
}

static int redstone_wire_strength_at(int x, int y, int z) {
    return flat_get_block(x, y, z) == BLOCK_REDSTONE_WIRE ? (flat_get_meta(x, y, z) & 15) : 0;
}

static int wire_connections(int x,int y,int z) {
    int mask=0;
    for (int d=0;d<4;d++) {
        int a=x+circuit_dx[d],c=z+circuit_dz[d],id=flat_get_block(a,y,c);
        int cube=block_is_normal_cube_125(id);
        if (id==BLOCK_REDSTONE_WIRE || id==BLOCK_LEVER || id==BLOCK_STONE_BUTTON ||
            id==BLOCK_DETECTOR_RAIL || block_is_pressure_plate(id) ||
            id==BLOCK_REDSTONE_TORCH_ON || id==BLOCK_REDSTONE_TORCH_OFF ||
            ((id==BLOCK_REDSTONE_REPEATER_ON || id==BLOCK_REDSTONE_REPEATER_OFF) &&
             !((flat_get_meta(a,y,c)^d)&1)) ||
            ((!cube || !block_is_normal_cube_125(flat_get_block(x,y+1,z))) &&
             flat_get_block(a,y+(cube ? 1 : -1),c)==BLOCK_REDSTONE_WIRE)) mask|=1<<d;
    }
    return mask;
}

static int wire_powers(int x,int y,int z,int tx,int ty,int tz) {
    if (!redstone_wire_strength_at(x,y,z)) return 0;
    if (ty!=y) return ty<y;
    int mask=wire_connections(x,y,z);
    if (!mask) return 1;
    /* A straight run feeds its ends. Corners and junctions feed only below. */
    if (tx!=x) return !(mask&5) && (mask&(tx>x ? 8 : 2))!=0;
    return !(mask&10) && (mask&(tz>z ? 1 : 4))!=0;
}

static int powered_cube(int x,int y,int z) {
    if (!block_is_normal_cube_125(flat_get_block(x,y,z))) return 0;
    if (redstone_is_strongly_powered(x,y,z) || redstone_wire_strength_at(x,y+1,z)) return 1;
    for (int d=0;d<4;d++) if (wire_powers(x+circuit_dx[d],y,z+circuit_dz[d],x,y,z)) return 1;
    return 0;
}

static int redstone_calc_wire_strength_at(int x, int y, int z) {
    int best = 0;
    static const int d[6][3] = {{1,0,0},{-1,0,0},{0,0,1},{0,0,-1},{0,1,0},{0,-1,0}};
    for (int i = 0; i < 6; i++) {
        int nx = x + d[i][0], ny = y + d[i][1], nz = z + d[i][2];
        int cube=block_is_normal_cube_125(flat_get_block(nx,ny,nz));
        if (redstone_source_to(nx,ny,nz,x,y,z) || (cube && redstone_is_strongly_powered(nx,ny,nz))) return 15;
        if (ny!=y) continue;
        int w=redstone_wire_strength_at(nx,y,nz);
        if (w-1>best) best=w-1;
        if (cube && block_is_normal_cube_125(flat_get_block(x,y+1,z))) continue;
        w=redstone_wire_strength_at(nx,y+(cube ? 1 : -1),nz);
        if (w-1>best) best=w-1;
    }
    if (best < 0) best = 0;
    if (best > 15) best = 15;
    return best;
}

static int redstone_receives_power(int x, int lower_y, int z, int height) {
    static const int d[6][3] = {{1,0,0},{-1,0,0},{0,0,1},{0,0,-1},{0,1,0},{0,-1,0}};
    for (int half = 0; half < height; half++) {
        int y = lower_y + half;
        if (redstone_is_strongly_powered(x, y, z)) return 1;
        for (int i = 0; i < 6; i++) {
            int nx = x + d[i][0], ny = y + d[i][1], nz = z + d[i][2];
            if (redstone_source_to(nx,ny,nz,x,y,z)) return 1;
            if (wire_powers(nx,ny,nz,x,y,z)) return 1;
            if (powered_cube(nx,ny,nz)) return 1;
        }
    }
    return 0;
}

static int repeater_input(int x,int y,int z,int meta) {
    int a=x-circuit_dx[meta&3], c=z-circuit_dz[meta&3];
    return redstone_wire_strength_at(a,y,c) || redstone_source_to(a,y,c,x,y,z) ||
           powered_cube(a,y,c);
}

static int torch_input(int x,int y,int z,int meta) {
    torch_support(meta,&x,&y,&z);
    return powered_cube(x,y,z);
}

static void circuit_schedule(int x,int y,int z,int id,int delay) {
    for (int i=0;i<g_circuit_count;i++) {
        CircuitTick *t=&g_circuit_ticks[i];
        if (t->x==x && t->y==y && t->z==z && t->id==id) return;
    }
    if (g_circuit_count<MAX_CIRCUIT_TICKS)
        g_circuit_ticks[g_circuit_count++]=(CircuitTick){x,y,z,id,delay};
}

static void circuit_check(int x,int y,int z,int id) {
    int meta=flat_get_meta(x,y,z);
    if (id==BLOCK_REDSTONE_LAMP_ON || id==BLOCK_REDSTONE_LAMP_OFF) {
        int powered=redstone_receives_power(x,y,z,1);
        if (powered && id==BLOCK_REDSTONE_LAMP_OFF) flat_set_block(x,y,z,BLOCK_REDSTONE_LAMP_ON);
        if (!powered && id==BLOCK_REDSTONE_LAMP_ON) circuit_schedule(x,y,z,id,4);
    } else if (id==BLOCK_REDSTONE_REPEATER_ON || id==BLOCK_REDSTONE_REPEATER_OFF) {
        if (repeater_input(x,y,z,meta)!=(id==BLOCK_REDSTONE_REPEATER_ON))
            circuit_schedule(x,y,z,id,2+2*(meta>>2));
    } else { /* Sample the support when the scheduled tick runs. */
        circuit_schedule(x,y,z,id,2);
    }
}

static void redstone_set_door_open_if_needed(int x, int y, int z) {
    int id = flat_get_block(x, y, z);
    if (!block_is_door_id(id)) return;
    int ly = door_lower_y_at(x, y, z);
    int lower_meta = flat_get_meta(x, ly, z);
    int should_open = redstone_receives_power(x, ly, z, 2);
    int is_open = (lower_meta & 4) ? 1 : 0;
    if (should_open == is_open) return;
    pex_sound_play_at(should_open ? "random.door_open" : "random.door_close",
                      x+0.5f, ly+0.5f, z+0.5f, 1.0f, 0.9f+0.1f*pex_rand_float01());
    lower_meta = should_open ? (lower_meta | 4) : (lower_meta & ~4);
    flat_set_meta_raw(x, ly, z, lower_meta);
    if (flat_get_block(x, ly + 1, z) == id) flat_set_meta_raw(x, ly + 1, z, lower_meta + 8);
}

static int prime_tnt(int x,int y,int z,int chain);

static int powered_rail_axis_x(int shape) {
    return shape>=1 && shape<=3;
}

/* Follow one axis for up to eight links. The uphill end connects one
   block higher. At the other end a descending rail may be one lower. */
static int rail_has_source(int x,int y,int z,int shape,int step,int depth) {
    if (depth==8) return 0;
    int axis=powered_rail_axis_x(shape);
    int up=shape==(axis ? (step>0 ? 2 : 3) : (step>0 ? 5 : 4));
    if (axis) x+=step;
    else z+=step;
    for (int h=y+up;h>=y+(up ? 1 : -1);--h) {
        if (flat_get_block(x,h,z)!=BLOCK_POWERED_RAIL) continue;
        int meta=flat_get_meta(x,h,z);
        if (!(meta&8) || powered_rail_axis_x(meta&7)!=axis) continue;
        if (redstone_receives_power(x,h,z,1) || rail_has_source(x,h,z,meta&7,step,depth+1)) return 1;
    }
    return 0;
}

static int update_powered_rail(int x,int y,int z) {
    int meta=flat_get_meta(x,y,z);
    int powered=redstone_receives_power(x,y,z,1) ||
                rail_has_source(x,y,z,meta&7,-1,0) || rail_has_source(x,y,z,meta&7,1,0);
    if (powered==!!(meta&8)) return 0;
    flat_set_meta_raw(x,y,z,meta^8);
    return 1;
}

#include "piston.c"

static void redstone_notify_device(int x,int y,int z,int id,int notify_hinge) {
    if (piston_base(id)) piston_check(x,y,z,id);
    else if (block_is_door_id(id)) {
        if (!notify_hinge && !redstone_receives_power(x,door_lower_y_at(x,y,z),z,2)) return;
        redstone_set_door_open_if_needed(x, y, z);
    } else if (id==BLOCK_FENCE_GATE || id==BLOCK_TRAPDOOR) {
        int meta=flat_get_meta(x,y,z), powered=redstone_receives_power(x,y,z,1);
        if ((!notify_hinge && !powered) || powered==!!(meta&4)) return;
        flat_set_meta_raw(x,y,z,meta^4);
        pex_sound_play_at(powered ? "random.door_open" : "random.door_close",
                          x+.5f,y+.5f,z+.5f,1.f,.9f+.1f*pex_rand_float01());
    } else if (!g_mp_connected && (id==BLOCK_REDSTONE_LAMP_ON || id==BLOCK_REDSTONE_LAMP_OFF ||
               id==BLOCK_REDSTONE_REPEATER_ON || id==BLOCK_REDSTONE_REPEATER_OFF ||
               id==BLOCK_REDSTONE_TORCH_ON || id==BLOCK_REDSTONE_TORCH_OFF)) {
        circuit_check(x,y,z,id);
    } else if (id==BLOCK_TNT && !g_mp_connected && redstone_receives_power(x,y,z,1)) {
        prime_tnt(x,y,z,0);
    } else if (id == BLOCK_DISPENSER && !g_mp_connected) {
        int powered=redstone_receives_power(x,y,z,2);
        int idx=powered ? chest_alloc_tile(x,y,z) : chest_find_tile(x,y,z);
        if (idx<0) return;
        if (powered && !dispenser_powered[idx] && !dispenser_due[idx])
            dispenser_due[idx]=g_ingame_ticks+4;
        dispenser_powered[idx]=powered;
    } else if (id == BLOCK_NOTE_BLOCK && !g_mp_connected) {
        int powered = redstone_receives_power(x, y, z, 1);
        if (powered != (flat_get_meta(x,y,z) & 1)) {
            flat_set_meta_raw(x,y,z,powered);
            if (powered) play_note_block(x,y,z,0);
        }
    }
}

typedef struct { int x,y,z; } PowerChange;

static int power_change_append(PowerChange **list,PowerChange *local,size_t *count,size_t *capacity,
                               int x,int y,int z) {
    if (*count==*capacity) {
        PowerChange *more=malloc(2*(*capacity)*sizeof(*more));
        if (!more) return 0;
        memcpy(more,*list,*count*sizeof(*more));
        if (*list!=local) free(*list);
        *list=more;
        *capacity*=2;
    }
    (*list)[(*count)++]=(PowerChange){x,y,z};
    return 1;
}

static void redstone_update_near(int cx, int cy, int cz) {
    if (g_mp_connected) return;
    /* Follow strength changes instead of scanning a fixed slice of terrain.
       Two face steps include a conductor, or dust one step up or down. */
    PowerChange local[64]={{cx,cy,cz}}, *changes=local;
    size_t count=1, capacity=ARRAY_COUNT(local);
    flat_begin_persistent_edit();
    for (size_t i=0;i<count;i++) {
        PowerChange p=changes[i];
        for (int dy=-2;dy<=2;dy++) for (int dx=-2;dx<=2;dx++) {
            int r=2-abs(dx)-abs(dy);
            for (int dz=-r;dz<=r;dz++) {
                int x=p.x+dx,y=p.y+dy,z=p.z+dz;
                if (flat_get_block(x,y,z)!=BLOCK_REDSTONE_WIRE) continue;
                int now=redstone_calc_wire_strength_at(x,y,z);
                /* Adding a branch can redirect an already powered wire
                   without changing its level. Recheck its outputs once. */
                if (now==(flat_get_meta(x,y,z)&15)) {
                    if (i==0 && now && (dx || dz) && abs(dx)+abs(dz)==1)
                        power_change_append(&changes,local,&count,&capacity,x,y,z);
                    continue;
                }
                if (!power_change_append(&changes,local,&count,&capacity,x,y,z)) continue;
                flat_set_meta_raw(x,y,z,now);
            }
        }
    }
    size_t dust_end=count;
    /* A torch changing the dust on its support receives the feedback
       update before the other torches attached to that support. */
    int origin=flat_get_block(cx,cy,cz);
    if (count>1 && (origin==BLOCK_REDSTONE_TORCH_ON || origin==BLOCK_REDSTONE_TORCH_OFF))
        circuit_check(cx,cy,cz,origin);
    /* Notify receivers only after dust settles. A dispenser also checks
       power at the cell over it. Both door halves route to the lower one. */
    for (size_t i=0;i<count;i++) {
        PowerChange p=changes[i];
        int source=flat_get_block(p.x,p.y,p.z);
        int signal=!source || block_is_liquid(source) || source==BLOCK_LEVER || source==BLOCK_STONE_BUTTON ||
            source==BLOCK_DETECTOR_RAIL || block_is_pressure_plate(source) ||
            source==BLOCK_REDSTONE_WIRE || source==BLOCK_REDSTONE_TORCH_ON ||
            source==BLOCK_REDSTONE_TORCH_OFF || source==BLOCK_REDSTONE_REPEATER_ON ||
            source==BLOCK_REDSTONE_REPEATER_OFF;
        for (int dy=-2;dy<=2;dy++) for (int dx=-2;dx<=2;dx++) {
            int r=2-abs(dx)-abs(dy);
            for (int dz=-r;dz<=r;dz++) {
                int x=p.x+dx,y=p.y+dy,z=p.z+dz;
                int distance=abs(dx)+abs(dy)+abs(dz);
                int id=flat_get_block(x,y,z);
                if (id==BLOCK_RAILS && signal && distance==1) rail_refresh_shape(x,y,z);
                if (id==BLOCK_POWERED_RAIL && update_powered_rail(x,y,z))
                    power_change_append(&changes,local,&count,&capacity,x,y,z);
                /* Powered rails propagate along track but emit no redstone. */
                if (i>=dust_end) continue;
                if (!distance && (id==BLOCK_REDSTONE_TORCH_ON || id==BLOCK_REDSTONE_TORCH_OFF) &&
                    torch_input(x,y,z,flat_get_meta(x,y,z))!=(id==BLOCK_REDSTONE_TORCH_ON)) continue;
                if (distance==2 && (id==BLOCK_REDSTONE_TORCH_ON || id==BLOCK_REDSTONE_TORCH_OFF)) {
                    /* Only a signal at the torch's support can reach it
                       indirectly. An edit two cells away through air cannot. */
                    int a=x,b=y,c=z;
                    torch_support(flat_get_meta(x,y,z),&a,&b,&c);
                    if (!signal || abs(a-p.x)+abs(b-p.y)+abs(c-p.z)!=1) continue;
                }
                if (distance==2 && piston_base(id)) {
                    /* Quasi-connectivity samples power above only when the
                       piston actually receives a neighbor notification. */
                    int reaches=source==BLOCK_REDSTONE_WIRE ||
                        source==BLOCK_REDSTONE_TORCH_ON || source==BLOCK_REDSTONE_TORCH_OFF;
                    for (int s=0;!reaches && s<6;s++) {
                        int a=p.x+piston_dx[s],b=p.y+piston_dy[s],c=p.z+piston_dz[s];
                        if (abs(a-x)+abs(b-y)+abs(c-z)!=1) continue;
                        if (source==BLOCK_LEVER || source==BLOCK_STONE_BUTTON) {
                            int u=p.x,v=p.y,w=p.z;
                            torch_support(flat_get_meta(u,v,w),&u,&v,&w);
                            reaches=u==a && v==b && w==c;
                        } else if (block_is_pressure_plate(source) || source==BLOCK_DETECTOR_RAIL)
                            reaches=s==0;
                        else if (source==BLOCK_REDSTONE_REPEATER_ON || source==BLOCK_REDSTONE_REPEATER_OFF)
                            reaches=repeater_points_to(p.x,p.y,p.z,a,b,c);
                        else if (!source || block_is_liquid(source)) reaches=block_is_normal_cube_125(flat_get_block(a,b,c));
                    }
                    if (!reaches) continue;
                }
                int via_cube=(id==BLOCK_FENCE_GATE || id==BLOCK_TRAPDOOR || block_is_door_id(id)) &&
                    distance==2 && (
                    (dx && block_is_normal_cube_125(flat_get_block(p.x+(dx>0?1:-1),p.y,p.z))) ||
                    (dy && block_is_normal_cube_125(flat_get_block(p.x,p.y+(dy>0?1:-1),p.z))) ||
                    (dz && block_is_normal_cube_125(flat_get_block(p.x,p.y,p.z+(dz>0?1:-1)))));
                redstone_notify_device(x,y,z,id,signal && (distance==1 || via_cube));
                if (distance==2 && dy<=0 && flat_get_block(x,y-1,z)==BLOCK_DISPENSER)
                    redstone_notify_device(x,y-1,z,BLOCK_DISPENSER,0);
            }
        }
    }
    if (changes!=local) free(changes);
    piston_dispatch();
    flat_end_persistent_edit();
}

/* Only transitions to off count. A subsequent neighbor update can relight
   the torch once the oldest of eight transitions is over 60 ticks old. */
static int torch_burned_out(int x,int y,int z,int shutting_off) {
    int kept=0,local=0;
    for (int i=0;i<torch_change_count;i++) {
        TorchChange t=torch_changes[i];
        if ((unsigned)g_ingame_ticks-(unsigned)t.tick>60) continue;
        torch_changes[kept++]=t;
        if (t.x==x && t.y==y && t.z==z) local++;
    }
    torch_change_count=kept;
    if (shutting_off) {
        if (kept==MAX_CIRCUIT_TICKS) {
            --torch_change_count;
            memmove(torch_changes,torch_changes+1,torch_change_count*sizeof(TorchChange));
        }
        torch_changes[torch_change_count++]=(TorchChange){x,y,z,g_ingame_ticks};
        if (++local>=8) {
            pex_sound_play_at("random.fizz",x+.5f,y+.5f,z+.5f,.5f,2.6f+(pex_rand_float01()-pex_rand_float01())*.8f);
            for (int i=0;i<5;i++) add_smoke_particle(x+.2f+.6f*pex_rand_float01(),
                y+.2f+.6f*pex_rand_float01(),z+.2f+.6f*pex_rand_float01(),0,0,0,1);
        }
    }
    return local>=8;
}

static void update_circuits(void) {
    /* Equal deadlines run in insertion order. Remove only the current
       entry so later ticks still suppress duplicate neighbor requests.
       Anything appended during dispatch starts aging next game tick. */
    int pending=g_circuit_count;
    piston_advance();
    for (int i=0;pending>0;--pending) {
        CircuitTick t=g_circuit_ticks[i];
        if (!flat_chunk_has_render_data_at_block(t.x,t.z) ||
            --g_circuit_ticks[i].remaining>0) { ++i; continue; }
        --g_circuit_count;
        memmove(g_circuit_ticks+i,g_circuit_ticks+i+1,
                (g_circuit_count-i)*sizeof(*g_circuit_ticks));
        int x=t.x,y=t.y,z=t.z,id=t.id;
        if (flat_get_block(x,y,z)!=id) continue;
        int meta=flat_get_meta(x,y,z), next=id;
        if (piston_base(id)) { piston_act(x,y,z,id,meta); continue; }
        if (id==BLOCK_REDSTONE_LAMP_ON) {
            if (!redstone_receives_power(x,y,z,1)) next=BLOCK_REDSTONE_LAMP_OFF;
        } else if (id==BLOCK_REDSTONE_REPEATER_OFF) {
            next=BLOCK_REDSTONE_REPEATER_ON; /* Stretch a short input pulse. */
        } else if (id==BLOCK_REDSTONE_REPEATER_ON) {
            if (!repeater_input(x,y,z,meta)) next=BLOCK_REDSTONE_REPEATER_OFF;
        } else if (id==BLOCK_REDSTONE_TORCH_ON || id==BLOCK_REDSTONE_TORCH_OFF) {
            int powered=torch_input(x,y,z,meta);
            if (powered && id==BLOCK_REDSTONE_TORCH_ON) {
                torch_burned_out(x,y,z,1);
                next=BLOCK_REDSTONE_TORCH_OFF;
            } else if (!powered && id==BLOCK_REDSTONE_TORCH_OFF && !torch_burned_out(x,y,z,0)) {
                next=BLOCK_REDSTONE_TORCH_ON;
            }
        }
        if (next==id) continue;
        flat_begin_persistent_edit();
        flat_set_block(x,y,z,next);
        flat_set_meta_raw(x,y,z,meta);
        redstone_update_near(x,y,z);
        flat_end_persistent_edit();
    }
}

static int add_button_timer(int x, int y, int z) {
    int slot = -1;
    for (int i = 0; i < MAX_BUTTON_TIMERS; i++) {
        if (g_button_timers[i].active && g_button_timers[i].x == x && g_button_timers[i].y == y && g_button_timers[i].z == z) {
            slot = i;
            break;
        }
        if (slot < 0 && !g_button_timers[i].active) slot = i;
    }
    if (slot < 0) return 0;
    g_button_timers[slot].active = 1;
    g_button_timers[slot].x = x;
    g_button_timers[slot].y = y;
    g_button_timers[slot].z = z;
    g_button_timers[slot].ticks_left = 20;
    return 1;
}

static void press_button_at(int x, int y, int z) {
    int id = flat_get_block(x, y, z);
    if (id != BLOCK_STONE_BUTTON) return;
    int meta = flat_get_meta(x, y, z);
    if ((meta & 8) || (!g_mp_connected && !add_button_timer(x,y,z))) return;
    flat_begin_persistent_edit();
    flat_set_meta_raw(x, y, z, (meta & 7) | 8);
    flat_end_persistent_edit();
    pex_sound_play_at("random.click", (float)x + 0.5f, (float)y + 0.5f, (float)z + 0.5f, 0.30f, 0.6f);
    redstone_update_near(x, y, z);
    if (g_mp_connected && !pex_net_send_block_interact(x, y, z, 1))
        pex_net_send_block_action(PEX_BLOCK_PLACE, x, y, z, 0, id);
    restart_hand_swing();
}

static void toggle_lever_at(int x, int y, int z) {
    int id = flat_get_block(x, y, z);
    if (id != BLOCK_LEVER) return;
    int new_meta = flat_get_meta(x, y, z) ^ 8;
    flat_begin_persistent_edit();
    flat_set_meta_raw(x, y, z, new_meta);
    flat_end_persistent_edit();
    pex_sound_play_at("random.click", (float)x + 0.5f, (float)y + 0.5f, (float)z + 0.5f, 0.30f, (new_meta & 8) ? 0.6f : 0.5f);
    redstone_update_near(x, y, z);
    if (g_mp_connected && !pex_net_send_block_interact(x, y, z, 1))
        pex_net_send_block_action(PEX_BLOCK_PLACE, x, y, z, 0, id);
    restart_hand_swing();
}

static void plate_set_power(int x,int y,int z,int powered) {
    int meta=flat_get_meta(x,y,z);
    if (flat_get_block(x,y,z)==BLOCK_DETECTOR_RAIL) {
        if (!!(meta&8)==powered) return;
        flat_begin_persistent_edit();
        flat_set_meta_raw(x,y,z,meta^8);
        flat_end_persistent_edit();
        redstone_update_near(x,y,z);
        return;
    }
    if ((meta&1)==powered) return;
    flat_begin_persistent_edit();
    flat_set_meta_raw(x,y,z,powered);
    flat_end_persistent_edit();
    pex_sound_play_at("random.click",x+.5f,y+.1f,z+.5f,.3f,powered ? .6f : .5f);
    redstone_update_near(x,y,z);
}

/* Living entities trigger both plate types. Carts also trigger detector
   rails, while other nonliving entities trigger only wooden plates. */
enum { CONTACT_OTHER, CONTACT_LIVING, CONTACT_CART };
static void plate_contact(float px,float feet,float pz,float half,float height,int contact,
                          unsigned char *occupied) {
    for (int y=(int)floorf(feet);y<=floorf(feet+height);y++) {
        if (feet>=y+.875f || feet+height<=y) continue;
        for (int x=(int)floorf(px-half);x<=floorf(px+half);x++)
        for (int z=(int)floorf(pz-half);z<=floorf(pz+half);z++) {
            if (px+half<=x+.125f || px-half>=x+.875f || pz+half<=z+.125f || pz-half>=z+.875f) continue;
            int id=flat_get_block(x,y,z);
            if (id==BLOCK_DETECTOR_RAIL) {
                if (contact!=CONTACT_CART) continue;
            } else if (feet>=y+.25f || (id!=BLOCK_WOOD_PRESSURE_PLATE &&
                       !(contact==CONTACT_LIVING && id==BLOCK_STONE_PRESSURE_PLATE))) continue;
            int slot=-1;
            for (int i=0;i<MAX_PRESSURE_PLATE_TIMERS;i++) {
                PressurePlateTimer *pt=&g_pressure_plate_timers[i];
                if (!pt->active) { if (slot<0) slot=i; continue; }
                if (pt->x==x && pt->y==y && pt->z==z) { slot=i; break; }
            }
            if (slot<0) continue;
            PressurePlateTimer *pt=&g_pressure_plate_timers[slot];
            int mask=id==BLOCK_DETECTOR_RAIL ? 8 : 1;
            if (!pt->active || !(flat_get_meta(x,y,z)&mask)) {
                *pt=(PressurePlateTimer){1,x,y,z,20};
                plate_set_power(x,y,z,1);
            }
            occupied[slot]=1;
        }
    }
}

static void update_buttons_and_plates(void) {
    /* The server sends the authoritative powered metadata.  Local timers and
       pressure-plate scans could otherwise toggle blocks without an S22/S23
       update and leave collision/redstone state divergent from the server. */
    if (g_mp_connected) return;
    for (int i = 0; i < MAX_BUTTON_TIMERS; i++) {
        ButtonTimer *bt = &g_button_timers[i];
        if (!bt->active || !flat_chunk_has_render_data_at_block(bt->x,bt->z)) continue;
        if (flat_get_block(bt->x, bt->y, bt->z) != BLOCK_STONE_BUTTON) { bt->active = 0; continue; }
        if (--bt->ticks_left <= 0) {
            int meta = flat_get_meta(bt->x, bt->y, bt->z);
            if (meta & 8) {
                flat_begin_persistent_edit();
                flat_set_meta_raw(bt->x, bt->y, bt->z, meta & 7);
                flat_end_persistent_edit();
                pex_sound_play_at("random.click", (float)bt->x + 0.5f, (float)bt->y + 0.5f, (float)bt->z + 0.5f, 0.30f, 0.5f);
                redstone_update_near(bt->x, bt->y, bt->z);
                if (g_mp_connected) pex_net_send_block_action(PEX_BLOCK_PLACE, bt->x, bt->y, bt->z, 0, BLOCK_STONE_BUTTON);
            }
            bt->active = 0;
        }
    }

    unsigned char occupied[MAX_PRESSURE_PLATE_TIMERS]={0};
    for (int i=0;i<MAX_PRESSURE_PLATE_TIMERS;i++) {
        PressurePlateTimer *pt=&g_pressure_plate_timers[i];
        if (!pt->active || !flat_chunk_has_render_data_at_block(pt->x,pt->z)) continue;
        int id=flat_get_block(pt->x,pt->y,pt->z);
        if (!block_is_pressure_plate(id) && id!=BLOCK_DETECTOR_RAIL) pt->active=0;
        else pt->ticks_left--;
    }
    if (!g_player_dead) plate_contact(g_player_x,g_player_y-1.62f,g_player_z,.3f,1.8f,CONTACT_LIVING,occupied);
    for (int i=0;i<MAX_PASSIVE_MOBS;i++) {
        PassiveMob *m=&g_passive_mobs[i];
        if (m->active) plate_contact(m->x,m->y,m->z,m->width*.5f,m->height,CONTACT_LIVING,occupied);
    }
    for (int i=0;i<MAX_DROP_ENTITIES;i++) {
        FlatDroppedItem *d=&g_drops[i];
        if (d->active) plate_contact(d->x,d->y-.125f,d->z,.125f,.25f,CONTACT_OTHER,occupied);
    }
    for (int i=0;i<MAX_FALLING_BLOCK_ENTITIES;i++) {
        FlatFallingBlock *f=&g_falling_blocks[i];
        if (f->active) plate_contact(f->x,f->y-.49f,f->z,.49f,.98f,CONTACT_OTHER,occupied);
    }
    for (int i=0;i<MAX_PROJECTILE_ENTITIES;i++) {
        FlatProjectile *p=&g_projectiles[i];
        if (!p->active) continue;
        float half=projectile_half_width(p->type);
        plate_contact(p->x,p->y,p->z,half,2*half,CONTACT_OTHER,occupied);
    }
    for (int i=0;i<MAX_XP_ORBS;i++) {
        FlatXPOrb *o=&g_xp_orbs[i];
        if (o->active) plate_contact(o->x,o->y-.25f,o->z,.25f,.5f,CONTACT_OTHER,occupied);
    }
    for (int i=0;i<MAX_VEHICLE_ENTITIES;i++) {
        FlatVehicle *v=&g_vehicles[i];
        float half = vehicle_half_height(v->type);
        if (v->active) plate_contact(v->x,v->y-half,v->z,v->type==FLAT_VEHICLE_BOAT ? .75f : .49f,2*half,v->type==FLAT_VEHICLE_BOAT ? CONTACT_OTHER : CONTACT_CART,occupied);
    }
    for (int i=0;i<MAX_PRESSURE_PLATE_TIMERS;i++) {
        PressurePlateTimer *pt=&g_pressure_plate_timers[i];
        if (!pt->active || pt->ticks_left>0) continue;
        if (occupied[i]) pt->ticks_left=20;
        else {
            pt->active=0;
            plate_set_power(pt->x,pt->y,pt->z,0);
        }
    }
}

/* Material.isSolid differs from both movement collision and fluid blocking. */
static int placement_solid_material(int id) {
    if (id == BLOCK_STONE_PRESSURE_PLATE || id == BLOCK_WOOD_PRESSURE_PLATE || id == BLOCK_WEB) return 1;
    return block_material_blocks_liquid(id) && id != BLOCK_REEDS && id != BLOCK_LADDER &&
           id != BLOCK_PORTAL && id != BLOCK_END_PORTAL &&
           id != BLOCK_REDSTONE_REPEATER_OFF && id != BLOCK_REDSTONE_REPEATER_ON;
}

static int cactus_can_stay_at(int x, int y, int z) {
    int below = flat_get_block(x, y - 1, z);
    if (below != BLOCK_SAND && below != BLOCK_CACTUS) return 0;
    if (placement_solid_material(flat_get_block(x+1,y,z)) || placement_solid_material(flat_get_block(x-1,y,z)) ||
        placement_solid_material(flat_get_block(x,y,z+1)) || placement_solid_material(flat_get_block(x,y,z-1))) return 0;
    return 1;
}

static int reeds_can_stay_at(int x, int y, int z) {
    int below = flat_get_block(x, y - 1, z);
    if (below == BLOCK_REEDS) return 1;
    if (below != BLOCK_GRASS && below != BLOCK_DIRT && below != BLOCK_SAND) return 0;
    return block_is_water(flat_get_block(x + 1, y - 1, z)) || block_is_water(flat_get_block(x - 1, y - 1, z)) ||
           block_is_water(flat_get_block(x, y - 1, z + 1)) || block_is_water(flat_get_block(x, y - 1, z - 1));
}

static void drop_harvest_at(int x, int y, int z, int id, int meta, const ItemStack *tool);

static void drop_block_no_particles(int x, int y, int z, int drop_ok) {
    int id = flat_get_block(x, y, z);
    if (id == 0) return;
    int meta = flat_get_meta(x,y,z);
    flat_set_block(x, y, z, 0);
    if (drop_ok && id != BLOCK_SNOW_LAYER) drop_harvest_at(x,y,z,id,meta,NULL);
}

static int vine_supported_faces(int x,int y,int z,int faces) {
    static const int dx[]={0,-1,0,1}, dz[]={1,0,-1,0};
    int above=flat_get_block(x,y+1,z);
    int inherited=above==BLOCK_VINE ? flat_get_meta(x,y+1,z) : 0;
    for (int i=0;i<4;i++) {
        int bit=1<<i;
        if (!(faces&bit) || (inherited&bit)) continue;
        int a=x+dx[i],c=z+dz[i];
        /* A streamed-out neighbor cannot prove a vine has lost support. */
        if (!flat_chunk_generated_at_block(a,c)) continue;
        if (!vine_supports_attachment(flat_get_block(a,y,c))) faces&=~bit;
    }
    return faces || vine_supports_attachment(above) ? faces : -1;
}

static void update_vine_column(int x,int y,int z) {
    for (;y>=FLAT_WORLD_Y_MIN && flat_get_block(x,y,z)==BLOCK_VINE;y--) {
        int old=flat_get_meta(x,y,z)&15;
        int faces=vine_supported_faces(x,y,z,old);
        if (faces==old) break;
        if (faces<0) {
            /* Removal notifies the next vine through flat_set_block. */
            flat_set_block(x,y,z,0);
            break;
        }
        flat_set_meta_raw(x,y,z,faces);
    }
}

/* Java notifies the six face neighbors. Water beside a cane root is
   diagonal to the cane itself, so draining it alone does not break it. */
static void update_column_plant_neighbors(int x,int y,int z) {
    static const int dirs[6][3]={{-1,0,0},{1,0,0},{0,-1,0},{0,1,0},{0,0,-1},{0,0,1}};
    for (int i=0;i<6;i++) {
        int a=x+dirs[i][0], b=y+dirs[i][1], c=z+dirs[i][2];
        int id=flat_get_block(a,b,c);
        if (id==BLOCK_VINE) update_vine_column(a,b,c);
        if ((id==BLOCK_CACTUS && !cactus_can_stay_at(a,b,c)) ||
            (id==BLOCK_REEDS && !reeds_can_stay_at(a,b,c)))
            drop_block_no_particles(a,b,c,1);
    }
}

/* Check the old slope before removing the upper rail can flatten it.
   A rail needs both its floor and the block beneath its uphill end. */
static void update_rail_and_plant_support(int x, int y, int z, int id) {
    static const int dx[] = {-1,1,0,0}, dz[] = {0,0,1,-1};
    update_column_plant_neighbors(x,y,z);
    int solid = block_is_normal_cube_125(id);
    for (int i=0; i<4; ++i) {
        int nx=x+dx[i], nz=z+dz[i], side=flat_get_block(nx,y,nz);
        if (!solid && block_is_rail_id(side)) {
            int shape=flat_get_meta(nx,y,nz);
            if (side != BLOCK_RAILS) shape &= 7;
            if (shape == i+2) drop_block_no_particles(nx,y,nz,1);
        }
    }
    int above=flat_get_block(x,y+1,z);
    if ((!solid && block_is_rail_id(above)) ||
        (above == BLOCK_LILY_PAD && (!block_is_water(id) || flat_get_level(x,y,z))))
        drop_block_no_particles(x,y+1,z,1);
}

static void unsupported_block_neighbor_cleanup(int x, int y, int z) {
    int above = flat_get_block(x, y + 1, z);
    if (block_is_door_id(above) && !door_meta_is_upper(flat_get_meta(x,y+1,z)) &&
        !block_is_normal_cube_125(flat_get_block(x,y,z))) {
        door_break_at(x, y + 1, z, 1);
    }

    const int dirs[6][3] = {{0,1,0},{0,-1,0},{1,0,0},{-1,0,0},{0,0,1},{0,0,-1}};
    for (int i = 0; i < 6; i++) {
        int nx = x + dirs[i][0], ny = y + dirs[i][1], nz = z + dirs[i][2];
        int id = flat_get_block(nx, ny, nz);
        if (id == 0) continue;

        if (id == BLOCK_FIRE) {
            if (!fire_supported_125(nx,ny,nz)) flat_set_block(nx,ny,nz,0);
            continue;
        }
        if (id == BLOCK_SIGN_POST && !placement_solid_material(flat_get_block(nx,ny-1,nz))) {
            drop_block_no_particles(nx,ny,nz,1);
            continue;
        }
        if (id == BLOCK_LILY_PAD && !block_is_water(flat_get_block(nx,ny-1,nz))) {
            drop_block_no_particles(nx,ny,nz,1);
            continue;
        }
        if (id == BLOCK_TRAPDOOR && !ladder_supported(nx,ny,nz,2+(flat_get_meta(nx,ny,nz)&3))) {
            drop_block_no_particles(nx,ny,nz,1);
            continue;
        }
        if (id == BLOCK_TALL_GRASS || id == BLOCK_DEAD_BUSH ||
            id == BLOCK_SNOW_LAYER || id == BLOCK_CROPS || id == BLOCK_SAPLING ||
            id == BLOCK_PUMPKIN_STEM || id == BLOCK_MELON_STEM || id == BLOCK_NETHER_WART ||
            id == BLOCK_CAKE || id == BLOCK_REDSTONE_REPEATER_OFF || id == BLOCK_REDSTONE_REPEATER_ON ||
            id == BLOCK_YELLOW_FLOWER || id == BLOCK_RED_ROSE ||
            id == BLOCK_BROWN_MUSHROOM || id == BLOCK_RED_MUSHROOM ||
            block_is_pressure_plate(id) || block_is_rail_id(id) || id == BLOCK_REDSTONE_WIRE) {
            int below = flat_get_block(nx, ny - 1, nz);
            int ok = below != 0 && !block_is_liquid(below);
            if (block_is_rail_id(id) || id == BLOCK_REDSTONE_WIRE) ok = block_is_normal_cube_125(below);
            if (block_is_pressure_plate(id)) ok = block_is_normal_cube_125(below) || below == BLOCK_FENCE;
            if (id == BLOCK_CROPS || id == BLOCK_PUMPKIN_STEM || id == BLOCK_MELON_STEM) ok = below == BLOCK_FARMLAND;
            if (id == BLOCK_NETHER_WART) ok = below == BLOCK_SOUL_SAND;
            if (id == BLOCK_REDSTONE_REPEATER_OFF || id == BLOCK_REDSTONE_REPEATER_ON) ok = block_is_normal_cube_125(below);
            if (!ok) drop_block_no_particles(nx, ny, nz, 1);
            continue;
        }
        if (block_is_torch_id(id)) {
            int m = flat_get_meta(nx, ny, nz) & 7;
            if (m == 0) m = 5;
            if (!torch_can_stay_with_meta(nx, ny, nz, m)) drop_block_no_particles(nx, ny, nz, 1);
            continue;
        }
        if (id == BLOCK_LADDER || id == BLOCK_WALL_SIGN || block_is_button_or_lever(id)) {
            int m = flat_get_meta(nx, ny, nz) & 7;
            if (id == BLOCK_LADDER) {
                if (!ladder_supported(nx,ny,nz,m)) drop_block_no_particles(nx,ny,nz,1);
            } else if (id == BLOCK_WALL_SIGN) {
                int ok = 0;
                if (m == 2) ok = placement_solid_material(flat_get_block(nx, ny, nz + 1));
                else if (m == 3) ok = placement_solid_material(flat_get_block(nx, ny, nz - 1));
                else if (m == 4) ok = placement_solid_material(flat_get_block(nx + 1, ny, nz));
                else if (m == 5) ok = placement_solid_material(flat_get_block(nx - 1, ny, nz));
                if (!ok) drop_block_no_particles(nx, ny, nz, 1);
            } else if (id == BLOCK_LEVER) {
                if (!lever_can_stay_with_meta(nx, ny, nz, m)) drop_block_no_particles(nx, ny, nz, 1);
            } else if (!block_supports_attached_side(nx, ny, nz, m)) {
                drop_block_no_particles(nx, ny, nz, 1);
            }
            continue;
        }
    }
}
static int harvest_fortune(const ItemStack *tool) {
    int level = item_stack_enchant_level_125(tool, PEX_ENCHANT_FORTUNE);
    return level > 3 ? 3 : level;
}

static int harvest_sheared(int id, const ItemStack *tool) {
    return !stack_empty(tool) && tool->id == ITEM_SHEARS &&
           (id == BLOCK_LEAVES || id == BLOCK_TALL_GRASS || id == BLOCK_DEAD_BUSH || id == BLOCK_VINE);
}

static ItemStack harvest_stack(int id, int meta, const ItemStack *tool) {
    if (harvest_sheared(id,tool))
        return make_stack(id,1,id == BLOCK_VINE ? 0 : meta & 3);

    /* Only special Silk Touch results need overrides. The release's ice
       block returns no silk stack, and panes do not support Silk Touch. */
    int silk = item_stack_enchant_level_125(tool, PEX_ENCHANT_SILK_TOUCH);
    if (silk) {
        switch (id) {
            case BLOCK_STONE: case BLOCK_GRASS: case BLOCK_MYCELIUM: case BLOCK_GRAVEL:
            case BLOCK_GLASS: case BLOCK_COAL_ORE: case BLOCK_DIAMOND_ORE: case BLOCK_LAPIS_ORE:
            case BLOCK_BOOKSHELF: case BLOCK_CLAY: case BLOCK_SNOW_BLOCK: case BLOCK_GLOWSTONE:
            case BLOCK_MELON: case BLOCK_BROWN_MUSHROOM_CAP: case BLOCK_RED_MUSHROOM_CAP:
                return make_stack(id,1,0);
            case BLOCK_REDSTONE_ORE: case BLOCK_REDSTONE_ORE_GLOWING:
                return make_stack(BLOCK_REDSTONE_ORE,1,0);
            case BLOCK_LOG: case BLOCK_PLANKS: case BLOCK_LEAVES:
            case BLOCK_SANDSTONE: case BLOCK_STONE_BRICK:
                return make_stack(id,1,meta & 15);
            case BLOCK_REDSTONE_LAMP_ON: return make_stack(id,1,0);
            case BLOCK_DOUBLE_SLAB: return make_stack(BLOCK_SLAB,1,meta & 7);
            case BLOCK_SILVERFISH:
                return make_stack(meta == 1 ? BLOCK_COBBLESTONE : meta == 2 ? BLOCK_STONE_BRICK : BLOCK_STONE,1,0);
        }
    }

    int fortune = harvest_fortune(tool);
    if (id == BLOCK_GRAVEL)
        return make_stack(rand() % (10 - 3 * fortune) ? BLOCK_GRAVEL : ITEM_FLINT,1,0);
    if (id == BLOCK_TALL_GRASS) {
        int trials = 1 + rand() % (2 * fortune + 1), seeds = 0;
        for (int i = 0; i < trials; ++i) if (rand() % 8 == 0) ++seeds;
        return make_stack(seeds ? ITEM_SEEDS : 0,seeds,0);
    }
    int drop = block_drop_id(id), count = 1, damage = 0;
    switch (id) {
        case BLOCK_LOG: case BLOCK_SAPLING: case BLOCK_PLANKS:
        case BLOCK_STONE_BRICK: case BLOCK_SANDSTONE: damage = meta & 3; break;
        case BLOCK_WOOL: damage = meta & 15; break;
        case BLOCK_DOUBLE_SLAB: count = 2; damage = meta & 7; break;
        case BLOCK_SLAB: damage = meta & 7; break;
        case BLOCK_LAPIS_ORE: case BLOCK_COAL_ORE: case BLOCK_DIAMOND_ORE: {
            int multiplier = fortune ? rand() % (fortune + 2) : 1;
            if (id == BLOCK_LAPIS_ORE) { damage = 4; count = 4 + rand() % 5; }
            if (multiplier > 1) count *= multiplier;
            break;
        }
        case BLOCK_REDSTONE_ORE: case BLOCK_REDSTONE_ORE_GLOWING:
            count = 4 + rand() % 2;
            count += rand() % (fortune + 1);
            break;
        case BLOCK_CLAY: case BLOCK_SNOW_BLOCK: count = 4; break;
        case BLOCK_BOOKSHELF: count = 3; break;
        case BLOCK_GLOWSTONE: case BLOCK_MELON:
            count = id == BLOCK_GLOWSTONE ? 2 + rand() % 3 : 3 + rand() % 5;
            count += rand() % (fortune + 1);
            if (count > (id == BLOCK_GLOWSTONE ? 4 : 9)) count = id == BLOCK_GLOWSTONE ? 4 : 9;
            break;
        case BLOCK_BROWN_MUSHROOM_CAP: case BLOCK_RED_MUSHROOM_CAP:
            drop = id == BLOCK_BROWN_MUSHROOM_CAP ? BLOCK_BROWN_MUSHROOM : BLOCK_RED_MUSHROOM;
            count = rand() % 10 - 7;
            if (count <= 0) drop = 0;
            break;
        case BLOCK_CROPS: if (meta == 7) drop = ITEM_WHEAT; break;
        case BLOCK_NETHER_WART:
            if (meta >= 3) {
                count = 2 + rand() % 3;
                count += rand() % (fortune + 1);
            }
            break;
        case BLOCK_LEAVES:
            if (rand() % ((meta & 3) == 3 ? 40 : 20) == 0) {
                drop = BLOCK_SAPLING;
                damage = meta & 3;
            }
            break;
    }
    return make_stack(drop, drop > 0 ? count : 0, damage);
}

static void drop_harvest_at(int x, int y, int z, int id, int meta, const ItemStack *tool) {
    ItemStack drop = harvest_stack(id, meta, tool);
    if (!stack_empty(&drop)) spawn_item_stack(x+.5f,y+.7f,z+.5f,drop,1);
    if (id == BLOCK_CROPS || id == BLOCK_PUMPKIN_STEM || id == BLOCK_MELON_STEM) {
        int seed = id == BLOCK_CROPS ? ITEM_SEEDS : id == BLOCK_PUMPKIN_STEM ? ITEM_PUMPKIN_SEEDS : ITEM_MELON_SEEDS;
        int trials = 3 + (id == BLOCK_CROPS ? harvest_fortune(tool) : 0);
        for (int i = 0; i < trials; ++i)
            if (rand() % 15 <= meta) spawn_item_stack(x+.5f,y+.7f,z+.5f,make_stack(seed,1,0),1);
    }
    if (id == BLOCK_LEAVES && !(meta & 3) && !harvest_sheared(id,tool) &&
        !item_stack_enchant_level_125(tool,PEX_ENCHANT_SILK_TOUCH) && rand() % 200 == 0)
        spawn_item_stack(x+.5f,y+.7f,z+.5f,make_stack(ITEM_APPLE_RED,1,0),1);
}

static void wear_mining_tool(ItemStack *held, int id) {
    if (stack_empty(held)) return;
    if (held_is_sword(held->id)) damage_held_item(held, 2);
    else if (held_is_shovel(held->id) || held_is_pickaxe(held->id) || held_is_axe(held->id))
        damage_held_item(held, 1);
    else if (held->id == ITEM_SHEARS &&
             (id == BLOCK_WEB || id == BLOCK_LEAVES || id == BLOCK_TALL_GRASS || id == BLOCK_VINE))
        damage_held_item(held, 1);
}

static const int bed_dx[4] = {0,-1,0,1};
static const int bed_dz[4] = {1,0,-1,0};

static void remove_other_bed_half(int x, int y, int z, int meta) {
    int dir = meta & 3, step = (meta & 8) ? -1 : 1;
    x += step * bed_dx[dir];
    z += step * bed_dz[dir];
    if (flat_get_block(x,y,z) == BLOCK_BED && (flat_get_meta(x,y,z) & 11) == ((meta ^ 8) & 11))
        flat_set_block(x,y,z,0);
}

static void break_target_block(void) {
    int id = flat_get_block(g_break_x, g_break_y, g_break_z);
    int break_meta = flat_get_meta(g_break_x, g_break_y, g_break_z);
    if (id == 0 || (id == BLOCK_BEDROCK && !player_is_creative())) return;
    if (!g_mp_connected && id==BLOCK_PISTON_EXTENSION && (break_meta&7)<6) {
        int d=break_meta&7;
        int x=g_break_x-piston_dx[d],y=g_break_y-piston_dy[d],z=g_break_z-piston_dz[d];
        if (piston_base(flat_get_block(x,y,z)) && flat_get_meta(x,y,z)==(8|d)) {
            g_break_x=x; g_break_y=y; g_break_z=z;
            id=flat_get_block(x,y,z); break_meta=8|d;
        }
    }
    int harvestable = !player_is_creative() && held_item_can_harvest_drop(id);
    if (harvestable && !harvest_sheared(id, &g_inventory[g_selected_hotbar_slot]))
        player_add_exhaustion(0.025f);
    {
        PexBlockStepSound125 sound = pex_block_step_sound_125(id);
        pex_sound_play_at(sound.break_key, (float)g_break_x + 0.5f, (float)g_break_y + 0.5f,
                          (float)g_break_z + 0.5f, (sound.volume + 1.0f) * 0.5f,
                          sound.pitch * 0.8f);
    }

    if (block_is_door_id(id)) {
        if (g_mp_connected) {
            pex_net_send_player_action(PEX_ACTION_BREAK, g_break_x, g_break_y, g_break_z, g_break_face, id);
            pex_net_send_block_action(PEX_BLOCK_BREAK, g_break_x, g_break_y, g_break_z, g_break_face, 0);
            flat_set_block(g_break_x, g_break_y, g_break_z, 0);
        } else {
            door_break_at(g_break_x, g_break_y, g_break_z, !player_is_creative() && held_item_can_harvest_drop(id));
            wear_mining_tool(&g_inventory[g_selected_hotbar_slot], id);
            redstone_update_near(g_break_x, g_break_y, g_break_z);
        }
        return;
    }

    /* Source EffectRenderer.func_1186_a: spawn destroy particles while the
       block still exists, then remove it. */
    spawn_block_destroy_particles(g_break_x, g_break_y, g_break_z, id);

    if (g_mp_connected) {
        pex_net_send_player_action(PEX_ACTION_BREAK, g_break_x, g_break_y, g_break_z, g_break_face, id);
        flat_set_block(g_break_x, g_break_y, g_break_z, 0);
        pex_net_send_block_action(PEX_BLOCK_BREAK, g_break_x, g_break_y, g_break_z, g_break_face, 0);
        return;
    }

    flat_begin_persistent_edit();
    if (id == BLOCK_JUKEBOX) {
        jukebox_eject_record(g_break_x, g_break_y, g_break_z);
    }
    if (id == BLOCK_CHEST || id == BLOCK_DISPENSER || id==BLOCK_BREWING_STAND) {
        chest_drop_contents(g_break_x, g_break_y, g_break_z);
    } else if (id == BLOCK_FURNACE || id == BLOCK_FURNACE_LIT) {
        furnace_drop_contents(g_break_x, g_break_y, g_break_z);
    }
    if (id == BLOCK_BED) remove_other_bed_half(g_break_x,g_break_y,g_break_z,break_meta);
    if (!player_is_creative() && id == BLOCK_ICE) {
        int below = flat_get_block(g_break_x, g_break_y - 1, g_break_z);
        if (flat_block_is_solid(below) || block_is_liquid(below)) {
            flat_place_fluid_source(g_break_x, g_break_y, g_break_z, BLOCK_WATER);
        } else {
            flat_set_block(g_break_x, g_break_y, g_break_z, 0);
        }
    } else {
        flat_set_block(g_break_x, g_break_y, g_break_z, 0);
    }
    passive_mobs_on_block_broken_125(id, break_meta, g_break_x, g_break_y, g_break_z);
    if (!player_is_creative()) pex_stats_add_mined(id, 1);
    unsupported_block_neighbor_cleanup(g_break_x, g_break_y, g_break_z);
    flat_end_persistent_edit();
    redstone_update_near(g_break_x, g_break_y, g_break_z);
    ItemStack *held = &g_inventory[g_selected_hotbar_slot];
    if (harvestable)
        drop_harvest_at(g_break_x,g_break_y,g_break_z,id,break_meta,held);
    wear_mining_tool(held,id);
}

static void hit_adjacent_cell(const FlatRayHit *hit, int *px, int *py, int *pz) {
    *px = hit->bx; *py = hit->by; *pz = hit->bz;
    if (hit->face == 0) (*py)--;
    else if (hit->face == 1) (*py)++;
    else if (hit->face == 2) (*pz)--;
    else if (hit->face == 3) (*pz)++;
    else if (hit->face == 4) (*px)--;
    else if (hit->face == 5) (*px)++;
}

static void activate_redstone_ore(int x,int y,int z) {
    if (g_mp_connected) return;
    int id=flat_get_block(x,y,z);
    if (id!=BLOCK_REDSTONE_ORE && id!=BLOCK_REDSTONE_ORE_GLOWING) return;
    redstone_dust_faces(x,y,z);
    if (id==BLOCK_REDSTONE_ORE) {
        flat_begin_persistent_edit();
        flat_set_block(x,y,z,BLOCK_REDSTONE_ORE_GLOWING);
        flat_end_persistent_edit();
    }
}

static void mine_target(FlatRayHit hit, int pressed) {
    g_prev_break_damage = g_break_damage;
    g_break_swing_holding = 0;
    int waiting = !pressed && g_block_hit_delay > 0;
    if (waiting) {
        --g_block_hit_delay;
        /* Creative repeats on the fifth held tick. Survival waits through it. */
        if (!g_mp_connected && player_is_creative() && !g_block_hit_delay) waiting = 0;
    }
    int id = hit.hit ? flat_get_block(hit.bx, hit.by, hit.bz) : 0;
    if (!id || block_is_liquid(id)) {
        reset_breaking_state();
        return;
    }

    /* The hit delay gates damage, not the arm. Keep swinging while there
       is a target, including on the first tick of a different block. */
    g_break_swing_holding = 1;
    if (waiting) return;
    if (!g_mp_connected && (pressed || player_is_creative())) {
        int x,y,z;
        hit_adjacent_cell(&hit,&x,&y,&z);
        if (flat_get_block(x,y,z) == BLOCK_FIRE) {
            flat_begin_persistent_edit();
            flat_set_block(x,y,z,0);
            flat_end_persistent_edit();
            pex_sound_play_at("random.fizz",x+.5f,y+.5f,z+.5f,.5f,
                              2.6f+(pex_rand_float01()-pex_rand_float01())*.8f);
            if (player_is_creative()) {
                reset_breaking_state();
                g_block_hit_delay = 5;
                return;
            }
        }
    }
    if (id == BLOCK_BEDROCK && !player_is_creative()) {
        reset_breaking_state();
        return;
    }

    if (pressed && !player_is_creative()) activate_redstone_ore(hit.bx,hit.by,hit.bz);
    if (pressed && id == BLOCK_NOTE_BLOCK && !g_mp_connected && !player_is_creative())
        play_note_block(hit.bx, hit.by, hit.bz, 0);

    /* A press can start and end between two simulation ticks. Resolve
       instant hits here, without charging the held-mining cooldown. */
    int creative = player_is_creative();
    if (creative || (pressed && block_relative_strength_with_player_effects_188(id) >= 1.0f)) {
        reset_breaking_state();
        g_break_x = hit.bx; g_break_y = hit.by; g_break_z = hit.bz; g_break_face = hit.face;
        break_target_block();
        g_block_hit_delay = creative ? 5 : 0;
        return;
    }

    if (!g_breaking_block || hit.bx != g_break_x || hit.by != g_break_y || hit.bz != g_break_z) {
        /* PlayerControllerSP.onPlayerDamageBlock(): changing target only resets
           curBlockDamage/prevBlockDamage and records the new coordinates.  The
           first damage increment happens on the following tick, which is why the
           crack animation does not jump immediately in Java 1.2.5. */
        g_breaking_block = 1;
        g_break_x = hit.bx; g_break_y = hit.by; g_break_z = hit.bz; g_break_face = hit.face;
        g_break_damage = 0.0f;
        g_prev_break_damage = 0.0f;
        g_break_sound_counter = 0.0f;
        g_last_sent_mine_stage = -1;
        if (g_mp_connected) {
            net_send_action_progress(PEX_ACTION_MINE_HIT, g_break_x, g_break_y, g_break_z, g_break_face, id, 0);
            g_last_sent_mine_stage = 0;
        }
        return;
    }

    g_break_face = hit.face;
    if (pressed) return; /* Only simulation ticks accumulate damage. */

    if (g_ingame_ticks != g_last_hit_particle_tick ||
        g_break_x != g_last_hit_particle_x || g_break_y != g_last_hit_particle_y ||
        g_break_z != g_last_hit_particle_z || g_break_face != g_last_hit_particle_face) {
        spawn_block_hit_particle(g_break_x, g_break_y, g_break_z, g_break_face, id);
        g_last_hit_particle_x = g_break_x; g_last_hit_particle_y = g_break_y; g_last_hit_particle_z = g_break_z;
        g_last_hit_particle_face = g_break_face; g_last_hit_particle_tick = g_ingame_ticks;
    }

    float rel = block_relative_strength_with_player_effects_188(id);
    g_break_damage += rel;

    if (((int)g_break_sound_counter % 4) == 0) {
        /* Java PlayerControllerSP plays the step sound before incrementing
           blockDestroySoundCounter, so a newly-mined block gets feedback on the
           first damage tick and then every fourth tick. */
        PexBlockStepSound125 sound = pex_block_step_sound_125(id);
        pex_sound_play_at(sound.step_key, (float)g_break_x + 0.5f, (float)g_break_y + 0.5f,
                          (float)g_break_z + 0.5f, (sound.volume + 1.0f) * 0.125f,
                          sound.pitch * 0.5f);
    }
    g_break_sound_counter += 1.0f;

    if (g_mp_connected) {
        int stage = (int)(g_break_damage * 10.0f);
        if (stage < 0) stage = 0;
        if (stage > 9) stage = 9;
        if (stage != g_last_sent_mine_stage) {
            net_send_action_progress(PEX_ACTION_MINE_HIT, g_break_x, g_break_y, g_break_z, g_break_face, id, stage);
            g_last_sent_mine_stage = stage;
        }
    }

    if (g_break_damage >= 1.0f) {
        break_target_block();
        reset_breaking_state();
        /* PlayerControllerSP.blockHitWait = 5 after a successful break. */
        g_block_hit_delay = 5;
    }
}

static void update_breaking(void) {
    int held = key_down_vk(VK_LBUTTON);
    if (!held) g_sleep_consumed_attack = g_entity_hit_this_frame = 0;
    if (held && !g_sleep_consumed_attack && !g_entity_hit_this_frame) {
        mine_target(flat_raycast(), 0);
    } else {
        g_break_swing_holding = 0;
        if (g_block_hit_delay > 0) --g_block_hit_delay;
        reset_breaking_state();
    }
}

static void world_left_mouse_released(void) { g_entity_hit_this_frame = 0; reset_breaking_state(); g_block_hit_delay = 0; g_left_click_counter = 0; g_left_click_counter_just_set = 0; g_break_swing_holding = 0; }

static int item_is_placeable_block_id(int id) {
    if (id <= 0 || (id == BLOCK_BEDROCK && !player_is_creative())) return 0;
    if (id == ITEM_BED || id == BLOCK_END_PORTAL_FRAME || id == ITEM_CAKE || id == ITEM_REDSTONE_REPEATER ||
        id == ITEM_PUMPKIN_SEEDS || id == ITEM_MELON_SEEDS || id == ITEM_NETHER_WART ||
        id == ITEM_BREWING_STAND || id == ITEM_CAULDRON) return 1;
    if (id == ITEM_DOOR_WOOD || id == ITEM_DOOR_IRON || id == ITEM_REED || id == ITEM_SIGN ||
        id == ITEM_REDSTONE || id == ITEM_SEEDS) return 1;
    if (block_is_liquid(id)) return 0; /* water/lava need bucket logic, not block mining/placing */
    if (id <= BLOCK_JACK_O_LANTERN) return 1;
    /* Include later building blocks without exposing internal states such
       as active portals, crop stems and powered repeaters as direct items. */
    for (size_t i = 0; i < ARRAY_COUNT(g_creative_blocks_125); ++i)
        if (g_creative_blocks_125[i].id == id) return 1;
    return 0;
}

static int held_is_hoe_item(int id) {
    return id == ITEM_HOE_WOOD || id == ITEM_HOE_STONE || id == ITEM_HOE_IRON ||
           id == ITEM_HOE_DIAMOND || id == ITEM_HOE_GOLD;
}

static int item_food_heal_amount(int id) {
    if (id == ITEM_COOKIE) return 1;
    if (id == ITEM_MELON || id == ITEM_CHICKEN_RAW || id == ITEM_SPIDER_EYE) return 2;
    if (id == ITEM_BEEF_RAW) return 3;
    if (id == ITEM_ROTTEN_FLESH) return 4;
    if (id == ITEM_CHICKEN_COOKED) return 6;
    if (id == ITEM_BEEF_COOKED) return 8;
    if (id == ITEM_APPLE_RED) return 4;
    if (id == ITEM_BREAD) return 5;
    if (id == ITEM_BOWL_SOUP) return 8;
    if (id == ITEM_PORK_RAW) return 3;
    if (id == ITEM_PORK_COOKED) return 8;
    if (id == ITEM_FISH_RAW) return 2;
    if (id == ITEM_FISH_COOKED) return 5;
    if (id == ITEM_APPLE_GOLD) return 4;
    return 0;
}

static float item_food_saturation_modifier(int id) {
    if (id == ITEM_COOKIE || id == ITEM_ROTTEN_FLESH) return 0.1f;
    if (id == ITEM_MELON || id == ITEM_CHICKEN_RAW || id == ITEM_BEEF_RAW) return 0.3f;
    if (id == ITEM_CHICKEN_COOKED) return 0.6f;
    if (id == ITEM_BEEF_COOKED || id == ITEM_SPIDER_EYE) return 0.8f;
    if (id == ITEM_APPLE_RED) return 0.3f;
    if (id == ITEM_BREAD) return 0.6f;
    if (id == ITEM_BOWL_SOUP) return 0.6f;
    if (id == ITEM_PORK_RAW) return 0.3f;
    if (id == ITEM_PORK_COOKED) return 0.8f;
    if (id == ITEM_FISH_RAW) return 0.3f;
    if (id == ITEM_FISH_COOKED) return 0.6f;
    if (id == ITEM_APPLE_GOLD) return 1.2f;
    return 0.0f;
}

static int item_food_always_edible(int id) {
    return id == ITEM_APPLE_GOLD;
}

static void consume_held_stack_one(ItemStack *held, int replacement_id) {
    if (!held || stack_empty(held)) return;
    if (player_is_creative()) return;
    if (held->count <= 1) {
        if (replacement_id > 0) *held = make_stack(replacement_id, 1, 0);
        else stack_clear(held);
    } else {
        held->count--;
        if (replacement_id > 0) {
            ItemStack returned = make_stack(replacement_id, 1, 0);
            if (!inventory_add_stack(returned) &&
                !spawn_item_stack(g_player_x,g_player_y-0.3f,g_player_z,returned,1) && !g_mp_connected)
                ++held->count;
        }
    }
}

static int inventory_consume_one_item_id(int id) {
    if (player_is_creative()) return 1;
    for (int i = 0; i < 36; ++i) {
        ItemStack *st = &g_inventory[i];
        if (stack_empty(st) || st->id != id) continue;
        st->count--;
        if (st->count <= 0) stack_clear(st);
        g_save_dirty = 1;
        return 1;
    }
    return 0;
}

enum { FOOD_USE_TICKS = 32 };
static int g_food_ticks_left, g_food_slot, g_food_id, g_food_damage;

static int try_eat_held_food(ItemStack *held) {
    if (g_food_ticks_left || held != &g_inventory[g_selected_hotbar_slot]) return 0;
    if (!held || stack_empty(held) || g_player_dead || g_player_health <= 0) return 0;
    int food = item_food_heal_amount(held->id);
    int drink = held->id == ITEM_BUCKET_MILK || (held->id == ITEM_POTION && !(held->damage & 16384));
    if (!drink && (food <= 0 || !player_can_eat(item_food_always_edible(held->id)))) return 0;

    g_food_ticks_left = FOOD_USE_TICKS;
    g_food_slot = g_selected_hotbar_slot;
    g_food_id = held->id;
    g_food_damage = held->damage;
    return 1;
}

/* Maximum damage, inclusive. The next point breaks the stack. */
static int item_max_damage_for_gameplay(int id) {
    if (id == ITEM_WOODEN_SHOVEL || id == ITEM_WOODEN_PICKAXE || id == ITEM_WOODEN_AXE || id == ITEM_WOODEN_SWORD || id == ITEM_HOE_WOOD) return 59;
    if (id == ITEM_STONE_SHOVEL || id == ITEM_STONE_PICKAXE || id == ITEM_STONE_AXE || id == ITEM_STONE_SWORD || id == ITEM_HOE_STONE) return 131;
    if (id == ITEM_SHOVEL_IRON || id == ITEM_PICKAXE_IRON || id == ITEM_AXE_IRON || id == ITEM_SWORD_IRON || id == ITEM_HOE_IRON) return 250;
    if (id == ITEM_SHOVEL_DIAMOND || id == ITEM_PICKAXE_DIAMOND || id == ITEM_AXE_DIAMOND || id == ITEM_SWORD_DIAMOND || id == ITEM_HOE_DIAMOND) return 1561;
    if (id == ITEM_SHOVEL_GOLD || id == ITEM_PICKAXE_GOLD || id == ITEM_AXE_GOLD || id == ITEM_SWORD_GOLD || id == ITEM_HOE_GOLD) return 32;
    if (id == ITEM_BOW) return 384;
    if (id == ITEM_FISHING_ROD || id == ITEM_FLINT_AND_IRON) return 64;
    if (id == ITEM_SHEARS) return 238;
    return armor_stack_max_damage(id);
}

static void damage_held_item(ItemStack *held, int amount) {
    int maxd, old_id;
    if (!held || stack_empty(held) || amount <= 0 || player_is_creative()) return;
    old_id = held->id;
    maxd = item_max_damage_for_gameplay(held->id);
    if (maxd <= 0) return;
    /* aan.a rolls once per damage event, even for a two-point hit. */
    int unbreaking = item_stack_enchant_level_125(held, PEX_ENCHANT_UNBREAKING);
    if (unbreaking && rand() % (1u + (unsigned)unbreaking)) return;
    held->damage += amount;
    if (held->damage > maxd) {
        pex_sound_play("random.break", 0.8f, 0.8f + pex_rand_float01() * 0.4f);
        stack_clear(held);
        pex_stats_add_broken(old_id, 1);
    }
}

static int dye_to_wool_meta(int dye_damage) {
    /* Java BlockCloth.getBlockFromDye(): dye metadata is inverted from cloth metadata. */
    return (~dye_damage) & 15;
}

typedef struct PexPotionEffectDef {
    int id;
    int duration;
    int amplifier;
} PexPotionEffectDef;

static int pex_potion_check_flag(int bits, int flag) { return (bits & (1 << flag)) != 0; }
static int pex_potion_count_flags(int bits) { int n = 0; while (bits > 0) { bits &= bits - 1; n++; } return n; }

static int pex_potion_cond_value(int not_flag, int has_comp, int invert, int comp_type, int flag, int mult, int bits) {
    int v = 0;
    if (not_flag) v = pex_potion_check_flag(bits, flag) ? 0 : 1;
    else if (comp_type != -1) {
        int c = pex_potion_count_flags(bits);
        if (comp_type == 0 && c == flag) v = 1;
        else if (comp_type == 1 && c > flag) v = 1;
        else if (comp_type == 2 && c < flag) v = 1;
    } else v = pex_potion_check_flag(bits, flag) ? 1 : 0;
    if (has_comp) v *= mult;
    if (invert) v *= -1;
    return v;
}

static int pex_potion_eval_expr_range(const char *expr, int a, int b, int bits) {
    if (!expr || a >= (int)strlen(expr) || b < 0 || a >= b) return 0;
    int i;
    for (i = a; i < b; ++i) if (expr[i] == '|') {
        int v = pex_potion_eval_expr_range(expr, a, i, bits);
        if (v > 0) return v;
        v = pex_potion_eval_expr_range(expr, i + 1, b, bits);
        return v > 0 ? v : 0;
    }
    for (i = a; i < b; ++i) if (expr[i] == '&') {
        int v1 = pex_potion_eval_expr_range(expr, a, i, bits);
        if (v1 <= 0) return 0;
        int v2 = pex_potion_eval_expr_range(expr, i + 1, b, bits);
        return v2 <= 0 ? 0 : (v1 > v2 ? v1 : v2);
    }
    int not_flag = 0, has_comp = 0, invert = 0, saw_digit = 0;
    int comp_type = -1, flag = 0, mult = 0, total = 0;
    for (i = a; i < b; ++i) {
        char ch = expr[i];
        if (ch >= '0' && ch <= '9') {
            if (has_comp) mult = ch - '0';
            else { flag = flag * 10 + (ch - '0'); saw_digit = 1; }
        } else if (ch == '*') has_comp = 1;
        else if (ch == '!') {
            if (saw_digit) {
                total += pex_potion_cond_value(not_flag, has_comp, invert, comp_type, flag, mult, bits);
                not_flag = has_comp = invert = saw_digit = 0; flag = mult = 0; comp_type = -1;
            }
            not_flag = 1;
        } else if (ch == '-') {
            if (saw_digit) {
                total += pex_potion_cond_value(not_flag, has_comp, invert, comp_type, flag, mult, bits);
                not_flag = has_comp = invert = saw_digit = 0; flag = mult = 0; comp_type = -1;
            }
            invert = 1;
        } else if (ch == '=') {
            if (saw_digit) { comp_type = 0; mult = flag; flag = 0; saw_digit = 0; }
        } else if (ch == '<') {
            if (saw_digit) { comp_type = 2; mult = flag; flag = 0; saw_digit = 0; }
        } else if (ch == '>') {
            if (saw_digit) { comp_type = 1; mult = flag; flag = 0; saw_digit = 0; }
        } else if (ch == '+') {
            if (saw_digit) {
                total += pex_potion_cond_value(not_flag, has_comp, invert, comp_type, flag, mult, bits);
                not_flag = has_comp = invert = saw_digit = 0; flag = mult = 0; comp_type = -1;
            }
        }
    }
    if (saw_digit) total += pex_potion_cond_value(not_flag, has_comp, invert, comp_type, flag, mult, bits);
    return total;
}

static int pex_potion_eval_expr(const char *expr, int bits) {
    return pex_potion_eval_expr_range(expr, 0, expr ? (int)strlen(expr) : 0, bits);
}

static const char *pex_potion_requirement(int id) {
    switch (id) {
        case PEX_POTION_REGENERATION: return "0 & !1 & !2 & !3 & 0+6";
        case PEX_POTION_SPEED: return "!0 & 1 & !2 & !3 & 1+6";
        case PEX_POTION_FIRE_RESISTANCE: return "0 & 1 & !2 & !3 & 0+6";
        case PEX_POTION_HEAL: return "0 & !1 & 2 & !3";
        case PEX_POTION_POISON: return "!0 & !1 & 2 & !3 & 2+6";
        case PEX_POTION_WEAKNESS: return "!0 & !1 & !2 & 3 & 3+6";
        case PEX_POTION_HARM: return "!0 & !1 & 2 & 3";
        case PEX_POTION_SLOWNESS: return "!0 & 1 & !2 & 3 & 3+6";
        case PEX_POTION_STRENGTH: return "0 & !1 & !2 & 3 & 3+6";
        default: return NULL;
    }
}

static const char *pex_potion_amp_requirement(int id) {
    switch (id) {
        case PEX_POTION_SPEED:
        case PEX_POTION_HASTE:
        case PEX_POTION_STRENGTH:
        case PEX_POTION_REGENERATION:
        case PEX_POTION_HARM:
        case PEX_POTION_HEAL:
        case PEX_POTION_RESISTANCE:
        case PEX_POTION_POISON:
            return "5";
        default: return NULL;
    }
}

static int pex_potion_is_instant_id(int id) { return id == PEX_POTION_HEAL || id == PEX_POTION_HARM; }
static float pex_potion_effectiveness(int id) {
    if (id == PEX_POTION_REGENERATION || id == PEX_POTION_POISON) return 0.25f;
    if (id == PEX_POTION_SLOWNESS || id == PEX_POTION_NAUSEA || id == PEX_POTION_BLINDNESS) return 0.5f;
    if (id == PEX_POTION_HASTE) return 1.5f;
    return 1.0f;
}

static int pex_potion_get_effects(int damage, PexPotionEffectDef *out, int max_out) {
    int count = 0;
    int ids[] = {PEX_POTION_REGENERATION, PEX_POTION_SPEED, PEX_POTION_FIRE_RESISTANCE, PEX_POTION_HEAL,
                 PEX_POTION_POISON, PEX_POTION_WEAKNESS, PEX_POTION_HARM, PEX_POTION_SLOWNESS, PEX_POTION_STRENGTH};
    for (int i = 0; i < (int)(sizeof(ids)/sizeof(ids[0])); ++i) {
        int id = ids[i];
        const char *req = pex_potion_requirement(id);
        int level = req ? pex_potion_eval_expr(req, damage) : 0;
        if (level <= 0) continue;
        int amp = 0;
        const char *amp_req = pex_potion_amp_requirement(id);
        if (amp_req) {
            amp = pex_potion_eval_expr(amp_req, damage);
            if (amp < 0) amp = 0;
        }
        int duration;
        if (pex_potion_is_instant_id(id)) duration = 1;
        else {
            duration = 1200 * (level * 3 + (level - 1) * 2);
            duration >>= amp;
            duration = (int)roundf((float)duration * pex_potion_effectiveness(id));
            if ((damage & 16384) != 0) duration = (int)roundf((float)duration * 0.75f + 0.5f);
        }
        if (out && count < max_out) {
            out[count].id = id;
            out[count].duration = duration;
            out[count].amplifier = amp;
        }
        count++;
    }
    return count;
}

static int brew_bottle(const ItemStack *b,int ingredient) {
    if (stack_empty(b) || b->id!=ITEM_POTION) return -1;
    int d=b->damage, next=brewing_result(d,ingredient);
    if (next<0 || next==d) return -1;
    if (!(d&16384) && (next&16384)) return next;
    PexPotionEffectDef before[9]={0}, after[9]={0};
    int n=pex_potion_get_effects(d,before,9), k=pex_potion_get_effects(next,after,9);
    if (d && !n && !k) return -1;
    if (n && (!k || (n==k && !memcmp(before,after,sizeof(before))))) return -1;
    return next;
}

static void brewing_tick(ChestTile *ct) {
    ItemStack *ingredient=&ct->slots[3];
    int id=stack_empty(ingredient) ? 0 : ingredient->id, mask=0, can=0, next[3];
    for (int n=0;n<3;n++) {
        if (!stack_empty(&ct->slots[n])) mask|=1<<n;
        next[n]=brew_bottle(&ct->slots[n],id);
        can|=next[n]>=0;
    }
    if (flat_get_meta(ct->x,ct->y,ct->z)!=mask) {
        flat_begin_persistent_edit();
        flat_set_meta_raw(ct->x,ct->y,ct->z,mask);
        flat_end_persistent_edit();
    }
    if (!ct->brew_ticks && !can) return;
    if (!ct->brew_ticks) { ct->brew_ticks=400; ct->brew_ingredient=id; }
    else if (!can || id!=ct->brew_ingredient) ct->brew_ticks=0;
    else if (!--ct->brew_ticks) {
        for (int n=0;n<3;n++) if (next[n]>=0) ct->slots[n].damage=next[n];
        if (--ingredient->count<=0) stack_clear(ingredient);
    }
    g_save_dirty=1;
}

static void brewing_tick_all(void) {
    if (g_mp_connected) return;
    for (int i=0;i<MAX_CHEST_TILES;i++) {
        ChestTile *ct=&g_chest_tiles[i];
        if (ct->active && flat_get_block(ct->x,ct->y,ct->z)==BLOCK_BREWING_STAND)
            brewing_tick(ct);
    }
}

static int pex_potion_liquid_color_for_id(int id) {
    switch (id) {
        case PEX_POTION_SPEED: return 8171462;
        case PEX_POTION_SLOWNESS: return 5926017;
        case PEX_POTION_HASTE: return 14270531;
        case PEX_POTION_MINING_FATIGUE: return 4866583;
        case PEX_POTION_STRENGTH: return 9643043;
        case PEX_POTION_HEAL: return 16262179;
        case PEX_POTION_HARM: return 4393481;
        case PEX_POTION_JUMP: return 7889559;
        case PEX_POTION_NAUSEA: return 5578058;
        case PEX_POTION_REGENERATION: return 13458603;
        case PEX_POTION_RESISTANCE: return 10044730;
        case PEX_POTION_FIRE_RESISTANCE: return 14981690;
        case PEX_POTION_WATER_BREATHING: return 3035801;
        case PEX_POTION_INVISIBILITY: return 8356754;
        case PEX_POTION_BLINDNESS: return 2039587;
        case PEX_POTION_NIGHT_VISION: return 2039713;
        case PEX_POTION_HUNGER: return 5797459;
        case PEX_POTION_WEAKNESS: return 4738376;
        case PEX_POTION_POISON: return 5149489;
        default: return 3694022;
    }
}

static int pex_potion_color_from_damage(int damage) {
    PexPotionEffectDef eff[8];
    int n = pex_potion_get_effects(damage, eff, 8);
    if (n <= 0) return 3694022;
    float r = 0.0f, g = 0.0f, b = 0.0f, weight = 0.0f;
    for (int i = 0; i < n; ++i) {
        int c = pex_potion_liquid_color_for_id(eff[i].id);
        for (int k = 0; k <= eff[i].amplifier; ++k) {
            r += (float)((c >> 16) & 255) / 255.0f;
            g += (float)((c >> 8) & 255) / 255.0f;
            b += (float)(c & 255) / 255.0f;
            weight += 1.0f;
        }
    }
    if (weight <= 0.0f) return 3694022;
    return ((int)(r / weight * 255.0f) << 16) | ((int)(g / weight * 255.0f) << 8) | (int)(b / weight * 255.0f);
}

static const char *pex_potion_effect_key(int id) {
    switch (id) {
        case PEX_POTION_SPEED: return "potion.moveSpeed";
        case PEX_POTION_SLOWNESS: return "potion.moveSlowdown";
        case PEX_POTION_HASTE: return "potion.digSpeed";
        case PEX_POTION_MINING_FATIGUE: return "potion.digSlowDown";
        case PEX_POTION_STRENGTH: return "potion.damageBoost";
        case PEX_POTION_HEAL: return "potion.heal";
        case PEX_POTION_HARM: return "potion.harm";
        case PEX_POTION_JUMP: return "potion.jump";
        case PEX_POTION_NAUSEA: return "potion.confusion";
        case PEX_POTION_REGENERATION: return "potion.regeneration";
        case PEX_POTION_RESISTANCE: return "potion.resistance";
        case PEX_POTION_FIRE_RESISTANCE: return "potion.fireResistance";
        case PEX_POTION_WATER_BREATHING: return "potion.waterBreathing";
        case PEX_POTION_INVISIBILITY: return "potion.invisibility";
        case PEX_POTION_BLINDNESS: return "potion.blindness";
        case PEX_POTION_NIGHT_VISION: return "potion.nightVision";
        case PEX_POTION_HUNGER: return "potion.hunger";
        case PEX_POTION_WEAKNESS: return "potion.weakness";
        case PEX_POTION_POISON: return "potion.poison";
        default: return "potion.empty";
    }
}

static const char *pex_potion_prefix_key(int damage) {
    static const char *keys[] = {
        "potion.prefix.mundane", "potion.prefix.uninteresting", "potion.prefix.bland", "potion.prefix.clear",
        "potion.prefix.milky", "potion.prefix.diffuse", "potion.prefix.artless", "potion.prefix.thin",
        "potion.prefix.awkward", "potion.prefix.flat", "potion.prefix.bulky", "potion.prefix.bungling",
        "potion.prefix.buttered", "potion.prefix.smooth", "potion.prefix.suave", "potion.prefix.debonair",
        "potion.prefix.thick", "potion.prefix.elegant", "potion.prefix.fancy", "potion.prefix.charming",
        "potion.prefix.dashing", "potion.prefix.refined", "potion.prefix.cordial", "potion.prefix.sparkling",
        "potion.prefix.potent", "potion.prefix.foul", "potion.prefix.odorless", "potion.prefix.rank",
        "potion.prefix.harsh", "potion.prefix.acrid", "potion.prefix.gross", "potion.prefix.stinky"
    };
    int idx = (pex_potion_check_flag(damage, 5) ? 16 : 0) | (pex_potion_check_flag(damage, 4) ? 8 : 0) |
              (pex_potion_check_flag(damage, 3) ? 4 : 0) | (pex_potion_check_flag(damage, 2) ? 2 : 0) |
              (pex_potion_check_flag(damage, 1) ? 1 : 0);
    if (idx < 0 || idx >= 32) idx = 0;
    return keys[idx];
}

static const char *pex_potion_display_name(const ItemStack *st) {
    static char buf[128];
    int dmg = st ? st->damage : 0;
    if (dmg == 0) return tr_key_default("item.emptyPotion.name", "Water Bottle");
    PexPotionEffectDef eff[8];
    int n = pex_potion_get_effects(dmg, eff, 8);
    const char *splash = ((dmg & 16384) != 0) ? tr_key_default("potion.prefix.grenade", "Splash") : "";
    if (n > 0) {
        char key[64];
        snprintf(key, sizeof(key), "%s.postfix", pex_potion_effect_key(eff[0].id));
        snprintf(buf, sizeof(buf), "%s%s%s", splash, splash[0] ? " " : "", tr_key_default(key, "Potion"));
        return buf;
    }
    snprintf(buf, sizeof(buf), "%s %s", tr_key_default(pex_potion_prefix_key(dmg), "Mundane"), tr_key_default("item.potion.name", "Potion"));
    return buf;
}

static const char *pex_potion_effect_default_name(int id) {
    switch (id) {
        case PEX_POTION_SPEED: return "Speed";
        case PEX_POTION_SLOWNESS: return "Slowness";
        case PEX_POTION_HASTE: return "Haste";
        case PEX_POTION_MINING_FATIGUE: return "Mining Fatigue";
        case PEX_POTION_STRENGTH: return "Strength";
        case PEX_POTION_HEAL: return "Instant Health";
        case PEX_POTION_HARM: return "Instant Damage";
        case PEX_POTION_JUMP: return "Jump Boost";
        case PEX_POTION_NAUSEA: return "Nausea";
        case PEX_POTION_REGENERATION: return "Regeneration";
        case PEX_POTION_RESISTANCE: return "Resistance";
        case PEX_POTION_FIRE_RESISTANCE: return "Fire Resistance";
        case PEX_POTION_WATER_BREATHING: return "Water Breathing";
        case PEX_POTION_INVISIBILITY: return "Invisibility";
        case PEX_POTION_BLINDNESS: return "Blindness";
        case PEX_POTION_NIGHT_VISION: return "Night Vision";
        case PEX_POTION_HUNGER: return "Hunger";
        case PEX_POTION_WEAKNESS: return "Weakness";
        case PEX_POTION_POISON: return "Poison";
        default: return "Effect";
    }
}

static const char *pex_potion_amplifier_roman(int amplifier) {
    switch (amplifier) {
        case 1: return " II";
        case 2: return " III";
        case 3: return " IV";
        case 4: return " V";
        default: return "";
    }
}

static const char *pex_potion_effect_display_name(int potion_id, int amplifier) {
    static char buf[96];
    const char *base = tr_key_default(pex_potion_effect_key(potion_id), pex_potion_effect_default_name(potion_id));
    snprintf(buf, sizeof(buf), "%s%s", base, pex_potion_amplifier_roman(amplifier));
    return buf;
}

static void pex_potion_duration_string(int ticks, char *out, size_t out_sz) {
    if (!out || out_sz == 0) return;
    if (ticks < 0) ticks = 0;
    int total = ticks / 20;
    snprintf(out, out_sz, "%d:%02d", total / 60, total % 60);
}

static int pex_potion_status_icon_index(int potion_id) {
    switch (potion_id) {
        case PEX_POTION_SPEED: return 0;
        case PEX_POTION_SLOWNESS: return 1;
        case PEX_POTION_HASTE: return 2;
        case PEX_POTION_MINING_FATIGUE: return 3;
        case PEX_POTION_STRENGTH: return 4;
        case PEX_POTION_HEAL: return 5;
        case PEX_POTION_HARM: return 6;
        case PEX_POTION_JUMP: return 7;
        case PEX_POTION_NAUSEA: return 8;
        case PEX_POTION_REGENERATION: return 9;
        case PEX_POTION_RESISTANCE: return 10;
        case PEX_POTION_FIRE_RESISTANCE: return 11;
        case PEX_POTION_WATER_BREATHING: return 12;
        case PEX_POTION_INVISIBILITY: return 13;
        case PEX_POTION_BLINDNESS: return 14;
        case PEX_POTION_NIGHT_VISION: return 15;
        case PEX_POTION_HUNGER: return 16;
        case PEX_POTION_WEAKNESS: return 17;
        case PEX_POTION_POISON: return 18;
        default: return -1;
    }
}

static int pex_active_potion_count(void) {
    int n = 0;
    for (int i = 1; i < PEX_POTION_MAX; ++i) if (g_player_potion_effects[i].duration > 0) ++n;
    return n;
}

static int pex_potion_tooltip_lines(const ItemStack *st, char out[][96], int max_lines) {
    if (!st || st->id != ITEM_POTION || !out || max_lines <= 0) return 0;
    PexPotionEffectDef eff[8];
    int n = pex_potion_get_effects(st->damage, eff, 8);
    int line = 0;
    if (n <= 0) {
        snprintf(out[line++], 96, "%s", tr_key_default("potion.empty", "No Effects"));
        return line;
    }
    for (int i = 0; i < n && line < max_lines; ++i) {
        char dur[32];
        if (pex_potion_is_instant_id(eff[i].id)) {
            snprintf(out[line++], 96, "%s", pex_potion_effect_display_name(eff[i].id, eff[i].amplifier));
        } else {
            pex_potion_duration_string(eff[i].duration, dur, sizeof(dur));
            snprintf(out[line++], 96, "%s (%s)", pex_potion_effect_display_name(eff[i].id, eff[i].amplifier), dur);
        }
    }
    return line;
}

static int player_has_potion(int potion_id) {
    return potion_id > 0 && potion_id < PEX_POTION_MAX && g_player_potion_effects[potion_id].duration > 0;
}

static int player_potion_amplifier(int potion_id) {
    if (!player_has_potion(potion_id)) return 0;
    return g_player_potion_effects[potion_id].amplifier;
}

static void player_apply_potion_effect(int id, int duration, int amplifier, float splash_scale) {
    /* In multiplayer, S1D/S1E add and remove effects.  Item-use or local mob
       code must not predict an effect before the server accepts it. */
    if (g_mp_connected) return;
    if (id <= 0 || id >= PEX_POTION_MAX) return;
    if (splash_scale < 0.0f) splash_scale = 0.0f;
    if (splash_scale > 1.0f) splash_scale = 1.0f;
    if (pex_potion_is_instant_id(id)) {
        int amt = (int)((float)(6 << amplifier) * splash_scale + 0.5f);
        if (amt <= 0) return;
        if (id == PEX_POTION_HEAL) player_health_set_hearts(g_player_health + amt);
        else if (id == PEX_POTION_HARM) (void)player_attack_entity_from(pex_damage_source_simple(PEX_DAMAGE_MAGIC), amt);
        return;
    }
    duration = (int)((float)duration * splash_scale + 0.5f);
    if (duration <= 20) return;
    PexPotionEffectState *cur = &g_player_potion_effects[id];
    if (cur->duration <= 0 || amplifier > cur->amplifier || (amplifier == cur->amplifier && duration > cur->duration)) {
        cur->duration = duration;
        cur->amplifier = amplifier;
    }
}

static void player_apply_potion_damage(int damage, float splash_scale) {
    PexPotionEffectDef eff[8];
    int n = pex_potion_get_effects(damage, eff, 8);
    for (int i = 0; i < n && i < 8; ++i) player_apply_potion_effect(eff[i].id, eff[i].duration, eff[i].amplifier, splash_scale);
    g_save_dirty = 1;
}

static void player_potion_update_tick(void) {
    for (int i = 1; i < PEX_POTION_MAX; ++i) {
        PexPotionEffectState *e = &g_player_potion_effects[i];
        if (e->duration <= 0) continue;
        if (!g_mp_connected && i == PEX_POTION_REGENERATION) {
            int interval = 25 >> e->amplifier;
            if (interval < 1) interval = 1;
            if ((e->duration % interval) == 0 && g_player_health < 20) player_health_set_hearts(g_player_health + 1);
        } else if (!g_mp_connected && i == PEX_POTION_POISON) {
            int interval = 25 >> e->amplifier;
            if (interval < 1) interval = 1;
            if ((e->duration % interval) == 0 && g_player_health > 1) (void)player_attack_entity_from(pex_damage_source_simple(PEX_DAMAGE_MAGIC), 1);
        } else if (!g_mp_connected && i == PEX_POTION_HUNGER) {
            player_add_exhaustion(0.025f * (float)(e->amplifier + 1));
        }
        e->duration--;
        if (e->duration <= 0) { e->duration = 0; e->amplifier = 0; }
    }
}

static int pex_map_top_block_color_index(int id) {
    /* Material map colors indexed by release block ID, including transparent materials. */
    static const unsigned char palette[] = {
         0,11, 1,10,11,13, 7,11,12,12, 4, 4, 2, 2,11,11,
        11,13, 7, 3, 0,11,11,11,11,13, 3, 0, 0,11, 3, 7,
         7,11,11, 3,11, 7, 7, 7, 7, 6, 6,11,11,11, 4,13,
        11,11, 0, 0,11,13,13, 0,11, 6,13, 7,10,11,11,13,
        13, 0, 0,11,13, 0,11, 6,13,11,11, 0, 0, 0, 8, 5,
         8, 7, 9, 7,13,13, 7,11, 2, 0, 0, 7, 0, 0, 0,13,
        13, 9,11,13,13, 6, 0, 7, 7, 7, 7,13,11,11, 1, 7,
        11,11,11, 7,11, 6, 6, 0, 0,11, 7, 0, 0,
    };
    return (unsigned)id<ARRAY_COUNT(palette) ? palette[id] : 6;
}

static PexMapData *pex_map_find(int id, int create) {
    int free_i = -1;
    for (int i = 0; i < MAX_MAP_DATA; ++i) {
        if (g_map_data[i].active && g_map_data[i].id == id) return &g_map_data[i];
        if (!g_map_data[i].active && free_i < 0) free_i = i;
    }
    if (!create || free_i < 0) return NULL;
    PexMapData *m = &g_map_data[free_i];
    memset(m, 0, sizeof(*m));
    m->active = 1;
    m->id = id;
    m->x_center = (int)floorf(g_player_x);
    m->z_center = (int)floorf(g_player_z);
    m->scale = 3;
    m->dimension = g_current_dimension;
    if (id >= g_next_map_id) g_next_map_id = id + 1;
    return m;
}

static void pex_map_ensure_item(ItemStack *st) {
    if (!st || stack_empty(st) || st->id != ITEM_MAP) return;
    if (st->damage < 0) st->damage = g_next_map_id++;
    if (!pex_map_find(st->damage, 0)) {
        pex_map_find(st->damage, 1);
        g_save_dirty = 1;
    }
}

static int pex_map_column_color(PexMapData *m, int mx, int mz, double *last_height) {
    int scale = 1 << (m->scale & 7);
    int wx0 = (m->x_center / scale + mx - 64) * scale;
    int wz0 = (m->z_center / scale + mz - 64) * scale;
    int counts[256]={0};
    double avg_h=0;
    int liquid_depth=0;
    if (m->dimension==PEX_DIM_NETHER || m->dimension==PEX_DIM_END) {
        uint32_t n=(uint32_t)wx0+(uint32_t)wz0*231871u;
        n=n*n*31287121u+n*11u;
        counts[(n>>20)&1 ? BLOCK_STONE : BLOCK_DIRT]=10;
        avg_h=100;
    } else for (int dx=0;dx<scale;dx++) for (int dz=0;dz<scale;dz++) {
        int x=wx0+dx, z=wz0+dz;
        /* The height map ends just above the highest light blocker. A
           single plant on that surface can still supply the map color. */
        int y=FLAT_WORLD_Y_MAX;
        while (y>=0 && !flat_light_opacity_for_id(flat_get_block(x,y,z))) --y;
        int id=0;
        if (y>=0) {
            if (y<FLAT_WORLD_Y_MAX) ++y;
            for (;y>=0;y--) {
                id=flat_get_block(x,y,z);
                if (pex_map_top_block_color_index(id)) break;
            }
            if (y<0) id=0;
            if (block_is_liquid(id)) {
                /* ItemMap counts the terminating block below the liquid too. */
                int h=y, below;
                do {
                    below=flat_get_block(x,h--,z);
                    ++liquid_depth;
                } while (h>0 && block_is_liquid(below));
            }
        }
        avg_h+=(double)(y+1)/(scale*scale);
        counts[(unsigned char)id]++;
    }
    int dominant=0;
    for (int i=1;i<256;i++) if (counts[i]>counts[dominant]) dominant=i;
    int best=pex_map_top_block_color_index(dominant);
    liquid_depth/=scale*scale;
    double slope = (avg_h - *last_height) * 4.0 / (double)(scale + 4) + (((mx + mz) & 1) ? 0.2 : -0.2);
    int shade = 1;
    if (slope > 0.6) shade = 2;
    if (slope < -0.6) shade = 0;
    if (best == 12) {
        double water = (double)liquid_depth * 0.1 + (double)((mx + mz) & 1) * 0.2;
        shade = 1;
        if (water < 0.5) shade = 2;
        if (water > 0.9) shade = 0;
    }
    *last_height = avg_h;
    return best * 4 + shade;
}

static void pex_map_update_data(PexMapData *m) {
    if (!m || !m->active || m->dimension != g_current_dimension) return;
    int scale = 1 << (m->scale & 7);
    int px = ((int)floorf(g_player_x) - m->x_center) / scale + 64;
    int pz = ((int)floorf(g_player_z) - m->z_center) / scale + 64;
    int radius = 128 / scale;
    if (m->dimension == PEX_DIM_NETHER || m->dimension == PEX_DIM_END) radius /= 2;
    if (radius < 1) radius = 1;
    m->tick++;
    int mx = (m->tick & 15);
    for (; mx < 128; mx += 16) {
        if (mx <= px - radius || mx >= px + radius) continue;
        double last_h = 0.0;
        for (int mz = pz - radius - 1; mz < pz + radius; ++mz) {
            if (mz < -1 || mz >= 128) continue;
            int dx = mx - px, dz = mz - pz;
            unsigned char color = (unsigned char)pex_map_column_color(m, mx, mz, &last_h);
            int distance=dx*dx+dz*dz;
            if (mz<0 || distance>=radius*radius ||
                (distance>(radius-2)*(radius-2) && !((mx+mz)&1))) continue;
            if (m->colors[mx+mz*128]!=color) {
                m->colors[mx+mz*128]=color;
                g_save_dirty=1;
            }
        }
    }
}

static void update_held_map_item_tick(void) {
    ItemStack *held = &g_inventory[g_selected_hotbar_slot];
    if (stack_empty(held) || held->id != ITEM_MAP) return;
    pex_map_ensure_item(held);
    PexMapData *m = pex_map_find(held->damage, 1);
    pex_map_update_data(m);
}

static int try_use_map_item(ItemStack *held) {
    if (!held || stack_empty(held) || held->id != ITEM_MAP) return 0;
    pex_map_ensure_item(held);
    restart_hand_swing();
    return 1;
}

static int pex_passive_health_cap_for_type(int type) {
    switch (type) {
        case PASSIVE_MOB_PIG: return 10;
        case PASSIVE_MOB_SHEEP: return 8;
        case PASSIVE_MOB_COW: return 10;
        case PASSIVE_MOB_CHICKEN: return 4;
        case PASSIVE_MOB_CREEPER: return 20;
        case PASSIVE_MOB_SKELETON: return 20;
        case PASSIVE_MOB_SPIDER: return 16;
        case PASSIVE_MOB_GIANT: return 100;
        case PASSIVE_MOB_ZOMBIE: return 20;
        case PASSIVE_MOB_SLIME: return 16;
        case PASSIVE_MOB_GHAST: return 10;
        case PASSIVE_MOB_PIG_ZOMBIE: return 20;
        case PASSIVE_MOB_ENDERMAN: return 40;
        case PASSIVE_MOB_CAVE_SPIDER: return 12;
        case PASSIVE_MOB_SILVERFISH: return 8;
        case PASSIVE_MOB_BLAZE: return 20;
        case PASSIVE_MOB_MAGMA_CUBE: return 16;
        case PASSIVE_MOB_ENDER_DRAGON: return 200;
        case PASSIVE_MOB_SQUID: return 10;
        case PASSIVE_MOB_WOLF: return 8;
        case PASSIVE_MOB_MOOSHROOM: return 10;
        case PASSIVE_MOB_SNOWMAN: return 4;
        case PASSIVE_MOB_OCELOT: return 10;
        case PASSIVE_MOB_IRON_GOLEM: return 100;
        case PASSIVE_MOB_VILLAGER: return 20;
        default: return 1;
    }
}

static int pex_passive_has_potion(const PassiveMob *m, int potion_id) {
    return m && potion_id > 0 && potion_id < 32 && m->potion_duration[potion_id] > 0;
}

static int pex_passive_potion_amplifier(const PassiveMob *m, int potion_id) {
    if (!pex_passive_has_potion(m, potion_id)) return 0;
    return m->potion_amplifier[potion_id];
}

static int pex_passive_is_undead(const PassiveMob *m) {
    if (!m) return 0;
    switch (m->type) {
        case PASSIVE_MOB_ZOMBIE:
        case PASSIVE_MOB_GIANT:
        case PASSIVE_MOB_SKELETON:
        case PASSIVE_MOB_PIG_ZOMBIE:
            return 1;
        default:
            return 0;
    }
}

static void pex_passive_apply_potion_effect(PassiveMob *m, int id, int duration, int amplifier, float splash_scale) {
    if (!m || !m->active || m->death_time > 0 || id <= 0 || id >= 32) return;
    if (splash_scale < 0.0f) splash_scale = 0.0f;
    if (splash_scale > 1.0f) splash_scale = 1.0f;
    if ((id == PEX_POTION_REGENERATION || id == PEX_POTION_POISON) && pex_passive_is_undead(m)) return;
    if (id == PEX_POTION_HEAL || id == PEX_POTION_HARM) {
        int amt = (int)((float)(6 << amplifier) * splash_scale + 0.5f);
        if (amt < 1) amt = 1;
        int heals = (id == PEX_POTION_HEAL && !pex_passive_is_undead(m)) ||
                    (id == PEX_POTION_HARM && pex_passive_is_undead(m));
        if (heals) {
            int cap = pex_passive_health_cap_for_type(m->type);
            m->health += amt;
            if (m->health > cap) m->health = cap;
        } else {
            (void)pex_mob_attack_entity_from(m, pex_damage_source_simple(PEX_DAMAGE_MAGIC), amt);
        }
        g_save_dirty = 1;
        return;
    }
    duration = (int)((float)duration * splash_scale + 0.5f);
    if (duration <= 20) return;
    if (m->potion_duration[id] <= 0 || amplifier > m->potion_amplifier[id] ||
        (amplifier == m->potion_amplifier[id] && duration > m->potion_duration[id])) {
        m->potion_duration[id] = duration;
        m->potion_amplifier[id] = amplifier;
        g_save_dirty = 1;
    }
}

static void pex_apply_potion_to_passive_mobs(float x, float y, float z, int damage) {
    PexPotionEffectDef eff[8];
    int n = pex_potion_get_effects(damage, eff, 8);
    if (n <= 0) return;
    for (int mi = 0; mi < MAX_PASSIVE_MOBS; ++mi) {
        PassiveMob *m = &g_passive_mobs[mi];
        if (!m->active || m->death_time > 0) continue;
        float dx = m->x - x;
        float dy = (m->y + m->height * 0.5f) - y;
        float dz = m->z - z;
        float dist = sqrtf(dx * dx + dy * dy + dz * dz);
        if (dist > 4.0f) continue;
        float scale = 1.0f - dist / 4.0f;
        if (scale <= 0.0f) continue;
        for (int i = 0; i < n && i < 8; ++i) {
            pex_passive_apply_potion_effect(m, eff[i].id, eff[i].duration, eff[i].amplifier, scale);
        }
    }
}

static void pex_spawn_xp_orb(float x, float y, float z, int value) {
    int slot = -1;
    if (value <= 0) value = 1;
    for (int i = 0; i < MAX_XP_ORBS; ++i) if (!g_xp_orbs[i].active) { slot = i; break; }
    if (slot < 0) {
        /* Java has an unbounded world entity list.  The fixed C pool should
           never destroy XP when saturated, so coalesce into the nearest orb. */
        float best = 1.0e30f;
        for (int i = 0; i < MAX_XP_ORBS; ++i) {
            float dx = g_xp_orbs[i].x - x, dy = g_xp_orbs[i].y - y, dz = g_xp_orbs[i].z - z;
            float d2 = dx * dx + dy * dy + dz * dz;
            if (d2 < best) { best = d2; slot = i; }
        }
        if (slot >= 0) { g_xp_orbs[slot].value += value; g_save_dirty = 1; return; }
    }
    FlatXPOrb *o = &g_xp_orbs[slot];
    memset(o, 0, sizeof(*o));
    o->active = 1;
    o->value = value;
    o->x = o->prev_x = x;
    o->y = o->prev_y = y;
    o->z = o->prev_z = z;
    o->rot = pex_rand_float01() * 360.0f;
    o->mx = (pex_rand_float01() * 0.20f - 0.10f) * 2.0f;
    o->my = pex_rand_float01() * 0.20f * 2.0f;
    o->mz = (pex_rand_float01() * 0.20f - 0.10f) * 2.0f;
    o->health = 5;
    o->pickup_delay = 0;
    g_save_dirty = 1;
}

static float passive_rand_gaussian_125(void);

static int pex_spawn_projectile_with_speed(int type, int damage, float speed, int projectile_damage, int critical) {
    int slot = -1;
    for (int i = 0; i < MAX_PROJECTILE_ENTITIES; ++i) if (!g_projectiles[i].active) { slot = i; break; }
    if (slot < 0) slot = rand() % MAX_PROJECTILE_ENTITIES;
    float lx, ly, lz;
    pex_touch_aware_look_vector(&lx, &ly, &lz);
    if (type == FLAT_PROJECTILE_POTION || type == FLAT_PROJECTILE_XP_BOTTLE)
        ly = sinf(asinf(fmaxf(-1.f,fminf(ly,1.f))) + 20.f*(float)M_PI/180.f);
    float len = sqrtf(lx * lx + ly * ly + lz * lz);
    if (len < 0.0001f) { lx = 0.0f; ly = 0.0f; lz = 1.0f; len = 1.0f; }
    lx /= len; ly /= len; lz /= len;

    FlatProjectile *p = &g_projectiles[slot];
    memset(p, 0, sizeof(*p));
    p->active = 1;
    p->type = type;
    p->item_damage = damage;
    p->owner_type = 0;
    p->owner_mob_type = 0;
    p->owner_mob_index = -1;
    p->damage = projectile_damage;
    p->critical = critical;
    if (type == FLAT_PROJECTILE_ARROW) {
        p->tile_x = p->tile_y = p->tile_z = -1;
        p->player_arrow = !player_is_creative();
        if (g_selected_hotbar_slot >= 0 && g_selected_hotbar_slot < 9 && g_inventory[g_selected_hotbar_slot].id == ITEM_BOW) {
            const ItemStack *bow = &g_inventory[g_selected_hotbar_slot];
            p->item_damage = item_stack_enchant_level_125(bow, PEX_ENCHANT_POWER);
            p->arrow_knockback = item_stack_enchant_level_125(bow, PEX_ENCHANT_PUNCH);
            if (item_stack_enchant_level_125(bow, PEX_ENCHANT_FLAME)) p->fire_ticks = 100 * 20;
            if (item_stack_enchant_level_125(bow, PEX_ENCHANT_INFINITY)) p->player_arrow = 0;
        }
    }
    float yaw = g_player_yaw * (float)M_PI / 180.f;
    p->x = p->prev_x = g_player_x - .16f*cosf(yaw);
    p->y = p->prev_y = g_player_y - .10f;
    p->z = p->prev_z = g_player_z - .16f*sinf(yaw);
    lx += .0075f * passive_rand_gaussian_125();
    ly += .0075f * passive_rand_gaussian_125();
    lz += .0075f * passive_rand_gaussian_125();
    p->mx = lx * speed;
    p->my = ly * speed;
    p->mz = lz * speed;
    p->yaw = atan2f(lx, lz) * 57.29578f;
    p->pitch = atan2f(ly, sqrtf(lx * lx + lz * lz)) * 57.29578f;
    p->prev_yaw = p->yaw;
    p->prev_pitch = p->pitch;
    g_save_dirty = 1;
    return 1;
}

static int pex_spawn_projectile(int type, int damage) {
    float speed = (type == FLAT_PROJECTILE_POTION) ? 0.50f : (type == FLAT_PROJECTILE_ARROW ? 1.50f : 0.70f);
    int projectile_damage = (type == FLAT_PROJECTILE_ARROW) ? 4 : 0;
    return pex_spawn_projectile_with_speed(type, damage, speed, projectile_damage, 0);
}



static int pex_spawn_projectile_from_entity(int type, int owner_mob_type, int owner_mob_index, float sx, float sy, float sz,
                                            float tx, float ty, float tz, float speed, int damage) {
    int slot = -1;
    for (int i = 0; i < MAX_PROJECTILE_ENTITIES; ++i) if (!g_projectiles[i].active) { slot = i; break; }
    if (slot < 0) slot = rand() % MAX_PROJECTILE_ENTITIES;
    float lx = tx - sx, ly = ty - sy, lz = tz - sz;
    float horiz = sqrtf(lx * lx + lz * lz);
    if ((type == FLAT_PROJECTILE_ARROW && owner_mob_type == PASSIVE_MOB_SKELETON) ||
        (type == FLAT_PROJECTILE_SNOWBALL && owner_mob_type == PASSIVE_MOB_SNOWMAN)) {
        ly += horiz * 0.20f;
    }
    float len = sqrtf(lx * lx + ly * ly + lz * lz);
    if (len < 0.0001f) { lx = 0.0f; ly = 0.0f; lz = 1.0f; len = 1.0f; }
    lx /= len; ly /= len; lz /= len;
    float inaccuracy = (type == FLAT_PROJECTILE_ARROW || type == FLAT_PROJECTILE_SNOWBALL) ? 12.0f : 1.0f;
    if (type == FLAT_PROJECTILE_ARROW && owner_mob_type == PASSIVE_MOB_SKELETON) {
        /* Aim from the shooter's center, then move the origin one block forward. */
        if (horiz > 0.0001f) {
            sx += (tx-sx)/horiz;
            sz += (tz-sz)/horiz;
        }
        float spread = 0.0075f * inaccuracy;
        lx += passive_rand_gaussian_125()*spread;
        ly += passive_rand_gaussian_125()*spread;
        lz += passive_rand_gaussian_125()*spread;
    } else if (inaccuracy > 0.0f) {
        float spread = 0.0075f * inaccuracy;
        lx += (pex_rand_float01() + pex_rand_float01() + pex_rand_float01() - 1.5f) * spread;
        ly += (pex_rand_float01() + pex_rand_float01() + pex_rand_float01() - 1.5f) * spread;
        lz += (pex_rand_float01() + pex_rand_float01() + pex_rand_float01() - 1.5f) * spread;
        len = sqrtf(lx * lx + ly * ly + lz * lz);
        if (len < 0.0001f) { lx = 0.0f; ly = 0.0f; lz = 1.0f; len = 1.0f; }
        lx /= len; ly /= len; lz /= len;
    }
    FlatProjectile *p = &g_projectiles[slot];
    memset(p, 0, sizeof(*p));
    p->active = 1;
    p->type = type;
    p->owner_type = 1;
    p->owner_mob_type = owner_mob_type;
    p->owner_mob_index = owner_mob_index;
    p->damage = damage;
    p->critical = 0;
    p->x = p->prev_x = sx;
    p->y = p->prev_y = sy;
    p->z = p->prev_z = sz;
    if (type==FLAT_PROJECTILE_SMALL_FIREBALL) speed=.095f;
    p->mx = lx * speed;
    p->my = ly * speed;
    p->mz = lz * speed;
    p->yaw = atan2f(lx, lz) * 57.29578f;
    p->pitch = atan2f(ly, sqrtf(lx * lx + lz * lz)) * 57.29578f;
    p->prev_yaw = p->yaw;
    p->prev_pitch = p->pitch;
    g_save_dirty = 1;
    return 1;
}

static void pex_projectile_break_effect(float x, float y, float z, int potion_damage) {
    int color = pex_potion_color_from_damage(potion_damage);
    float r = (float)((color >> 16) & 255) / 255.0f;
    float g = (float)((color >> 8) & 255) / 255.0f;
    float b = (float)(color & 255) / 255.0f;
    for (int i = 0; i < 108; ++i) {
        int shard = i < 8;
        float angle = pex_rand_float01() * 6.2831853f;
        float radius = pex_rand_float01() * (shard ? 0.1f : 0.5f);
        float dx = cosf(angle)*radius, dz = sinf(angle)*radius;
        DigParticle *p = alloc_effect_particle(shard ? PARTICLE_FOOD : PARTICLE_SPELL,
                                               x+dx,y+0.05f,z+dz);
        if (!p) break;
        p->mx = dx; p->mz = dz; p->my = pex_rand_float01()*0.2f;
        p->scale = 0.5f + pex_rand_float01()*0.5f;
        p->max_age = 8 + rand()%12;
        if (shard) {
            p->tile = item_icon_tile(ITEM_POTION);
            p->gravity = 1;
            p->tex_u_jitter = pex_rand_float01()*3;
            p->tex_v_jitter = pex_rand_float01()*3;
        } else {
            float tint = 0.75f + pex_rand_float01()*0.25f;
            p->tile = 135;
            p->r = tint*r; p->g = tint*g; p->b = tint*b;
        }
    }
}

static void small_fireball_ignite(const FlatRayHit *hit) {
    int x,y,z;
    hit_adjacent_cell(hit,&x,&y,&z);
    if (g_mp_connected || !flat_in_bounds(x,y,z) || flat_get_block(x,y,z)) return;
    flat_begin_persistent_edit();
    flat_set_block(x,y,z,BLOCK_FIRE);
    block_on_placed(x,y,z,BLOCK_FIRE);
    flat_end_persistent_edit();
}


static void damage_vehicle(FlatVehicle *v,int damage);
#include "explosion.c"

static void pex_projectile_large_fireball_explode_125(const FlatProjectile *p) {
    if (p) pex_local_explosion(p,1.f,1,pex_damage_source_simple(PEX_DAMAGE_EXPLOSION));
}

static int pex_xp_orb_split_value(int value) {
    if (value >= 2477) return 2477;
    if (value >= 1237) return 1237;
    if (value >= 617) return 617;
    if (value >= 307) return 307;
    if (value >= 149) return 149;
    if (value >= 73) return 73;
    if (value >= 37) return 37;
    if (value >= 17) return 17;
    if (value >= 7) return 7;
    if (value >= 3) return 3;
    return 1;
}

static void hatch_thrown_egg(float x, float y, float z);

static void land_ender_pearl(const FlatProjectile *p) {
    if (g_player_dead || g_mp_connected) return;
    /* The thrower's destination is the projectile position before the
       impact tick advances it. Never discard a hit just because the player
       is wider than the projectile. Resolve nearby overlaps when possible. */
    float bx = p->prev_x, by = p->prev_y, bz = p->prev_z;
    int x = (int)floorf(bx), z = (int)floorf(bz);
    if (!flat_in_bounds(x,(int)floorf(by),z) || !flat_chunk_generated_at_block(x,z)) return;
    if (flat_player_aabb_collides(bx,by+1.62f,bz)) {
        float dx = bx - p->x, dy = by - p->y, dz = bz - p->z;
        float best = 1e9f;
        float xs[] = {p->x, floorf(p->x)-0.301f, floorf(p->x)+1.301f};
        float zs[] = {p->z, floorf(p->z)-0.301f, floorf(p->z)+1.301f};
        float ys[] = {p->y, floorf(p->y)+1.f, floorf(p->y)-1.801f};
        for (int i=0; i<3; ++i) for (int j=0; j<3; ++j) for (int k=0; k<3; ++k) {
            float x=xs[i], y=ys[j], z=zs[k];
            float u=x-p->x, v=y-p->y, w=z-p->z;
            if (fabsf(u)>0.6f || fabsf(w)>0.6f || u*dx<0 || w*dz<0 ||
                (j==1 && dy<0) || (j==2 && dy>=0)) continue;
            float dist=u*u+v*v+w*w;
            if (dist>=best || !flat_in_bounds((int)floorf(x),(int)floorf(y),(int)floorf(z)) ||
                flat_player_aabb_collides(x,y+1.62f,z)) continue;
            best=dist; bx=x; by=y; bz=z;
        }
    }
    g_player_x = g_player_prev_x = bx;
    g_player_y = g_player_prev_y = by + 1.62f;
    g_player_z = g_player_prev_z = bz;
    g_player_fall_distance = 0;
    player_attack_entity_from(pex_damage_source_simple(PEX_DAMAGE_FALL), 5);
    g_save_dirty = 1;
}

static void pex_projectile_impact(FlatProjectile *p) {
    if (!p || !p->active) return;
    if (p->type == FLAT_PROJECTILE_POTION) {
        pex_sound_play_at("random.glass", p->x, p->y, p->z, 1.0f, 1.0f);
        pex_projectile_break_effect(p->x, p->y, p->z, p->item_damage);
        float dx = g_player_x - p->x;
        float dy = g_player_y - p->y;
        float dz = g_player_z - p->z;
        float dist = sqrtf(dx * dx + dy * dy + dz * dz);
        if (dist <= 4.0f) player_apply_potion_damage(p->item_damage, 1.0f - dist / 4.0f);
        pex_apply_potion_to_passive_mobs(p->x, p->y, p->z, p->item_damage);
    } else if (p->type == FLAT_PROJECTILE_XP_BOTTLE) {
        pex_sound_play_at("random.glass", p->x, p->y, p->z, 1.0f, 1.0f);
        pex_projectile_break_effect(p->x,p->y,p->z,0);
        int total = 3 + rand() % 5 + rand() % 5;
        while (total > 0) {
            int v = pex_xp_orb_split_value(total);
            pex_spawn_xp_orb(p->x, p->y, p->z, v);
            total -= v;
        }
    } else if (p->type == FLAT_PROJECTILE_LARGE_FIREBALL) {
        pex_projectile_large_fireball_explode_125(p);
    } else if (p->type == FLAT_PROJECTILE_ARROW) {
        pex_sound_play_at("random.bowhit", p->x, p->y, p->z, 1.0f, 1.2f / (pex_rand_float01() * 0.2f + 0.9f));
    } else if (p->type == FLAT_PROJECTILE_PEARL) {
        for (int i=0; i<32; ++i)
            add_portal_particle(p->x,p->y+2.f*pex_rand_float01(),p->z,
                                passive_rand_gaussian_125(),0,passive_rand_gaussian_125());
        land_ender_pearl(p);
    } else if (p->type == FLAT_PROJECTILE_SNOWBALL || p->type == FLAT_PROJECTILE_EGG) {
        if (p->type == FLAT_PROJECTILE_EGG) hatch_thrown_egg(p->x,p->y,p->z);
        for (int i=0; i<8; ++i) {
            DigParticle *chip = alloc_effect_particle(PARTICLE_FOOD,p->x,p->y,p->z);
            if (!chip) break;
            chip->tile = item_icon_tile(ITEM_SNOWBALL);
            chip->gravity = 1;
            chip->scale = .5f + .5f*pex_rand_float01();
            chip->max_age = 8 + rand()%12;
            chip->tex_u_jitter = 3.f*pex_rand_float01();
            chip->tex_v_jitter = 3.f*pex_rand_float01();
            chip->mx = .1f*passive_rand_gaussian_125();
            chip->my = .1f*pex_rand_float01();
            chip->mz = .1f*passive_rand_gaussian_125();
        }
    }
    p->active = 0;
}

static int passive_ray_intersect_aabb(const FlatAABB *,float,float,float,float,float,float,float,float *);

/* Falling blocks and primed TNT intercept attacks but do not take damage.
   Only return a vehicle if it was the nearest intersection. */
static FlatVehicle *pick_physical_entity(float x,float y,float z,float dx,float dy,float dz,
                                          float margin,float *limit) {
    FlatVehicle *vehicle = NULL;
    float t;
    for (int i=0; i<MAX_FALLING_BLOCK_ENTITIES; ++i) {
        FlatFallingBlock *f = &g_falling_blocks[i];
        if (!f->active) continue;
        float r=.49f+margin;
        FlatAABB box={f->x-r,f->y-r,f->z-r,f->x+r,f->y+r,f->z+r};
        if (passive_ray_intersect_aabb(&box,x,y,z,dx,dy,dz,*limit,&t) && t<*limit) *limit=t;
    }
    for (int i=0; i<MAX_VEHICLE_ENTITIES; ++i) {
        FlatVehicle *v = &g_vehicles[i];
        if (!v->active) continue;
        float r = (v->type==FLAT_VEHICLE_BOAT ? .75f : .49f)+margin;
        float h = vehicle_half_height(v->type)+margin;
        FlatAABB box = {v->x-r,v->y-h,v->z-r,v->x+r,v->y+h,v->z+r};
        if (passive_ray_intersect_aabb(&box,x,y,z,dx,dy,dz,*limit,&t) && t<*limit) {
            *limit=t;
            vehicle=v;
        }
    }
    return vehicle;
}

static void seat_boat_rider(const FlatVehicle *v) {
    float angle=v->yaw*(float)M_PI/180.f;
    float offset=v->type==FLAT_VEHICLE_BOAT ? .4f : 0;
    g_player_x=v->x+offset*cosf(angle);
    g_player_z=v->z+offset*sinf(angle);
    g_player_y=v->y-.3f+1.62f-.5f;
    g_player_fall_distance=0;
    g_player_on_ground=g_player_server_on_ground=g_player_collided_horiz=0;
}

static void toggle_boat_rider(FlatVehicle *v) {
    g_boat_rider_yaw_pending=0;
    g_player_motion_x=g_player_motion_y=g_player_motion_z=0;
    g_player_fall_distance=0;
    if (v==g_ridden_boat) {
        g_ridden_boat=NULL;
        g_player_x=v->x;
        g_player_y=v->y+vehicle_half_height(v->type)+1.62f;
        g_player_z=v->z;
    } else {
        g_player_riding_passive_mob=-1;
        g_ridden_boat=v;
        seat_boat_rider(v);
    }
    g_player_prev_x=g_player_x;
    g_player_prev_y=g_player_y;
    g_player_prev_z=g_player_z;
    g_save_dirty=1;
}

static void damage_vehicle(FlatVehicle *v,int damage) {
    if (!v || !v->active || damage<0) return;
    if (damage<=4) {
        v->hit_direction = v->hit_direction < 0 ? 1 : -1;
        v->hit_ticks = 10;
        v->damage_taken += 10*damage;
        if (v->damage_taken<=40) return;
    }
    if (g_ridden_boat==v) toggle_boat_rider(v);
    v->active=0;
    g_save_dirty=1;
    if (v->type==FLAT_VEHICLE_BOAT) {
        for (int i=0;i<5;++i)
            spawn_item_stack(v->x,v->y,v->z,make_stack(i<3 ? BLOCK_PLANKS : ITEM_STICK,1,0),1);
    } else {
        spawn_item_stack(v->x,v->y,v->z,make_stack(ITEM_MINECART_EMPTY,1,0),1);
        if (v->type==FLAT_VEHICLE_MINECART_CHEST || v->type==FLAT_VEHICLE_MINECART_FURNACE)
            spawn_item_stack(v->x,v->y,v->z,make_stack(v->type==FLAT_VEHICLE_MINECART_CHEST ? BLOCK_CHEST : BLOCK_FURNACE,1,0),1);
    }
}

static int projectile_ignores_owner(const FlatProjectile *p) {
    if (p->type == FLAT_PROJECTILE_ARROW) return p->ticks_in_air < 5;
    if (p->type == FLAT_PROJECTILE_SMALL_FIREBALL || p->type == FLAT_PROJECTILE_LARGE_FIREBALL)
        return p->age < 25;
    return p->age < 5;
}

static int pex_projectile_player_hit(const FlatProjectile *p, float x1, float y1, float z1, float *t) {
    if ((p->owner_type == 0 && projectile_ignores_owner(p)) || g_player_dead) return 0;
    /* Player coordinates are eye-relative. Expand all sides by 0.3 for projectiles. */
    FlatAABB box = {g_player_x-.6f, g_player_y-1.92f, g_player_z-.6f,
                    g_player_x+.6f, g_player_y+.48f, g_player_z+.6f};
    return passive_ray_intersect_aabb(&box,p->x,p->y,p->z,x1-p->x,y1-p->y,z1-p->z,1.f,t);
}

static int pex_projectile_passive_hit_excluding_owner(const FlatProjectile *p, float x0, float y0, float z0,
                                                      float x1, float y1, float z1, float *out_t,
                                                      float *out_x, float *out_y, float *out_z, int *out_mob_index) {
    float dx = x1 - x0, dy = y1 - y0, dz = z1 - z0;
    float best_t = 2.0f;
    int found = 0;
    int best_idx = -1;
    for (int mi = 0; mi < MAX_PASSIVE_MOBS; ++mi) {
        PassiveMob *m = &g_passive_mobs[mi];
        if (!m->active || m->death_time > 0) continue;
        if (p && p->owner_type == 1 && mi == p->owner_mob_index && m->type == p->owner_mob_type &&
            projectile_ignores_owner(p)) continue;
        float expand = 0.30f;
        if (m->type == PASSIVE_MOB_ENDER_DRAGON) {
            float dragon_t = 0.0f;
            int dragon_part = -1;
            if (passive_dragon_segment_part_hit_125(m, x0, y0, z0, dx, dy, dz, 1.0f, expand,
                                                     &dragon_t, &dragon_part) && dragon_t < best_t) {
                best_t = dragon_t; found = 1; best_idx = mi;
                g_passive_projectile_dragon_part_125 = dragon_part;
            }
            continue;
        }
        float radius = m->width * .5f + expand, tmin;
        FlatAABB box = {m->x-radius,m->y-expand,m->z-radius,
                        m->x+radius,m->y+m->height+expand,m->z+radius};
        if (passive_ray_intersect_aabb(&box,x0,y0,z0,dx,dy,dz,1.f,&tmin) && tmin < best_t) { best_t = tmin; found = 1; best_idx = mi; }
    }
    if (!found) return 0;
    if (out_t) *out_t = best_t;
    if (out_x) *out_x = x0 + dx * best_t;
    if (out_y) *out_y = y0 + dy * best_t;
    if (out_z) *out_z = z0 + dz * best_t;
    if (out_mob_index) *out_mob_index = best_idx;
    return 1;
}

static int pex_projectile_attack_damage_125(const FlatProjectile *p) {
    if (!p) return 0;
    if (p->type==FLAT_PROJECTILE_SMALL_FIREBALL) return 5;
    if (p->type == FLAT_PROJECTILE_LARGE_FIREBALL) return 4;
    int base = p->damage;
    if (base <= 0 && p->type == FLAT_PROJECTILE_ARROW) base = 2;
    if (base <= 0) return 0;
    int damage = base;
    if (p->type == FLAT_PROJECTILE_ARROW) {
        float speed = sqrtf(p->mx * p->mx + p->my * p->my + p->mz * p->mz);
        float multiplier = (float)base;
        if (!p->owner_type && p->item_damage > 0)
            multiplier += 0.5f * p->item_damage + 0.5f;
        damage = (int)ceilf(speed * multiplier);
    }
    if (p->critical && damage > 0) damage += rand() % (damage / 2 + 2);
    return damage;
}

static int pex_projectile_damage_passive_mob(int mob_index, const FlatProjectile *p, float src_x, float src_z) {
    if (!p || mob_index < 0 || mob_index >= MAX_PASSIVE_MOBS) return 0;
    PassiveMob *m = &g_passive_mobs[mob_index];
    if (!m->active || m->death_time > 0) return 0;
    int damage = pex_projectile_attack_damage_125(p);
    if (m->type == PASSIVE_MOB_ENDER_DRAGON && g_passive_projectile_dragon_part_125 != 0 && damage > 0)
        damage = damage / 4 + 1;
    g_passive_projectile_dragon_part_125 = -1;
    /* EntitySnowball.onImpact deals zero to every entity except Blazes (3).
       A zero-damage snowball still bursts, but it must not injure ordinary mobs. */
    if (damage <= 0 && p->type == FLAT_PROJECTILE_SNOWBALL && m->type == PASSIVE_MOB_BLAZE) damage = 3;
    if (damage <= 0 && p->type != FLAT_PROJECTILE_EGG && p->type != FLAT_PROJECTILE_SNOWBALL &&
        p->type != FLAT_PROJECTILE_PEARL) return 0;
    PexDamageSource source;
    if (p->type == FLAT_PROJECTILE_ARROW) source = pex_damage_source_arrow(p);
    else if (p->type == FLAT_PROJECTILE_SMALL_FIREBALL || p->type == FLAT_PROJECTILE_LARGE_FIREBALL) source = pex_damage_source_fireball(p);
    else source = pex_damage_source_thrown(p);
    source.direct_x = src_x;
    source.direct_y = p->y;
    source.direct_z = src_z;
    int accepted=pex_mob_attack_entity_from(m, source, damage);
    if (accepted && (p->type==FLAT_PROJECTILE_SMALL_FIREBALL || (p->fire_ticks>0 && p->type==FLAT_PROJECTILE_ARROW)) && m->burn_time<100)
        m->burn_time = 100;
    if(accepted && p->type==FLAT_PROJECTILE_ARROW && p->arrow_knockback>0){
        float h=sqrtf(p->mx*p->mx+p->mz*p->mz);
        if(h>1.0e-6f){m->mx+=p->mx*(float)p->arrow_knockback*0.6f/h;m->my+=0.1f;m->mz+=p->mz*(float)p->arrow_knockback*0.6f/h;}
    }
    return accepted;
}

static void pex_arrow_bounce_from_rejected_hit_125(FlatProjectile *p) {
    if(!p)return;
    p->mx*=-0.1f;p->my*=-0.1f;p->mz*=-0.1f;
    p->yaw+=180.0f;p->prev_yaw+=180.0f;p->ticks_in_air=0;
}

static int pex_difficulty_scaled_mob_damage(int base) {
    int d = g_opts.difficulty & 3;
    if (d == 0 || base <= 0) return 0;
    if (d == 1) return base / 2 + 1;
    if (d == 3) return base * 3 / 2;
    return base;
}

/* Player body expanded by one block horizontally for pickup callbacks. */
static int player_pickup_overlap(float x,float bottom,float z,float radius,float height) {
    return fabsf(x-g_player_x) < 1.3f+radius && fabsf(z-g_player_z) < 1.3f+radius &&
           bottom+height > g_player_y-1.62f && bottom < g_player_y+.18f;
}

static int pex_arrow_try_player_pickup_125(FlatProjectile *p) {
    if(!p||p->type!=FLAT_PROJECTILE_ARROW||!p->in_ground||!p->player_arrow||p->arrow_shake>0||g_player_dead)return 0;
    if(!player_pickup_overlap(p->x,p->y,p->z,.25f,.5f))return 0;
    if(!inventory_add_stack(make_stack(ITEM_ARROW,1,0)))return 0;
    pex_sound_play_at("random.pop",p->x,p->y,p->z,0.2f,((pex_rand_float01()-pex_rand_float01())*0.7f+1.0f)*2.0f);
    p->active=0;
    return 1;
}

static void pex_arrow_embed_in_block_125(FlatProjectile *p,const FlatRayHit *wall) {
    if(!p)return;
    p->tile_x=wall->bx;p->tile_y=wall->by;p->tile_z=wall->bz;
    float hx=wall->hx,hy=wall->hy,hz=wall->hz;
    p->in_tile=flat_get_block(p->tile_x,p->tile_y,p->tile_z);
    p->in_data=flat_get_meta(p->tile_x,p->tile_y,p->tile_z);
    float len=sqrtf(p->mx*p->mx+p->my*p->my+p->mz*p->mz);
    p->x=hx;p->y=hy;p->z=hz;
    if(len>1.0e-6f){p->x-=p->mx/len*0.05f;p->y-=p->my/len*0.05f;p->z-=p->mz/len*0.05f;}
    p->mx=p->my=p->mz=0.0f;p->in_ground=1;p->arrow_shake=7;p->critical=0;p->ticks_in_ground=0;
    pex_sound_play_at("random.bowhit",p->x,p->y,p->z,1.0f,1.2f/(pex_rand_float01()*0.2f+0.9f));
}

static void pex_projectile_update_rotation_125(FlatProjectile *p) {
    if (!p) return;
    float horiz = sqrtf(p->mx * p->mx + p->mz * p->mz);
    float target_yaw = atan2f(p->mx, p->mz) * 57.2957795f;
    float target_pitch = atan2f(p->my, horiz) * 57.2957795f;
    while (target_pitch - p->prev_pitch < -180.0f) p->prev_pitch -= 360.0f;
    while (target_pitch - p->prev_pitch >= 180.0f) p->prev_pitch += 360.0f;
    while (target_yaw - p->prev_yaw < -180.0f) p->prev_yaw -= 360.0f;
    while (target_yaw - p->prev_yaw >= 180.0f) p->prev_yaw += 360.0f;
    p->pitch = p->prev_pitch + (target_pitch - p->prev_pitch) * 0.2f;
    p->yaw = p->prev_yaw + (target_yaw - p->prev_yaw) * 0.2f;
}

static JavaRandom fire_clock;
static void eye_set_course(FlatProjectile *p,float x,float y,float z) {
    float dx=x-p->x, dz=z-p->z, distance=hypotf(dx,dz);
    p->eye_x=distance>12 ? p->x+12*dx/distance : x;
    p->eye_z=distance>12 ? p->z+12*dz/distance : z;
    p->eye_y=distance>12 ? p->y+8 : y;
}

static int launch_eye(void) {
    if (g_current_dimension!=PEX_DIM_OVERWORLD || !g_world_type || !g_world_map_features) return 0;
    int slot=0;
    while (slot<MAX_PROJECTILE_ENTITIES && g_projectiles[slot].active) slot++;
    if (slot==MAX_PROJECTILE_ENTITIES) return 0;
    int sx[3],sz[3],target=0;
    worldgen_get_stronghold_coords(g_world_seed,sx,sz);
    double best=HUGE_VAL;
    for (int i=0;i<3;i++) {
        double dx=sx[i]*16+8-(int)g_player_x, dz=sz[i]*16+8-(int)g_player_z;
        if (dx*dx+dz*dz<best) { best=dx*dx+dz*dz; target=i; }
    }
    FlatProjectile *p=&g_projectiles[slot];
    *p=(FlatProjectile){.active=1,.type=FLAT_PROJECTILE_EYE,
        .x=g_player_x,.y=g_player_y,.z=g_player_z,
        .prev_x=g_player_x,.prev_y=g_player_y,.prev_z=g_player_z,
        .eye_drops=jr_next_int_bound(&fire_clock,5)>0};
    eye_set_course(p,sx[target]*16+8,64,sz[target]*16+8);
    return 1;
}

static void tick_eye(FlatProjectile *p) {
    p->x+=p->mx; p->y+=p->my; p->z+=p->mz;
    float dx=p->eye_x-p->x, dz=p->eye_z-p->z;
    float d=hypotf(dx,dz), speed=hypotf(p->mx,p->mz);
    speed+=(d-speed)*.0025f;
    if (d<1) { speed*=.8f; p->my*=.8f; }
    float angle=atan2f(dz,dx);
    p->mx=cosf(angle)*speed;
    p->mz=sinf(angle)*speed;
    p->my+=((p->y<p->eye_y ? 1.f : -1.f)-p->my)*.015f;
    float x=p->x-.25f*p->mx,y=p->y-.25f*p->my,z=p->z-.25f*p->mz;
    if (block_is_water(flat_get_block((int)floorf(p->x),(int)floorf(p->y),(int)floorf(p->z)))) {
        for (int i=0;i<4;i++) add_bubble_particle(x,y,z,p->mx,p->my,p->mz);
    } else add_portal_particle(x+.6f*pex_rand_float01()-.3f,y-.5f,z+.6f*pex_rand_float01()-.3f,p->mx,p->my,p->mz);
    if (p->age<=80) return;
    p->active=0;
    if (p->eye_drops) spawn_item_stack(p->x,p->y,p->z,make_stack(ITEM_EYE_OF_ENDER,1,0),1);
    else for (int i=0;i<8;i++) {
        DigParticle *chip=alloc_effect_particle(PARTICLE_FOOD,p->x,p->y,p->z);
        if (chip) { chip->tile=item_icon_tile(ITEM_EYE_OF_ENDER); chip->gravity=1; chip->scale=1; chip->max_age=8+rand()%12; }
    }
}

static void update_projectiles(void) {
    for (int i = 0; i < MAX_PROJECTILE_ENTITIES; ++i) {
        FlatProjectile *p = &g_projectiles[i];
        if (!p->active) continue;
        p->prev_x = p->x; p->prev_y = p->y; p->prev_z = p->z;
        p->prev_yaw = p->yaw; p->prev_pitch = p->pitch;
        if (p->fire_ticks > 0) --p->fire_ticks;
        p->age++;
        /* Java projectiles are server-owned. Their lightweight visual
           prediction is advanced by protocol_47je once per network movement
           tick; never let 1.2.5 local impact/damage logic delete or explode
           them before the server sends Destroy Entities. */
        if (g_mp_connected && p->owner_type == 2) continue;
        if (p->type==FLAT_PROJECTILE_EYE) { tick_eye(p); continue; }
        /* Base entity water contact is sampled before the flight step. */
        float radius = projectile_half_width(p->type);
        float extent = radius-.001f;
        int in_water = entity_water_box(p->x-extent,p->y+.401f,p->z-extent,
            p->x+extent,p->y+2.f*radius-.401f,p->z+extent,&p->mx,&p->my,&p->mz);
        if(p->type==FLAT_PROJECTILE_ARROW){
            if(p->arrow_shake>0)--p->arrow_shake;
            if(p->in_ground){
                int id=flat_get_block(p->tile_x,p->tile_y,p->tile_z);
                int meta=flat_get_meta(p->tile_x,p->tile_y,p->tile_z);
                if(id==p->in_tile&&meta==p->in_data){
                    if(++p->ticks_in_ground>=1200){p->active=0;continue;}
                    if(pex_arrow_try_player_pickup_125(p))continue;
                    continue;
                }
                p->in_ground=0;
                p->mx*=pex_rand_float01()*0.2f;p->my*=pex_rand_float01()*0.2f;p->mz*=pex_rand_float01()*0.2f;
                p->ticks_in_ground=0;p->ticks_in_air=0;
            }else ++p->ticks_in_air;
        }
        if (p->type == FLAT_PROJECTILE_ARROW && p->critical) {
            for (int c = 0; c < 4; ++c) {
                float t = (float)c / 4.0f;
                add_crit_particle(p->x + p->mx * t, p->y + p->my * t, p->z + p->mz * t,
                                  -p->mx, -p->my + 0.2f, -p->mz);
            }
        }
        float nx = p->x + p->mx;
        float ny = p->y + p->my;
        float nz = p->z + p->mz;
        int hit = 0;
        float hit_t = 2.0f, hx = 0.0f, hy = 0.0f, hz = 0.0f;
        float ehx = 0.0f, ehy = 0.0f, ehz = 0.0f, et = 2.0f;
        int passive_hit_idx = -1;
        FlatRayHit wall={0};
        if (p->type==FLAT_PROJECTILE_SMALL_FIREBALL) {
            /* The first tick starts at rest and accumulates the initial
               velocity stored by the launcher. */
            if (p->age==1) {
                add_smoke_particle(p->x,p->y+.5f,p->z,0,0,0,1);
                continue;
            }
        }
        /* Clip the segment at terrain before comparing entity intersections.
           All hit fractions below use the same clipped endpoint. */
        const float origin[]={p->x,p->y,p->z}, dir[]={p->mx,p->my,p->mz};
        wall=trace_blocks(origin,dir,1.f,0,0,p->type==FLAT_PROJECTILE_ARROW);
        if (wall.hit) { nx=wall.hx; ny=wall.hy; nz=wall.hz; }
        if (pex_projectile_passive_hit_excluding_owner(p, p->x, p->y, p->z, nx, ny, nz, &et, &ehx, &ehy, &ehz, &passive_hit_idx)) {
            hit = 1; hit_t = et; hx = ehx; hy = ehy; hz = ehz;
        }
        if (wall.hit && !hit) { hit=1; hit_t=1.f; hx=nx; hy=ny; hz=nz; }
        float player_t;
        int player_hit = pex_projectile_player_hit(p,nx,ny,nz,&player_t) && player_t < hit_t;
        if (player_hit) hit_t = player_t;
        float physical_t=fminf(hit_t,1.f);
        FlatVehicle *vehicle=pick_physical_entity(p->x,p->y,p->z,nx-p->x,ny-p->y,nz-p->z,.3f,&physical_t);
        int physical_hit=physical_t<fminf(hit_t,1.f);
        if (physical_hit) {
            player_hit=0;
            hit_t=physical_t;
        }
        if (pex_dragon_crystal_projectile_hit_125(p, p->x, p->y, p->z, nx, ny, nz, fminf(hit_t,1.f), &et, &ehx, &ehy, &ehz)) {
            if (et < hit_t) { physical_hit=0; player_hit=0; wall.hit=0; hit = 1; hit_t = et; hx = ehx; hy = ehy; hz = ehz; passive_hit_idx = -1; }
        }
        if (physical_hit) {
            p->x+=(nx-p->x)*physical_t;
            p->y+=(ny-p->y)*physical_t;
            p->z+=(nz-p->z)*physical_t;
            if (vehicle) damage_vehicle(vehicle,pex_projectile_attack_damage_125(p));
            else if (p->type==FLAT_PROJECTILE_ARROW) { pex_arrow_bounce_from_rejected_hit_125(p); continue; }
            pex_projectile_impact(p);
            continue;
        }
        if (player_hit) {
            int dmg=pex_projectile_attack_damage_125(p);
            if (p->owner_type==1) dmg=pex_difficulty_scaled_mob_damage(dmg);
            int accepted=1;
            if (dmg > 0) {
                PexDamageSource source;
                if (p->type == FLAT_PROJECTILE_ARROW) source = pex_damage_source_arrow(p);
                else if (p->type == FLAT_PROJECTILE_SMALL_FIREBALL || p->type == FLAT_PROJECTILE_LARGE_FIREBALL) source = pex_damage_source_fireball(p);
                else source = pex_damage_source_thrown(p);
                accepted=player_attack_entity_from(source,dmg);
                if (accepted && !g_player_dead && (p->type==FLAT_PROJECTILE_SMALL_FIREBALL || (p->type==FLAT_PROJECTILE_ARROW && p->fire_ticks>0)) && g_player_fire_ticks<100)
                    g_player_fire_ticks = 100;
            }
            p->x += (nx-p->x)*player_t;
            p->y += (ny-p->y)*player_t;
            p->z += (nz-p->z)*player_t;
            if(p->type==FLAT_PROJECTILE_ARROW&&!accepted){pex_arrow_bounce_from_rejected_hit_125(p);continue;}
            pex_projectile_impact(p);continue;
        }
        if (hit) {
            if (passive_hit_idx >= 0) {
                int accepted=pex_projectile_damage_passive_mob(passive_hit_idx,p,p->x,p->z);
                p->x=hx;p->y=hy;p->z=hz;
                if(p->type==FLAT_PROJECTILE_ARROW&&!accepted){pex_arrow_bounce_from_rejected_hit_125(p);continue;}
                pex_projectile_impact(p);continue;
            }
            if(wall.hit && p->type==FLAT_PROJECTILE_ARROW){pex_arrow_embed_in_block_125(p,&wall);continue;}
            if (wall.hit && p->type==FLAT_PROJECTILE_SMALL_FIREBALL) small_fireball_ignite(&wall);
            p->x = hx; p->y = hy; p->z = hz; pex_projectile_impact(p); continue;
        }
        p->x = nx; p->y = ny; p->z = nz;
        pex_projectile_update_rotation_125(p);
        int cell = flat_get_block((int)floorf(p->x), (int)floorf(p->y), (int)floorf(p->z));
        if (p->type == FLAT_PROJECTILE_ARROW) {
            if (in_water) p->fire_ticks = 0;
            else if (cell == BLOCK_FIRE && p->fire_ticks < 100) p->fire_ticks = 100;
        }
        float drag = (p->type == FLAT_PROJECTILE_SMALL_FIREBALL || p->type == FLAT_PROJECTILE_LARGE_FIREBALL) ? 0.95f : 0.99f;
        if (in_water) {
            for (int b = 0; b < 4; ++b)
                add_bubble_particle(p->x - p->mx * 0.25f, p->y - p->my * 0.25f, p->z - p->mz * 0.25f,
                                    p->mx, p->my, p->mz);
            drag = 0.80f;
        }
        if (p->type==FLAT_PROJECTILE_SMALL_FIREBALL || p->type==FLAT_PROJECTILE_LARGE_FIREBALL) {
            /* Drag preserves the acceleration direction, including in water. */
            float speed=sqrtf(p->mx*p->mx+p->my*p->my+p->mz*p->mz);
            if (speed>0.f) drag*=1.f+.1f/speed;
        }
        p->mx *= drag; p->my *= drag; p->mz *= drag;
        if (p->type == FLAT_PROJECTILE_SMALL_FIREBALL || p->type == FLAT_PROJECTILE_LARGE_FIREBALL) {
            add_smoke_particle(p->x, p->y + 0.5f, p->z, 0.0f, 0.0f, 0.0f, 1.0f);
        } else {
            int thrown = p->type == FLAT_PROJECTILE_EGG || p->type == FLAT_PROJECTILE_SNOWBALL ||
                         p->type == FLAT_PROJECTILE_PEARL;
            p->my -= thrown ? 0.03f : (p->type == FLAT_PROJECTILE_XP_BOTTLE ? 0.07f : 0.05f);
        }
        if (p->fire_ticks > 0) add_flame_particle(p->x, p->y, p->z, -p->mx * 0.05f, 0.01f, -p->mz * 0.05f);
        if (p->y < -32.0f || (p->type != FLAT_PROJECTILE_ARROW && p->age > 1200)) p->active = 0;
    }
}

/* Centered bodies without a living entity's step-up retry. */
static int move_centered_body(const FlatVehicle *self, float *x, float *y, float *z, float *mx, float *my, float *mz,
                              float w, float h, int *grounded) {
    float dx=*mx, dy=*my, dz=*mz;
    FlatAABB box = {*x-w,*y-h,*z-w,*x+w,*y+h,*z+w};
    FlatAABB sweep = box;
    if (dx < 0) sweep.minx += dx; else sweep.maxx += dx;
    if (dy < 0) sweep.miny += dy; else sweep.maxy += dy;
    if (dz < 0) sweep.minz += dz; else sweep.maxz += dz;
    FlatAABB boxes[128];
    int n = movement_boxes(&sweep, boxes, 128, self);
    float odx=dx, ody=dy, odz=dz;
    for (int i=0;i<n;++i) dy=aabb_clip_y(&boxes[i],&box,dy);
    aabb_offset(&box,0,dy,0);
    for (int i=0;i<n;++i) dx=aabb_clip_x(&boxes[i],&box,dx);
    aabb_offset(&box,dx,0,0);
    for (int i=0;i<n;++i) dz=aabb_clip_z(&boxes[i],&box,dz);
    aabb_offset(&box,0,0,dz);
    *x+=dx; *y+=dy; *z+=dz;
    *grounded = ody!=dy && ody<0;
    if (odx!=dx) *mx=0;
    if (ody!=dy) *my=0;
    if (odz!=dz) *mz=0;
    return odx!=dx || odz!=dz;
}

static void update_xp_orbs(void) {
    if (g_player_xp_pickup_cooldown > 0) --g_player_xp_pickup_cooldown;
    for (int i = 0; i < MAX_XP_ORBS; ++i) {
        FlatXPOrb *o = &g_xp_orbs[i];
        if (!o->active) continue;
        if (o->pickup_delay > 0) --o->pickup_delay;
        o->prev_x=o->x; o->prev_y=o->y; o->prev_z=o->z;
        (void)entity_water_box(o->x-.25f,o->y-.25f,o->z-.25f,o->x+.25f,o->y+.25f,o->z+.25f, &o->mx, &o->my, &o->mz);
        o->my -= 0.03f;
        int fluid = flat_get_block((int)floorf(o->x),(int)floorf(o->y),(int)floorf(o->z));
        if (fluid == BLOCK_LAVA || fluid == BLOCK_STILL_LAVA) {
            o->my=0.20f;
            o->mx=(pex_rand_float01()-pex_rand_float01())*0.20f;
            o->mz=(pex_rand_float01()-pex_rand_float01())*0.20f;
            pex_sound_play_at("random.fizz",o->x,o->y,o->z,0.4f,2.0f+pex_rand_float01()*0.4f);
        }
        (void)flat_entity_push_out_025(&o->x,&o->y,&o->z,&o->mx,&o->my,&o->mz);
        float dx=g_player_x-o->x;
        float dy=g_player_y-o->y; /* g_player_y is the first-person eye position */
        float dz=g_player_z-o->z;
        float nx=dx/8.0f, ny=dy/8.0f, nz=dz/8.0f;
        float nd=sqrtf(nx*nx+ny*ny+nz*nz);
        float pull=1.0f-nd;
        if (!g_player_dead && pull>0.0f && nd>0.00001f) {
            pull*=pull;
            o->mx += nx/nd*pull*0.10f;
            o->my += ny/nd*pull*0.10f;
            o->mz += nz/nd*pull*0.10f;
        }
        move_centered_body(NULL,&o->x,&o->y,&o->z,&o->mx,&o->my,&o->mz,.25f,.25f,&o->on_ground);
        float friction=0.98f;
        if (o->on_ground) {
            int below=flat_get_block((int)floorf(o->x),(int)floorf(o->y-0.25f)-1,(int)floorf(o->z));
            friction=block_slipperiness_for_item(below)*0.98f;
        }
        o->mx*=friction; o->my*=0.98f; o->mz*=friction;
        if (o->on_ground) o->my*=-0.90f;
        ++o->color; ++o->age;
        if (!g_player_dead && o->pickup_delay==0 && g_player_xp_pickup_cooldown==0 &&
            player_pickup_overlap(o->x,o->y-.25f,o->z,.25f,.5f)) {
            g_player_xp_pickup_cooldown=2;
            pex_sound_play("random.orb",0.1f,0.5f*((pex_rand_float01()-pex_rand_float01())*0.7f+1.8f));
            player_add_experience(o->value);
            o->active=0;
            g_save_dirty=1;
            continue;
        }
        if (o->age>=6000 || o->y<-32.0f) { o->active=0; g_save_dirty=1; }
    }
}

static int inventory_has_item_id(int id) {
    if (player_is_creative()) return 1;
    for (int i = 0; i < 36; ++i) {
        ItemStack *st = &g_inventory[i];
        if (!stack_empty(st) && st->id == id) return 1;
    }
    return 0;
}

static void cancel_bow_use(void) {
    g_bow_item_in_use = 0;
    g_bow_use_ticks = 0;
    g_bow_use_slot = -1;
    g_bow_use_damage = 0;
}

static void cancel_sword_item_use(void) {
    g_sword_item_in_use = 0;
    g_sword_use_ticks = 0;
    g_sword_use_slot = -1;
    g_sword_use_id = 0;
    g_sword_use_damage = 0;
}

static int player_is_blocking_125(void) {
    if (!g_sword_item_in_use) return 0;
    if (g_sword_use_slot < 0 || g_sword_use_slot >= 36) return 0;
    if (g_selected_hotbar_slot != g_sword_use_slot) return 0;
    const ItemStack *held = &g_inventory[g_sword_use_slot];
    return !stack_empty(held) && held_is_sword(held->id) &&
           held->id == g_sword_use_id && held->damage == g_sword_use_damage;
}

static void cancel_food_use(void) {
    if (g_food_ticks_left && g_mp_connected) pex_net_send_release_use_item();
    g_food_ticks_left = 0;
}

static void update_food_use_tick(void) {
    if (!g_food_ticks_left) return;
    ItemStack *held = &g_inventory[g_food_slot];
    int drink = g_food_id == ITEM_BUCKET_MILK || g_food_id == ITEM_POTION;
    if (!g_right_use_button_down || g_screen != SCREEN_INGAME || g_player_dead ||
        g_player_health <= 0 || (!drink && player_is_creative()) || g_food_slot != g_selected_hotbar_slot ||
        stack_empty(held) || held->id != g_food_id || held->damage != g_food_damage) {
        cancel_food_use();
        return;
    }
    if ((g_food_ticks_left <= 25 && g_food_ticks_left % 4 == 0) || g_food_ticks_left == 1) {
        if (drink) pex_sound_play("random.drink", 0.5f, 0.9f + pex_rand_float01() * 0.1f);
        else {
            spawn_food_particles(g_food_id, g_food_ticks_left == 1 ? 16 : 5);
            pex_sound_play("random.eat", (rand() & 1) ? 1.0f : 0.5f,
                       1.0f + (pex_rand_float01() - pex_rand_float01()) * 0.2f);
        }
    }
    if (--g_food_ticks_left || g_mp_connected) return;

    int id = held->id;
    if (drink) {
        if (id == ITEM_BUCKET_MILK) memset(g_player_potion_effects, 0, sizeof(g_player_potion_effects));
        else player_apply_potion_damage(held->damage, 1.0f);
        consume_held_stack_one(held, id == ITEM_BUCKET_MILK ? ITEM_BUCKET_EMPTY : ITEM_GLASS_BOTTLE);
        pex_stats_add_used(id, 1);
        g_save_dirty = 1;
        return;
    }
    player_food_add_stats(item_food_heal_amount(id), item_food_saturation_modifier(id));
    consume_held_stack_one(held, id == ITEM_BOWL_SOUP ? ITEM_BOWL_EMPTY : 0);
    if (id == ITEM_APPLE_GOLD) player_apply_potion_effect(PEX_POTION_REGENERATION, 100, 0, 1.0f);
    if (id == ITEM_SPIDER_EYE) player_apply_potion_effect(PEX_POTION_POISON, 100, 0, 1.0f);
    if ((id == ITEM_CHICKEN_RAW && pex_rand_float01() < 0.3f) ||
        (id == ITEM_ROTTEN_FLESH && pex_rand_float01() < 0.8f))
        player_apply_potion_effect(PEX_POTION_HUNGER, 600, 0, 1.0f);
    pex_sound_play("random.burp", 0.5f, 0.9f + pex_rand_float01() * 0.1f);
    pex_stats_add_used(id, 1);
    g_save_dirty = 1;
}

static int player_is_using_item_125(void) {
    return g_food_ticks_left || g_bow_item_in_use || player_is_blocking_125();
}

static int try_start_sword_item_use(ItemStack *held) {
    if (!held || stack_empty(held) || !held_is_sword(held->id)) return 0;
    g_sword_item_in_use = 1;
    g_sword_use_ticks = 0;
    g_sword_use_slot = (int)(held - g_inventory);
    g_sword_use_id = held->id;
    g_sword_use_damage = held->damage;
    return 1;
}

static void stop_sword_item_use(int send_release_packet) {
    if (!g_sword_item_in_use) return;
    cancel_sword_item_use();
    if (send_release_packet && g_mp_connected) pex_net_send_release_use_item();
}

static void update_sword_item_use_tick(void) {
    if (!g_sword_item_in_use) return;
    if (g_screen != SCREEN_INGAME || g_player_dead || !g_right_use_button_down ||
        !player_is_blocking_125()) {
        stop_sword_item_use(1);
        return;
    }
    if (g_sword_use_ticks < 72000) g_sword_use_ticks++;
    if (g_sword_use_ticks >= 72000) stop_sword_item_use(1);
}

static int try_start_bow_item_use(ItemStack *held) {
    if (!held || stack_empty(held) || held->id != ITEM_BOW) return 0;
    if (!inventory_has_item_id(ITEM_ARROW)) return 0;
    g_bow_item_in_use = 1;
    g_bow_use_ticks = 0;
    g_bow_use_slot = (int)(held - g_inventory);
    g_bow_use_damage = held->damage;
    return 1;
}

static int release_bow_item_use(void) {
    if (!g_bow_item_in_use) return 0;
    int slot = g_bow_use_slot;
    int ticks = g_bow_use_ticks;
    int start_damage = g_bow_use_damage;
    cancel_bow_use();
    if (slot < 0 || slot >= 9 || slot != g_selected_hotbar_slot) return 0;
    ItemStack *held = &g_inventory[slot];
    if (stack_empty(held) || held->id != ITEM_BOW || held->damage != start_damage) return 0;
    /* Survival still requires an arrow to start drawing with Infinity. */
    int free_shot = player_is_creative() || item_stack_enchant_level_125(held, PEX_ENCHANT_INFINITY);
    if (!free_shot && !inventory_has_item_id(ITEM_ARROW)) return 0;

    float draw = (float)ticks / 20.0f;
    draw = (draw * draw + draw * 2.0f) / 3.0f;
    if (draw < 0.1f) return 0;
    if (draw > 1.0f) draw = 1.0f;
    if (!pex_spawn_projectile_with_speed(FLAT_PROJECTILE_ARROW, 0, draw * 3.0f, 2, draw >= 1.0f)) return 0;
    pex_sound_play("random.bow", 1.0f, 1.0f / (pex_rand_float01() * 0.4f + 1.2f) + draw * 0.5f);
    if (!free_shot) inventory_consume_one_item_id(ITEM_ARROW);
    damage_held_item(held, 1);
    restart_hand_swing();
    g_save_dirty = 1;
    return 1;
}

static void update_bow_item_use_tick(void) {
    if (!g_bow_item_in_use) return;
    if (g_screen != SCREEN_INGAME || g_player_dead || !g_right_use_button_down) {
        (void)release_bow_item_use();
        return;
    }
    if (g_bow_use_slot != g_selected_hotbar_slot || g_bow_use_slot < 0 || g_bow_use_slot >= 36) {
        cancel_bow_use();
        return;
    }
    ItemStack *held = &g_inventory[g_bow_use_slot];
    if (stack_empty(held) || held->id != ITEM_BOW || held->damage != g_bow_use_damage || !inventory_has_item_id(ITEM_ARROW)) {
        cancel_bow_use();
        return;
    }
    if (g_bow_use_ticks < 72000) g_bow_use_ticks++;
}

static int try_use_xp_bottle_item(ItemStack *held) {
    if (!held || stack_empty(held) || held->id != ITEM_EXP_BOTTLE) return 0;
    if (!pex_spawn_projectile(FLAT_PROJECTILE_XP_BOTTLE, 0)) return 0;
    pex_sound_play("random.bow", 0.5f, 0.4f / (pex_rand_float01() * 0.4f + 0.8f));
    consume_held_stack_one(held, 0);
    restart_hand_swing();
    return 1;
}

static int try_use_potion_item(ItemStack *held) {
    if (!held || stack_empty(held) || held->id != ITEM_POTION) return 0;
    int dmg = held->damage;
    if (!(dmg & 16384)) return try_eat_held_food(held);
    if (!pex_spawn_projectile(FLAT_PROJECTILE_POTION, dmg)) return 0;
    pex_sound_play("random.bow", 0.5f, 0.4f / (pex_rand_float01() * 0.4f + 0.8f));
    consume_held_stack_one(held, 0);
    g_save_dirty = 1;
    restart_hand_swing();
    return 1;
}


static int grow_large_plant(int x,int y,int z,JavaRandom *r);
static int bone_meal_grow_tree_at(int x,int y,int z) {
    flat_begin_persistent_edit();
    int ok=grow_large_plant(x,y,z,&fire_clock);
    flat_end_persistent_edit();
    return ok;
}

static int bone_meal_on_grass_at(int x, int y, int z) {
    if (flat_get_block(x, y, z) != BLOCK_GRASS) return 0;
    flat_begin_persistent_edit();
    for (int i = 0; i < 128; ++i) {
        int tx = x;
        int ty = y + 1;
        int tz = z;
        int ok = 1;
        for (int j = 0; j < i / 16; ++j) {
            tx += (rand() % 3) - 1;
            ty += ((rand() % 3) - 1) * (rand() % 3) / 2;
            tz += (rand() % 3) - 1;
            if (flat_get_block(tx, ty - 1, tz) != BLOCK_GRASS || flat_block_is_solid(flat_get_block(tx, ty, tz))) { ok = 0; break; }
        }
        if (!ok || !flat_in_bounds(tx, ty, tz) || flat_get_block(tx, ty, tz) != 0) continue;
        if ((rand() % 10) != 0) { flat_set_block(tx, ty, tz, BLOCK_TALL_GRASS); flat_set_meta_raw(tx, ty, tz, 1); }
        else if ((rand() % 3) != 0) flat_set_block(tx, ty, tz, BLOCK_YELLOW_FLOWER);
        else flat_set_block(tx, ty, tz, BLOCK_RED_ROSE);
    }
    flat_end_persistent_edit();
    return 1;
}

static int try_use_dye_item(ItemStack *held, const FlatRayHit *hit, int target_id) {
    if (!held || stack_empty(held) || held->id != ITEM_DYE_POWDER || !hit || !hit->hit) return 0;
    int dmg = held->damage & 15;

    if (passive_mobs_apply_dye_to_target(dmg)) {
        consume_held_stack_one(held, 0);
        restart_hand_swing();
        g_save_dirty = 1;
        return 1;
    }

    if (dmg != 15) return 0;
    if (target_id == BLOCK_SAPLING || target_id == BLOCK_RED_MUSHROOM || target_id == BLOCK_BROWN_MUSHROOM) {
        if (!bone_meal_grow_tree_at(hit->bx, hit->by, hit->bz)) return 0;
    } else if (target_id == BLOCK_CROPS || target_id == BLOCK_PUMPKIN_STEM || target_id == BLOCK_MELON_STEM) {
        flat_begin_persistent_edit();
        flat_set_meta_raw(hit->bx, hit->by, hit->bz, 7);
        flat_end_persistent_edit();
    } else if (target_id == BLOCK_GRASS) {
        if (!bone_meal_on_grass_at(hit->bx, hit->by, hit->bz)) return 0;
    } else {
        return 0;
    }
    consume_held_stack_one(held, 0);
    pex_sound_play_at("step.grass", (float)hit->bx + 0.5f, (float)hit->by + 0.5f, (float)hit->bz + 0.5f, 1.0f, 1.0f);
    if (!g_mp_connected) g_save_dirty = 1;
    restart_hand_swing();
    return 1;
}

static int try_use_spawn_egg(ItemStack *held, const FlatRayHit *hit, int target_id) {
    if (!held || stack_empty(held) || held->id != ITEM_MONSTER_PLACER || !hit || !hit->hit) return 0;
    int px, py, pz;
    float sy;
    hit_adjacent_cell(hit, &px, &py, &pz);
    sy = (float)py;
    if (hit->face == 1 && (target_id == BLOCK_FENCE || target_id == BLOCK_NETHER_BRICK_FENCE)) sy += 0.5f;
    if (!flat_in_bounds(px, py, pz)) return 0;
    if (!passive_mobs_spawn_from_egg_damage(held->damage, (float)px + 0.5f, sy, (float)pz + 0.5f)) return 0;
    consume_held_stack_one(held, 0);
    if (!g_mp_connected) g_save_dirty = 1;
    restart_hand_swing();
    return 1;
}


static int item_is_record_id(int id) {
    return (id >= ITEM_RECORD13 && id <= ITEM_RECORD_11) || id == ITEM_RECORD_TWOFACE;
}


static const char *record_name_for_id(int id) {
    switch (id) {
        case ITEM_RECORD13: return "13";
        case ITEM_RECORD_CAT: return "cat";
        case ITEM_RECORD_BLOCKS: return "blocks";
        case ITEM_RECORD_CHIRP: return "chirp";
        case ITEM_RECORD_FAR: return "far";
        case ITEM_RECORD_MALL: return "mall";
        case ITEM_RECORD_MELLOHI: return "mellohi";
        case ITEM_RECORD_STAL: return "stal";
        case ITEM_RECORD_STRAD: return "strad";
        case ITEM_RECORD_WARD: return "ward";
        case ITEM_RECORD_11: return "11";
        default: return NULL;
    }
}

static const char *record_tooltip_line_for_id(int id) {
    static char line[96];
    if (id == ITEM_RECORD_TWOFACE) return "wowaka - Two Faced Lovers";
    const char *name = record_name_for_id(id);
    if (!name) return NULL;
    snprintf(line, sizeof(line), "C418 - %s", name);
    return line;
}

static const char *record_sound_key(int id) {
    /* Java 1.2.5 ItemRecord.recordName is passed directly to SoundManager.playStreaming;
       resources are looked up as resources/streaming/<recordName>.ogg. */
    return record_name_for_id(id);
}

static void record_set_playing_message_for_id(int id) {
    const char *line = record_tooltip_line_for_id(id);
    if (!line || !line[0]) return;
    snprintf(g_record_playing_text, sizeof(g_record_playing_text), "Now playing: %s", line);
    g_record_playing_up_for = 60;
    g_record_is_playing = 1;
}

static int spawn_flat_vehicle(int type, float x, float y, float z, float yaw) {
    int slot = -1;
    if (type <= 0) return 0;
    for (int i = 0; i < MAX_VEHICLE_ENTITIES; ++i) if (!g_vehicles[i].active) { slot = i; break; }
    if (slot < 0) return 0;
    FlatVehicle *v = &g_vehicles[slot];
    memset(v, 0, sizeof(*v));
    v->active = 1;
    v->type = type;
    v->x = v->prev_x = x;
    v->y = v->prev_y = y;
    v->z = v->prev_z = z;
    v->yaw = v->prev_yaw = yaw;
    v->age = 0;
    return 1;
}

/* Boat buoyancy uses the fluid level in eighths, unlike the entity
   current scan or the visible surface computed from adjacent cells. */
static int boat_slice_wet(const FlatVehicle *v, float bottom) {
    for (int y=(int)floorf(bottom);y<=(int)floorf(bottom+.12f);++y)
        for (int z=(int)floorf(v->z-.75f);z<=(int)floorf(v->z+.75f);++z)
            for (int x=(int)floorf(v->x-.75f);x<=(int)floorf(v->x+.75f);++x) {
                if (!block_is_water(flat_get_block(x,y,z))) continue;
                int level=flat_get_level(x,y,z);
                if (y+1.f-(level<8 ? level*.125f : 0.f)>=bottom) return 1;
            }
    return 0;
}

static void boat_wake(const FlatVehicle *v, float speed) {
    if (speed<=.15f) return;
    float angle=v->yaw*(float)M_PI/180.f, c=cosf(angle), s=sinf(angle);
    for (int i=0;i<1.f+speed*60.f;++i) {
        float u=pex_rand_float01()*2.f-1.f, side=(rand()&1) ? .7f : -.7f;
        float along=-u*.8f;
        if (rand()&1) { along=1.f; side=u*.7f; }
        add_splash_particle(v->x+c*along+s*side,v->y-.125f,v->z+s*along-c*side,v->mx,v->my,v->mz);
    }
}

static void push_from_boat(FlatVehicle *v,float x,float z,float range,float *mx,float *mz) {
    float dx=x-v->x, dz=z-v->z;
    float inf=fmaxf(fabsf(dx),fabsf(dz));
    if (inf<.01f || inf>=range) return;
    float inv=1.f/sqrtf(inf), force=.05f*inv*fminf(1.f,inv);
    v->mx-=dx*force; v->mz-=dz*force;
    *mx+=dx*force; *mz+=dz*force;
}

/* EntityLiving queries its expanded box after travel and drag. Only
   other boats are pushed by the hull's own update. */
static void push_boats_after_travel(float x,float feet,float z,float width,float height,
                                    float *mx,float *mz,const FlatVehicle *mount) {
    for (int i=0;i<MAX_VEHICLE_ENTITIES;++i) {
        FlatVehicle *v=&g_vehicles[i];
        if (!v->active || v==mount) continue;
        float half=vehicle_half_height(v->type);
        if (feet>=v->y+half || feet+height<=v->y-half) continue;
        if (v->type==FLAT_VEHICLE_BOAT) {
            push_from_boat(v,x,z,.95f+width*.5f,mx,mz);
        } else {
            /* EntityMinecart uses Euclidean distance and gives a living
               neighbour one quarter of the cart's opposite impulse. */
            float dx=x-v->x,dz=z-v->z,range=.49f+.2f+width*.5f;
            if (fabsf(dx)>=range || fabsf(dz)>=range) continue;
            float d2=dx*dx+dz*dz;
            if (d2<.0001f) continue;
            float inv=1.f/sqrtf(d2), force=.05f*inv*fminf(1,inv);
            v->mx-=dx*force; v->mz-=dz*force;
            *mx+=dx*force*.25f; *mz+=dz*force*.25f;
        }
    }
}

static void boat_contacts(FlatVehicle *v) {
    for (int i=0;i<MAX_VEHICLE_ENTITIES;++i) {
        FlatVehicle *other=&g_vehicles[i];
        if (!other->active || other==v || other->type!=FLAT_VEHICLE_BOAT) continue;
        if (fabsf(other->y-v->y)<.6f)
            push_from_boat(v,other->x,other->z,1.7f,&other->mx,&other->mz);
    }
    for (int i=0;i<4;++i) {
        int x=(int)floorf(v->x+((i&1) ? .4f : -.4f)), y=(int)floorf(v->y);
        int z=(int)floorf(v->z+((i&2) ? .4f : -.4f));
        if (flat_get_block(x,y,z)==BLOCK_SNOW_LAYER) flat_set_block(x,y,z,0);
    }
}

/* Base entity contact is distinct from the five buoyancy slices. */
static void boat_environment(FlatVehicle *v) {
    int water=entity_water_box(v->x-.749f,v->y+.101f,v->z-.749f,
        v->x+.749f,v->y-.101f,v->z+.749f,&v->mx,&v->my,&v->mz);
    if (water && !v->in_water && v->age>1) {
        float volume=fminf(1.f,.2f*sqrtf(v->my*v->my+.2f*(v->mx*v->mx+v->mz*v->mz)));
        pex_sound_play_at("random.splash",v->x,v->y,v->z,volume,1.f+(pex_rand_float01()-pex_rand_float01())*.4f);
        spawn_water_entry_particles(v->x,v->y-.3f,v->z,v->mx,v->my,v->mz,1.5f);
    }
    v->in_water=water;
    if (water || (v->fire_ticks>0 && fire_rain_at((int)floorf(v->x),(int)floorf(v->y),(int)floorf(v->z))))
        v->fire_ticks=0;
    if (v->fire_ticks>0) {
        if (v->fire_ticks%20==0) damage_vehicle(v,1);
        --v->fire_ticks;
    }
    int heat=0;
    for (int x=(int)floorf(v->x-.749f);x<=(int)floorf(v->x+.749f);++x)
    for (int y=(int)floorf(v->y-.299f);y<=(int)floorf(v->y+.299f);++y)
    for (int z=(int)floorf(v->z-.749f);z<=(int)floorf(v->z+.749f);++z) {
        int id=flat_get_block(x,y,z);
        if (block_is_lava(id)) heat=4;
        else if (id==BLOCK_FIRE && !heat) heat=1;
    }
    if (heat) {
        damage_vehicle(v,heat);
        if (!water) v->fire_ticks=heat==4 ? 300 : 160;
    }
}

static void move_boat(FlatVehicle *v) {
    boat_environment(v);
    if (!v->active) return;
    float speed=hypotf(v->mx,v->mz);
    boat_wake(v,speed);
    int wet = 0;
    for (int i=0;i<5;++i) {
        float bottom = v->y-.425f+.12f*i;
        wet+=boat_slice_wet(v,bottom);
    }
    if (wet<5) v->my += .04f*(.4f*wet-1.f);
    else {
        if (v->my<0) v->my*=.5f;
        v->my+=.007f;
    }
    if (v==g_ridden_boat) {
        v->mx+=.2f*g_player_motion_x;
        v->mz+=.2f*g_player_motion_z;
    }
    v->mx=fmaxf(-.4f,fminf(v->mx,.4f));
    v->mz=fmaxf(-.4f,fminf(v->mz,.4f));
    if (v->on_ground) { v->mx*=.5f; v->my*=.5f; v->mz*=.5f; }
    float old_x=v->x, old_z=v->z;
    int wall=move_centered_body(v,&v->x,&v->y,&v->z,&v->mx,&v->my,&v->mz,.75f,.30f,&v->on_ground);
    if (wall && speed>.2f) { damage_vehicle(v,5); return; }
    /* Subtracting rounded world coordinates makes yaw jitter far
       from spawn. Only a clipped axis needs the actual partial step. */
    float dx=wall ? old_x-v->x : -v->mx;
    float dz=wall ? old_z-v->z : -v->mz;
    v->mx*=.99f; v->my*=.95f; v->mz*=.99f;
    if (dx*dx+dz*dz>.001f) {
        float turn=atan2f(dz,dx)*57.2957795f-v->yaw;
        while (turn>=180.f) turn-=360.f;
        while (turn< -180.f) turn+=360.f;
        v->yaw+=fmaxf(-20.f,fminf(20.f,turn));
    }
    v->yaw=fmodf(v->yaw,360.f);
    boat_contacts(v);
    if (dx || dz || v->y!=v->prev_y) g_save_dirty=1;
}

static void move_cart(FlatVehicle *v) {
    int x=(int)floorf(v->x), y=(int)floorf(v->y), z=(int)floorf(v->z);
    if (block_is_rail_id(flat_get_block(x,y-1,z))) --y;
    int rail=flat_get_block(x,y,z);
    if (!block_is_rail_id(rail)) {
        v->my-=.04f;
        v->mx=fmaxf(-.4f,fminf(v->mx,.4f));
        v->mz=fmaxf(-.4f,fminf(v->mz,.4f));
        if (v->on_ground) { v->mx*=.5f; v->my*=.5f; v->mz*=.5f; }
        move_centered_body(v,&v->x,&v->y,&v->z,&v->mx,&v->my,&v->mz,.49f,.35f,&v->on_ground);
        if (!v->on_ground) { v->mx*=.95f; v->my*=.95f; v->mz*=.95f; }
        return;
    }
    /* Project onto the segment joining the two connected rail edges. */
    static const int ends[10][4]={{0,-1,0,1},{-1,0,1,0},{-1,0,1,0},{-1,0,1,0},
        {0,-1,0,1},{0,-1,0,1},{0,1,1,0},{0,1,-1,0},{0,-1,-1,0},{0,-1,1,0}};
    int meta=flat_get_meta(x,y,z), shape=rail==BLOCK_RAILS ? meta&15 : meta&7;
    if (shape>9) shape=0;
    const int *e=ends[shape];
    float ax=x+.5f+.5f*e[0], az=z+.5f+.5f*e[1];
    float dx=.5f*(e[2]-e[0]), dz=.5f*(e[3]-e[1]);
    float len=sqrtf(dx*dx+dz*dz);
    dx/=len; dz/=len;
    float along=(v->x-ax)*dx+(v->z-az)*dz;
    v->x=ax+along*dx; v->z=az+along*dz;
    int slope=(shape==2 || shape==5) - (shape==3 || shape==4);
    float speed=hypotf(v->mx,v->mz);
    if (v->mx*dx+v->mz*dz<0) speed=-speed;
    speed-=slope*.0078125f;
    if (rail==BLOCK_POWERED_RAIL && !(meta&8)) speed=fabsf(speed)<.03f ? 0 : speed*.5f;
    int occupied=v==g_ridden_boat;
    float step=fmaxf(-.4f,fminf(.4f,occupied ? speed*.75f : speed));
    v->y=y+.5f+(slope ? 1.f : 0.f);
    v->mx=step*dx; v->my=0; v->mz=step*dz;
    int wall=move_centered_body(v,&v->x,&v->y,&v->z,&v->mx,&v->my,&v->mz,.49f,.35f,&v->on_ground);
    if (slope) v->y=y+.5f+(slope>0 ? along+step : 1.f-along-step);
    speed=wall ? 0 : speed*(occupied ? .997f : .96f);
    if (rail==BLOCK_POWERED_RAIL && (meta&8)) {
        if (fabsf(speed)>.01f) speed+=copysignf(.06f,speed);
        else if (shape<=1) {
            if (block_opaque_cube_125(flat_get_block(x+e[0],y,z+e[1]))) speed=.02f;
            else if (block_opaque_cube_125(flat_get_block(x+e[2],y,z+e[3]))) speed=-.02f;
        }
    }
    v->mx=speed*dx; v->mz=speed*dz;
    if (fabsf(step)>.001f) v->yaw=atan2f(-step*dz,-step*dx)*180.f/(float)M_PI;
}

static void update_vehicles(void) {
    if (g_ridden_boat && (g_player_dead || g_mp_connected || !g_ridden_boat->active))
        g_ridden_boat=NULL;
    for (int i = 0; i < MAX_VEHICLE_ENTITIES; ++i) {
        FlatVehicle *v = &g_vehicles[i];
        if (!v->active) continue;
        v->prev_x = v->x; v->prev_y = v->y; v->prev_z = v->z; v->prev_yaw = v->yaw;
        v->age++;
        if (v->hit_ticks>0) --v->hit_ticks;
        if (v->damage_taken>0) --v->damage_taken;
        if (v->type == FLAT_VEHICLE_BOAT) move_boat(v);
        else move_cart(v);
        if (v->y < -64.f) {
            if (v==g_ridden_boat) g_ridden_boat=NULL;
            v->active=0;
        }
    }
}

static JukeboxTile *jukebox_find_tile(int x, int y, int z, int create) {
    int free_i = -1;
    for (int i = 0; i < MAX_JUKEBOX_TILES; ++i) {
        JukeboxTile *jt = &g_jukebox_tiles[i];
        if (jt->active && jt->x == x && jt->y == y && jt->z == z) return jt;
        if (!jt->active && free_i < 0) free_i = i;
    }
    if (!create || free_i < 0) return NULL;
    JukeboxTile *jt = &g_jukebox_tiles[free_i];
    memset(jt, 0, sizeof(*jt));
    jt->active = 1;
    jt->x = x; jt->y = y; jt->z = z;
    return jt;
}

static int jukebox_record_at(int x, int y, int z) {
    JukeboxTile *jt = jukebox_find_tile(x, y, z, 0);
    return jt ? jt->record_item : 0;
}

static int jukebox_insert_record(int x, int y, int z, int record_item) {
    if (!item_is_record_id(record_item)) return 0;
    if (flat_get_block(x, y, z) != BLOCK_JUKEBOX) return 0;
    if (flat_get_meta(x, y, z) != 0 || jukebox_record_at(x, y, z) != 0) return 0;
    JukeboxTile *jt = jukebox_find_tile(x, y, z, 1);
    if (!jt) return 0;
    jt->record_item = record_item;
    flat_set_meta_raw(x, y, z, 1); /* Java BlockJukeBox stores 1 in block metadata; record id is in its tile entity. */
    const float sx = (float)x + 0.5f, sy = (float)y + 0.5f, sz = (float)z + 0.5f;
    record_set_playing_message_for_id(record_item);
    if (record_item == ITEM_RECORD_TWOFACE) {
        pex_sound_play_twoface_record_at(sx, sy, sz, 1.0f);
    } else {
        const char *snd = record_sound_key(record_item);
        if (snd) pex_sound_play_record_key_at(snd, sx, sy, sz, 1.0f);
    }
    g_save_dirty = 1;
    return 1;
}

static int jukebox_eject_record(int x, int y, int z) {
    if (flat_get_block(x, y, z) != BLOCK_JUKEBOX) return 0;
    JukeboxTile *jt = jukebox_find_tile(x, y, z, 0);
    int rec = jt ? jt->record_item : 0;
    if (!item_is_record_id(rec)) return 0;
    pex_sound_stop_record();
    float r = 0.7f;
    float ox = ((float)rand() / (float)RAND_MAX) * r + (1.0f - r) * 0.5f;
    float oy = ((float)rand() / (float)RAND_MAX) * r + (1.0f - r) * 0.2f + 0.6f;
    float oz = ((float)rand() / (float)RAND_MAX) * r + (1.0f - r) * 0.5f;
    spawn_item_stack((float)x + ox, (float)y + oy, (float)z + oz, make_stack(rec, 1, 0), 1);
    if (jt) memset(jt, 0, sizeof(*jt));
    flat_set_meta_raw(x, y, z, 0);
    g_save_dirty = 1;
    return 1;
}

static int flat_raycast_boat_target(FlatRayHit *out) {
    FlatRayHit hit = player_block_ray(g_mp_connected && !player_is_creative() ? 4.f : 5.f, 1);
    if (out) *out = hit;
    return hit.hit;
}

static int try_use_boat_item(ItemStack *held) {
    if (!held || stack_empty(held) || held->id != ITEM_BOAT) return 0;
    FlatRayHit hit;
    if (!flat_raycast_boat_target(&hit)) return 0;
    /* ItemBoat checks the eye against expanded entity bounds. An entity
       farther down the ray does not by itself cancel the placement. */
    float t;
    if (!g_mp_connected && ((passive_mob_raycast(5.f,&t) && t==0.f) ||
        local_nonliving_pick(5.f,0,NULL)==0.f)) return 0;
    int by = hit.by;
    if (flat_get_block(hit.bx, hit.by, hit.bz) == BLOCK_SNOW_LAYER) by--;
    if (!spawn_flat_vehicle(FLAT_VEHICLE_BOAT, (float)hit.bx + 0.5f, (float)by + 1.3f, (float)hit.bz + 0.5f, 0.f)) return 0;
    consume_held_stack_one(held, 0);
    if (!g_mp_connected) g_save_dirty = 1;
    return 1;
}

static int minecart_vehicle_type_for_item(int id) {
    if (id == ITEM_MINECART_EMPTY || id == ITEM_MINECART) return FLAT_VEHICLE_MINECART_RIDEABLE;
    if (id == ITEM_MINECART_CRATE) return FLAT_VEHICLE_MINECART_CHEST;
    if (id == ITEM_MINECART_POWERED) return FLAT_VEHICLE_MINECART_FURNACE;
    return 0;
}

static int try_use_minecart_item(ItemStack *held, const FlatRayHit *hit, int target_id) {
    int vt = held ? minecart_vehicle_type_for_item(held->id) : 0;
    if (!vt || !hit || !hit->hit || !block_is_rail_id(target_id)) return 0;
    if (!spawn_flat_vehicle(vt, (float)hit->bx + 0.5f, (float)hit->by + 0.5f, (float)hit->bz + 0.5f, g_player_yaw)) return 0;
    consume_held_stack_one(held, 0);
    if (!g_mp_connected) g_save_dirty = 1;
    restart_hand_swing();
    return 1;
}

static int try_use_record_item(ItemStack *held, const FlatRayHit *hit, int target_id) {
    if (!held || stack_empty(held) || !item_is_record_id(held->id) || !hit || !hit->hit) return 0;
    if (target_id != BLOCK_JUKEBOX) return 0;
    if (!jukebox_insert_record(hit->bx, hit->by, hit->bz, held->id)) return 0;
    consume_held_stack_one(held, 0);
    restart_hand_swing();
    return 1;
}

static int try_use_nonblock_item(ItemStack *held, const FlatRayHit *hit, int target_id) {
    if (!held || stack_empty(held) || !hit || !hit->hit) return 0;
    if (dear_memories_use_book(held)) return 1;

    int id = held->id;
    int px, py, pz;
    hit_adjacent_cell(hit, &px, &py, &pz);

    if (id == ITEM_BOW && try_start_bow_item_use(held)) return 1;
    if (id == ITEM_POTION && try_use_potion_item(held)) return 1;
    if (id == ITEM_EXP_BOTTLE && try_use_xp_bottle_item(held)) return 1;
    if (id == ITEM_MAP && try_use_map_item(held)) return 1;
    if (id == ITEM_BOAT && try_use_boat_item(held)) return 1;
    if (minecart_vehicle_type_for_item(id) && try_use_minecart_item(held, hit, target_id)) return 1;
    if (item_is_record_id(id) && try_use_record_item(held, hit, target_id)) return 1;
    if (id == ITEM_MONSTER_PLACER && try_use_spawn_egg(held, hit, target_id)) return 1;
    if (id == ITEM_EYE_OF_ENDER) {
        if (target_id == BLOCK_END_PORTAL_FRAME) {
            int meta = flat_get_meta(hit->bx, hit->by, hit->bz);
            if (!(meta & 0x4)) {
                if (!g_mp_connected) flat_begin_persistent_edit();
                flat_set_meta_raw(hit->bx, hit->by, hit->bz, meta | 0x4);
                if (!g_mp_connected) flat_end_persistent_edit();
                g_save_dirty = 1;
                pex_sound_play_at("mob.endermen.portal", (float)hit->bx + 0.5f, (float)hit->by + 0.5f, (float)hit->bz + 0.5f, 1.0f, 1.0f);
                consume_held_stack_one(held, 0);
                if (!g_mp_connected) check_end_portal_complete(hit->bx, hit->by, hit->bz);
                restart_hand_swing();
                return 1;
            }
        }
    }

    if (id == ITEM_DYE_POWDER && try_use_dye_item(held, hit, target_id)) return 1;

    if (held_is_hoe_item(id)) {
        if (hit->face == 0) return 0;
        if ((target_id == BLOCK_GRASS || target_id == BLOCK_DIRT) && flat_get_block(hit->bx, hit->by + 1, hit->bz) == 0) {
            if (!g_mp_connected) flat_begin_persistent_edit();
            flat_set_block(hit->bx, hit->by, hit->bz, BLOCK_FARMLAND);
            if (!g_mp_connected) flat_end_persistent_edit();
            if (g_mp_connected) pex_net_send_block_action(PEX_BLOCK_PLACE, hit->bx, hit->by, hit->bz, hit->face, BLOCK_FARMLAND);
            else { damage_held_item(held, 1); g_save_dirty = 1; }
            pex_sound_play_at("step.gravel", (float)hit->bx + 0.5f, (float)hit->by + 0.5f, (float)hit->bz + 0.5f, 1.0f, 0.8f);
            restart_hand_swing();
            return 1;
        }
        return 0;
    }

    if (id == ITEM_FLINT_AND_IRON || id == ITEM_FIREBALL_CHARGE) {
        if (target_id == BLOCK_TNT && id == ITEM_FLINT_AND_IRON) {
            if (g_mp_connected) pex_net_send_block_interact(hit->bx,hit->by,hit->bz,hit->face);
            else {
                flat_begin_persistent_edit();
                int primed = prime_tnt(hit->bx,hit->by,hit->bz,0);
                flat_end_persistent_edit();
                if (!primed) return 0;
            }
        } else {
            /* Java charges the use even if the adjacent space was occupied.
               Only an air target plays the ignition sound. */
            if (flat_in_bounds(px,py,pz) && !flat_get_block(px,py,pz)) {
                pex_sound_play_at("fire.ignite",px+.5f,py+.5f,pz+.5f,1.f,.8f+.4f*pex_rand_float01());
                if (!g_mp_connected) flat_begin_persistent_edit();
                flat_set_block(px,py,pz,BLOCK_FIRE);
                if (!g_mp_connected) {
                    block_on_placed(px,py,pz,BLOCK_FIRE);
                    flat_end_persistent_edit();
                }
            }
            if (g_mp_connected) pex_net_send_block_action(PEX_BLOCK_PLACE,px,py,pz,hit->face,BLOCK_FIRE);
            else {
                if (id == ITEM_FIREBALL_CHARGE) consume_held_stack_one(held,0);
                else damage_held_item(held,1);
                g_save_dirty = 1;
            }
        }
        restart_hand_swing();
        return 1;
    }

    if (id == ITEM_BUCKET_EMPTY) {
        int sx, sy, sz;
        if (flat_raycast_liquid_source(&sx, &sy, &sz)) {
            int is_water = block_is_water(flat_get_block(sx, sy, sz));
            flat_begin_persistent_edit();
            flat_set_block(sx, sy, sz, 0);
            flat_end_persistent_edit();
            pex_sound_play_at(is_water ? "random.splash" : "random.fizz", (float)sx + 0.5f, (float)sy + 0.5f, (float)sz + 0.5f, 1.0f, 1.0f);
            consume_held_stack_one(held, is_water ? ITEM_BUCKET_WATER : ITEM_BUCKET_LAVA);
            if (g_mp_connected) {
                pex_net_send_block_action(PEX_BLOCK_BUCKET_PICKUP, sx, sy, sz, 0, is_water ? BLOCK_WATER : BLOCK_LAVA);
                pex_net_send_player_action(PEX_ACTION_SWING, sx, sy, sz, 0, is_water ? BLOCK_WATER : BLOCK_LAVA);
            } else {
                g_save_dirty = 1;
            }
            restart_hand_swing();
            return 1;
        }
        return 0;
    }

    if (id == ITEM_BUCKET_WATER || id == ITEM_BUCKET_LAVA) {
        if (!flat_in_bounds(px, py, pz)) return 0;
        int existing = flat_get_block(px, py, pz);
        if (existing == 0 || !flat_block_is_solid(existing) || block_is_liquid(existing)) {
            int fluid = id == ITEM_BUCKET_WATER ? BLOCK_WATER : BLOCK_LAVA;
            flat_begin_persistent_edit();
            flat_place_fluid_source(px, py, pz, fluid);
            flat_end_persistent_edit();
            pex_sound_play_at(fluid == BLOCK_WATER ? "random.splash" : "random.fizz", (float)px + 0.5f, (float)py + 0.5f, (float)pz + 0.5f, 1.0f, 1.0f);
            consume_held_stack_one(held, ITEM_BUCKET_EMPTY);
            if (g_mp_connected) {
                pex_net_send_block_action(PEX_BLOCK_BUCKET_PLACE, px, py, pz, hit->face, fluid);
                pex_net_send_player_action(PEX_ACTION_PLACE, px, py, pz, hit->face, fluid);
            } else {
                g_save_dirty = 1;
            }
            restart_hand_swing();
            return 1;
        }
        return 0;
    }

    return 0;
}

static int use_simple_block(int id, int x, int y, int z, int face, ItemStack *held) {
    int meta = flat_get_meta(x,y,z);
    int hinge = id == BLOCK_FENCE_GATE || id == BLOCK_TRAPDOOR;
    int repeater = id == BLOCK_REDSTONE_REPEATER_OFF || id == BLOCK_REDSTONE_REPEATER_ON;
    if (!hinge && !repeater && id != BLOCK_CAKE && id != BLOCK_CAULDRON) return 0;
    if (id == BLOCK_CAKE && !player_can_eat(0)) return 0;
    if (id == BLOCK_CAULDRON && (stack_empty(held) ||
        !((held->id == ITEM_BUCKET_WATER && meta < 3) || (held->id == ITEM_GLASS_BOTTLE && meta > 0)))) return 0;
    if (g_mp_connected) {
        pex_net_send_block_interact(x,y,z,face);
        return 1;
    }
    flat_begin_persistent_edit();
    if (id == BLOCK_CAKE) {
        player_food_add_stats(2, 0.1f);
        if (meta >= 5) flat_set_block(x,y,z,0);
        else flat_set_meta_raw(x,y,z,meta+1);
    } else if (id == BLOCK_CAULDRON) {
        int fill = held->id == ITEM_BUCKET_WATER;
        flat_set_meta_raw(x,y,z,fill ? 3 : meta-1);
        consume_held_stack_one(held, fill ? ITEM_BUCKET_EMPTY : ITEM_POTION);
    } else if (repeater) {
        flat_set_meta_raw(x,y,z,(meta + 4) & 15);
    } else {
        if (id == BLOCK_FENCE_GATE && !(meta & 4)) {
            int dir = (int)floorf(g_player_yaw / 90.0f + 0.5f) & 3;
            if ((dir ^ 2) == meta) meta = dir;
        }
        flat_set_meta_raw(x,y,z,meta ^ 4);
        pex_sound_play_at((meta & 4) ? "random.door_close" : "random.door_open",
                          x+0.5f, y+0.5f, z+0.5f, 1.0f, 0.9f+0.1f*pex_rand_float01());
    }
    flat_end_persistent_edit();
    restart_hand_swing();
    return 1;
}

static int try_throw_item(ItemStack *held, int clicked_block) {
    if (stack_empty(held)) return 0;
    int id = held->id, type;
    if (id == ITEM_SNOWBALL) type = FLAT_PROJECTILE_SNOWBALL;
    else if (id == ITEM_EGG) type = FLAT_PROJECTILE_EGG;
    else if (id == ITEM_EYE_OF_ENDER) type = FLAT_PROJECTILE_EYE;
    else if (id == ITEM_ENDER_PEARL) type = FLAT_PROJECTILE_PEARL;
    else return 0;
    if (g_mp_connected) {
        if (clicked_block) pex_net_send_use_item_air();
        return 1;
    }
    if (id == ITEM_ENDER_PEARL && (player_is_creative() || g_ridden_boat || g_player_riding_passive_mob >= 0)) return 0;
    if (type==FLAT_PROJECTILE_EYE ? !launch_eye() : !pex_spawn_projectile_with_speed(type,0,1.5f,0,0)) return 0;
    pex_sound_play("random.bow",0.5f,0.4f / (pex_rand_float01()*0.4f+0.8f));
    consume_held_stack_one(held,0);
    pex_stats_add_used(id,1);
    return 1;
}

static int fill_water_bottle(ItemStack *held) {
    int x,y,z;
    if (stack_empty(held) || held->id != ITEM_GLASS_BOTTLE ||
        !flat_raycast_liquid_source(&x,&y,&z) || !block_is_water(flat_get_block(x,y,z))) return 0;
    if (g_mp_connected) pex_net_send_use_item_air();
    else {
        consume_held_stack_one(held, ITEM_POTION);
        g_save_dirty = 1;
    }
    return 1;
}

static int placement_replaces_target(int id) {
    return id == BLOCK_SNOW_LAYER || id == BLOCK_TALL_GRASS || id == BLOCK_DEAD_BUSH || id == BLOCK_VINE;
}

/* Check the proposed state without mutating the world or starting updates. */
static int placement_obstructed(int id, int meta, int x, int y, int z) {
    FlatAABB region = {x,y,z,x+1,y+1.5f,z+1}, boxes[6];
    int count = 0;
    flat_block_add_collision_boxes(id,x,y,z,meta,&region,boxes,&count,6);
    if (!count) return 0;
    FlatAABB player = {g_player_x-.3f,g_player_y-1.619f,g_player_z-.3f,
                       g_player_x+.3f,g_player_y+.179f,g_player_z+.3f};
    for (int i=0; i<count; ++i) if (flat_aabb_intersects_aabb(&player,&boxes[i])) return 1;
    for (int j=0;j<MAX_VEHICLE_ENTITIES;++j) {
        const FlatVehicle *v=&g_vehicles[j];
        if (!v->active) continue;
        float w=v->type==FLAT_VEHICLE_BOAT ? .75f : .49f, h=vehicle_half_height(v->type);
        FlatAABB body={v->x-w,v->y-h,v->z-w,v->x+w,v->y+h,v->z+w};
        for (int i=0;i<count;++i) if (flat_aabb_intersects_aabb(&body,&boxes[i])) return 1;
    }
    for (int j=0; j<MAX_PASSIVE_MOBS; ++j) {
        const PassiveMob *m = &g_passive_mobs[j];
        if (!m->active || m->death_time > 0) continue;
        float r = m->width * .5f;
        FlatAABB mob = {m->x-r,m->y,m->z-r,m->x+r,m->y+m->height,m->z+r};
        for (int i=0; i<count; ++i) if (flat_aabb_intersects_aabb(&mob,&boxes[i])) return 1;
    }
    return 0;
}

static int placement_metadata(int id, int damage, int face, int x, int y, int z, int dir) {
    if (placement_stairs(id)) return stair_direction_from_yaw() | (face == 0 ? 4 : 0);
    switch (id) {
        case BLOCK_SLAB: return (damage & 7) | (face == 0 ? 8 : 0);
        case BLOCK_DOUBLE_SLAB: return damage & 7;
        case BLOCK_LEAVES: return (damage & 3) | 4;
        case BLOCK_WOOL: case BLOCK_STONE_BRICK: case BLOCK_SANDSTONE: case BLOCK_PLANKS:
        case BLOCK_LOG: case BLOCK_SAPLING: case BLOCK_TALL_GRASS: return damage & 15;
        case BLOCK_PISTON: case BLOCK_STICKY_PISTON:
            if (fabsf(g_player_x-x) < 2 && fabsf(g_player_z-z) < 2) {
                float eye = g_player_y + .2f;
                if (eye-y > 2) return 1;
                if (y > eye) return 0;
            }
            return furnace_facing_from_yaw();
        case BLOCK_DISPENSER: return furnace_facing_from_yaw();
        case BLOCK_END_PORTAL_FRAME: case BLOCK_PUMPKIN: case BLOCK_JACK_O_LANTERN:
        case BLOCK_REDSTONE_REPEATER_OFF: return dir ^ 2;
        case BLOCK_BED: case BLOCK_FENCE_GATE: return dir;
        case BLOCK_TRAPDOOR: return face - 2;
        case BLOCK_WALL_SIGN: return face;
        case BLOCK_SIGN_POST: return (int)floorf((g_player_yaw+180.f)/22.5f+.5f) & 15;
        case BLOCK_STONE_BUTTON: return side_meta_from_placement_face(face);
        case BLOCK_LEVER: return lever_meta_from_placement_face(face);
        case BLOCK_VINE: {
            static const int sides[] = {0,0,1,4,8,2};
            return sides[face];
        }
        default: return 0;
    }
}

static int placement_supported(int id, int x, int y, int z, int below, int face) {
    switch (id) {
        case BLOCK_SAPLING: case BLOCK_TALL_GRASS: case BLOCK_RED_ROSE: case BLOCK_YELLOW_FLOWER:
            return below == BLOCK_GRASS || below == BLOCK_DIRT || below == BLOCK_FARMLAND;
        case BLOCK_DEAD_BUSH: return below == BLOCK_SAND;
        case BLOCK_RED_MUSHROOM: case BLOCK_BROWN_MUSHROOM:
            return below == BLOCK_MYCELIUM || (block_is_normal_cube_125(below) && flat_combined_light(x,y,z) < 13);
        case BLOCK_LILY_PAD: return block_is_water(below) && !flat_get_level(x,y-1,z);
        case BLOCK_SNOW_LAYER: return flat_snow_layer_can_stay_at(x,y,z);
        case BLOCK_PUMPKIN: case BLOCK_JACK_O_LANTERN: case BLOCK_REDSTONE_WIRE:
            return block_is_normal_cube_125(below);
        case BLOCK_STONE_PRESSURE_PLATE: case BLOCK_WOOD_PRESSURE_PLATE:
            return block_is_normal_cube_125(below) || below == BLOCK_FENCE;
        case BLOCK_VINE:
            if (face==1) return vine_supports_attachment(flat_get_block(x,y+1,z));
            return face>=2 && face<=5 && vine_supports_attachment(
                flat_get_block(x+(face==4)-(face==5),y,z+(face==2)-(face==3)));
        default: return 1;
    }
}

static void place_held_block(ItemStack *held, FlatRayHit hit, int target_id) {
    if (hit.face < 0 || hit.face > 5 || stack_empty(held)) return;
    int px = hit.bx, py = hit.by, pz = hit.bz;
    int merge = 0;
    if (held->id == BLOCK_SLAB && target_id == BLOCK_SLAB) {
        int state = flat_get_meta(px,py,pz);
        merge = (state & 7) == held->damage && hit.face == ((state & 8) ? 0 : 1);
    }
    int door = held->id == ITEM_DOOR_WOOD || held->id == ITEM_DOOR_IRON;
    if ((door || held->id == ITEM_BED) && hit.face != 1) return;
    if (held->id == ITEM_SIGN && (hit.face == 0 || !placement_solid_material(target_id))) return;
    if (held->id == ITEM_BED || door || held->id == ITEM_SIGN || !placement_replaces_target(target_id)) {
        if (!merge) hit_adjacent_cell(&hit,&px,&py,&pz);
    } else if (target_id == BLOCK_SNOW_LAYER) hit.face = 1;

    if (py > FLAT_WORLD_Y_MAX) {
        hud_add_chat("Height limit for building reached.");
        return;
    }
    if (py < FLAT_WORLD_Y_MIN ||
        px < g_flat_world_origin_x || px >= g_flat_world_origin_x + FLAT_WORLD_SIZE ||
        pz < g_flat_world_origin_z || pz >= g_flat_world_origin_z + FLAT_WORLD_SIZE) return;

    if (door) {
        int door_item_id = held->id;
        if (!place_door_from_item(door_item_id, px, py, pz)) return;
        redstone_update_near(px, py, pz);
        if (g_mp_connected) {
            pex_net_send_player_action(PEX_ACTION_PLACE, px, py, pz, hit.face, held->id);
            pex_net_send_block_action(PEX_BLOCK_PLACE, px, py, pz, hit.face, held->id);
        }
        if (!player_is_creative() && --held->count <= 0) stack_clear(held);
        if (!g_mp_connected) g_save_dirty = 1;
        {
            PexBlockStepSound125 sound = pex_block_step_sound_125(door_item_id == ITEM_DOOR_IRON ? BLOCK_IRON_DOOR : BLOCK_WOOD_DOOR);
            pex_sound_play_at(sound.place_key, (float)px + 0.5f, (float)py + 0.5f, (float)pz + 0.5f,
                              (sound.volume + 1.0f) * 0.5f, sound.pitch * 0.8f);
        }
        pex_stats_add_used(door_item_id, 1);
        restart_hand_swing();
        return;
    }

    int placed_item_id = held->id;
    int placed_item_damage = held->damage;
    int place_id = held->id;
    if (place_id == ITEM_BED) place_id = BLOCK_BED;
    if (place_id == ITEM_REED) place_id = BLOCK_REEDS;
    if (place_id == ITEM_REDSTONE) place_id = BLOCK_REDSTONE_WIRE;
    if (place_id == ITEM_SEEDS) place_id = BLOCK_CROPS;
    if (place_id == ITEM_PUMPKIN_SEEDS) place_id = BLOCK_PUMPKIN_STEM;
    if (place_id == ITEM_MELON_SEEDS) place_id = BLOCK_MELON_STEM;
    if (place_id == ITEM_NETHER_WART) place_id = BLOCK_NETHER_WART;
    if (place_id == ITEM_CAKE) place_id = BLOCK_CAKE;
    if (place_id == ITEM_REDSTONE_REPEATER) place_id = BLOCK_REDSTONE_REPEATER_OFF;
    if (place_id == ITEM_BREWING_STAND) place_id = BLOCK_BREWING_STAND;
    if (place_id == ITEM_CAULDRON) place_id = BLOCK_CAULDRON;
    if (place_id == ITEM_SIGN) place_id = (hit.face == 1) ? BLOCK_SIGN_POST : BLOCK_WALL_SIGN;

    if (py == 255 && placement_solid_material(place_id)) return;
    int place_existing = flat_get_block(px, py, pz);
    if (place_id == BLOCK_SLAB && place_existing == BLOCK_SLAB &&
        (flat_get_meta(px,py,pz) & 7) == placed_item_damage) place_id = BLOCK_DOUBLE_SLAB;
    else if (place_existing && !block_is_liquid(place_existing) && place_existing != BLOCK_FIRE &&
             !placement_replaces_target(place_existing)) return;
    int dir = (int)floorf(g_player_yaw / 90.0f + 0.5f) & 3;
    int meta = placement_metadata(place_id,placed_item_damage,hit.face,px,py,pz,dir);
    if (placement_obstructed(place_id,meta,px,py,pz)) return;
    if (place_id == BLOCK_BED) {
        int hx = px + bed_dx[dir], hz = pz + bed_dz[dir];
        if (place_existing || !flat_in_bounds(hx,py,hz) || flat_get_block(hx,py,hz) ||
            !block_is_normal_cube_125(flat_get_block(px,py-1,pz)) ||
            !block_is_normal_cube_125(flat_get_block(hx,py-1,hz)) ||
            placement_obstructed(BLOCK_BED,dir|8,hx,py,hz)) return;
    }
    if (block_is_rail_id(place_id) && !block_is_normal_cube_125(flat_get_block(px, py - 1, pz))) return;
    if (place_id == BLOCK_CHEST && !chest_can_place_at(px, py, pz)) return;
    int ladder_face = 0;
    if (place_id == BLOCK_LADDER && !(ladder_face = ladder_orientation(px,py,pz,hit.face))) return;
    if (place_id == BLOCK_WALL_SIGN && !ladder_can_attach_to_face(hit.face)) return;
    if (block_is_torch_id(place_id) && !torch_can_place_at(px, py, pz)) return;
    if (place_id == BLOCK_STONE_BUTTON && !block_supports_attached_side(px,py,pz,meta)) return;
    if (place_id == BLOCK_LEVER && !lever_can_stay_with_meta(px,py,pz,meta)) return;

    if (place_id == BLOCK_CACTUS && !cactus_can_stay_at(px, py, pz)) return;
    if (place_id == BLOCK_REEDS && !reeds_can_stay_at(px, py, pz)) return;
    int below = flat_get_block(px, py - 1, pz);
    if (!placement_supported(place_id,px,py,pz,below,hit.face)) return;
    if ((place_id == BLOCK_CROPS || place_id == BLOCK_PUMPKIN_STEM || place_id == BLOCK_MELON_STEM) &&
        (hit.face != 1 || below != BLOCK_FARMLAND || place_existing)) return;
    if (place_id == BLOCK_NETHER_WART && (hit.face != 1 || below != BLOCK_SOUL_SAND || place_existing)) return;
    if ((place_id == BLOCK_CAKE || place_id == BLOCK_FENCE_GATE) && !placement_solid_material(below)) return;
    if (place_id == BLOCK_REDSTONE_REPEATER_OFF && !block_is_normal_cube_125(below)) return;
    if (place_id == BLOCK_FIRE && !fire_supported_125(px,py,pz)) return;
    if (place_id == BLOCK_TRAPDOOR && !ladder_supported(px,py,pz,hit.face)) return;

    if (!g_mp_connected) flat_begin_persistent_edit();
    flat_set_block(px, py, pz, place_id);
    if (place_id == BLOCK_MOB_SPAWNER) passive_mob_spawner_note_tile_125(px, py, pz);
    if (place_id == BLOCK_CHEST) chest_on_block_placed(px, py, pz);
    if (place_id == BLOCK_FURNACE || place_id == BLOCK_FURNACE_LIT) {
        furnace_on_block_placed(px, py, pz);
        flat_set_meta_raw(px, py, pz, furnace_facing_from_yaw());
    }
    if (place_id == BLOCK_LADDER) meta = ladder_face;
    if (block_is_torch_id(place_id)) meta = torch_meta_from_placement_face(px,py,pz,hit.face);
    if (!block_is_rail_id(place_id) && place_id != BLOCK_CHEST && place_id != BLOCK_FURNACE &&
        place_id != BLOCK_FURNACE_LIT) flat_set_meta_raw(px,py,pz,meta);
    if (place_id == BLOCK_FIRE && !g_mp_connected) block_on_placed(px,py,pz,place_id);
    if (place_id == BLOCK_BED) {
        int hx = px + bed_dx[dir], hz = pz + bed_dz[dir];
        flat_set_block(hx,py,hz,BLOCK_BED);
        flat_set_meta_raw(hx,py,hz,dir | 8);
    }
    if (!g_mp_connected) flat_end_persistent_edit();
    /* Placing a repeater onto a live input schedules its initial tick
       before the normal delay checks from neighbor notifications. */
    if (!g_mp_connected && place_id==BLOCK_REDSTONE_REPEATER_OFF && repeater_input(px,py,pz,meta))
        circuit_schedule(px,py,pz,place_id,1);
    /* Ordinary blocks can carry power or block a wire climbing a step. */
    redstone_update_near(px,py,pz);
    if (g_mp_connected) {
        pex_net_send_player_action(PEX_ACTION_PLACE, px, py, pz, hit.face, place_id);
        pex_net_send_block_action(PEX_BLOCK_PLACE, px, py, pz, hit.face, place_id);
    }
    if (!player_is_creative() && --held->count <= 0) stack_clear(held);
    if (!g_mp_connected) g_save_dirty = 1;
    pex_stats_add_used(placed_item_id, 1);
    {
        PexBlockStepSound125 sound = pex_block_step_sound_125(place_id);
        pex_sound_play_at(sound.place_key, (float)px + 0.5f, (float)py + 0.5f, (float)pz + 0.5f,
                          (sound.volume + 1.0f) * 0.5f, sound.pitch * 0.8f);
    }
    restart_hand_swing();
}

static void bed_camera_pose(PexPlayerRenderState *view, BedPosition bed, int dir) {
    view->prev_x = view->x = bed.x + .5f + .4f * bed_dx[dir];
    view->prev_z = view->z = bed.z + .5f + .4f * bed_dz[dir];
    view->prev_y = view->y = bed.y + .9375f;
    view->prev_yaw = view->yaw = ((dir + 2) & 3) * 90.f;
    view->prev_pitch = view->pitch = 0;
    view->prev_camera_yaw = view->camera_yaw = 0;
    view->prev_camera_pitch = view->camera_pitch = 0;
}

static int bed_is_intact(BedPosition bed) {
    if (!bed.valid || flat_get_block(bed.x,bed.y,bed.z) != BLOCK_BED) return 0;
    int meta = flat_get_meta(bed.x,bed.y,bed.z), dir = meta & 3;
    int x = bed.x - bed_dx[dir], z = bed.z - bed_dz[dir];
    return (meta & 8) && flat_get_block(x,bed.y,z) == BLOCK_BED &&
           (flat_get_meta(x,bed.y,z) & 11) == dir;
}

static int bed_exit(BedPosition bed, float *px, float *py, float *pz) {
    if (!bed_is_intact(bed)) return 0;
    int dir = flat_get_meta(bed.x,bed.y,bed.z) & 3;
    for (int end=0; end<2; ++end) for (int dx=-1; dx<=1; ++dx) for (int dz=-1; dz<=1; ++dz) {
        int x = bed.x + dx - end*bed_dx[dir], z = bed.z + dz - end*bed_dz[dir];
        if (!block_is_normal_cube_125(flat_get_block(x,bed.y-1,z)) ||
            flat_player_aabb_collides(x+.5f,bed.y+1.62f,z+.5f) ||
            block_is_liquid(flat_get_block(x,bed.y,z))) continue;
        *px=x+.5f; *py=bed.y+1.62f; *pz=z+.5f;
        return 1;
    }
    return 0;
}

static void bed_wake(int rested) {
    g_sleep_ticks = 0;
    if (g_screen==SCREEN_CHAT) {
        g_chat_input[0]=0;
        set_screen(SCREEN_INGAME);
    }
    if (!rested || !bed_is_intact(g_sleep_bed)) return;
    g_home_bed = g_sleep_bed;
    g_world_time += 24000 - g_world_time % 24000;
    local_weather=(LocalWeather){0};
    g_local_downfall = 0;
    if (bed_exit(g_home_bed,&g_player_x,&g_player_y,&g_player_z)) {
        g_player_prev_x=g_player_x; g_player_prev_y=g_player_y; g_player_prev_z=g_player_z;
    }
    g_save_dirty = 1;
}

static void use_local_bed(int x, int y, int z) {
    int meta = flat_get_meta(x,y,z), dir = meta & 3;
    if (!(meta & 8)) { x += bed_dx[dir]; z += bed_dz[dir]; }
    BedPosition bed = {1,x,y,z};
    if (!bed_is_intact(bed)) return;
    if (g_current_dimension != PEX_DIM_OVERWORLD) {
        remove_other_bed_half(x,y,z,flat_get_meta(x,y,z));
        flat_set_block(x,y,z,0);
        FlatProjectile blast = {.x=x+.5f,.y=y+.5f,.z=z+.5f};
        pex_local_explosion(&blast,5.f,1,pex_damage_source_simple(PEX_DAMAGE_EXPLOSION));
        return;
    }
    if (flat_skylight_subtracted() < 4) {
        hud_add_chat(tr_key_default("tile.bed.noSleep","You can only sleep at night"));
        return;
    }
    if (fabsf(g_player_x-x)>3 || fabsf(g_player_y-1.62f-y)>2 || fabsf(g_player_z-z)>3) return;
    for (int i=0; i<MAX_PASSIVE_MOBS; ++i) {
        PassiveMob *m = &g_passive_mobs[i];
        if (m->active && !m->death_time && passive_mob_hostile(m) &&
            fabsf(m->x-x)<=8 && fabsf(m->z-z)<=8 && fabsf(m->y-y)<=5) {
            hud_add_chat(tr_key_default("tile.bed.notSafe","You may not rest now, there are monsters nearby"));
            return;
        }
    }
    world_left_mouse_released();
    g_sleep_consumed_attack = key_down_vk(VK_LBUTTON);
    g_sleep_bed = bed;
    if (g_ridden_boat) toggle_boat_rider(g_ridden_boat);
    g_sleep_ticks = 1;
    if (!pex_virtual_keyboard_enabled()) {
        g_chat_input[0]=0;
        g_suppress_next_chat_char=0;
        set_screen(SCREEN_CHAT);
    }
    g_right_use_button_down = 0;
    g_player_motion_x = g_player_motion_y = g_player_motion_z = 0;
    g_player_fall_distance = 0;
}

static void ingame_right_click_impl(int *clicked_block) {
    if (g_sleep_ticks || g_screen != SCREEN_INGAME || player_is_using_item_125()) return;
    /* Fresh presses always try use. Only the held-button loop waits. */
    g_right_click_delay_timer = 4;
    g_right_click_delay_just_set = 1;

    /* Route every input device through the same entity-first objectMouseOver
       order used by the Java client. Previously only the desktop mouse-down
       edge tried entity interaction; controller/touch/repeat paths went
       straight to block/item use, so villagers and armor-stand menu entities
       appeared unclickable. */
    if (passive_mobs_player_interact()) return;

    FlatRayHit hit = flat_raycast();
    ItemStack *held = &g_inventory[g_selected_hotbar_slot];
    if (!stack_empty(held) && held->id == BLOCK_LILY_PAD) {
        int x,y,z;
        if (flat_raycast_liquid_source(&x,&y,&z) && block_is_water(flat_get_block(x,y,z)) &&
            !flat_get_block(x,y+1,z)) {
            *clicked_block = 1;
            FlatRayHit water = {.hit=1,.bx=x,.by=y,.bz=z,.face=1};
            place_held_block(held,water,flat_get_block(x,y,z));
        }
        return;
    }
    if (!hit.hit && !g_mp_connected && !stack_empty(held) &&
        (held->id == ITEM_BUCKET_EMPTY || held->id == ITEM_BUCKET_WATER || held->id == ITEM_BUCKET_LAVA)) {
        int used_id = held->id;
        FlatRayHit fluid = player_block_ray(5.f, used_id == ITEM_BUCKET_EMPTY);
        if (fluid.hit && try_use_nonblock_item(held, &fluid, flat_get_block(fluid.bx,fluid.by,fluid.bz)))
            pex_stats_add_used(used_id, 1);
        return;
    }
    if (!hit.hit) {
        if (fill_water_bottle(held)) return;
        if (g_mp_connected) pex_net_send_use_item_air();
        if (try_throw_item(held,0)) return;
        if (dear_memories_use_book(held)) return;
        if (try_start_sword_item_use(held)) return;
        if (try_start_bow_item_use(held)) return;
        if (try_use_potion_item(held)) return;
        if (try_use_xp_bottle_item(held)) return;
        if (try_use_map_item(held)) return;
        if (try_use_boat_item(held)) return;
        try_eat_held_food(held);
        return;
    }

    *clicked_block = 1;
    int target_id = flat_get_block(hit.bx, hit.by, hit.bz);
    activate_redstone_ore(hit.bx,hit.by,hit.bz);
    /* Both local 1.2.5 controllers activate the block before item use. */
    int sneaking = g_mp_connected && key_down_vk(g_opts.keys[5]);

    if (!sneaking) {
        if (target_id == BLOCK_BED) {
            if (g_mp_connected) pex_net_send_block_interact(hit.bx,hit.by,hit.bz,hit.face);
            else use_local_bed(hit.bx,hit.by,hit.bz);
            return;
        }
        if (use_simple_block(target_id, hit.bx, hit.by, hit.bz, hit.face, held)) return;
        if (target_id == BLOCK_ENCHANTMENT_TABLE && !g_mp_connected) {
            enchant_open(hit.bx,hit.by,hit.bz);
            return;
        }
        if (target_id == BLOCK_CRAFTING_TABLE) {
            if (g_mp_connected) pex_net_send_block_interact(hit.bx, hit.by, hit.bz, hit.face);
            set_screen(SCREEN_WORKBENCH);
            return;
        }
        if (target_id == BLOCK_FURNACE || target_id == BLOCK_FURNACE_LIT) {
            if (g_mp_connected) pex_net_send_block_interact(hit.bx, hit.by, hit.bz, hit.face);
            furnace_open_at(hit.bx, hit.by, hit.bz);
            return;
        }
        if ((target_id == BLOCK_DISPENSER || target_id==BLOCK_BREWING_STAND) && !g_mp_connected) {
            int idx=chest_alloc_tile(hit.bx,hit.by,hit.bz);
            if (idx<0) return;
            g_open_chest_indices[0]=idx;
            g_open_chest_indices[1]=-1;
            g_open_chest_count=1;
            g_open_chest_rows=1; /* compact 3x3 layout */
            snprintf(g_open_chest_title,sizeof(g_open_chest_title),"%s",tr_key_default("container.dispenser","Dispenser"));
            if (target_id==BLOCK_BREWING_STAND) {
                g_open_chest_rows=2;
                snprintf(g_open_chest_title,sizeof(g_open_chest_title),"%s",tr_key_default("container.brewing","Brewing Stand"));
            }
            set_screen(SCREEN_CHEST);
            return;
        }
        if (target_id == BLOCK_CHEST) {
            if (g_mp_connected) pex_net_send_block_interact(hit.bx, hit.by, hit.bz, hit.face);
            chest_open_at(hit.bx, hit.by, hit.bz);
            return;
        }
        if (target_id == BLOCK_NOTE_BLOCK) {
            if (g_mp_connected) pex_net_send_block_interact(hit.bx, hit.by, hit.bz, hit.face);
            else play_note_block(hit.bx, hit.by, hit.bz, 1);
            restart_hand_swing();
            return;
        }
        if (target_id == BLOCK_JUKEBOX && flat_get_meta(hit.bx, hit.by, hit.bz) != 0) {
            if (!g_mp_connected) flat_begin_persistent_edit();
            jukebox_eject_record(hit.bx, hit.by, hit.bz);
            if (!g_mp_connected) flat_end_persistent_edit();
            restart_hand_swing();
            return;
        }
        if (block_is_door_id(target_id)) {
            door_toggle_at(hit.bx, hit.by, hit.bz);
            return;
        }
        if (target_id==BLOCK_REDSTONE_REPEATER_OFF || target_id==BLOCK_REDSTONE_REPEATER_ON) {
            if (g_mp_connected) pex_net_send_block_interact(hit.bx,hit.by,hit.bz,hit.face);
            else {
                flat_begin_persistent_edit();
                flat_set_meta_raw(hit.bx,hit.by,hit.bz,(flat_get_meta(hit.bx,hit.by,hit.bz)+4)&15);
                flat_end_persistent_edit();
            }
            restart_hand_swing();
            return;
        }
        if (target_id == BLOCK_STONE_BUTTON) {
            press_button_at(hit.bx, hit.by, hit.bz);
            return;
        }
        if (target_id == BLOCK_LEVER) {
            toggle_lever_at(hit.bx, hit.by, hit.bz);
            return;
        }
    }

    if (stack_empty(held)) {
        /* Java still sends C08 for an empty-hand right-click on an ordinary
           block. Server NPC/menu implementations sometimes use that event. */
        if (g_mp_connected) pex_net_send_block_interact(hit.bx, hit.by, hit.bz, hit.face);
        return;
    }
    if ((target_id!=BLOCK_END_PORTAL_FRAME || held->id!=ITEM_EYE_OF_ENDER) && try_throw_item(held,1)) return;
    if (fill_water_bottle(held)) return;
    if (item_food_heal_amount(held->id) > 0 || held->id == ITEM_BUCKET_MILK ||
        (held->id == ITEM_POTION && !(held->damage & 16384))) {
        if (g_mp_connected) {
            pex_net_send_block_interact(hit.bx, hit.by, hit.bz, hit.face);
            pex_net_send_use_item_air();
        }
        try_eat_held_food(held);
        return;
    }
    { int used_id = held->id; if (try_use_nonblock_item(held, &hit, target_id)) { pex_stats_add_used(used_id, 1); return; } }
    if (held_is_sword(held->id)) {
        /* Vanilla 1.8.8 first sends the clicked-block C08 from
           onPlayerRightClick(), then the air-use C08 from sendUseItem() when
           ItemSword.onItemUse returned false.  The latter starts blocking. */
        if (g_mp_connected) {
            pex_net_send_block_interact(hit.bx, hit.by, hit.bz, hit.face);
            pex_net_send_use_item_air();
        }
        (void)try_start_sword_item_use(held);
        return;
    }
    if (!item_is_placeable_block_id(held->id)) {
        /* A translated server-side menu item is commonly paper, a star, a
           head, etc. It is not locally placeable, but vanilla still sends the
           clicked-block C08 packet with the held item. */
        if (g_mp_connected) pex_net_send_block_interact(hit.bx, hit.by, hit.bz, hit.face);
        return;
    }

    place_held_block(held,hit,target_id);
}

static void ingame_right_click(void) {
    int slot = g_selected_hotbar_slot;
    if (slot < 0 || slot >= 9) return;
    ItemStack before;
    int restore = 0;
    memset(&before, 0, sizeof(before));
    if (player_is_creative() && slot >= 0 && slot < 36 && !stack_empty(&g_inventory[slot])) {
        before = g_inventory[slot];
        restore = 1;
    }
    int clicked_block = 0;
    int count = g_inventory[slot].count;
    ingame_right_click_impl(&clicked_block);
    /* Creative resets the equip animation even when placement fails. In
       survival only a changed, nonempty stack triggers this reset. */
    if (clicked_block && !stack_empty(&g_inventory[slot]) &&
        (restore || g_inventory[slot].count != count))
        g_equipped_progress = 0.0f;
    if (restore && slot >= 0 && slot < 36) {
        /* PlayerControllerCreative restores stack count and damage after the
           complete right-click transaction.  Restoring the whole stack also
           preserves filled buckets and other container-return items. */
        g_inventory[slot] = before;
    }
}

static void ingame_right_release(void) {
    cancel_food_use();
    int was_using_bow = g_bow_item_in_use;
    int was_using_sword = g_sword_item_in_use;
    (void)release_bow_item_use();
    cancel_sword_item_use();
    if ((was_using_bow || was_using_sword) && g_mp_connected) pex_net_send_release_use_item();
}



/* EntityItem.combineItems from Java 1.8.8.  Item entities only combine when
   the complete result fits in one legal stack; vanilla never partially moves
   items between two entities.  The larger entity survives (equal-size ties
   keep the candidate entity), preserving its position and motion. */
static int dropped_items_are_merge_neighbors_188(const FlatDroppedItem *a, const FlatDroppedItem *b) {
    if (!a || !b) return 0;
    /* Each EntityItem is 0.25 blocks wide/high.  Java searches the current
       bounding box expanded by 0.5 on X/Z and 0 on Y. */
    return fabsf(a->x - b->x) < 0.75f &&
           fabsf(a->y - b->y) < 0.25f &&
           fabsf(a->z - b->z) < 0.75f;
}

static int dropped_items_can_merge_188(const FlatDroppedItem *a, const FlatDroppedItem *b) {
    if (!a || !b || a == b || !a->active || !b->active) return 0;
    if (a->pickup_delay == 32767 || b->pickup_delay == 32767) return 0;
    if (a->age == -32768 || b->age == -32768) return 0;
    if (!stack_same_item(&a->stack, &b->stack)) return 0;
    int limit = stack_limit_for_id(a->stack.id);
    if (limit <= 1) return 0;
    if (a->stack.count <= 0 || b->stack.count <= 0) return 0;
    if (a->stack.count + b->stack.count > limit) return 0;
    return dropped_items_are_merge_neighbors_188(a, b);
}

static int merge_nearby_dropped_items_188(int idx) {
    if (idx < 0 || idx >= MAX_DROP_ENTITIES) return 0;
    FlatDroppedItem *current = &g_drops[idx];
    if (!current->active) return 0;

    int merged_any = 0;
    for (int j = 0; j < MAX_DROP_ENTITIES && current->active; ++j) {
        if (j == idx) continue;
        FlatDroppedItem *candidate = &g_drops[j];
        if (!dropped_items_can_merge_188(current, candidate)) continue;

        FlatDroppedItem *survivor;
        FlatDroppedItem *consumed;
        if (candidate->stack.count < current->stack.count) {
            survivor = current;
            consumed = candidate;
        } else {
            survivor = candidate;
            consumed = current;
        }

        survivor->stack.count += consumed->stack.count;
        if (consumed->pickup_delay > survivor->pickup_delay)
            survivor->pickup_delay = consumed->pickup_delay;
        if (consumed->age < survivor->age)
            survivor->age = consumed->age;
        consumed->active = 0;
        current = survivor;
        merged_any = 1;
        g_save_dirty = 1;
    }
    return merged_any;
}


static void spawn_pickup_fx_from_drop(const FlatDroppedItem *drop) {
    if (!drop || stack_empty(&drop->stack)) return;
    int slot = -1;
    for (int i = 0; i < MAX_PICKUP_FX; ++i) if (!g_pickup_fx[i].active) { slot = i; break; }
    if (slot < 0) slot = 0;
    PickupFx *fx = &g_pickup_fx[slot];
    memset(fx, 0, sizeof(*fx));
    fx->active = 1;
    fx->stack = drop->stack;
    fx->start_x = drop->x;
    fx->start_y = drop->y;
    fx->start_z = drop->z;
    fx->prev_player_x = g_player_prev_x;
    fx->prev_player_y = g_player_prev_y;
    fx->prev_player_z = g_player_prev_z;
    fx->age = 0;
    fx->max_age = 3;
    fx->rot = drop->rot;
}

static float block_slipperiness_for_item(int id) {
    if (id == BLOCK_ICE) return 0.98f;
    return 0.60f;
}

static void drop_death_slots(ItemStack *slots, int count) {
    for (int i=0; i<count; ++i) {
        if (stack_empty(&slots[i])) continue;
        if (g_mp_connected) pex_net_send_drop_item(slots[i]);
        else if (!spawn_item_stack(g_player_x,g_player_y-.30f,g_player_z,slots[i],1)) {
            pex_logf("Could not allocate death drop, retaining item %d",slots[i].id);
            continue;
        }
        stack_clear(&slots[i]);
    }
}

static void inventory_drop_death_items(void) {
    drop_death_slots(g_inventory,36);
    drop_death_slots(g_armor_inventory,4);
    drop_death_slots(&g_carried_stack,1);
    drop_death_slots(g_craft_grid,ARRAY_COUNT(g_craft_grid));
    drop_death_slots(g_workbench_grid,ARRAY_COUNT(g_workbench_grid));
    armor_sync_player_armor();
    g_player_damage_remainder = 0;
    if (!g_mp_connected) g_save_dirty = 1;
}

static void activate_pending_drops(void) {
    if (g_mp_connected || !g_pending_drop_count) return;
    int used = 0;
    for (int i=0; i<MAX_DROP_ENTITIES && used<g_pending_drop_count; ++i)
        if (!g_drops[i].active) g_drops[i] = g_pending_drops[used++];
    if (used) {
        g_pending_drop_count -= used;
        memmove(g_pending_drops,g_pending_drops+used,sizeof(*g_pending_drops)*g_pending_drop_count);
        g_save_dirty = 1;
    }
}

static int dropped_item_touches_player(const FlatDroppedItem *e) {
    return player_pickup_overlap(e->x,e->y-.125f,e->z,.125f,.25f);
}

static float fluid_surface_y(int x, int y, int z, int water);

/* Entity.doBlockCollisions contracts the body by .001 on each face.
   Each touched cell receives a callback, even outside its solid shape. */
static int entity_block_contacts(float x,float feet,float z,float radius,float height,int block) {
    int count=0;
    for (int a=(int)floorf(x-radius+.001f);a<=(int)floorf(x+radius-.001f);a++)
    for (int b=(int)floorf(feet+.001f);b<=(int)floorf(feet+height-.001f);b++)
    for (int c=(int)floorf(z-radius+.001f);c<=(int)floorf(z+radius-.001f);c++)
        if (flat_get_block(a,b,c)==block) ++count;
    return count;
}

static int dropped_item_heat_damage(const FlatDroppedItem *e) {
    int damage = 0;
    for (int x = (int)floorf(e->x - 0.125f); x < e->x + 0.125f; ++x)
        for (int z = (int)floorf(e->z - 0.125f); z < e->z + 0.125f; ++z)
            for (int y = (int)floorf(e->y - 0.125f); y < e->y + 0.125f; ++y) {
                int id = flat_get_block(x, y, z);
                if (block_is_lava(id) && e->y - 0.125f < fluid_surface_y(x, y, z, 0)) return 4;
                if (id == BLOCK_FIRE) damage = 1;
            }
    return damage;
}

static int dear_memories_destroy_if_burning(FlatDroppedItem *e) {
    if (!stack_is_dear_memories_book(&e->stack)) return 0;
    pex_achievement_on_dear_memories_destroyed();
    return 1;
}

static void update_dropped_items(void) {
    activate_pending_drops();
    unsigned char check_merge[MAX_DROP_ENTITIES] = {0};
    for (int i = 0; i < MAX_PICKUP_FX; ++i) {
        if (!g_pickup_fx[i].active) continue;
        if (++g_pickup_fx[i].age >= g_pickup_fx[i].max_age) g_pickup_fx[i].active = 0;
    }
    for (int i = 0; i < MAX_DROP_ENTITIES; i++) {
        FlatDroppedItem *e = &g_drops[i];
        if (!e->active) continue;
        /* Negative network IDs are protocol-adapter display proxies (for
           example an armor stand's helmet/menu icon). They are visual-only:
           do not apply dropped-item gravity, pickup, merging, or despawn. */
        if (g_mp_connected && e->net_id < 0) {
            e->prev_x = e->x; e->prev_y = e->y; e->prev_z = e->z;
            continue;
        }
        int multiplayer_drop = g_mp_connected && e->net_id > 0;
        e->prev_x = e->x; e->prev_y = e->y; e->prev_z = e->z;
        if (e->pickup_delay > 0 && e->pickup_delay != 32767) e->pickup_delay--;
        (void)entity_water_box(e->x-.125f,e->y-.125f,e->z-.125f,e->x+.125f,e->y+.125f,e->z+.125f, &e->mx, &e->my, &e->mz);
        e->my -= 0.04f;
        (void)flat_entity_push_out_025(&e->x, &e->y, &e->z, &e->mx, &e->my, &e->mz);

        /* Java Entity.moveEntity-style world collision: build all block AABBs
           around the swept item box, clip Y/X/Z offsets in that order, move the
           bounding box, then zero collided motion components.  This removes the
           old PexCraft axis rewind/bounce that made dropped items jitter. */
        int was_grounded = e->on_ground;
        dropped_item_move_entity(e, e->mx, e->my, e->mz);
        int cactus_hits = g_mp_connected ? 0 : entity_block_contacts(e->x,e->y-.125f,e->z,.125f,.25f,BLOCK_CACTUS);
        if (cactus_hits) {
            g_save_dirty = 1;
            e->health -= cactus_hits;
            if (e->health <= 0) { e->active = 0; continue; }
        }
        int damage = g_mp_connected ? 0 : dropped_item_heat_damage(e);
        if (damage) {
            g_save_dirty = 1;
            e->health -= damage;
            if (dear_memories_destroy_if_burning(e) || e->health <= 0) e->active = 0;
            if (damage == 4 || !e->active)
                pex_sound_play_at("random.fizz", e->x, e->y, e->z, 0.4f, 2.0f + pex_rand_float01() * 0.4f);
            if (!e->active) continue;
            if (damage == 4) {
                e->my = 0.20f;
                e->mx = (pex_rand_float01() - pex_rand_float01()) * 0.20f;
                e->mz = (pex_rand_float01() - pex_rand_float01()) * 0.20f;
            }
        }

        check_merge[i] = e->age == 0 || (!was_grounded && e->on_ground) ||
                         floorf(e->prev_x) != floorf(e->x) ||
                         floorf(e->prev_y) != floorf(e->y) ||
                         floorf(e->prev_z) != floorf(e->z) || (e->age + 1) % 25 == 0;

        float friction = 0.98f;
        if (e->on_ground) {
            int below = flat_get_block((int)floorf(e->x), (int)floorf(e->y - 0.25f), (int)floorf(e->z));
            friction = block_slipperiness_for_item(below) * 0.98f;
        }
        e->mx *= friction;
        e->my *= 0.98f;
        e->mz *= friction;
        if (e->on_ground) e->my *= -0.5f;
        if (e->age != -32768) e->age++;
        if (!multiplayer_drop && (e->age >= 6000 || e->y < -64.0f)) {
            e->active = 0;
            g_save_dirty = 1;
            continue;
        }
    }

    /* Compare positions from the same tick. The surviving stack must only
       advance its pickup delay and age once, regardless of slot order. */
    if (!g_mp_connected) {
        for (int i = 0; i < MAX_DROP_ENTITIES; ++i)
            if (check_merge[i] && g_drops[i].active) merge_nearby_dropped_items_188(i);
    }
    for (int i = 0; i < MAX_DROP_ENTITIES; ++i) {
        FlatDroppedItem *e = &g_drops[i];
        if (!e->active || (g_mp_connected && e->net_id < 0)) continue;
        int multiplayer_drop = g_mp_connected && e->net_id > 0;
        if (!g_player_dead && g_screen == SCREEN_INGAME && e->pickup_delay <= 0 && dropped_item_touches_player(e)) {
            if (multiplayer_drop) {
                pex_net_send_pickup_drop(e->net_id);
            } else {
                FlatDroppedItem before = *e;
                int moved = inventory_add_stack_partial(&e->stack);
                if (moved > 0) {
                    pex_achievement_on_item_picked(before.stack.id, moved);
                    before.stack.count = moved;
                    spawn_pickup_fx_from_drop(&before);
                    pex_sound_play("random.pop", 0.20f, ((pex_rand_float01() - pex_rand_float01()) * 0.7f + 1.0f) * 2.0f);
                    if (stack_empty(&e->stack)) e->active = 0;
                    g_save_dirty = 1;
                }
            }
        }
    }
}


static int flat_spawn_has_open_sky(int x, int z, int foot_y) {
    /* Reject cave/overhang spawn candidates.  The old test only required three
       air blocks above the ground, so a cave floor under a stone roof could win.
       For new/respawn placement, prefer a column with clear sky above the
       player's body. */
    for (int y = foot_y + 3; y <= FLAT_WORLD_Y_MAX; y++) {
        int id = flat_get_block(x, y, z);
        if (id == 0 || id == BLOCK_SNOW_LAYER || id == BLOCK_YELLOW_FLOWER || id == BLOCK_RED_ROSE ||
            id == BLOCK_BROWN_MUSHROOM || id == BLOCK_RED_MUSHROOM || id == BLOCK_TORCH ||
            id == BLOCK_REDSTONE_TORCH_OFF || id == BLOCK_REDSTONE_TORCH_ON) {
            continue;
        }
        return 0;
    }
    return 1;
}

static int flat_column_spawn_y_checked(int x, int z, int require_sky) {
    if (x < g_flat_world_origin_x || x >= g_flat_world_origin_x + FLAT_WORLD_SIZE || z < g_flat_world_origin_z || z >= g_flat_world_origin_z + FLAT_WORLD_SIZE) return -9999;
    if (!flat_chunk_generated_at_block(x, z)) return -9999;
    for (int y = FLAT_WORLD_Y_MAX - 3; y >= FLAT_WORLD_Y_MIN; y--) {
        int id = flat_get_block(x, y, z);
        if (!flat_solid_for_spawn(id)) continue;
        if (flat_get_block(x, y + 1, z) == 0 &&
            flat_get_block(x, y + 2, z) == 0 &&
            flat_get_block(x, y + 3, z) == 0) {
            int foot_y = y + 1;
            if (require_sky && !flat_spawn_has_open_sky(x, z, foot_y)) continue;
            return foot_y;
        }
    }
    return -9999;
}

static int flat_column_spawn_y(int x, int z) {
    return flat_column_spawn_y_checked(x, z, 1);
}

static int flat_find_safe_spawn_limited(float *out_x, float *out_y, float *out_z, int require_sky, int max_radius) {
    int center_x=0,center_z=0;
    if (g_java_terrain>=2 && g_world_type && g_current_dimension==PEX_DIM_OVERWORLD) {
        world_spawn_center(&center_x,&center_z);
        int y=flat_column_spawn_y_checked(center_x,center_z,require_sky);
        if (y!=-9999 && !flat_player_aabb_collides(center_x+.5f,y+1.62f,center_z+.5f)) {
            *out_x=center_x+.5f;
            *out_y=y+1.62f;
            *out_z=center_z+.5f;
            return 1;
        }
    }

    int best_x = 0, best_y = -9999, best_z = 0;
    int best_score = 0x7fffffff;
    int hard_limit = FLAT_WORLD_SIZE / 2 - 2;
    if (max_radius < 0 || max_radius > hard_limit) max_radius = hard_limit;

    for (int r = 0; r <= max_radius; r++) {
        for (int dz = -r; dz <= r; dz++) {
            for (int dx = -r; dx <= r; dx++) {
                if (abs(dx) != r && abs(dz) != r) continue;
                int x = center_x + dx;
                int z = center_z + dz;
                if (x < g_flat_world_origin_x + 2 || x >= g_flat_world_origin_x + FLAT_WORLD_SIZE - 2 ||
                    z < g_flat_world_origin_z + 2 || z >= g_flat_world_origin_z + FLAT_WORLD_SIZE - 2) continue;

                int sy = flat_column_spawn_y_checked(x, z, require_sky);
                if (sy == -9999) continue;

                int ground = flat_get_block(x, sy - 1, z);
                if (block_is_liquid(ground) || ground == BLOCK_LEAVES) continue;
                /* Prefer normal outdoor surface blocks; avoid ore/stone cliff ledges. */
                int surface_bonus = (ground == BLOCK_GRASS || ground == BLOCK_SAND || ground == BLOCK_DIRT) ? 0 : 2000;
                int score = dx*dx + dz*dz + surface_bonus + abs(sy - 34) * 2;

                float px = (float)x + 0.5f;
                float py = (float)sy + 1.62f;
                float pz = (float)z + 0.5f;
                if (!flat_player_aabb_collides(px, py, pz)) {
                    if (score < best_score) {
                        best_score = score;
                        best_x = x; best_y = sy; best_z = z;
                    }
                    if (r <= 8 && surface_bonus == 0) {
                        *out_x = px; *out_y = py; *out_z = pz;
                        return 1;
                    }
                }
            }
        }
        if (best_y != -9999 && r > 16) break;
    }

    if (best_y != -9999) {
        *out_x = (float)best_x + 0.5f;
        *out_y = (float)best_y + 1.62f;
        *out_z = (float)best_z + 0.5f;
        return 1;
    }
    return 0;
}

static int flat_find_safe_spawn_pass(float *out_x, float *out_y, float *out_z, int require_sky) {
    return flat_find_safe_spawn_limited(out_x, out_y, out_z, require_sky, -1);
}

static int flat_find_safe_spawn(float *out_x, float *out_y, float *out_z) {
#if defined(PEX_PLATFORM_PSP) || defined(PEX_PLATFORM_WII)
    /* PSP/Wii: never spawn above empty or not-yet-meshed terrain and hope collision catches
       up.  First try real generated terrain; then stamp a tiny metadata-tagged
       flat safety surface so first spawn/respawn has a guaranteed solid block
       under the player's feet while the real Beta chunks finish streaming. */
    if (flat_find_safe_spawn_limited(out_x, out_y, out_z, 1, 24)) {
        psp_ensure_spawn_surface(out_x, out_y, out_z, 0);
        return 1;
    }
    if (flat_find_safe_spawn_limited(out_x, out_y, out_z, 0, 40)) {
        psp_ensure_spawn_surface(out_x, out_y, out_z, 0);
        return 1;
    }

    *out_x = 0.5f;
    *out_y = 65.62f;
    *out_z = 0.5f;
    psp_ensure_spawn_surface(out_x, out_y, out_z, 1);
    g_psp_respawn_snap_pending = 1;
    return 1;
#else
    if (flat_find_safe_spawn_pass(out_x, out_y, out_z, 1)) return 1;

    /* Last-resort fallback keeps old saves/world types playable if the center
       area is completely roofed, but normal new worlds now choose open sky. */
    if (flat_find_safe_spawn_pass(out_x, out_y, out_z, 0)) return 1;

    *out_x = 0.5f;
    *out_y = (float)FLAT_WORLD_Y_MAX + 3.0f;
    *out_z = 0.5f;
    return 0;
#endif
}

static void psp_snap_respawn_to_ready_ground(void) {
#if defined(PEX_PLATFORM_PSP)
    if (!g_psp_respawn_snap_pending) return;
    if (!flat_player_columns_generated_at(g_player_x, g_player_z)) return;

    float sx, sy, sz;
    if (flat_find_safe_spawn_limited(&sx, &sy, &sz, 1, 24) ||
        flat_find_safe_spawn_limited(&sx, &sy, &sz, 0, 40)) {
        psp_ensure_spawn_surface(&sx, &sy, &sz, 0);
        g_player_x = g_player_prev_x = sx;
        g_player_y = g_player_prev_y = sy;
        g_player_z = g_player_prev_z = sz;
        g_player_motion_x = g_player_motion_y = g_player_motion_z = 0.0f;
        g_player_fall_distance = 0.0f;
        g_player_on_ground = 1;
        g_psp_respawn_snap_pending = 0;
        return;
    }

    /* If the center generated as ocean or a cliff with no clean sky column, at
       least avoid keeping the player in the void. */
    int x = (int)floorf(g_player_x);
    int z = (int)floorf(g_player_z);
    int syi = flat_column_spawn_y_checked(x, z, 0);
    if (syi != -9999) {
        float sx = (float)x + 0.5f;
        float sy = (float)syi + 1.62f;
        float sz = (float)z + 0.5f;
        psp_ensure_spawn_surface(&sx, &sy, &sz, 0);
        g_player_x = g_player_prev_x = sx;
        g_player_y = g_player_prev_y = sy;
        g_player_z = g_player_prev_z = sz;
        g_player_motion_x = g_player_motion_y = g_player_motion_z = 0.0f;
        g_player_fall_distance = 0.0f;
        g_player_on_ground = 1;
        g_psp_respawn_snap_pending = 0;
    }
#endif
}

static int psp_player_terrain_ready_or_hold(void) {
#if defined(PEX_PLATFORM_PSP)
    if (g_mp_connected) return 1;
    if (flat_player_columns_generated_at(g_player_x, g_player_z)) {
        psp_snap_respawn_to_ready_ground();
        return 1;
    }

    int pcx = floor_div16((int)floorf(g_player_x));
    int pcz = floor_div16((int)floorf(g_player_z));
    for (int dz = -1; dz <= 1; dz++) {
        for (int dx = -1; dx <= 1; dx++) {
            stream_queue_add_chunk(pcx + dx, pcz + dz);
        }
    }
    process_stream_generation_queue();

    g_player_prev_x = g_player_x;
    g_player_prev_y = g_player_y;
    g_player_prev_z = g_player_z;
    g_player_motion_x = g_player_motion_y = g_player_motion_z = 0.0f;
    g_player_fall_distance = 0.0f;
    g_player_on_ground = 1;
    if (g_ingame_ticks - g_psp_terrain_wait_chat_tick > 60) {
        hud_add_chat("Waiting for terrain...");
        g_psp_terrain_wait_chat_tick = g_ingame_ticks;
    }
    return 0;
#else
    return 1;
#endif
}


/* Entity.isEntityInsideOpaqueBlock probes a thin box around the eyes.
   EntityPlayer.posY is 0.12 below the eye, unlike a mob's feet position. */
static int eye_normal_cube_125(double x,double eye,double z,float width) {
    for (int i=0;i<8;i++) {
        int bx=(int)floor(x+((i&1)?.4f:-.4f)*width);
        int by=(int)floor(eye+((i&2)?.05f:-.05f));
        int bz=(int)floor(z+((i&4)?.4f:-.4f)*width);
        int id=flat_get_block(bx,by,bz);
        if (block_is_normal_cube_125(id)) return id;
    }
    return 0;
}

static int flat_player_suffocation_block(void) {
    if (g_sleep_ticks || g_stream_remap_in_progress) return 0;
    return eye_normal_cube_125(g_player_x,(double)g_player_y+.12f,g_player_z,.6f);
}

static int g_falling_wakeups_accum = 0;
static int g_falling_spawns_accum = 0;

static int block_is_falling_type(int id) {
    return id == BLOCK_SAND || id == BLOCK_GRAVEL;
}

static int active_world_sim_radius(void) {
    /* Keep expensive falling/liquid simulation close to the player.  Rendering
       distance can be much larger than the area that needs block updates; tying
       these together was the main reason in-world FPS collapsed. */
    int range = g_opts.render_distance * 8 + 8;
    if (range < 24) range = 24;
    if (range > MAX_WORLD_SIM_RADIUS) range = MAX_WORLD_SIM_RADIUS;
    if (range > FLAT_WORLD_SIZE / 2) range = FLAT_WORLD_SIZE / 2;
    return range;
}

static int falling_block_can_fall_through(int id) {
    return id == 0 || id == BLOCK_FIRE || block_is_liquid(id);
}

static int move_falling_block(FlatFallingBlock *fb) {
    int grounded;
    move_centered_body(NULL,&fb->x,&fb->y,&fb->z,&fb->mx,&fb->my,&fb->mz,.49f,.49f,&grounded);
    if (grounded) { fb->mx*=.7f; fb->mz*=.7f; }
    return grounded;
}

static FlatFallingBlock *spawn_moving_block(int x, int y, int z, int block_id) {
    if (!flat_in_bounds(x, y, z)) return NULL;
    int slot = -1;
    for (int i = 0; i < MAX_FALLING_BLOCK_ENTITIES; i++) {
        if (!g_falling_blocks[i].active) { slot = i; break; }
    }
    if (slot < 0) return 0;
    FlatFallingBlock *fb = &g_falling_blocks[slot];
    memset(fb, 0, sizeof(*fb));
    fb->active = 1; /* reserve the slot before block removal wakes stacked sand */
    fb->net_id = slot + 1;
    fb->block_id = block_id;
    fb->x = fb->prev_x = (float)x + 0.5f;
    fb->y = fb->prev_y = (float)y + 0.5f;
    fb->z = fb->prev_z = (float)z + 0.5f;
    flat_set_block(x, y, z, 0);
    g_falling_spawns_accum++;
    return fb;
}

static int spawn_falling_block_entity(int x, int y, int z, int block_id) {
    return block_is_falling_type(block_id) && spawn_moving_block(x,y,z,block_id) != NULL;
}

static int prime_tnt(int x, int y, int z, int chain) {
    FlatFallingBlock *fb = spawn_moving_block(x,y,z,BLOCK_TNT);
    if (!fb) return 0;
    float angle = pex_rand_float01() * 6.2831853f;
    fb->mx = -.02f*sinf(angle);
    fb->mz = -.02f*cosf(angle);
    fb->my = .2f;
    fb->fuse = chain ? 10 + rand()%20 : 80;
    if (!chain) pex_sound_play_at("random.fuse",fb->x,fb->y,fb->z,1.f,1.f);
    unsupported_block_neighbor_cleanup(x,y,z);
    return 1;
}

static void wake_falling_block_at(int x, int y, int z) {
    if (!flat_in_bounds(x,y,z)) return;
    int id=flat_get_block(x,y,z);
    if (!block_is_falling_type(id)) return;
    ++g_falling_wakeups_accum;
    /* A second notification must not postpone the first scheduled check. */
    for (size_t i=0;i<gravity_count;i++) {
        GravityTick *t=&gravity_ticks[i];
        if (t->x==x && t->y==y && t->z==z && t->id==id) return;
    }
    if (gravity_count==gravity_capacity) {
        size_t capacity=gravity_capacity ? gravity_capacity*2 : 64;
        GravityTick *ticks=realloc(gravity_ticks,capacity*sizeof(*ticks));
        if (!ticks) return;
        gravity_ticks=ticks;
        gravity_capacity=capacity;
    }
    gravity_ticks[gravity_count++]=(GravityTick){x,y,z,id,3};
}

static void wake_falling_blocks_around(int x, int y, int z) {
    if (g_mp_connected) return;
    wake_falling_block_at(x,y,z);
    wake_falling_block_at(x-1,y,z);
    wake_falling_block_at(x+1,y,z);
    wake_falling_block_at(x,y-1,z);
    wake_falling_block_at(x,y+1,z);
    wake_falling_block_at(x,y,z-1);
    wake_falling_block_at(x,y,z+1);
}

static void tick_gravity_updates(void) {
    if (!gravity_count || g_mp_connected) return;
    /* Decide support for the whole batch before removing any source.
       New notifications from a falling block start their own three ticks. */
    GravityTick ready[MAX_FALLING_BLOCK_ENTITIES];
    int count=0;
    size_t keep=0;
    for (size_t i=0;i<gravity_count;i++) {
        GravityTick t=gravity_ticks[i];
        if (!flat_chunk_generated_at_block(t.x,t.z) || --t.remaining>0) {
            gravity_ticks[keep++]=t;
            continue;
        }
        if (!flat_in_bounds(t.x,t.y,t.z) || flat_get_block(t.x,t.y,t.z)!=t.id ||
            !falling_block_can_fall_through(flat_get_block(t.x,t.y-1,t.z))) continue;
        if (count<MAX_FALLING_BLOCK_ENTITIES) ready[count++]=t;
        else { t.remaining=1; gravity_ticks[keep++]=t; }
    }
    gravity_count=keep;
    if (!count) return;
    flat_begin_persistent_edit();
    for (int i=0;i<count;i++) {
        GravityTick t=ready[i];
        if (spawn_falling_block_entity(t.x,t.y,t.z,t.id)) {
            unsupported_block_neighbor_cleanup(t.x,t.y,t.z);
            redstone_update_near(t.x,t.y,t.z);
        } else {
            /* The entity pool is shared with TNT. Retry when a slot opens. */
            wake_falling_block_at(t.x,t.y,t.z);
        }
    }
    flat_end_persistent_edit();
}

static void finish_falling_block_entity(FlatFallingBlock *fb) {
    if (!fb || !fb->active) return;
    int bx = (int)floorf(fb->x);
    int by = (int)floorf(fb->y);
    int bz = (int)floorf(fb->z);
    int target = flat_get_block(bx, by, bz);
    if (flat_in_bounds(bx, by, bz) && (falling_block_can_fall_through(target) || target==BLOCK_SNOW_LAYER)) {
        flat_begin_persistent_edit();
        flat_set_block(bx, by, bz, fb->block_id);
        redstone_update_near(bx,by,bz);
        flat_end_persistent_edit();
    } else {
        int drop = block_drop_id(fb->block_id);
        if (drop > 0) spawn_item_stack(fb->x, fb->y, fb->z, make_stack(drop, 1, 0), 1);
    }
    memset(fb, 0, sizeof(*fb));
}

static void update_falling_blocks(void) {
    tick_gravity_updates();
    int active_count = 0;
    unsigned char live[MAX_FALLING_BLOCK_ENTITIES];
    for (int i=0;i<MAX_FALLING_BLOCK_ENTITIES;i++) live[i]=g_falling_blocks[i].active;
    for (int i = 0; i < MAX_FALLING_BLOCK_ENTITIES; i++) {
        FlatFallingBlock *fb = &g_falling_blocks[i];
        if (!live[i] || !fb->active) continue;
        active_count++;
        fb->prev_x = fb->x;
        fb->prev_y = fb->y;
        fb->prev_z = fb->z;
        fb->my -= 0.04f;
        int on_ground=move_falling_block(fb);
        fb->mx *= 0.98f;
        fb->my *= 0.98f;
        fb->mz *= 0.98f;
        fb->age++;
        if (fb->block_id == BLOCK_TNT) {
            if (fb->fuse-- <= 0) {
                FlatProjectile blast = {0};
                blast.x=fb->x; blast.y=fb->y; blast.z=fb->z;
                fb->active=0;
                flat_begin_persistent_edit();
                pex_local_explosion(&blast,4.f,0,pex_damage_source_simple(PEX_DAMAGE_EXPLOSION));
                flat_end_persistent_edit();
            } else add_smoke_particle(fb->x,fb->y+.5f,fb->z,0,0,0,1);
        } else if (on_ground) {
            finish_falling_block_entity(fb);
        } else if (fb->age > 100 || fb->y < -16.0f) {
            int drop = block_drop_id(fb->block_id);
            if (drop > 0) spawn_item_stack(fb->x, fb->y, fb->z, make_stack(drop, 1, 0), 1);
            memset(fb, 0, sizeof(*fb));
        }
    }

    g_prof_falling_active_last = active_count;
    g_prof_falling_cells_last = g_falling_wakeups_accum;
    g_prof_falling_spawns_last = g_falling_spawns_accum;
    g_falling_wakeups_accum = 0;
    g_falling_spawns_accum = 0;
}



static void reset_player_at_spawn(float sx, float sy, float sz) {
    g_player_x = g_player_prev_x = sx;
    g_player_y = g_player_prev_y = sy;
    g_player_z = g_player_prev_z = sz;
    g_player_motion_x = g_player_motion_y = g_player_motion_z = 0.0f;
    g_player_fall_distance = 0.0f;
    g_player_dead = 0;
    g_player_fire_ticks = 0;
    g_player_death_time = 0;
    g_player_yaw = g_player_prev_yaw = 0.0f;
    g_player_pitch = g_player_prev_pitch = 0.0f;
#if defined(PEX_PLATFORM_PSP) || defined(PEX_PLATFORM_WII)
    psp_ensure_spawn_surface(&g_player_x, &g_player_y, &g_player_z, 0);
    g_player_prev_x = g_player_x;
    g_player_prev_y = g_player_y;
    g_player_prev_z = g_player_z;
    g_player_on_ground = 1;
#else
    g_player_on_ground = 0;
#endif
    g_distance_walked = g_prev_distance_walked = 0.0f;
    g_limb_swing = g_prev_limb_swing = 0.0f;
    g_limb_swing_amount = g_prev_limb_swing_amount = 0.0f;
    g_camera_yaw = g_prev_camera_yaw = 0.0f;
    g_camera_pitch = g_prev_camera_pitch = 0.0f;
    g_render_arm_yaw = g_prev_render_arm_yaw = 0.0f;
    g_render_arm_pitch = g_prev_render_arm_pitch = 0.0f;
    g_player_was_in_water = 0;
    g_next_footstep_distance = 1.0f;
    g_hand_swing = g_prev_hand_swing = 0.0f;
    g_hand_swing_ticks = 0;
    g_hand_swing_active = 0;
    g_air_swing_consumed = 0;
    g_break_swing_holding = 0;
}

static void reset_flat_player_spawn(void) {
    float sx, sy, sz;
    flat_find_safe_spawn(&sx, &sy, &sz);
    reset_player_at_spawn(sx, sy, sz);
}




/* Local flowing and still liquids. */
static const int FLUID_DX[4] = {-1, 1, 0, 0};
static const int FLUID_DZ[4] = {0, 0, -1, 1};
#if defined(PEX_PLATFORM_PSP)
enum { FLUID_SIM_RADIUS = 8 };
enum { FLUID_VERTICAL_RADIUS = 18 };
#else
enum { FLUID_SIM_RADIUS = 16 };
enum { FLUID_VERTICAL_RADIUS = FLAT_WORLD_HEIGHT };
#endif
static int fluid_same_family(int id, int is_water) {
    if (!block_is_liquid(id)) return 0;
    return block_is_water(id) ? is_water : !is_water;
}

static int fluid_cell_replaceable(int id, int is_water) {
    if (id == 0) return 1;
    if (fluid_same_family(id, is_water)) return 0;
    if (block_is_lava(id)) return 0;
    return !block_material_blocks_liquid(id);
}

static int fluid_flow_cost(int x, int y, int z, int is_water, int dist, int skip_dir) {
    int best = 1000;
    for (int d = 0; d < 4; d++) {
        if ((d == 0 && skip_dir == 1) || (d == 1 && skip_dir == 0) ||
            (d == 2 && skip_dir == 3) || (d == 3 && skip_dir == 2)) continue;
        int nx = x + FLUID_DX[d], nz = z + FLUID_DZ[d];
        int n = flat_get_block(nx, y, nz);
        if (block_material_blocks_liquid(n)) continue;
        if (fluid_same_family(n, is_water) && flat_get_level(nx, y, nz) == 0) continue;
        int below = flat_get_block(nx, y - 1, nz);
        if (!block_material_blocks_liquid(below)) return dist;
        if (dist >= 4) continue;
        int c = fluid_flow_cost(nx, y, nz, is_water, dist + 1, d);
        if (c < best) best = c;
    }
    return best;
}

static void fluid_optimal_dirs(int x, int y, int z, int is_water, int out[4]) {
    int cost[4];
    int minc = 1000000;
    for (int d = 0; d < 4; d++) {
        out[d] = 0;
        int nx = x + FLUID_DX[d], nz = z + FLUID_DZ[d];
        int n = flat_get_block(nx, y, nz);
        if (block_material_blocks_liquid(n) ||
            (fluid_same_family(n, is_water) && flat_get_level(nx, y, nz) == 0)) {
            cost[d] = -1;
            continue;
        }
        int below = flat_get_block(nx, y - 1, nz);
        if (!block_material_blocks_liquid(below)) cost[d] = 0;
        else cost[d] = fluid_flow_cost(nx, y, nz, is_water, 1, d);
        if (cost[d] < minc) minc = cost[d];
    }
    for (int d = 0; d < 4; d++) if (cost[d] >= 0 && cost[d] == minc) out[d] = 1;
}

static int fluid_neighbor_min_level(int x, int y, int z, int is_water, int current_min, int *source_count) {
    int level = flat_get_level(x, y, z);
    if (!fluid_same_family(flat_get_block(x, y, z), is_water)) return current_min;
    if (level == 0 && source_count) (*source_count)++;
    if (level >= 8) level = 0;
    return (current_min >= 0 && level >= current_min) ? current_min : level;
}

static void fluid_spread_to(int x, int y, int z, int is_water, int level) {
    if (!fluid_cell_replaceable(flat_get_block(x, y, z), is_water)) return;
    int old = flat_get_block(x, y, z);
    if (old) {
        if (!is_water) fluid_fizz(x,y,z);
        else if (old!=BLOCK_SNOW_LAYER) drop_harvest_at(x,y,z,old,flat_get_meta(x,y,z),NULL);
    }
    flat_set_fluid(x,y,z,fluid_flow_id(is_water),level);
    wake_neighbor_liquids(x,y,z);
    if (old && !block_is_liquid(old))
        redstone_update_near(x,y,z);
}

static void fluid_set_still_if_stable(int x, int y, int z, int is_water, int level) {
    flat_set_fluid(x, y, z, fluid_still_id(is_water), level);
}

static int fluid_effective_level_at(int x, int y, int z, int is_water) {
    if (!fluid_same_family(flat_get_block(x, y, z), is_water)) return -1;
    int level = flat_get_level(x, y, z);
    if (level >= 8) level = 0;
    return level;
}

static int fluid_side_blocks_flow(int x, int y, int z) {
    int id = flat_get_block(x, y, z);
    if (block_is_liquid(id)) return 0;
    if (id == BLOCK_ICE) return 0;
    return block_material_blocks_liquid(id);
}

static void fluid_flow_vector_at(int x, int y, int z, int is_water, float *vx, float *vy, float *vz) {
    float ax = 0.0f, ay = 0.0f, az = 0.0f;
    int current = fluid_effective_level_at(x, y, z, is_water);
    if (current < 0) return;

    for (int d = 0; d < 4; d++) {
        int nx = x + FLUID_DX[d];
        int nz = z + FLUID_DZ[d];
        int nl = fluid_effective_level_at(nx, y, nz, is_water);
        if (nl < 0) {
            if (!block_material_blocks_liquid(flat_get_block(nx, y, nz))) {
                nl = fluid_effective_level_at(nx, y - 1, nz, is_water);
                if (nl >= 0) {
                    int diff = nl - (current - 8);
                    ax += (float)FLUID_DX[d] * (float)diff;
                    az += (float)FLUID_DZ[d] * (float)diff;
                }
            }
        } else {
            int diff = nl - current;
            ax += (float)FLUID_DX[d] * (float)diff;
            az += (float)FLUID_DZ[d] * (float)diff;
        }
    }

    if (flat_get_level(x, y, z) >= 8) {
        int edge =
            fluid_side_blocks_flow(x, y, z - 1) ||
            fluid_side_blocks_flow(x, y, z + 1) ||
            fluid_side_blocks_flow(x - 1, y, z) ||
            fluid_side_blocks_flow(x + 1, y, z) ||
            fluid_side_blocks_flow(x, y + 1, z - 1) ||
            fluid_side_blocks_flow(x, y + 1, z + 1) ||
            fluid_side_blocks_flow(x - 1, y + 1, z) ||
            fluid_side_blocks_flow(x + 1, y + 1, z);
        if (edge) {
            float len = sqrtf(ax * ax + ay * ay + az * az);
            if (len > 0.0001f) { ax /= len; ay /= len; az /= len; }
            ay -= 6.0f;
        }
    }

    float len = sqrtf(ax * ax + ay * ay + az * az);
    if (len > 0.0001f) {
        *vx += ax / len;
        *vy += ay / len;
        *vz += az / len;
    }
}

static float fluid_surface_y(int x, int y, int z, int water) {
    if (fluid_same_family(flat_get_block(x, y + 1, z), water)) return (float)y + 1.0f;
    return (float)y + 1.0f - fluid_decay_height(flat_get_level(x, y, z));
}

/* World material acceleration normalizes the sum once per body.
   A contact-only query must never apply a second impulse. */
static int entity_water_box(float min_x, float min_y, float min_z,
                            float max_x, float max_y, float max_z,
                            float *mx, float *my, float *mz) {
    int x0 = (int)floorf(min_x), x1 = (int)floorf(max_x + 1.0f);
    int y0 = (int)floorf(min_y), y1 = (int)floorf(max_y + 1.0f);
    int z0 = (int)floorf(min_z), z1 = (int)floorf(max_z + 1.0f);
    float vx = 0.0f, vy = 0.0f, vz = 0.0f;
    int touched = 0;
    for (int yy = y0; yy < y1; ++yy) for (int zz = z0; zz < z1; ++zz) for (int xx = x0; xx < x1; ++xx) {
        if (!fluid_same_family(flat_get_block(xx, yy, zz), 1)) continue;
        if (!mx) return 1;
        touched = 1;
        fluid_flow_vector_at(xx, yy, zz, 1, &vx, &vy, &vz);
    }
    float len = sqrtf(vx * vx + vy * vy + vz * vz);
    if (len > 0.0001f) {
        *mx += vx / len * 0.014f;
        *my += vy / len * 0.014f;
        *mz += vz / len * 0.014f;
    }
    return touched;
}

static int player_fluid_contact(int is_water, int apply_current) {
    /* nn.g_ contracts the body vertically by .4, then all faces by
       .001. xd compares the integer upper scan bound to the water level,
       so even shallow flowing cells count throughout this scan. */
    float inset = is_water ? .001f : .1f;
    float vertical = is_water ? .401f : .4f;
    float min_x = g_player_x - (.30f - inset), max_x = g_player_x + (.30f - inset);
    float min_y = g_player_y - 1.62f + vertical, max_y = g_player_y + .18f - vertical;
    float min_z = g_player_z - (.30f - inset), max_z = g_player_z + (.30f - inset);

    if (is_water) return entity_water_box(min_x,min_y,min_z,max_x,max_y,max_z,
        apply_current ? &g_player_motion_x : NULL, &g_player_motion_y, &g_player_motion_z);
    /* Lava checks material alone, with no current or surface test. */
    for (int y=(int)floorf(min_y);y<=(int)floorf(max_y);++y)
        for (int z=(int)floorf(min_z);z<=(int)floorf(max_z);++z)
            for (int x=(int)floorf(min_x);x<=(int)floorf(max_x);++x)
                if (block_is_lava(flat_get_block(x,y,z))) return 1;
    return 0;
}

static void update_liquids(void) {
#if defined(PEX_PLATFORM_PSP) && defined(PEX_PSP_MULTIPLAYER_ONLY) && PEX_PSP_MULTIPLAYER_ONLY
    /* Protocol 47 servers own fluid and random block simulation. Local ticking
       causes client/server divergence and retains a large fluid work array. */
    return;
#else
    /* Do not freeze liquid/block simulation just because far render-distance
       chunks are streaming in the background.  Only pause if terrain in the
       player's immediate neighborhood is still pending, where simulation would
       read missing/air chunks. */
    if (stream_generation_near_player_pending(2)) return;

    int range = active_world_sim_radius();
    if (range > FLUID_SIM_RADIUS) range = FLUID_SIM_RADIUS;

    int px = (int)floorf(g_player_x);
    int pz = (int)floorf(g_player_z);
    int min_x = px - range, max_x = px + range;
    int min_z = pz - range, max_z = pz + range;
    if (min_x < g_flat_world_origin_x + 1) min_x = g_flat_world_origin_x + 1;
    if (max_x >= g_flat_world_origin_x + FLAT_WORLD_SIZE - 1) max_x = g_flat_world_origin_x + FLAT_WORLD_SIZE - 2;
    if (min_z < g_flat_world_origin_z + 1) min_z = g_flat_world_origin_z + 1;
    if (max_z >= g_flat_world_origin_z + FLAT_WORLD_SIZE - 1) max_z = g_flat_world_origin_z + FLAT_WORLD_SIZE - 2;

    int moved = 0;
#if defined(PEX_PLATFORM_PSP)
    int changes_left = 8;
    int center_y = (int)floorf(g_player_y) - 1;
    int scan_y_max = center_y + FLUID_VERTICAL_RADIUS / 2;
    int scan_y_min = center_y - FLUID_VERTICAL_RADIUS;
    if (scan_y_max > FLAT_WORLD_Y_MAX - 1) scan_y_max = FLAT_WORLD_Y_MAX - 1;
    if (scan_y_min < FLAT_WORLD_Y_MIN + 1) scan_y_min = FLAT_WORLD_Y_MIN + 1;
#else
    int changes_left = MAX_WORLD_SIM_CHANGES_PER_TICK;
    int scan_y_max = FLAT_WORLD_Y_MAX - 1;
    int scan_y_min = FLAT_WORLD_Y_MIN + 1;
#endif

    /* Spread terrain discovery over 30 ticks instead of scanning the entire
       volume on the same frame as the lava and water updates. */
    for (int y=scan_y_max-g_ingame_ticks%30;y>=scan_y_min;y-=30)
        for (int z=min_z;z<=max_z;z++) for (int x=min_x;x<=max_x;x++) {
            int id=flat_get_block(x,y,z);
            if (id==BLOCK_FIRE) fire_schedule(x,y,z);
            if (block_is_flowing_liquid(id)) fluid_schedule(x,y,z,id);
        }

    FluidTickCell fluid_ticks[MAX_WORLD_SIM_CHANGES_PER_TICK];
    int fluid_tick_count=fluid_ready(fluid_ticks,changes_left,min_x,max_x,scan_y_min,scan_y_max,min_z,max_z);
    if (!fluid_tick_count) return;
    flat_begin_persistent_edit();
    /* Finish all directions for each cell before checking the budget. A cell
       that becomes still here may never be scheduled again. */
    for (int i = 0; i < fluid_tick_count; i++) {
        int x = fluid_ticks[i].x;
        int y = fluid_ticks[i].y;
        int z = fluid_ticks[i].z;
        int is_water = fluid_ticks[i].id==BLOCK_WATER;
        int id = flat_get_block(x, y, z);
        if (!block_is_flowing_liquid(id) || !fluid_same_family(id, is_water)) continue;

        if (changes_left<=0) {
            fluid_schedule_at(x,y,z,id,g_ingame_ticks+1);
            continue;
        }
        int decay = (is_water || g_current_dimension == -1) ? 1 : 2;

        fluid_check_for_harden(x, y, z);
        id = flat_get_block(x, y, z);
        if (!block_is_flowing_liquid(id) || !fluid_same_family(id, is_water)) continue;

        int level = flat_get_level(x, y, z);
        if (level > 0) {
            int source_count = 0;
            int min_level = -100;
            min_level = fluid_neighbor_min_level(x - 1, y, z, is_water, min_level, &source_count);
            min_level = fluid_neighbor_min_level(x + 1, y, z, is_water, min_level, &source_count);
            min_level = fluid_neighbor_min_level(x, y, z - 1, is_water, min_level, &source_count);
            min_level = fluid_neighbor_min_level(x, y, z + 1, is_water, min_level, &source_count);

            int new_level = min_level + decay;
            if (new_level >= 8 || min_level < 0) new_level = -1;

            if (fluid_same_family(flat_get_block(x, y + 1, z), is_water)) {
                int above_level = flat_get_level(x, y + 1, z);
                new_level = (above_level >= 8) ? above_level : above_level + 8;
            }

            if (source_count >= 2 && is_water) {
                int source_below = flat_get_block(x, y - 1, z);
                if (block_material_blocks_liquid(source_below) ||
                    (block_is_water(source_below) && flat_get_level(x, y - 1, z) == 0)) {
                    new_level = 0;
                }
            }

            /* Receding shallow lava usually holds its level for another tick. */
            if (!is_water && level<8 && new_level>level && new_level<8 && rand()%4!=0) {
                fluid_schedule(x,y,z,id);
            } else if (new_level != level) {
                if (new_level < 0) {
                    flat_set_block(x, y, z, 0);
                    moved = 1;
                    changes_left--;
                    continue;
                }
                flat_set_fluid(x, y, z, fluid_flow_id(is_water), new_level);
                if (!fluid_same_family(flat_get_block(x, y, z), is_water)) continue;
                wake_neighbor_liquids(x, y, z);
                level = new_level;
                moved = 1;
                changes_left--;
            } else {
                fluid_set_still_if_stable(x, y, z, is_water, level);
                moved = 1;
                changes_left--;
            }
        } else {
            fluid_set_still_if_stable(x, y, z, is_water, level);
            moved = 1;
            changes_left--;
        }

        int below = flat_get_block(x, y - 1, z);
        if (!is_water && block_is_water(below)) {
            flat_set_block(x, y - 1, z, BLOCK_STONE);
            fluid_fizz(x,y-1,z);
            changes_left--;
            continue;
        }
        if (fluid_cell_replaceable(below, is_water)) {
            int fall_level = (level >= 8) ? level : level + 8;
            fluid_spread_to(x, y - 1, z, is_water, fall_level);
            moved = 1; changes_left--;
            continue;
        }

        int spread_level = level + decay;
        if (level >= 8) spread_level = 1;
        if (spread_level >= 8) continue;
        if (level != 0 && !block_material_blocks_liquid(below)) continue;

        int dirs[4];
        fluid_optimal_dirs(x, y, z, is_water, dirs);
        for (int d = 0; d < 4; d++) {
            if (!dirs[d]) continue;
            int nx = x + FLUID_DX[d], nz = z + FLUID_DZ[d];
            if (!fluid_cell_replaceable(flat_get_block(nx, y, nz), is_water)) continue;
            fluid_spread_to(nx, y, nz, is_water, spread_level);
            moved = 1; changes_left--;
        }
    }

    flat_end_persistent_edit();
    (void)moved;
#endif

}


static void stream_generation_queue_clear(void) {
    g_stream_gen_queue_count = 0;
    g_stream_gen_queue_index = 0;
    g_stream_gen_queue_installed_count = 0;
    g_stream_generation_keep_completed = 0;
    g_stream_generation_epoch++;
    if (g_stream_generation_epoch <= 0) g_stream_generation_epoch = 1;
}

/* Dedicated Java-style light propagation service.  Java 1.2.5 keeps light
   propagation out of renderer rebuild logic (World.updateLightByType marks and
   fixes light, RenderGlobal/WorldRenderer rebuilds geometry afterward).  The C
   port used to run full pending propagation from the same streaming service that
   feeds chunk generation; that could block visible chunk installs and left the
   user seeing holes while a torch/skylight region was being repaired. */
static CRITICAL_SECTION g_flat_lighting_worker_cs;
static int g_flat_lighting_worker_initialized = 0;
static volatile LONG g_flat_lighting_worker_stop = 0;
static int g_flat_lighting_worker_busy = 0;
static HANDLE g_flat_lighting_worker_event = NULL;
#if defined(PEX_PLATFORM_PSP) || defined(PEX_PLATFORM_WII) || defined(PEX_PLATFORM_WASM)
#define FLAT_LIGHTING_WORKER_COUNT 0
#else
#define FLAT_LIGHTING_WORKER_COUNT 2
#endif
static HANDLE g_flat_lighting_worker_threads[FLAT_LIGHTING_WORKER_COUNT > 0 ? FLAT_LIGHTING_WORKER_COUNT : 1];
static int g_flat_lighting_worker_thread_count = 0;

static DWORD WINAPI flat_lighting_worker_proc(LPVOID unused) {
    (void)unused;
    g_pex_profile_thread_role = PEX_PROFILE_ROLE_ASYNC_STREAM;
    for (;;) {
        /* Use a bounded wait so every worker observes the stop flag even when the
           auto-reset event wakes only one waiter during shutdown. */
        WaitForSingleObject(g_flat_lighting_worker_event, 100);
        for (;;) {
            int stop = 0;
            EnterCriticalSection(&g_flat_lighting_worker_cs);
            stop = g_flat_lighting_worker_stop;
            if (!stop) g_flat_lighting_worker_busy++;
            LeaveCriticalSection(&g_flat_lighting_worker_cs);
            if (stop) break;

            if (g_stream_remap_in_progress) {
                Sleep(1);
                if (!flat_lighting_pending_dirty()) break;
                continue;
            }

            int before_pending = flat_lighting_pending_dirty();
            double light_worker_start = now_seconds();
            flat_flush_pending_lighting();
            if (before_pending) {
                double light_ms = (now_seconds() - light_worker_start) * 1000.0;
                if (light_ms < 0.0) light_ms = 0.0;
                g_prof_light_worker_last_ms = light_ms;
                if (g_prof_light_worker_samples <= 0) g_prof_light_worker_avg_ms = light_ms;
                else g_prof_light_worker_avg_ms = g_prof_light_worker_avg_ms * 0.90 + light_ms * 0.10;
                g_prof_light_worker_samples++;
            }
            /* Multiple edit/repair regions can be pending after rapid placement.
               Yield between exact-light regions so the render/game thread wins
               scheduling even on two-core machines. */
            if (flat_lighting_pending_dirty()) Sleep(0);
            if (!before_pending || !flat_lighting_pending_dirty()) break;
        }
        EnterCriticalSection(&g_flat_lighting_worker_cs);
        if (!g_flat_lighting_worker_stop && g_flat_lighting_worker_busy > 0) g_flat_lighting_worker_busy--;
        LeaveCriticalSection(&g_flat_lighting_worker_cs);

        EnterCriticalSection(&g_flat_lighting_worker_cs);
        int stop = g_flat_lighting_worker_stop;
        LeaveCriticalSection(&g_flat_lighting_worker_cs);
        if (stop) break;
    }
    EnterCriticalSection(&g_flat_lighting_worker_cs);
    if (g_flat_lighting_worker_busy > 0) g_flat_lighting_worker_busy--;
    LeaveCriticalSection(&g_flat_lighting_worker_cs);
    return 0;
}

static void flat_lighting_worker_ensure(void) {
#if defined(PEX_PLATFORM_PSP) || defined(PEX_PLATFORM_WII) || defined(PEX_PLATFORM_WASM)
    return;
#else
    if (g_flat_lighting_worker_initialized) return;
    flat_light_dirty_lock();
    /* This lock is shared by both lighting workers.  Initialize it on the
       single caller thread before either worker can race through the lazy
       initializer. */
    flat_light_commit_lock_ensure();
    InitializeCriticalSection(&g_flat_lighting_worker_cs);
    g_flat_lighting_worker_stop = 0;
    g_flat_lighting_worker_busy = 0;
    g_flat_lighting_worker_event = CreateEventA(NULL, FALSE, FALSE, NULL);
    g_flat_lighting_worker_thread_count = 0;
    if (g_flat_lighting_worker_event) {
        for (int i = 0; i < FLAT_LIGHTING_WORKER_COUNT; ++i) {
            g_flat_lighting_worker_threads[i] = CreateThread(NULL, 0x200000, flat_lighting_worker_proc, NULL, 0, NULL);
            if (g_flat_lighting_worker_threads[i]) {
                SetThreadPriority(g_flat_lighting_worker_threads[i], THREAD_PRIORITY_BELOW_NORMAL);
                g_flat_lighting_worker_thread_count++;
            }
        }
        if (g_flat_lighting_worker_thread_count > 0) pex_logf("lighting workers started count=%d", g_flat_lighting_worker_thread_count);
    }
    g_flat_lighting_worker_initialized = 1;
#endif
}

static void flat_lighting_worker_wake(void) {
#if defined(PEX_PLATFORM_PSP) || defined(PEX_PLATFORM_WII) || defined(PEX_PLATFORM_WASM)
    return;
#else
    flat_lighting_worker_ensure();
    if (g_flat_lighting_worker_event && g_flat_lighting_worker_thread_count > 0) {
        for (int i = 0; i < g_flat_lighting_worker_thread_count; ++i) SetEvent(g_flat_lighting_worker_event);
    }
#endif
}

static void flat_lighting_worker_request_stop(void) {
#if defined(PEX_PLATFORM_PSP) || defined(PEX_PLATFORM_WII) || defined(PEX_PLATFORM_WASM)
    return;
#else
    if (!g_flat_lighting_worker_initialized) return;
    InterlockedExchange(&g_flat_lighting_worker_stop, 1);
    if (g_flat_lighting_worker_event) {
        for (int i = 0; i < g_flat_lighting_worker_thread_count; ++i) SetEvent(g_flat_lighting_worker_event);
    }
#endif
}

static void flat_lighting_worker_shutdown(void) {
#if defined(PEX_PLATFORM_PSP) || defined(PEX_PLATFORM_WII) || defined(PEX_PLATFORM_WASM)
    return;
#else
    if (!g_flat_lighting_worker_initialized) return;
    flat_lighting_worker_request_stop();
    for (int i = 0; i < g_flat_lighting_worker_thread_count; ++i) {
        if (g_flat_lighting_worker_threads[i]) {
            WaitForSingleObject(g_flat_lighting_worker_threads[i], INFINITE);
            CloseHandle(g_flat_lighting_worker_threads[i]);
            g_flat_lighting_worker_threads[i] = NULL;
        }
    }
    g_flat_lighting_worker_thread_count = 0;
    if (g_flat_lighting_worker_event) {
        CloseHandle(g_flat_lighting_worker_event);
        g_flat_lighting_worker_event = NULL;
    }
    DeleteCriticalSection(&g_flat_lighting_worker_cs);
    /* g_flat_light_commit_cs is shared with non-lighting paths.  It is
       destroyed only after simulation, streaming, lighting, and mesh workers
       have all stopped (world_stream_shared_locks_shutdown). */
    g_flat_lighting_worker_initialized = 0;
    g_flat_lighting_worker_stop = 0;
    g_flat_lighting_worker_busy = 0;
    pex_logf("lighting worker stopped");
#endif
}

/* Exact seed terrain generation runs on worker threads.  The main/game/render
   thread never performs the expensive Beta 3x3 canvas generation while walking;
   it only installs completed chunk buffers.  Desktop uses a small CPU-aware pool
   so the 49-chunk spawn preload does not crawl one chunk at a time, while PSP/Wii
   keep their conservative cooperative/single-worker paths. */
typedef struct StreamAsyncJob {
    int cx, cz;
    int type;
    int dimension;
    int epoch;
    long long seed;
    char world_dir[MAX_PATHBUF];
} StreamAsyncJob;

typedef struct StreamAsyncResult {
    int cx, cz;
    int epoch;
    unsigned char *buf;
    unsigned char *meta;
    unsigned char *sky;
    unsigned char *blocklight;
} StreamAsyncResult;

#if defined(PEX_PLATFORM_PSP) && defined(PEX_PSP_MULTIPLAYER_ONLY) && PEX_PSP_MULTIPLAYER_ONLY
/* Server chunks are authoritative in the PSP client. Keep only tiny inert
   queues for shared streaming code and never reserve desktop generator rings. */
#define STREAM_ASYNC_MAX_WORKERS 1
#define STREAM_ASYNC_JOB_RING 2
#define STREAM_ASYNC_RESULT_RING 2
#else
#define STREAM_ASYNC_MAX_WORKERS 4
#define STREAM_ASYNC_JOB_RING 128
#define STREAM_ASYNC_RESULT_RING 128
#endif

static CRITICAL_SECTION g_stream_async_cs;
static int g_stream_async_initialized = 0;
static HANDLE g_stream_async_event = NULL;
static HANDLE g_stream_async_threads[STREAM_ASYNC_MAX_WORKERS];
static int g_stream_async_worker_count = 0;
static volatile LONG g_stream_async_stop = 0;
static int g_stream_async_active_count = 0;
static StreamAsyncJob g_stream_async_jobs[STREAM_ASYNC_JOB_RING];
static int g_stream_async_job_head = 0, g_stream_async_job_tail = 0, g_stream_async_job_count = 0;
static StreamAsyncResult g_stream_async_results[STREAM_ASYNC_RESULT_RING];
static int g_stream_async_result_head = 0, g_stream_async_result_tail = 0, g_stream_async_result_count = 0;

static void stream_async_free_result_payload(StreamAsyncResult *r) {
    if (!r) return;
    free(r->buf);
    free(r->meta);
    free(r->sky);
    free(r->blocklight);
    memset(r, 0, sizeof(*r));
}

static void stream_async_reset_event(HANDLE h) {
#if defined(_WIN32)
    if (h) ResetEvent(h);
#elif defined(PEX_PLATFORM_PSP)
    if (h && h->kind == PEX_HANDLE_EVENT) {
        SceUInt t = 0;
        while (sceKernelWaitSema(h->uid, 1, &t) >= 0) { t = 0; }
        h->signaled = 0;
    }
#elif defined(PEX_PLATFORM_WASM)
    /* No worker waits on this cooperative browser target. */
    if (h && h->kind == PEX_HANDLE_EVENT) h->signaled = 0;
#else
    if (h && h->kind == PEX_HANDLE_EVENT) {
        pthread_mutex_lock(&h->mutex);
        h->signaled = 0;
        pthread_mutex_unlock(&h->mutex);
    }
#endif
}

static int stream_async_cpu_count(void) {
#if defined(_WIN32)
    SYSTEM_INFO si;
    memset(&si, 0, sizeof(si));
    GetSystemInfo(&si);
    if (si.dwNumberOfProcessors > 0) return (int)si.dwNumberOfProcessors;
#elif !defined(PEX_PLATFORM_PSP) && !defined(PEX_PLATFORM_WII)
# ifdef _SC_NPROCESSORS_ONLN
    long n = sysconf(_SC_NPROCESSORS_ONLN);
    if (n > 0 && n < 128) return (int)n;
# endif
#endif
    return 2;
}

static int stream_async_choose_worker_count(void) {
#if defined(PEX_PLATFORM_PSP) || defined(PEX_PLATFORM_WII)
    return 1;
#else
    int cpu = stream_async_cpu_count();
    if (cpu <= 2) return 1;
    if (cpu <= 4) return 2;
    if (cpu <= 8) return 3;
    return 4;
#endif
}

static int stream_async_pop_job(StreamAsyncJob *job) {
    int have = 0;
    EnterCriticalSection(&g_stream_async_cs);
    if (!g_stream_async_stop && g_stream_async_job_count > 0) {
        if (job) *job = g_stream_async_jobs[g_stream_async_job_head];
        memset(&g_stream_async_jobs[g_stream_async_job_head], 0, sizeof(g_stream_async_jobs[0]));
        g_stream_async_job_head = (g_stream_async_job_head + 1) % STREAM_ASYNC_JOB_RING;
        g_stream_async_job_count--;
        g_stream_async_active_count++;
        have = 1;
    } else if (!g_stream_async_stop) {
        stream_async_reset_event(g_stream_async_event);
    }
    LeaveCriticalSection(&g_stream_async_cs);
    return have;
}

static int stream_async_push_result(StreamAsyncResult *r) {
    for (;;) {
        int stop = 0;
        EnterCriticalSection(&g_stream_async_cs);
        stop = g_stream_async_stop;
        if (!stop && g_stream_async_result_count < STREAM_ASYNC_RESULT_RING) {
            g_stream_async_results[g_stream_async_result_tail] = *r;
            memset(r, 0, sizeof(*r));
            g_stream_async_result_tail = (g_stream_async_result_tail + 1) % STREAM_ASYNC_RESULT_RING;
            g_stream_async_result_count++;
            g_stream_async_active_count--;
            LeaveCriticalSection(&g_stream_async_cs);
            return 1;
        }
        if (stop) {
            if (g_stream_async_active_count > 0) g_stream_async_active_count--;
            LeaveCriticalSection(&g_stream_async_cs);
            return 0;
        }
        LeaveCriticalSection(&g_stream_async_cs);
        Sleep(1);
    }
}

static DWORD WINAPI stream_async_worker_proc(LPVOID unused) {
    (void)unused;
    DimensionTerrain *dimension_terrain = NULL;
    TerrainProvider *worker_tp = NULL;
    int worker_tp_valid = 0;
    long long worker_tp_seed = 0;

    for (;;) {
        StreamAsyncJob job;
        memset(&job, 0, sizeof(job));
        if (!stream_async_pop_job(&job)) {
            EnterCriticalSection(&g_stream_async_cs);
            int stop = g_stream_async_stop;
            LeaveCriticalSection(&g_stream_async_cs);
            if (stop) break;
            WaitForSingleObject(g_stream_async_event, INFINITE);
            continue;
        }

        StreamAsyncResult r;
        memset(&r, 0, sizeof(r));
        r.cx = job.cx;
        r.cz = job.cz;
        r.epoch = job.epoch;
        r.buf = (unsigned char*)malloc(FLAT_CHUNK_BLOCK_COUNT);
        r.meta = (unsigned char*)calloc(FLAT_CHUNK_BLOCK_COUNT, 1);
        r.sky = (unsigned char*)malloc(FLAT_CHUNK_BLOCK_COUNT);
        r.blocklight = (unsigned char*)malloc(FLAT_CHUNK_BLOCK_COUNT);

        double terrain_ms = 0.0, delta_ms = 0.0, light_ms = 0.0;
        if (r.buf && r.meta && r.sky && r.blocklight) {
            TerrainProvider *reuse = NULL;
            if (job.type != 0 && job.dimension == PEX_DIM_OVERWORLD) {
                if (!worker_tp_valid || worker_tp_seed != job.seed || worker_tp->javaTerrain != g_java_terrain) {
                    if (worker_tp_valid && worker_tp) {
                        terrain_provider_free(worker_tp);
                        free(worker_tp);
                        worker_tp = NULL;
                    }
                    worker_tp = (TerrainProvider*)calloc(1, sizeof(*worker_tp));
                    if (worker_tp) {
                        terrain_provider_init(worker_tp, (int64_t)job.seed);
                        worker_tp_seed = job.seed;
                        worker_tp_valid = 1;
                    } else {
                        worker_tp_valid = 0;
                    }
                }
                reuse = worker_tp_valid ? worker_tp : NULL;
            }
            double t0 = now_seconds();
            int other_dimension = job.dimension == PEX_DIM_NETHER || job.dimension == PEX_DIM_END;
            if (other_dimension && !dimension_terrain)
                dimension_terrain = (DimensionTerrain *)calloc(1, sizeof(*dimension_terrain));
            if (other_dimension && dimension_terrain)
                dimension_terrain_chunk(dimension_terrain, job.seed, job.dimension, job.cx, job.cz, r.buf, r.meta);
            else
                flat_generate_chunk_base_with_meta(job.cx, job.cz, r.buf, r.meta, job.type, job.seed, reuse, job.dimension);
            double t1 = now_seconds();
            flat_load_chunk_delta_for_dimension_dir(job.world_dir, job.dimension, job.cx, job.cz, r.buf, r.meta);
            double t2 = now_seconds();
            flat_compute_chunk_light(r.buf, r.sky, r.blocklight, job.dimension);
            double t3 = now_seconds();
            terrain_ms = (t1 - t0) * 1000.0;
            delta_ms = (t2 - t1) * 1000.0;
            light_ms = (t3 - t2) * 1000.0;
            g_prof_stream_worker_terrain_ms = terrain_ms;
            g_prof_stream_worker_delta_ms = delta_ms;
            g_prof_stream_worker_light_ms = light_ms;
            g_prof_stream_worker_last_cx = job.cx;
            g_prof_stream_worker_last_cz = job.cz;
        } else {
            stream_async_free_result_payload(&r);
        }

        if (!r.buf) {
            EnterCriticalSection(&g_stream_async_cs);
            if (g_stream_async_active_count > 0) g_stream_async_active_count--;
            LeaveCriticalSection(&g_stream_async_cs);
            stream_async_free_result_payload(&r);
            continue;
        }
        double push_t0 = now_seconds();
        if (!stream_async_push_result(&r)) {
            stream_async_free_result_payload(&r);
        }
        g_prof_stream_worker_push_wait_ms = (now_seconds() - push_t0) * 1000.0;
    }

    if (dimension_terrain) {
        dimension_terrain_reset(dimension_terrain);
        free(dimension_terrain);
    }
    if (worker_tp_valid && worker_tp) {
        terrain_provider_free(worker_tp);
        free(worker_tp);
    }
    return 0;
}

static void stream_async_init(void) {
    if (g_stream_async_initialized) return;
#if defined(PEX_PLATFORM_WII) || defined(PEX_PLATFORM_WASM)
    /* Keep the first Wii port and browser build single-threaded.  The Win32-shaped pthread shim
       and libogc/Dolphin thread scheduling made world generation crash with
       unknown-pointer exceptions.  The cooperative fallback still generates one
       chunk per tick, just without a worker thread touching worldgen/heap data. */
    g_stream_async_event = NULL;
    g_stream_async_worker_count = 0;
    g_stream_async_initialized = 1;
    #if defined(PEX_PLATFORM_WII)
    wii_debug_logf("stream async disabled on Wii; using cooperative generation");
#else
    pex_logf("stream async disabled on WASM; using cooperative generation");
#endif
    return;
#endif
#if defined(PEX_PLATFORM_PSP) && !(defined(PEX_PSP_REAL_BETA_GEN) && PEX_PSP_REAL_BETA_GEN)
    /* Safe PSP terrain uses cooperative generation.  Real Beta mode keeps the
       worker path so the 3x3 canvas generator does not run inside the frame. */
    g_stream_async_event = NULL;
    g_stream_async_worker_count = 0;
    g_stream_async_initialized = 1;
    return;
#endif

    InitializeCriticalSection(&g_stream_async_cs);
    g_stream_async_event = CreateEventA(NULL, TRUE, FALSE, NULL);
    g_stream_async_stop = 0;
    g_stream_async_active_count = 0;
    g_stream_async_job_head = g_stream_async_job_tail = g_stream_async_job_count = 0;
    g_stream_async_result_head = g_stream_async_result_tail = g_stream_async_result_count = 0;
    memset(g_stream_async_threads, 0, sizeof(g_stream_async_threads));

    int desired = stream_async_choose_worker_count();
#if defined(PEX_PLATFORM_PSP)
    if (desired > 1) desired = 1;
#endif
    if (desired > STREAM_ASYNC_MAX_WORKERS) desired = STREAM_ASYNC_MAX_WORKERS;
    for (int i = 0; i < desired; ++i) {
#if defined(PEX_PLATFORM_PSP)
        g_stream_async_threads[i] = CreateThread(NULL, 0x40000, stream_async_worker_proc, NULL, 0, NULL);
#else
        g_stream_async_threads[i] = CreateThread(NULL, 0x400000, stream_async_worker_proc, NULL, 0, NULL);
#endif
        if (g_stream_async_threads[i]) {
#if defined(PEX_PLATFORM_PSP)
            SetThreadPriority(g_stream_async_threads[i], THREAD_PRIORITY_NORMAL);
#else
            SetThreadPriority(g_stream_async_threads[i], THREAD_PRIORITY_BELOW_NORMAL);
#endif
            g_stream_async_worker_count++;
        }
    }
    if (g_stream_async_worker_count > 0) {
        pex_logf("stream async worker pool started workers=%d", g_stream_async_worker_count);
    } else {
        CloseHandle(g_stream_async_event);
        g_stream_async_event = NULL;
        pex_logf("stream async worker pool failed to start; using cooperative streaming");
    }
    g_stream_async_initialized = 1;
}

static int stream_async_pending(void) {
    if (world_quit_is_active()) return 0;
#if defined(PEX_PLATFORM_WII)
    return 0;
#endif
    if (!g_stream_async_initialized) return 0;
#if defined(PEX_PLATFORM_PSP) && !(defined(PEX_PSP_REAL_BETA_GEN) && PEX_PSP_REAL_BETA_GEN)
    if (!g_stream_async_event || g_stream_async_worker_count <= 0) return 0;
#endif
    if (!g_stream_async_event || g_stream_async_worker_count <= 0) return 0;
    int pending = 0;
    EnterCriticalSection(&g_stream_async_cs);
    pending = g_stream_async_job_count || g_stream_async_active_count || g_stream_async_result_count;
    LeaveCriticalSection(&g_stream_async_cs);
    return pending;
}

static void stream_async_submit_next(void) {
    stream_async_init();
    if (!g_stream_async_event || g_stream_async_worker_count <= 0) return;

    int submitted = 0;
    int result_backlog = 0;
    EnterCriticalSection(&g_stream_async_cs);
    result_backlog = g_stream_async_result_count;
    LeaveCriticalSection(&g_stream_async_cs);
    /* Runtime streaming should keep workers fed, but not keep creating completed
       results faster than the world can commit them.  The user's log showed
       jobs/results piled up (results=61) while terrain generation itself was not
       the long phase.  Back-pressure on result backlog prevents invisible chunks
       from accumulating behind commit/mesh work. */
    int job_backlog_limit = g_stream_generation_keep_completed ? STREAM_ASYNC_JOB_RING : g_stream_async_worker_count * 8;
    if (!g_stream_generation_keep_completed && result_backlog >= 32) job_backlog_limit = g_stream_async_worker_count;
    if (job_backlog_limit < g_stream_async_worker_count * 2) job_backlog_limit = g_stream_async_worker_count * 2;
    if (job_backlog_limit > STREAM_ASYNC_JOB_RING) job_backlog_limit = STREAM_ASYNC_JOB_RING;
    EnterCriticalSection(&g_stream_async_cs);
    while (!g_stream_async_stop &&
           g_stream_gen_queue_index < g_stream_gen_queue_count &&
           g_stream_async_job_count < STREAM_ASYNC_JOB_RING &&
           g_stream_async_job_count < job_backlog_limit) {
        int queue_i = g_stream_gen_queue_index++;
        int wcx = g_stream_gen_queue_cx[queue_i];
        int wcz = g_stream_gen_queue_cz[queue_i];

        /* A moving player can make an unsubmitted background entry obsolete.
           Skip it before worker submission rather than spending generation time
           on a chunk that can no longer install into the active cache. */
        if (!stream_world_chunk_in_window(wcx, wcz, g_flat_world_origin_x, g_flat_world_origin_z)) {
            g_stream_gen_queue_cx[queue_i] = 0x7fffffff;
            g_stream_gen_queue_cz[queue_i] = 0x7fffffff;
            continue;
        }
        int lcx = stream_local_chunk_x(wcx);
        int lcz = stream_local_chunk_z(wcz);
        if (flat_local_chunk_valid(lcx, lcz) &&
            g_flat_world_chunk_generated[lcz][lcx] &&
            g_flat_chunk_world_cx[lcz][lcx] == wcx &&
            g_flat_chunk_world_cz[lcz][lcx] == wcz) {
            g_stream_gen_queue_cx[queue_i] = 0x7fffffff;
            g_stream_gen_queue_cz[queue_i] = 0x7fffffff;
            continue;
        }

        StreamAsyncJob *job = &g_stream_async_jobs[g_stream_async_job_tail];
        memset(job, 0, sizeof(*job));
        job->cx = wcx;
        job->cz = wcz;
        job->type = g_world_type;
        job->dimension = g_current_dimension;
        job->seed = g_world_seed;
        job->epoch = g_stream_generation_epoch;
        snprintf(job->world_dir, sizeof(job->world_dir), "%s", g_loaded_world_dir);
        g_stream_async_job_tail = (g_stream_async_job_tail + 1) % STREAM_ASYNC_JOB_RING;
        g_stream_async_job_count++;
        submitted++;
    }
    LeaveCriticalSection(&g_stream_async_cs);

    if (submitted > 0) SetEvent(g_stream_async_event);
}

static int stream_async_install_ready(int max_install) {
    int installed = 0;
    double install_total_t0 = now_seconds();
    double install_deadline = install_total_t0 + (g_stream_generation_keep_completed ? 0.050 : 0.010);
    double last_one_ms = 0.0;
    while (installed < max_install) {
        StreamAsyncResult r;
        memset(&r, 0, sizeof(r));

        EnterCriticalSection(&g_stream_async_cs);
        if (g_stream_async_result_count > 0) {
            r = g_stream_async_results[g_stream_async_result_head];
            memset(&g_stream_async_results[g_stream_async_result_head], 0, sizeof(g_stream_async_results[0]));
            g_stream_async_result_head = (g_stream_async_result_head + 1) % STREAM_ASYNC_RESULT_RING;
            g_stream_async_result_count--;
        }
        LeaveCriticalSection(&g_stream_async_cs);

        if (!r.buf) break;

        if (r.epoch == g_stream_generation_epoch &&
            stream_world_chunk_in_window(r.cx, r.cz, g_flat_world_origin_x, g_flat_world_origin_z)) {
            double one_t0 = now_seconds();
            g_copy_chunk_skip_main_light = (r.sky && r.blocklight) ? 1 : 0;
            flat_copy_chunk_buffers(r.cx, r.cz, r.buf, r.meta);
            g_copy_chunk_skip_main_light = 0;
            if (r.sky && r.blocklight) flat_copy_light_buffers_to_world(r.cx, r.cz, r.sky, r.blocklight);
            stream_mark_chunk_generated(stream_local_chunk_x(r.cx), stream_local_chunk_z(r.cz));
            g_stream_gen_queue_installed_count++;
            installed++;
            last_one_ms = (now_seconds() - one_t0) * 1000.0;
        }

        stream_async_free_result_payload(&r);
        if (installed > 0 && now_seconds() >= install_deadline) break;
    }
    g_prof_stream_service_install_ms = (now_seconds() - install_total_t0) * 1000.0;
    g_prof_stream_service_installs = installed;
    g_prof_stream_install_one_ms = last_one_ms;
    return installed;
}

static void stream_async_request_stop(void) {
#if defined(PEX_PLATFORM_WII)
    return;
#else
    if (!g_stream_async_initialized) return;
    InterlockedExchange(&g_stream_async_stop, 1);
    if (g_stream_async_event) SetEvent(g_stream_async_event);
    for (int i = 0; i < g_stream_async_worker_count && i < STREAM_ASYNC_MAX_WORKERS; ++i) {
        if (g_stream_async_threads[i]) SetThreadPriority(g_stream_async_threads[i], THREAD_PRIORITY_BELOW_NORMAL);
    }
#endif
}

static void stream_async_shutdown(void) {
#if defined(PEX_PLATFORM_WII)
    g_stream_async_initialized = 0;
    return;
#else
    if (!g_stream_async_initialized) return;

#if defined(PEX_PLATFORM_PSP) && !(defined(PEX_PSP_REAL_BETA_GEN) && PEX_PSP_REAL_BETA_GEN)
    g_stream_async_initialized = 0;
    return;
#else
    stream_async_request_stop();
    if (g_stream_async_event || g_stream_async_worker_count > 0) {
        EnterCriticalSection(&g_stream_async_cs);
        /* Queued jobs have no world to publish into during process shutdown. */
        g_stream_async_job_head = g_stream_async_job_tail = g_stream_async_job_count = 0;
        LeaveCriticalSection(&g_stream_async_cs);
    }

    for (int i = 0; i < STREAM_ASYNC_MAX_WORKERS; ++i) {
        if (g_stream_async_threads[i]) {
            WaitForSingleObject(g_stream_async_threads[i], INFINITE);
            CloseHandle(g_stream_async_threads[i]);
            g_stream_async_threads[i] = NULL;
        }
    }
    g_stream_async_worker_count = 0;

    EnterCriticalSection(&g_stream_async_cs);
    for (int i = 0; i < STREAM_ASYNC_RESULT_RING; ++i) {
        stream_async_free_result_payload(&g_stream_async_results[i]);
    }
    memset(g_stream_async_jobs, 0, sizeof(g_stream_async_jobs));
    g_stream_async_job_head = g_stream_async_job_tail = g_stream_async_job_count = 0;
    g_stream_async_result_head = g_stream_async_result_tail = g_stream_async_result_count = 0;
    g_stream_async_active_count = 0;
    LeaveCriticalSection(&g_stream_async_cs);

    if (g_stream_async_event) {
        CloseHandle(g_stream_async_event);
        g_stream_async_event = NULL;
    }
    DeleteCriticalSection(&g_stream_async_cs);
    g_stream_async_initialized = 0;
    g_stream_async_stop = 0;
    pex_logf("stream async worker pool stopped");
#endif
#endif
}

static int stream_generation_active(void) {
    int queued = g_stream_gen_queue_count - g_stream_gen_queue_index;
    if (queued < 0) queued = 0;
    int async = stream_async_pending() ? 1 : 0;
    int batching = g_stream_initial_batch_running ? 1 : 0;
    g_prof_stream_pending_last = queued + async + batching;
    return queued > 0 || async || batching;
}

static int stream_generation_near_player_pending(int radius) {
    if (radius < 0) radius = 0;
    if (!stream_generation_active()) return 0;
    if (g_stream_initial_batch_running || g_stream_generation_keep_completed) return 1;

    int pcx = floor_div16((int)floorf(g_player_x));
    int pcz = floor_div16((int)floorf(g_player_z));
    /* Submitted jobs remain in the prefix of the queue until the whole batch
       drains.  Scan that prefix too; checking only the unsubmitted tail made
       collision/suffocation logic believe a nearby chunk was no longer pending
       as soon as a worker picked it up. */
    for (int i = 0; i < g_stream_gen_queue_count; ++i) {
        if (g_stream_gen_queue_cx[i] == 0x7fffffff) continue;
        int lcx = stream_local_chunk_x(g_stream_gen_queue_cx[i]);
        int lcz = stream_local_chunk_z(g_stream_gen_queue_cz[i]);
        if (flat_local_chunk_valid(lcx, lcz) && g_flat_world_chunk_generated[lcz][lcx]) continue;
        int dx = g_stream_gen_queue_cx[i] - pcx;
        int dz = g_stream_gen_queue_cz[i] - pcz;
        if (dx < 0) dx = -dx;
        if (dz < 0) dz = -dz;
        if (dx <= radius && dz <= radius) return 1;
    }
    return 0;
}

static int stream_world_chunk_in_window(int wcx, int wcz, int origin_x, int origin_z) {
    int wx0 = wcx * FLAT_RENDER_CHUNK;
    int wz0 = wcz * FLAT_RENDER_CHUNK;
    return wx0 >= origin_x && wz0 >= origin_z &&
           wx0 + FLAT_RENDER_CHUNK <= origin_x + FLAT_WORLD_SIZE &&
           wz0 + FLAT_RENDER_CHUNK <= origin_z + FLAT_WORLD_SIZE;
}

static PexRendererBackend *stream_direct_mesh_backend(void) {
#if defined(PEX_PLATFORM_WII)
    return wii_gx_get_backend();
#else
    if (g_runtime_renderer_backend == RENDERER_D3D9) return renderer_d3d9_get_backend();
    if (g_runtime_renderer_backend == RENDERER_D3D11) return renderer_d3d11_get_backend();
    return NULL;
#endif
}

static void stream_destroy_mesh_handle(unsigned int h) {
    (void)h;
    /* World streaming now runs off the game/render thread.  Do not destroy GPU
       mesh handles from the streaming service thread; the remap path reuses or
       invalidates the section slots and lets the normal render-owned rebuild path
       replace live handles safely. */
}

static void stream_remap_render_chunks(int old_origin_x, int old_origin_z,
                                                    int new_origin_x, int new_origin_z) {
    pex_logf_trace("chunk render remap origin old=%d,%d new=%d,%d", old_origin_x, old_origin_z, new_origin_x, new_origin_z);
    static GLuint old_lists[FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    static GLuint old_liquid_lists[FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    static int old_dirty[FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    static int old_valid[FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    static int old_has_liquid[FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    static int old_generated[FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    static int old_world_cx[FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    static int old_world_cz[FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    static int old_light_ready[FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    static int old_light_valid[FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    static LONG old_light_repair_state[FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    static unsigned int old_light_versions[FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    static int old_initial_preload[FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    static int old_modified[FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    static int old_light_due[FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    static unsigned char old_retained[FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    static unsigned short old_section_masks[FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    static GLuint old_section_lists[FLAT_RENDER_SECTIONS_Y][FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS][2];
    static int old_section_dirty[FLAT_RENDER_SECTIONS_Y][FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    static unsigned int old_section_versions[FLAT_RENDER_SECTIONS_Y][FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    static unsigned int old_section_light_versions[FLAT_RENDER_SECTIONS_Y][FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    static int old_section_valid[FLAT_RENDER_SECTIONS_Y][FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS];
    static int old_section_skip[FLAT_RENDER_SECTIONS_Y][FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS][2];
    static unsigned int old_section_direct_mesh[FLAT_RENDER_SECTIONS_Y][FLAT_RENDER_CHUNKS][FLAT_RENDER_CHUNKS][2];
    static GLuint reusable_section_lists[FLAT_RENDER_SECTIONS_Y * FLAT_RENDER_CHUNKS * FLAT_RENDER_CHUNKS][2];
    int reusable_section_count = 0;
    int reusable_section_index = 0;
    static GLuint reusable_lists[STREAM_GEN_QUEUE_MAX];
    static GLuint reusable_liquid_lists[STREAM_GEN_QUEUE_MAX];
    int reusable_count = 0;
    int reusable_index = 0;

    memcpy(old_lists, g_flat_world_chunk_lists, sizeof(old_lists));
    memcpy(old_liquid_lists, g_flat_world_chunk_liquid_lists, sizeof(old_liquid_lists));
    memcpy(old_dirty, g_flat_world_chunk_dirty, sizeof(old_dirty));
    memcpy(old_valid, g_flat_world_chunk_valid, sizeof(old_valid));
    memcpy(old_has_liquid, g_flat_world_chunk_has_liquid, sizeof(old_has_liquid));
    memcpy(old_generated, g_flat_world_chunk_generated, sizeof(old_generated));
    memcpy(old_world_cx, g_flat_chunk_world_cx, sizeof(old_world_cx));
    memcpy(old_world_cz, g_flat_chunk_world_cz, sizeof(old_world_cz));
    memcpy(old_light_ready, g_flat_chunk_light_ready, sizeof(old_light_ready));
    memcpy(old_light_valid, g_flat_chunk_light_valid, sizeof(old_light_valid));
    memcpy(old_light_repair_state, g_flat_chunk_light_repair_state, sizeof(old_light_repair_state));
    memcpy(old_light_versions, g_flat_chunk_light_version, sizeof(old_light_versions));
    memcpy(old_initial_preload, g_flat_chunk_initial_preload, sizeof(old_initial_preload));
    memcpy(old_modified, g_flat_world_chunk_modified, sizeof(old_modified));
    memcpy(old_light_due, g_flat_chunk_environment_light_due, sizeof(old_light_due));
    memcpy(old_retained,g_flat_retained_section,sizeof(old_retained));
    memcpy(old_section_masks, g_flat_chunk_section_non_empty_mask, sizeof(old_section_masks));
    memcpy(old_section_lists, g_flat_section_lists, sizeof(old_section_lists));
    memcpy(old_section_dirty, g_flat_section_dirty, sizeof(old_section_dirty));
    memcpy(old_section_versions, g_flat_section_mesh_version, sizeof(old_section_versions));
    memcpy(old_section_light_versions, g_flat_section_mesh_light_version, sizeof(old_section_light_versions));
    memcpy(old_section_valid, g_flat_section_valid, sizeof(old_section_valid));
    memcpy(old_section_skip, g_flat_section_skip_pass, sizeof(old_section_skip));
    memcpy(old_section_direct_mesh, g_flat_section_direct_mesh, sizeof(old_section_direct_mesh));

    int old_base_cx = floor_div16(old_origin_x);
    int old_base_cz = floor_div16(old_origin_z);
    int new_base_cx = floor_div16(new_origin_x);
    int new_base_cz = floor_div16(new_origin_z);

    for (int ocz = 0; ocz < FLAT_RENDER_CHUNKS; ocz++) {
        for (int ocx = 0; ocx < FLAT_RENDER_CHUNKS; ocx++) {
            int wcx = old_base_cx + ocx;
            int wcz = old_base_cz + ocz;
            if (!stream_world_chunk_in_window(wcx, wcz, new_origin_x, new_origin_z)) {
                reusable_lists[reusable_count] = old_lists[ocz][ocx];
                reusable_liquid_lists[reusable_count] = old_liquid_lists[ocz][ocx];
                reusable_count++;
                for (int sy = 0; sy < FLAT_RENDER_SECTIONS_Y; sy++) {
                    if (old_section_lists[sy][ocz][ocx][0] != 0) {
                        reusable_section_lists[reusable_section_count][0] = old_section_lists[sy][ocz][ocx][0];
                        reusable_section_lists[reusable_section_count][1] = old_section_lists[sy][ocz][ocx][1];
                        reusable_section_count++;
                    }
                    stream_destroy_mesh_handle(old_section_direct_mesh[sy][ocz][ocx][0]);
                    stream_destroy_mesh_handle(old_section_direct_mesh[sy][ocz][ocx][1]);
                }
            }
        }
    }

    memset(g_flat_world_chunk_lists, 0, sizeof(g_flat_world_chunk_lists));
    memset(g_flat_world_chunk_liquid_lists, 0, sizeof(g_flat_world_chunk_liquid_lists));
    memset(g_flat_world_chunk_valid, 0, sizeof(g_flat_world_chunk_valid));
    memset(g_flat_world_chunk_has_liquid, 0, sizeof(g_flat_world_chunk_has_liquid));
    memset(g_flat_world_chunk_generated, 0, sizeof(g_flat_world_chunk_generated));
    memset(g_flat_chunk_world_cx, 0, sizeof(g_flat_chunk_world_cx));
    memset(g_flat_chunk_world_cz, 0, sizeof(g_flat_chunk_world_cz));
    memset(g_flat_chunk_light_ready, 0, sizeof(g_flat_chunk_light_ready));
    memset(g_flat_chunk_light_valid, 0, sizeof(g_flat_chunk_light_valid));
    memset(g_flat_chunk_light_repair_state, 0, sizeof(g_flat_chunk_light_repair_state));
    memset(g_flat_chunk_light_version, 0, sizeof(g_flat_chunk_light_version));
    memset(g_flat_chunk_initial_preload, 0, sizeof(g_flat_chunk_initial_preload));
    memset(g_flat_world_chunk_modified, 0, sizeof(g_flat_world_chunk_modified));
    memset(g_flat_chunk_environment_light_due, 0, sizeof(g_flat_chunk_environment_light_due));
    memset(g_flat_retained_section,0,sizeof(g_flat_retained_section));
    memset(g_flat_chunk_section_non_empty_mask, 0, sizeof(g_flat_chunk_section_non_empty_mask));
    memset(g_flat_section_lists, 0, sizeof(g_flat_section_lists));
    memset(g_flat_section_direct_mesh, 0, sizeof(g_flat_section_direct_mesh));
    memset(g_flat_section_dirty, 0, sizeof(g_flat_section_dirty));
    memset(g_flat_section_mesh_building, 0, sizeof(g_flat_section_mesh_building));
    memset(g_flat_section_building_mesh_version, 0, sizeof(g_flat_section_building_mesh_version));
    memset(g_flat_section_building_light_version, 0, sizeof(g_flat_section_building_light_version));
    memset(g_flat_section_mesh_light_version, 0, sizeof(g_flat_section_mesh_light_version));
    memset(g_flat_section_valid, 0, sizeof(g_flat_section_valid));
    for (int sy = 0; sy < FLAT_RENDER_SECTIONS_Y; sy++) {
        for (int cz = 0; cz < FLAT_RENDER_CHUNKS; cz++) {
            for (int cx = 0; cx < FLAT_RENDER_CHUNKS; cx++) {
                g_flat_section_skip_pass[sy][cz][cx][0] = 1;
                g_flat_section_skip_pass[sy][cz][cx][1] = 1;
            }
        }
    }
    for (int ncz = 0; ncz < FLAT_RENDER_CHUNKS; ncz++) {
        for (int ncx = 0; ncx < FLAT_RENDER_CHUNKS; ncx++) {
            int wcx = new_base_cx + ncx;
            int wcz = new_base_cz + ncz;
            if (stream_world_chunk_in_window(wcx, wcz, old_origin_x, old_origin_z)) {
                int ocx = wcx - old_base_cx;
                int ocz = wcz - old_base_cz;
                g_flat_world_chunk_lists[ncz][ncx] = old_lists[ocz][ocx];
                g_flat_world_chunk_liquid_lists[ncz][ncx] = old_liquid_lists[ocz][ocx];
                g_flat_world_chunk_dirty[ncz][ncx] = old_dirty[ocz][ocx];
                g_flat_world_chunk_valid[ncz][ncx] = old_valid[ocz][ocx];
                g_flat_world_chunk_has_liquid[ncz][ncx] = old_has_liquid[ocz][ocx];
                g_flat_world_chunk_generated[ncz][ncx] = old_generated[ocz][ocx];
                g_flat_chunk_world_cx[ncz][ncx] = old_world_cx[ocz][ocx];
                g_flat_chunk_world_cz[ncz][ncx] = old_world_cz[ocz][ocx];
                g_flat_chunk_light_ready[ncz][ncx] = old_light_ready[ocz][ocx];
                g_flat_chunk_light_valid[ncz][ncx] = old_light_valid[ocz][ocx];
                g_flat_chunk_light_repair_state[ncz][ncx] = old_light_repair_state[ocz][ocx];
                g_flat_chunk_light_version[ncz][ncx] = old_light_versions[ocz][ocx];
                g_flat_chunk_initial_preload[ncz][ncx] = old_initial_preload[ocz][ocx];
                g_flat_world_chunk_modified[ncz][ncx] = old_modified[ocz][ocx];
                g_flat_chunk_environment_light_due[ncz][ncx] = old_light_due[ocz][ocx];
                g_flat_retained_section[ncz][ncx]=old_retained[ocz][ocx];
                g_flat_chunk_section_non_empty_mask[ncz][ncx] = old_section_masks[ocz][ocx];
            } else {
                if (reusable_index < reusable_count) {
                    g_flat_world_chunk_lists[ncz][ncx] = reusable_lists[reusable_index];
                    g_flat_world_chunk_liquid_lists[ncz][ncx] = reusable_liquid_lists[reusable_index];
                    reusable_index++;
                } else {
                    g_flat_world_chunk_lists[ncz][ncx] = 0;
                    g_flat_world_chunk_liquid_lists[ncz][ncx] = 0;
                }
                g_flat_world_chunk_dirty[ncz][ncx] = 1;
                g_flat_world_chunk_valid[ncz][ncx] = 0;
                g_flat_world_chunk_has_liquid[ncz][ncx] = 0;
                g_flat_world_chunk_generated[ncz][ncx] = 0;
                g_flat_chunk_world_cx[ncz][ncx] = wcx;
                g_flat_chunk_world_cz[ncz][ncx] = wcz;
                g_flat_chunk_light_ready[ncz][ncx] = 0;
                g_flat_chunk_light_valid[ncz][ncx] = 0;
                g_flat_chunk_light_repair_state[ncz][ncx] = 0;
                g_flat_chunk_light_version[ncz][ncx] = 0;
                g_flat_chunk_initial_preload[ncz][ncx] = 0;
                g_flat_world_chunk_modified[ncz][ncx] = 0;
                g_flat_chunk_environment_light_due[ncz][ncx] = 0;
                g_flat_chunk_section_non_empty_mask[ncz][ncx] = 0;
            }
        }
    }
    for (int ncz = 0; ncz < FLAT_RENDER_CHUNKS; ncz++) {
        for (int ncx = 0; ncx < FLAT_RENDER_CHUNKS; ncx++) {
            int wcx = new_base_cx + ncx;
            int wcz = new_base_cz + ncz;
            if (stream_world_chunk_in_window(wcx, wcz, old_origin_x, old_origin_z)) {
                int ocx = wcx - old_base_cx;
                int ocz = wcz - old_base_cz;
                for (int sy = 0; sy < FLAT_RENDER_SECTIONS_Y; sy++) {
                    g_flat_section_lists[sy][ncz][ncx][0] = old_section_lists[sy][ocz][ocx][0];
                    g_flat_section_lists[sy][ncz][ncx][1] = old_section_lists[sy][ocz][ocx][1];
                    g_flat_section_direct_mesh[sy][ncz][ncx][0] = old_section_direct_mesh[sy][ocz][ocx][0];
                    g_flat_section_direct_mesh[sy][ncz][ncx][1] = old_section_direct_mesh[sy][ocz][ocx][1];
                    g_flat_section_dirty[sy][ncz][ncx] = old_section_dirty[sy][ocz][ocx];
                    g_flat_section_mesh_version[sy][ncz][ncx] = old_section_versions[sy][ocz][ocx];
                    g_flat_section_mesh_light_version[sy][ncz][ncx] = old_section_light_versions[sy][ocz][ocx];
                    g_flat_section_mesh_building[sy][ncz][ncx] = 0;
                    g_flat_section_valid[sy][ncz][ncx] = old_section_valid[sy][ocz][ocx];
                    g_flat_section_skip_pass[sy][ncz][ncx][0] = old_section_skip[sy][ocz][ocx][0];
                    g_flat_section_skip_pass[sy][ncz][ncx][1] = old_section_skip[sy][ocz][ocx][1];
                }
            } else {
                for (int sy = 0; sy < FLAT_RENDER_SECTIONS_Y; sy++) {
                    if (reusable_section_index < reusable_section_count) {
                        g_flat_section_lists[sy][ncz][ncx][0] = reusable_section_lists[reusable_section_index][0];
                        g_flat_section_lists[sy][ncz][ncx][1] = reusable_section_lists[reusable_section_index][1];
                        reusable_section_index++;
                    }
                    g_flat_section_dirty[sy][ncz][ncx] = 1;
                    flat_note_section_mesh_changed(sy, ncz, ncx);
                    g_flat_section_valid[sy][ncz][ncx] = 0;
                    g_flat_section_skip_pass[sy][ncz][ncx][0] = 1;
                    g_flat_section_skip_pass[sy][ncz][ncx][1] = 1;
                }
            }
        }
    }
    /* Render-owned CPU mesh caches are not touched from the streaming thread.
       The next render call sees the origin mismatch and clears/rebuilds them on
       the GL/render thread, avoiding the old ghost-chunk/crash race. */
    g_flat_renderer_sort_dirty = 1;
    g_flat_world_geometry_dirty = 0;
    g_flat_section_geometry_dirty = 0;
}
static void stream_remap_block_storage(int old_origin_x, int old_origin_z,
                                                       int new_origin_x, int new_origin_z) {
    /*
     * Ring storage: block/meta/fluid/light cells are keyed by absolute world
     * coordinates modulo FLAT_WORLD_SIZE.  Overlapping world coordinates keep
     * the same physical address across an origin slide, so there is nothing to
     * copy or clear here.  Newly exposed chunk slots are marked ungenerated by
     * stream_remap_render_chunks() and are fully overwritten when their worker
     * result is installed.
     *
     * The previous implementation memmoved almost the entire five-volume world
     * for every one-chunk slide (~310 MiB payload, ~600 MiB read/write traffic).
     */
    (void)old_origin_x;
    (void)old_origin_z;
    (void)new_origin_x;
    (void)new_origin_z;
}

/* Multiplayer servers own chunk generation. Slide or recenter the active
   ring-buffer window without queuing local terrain generation, preserving all
   overlapping server chunks and exposing empty slots for newly received ones. */
static void flat_multiplayer_recenter_world(float px, float pz, int force_center) {
    int old_origin_x = g_flat_world_origin_x;
    int old_origin_z = g_flat_world_origin_z;
    int new_origin_x = old_origin_x;
    int new_origin_z = old_origin_z;

    if (force_center) {
        int pcx = floor_div16((int)floorf(px));
        int pcz = floor_div16((int)floorf(pz));
        new_origin_x = (pcx - FLAT_RENDER_CHUNKS / 2) * FLAT_RENDER_CHUNK;
        new_origin_z = (pcz - FLAT_RENDER_CHUNKS / 2) * FLAT_RENDER_CHUNK;
    } else {
        int margin = FLAT_RENDER_CHUNK * 2;
        if (margin * 2 >= FLAT_WORLD_SIZE) margin = FLAT_RENDER_CHUNK;
        if (px > old_origin_x + FLAT_WORLD_SIZE - margin) new_origin_x += FLAT_RENDER_CHUNK;
        else if (px < old_origin_x + margin) new_origin_x -= FLAT_RENDER_CHUNK;
        if (pz > old_origin_z + FLAT_WORLD_SIZE - margin) new_origin_z += FLAT_RENDER_CHUNK;
        else if (pz < old_origin_z + margin) new_origin_z -= FLAT_RENDER_CHUNK;
    }

    if (new_origin_x == old_origin_x && new_origin_z == old_origin_z) return;

    g_stream_remap_in_progress = 1;
    g_stream_suffocation_grace_until_tick = g_ingame_ticks + 20;
    flat_world_map_enter();
    g_flat_world_origin_x = new_origin_x;
    g_flat_world_origin_z = new_origin_z;
    stream_remap_render_chunks(old_origin_x, old_origin_z, new_origin_x, new_origin_z);
    stream_remap_block_storage(old_origin_x, old_origin_z, new_origin_x, new_origin_z);
    flat_world_map_leave();
    g_stream_remap_in_progress = 0;
    g_flat_renderer_sort_dirty = 1;
    flat_lighting_worker_wake();
}

static int stream_local_chunk_x(int wcx) {
    return (wcx * FLAT_RENDER_CHUNK - g_flat_world_origin_x) / FLAT_RENDER_CHUNK;
}

static int stream_local_chunk_z(int wcz) {
    return (wcz * FLAT_RENDER_CHUNK - g_flat_world_origin_z) / FLAT_RENDER_CHUNK;
}

static void stream_mark_chunk_dirty(int lcx, int lcz) {
    if (lcx < 0 || lcx >= FLAT_RENDER_CHUNKS || lcz < 0 || lcz >= FLAT_RENDER_CHUNKS) return;
    for (int dz = -1; dz <= 1; dz++) {
        for (int dx = -1; dx <= 1; dx++) {
            int cx = lcx + dx;
            int cz = lcz + dz;
            if (cx < 0 || cx >= FLAT_RENDER_CHUNKS || cz < 0 || cz >= FLAT_RENDER_CHUNKS) continue;
            g_flat_world_chunk_dirty[cz][cx] = 1;
            for (int sy = 0; sy < FLAT_RENDER_SECTIONS_Y; sy++) {
                /* Do not invalidate an existing mesh here.  The rebuild path will
                   atomically replace it after the new section mesh has uploaded. */
                g_flat_section_dirty[sy][cz][cx] = 1;
                flat_note_section_mesh_changed(sy, cz, cx);
            }
        }
    }
}


static int stream_queue_contains_chunk(int wcx, int wcz) {
    /* Keep submitted chunks in the duplicate check until the current streaming
       epoch is cleared.  When the visible-radius queue is refreshed while
       workers are active, g_stream_gen_queue_index may already be past jobs
       sitting in the worker ring.  Searching only the unsubmitted tail let those
       chunks be appended again and wasted worker time. */
    for (int i = 0; i < g_stream_gen_queue_count; i++) {
        if (g_stream_gen_queue_cx[i] == wcx && g_stream_gen_queue_cz[i] == wcz) return 1;
    }
    return 0;
}

static void stream_queue_add_chunk(int wcx, int wcz) {
    if (g_stream_gen_queue_count >= STREAM_GEN_QUEUE_MAX) return;
    if (!stream_world_chunk_in_window(wcx, wcz, g_flat_world_origin_x, g_flat_world_origin_z)) return;
    int lcx = stream_local_chunk_x(wcx);
    int lcz = stream_local_chunk_z(wcz);
    if (lcx >= 0 && lcx < FLAT_RENDER_CHUNKS && lcz >= 0 && lcz < FLAT_RENDER_CHUNKS &&
        g_flat_world_chunk_generated[lcz][lcx] &&
        g_flat_chunk_world_cx[lcz][lcx] == wcx &&
        g_flat_chunk_world_cz[lcz][lcx] == wcz) return;
    if (stream_queue_contains_chunk(wcx, wcz)) return;
    g_stream_gen_queue_cx[g_stream_gen_queue_count] = wcx;
    g_stream_gen_queue_cz[g_stream_gen_queue_count] = wcz;
    g_stream_gen_queue_count++;
}

static int stream_round_nearest_int(float v) {
    return (int)(v >= 0.0f ? floorf(v + 0.5f) : ceilf(v - 0.5f));
}

static void stream_player_chunk_direction(float *out_dx, float *out_dz) {
    float dx = g_player_motion_x;
    float dz = g_player_motion_z;
    float len = sqrtf(dx * dx + dz * dz);
    if (len < 0.002f) {
        float yaw_rad = g_player_yaw * (float)M_PI / 180.0f;
        dx = -sinf(yaw_rad);
        dz = cosf(yaw_rad);
        len = sqrtf(dx * dx + dz * dz);
    }
    if (len < 0.0001f) {
        dx = 0.0f;
        dz = 1.0f;
        len = 1.0f;
    }
    *out_dx = dx / len;
    *out_dz = dz / len;
}

static int stream_player_lookahead_chunks(int radius) {
    /* Motion is expressed in blocks/tick.  Keep the old eight-chunk corridor
       for normal walking, but extend it for sprint/fly/knockback so generation
       is based on where the player will be rather than only where they are.
       The cap remains the requested render radius, so this cannot starve the
       visible square with work outside it. */
    float speed = sqrtf(g_player_motion_x * g_player_motion_x +
                        g_player_motion_z * g_player_motion_z);
    int ahead = radius / 2;
    if (ahead < 6) ahead = 6;
    int predicted = 4 + (int)ceilf((speed * 60.0f) / (float)FLAT_RENDER_CHUNK);
    if (predicted > ahead) ahead = predicted;
    if (ahead > radius) ahead = radius;
    if (ahead < 2) ahead = 2;
    return ahead;
}

static void stream_queue_chunk_safety(int base_cx, int base_cz, int pcx, int pcz, int radius) {
    if (radius < 2) radius = 2;
    int ahead = stream_player_lookahead_chunks(radius);
    int width = 2;
    if (radius <= 2) width = 1;

    float dir_x = 0.0f, dir_z = 1.0f;
    stream_player_chunk_direction(&dir_x, &dir_z);
    float side_x = -dir_z;
    float side_z = dir_x;

    /* Queue a small forward corridor before the normal ring fill.  This does not
       block gameplay; it only changes async priority so walking forward consumes
       generated terrain instead of arriving at empty chunks. */
    for (int step = 0; step <= ahead; step++) {
        for (int side = -width; side <= width; side++) {
            int lcx = pcx + stream_round_nearest_int(dir_x * (float)step + side_x * (float)side);
            int lcz = pcz + stream_round_nearest_int(dir_z * (float)step + side_z * (float)side);
            if (lcx < 0 || lcx >= FLAT_RENDER_CHUNKS || lcz < 0 || lcz >= FLAT_RENDER_CHUNKS) continue;
            stream_queue_add_chunk(base_cx + lcx, base_cz + lcz);
        }
    }

    /* The immediate 3x3 footprint is always queued as a safety net even if the
       direction estimate changes suddenly due to keyboard input or knockback. */
    for (int dz = -1; dz <= 1; dz++) {
        for (int dx = -1; dx <= 1; dx++) {
            int lcx = pcx + dx;
            int lcz = pcz + dz;
            if (lcx < 0 || lcx >= FLAT_RENDER_CHUNKS || lcz < 0 || lcz >= FLAT_RENDER_CHUNKS) continue;
            stream_queue_add_chunk(base_cx + lcx, base_cz + lcz);
        }
    }
}

static int stream_chunk_priority_score(int wcx, int wcz) {
    int base_cx = floor_div16(g_flat_world_origin_x);
    int base_cz = floor_div16(g_flat_world_origin_z);
    int pcx = stream_local_chunk_x(floor_div16((int)floorf(g_player_x)));
    int pcz = stream_local_chunk_z(floor_div16((int)floorf(g_player_z)));
    if (pcx < 0) pcx = 0;
    if (pcz < 0) pcz = 0;
    if (pcx >= FLAT_RENDER_CHUNKS) pcx = FLAT_RENDER_CHUNKS - 1;
    if (pcz >= FLAT_RENDER_CHUNKS) pcz = FLAT_RENDER_CHUNKS - 1;

    float dir_x = 0.0f, dir_z = 1.0f;
    stream_player_chunk_direction(&dir_x, &dir_z);
    float side_x = -dir_z;
    float side_z = dir_x;

    float vx = (float)((wcx - base_cx) - pcx);
    float vz = (float)((wcz - base_cz) - pcz);
    float ahead = vx * dir_x + vz * dir_z;
    float side = fabsf(vx * side_x + vz * side_z);
    float dist2 = vx * vx + vz * vz;

    int score = (int)(dist2 * 32.0f + side * 10.0f - ahead * 24.0f);
    /* Reserve the front of the queue for collision-critical terrain.  A
       distant chunk at the edge of the render radius must never outrank the
       3x3 player footprint or the first few chunks in the movement corridor. */
    if (fabsf(vx) <= 1.0f && fabsf(vz) <= 1.0f) score -= 4096;
    else if (ahead >= -0.25f && ahead <= 4.5f && side <= 1.75f) score -= 2048;
    if (ahead < -0.25f) score += 512;
    return score;
}

typedef struct StreamQueuePriorityEntry {
    int cx, cz;
    int score;
    int order;
} StreamQueuePriorityEntry;

static int stream_queue_priority_entry_cmp(const void *a, const void *b) {
    const StreamQueuePriorityEntry *pa = (const StreamQueuePriorityEntry*)a;
    const StreamQueuePriorityEntry *pb = (const StreamQueuePriorityEntry*)b;
    if (pa->score != pb->score) return (pa->score < pb->score) ? -1 : 1;
    return pa->order - pb->order;
}

static void stream_reprioritize_queue(void) {
    int begin = g_stream_gen_queue_index;
    if (begin < 0) begin = 0;
    int count = g_stream_gen_queue_count - begin;
    if (count <= 1) return;

    StreamQueuePriorityEntry entries[STREAM_GEN_QUEUE_MAX];
    if (count > STREAM_GEN_QUEUE_MAX) count = STREAM_GEN_QUEUE_MAX;
    for (int i = 0; i < count; i++) {
        int src = begin + i;
        entries[i].cx = g_stream_gen_queue_cx[src];
        entries[i].cz = g_stream_gen_queue_cz[src];
        entries[i].score = stream_chunk_priority_score(entries[i].cx, entries[i].cz);
        entries[i].order = i;
    }
    qsort(entries, (size_t)count, sizeof(entries[0]), stream_queue_priority_entry_cmp);
    for (int i = 0; i < count; i++) {
        int dst = begin + i;
        g_stream_gen_queue_cx[dst] = entries[i].cx;
        g_stream_gen_queue_cz[dst] = entries[i].cz;
    }
}

enum {
    /* Do not flood the runtime stream queue with the entire render distance.
       A high render distance can expose hundreds of missing chunks; each Beta
       chunk can cost 100ms+ to generate.  Keeping all of them in one global
       "active" queue made gameplay systems think the world was busy for many
       seconds.  Queue nearby chunks first, then extend the background radius in
       small batches as workers drain it. */
    STREAM_RUNTIME_QUEUE_TARGET = 48,
    STREAM_RUNTIME_APPEND_BUDGET = 12
};

static int stream_queue_visible_chunks_internal(int clear_existing, int max_add) {
    if (clear_existing) stream_generation_queue_clear();

    int before_total = g_stream_gen_queue_count;
    int added = 0;
    int base_cx = floor_div16(g_flat_world_origin_x);
    int base_cz = floor_div16(g_flat_world_origin_z);
    int pcx = stream_local_chunk_x(floor_div16((int)floorf(g_player_x)));
    int pcz = stream_local_chunk_z(floor_div16((int)floorf(g_player_z)));
    if (pcx < 0) pcx = 0;
    if (pcz < 0) pcz = 0;
    if (pcx >= FLAT_RENDER_CHUNKS) pcx = FLAT_RENDER_CHUNKS - 1;
    if (pcz >= FLAT_RENDER_CHUNKS) pcz = FLAT_RENDER_CHUNKS - 1;

    int radius = stream_load_radius();
    stream_queue_chunk_safety(base_cx, base_cz, pcx, pcz, radius);
    added = g_stream_gen_queue_count - before_total;
    if (max_add > 0 && added >= max_add) goto done;

    for (int ring = 0; ring <= radius; ring++) {
        for (int dz = -ring; dz <= ring; dz++) {
            for (int dx = -ring; dx <= ring; dx++) {
                if (ring != 0 && abs(dx) != ring && abs(dz) != ring) continue;
                int lcx = pcx + dx;
                int lcz = pcz + dz;
                if (lcx < 0 || lcx >= FLAT_RENDER_CHUNKS || lcz < 0 || lcz >= FLAT_RENDER_CHUNKS) continue;
                if (g_flat_world_chunk_generated[lcz][lcx] &&
                    g_flat_chunk_world_cx[lcz][lcx] == base_cx + lcx &&
                    g_flat_chunk_world_cz[lcz][lcx] == base_cz + lcz) continue;
                int before = g_stream_gen_queue_count;
                stream_queue_add_chunk(base_cx + lcx, base_cz + lcz);
                if (g_stream_gen_queue_count > before) {
                    added++;
                    if (max_add > 0 && added >= max_add) goto done;
                }
            }
        }
    }

done:
    if (g_stream_gen_queue_count > before_total) stream_reprioritize_queue();
    return g_stream_gen_queue_count > g_stream_gen_queue_index;
}

static int stream_queue_visible_chunks(void) {
    return stream_queue_visible_chunks_internal(1, STREAM_RUNTIME_QUEUE_TARGET);
}

static int stream_append_visible_chunks(void) {
    return stream_queue_visible_chunks_internal(0, STREAM_RUNTIME_APPEND_BUDGET);
}

static void stream_queue_missing_chunks(int old_origin_x, int old_origin_z) {
    /* Preserve submitted/active absolute-coordinate jobs across a one-chunk
       window slide.  Clearing here used to bump the global epoch and throw away
       useful worker results. */
    int pcx = stream_local_chunk_x(floor_div16((int)floorf(g_player_x)));
    int pcz = stream_local_chunk_z(floor_div16((int)floorf(g_player_z)));
    if (pcx < 0) pcx = 0;
    if (pcz < 0) pcz = 0;
    if (pcx >= FLAT_RENDER_CHUNKS) pcx = FLAT_RENDER_CHUNKS - 1;
    if (pcz >= FLAT_RENDER_CHUNKS) pcz = FLAT_RENDER_CHUNKS - 1;

    int base_cx = floor_div16(g_flat_world_origin_x);
    int base_cz = floor_div16(g_flat_world_origin_z);
    int radius = stream_load_radius();
    stream_queue_chunk_safety(base_cx, base_cz, pcx, pcz, radius);

    /* A larger cache must not generate the full width of every new strip
       at small view distances. The priority sort below handles ordering. */
    for (int z = pcz - radius; z <= pcz + radius; ++z) {
        for (int x = pcx - radius; x <= pcx + radius; ++x) {
            if (!flat_local_chunk_valid(x, z)) continue;
            int wcx = base_cx + x, wcz = base_cz + z;
            if (!stream_world_chunk_in_window(wcx, wcz, old_origin_x, old_origin_z))
                stream_queue_add_chunk(wcx, wcz);
        }
    }
    stream_reprioritize_queue();
}

#if !defined(PEX_PLATFORM_PSP) && !defined(PEX_PLATFORM_WII) && !defined(PEX_PLATFORM_WASM)
/* Only the base pass is independent. Decoration writes across chunk borders
   and must run in the same order after all workers have joined. */
typedef struct InitialCanvasWork {
    StreamInitialBetaBatchState *batch;
    CRITICAL_SECTION lock;
} InitialCanvasWork;

static void stream_fill_canvas(InitialCanvasWork *work, TerrainProvider *tp) {
    StreamInitialBetaBatchState *s = work->batch;
    int width = s->canvas_chunks;
    for (;;) {
        EnterCriticalSection(&work->lock);
        int i = s->gen_index;
        if (i < width * width) ++s->gen_index;
        LeaveCriticalSection(&work->lock);
        if (i >= width * width) break;
        generate_canvas_chunk(tp, &s->cv, s->cv.minCx + i % width, s->cv.minCz + i / width);
        EnterCriticalSection(&work->lock);
        ++g_stream_initial_batch_done_units;
        LeaveCriticalSection(&work->lock);
    }
}

static DWORD WINAPI stream_canvas_worker(LPVOID arg) {
    InitialCanvasWork *work = (InitialCanvasWork *)arg;
    TerrainProvider *tp = (TerrainProvider *)malloc(sizeof(*tp));
    if (tp) {
        terrain_provider_init(tp, work->batch->tp->worldSeed);
        stream_fill_canvas(work, tp);
        terrain_provider_free(tp);
        free(tp);
    }
    return 0;
}

static void stream_generate_base_canvas(StreamInitialBetaBatchState *s) {
    InitialCanvasWork work;
    HANDLE helpers[STREAM_ASYNC_MAX_WORKERS];
    int count = 0;
    int workers = stream_async_choose_worker_count();
    work.batch = s;
    InitializeCriticalSection(&work.lock);
    beta_init_sin();
    world_biomes_init();
    for (int i = 1; i < workers && i < STREAM_ASYNC_MAX_WORKERS; ++i) {
        HANDLE h = CreateThread(NULL, 0x400000, stream_canvas_worker, &work, 0, NULL);
        if (h) {
            SetThreadPriority(h, THREAD_PRIORITY_BELOW_NORMAL);
            helpers[count++] = h;
        }
    }
    /* The service thread also drains the queue if helpers cannot start. */
    stream_fill_canvas(&work, s->tp);
    for (int i = 0; i < count; ++i) {
        WaitForSingleObject(helpers[i], INFINITE);
        CloseHandle(helpers[i]);
    }
    DeleteCriticalSection(&work.lock);
    s->phase = 1;
}
#endif

static int stream_generate_initial_batch(void) {
#if defined(PEX_PLATFORM_PSP) || defined(PEX_PLATFORM_WII)
    return 0;
#else
    StreamInitialBetaBatchState *s = &g_stream_initial_beta_batch;

    if (!g_stream_generation_keep_completed || g_current_dimension != PEX_DIM_OVERWORLD || g_world_type == 0 || g_stream_gen_queue_count <= 0) {
        if (s->active) stream_reset_initial_batch();
        return 0;
    }
    if (!s->active && (g_stream_gen_queue_index != 0 || g_stream_gen_queue_installed_count != 0)) return 0;

    if (!s->active) {
        int min_cx = g_stream_gen_queue_cx[0], max_cx = g_stream_gen_queue_cx[0];
        int min_cz = g_stream_gen_queue_cz[0], max_cz = g_stream_gen_queue_cz[0];
        for (int i = 1; i < g_stream_gen_queue_count; ++i) {
            if (g_stream_gen_queue_cx[i] < min_cx) min_cx = g_stream_gen_queue_cx[i];
            if (g_stream_gen_queue_cx[i] > max_cx) max_cx = g_stream_gen_queue_cx[i];
            if (g_stream_gen_queue_cz[i] < min_cz) min_cz = g_stream_gen_queue_cz[i];
            if (g_stream_gen_queue_cz[i] > max_cz) max_cz = g_stream_gen_queue_cz[i];
        }

        int chunks_x = max_cx - min_cx + 1;
        int chunks_z = max_cz - min_cz + 1;
        int canvas_chunks = (chunks_x > chunks_z ? chunks_x : chunks_z) + 2;
        if (canvas_chunks < 3 || canvas_chunks > FLAT_RENDER_CHUNKS + 2) return 0;

        memset(s, 0, sizeof(*s));
        s->min_cx = min_cx; s->min_cz = min_cz;
        s->max_cx = max_cx; s->max_cz = max_cz;
        s->chunks_x = chunks_x; s->chunks_z = chunks_z;
        s->canvas_chunks = canvas_chunks;
        s->tp = (TerrainProvider*)calloc(1, sizeof(*s->tp));
        s->buf = (unsigned char*)malloc(FLAT_CHUNK_BLOCK_COUNT);
        s->meta = (unsigned char*)calloc(FLAT_CHUNK_BLOCK_COUNT, 1);
        s->sky = (unsigned char*)malloc(FLAT_CHUNK_BLOCK_COUNT);
        s->blocklight = (unsigned char*)malloc(FLAT_CHUNK_BLOCK_COUNT);
        s->cv.minCx = min_cx - 1;
        s->cv.minCz = min_cz - 1;
        s->cv.chunks = canvas_chunks;
        s->cv.blocks = (unsigned char*)calloc((size_t)s->cv.chunks * (size_t)s->cv.chunks * 32768u, 1);
        s->cv.meta = s->cv.blocks ? (unsigned char*)calloc((size_t)s->cv.chunks * (size_t)s->cv.chunks * 32768u, 1) : NULL;

        if (!s->tp || !s->buf || !s->meta ||
            !s->sky || !s->blocklight || !s->cv.blocks || !s->cv.meta) {
            stream_reset_initial_batch();
            return 0;
        }

        terrain_provider_init(s->tp, (int64_t)g_world_seed);
        s->active = 1;
        s->phase = 0;
        g_stream_initial_batch_running = 1;
        g_stream_initial_batch_done_units = 0;
        g_stream_initial_batch_total_units =
            s->canvas_chunks * s->canvas_chunks +
            (s->chunks_x + 1) * (s->chunks_z + 1) +
            g_stream_gen_queue_count;
        if (g_stream_initial_batch_total_units <= 0) g_stream_initial_batch_total_units = g_stream_gen_queue_count;
    }

#if !defined(PEX_PLATFORM_WASM)
    if (s->phase == 0) stream_generate_base_canvas(s);
#endif
    /* Keep browser work bounded and let the service check for shutdown
       between slices of ordered decoration and publication. */
    const double deadline = now_seconds() + 0.0040;
    int did_work = 0;

    while (!did_work || now_seconds() < deadline) {
        if (s->phase == 0) {
            int total = s->canvas_chunks * s->canvas_chunks;
            if (s->gen_index >= total) {
                s->phase = 1;
                continue;
            }
            int lx = s->gen_index % s->canvas_chunks;
            int lz = s->gen_index / s->canvas_chunks;
            generate_canvas_chunk(s->tp, &s->cv, s->cv.minCx + lx, s->cv.minCz + lz);
            s->gen_index++;
            g_stream_initial_batch_done_units++;
            did_work = 1;
        } else if (s->phase == 1) {
            if (s->populate_index == 0) worldgen_place_batch_structures(s->tp, &s->cv);
            int pop_w = s->chunks_x + 1;
            int pop_h = s->chunks_z + 1;
            int total = pop_w * pop_h;
            if (s->populate_index >= total) {
                s->phase = 2;
                continue;
            }
            int lx = s->populate_index % pop_w;
            int lz = s->populate_index / pop_w;
            qm_populate_canvas(s->tp, &s->cv, s->min_cx - 1 + lx, s->min_cz - 1 + lz);
            s->populate_index++;
            g_stream_initial_batch_done_units++;
            did_work = 1;
        } else if (s->phase == 2) {
            if (s->extract_index >= g_stream_gen_queue_count) {
                g_stream_gen_queue_index = g_stream_gen_queue_count;
                g_stream_gen_queue_installed_count = g_stream_gen_queue_count;
                g_stream_initial_batch_done_units = g_stream_initial_batch_total_units;
                stream_initial_beta_batch_free();
                return 1;
            }

            int i = s->extract_index++;
            int wcx = g_stream_gen_queue_cx[i];
            int wcz = g_stream_gen_queue_cz[i];
            if (!stream_world_chunk_in_window(wcx, wcz, g_flat_world_origin_x, g_flat_world_origin_z)) {
                g_stream_gen_queue_index = i + 1;
                g_stream_initial_batch_done_units++;
                did_work = 1;
                continue;
            }

            int lcx = stream_local_chunk_x(wcx);
            int lcz = stream_local_chunk_z(wcz);
            if (flat_local_chunk_valid(lcx, lcz) && g_flat_world_chunk_generated[lcz][lcx]) {
                g_stream_gen_queue_index = i + 1;
                g_stream_gen_queue_installed_count++;
                g_stream_initial_batch_done_units++;
                did_work = 1;
                continue;
            }

            /* Canvas metadata already holds one byte per cell. Transpose
               directly without packing it into nibbles and unpacking again. */
            int slot = canvas_chunk_slot(&s->cv, wcx, wcz);
            const unsigned char *ids = s->cv.blocks + slot * 32768;
            const unsigned char *data = s->cv.meta + slot * 32768;
            memset(s->buf, 0, FLAT_CHUNK_BLOCK_COUNT);
            memset(s->meta, 0, FLAT_CHUNK_BLOCK_COUNT);
            for (int lx = 0; lx < 16; ++lx) {
                for (int lz = 0; lz < 16; ++lz) {
                    for (int y = 0; y < 128 && y <= FLAT_WORLD_Y_MAX; ++y) {
                        int idx = chunk_index(lx, y, lz);
                        int bi = flat_chunk_buf_index(lx, y, lz);
                        s->buf[bi] = ids[idx];
                        s->meta[bi] = data[idx] & 15;
                    }
                    int floor = flat_chunk_buf_index(lx, 0, lz);
                    if (!s->buf[floor]) s->buf[floor] = BLOCK_BEDROCK;
                }
            }
            flat_load_chunk_delta_for_dir(g_loaded_world_dir, wcx, wcz, s->buf, s->meta);

            flat_compute_chunk_light(s->buf, s->sky, s->blocklight, g_current_dimension);
            g_copy_chunk_skip_main_light = 1;
            flat_copy_chunk_buffers(wcx, wcz, s->buf, s->meta);
            g_copy_chunk_skip_main_light = 0;
            flat_copy_light_buffers_to_world(wcx, wcz, s->sky, s->blocklight);
            stream_mark_chunk_generated(lcx, lcz);

            g_stream_gen_queue_index = i + 1;
            g_stream_gen_queue_installed_count++;
            g_stream_initial_batch_done_units++;
            did_work = 1;
        } else {
            stream_reset_initial_batch();
            return 0;
        }

    }

    return did_work ? 1 : 0;
#endif
}

static void process_stream_generation_queue(void) {
    if (stream_generate_initial_batch()) return;

    stream_async_init();
    if (!g_stream_generation_keep_completed) stream_reprioritize_queue();

    /* If thread creation fails/is disabled, keep the world functional with a
       small synchronous budget rather than leaving missing terrain forever. */
    if (!g_stream_async_event || g_stream_async_worker_count <= 0) {
        int budget = STREAM_CHUNKS_PER_TICK;
        while (budget-- > 0 && g_stream_gen_queue_index < g_stream_gen_queue_count) {
            int idx = g_stream_gen_queue_index++;
            int wcx = g_stream_gen_queue_cx[idx];
            int wcz = g_stream_gen_queue_cz[idx];
#if defined(PEX_PLATFORM_WII)
            wii_debug_logf("stream coop chunk %d/%d wc=%d,%d type=%d", idx + 1, g_stream_gen_queue_count, wcx, wcz, g_world_type);
#endif
            pex_logf_trace("chunk stream sync install index=%d/%d world=%d,%d", idx + 1, g_stream_gen_queue_count, wcx, wcz);
            beta_preview_copy_chunk_to_flat(wcx, wcz);
            stream_mark_chunk_generated(stream_local_chunk_x(wcx), stream_local_chunk_z(wcz));
#if defined(PEX_PLATFORM_PSP) && defined(PEX_PSP_FAST_WORLD) && PEX_PSP_FAST_WORLD
            psp_fast_surface_mark_dirty(wcx * 16 + 8, wcz * 16 + 8);
#endif
            g_stream_gen_queue_installed_count++;
        }
        if (!stream_generation_active() && !g_stream_generation_keep_completed) stream_generation_queue_clear();
        return;
    }

    /* Installs happen on the stream service thread, not the render/game thread.
       The old runtime budget of 1 let the result ring sit full at 64 entries;
       workers then blocked behind completed chunks while the player saw holes.
       Use a small adaptive off-thread budget so installs keep up without changing
       the final terrain/lighting/mesh output. */
    int initial_load = g_stream_generation_keep_completed ? 1 : 0;
    int result_backlog = 0;
    EnterCriticalSection(&g_stream_async_cs);
    result_backlog = g_stream_async_result_count;
    LeaveCriticalSection(&g_stream_async_cs);

    int max_install = initial_load ? 32 : 8;
    if (!initial_load) {
        /* Results are already generated terrain.  A low install budget left logs
           with results=61 while the visible world still had holes.  Installing is
           now cheap because runtime installs no longer enqueue huge light-repair
           rectangles, so drain completed results aggressively. */
        if (result_backlog >= 96) max_install = 64;
        else if (result_backlog >= 48) max_install = 48;
        else if (result_backlog >= 16) max_install = 24;
    }
    pex_logf_trace("chunk stream async install tick queue=%d/%d results=%d budget=%d",
                   g_stream_gen_queue_index, g_stream_gen_queue_count, result_backlog, max_install);
    stream_async_install_ready(max_install);
    double submit_t0 = now_seconds();
    stream_async_submit_next();
    g_prof_stream_service_submit_ms = (now_seconds() - submit_t0) * 1000.0;

    if (!stream_generation_active() && !g_stream_generation_keep_completed) {
        stream_generation_queue_clear();
    }
}




static void flat_run_initial_light_settle(void) {
    if (!g_stream_initial_light_settle_requested || g_stream_initial_light_settle_done) return;
    g_stream_initial_light_settle_requested = 0;
    g_stream_initial_light_settle_running = 1;
    g_stream_initial_light_settle_progress = 1;

    int min_lcx = FLAT_RENDER_CHUNKS, min_lcz = FLAT_RENDER_CHUNKS;
    int max_lcx = -1, max_lcz = -1;
    for (int lcz = 0; lcz < FLAT_RENDER_CHUNKS; ++lcz) {
        for (int lcx = 0; lcx < FLAT_RENDER_CHUNKS; ++lcx) {
            if (!g_flat_world_chunk_generated[lcz][lcx]) continue;
            if (lcx < min_lcx) min_lcx = lcx;
            if (lcz < min_lcz) min_lcz = lcz;
            if (lcx > max_lcx) max_lcx = lcx;
            if (lcz > max_lcz) max_lcz = lcz;
        }
    }

    if (max_lcx >= min_lcx && max_lcz >= min_lcz) {
        int base_cx = floor_div16(g_flat_world_origin_x);
        int base_cz = floor_div16(g_flat_world_origin_z);
        int rx0 = (base_cx + min_lcx) * FLAT_RENDER_CHUNK;
        int rz0 = (base_cz + min_lcz) * FLAT_RENDER_CHUNK;
        int rx1 = (base_cx + max_lcx) * FLAT_RENDER_CHUNK + FLAT_RENDER_CHUNK - 1;
        int rz1 = (base_cz + max_lcz) * FLAT_RENDER_CHUNK + FLAT_RENDER_CHUNK - 1;

        /* Do not enqueue a full generated-window relight here.  This was the
           source of the multi-second light_worker spikes: hundreds of chunks
           collapsed into one dirty region and the worker recalculated all of it
           after the player was already in the world.  Generated chunks already
           carry generated light; later player edits use the targeted dirty path. */
        g_stream_initial_light_settle_progress = 90;
        (void)rx0; (void)rz0; (void)rx1; (void)rz1;
        for (int lcz = min_lcz; lcz <= max_lcz; ++lcz) {
            for (int lcx = min_lcx; lcx <= max_lcx; ++lcx) {
                if (!g_flat_world_chunk_generated[lcz][lcx]) continue;
                /* flat_copy_chunk_buffers already recorded occupancy. */
                for (int sy = 0; sy < FLAT_RENDER_SECTIONS_Y; ++sy) {
                    flat_mark_generated_section(lcx, lcz, sy);
                }
            }
        }
    }

    g_stream_initial_light_settle_progress = 100;
    g_stream_initial_light_settle_done = 1;
    g_stream_initial_light_settle_running = 0;
}

static CRITICAL_SECTION g_world_stream_service_cs;
static int g_world_stream_service_initialized = 0;
static volatile LONG g_world_stream_service_stop = 0;
static int g_world_stream_service_busy = 0;
static HANDLE g_world_stream_service_thread = NULL;

static int world_stream_service_screen_active(void) {
    switch (g_screen) {
        case SCREEN_INGAME:
        case SCREEN_CHAT:
        case SCREEN_INVENTORY:
        case SCREEN_CREATIVE:
        case SCREEN_WORKBENCH:
        case SCREEN_FURNACE:
        case SCREEN_CHEST:
        case SCREEN_DEATH:
        case SCREEN_PAUSE:
            return 1;
        default:
            return 0;
    }
}

static DWORD WINAPI world_stream_service_proc(LPVOID unused) {
    (void)unused;
    g_pex_profile_thread_role = PEX_PROFILE_ROLE_ASYNC_STREAM;
    for (;;) {
        int stop = 0;
        EnterCriticalSection(&g_world_stream_service_cs);
        stop = g_world_stream_service_stop;
        if (!stop) g_world_stream_service_busy = 1;
        LeaveCriticalSection(&g_world_stream_service_cs);
        if (stop) break;

        double stream_worker_start = now_seconds();
        int stream_worker_sample = 0;
        if (!g_mp_connected && g_screen == SCREEN_GENERATING && g_worldgen.active && g_stream_generation_keep_completed) {
            /* Loading-screen preload uses the same worker-backed stream path as
               gameplay, but worldgen_tick only polls progress.  This keeps the
               dirt/progress screen responsive instead of blocking inside chunk
               generation like the failed main-thread preload path did. */
            stream_worker_sample = 1;
            if (stream_generation_active()) {
                process_stream_generation_queue();
                if (!stream_generation_active()) flat_begin_initial_light_settle();
            }
            if (g_stream_initial_light_settle_requested && !g_stream_initial_light_settle_done) {
                flat_run_initial_light_settle();
            }
            flat_lighting_worker_wake();
            if (g_flat_lighting_worker_thread_count <= 0) flat_flush_pending_lighting();
        } else if (world_stream_service_screen_active() && !g_mp_connected) {
            /* Keep desktop gameplay streaming off the main tick.  This deliberately
               includes chat/inventory/container/death/pause screens: the world is
               still rendered behind them, and the async tick loop may still run for
               chat/inventory.  Freezing the service on those screens was the root
               cause of logs with results/backlog stuck while FPS looked fine. */
            stream_worker_sample = 1;
            update_infinite_world_streaming();
            flat_lighting_worker_wake();
            if (g_flat_lighting_worker_thread_count <= 0) flat_flush_pending_lighting();
        }
        if (stream_worker_sample) {
            double stream_ms = (now_seconds() - stream_worker_start) * 1000.0;
            if (stream_ms < 0.0) stream_ms = 0.0;
            g_prof_stream_worker_last_ms = stream_ms;
            if (g_prof_stream_worker_samples <= 0) g_prof_stream_worker_avg_ms = stream_ms;
            else g_prof_stream_worker_avg_ms = g_prof_stream_worker_avg_ms * 0.90 + stream_ms * 0.10;
            g_prof_stream_worker_samples++;
        }

        EnterCriticalSection(&g_world_stream_service_cs);
        g_world_stream_service_busy = 0;
        LeaveCriticalSection(&g_world_stream_service_cs);

        /* Active streaming gets frequent service, idle mode backs off hard so
           uncapped rendering is not fighting a polling thread. */
        if (g_stream_initial_batch_running && stream_worker_sample) continue;
        Sleep((stream_generation_active() || g_stream_initial_light_settle_requested ||
               g_stream_initial_light_settle_running || flat_lighting_pending_dirty()) ? 1 : 20);
    }
    EnterCriticalSection(&g_world_stream_service_cs);
    g_world_stream_service_busy = 0;
    LeaveCriticalSection(&g_world_stream_service_cs);
    return 0;
}

static void world_stream_service_ensure(void) {
#if defined(PEX_PLATFORM_WII) || defined(PEX_PLATFORM_WASM)
    return;
#else
    if (g_world_stream_service_initialized) return;
    flat_world_map_lock_ensure();
    flat_lighting_worker_ensure();
    g_world_stream_service_initialized = 1;
    g_world_stream_service_stop = 0;
    g_world_stream_service_busy = 0;
    InitializeCriticalSection(&g_world_stream_service_cs);
    g_world_stream_service_thread = CreateThread(NULL, 0x400000, world_stream_service_proc, NULL, 0, NULL);
    if (g_world_stream_service_thread) {
        /* Terrain preload/generation is intentionally off the main/render thread.
           Keep the service below normal priority so a mobile/lightweight CPU stays
           responsive while the loading screen polls progress. */
        SetThreadPriority(g_world_stream_service_thread, THREAD_PRIORITY_BELOW_NORMAL);
        pex_logf("world stream service started");
    } else {
        pex_logf("world stream service failed to start; streaming will be serviced by fallbacks only");
    }
#endif
}

static void world_stream_service_request_stop(void) {
#if defined(PEX_PLATFORM_WII) || defined(PEX_PLATFORM_WASM)
    return;
#else
    if (g_world_stream_service_initialized) {
        InterlockedExchange(&g_world_stream_service_stop, 1);
        if (g_world_stream_service_thread) SetThreadPriority(g_world_stream_service_thread, THREAD_PRIORITY_BELOW_NORMAL);
    }
    stream_async_request_stop();
    flat_lighting_worker_request_stop();
#endif
}

static void world_stream_service_shutdown(void) {
#if defined(PEX_PLATFORM_WII) || defined(PEX_PLATFORM_WASM)
    return;
#else
    world_stream_service_request_stop();
    if (g_world_stream_service_initialized) {
        if (g_world_stream_service_thread) {
            WaitForSingleObject(g_world_stream_service_thread, INFINITE);
            CloseHandle(g_world_stream_service_thread);
            g_world_stream_service_thread = NULL;
        }
        DeleteCriticalSection(&g_world_stream_service_cs);
        g_world_stream_service_initialized = 0;
        g_world_stream_service_stop = 0;
        g_world_stream_service_busy = 0;
    }
    /* The terrain pool is independent of the service thread and previously had
       no shutdown path at all.  Stop it even if service-thread creation failed. */
    stream_async_shutdown();
    flat_lighting_worker_shutdown();
    pex_logf("world stream service stopped");
#endif
}

static void world_stream_shared_locks_shutdown(void) {
#if defined(PEX_PLATFORM_WII) || defined(PEX_PLATFORM_WASM)
    return;
#else
    /* Call only after simulation, stream, lighting, and section-mesh workers
       are joined.  Destroying these locks while a worker can still enter them
       is undefined and was the quit-after-world freeze race. */
    if (g_flat_world_map_cs_initialized) {
        DeleteCriticalSection(&g_flat_world_map_cs);
        g_flat_world_map_cs_initialized = 0;
    }
    if (g_flat_light_commit_cs_initialized) {
        DeleteCriticalSection(&g_flat_light_commit_cs);
        g_flat_light_commit_cs_initialized = 0;
    }
    if (g_flat_light_dirty_cs_initialized) {
        DeleteCriticalSection(&g_flat_light_dirty_cs);
        g_flat_light_dirty_cs_initialized = 0;
    }
#endif
}

static int world_stream_service_active(void) {
    if (world_quit_is_active()) return 0;
#if defined(PEX_PLATFORM_WASM)
    return stream_generation_active() || g_stream_initial_light_settle_requested ||
           g_stream_initial_light_settle_running || flat_lighting_pending_dirty();
#elif defined(PEX_PLATFORM_WII)
    return 0;
#endif
    if (!g_world_stream_service_initialized) return 0;
    int active = 0;
    EnterCriticalSection(&g_world_stream_service_cs);
    active = g_world_stream_service_busy;
    LeaveCriticalSection(&g_world_stream_service_cs);
    return active;
}

static void update_infinite_world_streaming(void) {
    /* Keep high render-distance streaming aligned to the current player chunk.
       The previous scheduler returned as soon as any generation was active, so
       with an 8+ chunk view distance the workers could keep finishing an old
       queue while newly visible chunks around the player were not even queued
       yet.  Refreshing/appending the visible radius here only mutates async
       queues; terrain generation, lighting, and mesh work remain off the
       main/render thread. */
    int active_before = stream_generation_active();
    if (active_before) {
        int backlog = g_stream_gen_queue_count - g_stream_gen_queue_index;
        if (backlog < 0) backlog = 0;
        /* Keep the workers fed, but never grow a many-hundred-chunk backlog.
           Far chunks are background work; they must not keep gameplay in a
           perpetual "streaming active" state. */
        if (backlog < STREAM_RUNTIME_QUEUE_TARGET / 2) stream_append_visible_chunks();
        process_stream_generation_queue();
    } else {
        process_stream_generation_queue();
    }
    /* Do not wait for the entire generation pipeline to become idle before
       sliding the active window.  Worker jobs are keyed by absolute chunk
       coordinates and useful results remain installable after a slide. */
    if (!stream_generation_active()) {
        /* After the fast spawn-area load, fill the requested render-distance area
           in small batches rather than queuing the entire radius at once. */
        if (stream_queue_visible_chunks()) process_stream_generation_queue();
    }

#if defined(PEX_PLATFORM_WII)
    /* The Wii safety profile currently uses a 64x64 active world window
       (4x4 chunks).  The desktop streaming-margin logic assumes a much wider
       window and forced a 48-block margin; with a 64-block window that made the
       origin slide every single tick even while the player stood at spawn.  The
       result was an endless "Generating terrain chunks" loop and all generated
       terrain moving away from the player, so only sky/HUD/inventory rendered.
       Keep the Wii active window fixed for now.  The visible 4x4 chunk window is
       filled above by stream_queue_visible_chunks(). */
    return;
#endif

    int pcx = floor_div16((int)floorf(g_player_x));
    int pcz = floor_div16((int)floorf(g_player_z));

    int margin = stream_window_margin_blocks();
    int new_origin_x = g_flat_world_origin_x;
    int new_origin_z = g_flat_world_origin_z;

    /* Slide by one chunk at a time instead of recentring the whole 256x256
       window.  Recentering could expose five or more strips at once, which then
       required hundreds of chunks to be generated. */
    if (g_player_x > g_flat_world_origin_x + FLAT_WORLD_SIZE - margin) {
        new_origin_x += FLAT_RENDER_CHUNK;
    } else if (g_player_x < g_flat_world_origin_x + margin) {
        new_origin_x -= FLAT_RENDER_CHUNK;
    }

    if (g_player_z > g_flat_world_origin_z + FLAT_WORLD_SIZE - margin) {
        new_origin_z += FLAT_RENDER_CHUNK;
    } else if (g_player_z < g_flat_world_origin_z + margin) {
        new_origin_z -= FLAT_RENDER_CHUNK;
    }

    if (new_origin_x == g_flat_world_origin_x && new_origin_z == g_flat_world_origin_z) {
        g_stream_last_center_chunk_x = pcx;
        g_stream_last_center_chunk_z = pcz;
        return;
    }

    /* Save edited chunks before they leave the 256x256 active window.  Generated
       chunks are not written, only chunks with real gameplay changes. */
    save_modified_flat_chunks();

    int old_origin_x = g_flat_world_origin_x;
    int old_origin_z = g_flat_world_origin_z;

    g_stream_remap_in_progress = 1;
    g_stream_suffocation_grace_until_tick = g_ingame_ticks + 20;
    flat_world_map_enter();
    g_flat_world_origin_x = new_origin_x;
    g_flat_world_origin_z = new_origin_z;
    stream_remap_render_chunks(old_origin_x, old_origin_z, new_origin_x, new_origin_z);

    /* Block/meta/fluid/light storage is an absolute-coordinate ring.  This call
       intentionally performs no bulk copy; only local-indexed metadata moved. */
    stream_remap_block_storage(old_origin_x, old_origin_z, new_origin_x, new_origin_z);
    flat_world_map_leave();
    g_stream_remap_in_progress = 0;
    if (g_stream_suffocation_grace_until_tick < g_ingame_ticks + 20) g_stream_suffocation_grace_until_tick = g_ingame_ticks + 20;
    flat_lighting_worker_wake();

    stream_queue_missing_chunks(old_origin_x, old_origin_z);
    process_stream_generation_queue();

    g_stream_last_center_chunk_x = pcx;
    g_stream_last_center_chunk_z = pcz;

#if defined(PEX_PLATFORM_WII)
    static int s_wii_stream_chat_active = 0;
    if (g_stream_gen_queue_count > 0) {
        if (!s_wii_stream_chat_active) {
            hud_add_chat("Generating terrain chunks...");
            s_wii_stream_chat_active = 1;
        }
    } else {
        if (s_wii_stream_chat_active) hud_add_chat("Generated new terrain chunks.");
        s_wii_stream_chat_active = 0;
    }
#else
    /* Streaming now runs on a service thread; do not mutate the chat HUD from
       that thread.  Detailed progress is available in log.txt when verbose
       chunk logging is enabled. */
#endif
}


static int flat_player_head_block(void) {
    /* nn.a(material) samples posY + yw.I(), separate from body contact. */
    float eye = g_player_y + .12f;
    int bx = (int)floorf(g_player_x);
    int by = (int)floorf(eye);
    int bz = (int)floorf(g_player_z);
    int id = flat_get_block(bx, by, bz);
    if (block_is_liquid(id)) {
        float depth = fluid_decay_height(flat_get_level(bx, by, bz)) - 1.f / 9.f;
        if (eye >= by + 1.f - depth) return 0;
    }
    return id;
}

static int flat_player_head_in_water(void) {
    return block_is_water(flat_player_head_block());
}

static int flat_player_head_in_lava(void) {
    return block_is_lava(flat_player_head_block());
}

static int flat_player_in_water(void) {
    return player_fluid_contact(1, 0);
}

static int flat_player_in_lava(void) {
    return player_fluid_contact(0, 0);
}
