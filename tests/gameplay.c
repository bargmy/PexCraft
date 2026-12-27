#define main pexcraft_main
#include "../main_sdl2.c"
#undef main
#include <assert.h>

static void test_dropped_items(void) {
    g_game_mode = 0;
    g_screen = SCREEN_INGAME;
    g_player_x = g_player_z = 4.5f;
    g_player_y = 80;
    g_player_pitch = 90;
    g_selected_hotbar_slot = 0;
    ItemStack tagged = make_stack(BLOCK_STONE, 2, 0);
    tagged.enchant_id[0] = 32;
    tagged.enchant_level[0] = 3;
    tagged.has_custom_color = 1;
    tagged.custom_color = 0xabcdef;
    g_inventory[0] = tagged;
    creative_click_hotbar_slot(0, 1);
    assert(g_carried_stack.count == 1 && stack_same_item(&g_carried_stack, &tagged));
    creative_click_hotbar_slot(0, 1);
    assert(stack_empty(&g_carried_stack) && g_inventory[0].count == 2);
    inventory_drop_selected_one();
    FlatDroppedItem *e = g_drops;
    assert(e->active && e->stack.count == 1 && g_inventory[0].count == 1);
    assert(stack_same_item(&e->stack, &tagged) && e->my < -0.09f && e->pickup_delay == 40);
    for (int i = 1; i < MAX_DROP_ENTITIES; ++i) g_drops[i].active = 1;
    g_inventory[0] = make_stack(BLOCK_DIRT, 3, 0);
    inventory_drop_selected_one();
    assert(g_inventory[0].count == 3 && stack_same_item(&e->stack, &tagged));
    g_game_mode=1;
    assert(player_is_creative());
    inventory_drop_selected_one();
    assert(g_inventory[0].count==3); /* Full entity pool cannot consume the stack. */
    memset(g_drops,0,sizeof(g_drops));
    g_inventory[0]=tagged;
    inventory_drop_selected_one();
    assert(g_inventory[0].count==1 && stack_same_item(&g_inventory[0],&tagged));
    inventory_drop_selected_one();
    inventory_drop_selected_one();
    assert(stack_empty(&g_inventory[0]) && !e[2].active);
    for (int i=0;i<2;i++)
        assert(e[i].active && e[i].stack.count==1 && stack_same_item(&e[i].stack,&tagged));
    g_inventory[0]=make_stack(ITEM_PICKAXE_DIAMOND,1,17);
    inventory_drop_selected_one();
    assert(stack_empty(&g_inventory[0]) && e[2].active && e[2].stack.damage==17);
    g_carried_stack=make_stack(BLOCK_WOOL,4,12);
    creative_mouse_click(-1000,-1000,1);
    assert(g_carried_stack.count==3 && e[3].stack.count==1 && e[3].stack.damage==12);
    creative_mouse_click(-1000,-1000,0);
    assert(stack_empty(&g_carried_stack) && e[4].stack.count==3 && e[4].stack.damage==12);
    g_game_mode=0;
    assert(!player_is_creative());
    puts("Creative finite hotbar drops, full pool and cursor throws passed");
    memset(g_drops, 0, sizeof(g_drops));
    g_inventory[0] = make_stack(BLOCK_STONE, 1, 0);
    assert(inventory_add_stack_partial(&tagged) == 2);
    assert(g_inventory[0].count == 1 && g_inventory[1].enchant_level[0] == 3);
    memset(g_inventory, 0, sizeof(g_inventory));

    flat_set_block(8, 80, 8, BLOCK_SLAB);
    for (int i = 0; i < 3; ++i) {
        assert(spawn_item_stack(8.5f,80.625f,8.5f,make_stack(BLOCK_DIRT,1,0),1));
        e[i].mx = e[i].my = e[i].mz = 0;
        assert(e[i].pickup_delay == 10);
    }
    update_dropped_items();
    assert(!e[0].active && e[1].active && e[1].stack.count == 3 && !e[2].active);
    assert(e[1].pickup_delay == 9 && e[1].age == 1);
    for (int i = 0; i < 30; ++i) update_dropped_items();
    assert(e[1].on_ground && e[1].x == 8.5f && e[1].y == 80.625f && e[1].z == 8.5f);
    e[0] = e[1];
    e[0].stack.count = 62;
    assert(!dropped_items_can_merge_188(e, e+1));
    e[0].stack.count = 1;
    e[0].stack.has_custom_color = 1;
    assert(!dropped_items_can_merge_188(e, e+1));
    e[0].active = 0;
    e[1].age = 5999;
    update_dropped_items();
    assert(!e[1].active);

    /* Crossing zero from the negative side must trigger a merge before tick 25. */
    e[0] = e[1];
    e[0].active = e[1].active = 1;
    e[0].age = e[1].age = 10;
    e[0].x = -0.05f;
    e[0].mx = 0.1f;
    e[1].x = 0.4f;
    e[0].y = e[1].y = 91.0f;
    update_dropped_items();
    assert(!e[0].active && e[1].active && e[1].stack.count == 6);
    memset(g_drops, 0, sizeof(g_drops));

    flat_set_fluid(10,80,10,BLOCK_LAVA,7);
    assert(spawn_item_stack(10.5f,80.7f,10.5f,make_stack(BLOCK_STONE,1,0),1));
    assert(!dropped_item_heat_damage(e));
    e->y = 80.15f;
    e->mx = e->my = e->mz = 0;
    update_dropped_items();
    assert(e->health == 1 && e->my > 0);
    e->y = 80.15f;
    e->my = 0;
    update_dropped_items();
    assert(!e->active);
    assert(spawn_item_stack(5.8f,78.55f,5.8f,make_stack(BLOCK_DIRT,2,0),1));
    assert(dropped_item_touches_player(e));
    e->mx = e->my = e->mz = 0;
    e->pickup_delay = 2;
    update_dropped_items();
    assert(e->active && stack_empty(g_inventory));
    update_dropped_items();
    assert(!e->active && g_inventory[0].count == 2);
    memset(g_inventory, 0, sizeof(g_inventory));
    g_player_pitch = 0;
}

static void test_selection_and_items(void) {
    int rails[] = {BLOCK_RAILS, BLOCK_POWERED_RAIL, BLOCK_DETECTOR_RAIL};
    for (int i = 0; i < 3; ++i) {
        int id = rails[i];
        flat_set_block(8, 64, 8, id);
        for (int m = 0; m < 16; ++m) {
            flat_set_meta_raw(8, 64, 8, m);
            BlockBounds b = block_bounds_for_selection(id, 8, 64, 8);
            assert(b.y1 == (m >= 2 && m <= 5 ? 64.625f : 64.125f));
            int tile = id == BLOCK_RAILS ? (m >= 6 ? 112 : 128) :
                       id == BLOCK_DETECTOR_RAIL ? 195 : (m >= 8 ? 179 : 163);
            assert(block_texture_resolve(id, m, 2) == tile);
        }
    }
    flat_set_block(8,64,8,0);
    assert(block_is_normal_cube_125(BLOCK_STONE) && !block_is_normal_cube_125(BLOCK_ICE));
    ItemStack rail = make_stack(BLOCK_POWERED_RAIL,1,0);
    assert(item_block_tile_for_stack(&rail) == 179);
    ItemIconLayer layers[2];
    for (size_t i = 0; i < ARRAY_COUNT(g_creative_spawn_egg_damage_125); ++i) {
        ItemStack egg = make_stack(ITEM_MONSTER_PLACER,1,g_creative_spawn_egg_damage_125[i]);
        assert(item_icon_layers(&egg,layers) == 2);
        assert(layers[0].tile == 153 && layers[1].tile == 169);
        assert(layers[0].rgb != layers[1].rgb);
    }
    ItemStack potion = make_stack(ITEM_POTION,1,16384);
    assert(item_icon_layers(&potion,layers) == 2 && layers[0].tile == 141 && layers[1].tile == 154);
    potion.damage = 0;
    assert(item_icon_layers(&potion,layers) == 2 && layers[1].tile == 140);
    assert(stack_limit_for_id(ITEM_EXP_BOTTLE) == 64 && stack_limit_for_id(ITEM_FISHING_ROD) == 1);
    assert(item_max_damage(ITEM_WOODEN_SHOVEL) == 59 && item_max_damage(ITEM_STONE_SHOVEL) == 131);
    assert(item_max_damage(ITEM_PLATE_DIAMOND) == 528 && item_max_damage(ITEM_FISHING_ROD) == 64);
}

static void test_release_recipes(void) {
    assert(ARRAY_COUNT(craft_recipes) == 182);
    for (size_t i = 0; i < ARRAY_COUNT(craft_recipes); ++i) {
        const CraftRecipe *r = &craft_recipes[i];
        for (int w = 2; w <= 3; ++w) {
            if (r->width > w || r->height > w || r->occupied > w*w) continue;
            for (int mirror = 0; mirror <= 1; ++mirror) {
                ItemStack grid[9] = {0};
                int n = r->width ? r->width*r->height : r->occupied;
                for (int j = 0; j < n; ++j) {
                    CraftIngredient a = r->inputs[j];
                    if (!a.id) continue;
                    int slot = mirror ? w*w-1-j : j;
                    if (r->width) {
                        int x = j % r->width, y = j / r->width;
                        slot = mirror ? (w-r->height+y)*w + w-1-x : y*w+x;
                    }
                    grid[slot] = make_stack(a.id, 1, a.meta < 0 ? 0 : a.meta);
                }
                ItemStack result = crafting_output_for_grid(grid,w,w);
                assert(result.id == r->id && result.damage == r->meta && result.count == r->count);
            }
        }
    }
    ItemStack grid[4] = {0};
    grid[3] = make_stack(BLOCK_LOG,1,3);
    ItemStack result = crafting_output_for_grid(grid,2,2);
    assert(result.id == BLOCK_PLANKS && result.damage == 3 && result.count == 4);
    grid[3] = make_stack(ITEM_PICKAXE_IRON,1,200);
    grid[0] = make_stack(ITEM_PICKAXE_IRON,1,180);
    result = crafting_output_for_grid(grid,2,2);
    assert(result.id == ITEM_PICKAXE_IRON && result.damage == 105);
    grid[1] = make_stack(BLOCK_STONE,1,0);
    result = crafting_output_for_grid(grid,2,2);
    assert(stack_empty(&result));
    g_screen = SCREEN_WORKBENCH;
    int cake[] = {335,335,335,353,344,353,296,296,296};
    for (int i = 0; i < 9; ++i) g_workbench_grid[i] = make_stack(cake[i],1,0);
    assert(inventory_take_crafting_output() && g_carried_stack.id == ITEM_CAKE);
    for (int i = 0; i < 3; ++i) assert(g_inventory[i].id == ITEM_BUCKET_EMPTY);
    memset(g_inventory,0,sizeof(g_inventory));
    stack_clear(&g_carried_stack);

    FurnaceTile ft = {0};
    ft.slots[0] = make_stack(BLOCK_LOG,2,3);
    ft.slots[2] = make_stack(ITEM_COAL,1,0);
    assert(!furnace_can_smelt(&ft));
    stack_clear(&ft.slots[2]);
    furnace_smelt_item(&ft);
    furnace_smelt_item(&ft);
    assert(ft.slots[2].id == ITEM_COAL && ft.slots[2].damage == 1 && ft.slots[2].count == 2);
    assert(furnace_output(BLOCK_CACTUS).damage == 2 && furnace_output(BLOCK_LAPIS_ORE).damage == 4);
    int totals[] = {7,12,15,20,11};
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 4; ++j) g_armor_inventory[3-j] = make_stack(298+4*i+j,1,30);
        assert(armor_total_value() == totals[i]);
    }
    armor_apply_damage_reduction(11);
    assert(g_armor_inventory[0].damage == 32 && armor_total_value() == 11);
    memset(g_armor_inventory,0,sizeof(g_armor_inventory));
    armor_sync_player_armor();
    g_player_damage_remainder = 0;
    assert(harvest_stack(BLOCK_WOOL,14,NULL).damage == 14);
    assert(harvest_stack(BLOCK_GLASS,0,NULL).count == 0);
    assert(harvest_stack(BLOCK_CLAY,0,NULL).count == 4);
    assert(harvest_stack(BLOCK_LAPIS_ORE,0,NULL).damage == 4);
}

static void test_use_actions(void) {
    g_game_mode = 0;
    g_screen = SCREEN_INGAME;
    g_selected_hotbar_slot = 0;
    g_right_use_button_down = 1;
    g_inventory[0] = make_stack(ITEM_POTION,1,8194);
    assert(try_use_potion_item(g_inventory));
    for (int i=0; i<31; ++i) update_food_use_tick();
    assert(g_inventory[0].id == ITEM_POTION && !player_has_potion(PEX_POTION_SPEED));
    update_food_use_tick();
    assert(g_inventory[0].id == ITEM_GLASS_BOTTLE && player_has_potion(PEX_POTION_SPEED));
    g_inventory[0] = make_stack(ITEM_BUCKET_MILK,1,0);
    assert(try_eat_held_food(g_inventory));
    ingame_right_release();
    assert(!g_food_ticks_left && player_has_potion(PEX_POTION_SPEED));
    assert(try_eat_held_food(g_inventory));
    for (int i=0; i<32; ++i) update_food_use_tick();
    assert(g_inventory[0].id == ITEM_BUCKET_EMPTY && !player_has_potion(PEX_POTION_SPEED));
    flat_set_block(8,80,8,BLOCK_CAKE);
    g_player_food_level = 8;
    for (int i=0; i<6; ++i) assert(use_simple_block(BLOCK_CAKE,8,80,8,1,g_inventory));
    assert(g_player_food_level == 20 && flat_get_block(8,80,8) == 0);
    flat_set_block(8,80,8,BLOCK_CAULDRON);
    g_inventory[0] = make_stack(ITEM_BUCKET_WATER,1,0);
    assert(use_simple_block(BLOCK_CAULDRON,8,80,8,1,g_inventory));
    assert(flat_get_meta(8,80,8)==3 && g_inventory[0].id == ITEM_BUCKET_EMPTY);
    g_inventory[0] = make_stack(ITEM_GLASS_BOTTLE,1,0);
    assert(use_simple_block(BLOCK_CAULDRON,8,80,8,1,g_inventory));
    assert(flat_get_meta(8,80,8)==2 && g_inventory[0].id == ITEM_POTION);
    flat_set_block(8,80,8,0);
    g_right_use_button_down = 0;
    g_player_x = 8.5f; g_player_y = 68.5f; g_player_z = 8.5f;
    g_player_yaw = g_player_pitch = 0;
    flat_set_block(8,68,9,BLOCK_STONE);
    g_inventory[0] = make_stack(BLOCK_PLANKS,3,0);
    g_equipped_item = g_inventory[0];
    g_equipped_slot = g_selected_hotbar_slot;
    for (int creative=0; creative<=1; ++creative) {
        g_game_mode = creative;
        g_equipped_progress = 1;
        g_right_click_delay_timer = 0;
        ingame_right_click();
        assert(flat_get_block(8,68,8)==0 && g_inventory[0].count==3);
        assert(g_equipped_progress == (creative ? 0.f : 1.f));
    }
    update_equipped_item();
    assert(g_equipped_progress == 0.4f);
    update_equipped_item();
    update_equipped_item();
    assert(g_equipped_progress == 1.f);
    flat_set_block(8,68,9,0);
    g_game_mode = 0;
    for (int z=8; z<12; ++z) flat_set_block(8,68,z,0);
    flat_set_block(8,68,12,BLOCK_STONE);
    for (int z=11; z>=10; --z) {
        FlatRayHit target = flat_raycast();
        assert(target.hit && target.bz==z+1 && target.face==2);
        ingame_right_click();
        ingame_right_release();
        assert(flat_get_block(8,68,z)==BLOCK_PLANKS && g_right_click_delay_timer==4);
    }
    assert(g_inventory[0].count==1);
    for (int z=10; z<=12; ++z) flat_set_block(8,68,z,0);
    g_game_mode = 1;
    g_inventory[0] = make_stack(ITEM_ENDER_PEARL,2,0);
    assert(!try_throw_item(g_inventory,0) && g_inventory[0].count == 2);
    g_game_mode = 0;
    int ids[] = {ITEM_SNOWBALL, ITEM_EGG, ITEM_ENDER_PEARL};
    int types[] = {FLAT_PROJECTILE_SNOWBALL, FLAT_PROJECTILE_EGG, FLAT_PROJECTILE_PEARL};
    for (int i=0; i<3; ++i) {
        g_inventory[0] = make_stack(ids[i],2,0);
        assert(try_throw_item(g_inventory,0) && g_inventory[0].count == 1);
        assert(g_projectiles[0].active && g_projectiles[0].type == types[i]);
        FILE *file = tmpfile();
        assert(file);
        pex_write_projectile_125(file, &g_projectiles[0]);
        rewind(file);
        FlatProjectile restored;
        assert(pex_read_projectile_125(file,&restored) && restored.active && restored.type == types[i]);
        fclose(file);
        g_projectiles[0].active = 0;
    }
}

static void test_end_rails_commands(void) {
    g_mp_connected = 0;
    for (int i = 8; i <= 10; ++i) flat_set_block(i,90,8,BLOCK_POWERED_RAIL);
    for (int i = 8; i <= 10; ++i) assert(flat_get_meta(i,90,8)==1);
    flat_set_meta_raw(9,90,8,9);
    flat_set_block(10,90,8,0);
    assert(flat_get_meta(9,90,8)==9);
    flat_set_block(10,91,8,BLOCK_DETECTOR_RAIL);
    assert(flat_get_meta(9,90,8)==10);
    flat_set_block(9,90,11,BLOCK_RAILS);
    flat_set_block(10,90,11,BLOCK_RAILS);
    flat_set_block(9,90,12,BLOCK_RAILS);
    assert(flat_get_meta(9,90,11)==6);
    flat_set_block(9,90,12,0);
    assert(flat_get_meta(9,90,11)==1);

    FlatDirectMeshBuilder mesh;
    flat_set_block(8,92,8,BLOCK_END_PORTAL_FRAME);
    for (int eye = 0; eye <= 1; ++eye) {
        flat_set_meta_raw(8,92,8,eye*4);
        flat_direct_begin(&mesh);
        draw_special_block_model(BLOCK_END_PORTAL_FRAME,8,92,8);
        flat_direct_end();
        assert(mesh.vcount == (eye ? 48 : 24));
        flat_direct_free_builder(&mesh);
    }
    g_opts.sf_gamma = 0;
    unsigned int normal = flat_current_lightmap_version();
    g_current_dimension = PEX_DIM_END;
    assert(normal != flat_current_lightmap_version());
    float r,g,b;
    flat_lightmap_color(0,&r,&g,&b);
    assert(fabsf(r-0.2412f)<0.0001f && fabsf(g-0.2988f)<0.0001f && fabsf(b-0.27f)<0.0001f);
    flat_lightmap_color(14<<4,&r,&g,&b);
    assert(r>0.9f && g>0.8f);
    flat_set_block(8,94,8,BLOCK_OBSIDIAN);
    flat_set_block(8,95,8,BLOCK_BEDROCK);
    passive_dragon_crystals_seed_125();
    assert(passive_dragon_crystal_count_active_125()==1 && g_dragon_crystals_125[0].y==96);
    g_current_dimension = 0;

    g_opts.sf_particles = 0;
    g_next_dig_particle = 0;
    FlatProjectile bottle = {0};
    bottle.active = 1; bottle.type = FLAT_PROJECTILE_XP_BOTTLE;
    pex_projectile_impact(&bottle);
    assert(!bottle.active && g_next_dig_particle == 108);
    for (int n=0; n<108; ++n)
        assert(g_dig_particles[n].kind == (n<8 ? PARTICLE_FOOD : PARTICLE_SPELL));

    memset(g_drops,0,sizeof(g_drops));
    assert(handle_local_chat_command("/give Player 35 3 14"));
    assert(g_drops[0].active && g_drops[0].stack.damage==14 && g_drops[0].stack.count==3);
    assert(handle_local_chat_command("/give other 1") && !g_drops[1].active);
    player_xp_reset();
    assert(handle_local_chat_command("/xp Player 15") && g_player_xp_total==15);
    assert(handle_local_chat_command("/xp 5001") && g_player_xp_total==15);
    assert(handle_local_chat_command("/gamemode Player 1") && g_game_mode==1);
    assert(handle_local_chat_command("/gamemode Player 0") && g_game_mode==0);
    assert(handle_local_chat_command("/save-off") && g_local_autosave_paused);
    assert(handle_local_chat_command("/save-on") && !g_local_autosave_paused);
    assert(handle_local_chat_command("/toggledownfall") && g_local_downfall);
    assert(handle_local_chat_command("/toggledownfall") && !g_local_downfall);
    g_world_time = 23999;
    assert(handle_local_chat_command("/time add 2") && g_world_time==24001);
    assert(handle_local_chat_command("/time set 9999999999999999999999") && g_world_time==24001);
    g_mp_connected = 1;
    assert(!handle_local_chat_command("/xp 1") && g_player_xp_total==15);
    g_mp_connected = 0;
}

static void test_repair_boundaries(void) {
    const int ids[] = {0,1,2,3,4,5,6,16,17,18,19,20,21,32,33,34,35,48,49,50,51};
    for (int i=0; i<ARRAY_COUNT(ids); ++i) {
        ItemStack s = make_stack(313,1,0), loaded;
        assert(!item_stack_set_enchant_125(&s,7,1));
        assert(!item_stack_set_enchant_125(&s,ids[i],0));
        assert(item_stack_set_enchant_125(&s,ids[i],2));
        assert(item_stack_has_enchants_125(&s));
        FILE *f = tmpfile();
        assert(f);
        pex_write_item_stack_125(f,&s);
        rewind(f);
        assert(pex_read_item_stack_125(f,&loaded,37));
        fclose(f);
        assert(item_stack_enchant_level_125(&loaded,ids[i])==2);
    }
    flat_set_block(8,90,9,BLOCK_LEAVES);
    assert(!ladder_orientation(8,90,8,2));
    flat_set_block(8,90,9,BLOCK_VINE);
    assert(!ladder_orientation(8,90,8,2));
    flat_set_block(8,90,9,BLOCK_STONE);
    assert(ladder_orientation(8,90,8,5)==2);
    flat_set_block(8,90,9,0);
    flat_set_block(8,90,8,BLOCK_CHEST);
    BlockBounds b = block_bounds_for_selection(BLOCK_CHEST,8,90,8);
    assert(b.x0==8 && b.x1==9 && b.z0==8 && b.z1==9 && b.y0==90 && b.y1==91);
    assert(flat_player_aabb_collides(9.28f,92.57f,8.5f));
    assert(flat_player_has_sneak_support(9.29f,92.62f,9.29f));
    assert(!flat_player_has_sneak_support(9.31f,92.62f,9.31f));
    flat_set_block(8,89,8,BLOCK_STONE);
    flat_set_block(8,90,8,BLOCK_SAND);
    g_player_x = g_player_z = 8.5f;
    g_player_y = 91.62f;
    assert(flat_player_aabb_collides(8.6f,g_player_y,8.5f));
    assert(!player_collision_query(8.6f,g_player_y,8.5f,1));
    flat_set_block(9,90,8,BLOCK_STONE);
    assert(player_collision_query(8.8f,g_player_y,8.5f,1));
    flat_set_block(9,90,8,0);
    flat_set_block(8,89,8,0);
    flat_set_block(8,90,8,0);
}

static void test_enchanting_and_maps(void) {
    /* Fancraft EnchantmentHelper, 1024 seeds per item, three offers then a roll. */
    const int ids[]={261,283,278,310,313,303,267};
    const uint64_t expected[]={0x43079035f01f5b80ULL,0x6b5f2240707c420bULL,0x529eaabea918174eULL,
        0x93e25093fbd6b475ULL,0x39ad0b2c18191d29ULL,0xdd8dea5b0cd6c915ULL,0x6de473f5ae6e468dULL};
    for (int i=0;i<ARRAY_COUNT(ids);i++) {
        uint64_t hash=0;
        for (int k=0;k<1024;k++) {
            JavaRandom rng;
            jr_set_seed(&rng,k);
            ItemStack s=make_stack(ids[i],1,0);
            for (int j=0;j<3;j++) hash=hash*31+enchant_cost(&rng,j,k%33);
            enchant_roll(&rng,&s,1+k%50);
            for (int n=0;n<PEX_ITEMSTACK_ENCHANT_MAX && s.enchant_level[n];n++) {
                hash=hash*31+s.enchant_id[n];
                hash=hash*31+s.enchant_level[n];
            }
            hash=hash*31+99;
        }
        assert(hash==expected[i]);
    }
    g_player_dead=g_game_mode=g_mp_connected=g_current_dimension=0;
    g_screen=SCREEN_INGAME;
    g_player_x=g_player_z=8.5f;
    g_player_y=202;
    g_player_pitch=90;
    g_player_yaw=0;
    g_selected_hotbar_slot=0;
    stack_clear(g_inventory);
    memset(g_workbench_grid,0,sizeof(g_workbench_grid));
    flat_set_block_raw(8,200,8,BLOCK_ENCHANTMENT_TABLE);
    flat_set_block_raw(10,200,10,BLOCK_BOOKSHELF);
    flat_set_block_raw(9,201,10,BLOCK_BOOKSHELF);
    flat_set_block_raw(10,201,9,BLOCK_BOOKSHELF);
    assert(enchant_shelves(8,200,8)==3);
    flat_set_block_raw(9,201,9,BLOCK_GLASS);
    assert(enchant_shelves(8,200,8)==0);
    flat_set_block_raw(9,201,9,0);
    ingame_right_click();
    assert(g_screen==SCREEN_WORKBENCH && g_enchant.active);
    int x=(g_gui_w-176)/2, y=(g_gui_h-166)/2;
    g_carried_stack=make_stack(BLOCK_STONE,3,0);
    inventory_mouse_click(x+25,y+47,0);
    assert(g_carried_stack.count==2 && g_workbench_grid[0].count==1 && !g_enchant.cost[0]);
    inventory_mouse_click(x+25,y+47,0);
    assert(g_carried_stack.count==2 && g_workbench_grid[0].count==1);
    stack_clear(&g_carried_stack);
    inventory_mouse_click(x+25,y+47,0);
    assert(g_carried_stack.count==1 && stack_empty(g_workbench_grid));
    g_carried_stack=make_stack(ITEM_SWORD_GOLD,1,0);
    inventory_mouse_click(x+25,y+47,0);
    int cost=g_enchant.cost[2];
    assert(cost>0 && g_enchant.cost[0] && g_enchant.cost[1]);
    g_player_xp_level=cost-1;
    inventory_mouse_click(x+61,y+53,0);
    assert(!item_stack_has_enchants_125(g_workbench_grid) && g_player_xp_level==cost-1);
    g_player_xp_level=cost+3;
    inventory_mouse_click(x+61,y+53,0);
    assert(item_stack_has_enchants_125(g_workbench_grid) && g_player_xp_level==3);
    assert(!g_enchant.cost[2] && !enchant_select(2));
    inventory_mouse_click(x+25,y+47,0);
    FILE *f=tmpfile();
    assert(f);
    pex_write_item_stack_125(f,&g_carried_stack);
    rewind(f);
    ItemStack loaded={0};
    assert(pex_read_item_stack_125(f,&loaded,41) && stack_same_item(&loaded,&g_carried_stack));
    fclose(f);
    g_carried_stack=make_stack(ITEM_BOW,1,0);
    inventory_mouse_click(x+25,y+47,0);
    g_game_mode=1;
    g_player_xp_level=0;
    assert(enchant_select(0) && !g_player_xp_level);
    memset(g_drops,0,sizeof(g_drops));
    ItemStack enchanted_bow=g_workbench_grid[0];
    flat_set_block_raw(8,200,8,0);
    enchant_tick();
    assert(g_drops[0].active && stack_same_item(&g_drops[0].stack,&enchanted_bow));
    PassiveMob mob={0};
    ItemStack rare=passive_make_random_enchanted_equipment_125(ITEM_SWORD_GOLD);
    assert(item_stack_has_enchants_125(&rare));
    passive_mob_drop_itemstack_125(&mob,rare);
    assert(g_drops[1].active && stack_same_item(&g_drops[1].stack,&rare));
    memset(g_drops,0,sizeof(g_drops));
    assert(!g_enchant.active && g_screen==SCREEN_INGAME && stack_empty(g_workbench_grid));
    g_game_mode=0;
    flat_set_block_raw(10,200,10,0);
    flat_set_block_raw(9,201,10,0);
    flat_set_block_raw(10,201,9,0);

    memset(g_armor_inventory,0,sizeof(g_armor_inventory));
    for (int i=0;i<4;i++) {
        g_armor_inventory[i]=make_stack(313-i,1,0);
        assert(item_stack_set_enchant_125(g_armor_inventory+i,i+1,4));
    }
    assert(protection_points(pex_damage_source_simple(PEX_DAMAGE_FALL))==22);
    assert(protection_points(pex_damage_source_simple(PEX_DAMAGE_EXPLOSION))==11);
    assert(protection_points(pex_damage_source_simple(PEX_DAMAGE_FIREBALL))==22);
    assert(protection_points(pex_damage_source_simple(PEX_DAMAGE_GENERIC))==0);
    assert(item_stack_set_enchant_125(g_armor_inventory,0,4));
    assert(!protection_points(pex_damage_source_simple(PEX_DAMAGE_OUT_OF_WORLD)));
    PexDamageSource fall=pex_damage_source_simple(PEX_DAMAGE_FALL);
    assert(protection_points(fall)==25);
    for (int i=0;i<100;i++) {
        g_player_damage_remainder=4;
        int reduced=apply_enchanted_protection(25,fall);
        assert(reduced>=5 && reduced<=12 && g_player_damage_remainder==4);
    }
    g_hearts_life=g_player_damage_remainder=0;
    g_player_health=20;
    assert(player_attack_entity_from(fall,25));
    assert(g_player_health>=8 && g_player_health<=15);
    g_player_health=20;
    g_player_hurt_time=g_hearts_life=g_player_damage_remainder=0;
    memset(g_armor_inventory,0,sizeof(g_armor_inventory));

    /* Material map color indices from the supplied Release client, IDs 1–124. */
    static const unsigned char palette[]={
        11,1,10,11,13,7,11,12,12,4,4,2,2,11,11,11,
        13,7,3,0,11,11,11,11,13,3,0,0,11,3,7,7,
        11,11,3,11,7,7,7,7,6,6,11,11,11,4,13,11,
        11,0,0,11,13,13,0,11,6,13,7,10,11,11,13,13,
        0,0,11,13,0,11,6,13,11,11,0,0,0,8,5,8,
        7,9,7,13,13,7,11,2,0,0,7,0,0,0,13,13,
        9,11,13,13,6,0,7,7,7,7,13,11,11,1,7,11,
        11,11,7,11,6,6,0,0,11,7,0,0,
    };
    for (int i=0;i<ARRAY_COUNT(palette);i++) assert(pex_map_top_block_color_index(i+1)==palette[i]);

    /* Fancraft ItemMap on synthetic 8x8 plots with a glass roof. */
    const int colors[][2]={{41,41},{50,49},{49,48},{48,48}};
    PexMapData map={.active=1,.scale=3};
    for (int mode=0;mode<4;mode++) {
        for (int xx=0;xx<8;xx++) for (int z=0;z<16;z++) {
            flat_set_block_raw(xx,201,z,BLOCK_GLASS);
            for (int h=190;h<=200;h++) {
                int depth=mode==1 || (mode==2 && xx<4) ? 2 : 10;
                int id=mode ? (h>200-depth ? BLOCK_STILL_WATER : BLOCK_STONE) :
                    (xx<4 ? BLOCK_DIRT : (xx+z)%2 ? BLOCK_COBBLESTONE : BLOCK_STONE);
                flat_set_block_raw(xx,h,z,id);
            }
        }
        double height=201;
        for (int z=0;z<2;z++) assert(pex_map_column_color(&map,64,64+z,&height)==colors[mode][z]);
        assert(height==201);
    }
    for (int xx=0;xx<8;xx++) for (int z=0;z<16;z++) for (int h=190;h<=201;h++) flat_set_block_raw(xx,h,z,0);
    assert(held_map_tilt(0)==1 && held_map_tilt(90)==0);
    assert(fabsf(held_map_tilt(27)-.5f)<.00001f);
    JavaRandom names;
    jr_set_seed(&names,12345);
    char phrase[48];
    enchant_phrase(&names,phrase); assert(!strcmp(phrase,"beast xyzzy grow"));
    enchant_phrase(&names,phrase); assert(!strcmp(phrase,"stale ball cold sphere"));
    enchant_phrase(&names,phrase); assert(!strcmp(phrase,"undead undead inside"));
    float px,pz;
    int rotation;
    g_player_x=4; g_player_z=-8; g_player_yaw=90;
    assert(map_marker(&map,&px,&pz,&rotation) && px==64.5f && pz==63.5f && rotation==4);
    g_player_x=513;
    assert(!map_marker(&map,&px,&pz,&rotation));
    g_player_x=g_player_z=0;
    g_current_dimension=map.dimension=PEX_DIM_NETHER;
    for (int i=0;i<16;i++) pex_map_update_data(&map);
    assert(map.colors[64+70*128] && map.colors[64+71*128]);
    assert(!map.colors[65+71*128] && !map.colors[64+72*128]);
    g_current_dimension=0;
    assert(pex_map_gui_color(42)==0xb76a2f && pex_map_gui_color(54)==0x685332);
    puts("Enchanting offers, weighted rolls, protection, table transactions and map samples passed");
}

static void test_bow_enchantments(void) {
    memset(g_inventory,0,sizeof(g_inventory));
    memset(g_projectiles,0,sizeof(g_projectiles));
    g_game_mode = g_selected_hotbar_slot = g_mp_connected = 0;
    ItemStack *bow = g_inventory;
    *bow = make_stack(ITEM_BOW,1,0);
    assert(item_stack_set_enchant_125(bow,PEX_ENCHANT_INFINITY,1));
    assert(item_stack_set_enchant_125(bow,PEX_ENCHANT_FLAME,1));
    assert(item_stack_set_enchant_125(bow,PEX_ENCHANT_POWER,2));
    assert(item_stack_set_enchant_125(bow,PEX_ENCHANT_PUNCH,2));
    assert(!try_start_bow_item_use(bow));
    g_inventory[1] = make_stack(ITEM_ARROW,1,0);
    assert(try_start_bow_item_use(bow));
    g_bow_use_ticks = 1;
    assert(!release_bow_item_use() && !bow->damage && !g_projectiles[0].active);
    assert(try_start_bow_item_use(bow));
    g_bow_use_ticks = 10;
    assert(release_bow_item_use() && bow->damage==1 && g_inventory[1].count==1);
    FlatProjectile *arrow = g_projectiles;
    assert(!arrow->critical && !arrow->player_arrow && arrow->arrow_knockback==2 && arrow->fire_ticks==2000);
    arrow->mx = 3; arrow->my = arrow->mz = 0;
    *bow = make_stack(ITEM_BOW,1,0);
    assert(pex_projectile_attack_damage_125(arrow)==11);
    assert(try_start_bow_item_use(bow));
    g_bow_use_ticks = 20;
    assert(release_bow_item_use() && stack_empty(g_inventory+1));
    assert(g_projectiles[1].player_arrow && g_projectiles[1].critical && !g_projectiles[1].fire_ticks);
    g_game_mode = 1;
    assert(try_start_bow_item_use(bow));
    g_bow_use_ticks = 20;
    assert(release_bow_item_use() && !g_projectiles[2].player_arrow && bow->damage==1);
    g_game_mode = 0;
}

static void test_harvest_and_melee(void) {
    memset(g_player_potion_effects,0,sizeof(g_player_potion_effects));
    g_game_mode = g_mp_connected = g_selected_hotbar_slot = g_player_dead = 0;
    ItemStack *held = g_inventory;
    *held = make_stack(ITEM_PICKAXE_DIAMOND,1,0);
    assert(item_stack_set_enchant_125(held,PEX_ENCHANT_SILK_TOUCH,1));
    assert(harvest_stack(BLOCK_GLASS,0,held).id == BLOCK_GLASS);
    assert(!harvest_stack(BLOCK_GLASS_PANE,0,held).count);
    assert(!harvest_stack(BLOCK_ICE,0,held).count);
    assert(harvest_stack(BLOCK_LEAVES,7,held).damage == 7);
    ItemStack slab = harvest_stack(BLOCK_DOUBLE_SLAB,3,held);
    assert(slab.id == BLOCK_SLAB && slab.count == 1 && slab.damage == 3);
    assert(harvest_stack(BLOCK_REDSTONE_ORE_GLOWING,0,held).id == BLOCK_REDSTONE_ORE);

    *held = make_stack(ITEM_PICKAXE_DIAMOND,1,0);
    assert(item_stack_set_enchant_125(held,PEX_ENCHANT_FORTUNE,3));
    int diamonds[5] = {0};
    const int ranges[][3] = {{BLOCK_LAPIS_ORE,4,32},{BLOCK_REDSTONE_ORE,4,8},
        {BLOCK_GLOWSTONE,2,4},{BLOCK_MELON,3,9},{BLOCK_NETHER_WART,2,7}};
    for (unsigned i=0; i<sizeof(ranges)/sizeof(*ranges); ++i) {
        int low = 100, high = 0;
        for (int j=0; j<2000; ++j) {
            int n = harvest_stack(ranges[i][0],7,held).count;
            if (n < low) low = n;
            if (n > high) high = n;
            ItemStack d = harvest_stack(BLOCK_DIAMOND_ORE,0,held);
            assert(d.id == ITEM_DIAMOND && d.count >= 1 && d.count <= 4);
            ++diamonds[d.count];
            assert(harvest_stack(BLOCK_GRAVEL,0,held).id == ITEM_FLINT);
        }
        assert(low == ranges[i][1] && high == ranges[i][2]);
    }
    assert(diamonds[1] > 3600 && diamonds[1] < 4400);
    for (int i=2; i<=4; ++i) assert(diamonds[i] > 1700 && diamonds[i] < 2300);
    assert(item_stack_set_enchant_125(held,PEX_ENCHANT_UNBREAKING,3));
    int worn = 0;
    for (int i=0; i<4000; ++i) {
        held->damage = 0;
        damage_held_item(held,2);
        assert(!held->damage || held->damage == 2);
        worn += held->damage != 0;
    }
    assert(worn > 850 && worn < 1150);

    g_break_x = g_break_z = 7; g_break_y = 84;
    *held = make_stack(ITEM_SHEARS,1,0);
    const int cuts[][4] = {{BLOCK_WEB,ITEM_STRING,0,1},{BLOCK_LEAVES,BLOCK_LEAVES,3,2},
                           {BLOCK_DEAD_BUSH,BLOCK_DEAD_BUSH,0,2},{BLOCK_VINE,BLOCK_VINE,0,3}};
    g_player_food_exhaustion = 0;
    for (int i=0; i<4; ++i) {
        memset(g_drops,0,sizeof(g_drops));
        flat_set_block(7,84,7,cuts[i][0]);
        flat_set_meta_raw(7,84,7,i==1 ? 7 : 0);
        break_target_block();
        assert(g_drops[0].active && g_drops[0].stack.id == cuts[i][1]);
        assert(g_drops[0].stack.damage == cuts[i][2] && held->damage == cuts[i][3]);
    }
    assert(fabsf(g_player_food_exhaustion-.025f)<1e-6f);
    int seeds = 0;
    for (int i=0; i<100; ++i) {
        memset(g_drops,0,sizeof(g_drops));
        flat_set_block_raw(7,83,7,0);
        flat_set_block_raw(7,84,7,BLOCK_CROPS);
        flat_set_meta_raw(7,84,7,7);
        unsupported_block_neighbor_cleanup(7,83,7);
        assert(!flat_get_block(7,84,7) && g_drops[0].active && g_drops[0].stack.id == ITEM_WHEAT);
        for (int k=1; k<MAX_DROP_ENTITIES; ++k)
            if (g_drops[k].active && g_drops[k].stack.id == ITEM_SEEDS) seeds += g_drops[k].stack.count;
    }
    assert(seeds > 100 && seeds < 220);

    PassiveMob *m = g_passive_mobs;
    *m = (PassiveMob){.active=1,.type=PASSIVE_MOB_COW,.health=10,.x=8,.z=10};
    *held = make_stack(ITEM_WOODEN_SWORD,1,0);
    assert(item_stack_set_enchant_125(held,PEX_ENCHANT_SMITE,2));
    assert(!player_melee_enchantment_roll(held,m));
    m->type = PASSIVE_MOB_ZOMBIE;
    int seen = 0;
    for (int i=0; i<256; ++i) seen |= 1 << player_melee_enchantment_roll(held,m);
    assert(seen == 0x1fe);
    m->type = PASSIVE_MOB_CAVE_SPIDER;
    assert(!player_melee_enchantment_roll(held,m));
    assert(item_stack_set_enchant_125(held,PEX_ENCHANT_BANE,1));
    seen = 0;
    for (int i=0; i<256; ++i) seen |= 1 << player_melee_enchantment_roll(held,m);
    assert(seen == 0x1e);
    m->type = PASSIVE_MOB_COW;
    assert(item_stack_set_enchant_125(held,PEX_ENCHANT_SHARPNESS,1));
    seen = 0;
    for (int i=0; i<256; ++i) seen |= 1 << player_melee_enchantment_roll(held,m);
    assert(seen == 0xe);

    g_player_x = g_player_z = 8.5f; g_player_y = 101.f;
    g_player_on_ground = 0; g_player_fall_distance = 1; g_player_riding_passive_mob = -1;
    flat_set_block_raw(8,99,8,0);
    assert(player_melee_can_crit());
    flat_set_block_raw(8,99,8,BLOCK_VINE);
    assert(!player_melee_can_crit());
    flat_set_block_raw(8,99,8,BLOCK_WATER);
    assert(!player_melee_can_crit());
    flat_set_block_raw(8,99,8,0);
    g_player_potion_effects[PEX_POTION_BLINDNESS].duration = 10;
    assert(!player_melee_can_crit());
    g_player_potion_effects[PEX_POTION_BLINDNESS].duration = 0;
    g_player_riding_passive_mob = 1;
    assert(!player_melee_can_crit());
    g_player_riding_passive_mob = -1;
    *held = make_stack(ITEM_DIAMOND_SWORD,1,0);
    seen = 0;
    for (int i=0; i<128; ++i) {
        m->damage_cooldown = 0;
        m->health = 20;
        player_melee_hit_125(m);
        assert(m->health >= 9 && m->health <= 13);
        seen |= 1 << (13 - m->health);
    }
    assert(seen == 31);
    memset(g_melee_bursts,0,sizeof(g_melee_bursts));
    g_next_dig_particle = g_opts.sf_particles = 0;
    m->width = .8f; m->height = 1.4f;
    m->health = 40; m->damage_cooldown = 0;
    m->mx = m->my = m->mz = 0;
    *held = make_stack(ITEM_DIAMOND_SWORD,1,0);
    assert(item_stack_set_enchant_125(held,PEX_ENCHANT_SHARPNESS,1));
    assert(item_stack_set_enchant_125(held,PEX_ENCHANT_KNOCKBACK,1));
    g_player_yaw = 0;
    player_set_sprinting_125(1);
    player_melee_hit_125(m);
    assert(!g_player_sprinting && m->mz > 1.f && fabsf(m->my - .5f) < .00001f);
    for (int tick=0, start=0; tick<3; ++tick) {
        int normal = 0, magic = 0;
        for (int i=start; i<g_next_dig_particle; ++i) {
            DigParticle *p = &g_dig_particles[i];
            if (p->kind != PARTICLE_CRIT) continue;
            assert(fabsf(p->x-m->x) <= .2f);
            normal += p->tile == 65;
            magic += p->tile == 66 && p->r < p->g && p->g < p->b;
        }
        assert(normal && magic && normal <= 16 && magic <= 16);
        start = g_next_dig_particle;
        m->x += 1;
        update_melee_particles();
        if (tick == 2) assert(start == g_next_dig_particle);
    }
    int before = g_next_dig_particle;
    m->prev_health = 100;
    player_set_sprinting_125(1);
    player_melee_hit_125(m);
    assert(g_player_sprinting && before == g_next_dig_particle);
    player_set_sprinting_125(0);

    m->health = 10;
    m->damage_cooldown = 0;
    g_player_on_ground = 1;
    assert(!player_melee_can_crit());
    g_player_food_exhaustion = 0;
    *held = make_stack(ITEM_WOODEN_SWORD,1,0);
    assert(item_stack_set_enchant_125(held,PEX_ENCHANT_FIRE_ASPECT,2));
    player_melee_hit_125(m);
    assert(m->health == 6 && m->burn_time == 160 && held->damage == 1);
    m->burn_time = 0;
    player_melee_hit_125(m);
    assert(m->health == 6 && m->burn_time == 160 && held->damage == 2);
    assert(fabsf(g_player_food_exhaustion-.6f)<1e-6f);
    *held = make_stack(ITEM_WOODEN_AXE,1,57);
    player_melee_hit_125(m);
    assert(held->damage == 59);
    g_game_mode = 1;
    player_melee_hit_125(m);
    assert(held->damage == 59);
    g_game_mode = 0;
    player_melee_hit_125(m);
    assert(stack_empty(held));
    memset(m,0,sizeof(*m));
    memset(g_drops,0,sizeof(g_drops));
}

static void test_survival_modifiers(void) {
    g_player_x = g_player_z = 8.5f;
    g_player_y = 100.5f;
    g_player_on_ground = 1;
    g_game_mode = g_mp_connected = g_selected_hotbar_slot = 0;
    memset(g_player_potion_effects,0,sizeof(g_player_potion_effects));
    ItemStack *held = g_inventory;
    *held = make_stack(ITEM_PICKAXE_DIAMOND,1,0);
    ItemStack other = *held;
    other.enchant_id[0] = 32;
    assert(stack_same_item(&other,held));
    assert(item_stack_set_enchant_125(held,32,2));
    assert(!stack_same_item(&other,held));
    assert(fabsf(mining_strength_125(BLOCK_STONE,1)-13.f/45)<1e-6f);
    g_player_potion_effects[PEX_POTION_HASTE].duration = 20;
    g_player_potion_effects[PEX_POTION_MINING_FATIGUE].duration = 20;
    float rate = 13.f*1.2f*.8f/45;
    assert(fabsf(mining_strength_125(BLOCK_STONE,1)-rate)<1e-6f);
    g_player_on_ground = 0;
    flat_set_block_raw(8,100,8,BLOCK_WATER);
    stack_clear(&g_armor_inventory[3]);
    assert(fabsf(mining_strength_125(BLOCK_STONE,1)-rate/25)<1e-6f);
    g_armor_inventory[3] = make_stack(310,1,0);
    assert(item_stack_set_enchant_125(&g_armor_inventory[3],6,1));
    assert(fabsf(mining_strength_125(BLOCK_STONE,1)-rate/5)<1e-6f);
    flat_set_block_raw(8,100,8,0);
    assert(held_damage_vs_mob()==5);
    g_player_potion_effects[PEX_POTION_STRENGTH].duration = 20;
    g_player_potion_effects[PEX_POTION_STRENGTH].amplifier = 2;
    assert(held_damage_vs_mob()==17);
    g_player_potion_effects[PEX_POTION_WEAKNESS].duration = 20;
    g_player_potion_effects[PEX_POTION_WEAKNESS].amplifier = 2;
    assert(held_damage_vs_mob()==9);

    flat_set_block(8,99,8,BLOCK_STONE);
    FlatDirectMeshBuilder mesh;
    flat_direct_begin(&mesh);
    emit_fire_125(8,100,8);
    flat_direct_end();
    assert(mesh.vcount==32);
    flat_direct_free_builder(&mesh);
    flat_set_block(8,99,8,0);
    flat_set_block(8,100,8,BLOCK_FIRE);
    unsupported_block_neighbor_cleanup(8,99,8);
    assert(!flat_get_block(8,100,8));
    flat_set_block(8,100,8,BLOCK_LADDER);
    flat_set_meta_raw(8,100,8,2);
    unsupported_block_neighbor_cleanup(8,100,9);
    assert(!flat_get_block(8,100,8));
    g_player_fire_ticks = 100;
    g_player_dead = 0;
    g_player_xp_level = 10;
    memset(g_xp_orbs,0,sizeof(g_xp_orbs));
    player_die("lava");
    player_die("lava");
    int total = 0;
    for (int i=0; i<MAX_XP_ORBS; ++i) if (g_xp_orbs[i].active) total += g_xp_orbs[i].value;
    assert(g_player_dead && !g_player_fire_ticks && total==70);
}

/* Run from clean globals so full input ticks cannot affect the item tests. */
static void test_swimming_and_chests(void) {
    int cx = flat_local_chunk_x(0), cz = flat_local_chunk_z(0);
    g_flat_world_chunk_generated[cz][cx] = 1;
    g_flat_chunk_world_cx[cz][cx] = g_flat_chunk_world_cz[cz][cx] = 0;
    flat_set_block(4,80,4,BLOCK_CHEST);
    flat_set_block(5,80,4,BLOCK_CHEST);
    flat_set_block(4,81,4,BLOCK_STONE);
    assert(chest_open_at(5,80,4) && !g_open_chest_count);
    flat_set_block(4,81,4,0);
    assert(chest_open_at(5,80,4) && g_open_chest_count == 2);
    int left = chest_find_tile(4,80,4);
    assert(left >= 0 && left == g_open_chest_indices[0]);
    for (int i = 0; i < 5; ++i) chest_tick_lids();
    assert(fabsf(chest_lid_angle(left,1) + 78.75f) < .001f);
    for (int i = 0; i < 5; ++i) chest_tick_lids();
    assert(chest_lid_angle(left,1) == -90);
    chest_close_open_inventory();
    for (int i = 0; i < 10; ++i) chest_tick_lids();
    assert(chest_lid_angle(left,1) == 0);

    g_screen = SCREEN_INGAME;
    g_player_x = 5.5f; g_player_y = 70; g_player_z = 4.5f; g_player_yaw = 0;
    for (int x = 3; x < 9; ++x) for (int z = 2; z < 12; ++z)
        for (int y = 66; y < 75; ++y) flat_set_fluid(x,y,z,BLOCK_STILL_WATER,0);
    for (int i = 0; i < 319; ++i) player_tick_air();
    assert(g_player_air == -19 && g_player_health == 20);
    player_tick_air();
    assert(g_player_air == 0 && g_player_health == 18);
    g_player_y = 75;
    player_tick_air();
    assert(g_player_air == 300);
    g_player_y = 70;
    g_mp_connected = 1; /* static test pool, no streaming or liquid simulation */
    g_opts.keys[0] = 'W'; g_opts.keys[4] = 32; g_gamepad_vk_state['W'] = 1;
    /* Java 1.2.5 acq.a_ displacement with 20 ticks held, then released. */
    const double dy[] = {.732212248,1.703458766,1.414472044,.490816471};
    const double dz[] = {.630090705,1.572519537,2.548485426,3.528052329};
    for (int i = 1; i <= 40; ++i) {
        g_gamepad_vk_state[32] = i <= 20;
        ingame_tick();
        if (i % 10) continue;
        assert(fabs(g_player_y - 70 - dy[i/10-1]) < .00001);
        assert(fabs(g_player_z - 4.5 - dz[i/10-1]) < .00001);
    }
    /* Swim against a bank. A ceiling or flooded exit must suppress lift. */
    flat_set_block(5,74,10,BLOCK_STONE);
    flat_set_block(5,75,10,BLOCK_STONE);
    for (int i = 0; i < 3; ++i) {
        g_player_z = 9.69f; g_player_y = 76.21f;
        g_gamepad_vk_state[32] = i == 0;
        g_player_motion_x = g_player_motion_y = 0; g_player_motion_z = .05f;
        flat_set_block(5,77,9,i == 0 ? BLOCK_STONE : 0);
        flat_set_block(5,75,9,i == 1 ? BLOCK_STILL_WATER : 0);
        ingame_tick();
        assert(g_player_collided_horiz && fabsf(g_player_z - 9.7f) < .00001f);
        assert(fabsf(g_player_motion_y - (i == 2 ? .30f : i == 0 ? .012f : -.02f)) < .00001f);
    }
    /* Continue onto a shore flush with the water. */
    flat_set_block(5,75,10,0);
    g_gamepad_vk_state[32] = 1;
    for (int i = 0; i < 10; ++i) ingame_tick();
    assert(!flat_player_in_water() && g_player_z > 10 && g_player_y >= 76.619f);
    /* Starting submerged against a level bank, the first dry tick
       clears the lip vertically before advancing horizontally. */
    g_player_y = 75; g_player_z = 9.5f;
    g_player_motion_x = g_player_motion_y = g_player_motion_z = 0;
    g_player_on_ground = 0;
    for (int i = 1; i <= 21; ++i) {
        ingame_tick();
        if (i == 16) assert(fabs(g_player_z - 9.7196) < .00001);
    }
    assert(fabs(g_player_y - 1.62 - 75.4004519) < .00002);
    assert(fabs(g_player_z - 10.0551254) < .00002);
    puts("Water movement, air and chest checks passed");
}

/* Check the file actually submitted to SDL, including the action's pitch. */
static const char *playing_music_path(void) {
    assert(g_pex_menu_music_channel == PEX_MUSIC_CHANNEL && pMix_Playing(PEX_MUSIC_CHANNEL));
    for (int i = 0; i < g_sound_chunk_cache_count; ++i)
        if (g_sound_chunk_cache[i].chunk == g_voices[PEX_MUSIC_CHANNEL].chunk)
            return g_sound_chunk_cache[i].path;
    assert(0 && "active music missing from cache");
    return "";
}

static void test_music_routing(void) {
    g_opts.music = 1;
    g_player_dead = 0;
    g_screen = SCREEN_TITLE;
    pex_sound_stop_world_audio();
    pex_menu_music_start_once();
    assert(strstr(playing_music_path(), "/music/menu/menu"));
    memset(g_passive_mobs, 0, sizeof(g_passive_mobs));
    for (int i = 0; i < 5; ++i) {
        pex_menu_music_stop();
        g_screen = SCREEN_INGAME;
        g_current_dimension = i >= 3 ? PEX_DIM_END : i == 2 ? PEX_DIM_NETHER : 0;
        g_passive_mobs[0].active = i == 4;
        g_passive_mobs[0].type = PASSIVE_MOB_ENDER_DRAGON;
        g_game_mode = i != 0;
        pex_game_music_reset_delay(0);
        pex_game_music_tick();
        const char *track = strstr(playing_music_path(), "/music/game/");
        assert(track);
        track += strlen("/music/game/");
        if (!i) assert(!strchr(track, '/'));
        else if (i >= 3) assert(!strcmp(track, i == 3 ? "end/end.ogg" : "end/boss.ogg"));
        else assert(strstr(track, i == 1 ? "creative/creative" : "nether/nether") == track);
        pex_sound_stop_world_audio();
        assert(!pMix_Playing(PEX_MUSIC_CHANNEL));
        g_screen = SCREEN_TITLE;
        pex_game_music_reset_delay(0);
        pex_game_music_tick();
        assert(!pMix_Playing(PEX_MUSIC_CHANNEL));
        pex_menu_music_start_once();
        assert(strstr(playing_music_path(), "/music/menu/menu"));
    }
    pex_menu_music_stop();
    puts("Verified menu, Survival, Creative, Nether, End and boss SDL music routing");
}

static void check_block_voice(const char *path_part, int pitch) {
    for (int i = 0; i < g_sound_pitch_cache_count; ++i) {
        PexSoundPitchChunkCache *entry = &g_sound_pitch_cache[i];
        if (g_voices[0].chunk != &entry->chunk) continue;
        assert(strstr(entry->path, path_part) && entry->pitch_q == pitch);
        sound_backend_stop_all_audio();
        memset(g_voices, 0, sizeof(g_voices));
        return;
    }
    assert(0 && "missing pitched block sound");
}

static void test_block_audio(FlatRayHit floor_hit) {
    const char *assets = getenv("PEX_TEST_ASSETS");
    if (!assets) return;
    snprintf(g_mc_dir, sizeof(g_mc_dir), "%s", assets);
    SDL_setenv("SDL_AUDIODRIVER", "dummy", 1);
    g_opts.sound = 1;
    const struct { int id; const char *place, *destroy; int pitch; } cases[] = {
        {BLOCK_STONE, "/dig/stone", "/dig/stone", 800},
        {BLOCK_PLANKS, "/dig/wood", "/dig/wood", 800},
        {BLOCK_GRASS, "/dig/grass", "/dig/grass", 800},
        {BLOCK_DIRT, "/dig/gravel", "/dig/gravel", 800},
        {BLOCK_SAND, "/dig/sand", "/dig/sand", 800},
        {BLOCK_SNOW_BLOCK, "/dig/snow", "/dig/snow", 800},
        {BLOCK_WOOL, "/dig/cloth", "/dig/cloth", 800},
        {BLOCK_GLASS, "/dig/stone", "/random/glass", 800},
        {BLOCK_IRON_BLOCK, "/dig/stone", "/dig/stone", 1200}
    };
    flat_set_block_raw(8,79,8,BLOCK_STONE);
    for (size_t i=0; i<ARRAY_COUNT(cases); ++i) {
        g_inventory[0] = make_stack(cases[i].id,1,0);
        place_held_block(&g_inventory[0],floor_hit,BLOCK_STONE);
        assert(flat_get_block(8,80,8) == cases[i].id);
        check_block_voice(cases[i].place, cases[i].pitch);
        g_break_x = g_break_z = 8;
        g_break_y = 80;
        break_target_block();
        assert(!flat_get_block(8,80,8));
        check_block_voice(cases[i].destroy, cases[i].pitch);
    }
    g_game_mode = 0;
    flat_set_block_raw(8,80,8,BLOCK_STONE);
    FlatRayHit hit = {.hit=1,.bx=8,.by=80,.bz=8,.face=1};
    mine_target(hit,1);
    mine_target(hit,0);
    check_block_voice("/step/stone", 500);
    reset_breaking_state();
    flat_set_block_raw(8,80,8,0);
    g_game_mode = 1;
    g_opts.sound = 0;
    puts("Verified SDL samples for nine placement/break pairs and a mining tap");
}

static void test_neighbor_faces(void) {
    /* Measured opaque neighbors for a stone cube in Java 1.2.5. */
    const int opaque[]={1,2,3,4,5,7,12,13,14,15,16,17,18,19,21,22,23,24,25,35,41,42,43,
        45,46,47,48,49,56,57,58,61,62,73,74,80,82,84,86,87,88,89,91,95,97,98,99,100,
        103,110,112,121,123,124};
    unsigned char solid[125]={0};
    for (int i=0;i<ARRAY_COUNT(opaque);i++) solid[opaque[i]]=1;
    int trees=g_opts.sf_trees;
    flat_begin_persistent_edit();
    for (int fancy=0;fancy<=1;fancy++) {
        g_opts.sf_trees=fancy ? SF_FANCY : SF_FAST;
        solid[BLOCK_LEAVES]=!fancy;
        for (int n=0;n<=124;n++) {
            assert(block_opaque_cube_125(n)==(solid[n] || n==BLOCK_LEAVES));
            for (int face=0;face<6;face++) {
                int x=8+(face==5)-(face==4), y=80+(face==1)-(face==0), z=8+(face==3)-(face==2);
                unsigned char *cell=&g_flat_blocks[flat_y_index(y)][flat_storage_z_index(z)][flat_storage_index(x)];
                unsigned char old=*cell;
                *cell=n;
                for (int id=1;id<=124;id++) {
                    if (block_uses_special_model(id) || block_uses_cross_plant_model(id)) continue;
                    int mask=solid[n] ? 0 : 63;
                    if (id==20 || id==79) { if (n==id) mask=0; }
                    if (id==60 || id==116) mask|=2;
                    if (id==43) mask|=n==43 ? 2 : 3;
                    if (id>=8 && id<=11) {
                        mask|=2;
                        if (n==79) mask=2;
                        if ((n==8 || n==9) && id<=9) mask=0;
                        if ((n==10 || n==11) && id>=10) mask=0;
                    }
                    assert(flat_face_exposed_for_block(id,8,80,8,face)==((mask>>face)&1));
                }
                *cell=old;
            }
        }
    }
    g_opts.sf_trees=trees;
    /* Mesh order is top, bottom, north, south, west, east. Give each
       vertical pair opposing sky and block gradients to catch packed max. */
    const int offsets[][2]={{0,0},{0,-1},{0,1},{-1,0},{1,0}};
    FlatDirectMeshBuilder mesh;
    for (int id=8;id<=11;id++) {
        /* Keep all samples within the allocated section at Y 80..95. */
        flat_set_fluid(8,84,8,id,0);
        flat_set_light_value_kind(FLAT_JAVA_LIGHT_KIND_SKY,8,83,8,6);
        flat_set_light_value_kind(FLAT_JAVA_LIGHT_KIND_BLOCK,8,83,8,3);
        for (int j=0;j<5;j++) {
            int x=8+offsets[j][0], z=8+offsets[j][1];
            flat_set_light_value_kind(FLAT_JAVA_LIGHT_KIND_SKY,x,84,z,2);
            flat_set_light_value_kind(FLAT_JAVA_LIGHT_KIND_BLOCK,x,84,z,15-j);
            flat_set_light_value_kind(FLAT_JAVA_LIGHT_KIND_SKY,x,85,z,8+j);
            flat_set_light_value_kind(FLAT_JAVA_LIGHT_KIND_BLOCK,x,85,z,1);
        }
        flat_direct_begin(&mesh);
        emit_liquid_block_faces(id,8,84,8);
        flat_direct_end();
        assert(mesh.vcount==24);
        const unsigned expected[]={0x8000F0,0x6000F0,0x9000E0,0xA000D0,0xB000C0,0xC000B0};
        for (int i=0;i<24;i++) assert(mesh.v[i].light==expected[i/4]);
        flat_direct_free_builder(&mesh);
    }
    flat_set_block_raw(8,84,8,0);
    /* New World-4, translated from (-408,62,-192). A falling column
       feeds the covered level-2 flow, leaving a sloped exposed top. */
    flat_set_block_raw(8,81,8,BLOCK_COBBLESTONE);
    flat_set_fluid(8,80,8,BLOCK_STILL_LAVA,2);
    flat_set_fluid(9,80,8,BLOCK_STILL_LAVA,4);
    flat_set_fluid(8,80,9,BLOCK_STILL_LAVA,8);
    flat_set_fluid(8,81,9,BLOCK_STILL_LAVA,8);
    flat_set_light_value_kind(FLAT_JAVA_LIGHT_KIND_BLOCK,8,80,8,15);
    flat_set_light_value_kind(FLAT_JAVA_LIGHT_KIND_BLOCK,8,81,8,0);
    flat_direct_begin(&mesh);
    emit_liquid_block_faces(BLOCK_STILL_LAVA,8,80,8);
    flat_direct_end();
    assert(mesh.vcount>=4);
    for (int i=0;i<4;i++) assert((mesh.v[i].light & 0xF0)==0xF0);
    assert(mesh.v[0].y>80 && mesh.v[0].y<81);
    assert(mesh.v[1].y==81 && mesh.v[2].y==81 && mesh.v[3].y>80 && mesh.v[3].y<81);
    flat_direct_free_builder(&mesh);
    for (int y=80;y<=81;y++) for (int z=8;z<=9;z++) for (int x=8;x<=9;x++) flat_set_block_raw(x,y,z,0);
    flat_end_persistent_edit();
    puts("Terrain face matrix and covered lava slope passed");
}

static void test_generated_loot(void) {
    uint64_t digest=0;
    for (int seed=0;seed<256;seed++) {
        WorldgenLootItem slots[27]={0};
        JavaRandom r;
        jr_set_seed(&r,seed);
        dungeon_rolls(&r,slots);
        for (int i=0;i<27;i++)
            digest=digest*31+slots[i].id*1024+slots[i].count*16+slots[i].damage;
    }
    /* Java 1.2.5 dq.a(Random), eight rolls with replacement per chest. */
    assert(digest==UINT64_C(0x78d58871acf37226));
    long long seed=g_world_seed;
    /* This chest belongs to a pre-v40 seed. Keep its loot recoverable. */
    int terrain = g_java_terrain;
    g_java_terrain = 0;
    g_world_seed=24;
    int x=0,y=23,z=5;
    unsigned char *blocks=malloc(FLAT_CHUNK_BLOCK_COUNT), *meta=malloc(FLAT_CHUNK_BLOCK_COUNT);
    assert(blocks && meta);
    flat_generate_chunk_base_with_meta(0,0,blocks,meta,1,g_world_seed,NULL,0);
    int k=flat_chunk_buf_index(x,y,z);
    assert(blocks[k]==BLOCK_CHEST && meta[k]==LOOT_DUNGEON);
    int old=flat_get_block(x,y,z), old_meta=flat_get_meta(x,y,z);
    flat_set_block_raw(x,y,z,blocks[k]);
    flat_set_meta_raw(x,y,z,meta[k]);
    int idx=chest_alloc_tile(x,y,z);
    assert(idx>=0 && g_chest_tiles[idx].slots[20].id==351 && g_chest_tiles[idx].slots[23].id==2257);
    stack_clear(&g_chest_tiles[idx].slots[20]);
    assert(chest_alloc_tile(x,y,z)==idx && !g_chest_tiles[idx].slots[20].id);
    chest_remove_tile_index(idx);
    flat_set_block_raw(x,y,z,BLOCK_MOB_SPAWNER);
    flat_set_meta_raw(x,y,z,SPAWN_SILVERFISH);
    assert(passive_spawner_runtime_125(x,y,z)->type==PASSIVE_MOB_SILVERFISH);
    passive_mob_spawner_remove_tile_125(x,y,z);
    flat_set_block_raw(x,y,z,old);
    flat_set_meta_raw(x,y,z,old_meta);
    g_world_seed=seed;
    g_java_terrain=terrain;
    free(blocks); free(meta);
    puts("Java dungeon rolls, generated loot, reopen and spawner identity passed");
}

static void test_chest_placement(void) {
    test_generated_loot();
    /* Java 1.2.5 results indexed by first yaw, then second yaw.
       The second chest is placed at (8,80,8) in every case. */
    const char *pairs[2][4] = {
        {"2232233323332333","2232223222322232","2333233323332333","2232233323332333"},
        {"5554555455544544","4544454445444544","5554555455545554","5554555455544544"}
    };
    const int offsets[][2]={{-1,0},{1,0},{0,-1},{0,1}};
    ItemStack held=make_stack(BLOCK_CHEST,1,0);
    flat_begin_persistent_edit();
    for (int d=0; d<4; ++d) for (int side=0; side<2; ++side)
    for (int wall=0; wall<4; ++wall) for (int a=0; a<4; ++a) for (int b=0; b<4; ++b) {
        int dx=offsets[d][0], dz=offsets[d][1];
        int x=8+dx, z=8+dz;
        FlatRayHit hit={.hit=1,.bx=x,.by=79,.bz=z,.face=1};
        flat_set_block_raw(x,79,z,BLOCK_STONE);
        flat_set_block_raw(8,79,8,BLOCK_STONE);
        for (int k=0;k<2;k++) if (wall & (1<<k))
            flat_set_block_raw(8+side*dx+(1-2*k)*abs(dz),80,8+side*dz+(1-2*k)*abs(dx),BLOCK_STONE);
        g_player_yaw=90.f*a;
        place_held_block(&held,hit,BLOCK_STONE);
        assert(flat_get_meta(x,80,z)=="2534"[a]-'0');
        hit.bx=hit.bz=8;
        g_player_yaw=90.f*b;
        place_held_block(&held,hit,BLOCK_STONE);
        int expected=pairs[d/2][wall][4*a+b]-'0';
        assert(flat_get_meta(x,80,z)==expected && flat_get_meta(8,80,8)==expected);
        for (int i=7;i<=9;i++) for (int j=7;j<=9;j++) flat_set_block_raw(i,80,j,0);
        chest_clear_all_tiles();
    }
    flat_set_block_raw(6,80,8,BLOCK_CHEST);
    flat_set_block_raw(7,80,8,BLOCK_CHEST);
    flat_set_block_raw(8,80,7,BLOCK_CHEST);
    flat_set_block_raw(9,80,7,BLOCK_CHEST);
    assert(!chest_can_place_at(8,80,8) && !chest_can_place_at(5,80,8));
    assert(chest_can_place_at(10,80,8));
    for (int x=6;x<=9;x++) for (int z=7;z<=8;z++) flat_set_block_raw(x,80,z,0);
    g_player_yaw=0;
    flat_end_persistent_edit();
    puts("Chest facing and adjacency passed for 512 placement pairs");
}

static void test_fire_dispenser(void) {
    int tick=g_ingame_ticks;
    flat_set_block_raw(8,130,8,BLOCK_DISPENSER);
    int idx=chest_alloc_tile(8,130,8);
    assert(idx>=0);
    ChestTile *tile=&g_chest_tiles[idx];
    g_screen=SCREEN_CHEST;
    g_open_chest_indices[0]=idx;
    g_open_chest_count=g_open_chest_rows=1;
    assert(chest_open_slot_count()==9);
    int left=(g_gui_w-176)/2, top=(g_gui_h-166)/2;
    for (int i=0;i<9;i++)
        assert(inventory_slot_at(left+70+18*(i%3),top+25+18*(i/3))==200+i);
    assert(inventory_slot_at(left+16,top+25)<0);
    g_screen=SCREEN_INGAME;
    g_open_chest_count=0;
    g_open_chest_rows=3;
    g_open_chest_indices[0]=-1;
    const int shots[][2]={{ITEM_ARROW,FLAT_PROJECTILE_ARROW},{ITEM_EGG,FLAT_PROJECTILE_EGG},
        {ITEM_SNOWBALL,FLAT_PROJECTILE_SNOWBALL},{ITEM_POTION,FLAT_PROJECTILE_POTION},
        {ITEM_EXP_BOTTLE,FLAT_PROJECTILE_XP_BOTTLE}};
    flat_set_meta_raw(8,130,8,5);
    for (int j=0;j<ARRAY_COUNT(shots);++j) {
        tile->slots[8]=make_stack(shots[j][0],1,j==3 ? 16421 : 0);
        dispense_item(tile);
        FlatProjectile *p=g_projectiles;
        assert(stack_empty(&tile->slots[8]) && p->active && p->type==shots[j][1]);
        assert(p->owner_type==3 && p->x==9.1f && p->mx>0 && p->y==130.5f);
        assert(p->player_arrow==(j==0) && p->item_damage==(j==3 ? 16421 : 0));
        *p=(FlatProjectile){0};
    }
    tile->slots[8]=make_stack(ITEM_FIREBALL_CHARGE,4,0);
    for (int face=2;face<=5;face++) {
        int dx=(face==5)-(face==4),dz=(face==3)-(face==2);
        flat_set_meta_raw(8,130,8,face);
        flat_set_block_raw(8+dx*3,130,8+dz*3,BLOCK_PLANKS);
        flat_set_block_raw(8,131,8,BLOCK_LEVER);
        flat_set_meta_raw(8,131,8,13);
        redstone_update_near(8,131,8);
        assert(dispenser_due[idx]==g_ingame_ticks+4);
        g_ingame_ticks+=3;
        update_dispensers();
        assert(!g_projectiles[0].active);
        ++g_ingame_ticks;
        update_dispensers();
        FlatProjectile *p=&g_projectiles[0];
        assert(p->active && p->owner_type==3 && p->damage==5);
        assert(fabsf(p->x-8.5f-dx*.9f)<.001f && fabsf(p->z-8.5f-dz*.9f)<.001f);
        assert(p->mx*dx+p->mz*dz>0);
        /* Remove Gaussian scatter to force the center of the test face. */
        p->mx=dx*.095f; p->my=0; p->mz=dz*.095f;
        for (int n=0;n<12 && p->active;++n) update_projectiles();
        assert(!p->active && flat_get_block(8+2*dx,130,8+2*dz)==BLOCK_FIRE);
        assert(!flat_get_block(8+3*dx,131,8+3*dz));
        flat_set_block_raw(8+2*dx,130,8+2*dz,0);
        flat_set_block_raw(8+3*dx,130,8+3*dz,0);
        flat_set_block_raw(8,131,8,0);
        redstone_update_near(8,131,8);
    }
    assert(stack_empty(&tile->slots[8]));
    tile->slots[0]=make_stack(ITEM_FLINT_AND_IRON,1,7);
    dispense_item(tile);
    assert(stack_empty(&tile->slots[0]));
    int found=0;
    for (int i=0;i<MAX_DROP_ENTITIES;++i) {
        if (g_drops[i].active && g_drops[i].stack.id==ITEM_FLINT_AND_IRON && g_drops[i].stack.damage==7) {
            g_drops[i].active=0;
            found++;
        }
    }
    assert(found==1);
    chest_remove_tile_index(idx);
    flat_set_block_raw(8,130,8,0);
    g_ingame_ticks=tick;
    fire_reset();
}

static void test_fire_mesh(void) {
    /* Java tessellator vertex order, positions in 1/80 blocks and UVs in atlas pixels. */
    const uint64_t expected[]={
        UINT64_C(0xe4226d21ee838000), UINT64_C(0x985c2e3499507600),
        UINT64_C(0xda91ba974b211600), UINT64_C(0x641aa92519507600), UINT64_C(0xa6503587cb211600)
    };
    for (int k=0;k<5;k++) {
        int x=k ? 7+k : 8;
        for (int i=0;i<6;i++) {
            const int *d=fire_dirs[i];
            flat_set_block_raw(x+d[0],130+d[1],8+d[2],(d[1]==-1)==(k==0) ? BLOCK_PLANKS : 0);
        }
        FlatDirectMeshBuilder mesh;
        flat_direct_begin(&mesh);
        emit_fire_125(x,130,8);
        flat_direct_end();
        assert(mesh.vcount==(k ? 40 : 32));
        uint64_t h=0;
        for (unsigned i=0;i<mesh.vcount;i++) {
            h=h*31+lroundf((mesh.v[i].x-x)*80);
            h=h*31+lroundf((mesh.v[i].y-130)*80);
            h=h*31+lroundf((mesh.v[i].z-8)*80);
            h=h*31+lroundf(mesh.v[i].u*256);
            h=h*31+lroundf(mesh.v[i].v*256);
        }
        assert(h==expected[k]);
        flat_direct_free_builder(&mesh);
        for (int i=0;i<6;i++) {
            const int *d=fire_dirs[i];
            flat_set_block_raw(x+d[0],130+d[1],8+d[2],0);
        }
    }
}

static void test_weather_effects(void) {
    /* java.util.Random reference, including signed overflow in the column seed. */
    float u,v;
    precipitation_uv(-37,49,0,1234,.5f,&u,&v);
    assert(u==0 && fabsf(v-2.9457676f)<1e-6f);
    precipitation_uv(-37,49,1,1234,.5f,&u,&v);
    assert(fabsf(u+16.006924f)<1e-5f && fabsf(v+.24991125f)<1e-6f);
    precipitation_uv(100003,-49999,1,1234,.5f,&u,&v);
    assert(fabsf(u-9.559178f)<1e-5f && fabsf(v-1.2805395f)<1e-6f);
    fire_reset();
    int x=8,y=180,z=8;
    flat_set_block_raw(x,y,z,BLOCK_STONE);
    weather_cold_column(x,z,.16f,1);
    assert(!flat_get_block(x,y+1,z));
    flat_set_block_raw(x,y+4,z,BLOCK_STONE);
    weather_cold_column(x,z,.15f,1);
    assert(flat_get_block(x,y+5,z)==BLOCK_SNOW_LAYER && !flat_get_block(x,y+1,z));
    for (int h=y+5;h>y;h--) flat_set_block_raw(x,h,z,0);
    unsigned char *light=&g_flat_block_light[flat_y_index(y+1)][flat_storage_z_index(z)][flat_storage_index(x)];
    unsigned char saved=*light;
    *light=10;
    weather_cold_column(x,z,.1f,1);
    assert(!flat_get_block(x,y+1,z));
    *light=saved;
    for (int a=x-1;a<=x+1;a++) for (int b=z-1;b<=z+1;b++) flat_set_block_raw(a,y,b,BLOCK_STILL_WATER);
    weather_cold_column(x,z,.15f,0);
    assert(flat_get_block(x,y,z)==BLOCK_STILL_WATER);
    flat_set_block_raw(x+1,y,z,BLOCK_STONE);
    weather_cold_column(x,z,.15f,0);
    assert(flat_get_block(x,y,z)==BLOCK_ICE);
    for (int a=x-1;a<=x+1;a++) for (int b=z-1;b<=z+1;b++) flat_set_block_raw(a,y,b,0);
    PassiveMob *m=g_passive_mobs;
    for (int i=0;i<3;i++) passive_mob_init(m+i,i==1?PASSIVE_MOB_CREEPER:PASSIVE_MOB_PIG,x+2*i,y,z);
    int difficulty=g_opts.difficulty;
    g_opts.difficulty=1;
    lightning_spawn(x,y,z);
    lightning_spawn(x+4,y,z);
    g_opts.difficulty=difficulty;
    assert(bolt_count==2 && bolts[0].seed!=bolts[1].seed);
    bolts[0].remaining=0;
    bolts[1].remaining=1;
    lightning_tick();
    assert(lightning_flash==2 && bolts[0].state==1 && bolts[1].state==1);
    assert(m[2].type==PASSIVE_MOB_PIG_ZOMBIE);
    for (int i=0;i<3;i++) m[i].active=0;
    lightning_tick();
    lightning_tick();
    assert(bolt_count==1 && bolts[0].x==x+4);
    for (int i=0;i<16 && bolt_count;i++) lightning_tick();
    assert(!bolt_count && lightning_flash==1);
    lightning_tick();
    assert(!lightning_flash);
    for (int i=0;i<3;i++) passive_mob_init(m+i,i==1?PASSIVE_MOB_CREEPER:PASSIVE_MOB_PIG,x+2*i,y,z);
    lightning_hit(x,y,z);
    assert(m->type==PASSIVE_MOB_PIG_ZOMBIE && m[2].type==PASSIVE_MOB_PIG);
    assert(m[1].species.creeper_powered && m[1].health==15 && m[1].burn_time==160);
    for (int i=0;i<3;i++) m[i].active=0;
    flat_set_block_raw(x,y,z,BLOCK_STONE);
    lightning_ignite(x,y+1,z);
    assert(flat_get_block(x,y+1,z)==BLOCK_FIRE);
    flat_set_block_raw(x,y+1,z,0);
    flat_set_block_raw(x,y,z,0);
    fire_reset();
    puts("Weather exposure, light, freezing, snow, lightning and mob conversion passed");
}

static void test_lava_and_rain(void) {
    test_weather_effects();
    uint64_t digest=0;
    for (int k=0;k<256;k++) {
        fire_reset();
        for (int x=7;x<=9;x++) for (int z=7;z<=9;z++) flat_set_block_raw(x,129,z,BLOCK_PLANKS);
        flat_set_block_raw(8,129,8,BLOCK_STILL_LAVA);
        flat_set_block_raw(7,130,7,BLOCK_STONE);
        flat_set_block_raw(9,130,8,BLOCK_LOG);
        flat_set_block_raw(8,131,9,BLOCK_WOOL);
        JavaRandom r;
        jr_set_seed(&r,k);
        lava_fire_tick(8,129,8,&r);
        for (int y=130;y<=131;y++) for (int x=6;x<=10;x++) for (int z=6;z<=10;z++) {
            digest=digest*31+(flat_get_block(x,y,z)==BLOCK_FIRE);
            flat_set_block_raw(x,y,z,0);
        }
    }
    assert(digest==UINT64_C(0x2ce3a0c07421a791));
    for (int x=7;x<=9;x++) for (int z=7;z<=9;z++) flat_set_block_raw(x,129,z,0);
    int rain=g_local_downfall, type=g_world_type;
    g_local_downfall=1;
    g_world_type=0;
    fire_reset();
    flat_set_block_raw(8,129,8,BLOCK_STONE);
    flat_set_block_raw(8,130,8,BLOCK_FIRE);
    assert(fire_rain_at(8,130,8));
    fire_tick(8,130,8,&fire_clock,0,NULL);
    assert(!flat_get_block(8,130,8));
    flat_set_block_raw(8,129,8,BLOCK_NETHERRACK);
    flat_set_block_raw(8,130,8,BLOCK_FIRE);
    fire_tick(8,130,8,&fire_clock,0,NULL);
    assert(flat_get_block(8,130,8)==BLOCK_FIRE);
    flat_set_block_raw(8,131,8,BLOCK_GLASS);
    assert(!fire_rain_at(8,130,8) && fire_wet(8,130,8,8));
    for (int y=129;y<=131;y++) flat_set_block_raw(8,y,8,0);
    g_local_downfall=rain;
    g_world_type=type;
}

static void test_circuit_fluid(void) {
    static const int expected[]={62,6,34,2,10,14,2,2,18,2,50,2,2,2,2,2};
    static const int faces[]={3,4,2,5};
    flat_set_block_raw(8,130,8,BLOCK_REDSTONE_WIRE);
    flat_set_meta_raw(8,130,8,15);
    for (int mask=0;mask<16;mask++) {
        for (int d=0;d<4;d++) flat_set_block_raw(8+circuit_dx[d],130,8+circuit_dz[d],
                                                mask&(1<<d) ? BLOCK_REDSTONE_WIRE : 0);
        int bits=wire_powers(8,130,8,8,129,8)<<1;
        bits|=wire_powers(8,130,8,8,131,8);
        for (int d=0;d<4;d++) bits|=wire_powers(8,130,8,8+circuit_dx[d],130,8+circuit_dz[d])<<faces[d];
        assert(bits==expected[mask]);
        if (mask==0 || mask==8 || mask==9) {
            FlatDirectMeshBuilder mesh;
            flat_direct_begin(&mesh);
            emit_dust(8,130,8);
            flat_direct_end();
            assert(mesh.vcount==8);
            uint64_t h=0;
            for (unsigned i=0;i<mesh.vcount;i++) {
                h=h*31+lroundf((mesh.v[i].x-8)*64);
                h=h*31+lroundf((mesh.v[i].y-130)*64);
                h=h*31+lroundf((mesh.v[i].z-8)*64);
                h=h*31+lroundf(mesh.v[i].u*256);
                h=h*31+lroundf(mesh.v[i].v*256);
            }
            assert(h==(mask==0 ? UINT64_C(0xc4531412f5c5bc80) : mask==8 ?
                       UINT64_C(0xb70c5346e5140180) : UINT64_C(0x5fe4ac6fee2cf900)));
            flat_direct_free_builder(&mesh);
        }
    }
    flat_set_block_raw(8,130,8,0);
    for (int d=0;d<4;d++) flat_set_block_raw(8+circuit_dx[d],130,8+circuit_dz[d],0);
    /* Material and displacement results from the loaded 1.2.5 registry. */
    const int wash[]={0,6,27,28,30,31,32,37,38,39,40,50,51,55,59,66,69,75,76,77,78,93,94,104,105,106,111,115};
    for (int id=0;id<125;id++) {
        int ok=0;
        for (int i=0;i<(int)ARRAY_COUNT(wash);i++) if (wash[i]==id) ok=1;
        assert(fluid_cell_replaceable(id,1)==ok);
        assert(fluid_cell_replaceable(id,0)==(ok || id==8 || id==9));
        assert(block_material_blocks_liquid(id)==(!ok && (id<8 || id>11)));
    }
    for (int dir=0;dir<4;dir++) for (int delay=2;delay<=8;delay+=2) {
        int dx=circuit_dx[dir], dz=circuit_dz[dir];
        int x=8+dx,z=8+dz;
        flat_set_block_raw(8-dx,130,8-dz,BLOCK_LEVER);
        flat_set_meta_raw(8-dx,130,8-dz,13);
        flat_set_block_raw(8,130,8,BLOCK_REDSTONE_REPEATER_OFF);
        flat_set_meta_raw(8,130,8,dir+2*(delay-2));
        flat_set_block_raw(x,130,z,BLOCK_REDSTONE_LAMP_OFF);
        redstone_update_near(8,130,8);
        assert(g_circuit_count==1);
        for (int i=1;i<delay;i++) update_circuits();
        assert(flat_get_block(x,130,z)==BLOCK_REDSTONE_LAMP_OFF);
        update_circuits();
        assert(flat_get_block(x,130,z)==BLOCK_REDSTONE_LAMP_ON);
        assert(!redstone_source_to(8,130,8,8+dz,130,8+dx));
        flat_set_meta_raw(8-dx,130,8-dz,5);
        redstone_update_near(8,130,8);
        for (int i=0;i<delay+3;i++) update_circuits();
        assert(flat_get_block(x,130,z)==BLOCK_REDSTONE_LAMP_ON);
        update_circuits();
        assert(flat_get_block(x,130,z)==BLOCK_REDSTONE_LAMP_OFF);
        flat_set_block_raw(x,130,z,0);
        flat_set_block_raw(8,130,8,0);
        flat_set_block_raw(8-dx,130,8-dz,0);
    }
    flat_set_block_raw(8,129,8,BLOCK_STONE);
    flat_set_block_raw(8,130,8,BLOCK_REDSTONE_TORCH_ON);
    flat_set_meta_raw(8,130,8,5);
    flat_set_block_raw(9,129,8,BLOCK_LEVER);
    flat_set_meta_raw(9,129,8,9);
    redstone_update_near(8,129,8);
    update_circuits(); update_circuits();
    assert(flat_get_block(8,130,8)==BLOCK_REDSTONE_TORCH_OFF);
    flat_set_block_raw(9,129,8,0);
    redstone_update_near(8,129,8);
    update_circuits(); update_circuits();
    assert(flat_get_block(8,130,8)==BLOCK_REDSTONE_TORCH_ON);
    flat_set_block_raw(9,130,8,BLOCK_REDSTONE_WIRE);
    flat_set_block_raw(10,130,8,BLOCK_REDSTONE_LAMP_OFF);
    redstone_update_near(8,130,8);
    assert(flat_get_block(10,130,8)==BLOCK_REDSTONE_LAMP_ON);
    fluid_spread_to(9,130,8,1,1);
    for (int i=0;i<4;i++) update_circuits();
    assert(flat_get_block(10,130,8)==BLOCK_REDSTONE_LAMP_OFF);
    flat_set_block_raw(9,130,8,BLOCK_TNT);
    redstone_update_near(8,130,8);
    assert(!flat_get_block(9,130,8) && g_falling_blocks[0].fuse==80);
    memset(g_falling_blocks,0,sizeof(g_falling_blocks));
    for (int x=8;x<=10;x++) flat_set_block_raw(x,130,8,0);
    flat_set_block_raw(8,129,8,0);
    flat_set_block_raw(9,130,8,BLOCK_TNT);
    FlatProjectile p={.x=8.5f,.y=130.5f,.z=8.5f};
    pex_local_explosion(&p,4,0,pex_damage_source_simple(PEX_DAMAGE_EXPLOSION));
    assert(g_falling_blocks[0].active && g_falling_blocks[0].fuse>=10 && g_falling_blocks[0].fuse<30);
    assert(!flat_get_block(9,130,8));
    memset(g_falling_blocks,0,sizeof(g_falling_blocks));
    int saved_tick=g_ingame_ticks;
    torch_change_count=0;
    for (int i=0;i<8;i++) {
        g_ingame_ticks=4*i;
        assert(torch_burned_out(8,130,8,1)==(i==7));
    }
    g_ingame_ticks=60;
    assert(torch_burned_out(8,130,8,0) && !torch_burned_out(9,130,8,0));
    g_ingame_ticks=61;
    assert(!torch_burned_out(8,130,8,0));
    torch_change_count=0;
    g_ingame_ticks=saved_tick;

    FlatDroppedItem old=g_drops[0];
    g_drops[0]=(FlatDroppedItem){.active=1,.x=8.5f,.y=130.125f,.z=8.5f};
    flat_set_block_raw(8,130,8,BLOCK_STONE_PRESSURE_PLATE);
    update_buttons_and_plates();
    assert(!flat_get_meta(8,130,8));
    flat_set_block_raw(8,130,8,BLOCK_WOOD_PRESSURE_PLATE);
    update_buttons_and_plates();
    assert(flat_get_meta(8,130,8)==1);
    for (int i=0;i<12;i++) update_buttons_and_plates();
    g_drops[0]=old;
    for (int i=0;i<7;i++) update_buttons_and_plates();
    assert(flat_get_meta(8,130,8)==1);
    update_buttons_and_plates();
    assert(!flat_get_meta(8,130,8));
    flat_set_block_raw(8,130,8,0);
    puts("Blast, TNT, repeater, torch burnout, plates, lamp and liquid displacement checks passed");
}

static void test_blast(void) {
    for (int a=-1;a<=1;a++) for (int b=-1;b<=1;b++) {
        int cx=flat_local_chunk_x(a*16),cz=flat_local_chunk_z(b*16);
        g_flat_world_chunk_generated[cz][cx]=1;
        g_flat_chunk_world_cx[cz][cx]=a; g_flat_chunk_world_cz[cz][cx]=b;
    }
    for (int y=124;y<=144;y++) for (int x=-2;x<=18;x++) for (int z=-2;z<=18;z++)
        flat_set_block_raw(x,y,z,y<133 ? BLOCK_STONE : y==133 ? BLOCK_DIRT : 0);
    flat_set_block_raw(9,134,8,BLOCK_OBSIDIAN);
    flat_set_block_raw(7,134,8,BLOCK_PLANKS);
    BlastArea area;
    JavaRandom rng;
    const float sizes[]={1,3,4,5,6};
    uint64_t digest=0;
    for (int k=0;k<64;k++) {
        jr_set_seed(&rng,k);
        blast_trace(&area,8.5f,134.5f,8.5f,sizes[k%5],&rng);
        uint64_t h=0;
        for (int j=0;j<BLAST_N;j++) for (int i=0;i<BLAST_N;i++) for (int l=0;l<BLAST_N;l++)
            h=h*31+area.hit[j][i][l];
        digest=digest*31+h;
    }
    assert(digest==UINT64_C(0xbe6762e276f931a0));
    for (int y=124;y<=144;y++) for (int x=-2;x<=18;x++) for (int z=-2;z<=18;z++)
        flat_set_block_raw(x,y,z,0);
    FlatProjectile p={.x=8.5f,.y=134.5f,.z=8.5f};
    float mx=0,my=0,mz=0;
    assert(blast_impact(&p,8,12.5f,134.5f,8.5f,134,.6f,1.8f,&mx,&my,&mz)==25);
    assert(mx==.5f && my==0 && mz==0);
    for (int y=134;y<=135;y++) flat_set_block_raw(10,y,8,BLOCK_STONE);
    assert(blast_impact(&p,8,12.5f,134.5f,8.5f,134,.6f,1.8f,&mx,&my,&mz)==1 && mx==.5f);
    flat_set_block_raw(8,134,8,BLOCK_STILL_WATER);
    blast_trace(&area,8.5f,134.5f,8.5f,6,&rng);
    assert(!area.hit[11][11][11]);
    flat_set_block_raw(8,134,8,0);
    for (int y=134;y<=135;y++) flat_set_block_raw(10,y,8,0);
    FlatDroppedItem old=g_drops[0];
    FlatXPOrb orb=g_xp_orbs[0];
    g_drops[0]=(FlatDroppedItem){.active=1,.health=5,.x=9,.y=134.5f,.z=8};
    g_xp_orbs[0]=(FlatXPOrb){.active=1,.health=5,.x=8,.y=134.5f,.z=9};
    for (int x=3;x<=13;x++) for (int z=3;z<=13;z++) flat_set_block_raw(x,133,z,BLOCK_OBSIDIAN);
    pex_local_explosion(&p,5,0,pex_damage_source_simple(PEX_DAMAGE_EXPLOSION));
    assert(!g_drops[0].active && !g_xp_orbs[0].active);
    g_drops[0]=old;
    g_xp_orbs[0]=orb;
    for (int x=3;x<=13;x++) for (int z=3;z<=13;z++) assert(!flat_get_block(x,134,z));
    pex_local_explosion(&p,5,1,pex_damage_source_simple(PEX_DAMAGE_EXPLOSION));
    int fires=0;
    for (int x=3;x<=13;x++) for (int z=3;z<=13;z++) {
        assert(flat_get_block(x,133,z)==BLOCK_OBSIDIAN);
        fires+=flat_get_block(x,134,z)==BLOCK_FIRE;
        flat_set_block_raw(x,134,z,0);
        flat_set_block_raw(x,133,z,0);
    }
    assert(fires>0);
    fire_reset();
}

static void test_growth(void) {
    JavaRandom r;
    jr_set_seed(&r,42);
    flat_begin_persistent_edit();
    for (int i=0;i<6;i++) {
        int y=145;
        int id=i<4 ? BLOCK_SAPLING : i==4 ? BLOCK_BROWN_MUSHROOM : BLOCK_RED_MUSHROOM;
        flat_set_block_raw(8,y-1,8,i<4 ? BLOCK_DIRT : BLOCK_MYCELIUM);
        flat_set_block_raw(8,y,8,id);
        flat_set_meta_raw(8,y,8,i<4 ? i : 0);
        flat_set_block_raw(8,y+1,8,BLOCK_STONE);
        assert(!grow_large_plant(8,y,8,&r) && flat_get_block(8,y,8)==id);
        flat_set_block_raw(8,y+1,8,0);
        assert(grow_large_plant(8,y,8,&r));
        assert(flat_get_block(8,y,8)==(i<4 ? BLOCK_LOG : i==4 ? BLOCK_BROWN_MUSHROOM_CAP : BLOCK_RED_MUSHROOM_CAP));
        assert(flat_get_meta(8,y,8)==(i<4 ? i : 10));
        for (int x=1;x<16;x++) for (int z=1;z<16;z++) for (int h=y;h<y+20;h++)
            if (flat_get_block(x,h,z)) flat_set_block_raw(x,h,z,0);
    }
    flat_set_block_raw(8,145,8,BLOCK_FARMLAND);
    flat_set_block_raw(8,144,8,0);
    trample_farmland(8,145,8,.5f);
    assert(flat_get_block(8,145,8)==BLOCK_FARMLAND);
    trample_farmland(8,145,8,1.5f);
    assert(flat_get_block(8,145,8)==BLOCK_DIRT);
    flat_set_block_raw(8,145,8,BLOCK_FARMLAND);
    flat_set_block_raw(12,146,12,BLOCK_STILL_WATER);
    plant_random_tick(8,145,8,BLOCK_FARMLAND,&r);
    assert(flat_get_meta(8,145,8)==7);
    flat_set_block_raw(12,146,12,0);
    flat_set_block_raw(8,146,8,BLOCK_CROPS);
    assert(crop_growth_rate(8,146,8,BLOCK_CROPS)==4);
    flat_set_block_raw(9,146,9,BLOCK_CROPS);
    assert(crop_growth_rate(8,146,8,BLOCK_CROPS)==2);
    flat_set_block_raw(9,146,9,0);
    for (int i=0;i<8;i++) plant_random_tick(8,145,8,BLOCK_FARMLAND,&r);
    assert(flat_get_block(8,145,8)==BLOCK_FARMLAND && !flat_get_meta(8,145,8));
    int px=flat_storage_x_world(8),pz=flat_storage_z_world(8);
    g_flat_block_light[147][pz][px]=15;
    for (int i=0;i<256;i++) plant_random_tick(8,146,8,BLOCK_CROPS,&r);
    assert(flat_get_meta(8,146,8)==7);
    g_flat_block_light[147][pz][px]=0;
    flat_set_block_raw(8,146,8,0);
    plant_random_tick(8,145,8,BLOCK_FARMLAND,&r);
    assert(flat_get_block(8,145,8)==BLOCK_DIRT);
    flat_set_block_raw(8,145,8,BLOCK_SAND);
    for (int k=0;k<2;k++) {
        int id=k ? BLOCK_CACTUS : BLOCK_REEDS, item=k ? BLOCK_CACTUS : ITEM_REED;
        memset(g_drops,0,sizeof(g_drops));
        assert(!reeds_can_stay_at(8,146,8));
        flat_set_fluid(9,145,8,BLOCK_WATER,3);
        assert(reeds_can_stay_at(8,146,8) && cactus_can_stay_at(8,146,8));
        flat_set_block(8,146,8,id);
        for (int y=146;y<=147;y++) {
            for (int i=0;i<15;i++) plant_random_tick(8,y,8,id,&r);
            assert(flat_get_meta(8,y,8)==15 && !flat_get_block(8,y+1,8));
            flat_set_block(8,y+1,8,BLOCK_STONE);
            plant_random_tick(8,y,8,id,&r);
            assert(flat_get_meta(8,y,8)==15);
            flat_set_block(8,y+1,8,0);
            plant_random_tick(8,y,8,id,&r);
            assert(!flat_get_meta(8,y,8) && flat_get_block(8,y+1,8)==id);
        }
        for (int i=0;i<16;i++) plant_random_tick(8,148,8,id,&r);
        assert(!flat_get_meta(8,148,8) && !flat_get_block(8,149,8));
        flat_set_meta_raw(8,147,8,12);
        g_game_mode=0;
        g_break_x=g_break_z=8; g_break_y=147;
        break_target_block();
        g_game_mode=1;
        assert(flat_get_block(8,146,8)==id && !flat_get_block(8,147,8) && !flat_get_block(8,148,8));
        for (int i=0;i<2;i++) assert(g_drops[i].active && g_drops[i].stack.id==item &&
            g_drops[i].stack.count==1 && !g_drops[i].stack.damage);
        assert(!g_drops[2].active);
        flat_set_block(9,145,8,0);
        assert(flat_get_block(8,146,8)==id);
        if (!k) {
            flat_set_block(9,146,8,BLOCK_TORCH);
            assert(!flat_get_block(8,146,8) && g_drops[2].stack.id==ITEM_REED);
            flat_set_block_raw(9,146,8,0);
        } else {
            flat_set_block(9,147,8,BLOCK_WEB);
            flat_set_meta_raw(8,146,8,15);
            plant_random_tick(8,146,8,id,&r);
            assert(!flat_get_block(8,147,8) && g_drops[2].stack.id==BLOCK_CACTUS);
            assert(flat_get_block(8,146,8)==id && !flat_get_meta(8,146,8));
            flat_set_block_raw(9,147,8,0);
        }
    }
    memset(g_drops,0,sizeof(g_drops));
    assert(spawn_item_stack(8.5f,147.0625f,8.5f,make_stack(BLOCK_STONE,3,0),1));
    FlatDroppedItem *drop=g_drops;
    drop->mx=drop->my=drop->mz=0;
    for (int i=1;i<=5;i++) {
        update_dropped_items();
        assert(drop->health==5-i && drop->active==(i<5));
    }
    assert(!flat_player_aabb_collides(8.5f,146.9375f+1.62f,8.5f));
    assert(flat_player_aabb_collides(8.5f,146.92f+1.62f,8.5f));
    flat_set_block_raw(8,146,8,0);
    flat_set_block_raw(8,145,8,0);
    flat_end_persistent_edit();
    puts("Farmland watering, drying, crops, cane and cactus growth, harvest, updates and item damage passed");
}

static void test_fire(void) {
    test_growth();
    fire_reset();
    for (int i=0;i<4096;i++) fire_schedule(i,130,-i);
    for (int i=4095;i>=0;i-=2) fire_unschedule(i);
    assert(fire_count==2048);
    for (int i=0;i<4096;i++) {
        int link=*fire_link(i,130,-i);
        if (i%2) assert(!link);
        else assert(link && fire_updates[link-1].x==i);
    }
    fire_reset();
    PassiveMob *mob=&g_passive_mobs[0];
    PassiveMob saved=*mob;
    FlatProjectile shot={.active=1,.type=FLAT_PROJECTILE_SMALL_FIREBALL,.owner_type=3,.owner_mob_index=-1,.damage=5};
    flat_set_block_raw(8,130,8,BLOCK_FIRE);
    for (int immune=0;immune<=1;immune++) {
        int type=immune ? PASSIVE_MOB_BLAZE : PASSIVE_MOB_COW;
        passive_mob_init(mob,type,8.5f,130.f,8.5f);
        int hp=mob->health;
        passive_mob_tick_environment_125(mob);
        assert(mob->health==hp-(immune ? 0 : 1) && mob->burn_time==(immune ? 0 : 160));
        mob->in_water=1;
        passive_mob_tick_environment_125(mob);
        assert(!mob->burn_time);
        passive_mob_init(mob,type,8.5f,130.f,8.5f);
        assert(pex_projectile_damage_passive_mob(0,&shot,7.f,8.f)==!immune);
        assert(mob->health==hp-(immune ? 0 : 5) && mob->burn_time==(immune ? 0 : 100));
    }
    *mob=saved;
    flat_set_block_raw(8,130,8,0);
    test_lava_and_rain();
    test_fire_mesh();
    test_fire_dispenser();
    assert(!flat_block_is_solid(BLOCK_FIRE) && !block_drop_id(BLOCK_FIRE));
    assert(!flat_light_opacity_for_id(BLOCK_FIRE) && flat_block_light_value_for_id(BLOCK_FIRE)==15);
    /* BlockFire.canPlaceBlockAt with each 1.2.5 block directly below. */
    const char support[]="01111101000011111111011111000001000100000111011111001100111001100000000001100000101011111001000101111001001000101000000001011";
    for (int id=0;id<125;++id) {
        flat_set_block_raw(8,129,8,id);
        assert(fire_supported_125(8,130,8)==support[id]-'0');
    }
    flat_set_block_raw(8,129,8,0);
    FlatRayHit hit={.hit=1,.bx=4,.by=79,.bz=4,.face=1};
    flat_set_block(4,79,4,BLOCK_STONE);
    fire_reset();
    for (int creative=0; creative<=1; ++creative) for (int charge=0; charge<=1; ++charge) {
        g_game_mode=creative;
        ItemStack held=make_stack(charge ? ITEM_FIREBALL_CHARGE : ITEM_FLINT_AND_IRON,charge ? 3 : 1,0);
        for (int uses=1; uses<=2; ++uses) {
            assert(try_use_nonblock_item(&held,&hit,BLOCK_STONE));
            assert(flat_get_block(4,80,4)==BLOCK_FIRE && fire_count==1);
            if (charge) assert(held.count==3-uses*(1-creative));
            else assert(held.damage==uses*(1-creative));
        }
        mine_target(hit,1);
        assert(!flat_get_block(4,80,4) && flat_get_block(4,79,4)==BLOCK_STONE);
        world_left_mouse_released();
        update_fire();
        assert(!fire_count);
    }
    g_game_mode=0;
    ItemStack tool=make_stack(ITEM_FLINT_AND_IRON,1,64);
    flat_set_block(4,79,4,BLOCK_TNT);
    assert(try_use_nonblock_item(&tool,&hit,BLOCK_TNT));
    assert(!flat_get_block(4,79,4) && tool.damage==64);
    assert(g_falling_blocks[0].active && g_falling_blocks[0].fuse==80);
    memset(g_falling_blocks,0,sizeof(g_falling_blocks));
    flat_set_block(4,79,4,BLOCK_STONE);
    assert(try_use_nonblock_item(&tool,&hit,BLOCK_STONE) && stack_empty(&tool));
    assert(fire_count==1 && fire_updates[0].due>=g_ingame_ticks+30 && fire_updates[0].due<=g_ingame_ticks+39);
    flat_set_meta_raw(4,80,4,4);
    int tick=g_ingame_ticks;
    g_ingame_ticks=fire_updates[0].due;
    update_fire();
    assert(!flat_get_block(4,80,4));
    g_ingame_ticks=tick;
    flat_set_block(4,79,4,0);
    g_game_mode=1;
    /* Identical arrangement and java.util.Random seeds in an isolated 1.2.5 world. */
    uint64_t digest=0;
    for (int k=0;k<256;k++) {
        fire_reset();
        for(int y=129;y<=134;y++)for(int x=7;x<=9;x++)for(int z=7;z<=9;z++) flat_set_block_raw(x,y,z,0);
        flat_set_block_raw(8,129,8,BLOCK_NETHERRACK);
        flat_set_block_raw(9,130,8,BLOCK_PLANKS);
        flat_set_block_raw(7,130,8,BLOCK_WOOL);
        flat_set_block_raw(8,131,8,BLOCK_LOG);
        flat_set_block_raw(8,130,7,BLOCK_BOOKSHELF);
        flat_set_block_raw(8,130,9,BLOCK_LEAVES);
        flat_set_block_raw(8,130,8,BLOCK_FIRE);
        flat_set_meta_raw(8,130,8,k%16);
        JavaRandom r;
        jr_set_seed(&r,k);
        fire_tick(8,130,8,&r,0,NULL);
        uint64_t h=0;
        for(int y=129;y<=134;y++)for(int x=7;x<=9;x++)for(int z=7;z<=9;z++)
            h=31*h+flat_get_block(x,y,z)*16+flat_get_meta(x,y,z);
        digest=digest*31+h;
    }
    for(int y=129;y<=134;y++)for(int x=7;x<=9;x++)for(int z=7;z<=9;z++) flat_set_block_raw(x,y,z,0);
    fire_reset();
    assert(digest==UINT64_C(0xc0aad278c6fd3610));
    float px=g_player_x, py=g_player_y, pz=g_player_z;
    g_player_y=81.62f; g_player_z=4.5f;
    flat_set_block_raw(4,81,4,BLOCK_FIRE);
    g_player_x=3.7f;
    assert(!player_touches_block(BLOCK_FIRE));
    g_player_x=3.71f;
    assert(player_touches_block(BLOCK_FIRE));
    g_player_health=20;
    g_hearts_life=g_player_fire_ticks=0;
    player_tick_fire(0);
    assert(g_player_health==20 && !g_player_fire_ticks);
    g_game_mode=0;
    player_tick_fire(0);
    assert(g_player_health==19 && g_player_fire_ticks==160);
    flat_set_block_raw(4,81,4,0);
    player_tick_fire(0);
    assert(g_player_fire_ticks==159 && g_player_health==19);
    assert(player_tick_fire(1) && !g_player_fire_ticks);
    g_hearts_life=0;
    g_player_health=20;
    g_game_mode=1;
    g_player_x=px; g_player_y=py; g_player_z=pz;
    puts("Fire contact, tool use and 256 Java spread cases passed");
}

static void test_block_placement(void) {
    int cx = flat_local_chunk_x(0), cz = flat_local_chunk_z(0);
    g_flat_world_chunk_generated[cz][cx] = 1;
    g_flat_chunk_world_cx[cz][cx] = g_flat_chunk_world_cz[cz][cx] = 0;
    g_game_mode = 1;
    g_screen = SCREEN_INGAME;
    g_player_x = g_player_z = 4.5f;
    g_player_y = 81.62f;
    g_player_yaw = 0;
    flat_set_block(8,80,8,BLOCK_NOTE_BLOCK);
    flat_set_block(9,80,8,BLOCK_REDSTONE_TORCH_ON);
    redstone_update_near(9,80,8);
    assert(flat_get_meta(8,80,8) == 1);
    flat_set_block(9,80,8,0);
    redstone_update_near(9,80,8);
    assert(flat_get_meta(8,80,8) == 0);
    for (int n=1; n<=24; ++n) {
        play_note_block(8,80,8,1);
        assert(g_note_count == 1 && g_notes[0].pitch == n);
    }
    play_note_block(8,80,8,1);
    assert(!g_note_count);
    play_note_block(8,80,8,1);
    flat_set_block(8,80,8,0);
    assert(!g_note_count);
    ItemStack *held = &g_inventory[0];
    FlatRayHit floor_hit = {.hit=1,.bx=8,.by=79,.bz=8,.face=1};
    test_neighbor_faces();
    test_chest_placement();
    test_blast();
    test_circuit_fluid();
    test_fire();
    test_block_audio(floor_hit);
    float saved_yaw=g_player_yaw;
    for (int d=0;d<4;d++) {
        g_player_yaw=90.f*(d^2);
        int x=8-circuit_dx[d],z=8-circuit_dz[d];
        flat_set_block_raw(8,79,8,BLOCK_STONE);
        flat_set_block_raw(8,80,8,0);
        flat_set_block_raw(x,80,z,BLOCK_LEVER);
        flat_set_meta_raw(x,80,z,13);
        *held=make_stack(ITEM_REDSTONE_REPEATER,1,0);
        place_held_block(held,floor_hit,BLOCK_STONE);
        assert(flat_get_block(8,80,8)==BLOCK_REDSTONE_REPEATER_OFF);
        assert(flat_get_meta(8,80,8)==d);
        update_circuits();
        assert(flat_get_block(8,80,8)==BLOCK_REDSTONE_REPEATER_ON);
        flat_set_block_raw(x,80,z,0);
        flat_set_block_raw(8,80,8,0);
    }
    g_player_yaw=saved_yaw;
    FlatRayHit wall_hit = {.hit=1,.bx=8,.by=80,.bz=9,.face=2};
    FlatRayHit ceiling = {.hit=1,.bx=8,.by=81,.bz=8,.face=0};
    for (size_t i=0; i<ARRAY_COUNT(g_creative_blocks_125); ++i) {
        CreativeItemDef def = g_creative_blocks_125[i];
        int id = def.id, below = BLOCK_STONE;
        assert(item_is_placeable_block_id(id));
        if (id == BLOCK_SAPLING || id == BLOCK_TALL_GRASS || id == BLOCK_RED_ROSE ||
            id == BLOCK_YELLOW_FLOWER) below = BLOCK_GRASS;
        if (id == BLOCK_DEAD_BUSH || id == BLOCK_CACTUS) below = BLOCK_SAND;
        if (id == BLOCK_BROWN_MUSHROOM || id == BLOCK_RED_MUSHROOM) below = BLOCK_MYCELIUM;
        if (id == BLOCK_LILY_PAD) below = BLOCK_WATER;
        int wall = id == BLOCK_VINE || id == BLOCK_LADDER || id == BLOCK_STONE_BUTTON || id == BLOCK_TRAPDOOR;
        flat_set_block_raw(8,79,8,below);
        flat_set_block_raw(8,80,9,wall ? BLOCK_STONE : 0);
        flat_set_block_raw(8,80,8,0);
        *held = make_stack(id,1,def.damage);
        place_held_block(held,wall ? wall_hit : floor_hit,wall ? BLOCK_STONE : below);
        if (flat_get_block(8,80,8) != id) fprintf(stderr,"Placement failed for %d:%d\n",id,def.damage);
        assert(flat_get_block(8,80,8) == id && held->count == 1);
        if (def.damage || id == BLOCK_LEAVES)
            assert(flat_get_meta(8,80,8) == (def.damage | (id == BLOCK_LEAVES ? 4 : 0)));
    }
    g_game_mode = 0;
    const int items[][3] = {
        {ITEM_SIGN,BLOCK_SIGN_POST,BLOCK_STONE}, {ITEM_CAKE,BLOCK_CAKE,BLOCK_STONE},
        {ITEM_REDSTONE,BLOCK_REDSTONE_WIRE,BLOCK_STONE},
        {ITEM_REDSTONE_REPEATER,BLOCK_REDSTONE_REPEATER_OFF,BLOCK_STONE},
        {ITEM_BREWING_STAND,BLOCK_BREWING_STAND,BLOCK_STONE}, {ITEM_CAULDRON,BLOCK_CAULDRON,BLOCK_STONE},
        {ITEM_SEEDS,BLOCK_CROPS,BLOCK_FARMLAND}, {ITEM_MELON_SEEDS,BLOCK_MELON_STEM,BLOCK_FARMLAND},
        {ITEM_PUMPKIN_SEEDS,BLOCK_PUMPKIN_STEM,BLOCK_FARMLAND},
        {ITEM_NETHER_WART,BLOCK_NETHER_WART,BLOCK_SOUL_SAND}, {ITEM_REED,BLOCK_REEDS,BLOCK_SAND},
        {ITEM_DOOR_WOOD,BLOCK_WOOD_DOOR,BLOCK_STONE}, {ITEM_DOOR_IRON,BLOCK_IRON_DOOR,BLOCK_STONE}
    };
    for (int i=0; i<ARRAY_COUNT(items); ++i) {
        int item = items[i][0], block = items[i][1], support = items[i][2];
        flat_set_block_raw(8,79,8,support);
        flat_set_block_raw(8,79,9,item == ITEM_REED ? BLOCK_WATER : 0);
        flat_set_block_raw(8,80,8,0);
        flat_set_block_raw(8,81,8,0);
        *held = make_stack(item,1,0);
        assert(item_is_placeable_block_id(item));
        place_held_block(held,floor_hit,support);
        assert(flat_get_block(8,80,8) == block && stack_empty(held));
        if (block_is_door_id(block)) {
            assert(flat_get_block(8,81,8) == block && door_meta_is_upper(flat_get_meta(8,81,8)));
            flat_set_block_raw(8,79,8,0);
            unsupported_block_neighbor_cleanup(8,79,8);
            assert(!flat_get_block(8,80,8) && !flat_get_block(8,81,8));
        }
    }
    flat_set_block_raw(8,79,8,BLOCK_STONE);
    for (int face=0; face<6; ++face) {
        FlatRayHit hit = floor_hit;
        hit.face = face;
        int x,y,z;
        hit_adjacent_cell(&hit,&x,&y,&z);
        flat_set_block_raw(x,y,z,0);
        *held = make_stack(BLOCK_STONE_BRICK,2,2);
        place_held_block(held,hit,BLOCK_STONE);
        assert(flat_get_block(x,y,z)==BLOCK_STONE_BRICK && flat_get_meta(x,y,z)==2 && held->count==1);
        place_held_block(held,hit,BLOCK_STONE);
        assert(held->count==1);
        flat_set_block_raw(x,y,z,0);
    }
    g_passive_mobs[0] = (PassiveMob){.active=1,.x=8.5f,.y=80,.z=8.5f,.width=.6f,.height=1.8f};
    place_held_block(held,floor_hit,BLOCK_STONE);
    assert(held->count==1 && !flat_get_block(8,80,8));
    g_passive_mobs[0].active = 0;
    memset(g_drops,0,sizeof(g_drops));
    flat_set_block_raw(8,80,8,0);
    flat_set_block_raw(8,81,8,BLOCK_STONE);
    FlatRayHit cell = {.hit=1,.bx=8,.by=80,.bz=8,.face=1};
    for (int top=0; top<2; ++top) {
        *held = make_stack(BLOCK_SLAB,2,3);
        place_held_block(held,top ? ceiling : floor_hit,BLOCK_STONE);
        assert(flat_get_meta(8,80,8) == (3 | (top << 3)) && held->count == 1);
        cell.face = !top;
        place_held_block(held,cell,BLOCK_SLAB);
        assert(flat_get_block(8,80,8) == BLOCK_DOUBLE_SLAB && flat_get_meta(8,80,8) == 3 && stack_empty(held));
        flat_set_block_raw(8,80,8,0);
    }
    *held = make_stack(BLOCK_WOOD_STAIRS,4,0);
    const int stairs[] = {2,1,3,0};
    for (int i=0; i<4; ++i) {
        g_player_yaw = i * 90;
        place_held_block(held,ceiling,BLOCK_STONE);
        assert(flat_get_meta(8,80,8) == (stairs[i] | 4));
        flat_set_block_raw(8,80,8,0);
    }
    g_player_yaw = 0;
    flat_set_block_raw(8,81,8,0);
    int plants[] = {BLOCK_VINE,BLOCK_SNOW_LAYER,BLOCK_DEAD_BUSH,BLOCK_TALL_GRASS};
    *held = make_stack(BLOCK_WOOL,4,14);
    for (int i=0; i<4; ++i) {
        flat_set_block_raw(8,80,8,plants[i]);
        place_held_block(held,cell,plants[i]);
        assert(flat_get_block(8,80,8)==BLOCK_WOOL && flat_get_meta(8,80,8)==14);
    }
    assert(stack_empty(held));
    flat_set_block_raw(8,80,8,0);
    *held = make_stack(BLOCK_SAPLING,1,0);
    place_held_block(held,floor_hit,BLOCK_STONE);
    assert(held->count == 1 && !flat_get_block(8,80,8));
    flat_set_block_raw(8,80,9,BLOCK_STONE);
    flat_set_block_raw(8,79,9,BLOCK_STONE);
    *held = make_stack(ITEM_BED,1,0);
    place_held_block(held,floor_hit,BLOCK_STONE);
    assert(!flat_get_block(8,80,8) && held->count == 1);
    flat_set_block_raw(8,80,9,0);
    place_held_block(held,floor_hit,BLOCK_STONE);
    assert(flat_get_block(8,80,8)==BLOCK_BED && flat_get_block(8,80,9)==BLOCK_BED);
    assert(flat_get_meta(8,80,9)==8 && stack_empty(held));
    g_break_x=8; g_break_y=80; g_break_z=9;
    break_target_block();
    assert(!flat_get_block(8,80,8) && !flat_get_block(8,80,9));
    assert(g_drops[0].active && g_drops[0].stack.id==ITEM_BED && !g_drops[1].active);
    g_player_x = g_player_z = 8.5f;
    g_player_y = 82.12f;
    assert(!placement_obstructed(BLOCK_SLAB,0,8,80,8));
    assert(placement_obstructed(BLOCK_SLAB,8,8,80,8));
    assert(!placement_obstructed(BLOCK_REDSTONE_WIRE,0,8,80,8));
    *held = make_stack(BLOCK_SLAB,2,1);
    place_held_block(held,floor_hit,BLOCK_STONE);
    cell.face = 1;
    place_held_block(held,cell,BLOCK_SLAB);
    assert(held->count == 1 && flat_get_block(8,80,8)==BLOCK_SLAB);
    flat_set_block_raw(8,80,8,0);
    flat_set_block_raw(8,79,8,BLOCK_WATER);
    g_player_yaw = 0; g_player_pitch = 90;
    *held = make_stack(BLOCK_LILY_PAD,1,0);
    ingame_right_click();
    assert(flat_get_block(8,80,8) == BLOCK_LILY_PAD && stack_empty(held));
    printf("Placement checks passed for %d Creative block variants and Survival fixtures\n",
           ARRAY_COUNT(g_creative_blocks_125));
}

static void test_snow_generation(void) {
    unsigned char blocks[32768] = {0}, meta[32768] = {0};
    GenCanvas cv = {0, 0, 1, blocks, meta};
    canvas_set(&cv,8,47,8,BLOCK_DIRT);
    for (int x=0;x<16;x++) for (int z=0;z<16;z++) canvas_set(&cv,x,51,z,BLOCK_STONE);
    assert(!canvas_can_flower_stay(&cv,BLOCK_RED_ROSE,8,48,8));
    canvas_set(&cv,15,51,8,0);
    assert(canvas_can_flower_stay(&cv,BLOCK_RED_ROSE,8,48,8));
    memset(blocks,0,sizeof(blocks));
    const int surfaces[] = {BLOCK_GRASS, BLOCK_LEAVES, BLOCK_ICE, BLOCK_GLASS,
                            BLOCK_SLAB, BLOCK_STILL_WATER, BLOCK_WATER, BLOCK_STONE};
    for (int x = 0; x < 8; ++x) {
        canvas_set_with_meta(&cv,x,90,3,surfaces[x],x == 6 ? 1 : 0);
        canvas_apply_snow_column(&cv,x,3,x == 7 ? .16f : .15f);
        assert(canvas_get(&cv,x,91,3) == (x < 2 ? BLOCK_SNOW_LAYER : 0));
        assert(canvas_get(&cv,x,90,3) == (x == 5 ? BLOCK_ICE : surfaces[x]));
    }
    unsigned char data[16384], height[256], biome[256];
    assert(worldgen_generate_chunk_arrays(42,-5,-16,blocks,data,height,biome));
    int snow = 0;
    for (int z=0; z<16; ++z) for (int x=0; x<16; ++x) for (int y=1; y<128; ++y) {
        if (blocks[chunk_index(x,y,z)] != BLOCK_SNOW_LAYER) continue;
        assert(world_biome_list[biome[x+16*z]].temperature <= .15f);
        ++snow;
    }
    assert(snow > 0 && snow < 256);
}

static void test_breeding_and_spawn_lists(void) {
    PexSpawnEntry entry;
    for (int biome=BIOME_HELL; biome<=BIOME_SKY; ++biome) {
        assert(!passive_biome_weighted_spawn_entry(PEX_CAT_CREATURE,biome,&entry));
        assert(!passive_biome_weighted_spawn_entry(PEX_CAT_WATER,biome,&entry));
        assert(passive_biome_weighted_spawn_entry(PEX_CAT_MONSTER,biome,&entry));
    }
    assert(!passive_biome_weighted_spawn_entry(PEX_CAT_WATER,BIOME_MUSHROOM_ISLAND,&entry));
    assert(!passive_biome_weighted_spawn_entry(PEX_CAT_WATER,BIOME_MUSHROOM_ISLAND_SHORE,&entry));
    /* The platform becomes eligible when another section raises the bound. */
    assert(!flat_get_block(8,208,8) && !flat_get_block(9,240,8));
    flat_set_block_raw(8,208,8,BLOCK_STONE);
    assert(passive_spawn_height(8,8)==208);
    flat_set_block_raw(9,240,8,BLOCK_STONE);
    assert(passive_spawn_height(8,8)==240);
    assert(passive_spawn_initial_material_ok_125(PEX_CAT_MONSTER,8,209,8));
    assert(passive_mob_air_spawn_base_ok(8,209,8));
    flat_set_block_raw(9,240,8,0);
    flat_set_block_raw(8,208,8,0);
    assert(passive_spawn_height(8,8)==240);
    assert(!(g_flat_chunk_section_non_empty_mask[flat_local_chunk_z(8)][flat_local_chunk_x(8)] & (1u<<15)));

    int particles=g_opts.sf_particles;
    g_opts.sf_particles=0;
    PassiveMob *m=g_passive_mobs;
    for (int k=0;k<4;k++) {
        memset(g_passive_mobs,0,sizeof(g_passive_mobs));
        int a=k&1 ? PASSIVE_MOB_MOOSHROOM : PASSIVE_MOB_COW;
        int b=k&2 ? PASSIVE_MOB_MOOSHROOM : PASSIVE_MOB_COW;
        passive_mob_init(m,a,2,120,2);
        passive_mob_init(m+1,b,8,120,2);
        m->baby_age=-1;
        assert(passive_ai_find_parent(m,8)==((a==b || a==PASSIVE_MOB_COW) ? m[1].entity_id : -1));
        m->baby_age=0;
        ItemStack food=make_stack(ITEM_WHEAT,2,0);
        int start=g_next_dig_particle;
        assert(passive_mob_feed_for_love(m,&food));
        assert(passive_mob_feed_for_love(m+1,&food));
        assert(g_next_dig_particle==start+14 && !m[2].active);
        DigParticle *heart=&g_dig_particles[start%MAX_DIG_PARTICLES];
        assert(heart->kind==PARTICLE_HEART && heart->tile==80 && heart->max_age==16);
        assert(passive_mob_find_love_mate(m,8)==(a==b ? 1 : -1));
        if (a==b) {
            m[1].y+=12;
            assert(passive_mob_find_love_mate(m,8)<0);
            m[1].y-=12;
            for (int i=0;i<20;i++) passive_mob_tick_ai(m,0);
            assert(m->ai_task_mask & PEX_AI_MATE);
            m[1].love_time=0;
            passive_mob_tick_ai(m,0);
            assert(!(m->ai_task_mask & PEX_AI_MATE));
            m[1].love_time=600;
            if (k==0) m[1].x=3;
        }
        for (int i=0;i<60;i++) {
            assert(!m[2].active);
            passive_mob_tick_ai(m,0);
            passive_mob_tick_ai(m+1,0);
        }
        if (a!=b) {
            assert(!m[2].active && !m->baby_age && !m[1].baby_age);
            for (int i=0;i<10;i++) passive_mob_tick_timers(m);
            assert(m->love_time==590 && g_next_dig_particle==start+15);
        } else {
            assert(m[2].active && m[2].type==a && m[2].baby_age==-24000 && !m[3].active);
            assert(m->baby_age==6000 && m[1].baby_age==6000 && !m->love_time && !m[1].love_time);
            assert(g_next_dig_particle==start+21);
        }
    }
    memset(g_passive_mobs,0,sizeof(g_passive_mobs));
    g_opts.sf_particles=particles;
}

static void test_revenge_and_ocelots(void) {
    PassiveMob *m=g_passive_mobs;
    int difficulty=g_opts.difficulty;
    g_opts.difficulty=2;
    g_game_mode=1;
    g_player_dead=0;
    g_player_x=8.5f; g_player_y=121.62f; g_player_z=8.5f;
    memset(g_projectiles,0,sizeof(g_projectiles));
    passive_mob_init(m,PASSIVE_MOB_SKELETON,3.5f,120,8.5f);
    passive_mob_tick_ai(m,0);
    assert(m->target_entity_id<0 && !g_projectiles[0].active);
    g_player_y+=3;
    assert(pex_mob_attack_entity_from(m,pex_damage_source_player(),1));
    passive_mob_tick_ai(m,0);
    assert(m->target_entity_id<0 && !g_projectiles[0].active);
    passive_mob_init(m,PASSIVE_MOB_SKELETON,3.5f,120,8.5f);
    g_player_y-=3;
    assert(pex_mob_attack_entity_from(m,pex_damage_source_player(),1));
    passive_mob_tick_ai(m,0);
    assert(m->target_entity_id==0 && g_projectiles[0].active);
    g_player_y+=3;
    for(int i=1;i<=120;++i) {
        ++g_ingame_ticks;
        passive_mob_tick_timers(m);
        passive_mob_tick_ai(m,0);
        assert(m->target_entity_id==0);
        assert(g_projectiles[1].active==(i>=60));
    }
    assert(!m->revenge_timer && g_projectiles[2].active);
    g_player_x+=20;
    passive_mob_tick_ai(m,0);
    assert(m->target_entity_id<0);
    memset(g_projectiles,0,sizeof(g_projectiles));
    g_player_x=8.5f; g_player_y-=3;
    g_game_mode=0;
    passive_mob_init(m,PASSIVE_MOB_OCELOT,7.5f,120,8.5f);
    assert(pex_mob_attack_entity_from(m,pex_damage_source_player(),1));
    assert(m->target_entity_id<0 && m->revenge_timer==60);
    m->target_entity_id=0;
    passive_mob_tick_ai(m,0);
    assert(m->target_entity_id<0 && !wild_ocelot_accepts_fish(m));
    passive_mob_init(m+1,PASSIVE_MOB_CHICKEN,7.9f,120,8.5f);
    int hp=m[1].health;
    m->target_entity_id=m[1].entity_id;
    passive_ai_combat_update(m);
    assert(m[1].health==hp-3);
    m[1]=(PassiveMob){0};
    for (int x=0;x<16;++x) for (int z=0;z<16;++z)
        flat_set_block_raw(x,125,z,BLOCK_GRASS);
    passive_mob_init(m,PASSIVE_MOB_OCELOT,7.5f,126,8.5f);
    g_player_y+=6;
    m->on_ground=1;
    g_inventory[0]=(ItemStack){0};
    float flee=0;
    for (int i=0;i<30 && !flee;++i) {
        ++g_ingame_ticks;
        passive_mob_tick_timers(m);
        flee=passive_mob_tick_ai(m,0);
    }
    assert(m->path_goal_x<m->x && m->species.ocelot_sprinting && fabsf(flee-.1568f)<.0001f);
    g_player_x+=8;
    passive_mob_tick_ai(m,0);
    assert(!m->species.ocelot_sprinting && m->navigation.speed==.23f);
    g_player_x-=8;
    g_inventory[0]=make_stack(ITEM_FISH_RAW,1,0);
    passive_mob_tick_ai(m,0);
    assert(wild_ocelot_accepts_fish(m));
    passive_mob_assign_owner(m);
    g_inventory[0]=(ItemStack){0};
    passive_mob_tick_ai(m,0);
    assert(!wild_ocelot_accepts_fish(m) && !m->species.ocelot_sprinting);
    g_player_y-=6;
    for (int x=0;x<16;++x) for (int z=0;z<16;++z)
        flat_set_block_raw(x,125,z,0);
    passive_mob_init(m,PASSIVE_MOB_COW,7.5f,120,8.5f);
    hp=m->health;
    FlatProjectile snow={.type=FLAT_PROJECTILE_SNOWBALL,.active=1,.y=121};
    assert(pex_projectile_damage_passive_mob(0,&snow,8.5f,8.5f));
    assert(m->health==hp && m->hurt_time && m->target_entity_id<0);
    m->damage_cooldown=0;
    m->burn_time=20;
    passive_mob_tick_timers(m);
    assert(m->health==hp-1 && m->burn_time==19);
    flat_set_block(7,119,8,BLOCK_STILL_WATER);
    assert(!passive_mob_in_water(m));
    flat_set_block(7,120,8,BLOCK_STILL_WATER);
    assert(passive_mob_update_liquid_state(m) && m->in_water);
    m->mx=m->my=m->mz=m->yaw=0;
    passive_move_helper_set_move_to(m,m->x,m->y,m->z+3,.38f);
    float swim = passive_move_helper_update(m,1);
    assert(fabsf(swim-.014896f)<1e-6f);
    passive_jump_helper_set_jumping(m);
    passive_jump_helper_update(m);
    passive_mob_apply_physics(m,swim,1);
    assert(fabsf(m->mz-swim*.8f)<1e-6f && fabsf(m->my-.012f)<1e-6f);
    flat_set_block(7,120,8,0);
    flat_set_block(7,119,8,0);
    assert(player_pickup_overlap(10.f,121,10.f,.25f,.5f));
    assert(!player_pickup_overlap(8.5f,119.4f,8.5f,.25f,.5f));
    *m=(PassiveMob){0};
    g_opts.difficulty=difficulty;
}

static void test_entity_movement(void) {
    /* Java 1.2.5 a_(0, .38*.98) for 20 ticks in open water, zero initial
       velocity. These are forced travel inputs, independent of AI goals. */
    static const int fast[]={50,51,54,90,91,92,93,95,96,97,98,99,120};
    for (size_t i=0;i<sizeof(g_pex_mob_info)/sizeof(*g_pex_mob_info);++i) {
        PassiveMob m={0};
        int id=g_pex_mob_info[i].entity_id;
        int type=passive_mob_type_from_egg(id);
        passive_mob_init(&m,type,8.f,137.f,5.f);
        m.yaw=0; m.on_ground=0; m.in_water=1;
        int modern=0, panic=0, swim=0;
        for (size_t j=0;j<sizeof(fast)/sizeof(*fast);++j) modern |= id==fast[j];
        for (int j=0;j<m.goal_task_count;++j) {
            PexMobAITaskEntry *e=&m.goal_tasks[j];
            if (e->id==PEX_MOB_TASK_SWIM) ++swim;
            if (e->id!=PEX_MOB_TASK_PANIC) continue;
            ++panic;
            assert(e->speed==.38f);
            m.has_path_target=1; m.revenge_timer=0;
            assert(passive_ai_task_continue(&m,e,0));
            m.has_path_target=0;
            assert(!passive_ai_task_continue(&m,e,0));
        }
        assert(panic==((id>=90 && id<=93) || id==96));
        assert(swim==(id!=55 && id!=56 && id!=62 && id!=63 && id!=94 && id!=97 && id!=99));
        for (int t=0;t<20;++t) {
            passive_move_helper_set_move_to(&m,m.x,m.y,m.z+3,.38f);
            passive_mob_apply_physics(&m,passive_move_helper_update(&m,1),1);
        }
        float dist=id==94 ? 0.f : modern ? 1.19511489f : .59755745f;
        assert(fabsf(m.z-5.f-dist)<.00003f);
        assert(fabsf(m.my-((id==56 || id==94) ? 0.f : -.09884708f))<.00001f);
    }
    PassiveMob cow={0};
    passive_mob_init(&cow,PASSIVE_MOB_COW,8.5f,121.f,8.5f);
    flat_set_fluid(8,121,8,BLOCK_STILL_WATER,0);
    flat_set_fluid(9,121,8,BLOCK_WATER,4);
    assert(passive_mob_update_liquid_state(&cow));
    assert(passive_mob_in_water(&cow) && fabsf(cow.mx-.014f)<1e-6f);
    flat_set_block_raw(9,121,8,BLOCK_STONE);
    flat_set_block_raw(8,122,8,BLOCK_STILL_WATER);
    cow.mx=.15f;
    passive_mob_apply_physics(&cow,0,1);
    assert(cow.collided_horizontal && fabsf(cow.my+.02f)<1e-6f);
    flat_set_block_raw(9,121,8,0);
    flat_set_block_raw(8,121,8,0);
    flat_set_block_raw(8,122,8,0);
    cow.in_water=0; cow.on_ground=1; cow.y=121;
    passive_mob_request_jump(&cow,"test");
    passive_mob_apply_physics(&cow,0,0);
    assert(fabsf(cow.y-121.42f)<.00002f && fabsf(cow.my-.3332f)<1e-6f);
    /* An off-axis hit combines the radial impulse with the facing bonus.
       The first travel tick uses ground drag, the next uses air drag. */
    passive_mob_init(&cow,PASSIVE_MOB_COW,8.5f,121.f,8.5f);
    cow.on_ground=1;
    PexDamageSource hit=pex_damage_source_player();
    hit.true_x=8.5f;
    hit.true_z=7.5f;
    assert(pex_mob_attack_entity_from(&cow,hit,1));
    g_player_yaw=-30.f;
    player_melee_bonus_impulse(&cow,1);
    assert(fabsf(cow.mx-.24998616f)<.000001f);
    assert(fabsf(cow.mz-.83299672f)<.000001f);
    assert(fabsf(cow.my-.5f)<.000001f);
    float first_z=cow.mz;
    passive_mob_apply_physics(&cow,0,0);
    assert(fabsf(cow.y-121.5f)<.00001f && !cow.on_ground);
    assert(fabsf(cow.mz-first_z*.546f)<.00001f);
    passive_mob_apply_physics(&cow,0,0);
    assert(fabsf(cow.y-121.9116f)<.00002f);
    assert(fabsf(cow.mz-first_z*.546f*.91f)<.00001f);
    g_player_yaw=0;
    FlatVehicle boat={.active=1,.type=FLAT_VEHICLE_BOAT,.x=8.5f,.y=121.5f,.z=8.5f,.my=-.1f};
    flat_set_block_raw(8,121,8,BLOCK_STILL_WATER);
    flat_set_fluid(8,121,8,BLOCK_WATER,4);
    assert(boat_slice_wet(&boat,121.5f) && !boat_slice_wet(&boat,121.51f));
    flat_set_fluid(8,121,8,BLOCK_STILL_WATER,0);
    move_boat(&boat);
    assert(fabsf(boat.my-(-.05f+.007f)*.95f)<1e-6f);
    flat_set_block_raw(8,121,8,BLOCK_STONE);
    g_player_x=g_player_z=8.5f;
    g_player_y=125;
    g_player_pitch=90;
    g_game_mode=0;
    ItemStack held=make_stack(ITEM_BOAT,1,0);
    assert(try_use_boat_item(&held) && stack_empty(&held));
    FlatVehicle *placed=&g_vehicles[0];
    for (int i=0;i<100;++i) update_vehicles();
    assert(placed->active && placed->on_ground && fabsf(placed->y-122.3f)<.00002f);
    damage_vehicle(placed,1);
    assert(placed->hit_ticks==10 && vehicle_hit_angle(placed,.5f)>0);
    damage_vehicle(placed,1);
    assert(vehicle_hit_angle(placed,.5f)<0);
    for (int i=0;i<10;++i) update_vehicles();
    assert(vehicle_hit_angle(placed,0)==0);
    *placed=(FlatVehicle){0};
    flat_set_block_raw(8,121,8,BLOCK_STILL_WATER);
    held=make_stack(ITEM_BOAT,1,0);
    assert(try_use_boat_item(&held));
    for (int i=0;i<100;++i) update_vehicles();
    assert(placed->active && placed->y>121.6f && placed->y<122.4f);
    *placed=(FlatVehicle){0};
    for (int type=FLAT_PROJECTILE_POTION;type<=FLAT_PROJECTILE_PEARL;++type) {
        FlatProjectile *shot=&g_projectiles[0];
        *shot=(FlatProjectile){.active=1,.age=1,.type=type,.x=8.5f,.y=121.5f,.z=8.5f,.mx=1};
        update_projectiles();
        int fireball=type==FLAT_PROJECTILE_SMALL_FIREBALL || type==FLAT_PROJECTILE_LARGE_FIREBALL;
        assert(shot->active && fabsf(shot->mx-(fireball ? .88f : .8f))<.00001f);
        *shot=(FlatProjectile){0};
    }
    flat_set_block_raw(8,121,8,BLOCK_STONE);
    FlatVehicle cart={.active=1,.type=FLAT_VEHICLE_MINECART_RIDEABLE,.x=8.5f,.y=122.36f,.z=8.5f};
    move_cart(&cart);
    assert(cart.on_ground && fabsf(cart.y-122.35f)<.00002f);
    flat_set_block_raw(8,122,8,BLOCK_POWERED_RAIL);
    flat_set_meta_raw(8,122,8,9);
    cart.mx=.1f;
    move_cart(&cart);
    assert(fabsf(cart.mx-.156f)<1e-6f && cart.mz==0);
    g_vehicles[0]=cart;
    toggle_boat_rider(g_vehicles);
    move_cart(g_vehicles);
    seat_boat_rider(g_vehicles);
    assert(fabsf(g_player_x-cart.x-.156f*.75f)<.00001f);
    assert(fabsf(g_vehicles[0].mx-.156f*.997f-.06f)<.00001f);
    toggle_boat_rider(g_vehicles);
    assert(!g_ridden_boat);
    g_vehicles[0].mx=0;
    float px=0,pz=0;
    push_boats_after_travel(g_vehicles[0].x+.6f,122,g_vehicles[0].z,.6f,1.8f,&px,&pz,NULL);
    assert(fabsf(g_vehicles[0].mx+.05f)<.00001f && fabsf(px-.0125f)<.00001f);
    g_vehicles[0].active=0;
    flat_set_block_raw(8,121,8,0);
    flat_set_block_raw(8,122,8,0);
}

static void test_boat_riding(void) {
    g_screen=SCREEN_INGAME;
    g_player_dead=g_mp_connected=g_game_mode=0;
    g_player_health=20;
    g_player_x=8.5f; g_player_y=141.5f; g_player_z=6.5f;
    g_player_yaw=g_player_pitch=0;
    g_selected_hotbar_slot=0;
    g_inventory[0]=(ItemStack){0};
    g_opts.keys[0]='W';
    g_opts.keys[3]='D';
    memset(g_vehicles,0,sizeof(g_vehicles));
    FlatVehicle *v=g_vehicles;
    for (int x=7;x<11;++x) for (int z=7;z<12;++z)
        flat_set_fluid(x,140,z,BLOCK_STILL_WATER,0);
    assert(spawn_flat_vehicle(FLAT_VEHICLE_BOAT,8.5f,141.12f,8.5f,0));
    flat_set_block_raw(8,141,7,BLOCK_STONE);
    assert(!player_target_boat());
    flat_set_block_raw(8,141,7,0);
    assert(placement_obstructed(BLOCK_STONE,0,8,141,8));
    assert(ingame_has_context_use_target());
    ingame_right_click();
    assert(g_ridden_boat==v && fabsf(g_player_y-v->y-.82f)<.00002f);
    assert(fabsf(g_player_x-v->x-.4f)<.00002f);
    /* Fancraft Entity.updateRidden with a real EntityBoat, starting at 350 degrees. */
    const float hull[]={10,30,50,50,50,30,10,-10,-10,-10};
    const float view[]={45,55,65,75,85,80,70,60,50,42.5f};
    g_player_yaw=35;
    v->yaw=350;
    for (int i=0;i<10;++i) {
        v->prev_yaw=v->yaw;
        v->yaw=hull[i];
        follow_boat_turn(v);
        assert(g_player_yaw==view[i]);
    }
    toggle_boat_rider(v);
    toggle_boat_rider(v);
    v->prev_yaw=v->yaw;
    follow_boat_turn(v);
    assert(g_player_yaw==42.5f);
    /* Let the view turn without mouse correction. Movement uses the
       heading from before this tick's turn, just like the held item. */
    FlatVehicle initial=*v;
    v->prev_yaw=v->yaw=g_player_yaw=g_render_arm_yaw=0;
    v->mz=.1f;
    g_gamepad_vk_state['W']=1;
    ingame_tick();
    assert(g_player_yaw==-10 && g_render_arm_yaw==0 && g_player_motion_x==0);
    ingame_tick();
    assert(g_player_yaw==-20 && g_player_prev_yaw==-10 && g_render_arm_yaw==-5 && g_player_motion_x>0);
    ingame_tick();
    assert(g_player_yaw==-30 && v->mx>0);
    toggle_boat_rider(v);
    *v=initial;
    v->prev_yaw=v->yaw=g_player_yaw=0;
    toggle_boat_rider(v);
    g_gamepad_vk_state['W']=1;
    ingame_tick();
    assert(g_player_motion_z>0 && !g_player_on_ground);
    PexPlayerRenderState rider;
    player_render_capture_current(&rider);
    assert(rider.riding_boat);
    float input=g_player_motion_z;
    ingame_tick();
    assert(fabsf(v->mz-input*.2f*.99f)<.00001f);
    /* The model turns once speed exceeds sqrt(.001). Hold W well
       beyond that transition and across two chunk boundaries. */
    for (int chunk=1;chunk<=3;++chunk) {
        int cx=flat_local_chunk_x(8),cz=flat_local_chunk_z(chunk*16);
        g_flat_world_chunk_generated[cz][cx]=1;
        g_flat_chunk_world_cx[cz][cx]=0;
        g_flat_chunk_world_cz[cz][cx]=chunk;
    }
    for (int x=7;x<11;++x) for (int z=12;z<60;++z)
        flat_set_fluid(x,140,z,BLOCK_STILL_WATER,0);
    for (int i=2;i<200;++i) {
        float last_z=v->z;
        /* Hold a fixed world heading for the existing forced-input physics trace. */
        g_player_yaw=0;
        ingame_tick();
        if (v->yaw<v->prev_yaw-19.f) assert(g_player_yaw==-10.f);
        assert(v->active && g_ridden_boat==v && v->z>last_z);
        assert(g_player_prev_yaw==0 && v->x==8.5f && fabsf(v->y-141.2f)<.25f);
        player_render_capture_current(&rider);
        assert(rider.ridden_hull.z==v->z && rider.ridden_hull.prev_z==last_z);
    }
    assert(v->z>40 && fabsf(v->yaw+90)<.001f);
    assert(fabsf(g_player_x-v->x)<.00001f && fabsf(g_player_z-v->z+.4f)<.00001f);
    printf("200 ticks holding W, travel %.3f, camera yaw %.2f, hull yaw %.2f\n",v->z-8.5f,g_player_yaw,v->yaw);
    /* Turn while planing. The previous rider input is consumed first.
       Opposite input brakes one axis without erasing sideways momentum. */
    int old_back=g_opts.keys[2], old_sneak=g_opts.keys[5];
    g_opts.keys[2]='S';
    g_opts.keys[5]=16;
    for (int i=0;i<34;++i) {
        g_player_yaw=90;
        float mx=v->mx,mz=v->mz, yaw=v->yaw;
        float expected_x=(mx+.2f*g_player_motion_x)*.99f;
        float expected_z=(mz+.2f*g_player_motion_z)*.99f;
        if (i==16) g_gamepad_vk_state['W']=0;
        if (i==20) g_gamepad_vk_state['S']=1;
        ingame_tick();
        assert(fabsf(v->mx-expected_x)<.00001f && fabsf(v->mz-expected_z)<.00001f);
        assert(g_player_prev_yaw==90 && fabsf(g_player_yaw-90)<=10.f && fabsf(v->yaw-yaw)<=20.001f);
        assert(fabsf(hypotf(g_player_x-v->x,g_player_z-v->z)-.4f)<.00001f);
        assert(v->mz>0 && (i==0 ? v->mz>mz : v->mz<mz));
        if (i>0 && i<=16) assert(v->mx<mx);
        if (i>16) assert(v->mx>mx);
        if (i>=17 && i<20) assert(fabsf(v->mx-mx*.99f)<.00001f);
        if (i>20) assert(v->mx>mx*.99f+.003f);
    }
    /* Installed 1.2.5 ep, forced rider input on a flat lake, tick 234. */
    assert(fabsf(v->x-7.644071f)<.0001f && fabsf(v->z-51.922536f)<.0001f);
    assert(fabsf(v->yaw+89.748009f)<.001f);
    assert(fabsf(v->mx+.0008487f)<.00001f && fabsf(v->mz-.1929751f)<.00001f);
    g_gamepad_vk_state['S']=0;
    g_opts.keys[2]=old_back; g_opts.keys[5]=old_sneak;
    g_gamepad_vk_state['W']=1;
    v->x=8.5f; v->mx=g_player_motion_x=0;
    for (int x=7;x<11;++x) for (int z=12;z<60;++z) flat_set_block_raw(x,140,z,0);
    for (int chunk=1;chunk<=3;++chunk)
        g_flat_world_chunk_generated[flat_local_chunk_z(chunk*16)][flat_local_chunk_x(8)]=0;
    v->z=8.5f; v->mz=0; g_player_motion_z=0;
    toggle_boat_rider(v);
    toggle_boat_rider(v);
    g_player_yaw=90;
    ingame_tick();
    ingame_tick();
    assert(v->mx<0 && fabsf(v->mz)<.00001f && g_player_yaw==90);
    g_player_yaw=0;
    g_gamepad_vk_state['W']=0;
    g_gamepad_vk_state['D']=1;
    ingame_tick();
    ingame_tick();
    g_gamepad_vk_state['D']=0;
    assert(v->mx<0 && fabsf(g_player_y-v->y-.82f)<.00002f);
    g_player_pitch=90;
    ingame_right_click();
    assert(!g_ridden_boat && fabsf(g_player_y-v->y-1.92f)<.00002f);
    assert(player_near_boat());
    ingame_right_click();
    assert(g_ridden_boat==v);
    /* Ambient flow contributes once even with both controls released. */
    g_player_motion_x=.25f;
    v->mx=v->mz=0;
    v->yaw=0; v->x=8.1f; v->z=8.5f; v->y=141.12f;
    seat_boat_rider(v);
    flat_set_fluid(9,140,8,BLOCK_STILL_WATER,3);
    ingame_tick();
    assert(fabsf(g_player_motion_x-.014f*.8f)<.00001f);
    flat_set_fluid(9,140,8,BLOCK_STILL_WATER,0);
    int particles=g_next_dig_particle;
    int water_particles=g_opts.sf_water_particles;
    g_opts.sf_water_particles=1;
    v->mx=.25f; v->mz=0;
    update_vehicles();
    assert(g_next_dig_particle-particles==16 && v->active);
    for (int i=particles;i<g_next_dig_particle;++i) {
        DigParticle *p=&g_dig_particles[i%MAX_DIG_PARTICLES];
        assert(p->kind==PARTICLE_SPLASH && p->tile>=20 && p->tile<=23);
        assert(hypotf(p->mx,p->mz)<=.05401f);
    }
    add_splash_particle(8.5f,141.5f,8.5f,.2f,0,0);
    DigParticle *drop=&g_dig_particles[(g_next_dig_particle-1)%MAX_DIG_PARTICLES];
    update_dig_particles();
    assert(drop->active && fabsf(drop->y-141.56f)<.00002f && fabsf(drop->my-.0588f)<.00001f);
    drop->x=8.5f; drop->y=140.95f; drop->my=-.04f;
    update_dig_particles();
    assert(!drop->active); /* submerged at this lake's surface */
    flat_set_block_raw(5,140,8,BLOCK_STONE);
    add_splash_particle(5.5f,141.12f,8.5f,0,0,0);
    drop=&g_dig_particles[(g_next_dig_particle-1)%MAX_DIG_PARTICLES];
    drop->my=-.05f;
    update_dig_particles();
    assert(fabsf(drop->y-141.1f)<.00002f && drop->my==0);
    flat_set_block_raw(5,140,8,0);
    g_opts.sf_water_particles=water_particles;
    flat_set_block_raw(9,141,8,BLOCK_STONE);
    v->x=8.24f; v->y=141.12f; v->mx=.25f;
    update_vehicles();
    assert(!v->active && !g_ridden_boat);
    flat_set_block_raw(9,141,8,0);
    g_player_y=146;
    assert(spawn_flat_vehicle(FLAT_VEHICLE_BOAT,8.5f,141.12f,8.5f,0));
    assert(spawn_flat_vehicle(FLAT_VEHICLE_BOAT,10.05f,141.12f,8.5f,0));
    flat_set_block_raw(8,141,8,BLOCK_SNOW_LAYER);
    boat_contacts(v);
    assert(v->mx<0 && g_vehicles[1].mx>0 && !flat_get_block(8,141,8));
    g_vehicles[1].active=0;
    v->mx=0;
    g_player_x=7.20f; g_player_y=142.62f; g_player_z=8.5f;
    g_player_motion_x=.3f; g_player_motion_y=g_player_motion_z=0;
    g_player_pitch=0;
    ingame_tick();
    assert(fabsf(g_player_x-7.45f)<.0001f);
    assert(fabsf(v->mx-.05f)<.00001f && fabsf(g_player_motion_x+.05f)<.00001f);
    g_player_y=146;
    PassiveMob cow={0};
    passive_mob_init(&cow,PASSIVE_MOB_COW,9.95f,141,8.5f);
    cow.mx=-.3f;
    passive_mob_tick_living(&cow);
    assert(fabsf(cow.x-9.7f)<.0001f && fabsf(cow.mx-.05f)<.00001f);
    assert(fabsf(v->mx)<.00001f);
    cow.y=142;
    passive_mob_tick_living(&cow);
    assert(fabsf(v->mx)<.00001f);
    /* A low-speed glancing blow clips only the blocked component. */
    flat_set_block_raw(9,141,8,BLOCK_STONE);
    v->x=8.24f; v->mx=.16f; v->mz=.10f;
    update_vehicles();
    assert(v->active && v->x==8.25f && v->mx==0 && fabsf(v->mz-.099f)<.00001f);
    flat_set_block_raw(9,141,8,0);
    memset(g_vehicles,0,sizeof(g_vehicles));
    for (int x=7;x<11;++x) for (int z=7;z<12;++z) flat_set_block_raw(x,140,z,0);
    assert(spawn_flat_vehicle(FLAT_VEHICLE_BOAT,8.5f,141.5f,8.5f,0));
    flat_set_block_raw(8,141,8,BLOCK_FIRE);
    boat_environment(v);
    assert(v->damage_taken==10 && v->fire_ticks>0);
    flat_set_fluid(8,141,8,BLOCK_STILL_WATER,0);
    boat_environment(v);
    assert(v->in_water && v->fire_ticks==0);
    flat_set_block_raw(8,141,8,0);
    FlatProjectile blast={.x=8.5f,.y=141.5f,.z=8.5f};
    pex_local_explosion(&blast,1,0,pex_damage_source_simple(PEX_DAMAGE_EXPLOSION));
    assert(!v->active);
    puts("Boat targeting, riding, steering, wake, dismount, crash, push, snow, fire and blast passed");
}

static void test_entity_boxes(void) {
    /* Registry IDs and base sizes. The two slime entries use size two. */
    static const struct { int id; float w,h; } mobs[] = {
        {50,.6f,1.8f},{51,.6f,1.8f},{52,1.4f,.9f},{53,3.6f,10.8f},{54,.6f,1.8f},
        {55,1.2f,1.2f},{56,4,4},{57,.6f,1.8f},{58,.6f,2.9f},{59,.7f,.5f},
        {60,.3f,.7f},{61,.6f,1.8f},{62,1.2f,1.2f},{63,16,8},{90,.9f,.9f},
        {91,.9f,1.3f},{92,.9f,1.3f},{93,.3f,.7f},{94,.95f,.95f},{95,.6f,.8f},
        {96,.9f,1.3f},{97,.4f,1.8f},{98,.6f,.8f},{99,1.4f,2.9f},{120,.6f,1.8f}
    };
    assert(sizeof(mobs)/sizeof(*mobs) == sizeof(g_pex_mob_info)/sizeof(*g_pex_mob_info));
    for (size_t i=0; i<sizeof(mobs)/sizeof(*mobs); ++i) {
        int type = passive_mob_type_from_egg(mobs[i].id);
        assert(type != PASSIVE_MOB_NONE);
        assert(passive_mob_width_for_type(type)==mobs[i].w && passive_mob_height_for_type(type)==mobs[i].h);
    }
    PassiveMob dragon = {0};
    const int widths[]={3,5,4,4,2,2,2}, heights[]={3,3,2,3,2,2,2};
    for (int i=0; i<7; ++i) {
        FlatAABB b;
        passive_dragon_part_box_125(&dragon,i,&b);
        assert(b.maxx-b.minx==widths[i] && b.maxz-b.minz==widths[i]);
        assert(fabsf(b.maxy-b.miny-heights[i])<.00001f);
    }
    assert(vehicle_half_height(FLAT_VEHICLE_BOAT)==.3f);
    const float diameters[]={0,.25f,.25f,.5f,.3125f,1,.25f,.25f,.25f};
    for (int i=1;i<=8;i++) assert(projectile_half_width(i)*2==diameters[i]);
    g_mp_connected=g_player_dead=g_game_mode=g_hearts_life=0;
    g_player_health=20;
    g_player_x=5.5f; g_player_y=120.5f; g_player_z=4.5f;
    g_player_yaw=g_player_pitch=0;
    g_player_food_level=6;
    assert(!player_can_sprint_125());
    g_game_mode=1;
    assert(!player_can_sprint_125());
    g_game_mode=0;
    g_player_food_level=7;
    assert(player_can_sprint_125());
    g_player_food_level=20;
    g_inventory[0]=make_stack(ITEM_WOODEN_SWORD,1,0);
    assert(try_start_sword_item_use(g_inventory) && player_is_blocking_125());
    assert(player_attack_entity_from(pex_damage_source_simple(PEX_DAMAGE_MOB),5));
    assert(g_player_health==17);
    cancel_sword_item_use();
    g_player_health=20;
    g_hearts_life=0;

    FlatProjectile *p=g_projectiles;
    FlatProjectile arrow={.active=1,.type=FLAT_PROJECTILE_ARROW,.owner_type=3,.age=5,
                          .x=5.5f,.y=120.5f,.z=12.5f,.mz=-9.f,.damage=1};
    float t;
    arrow.x=6.09f;
    assert(pex_projectile_player_hit(&arrow,arrow.x,arrow.y,3.5f,&t));
    arrow.x=6.11f;
    assert(!pex_projectile_player_hit(&arrow,arrow.x,arrow.y,3.5f,&t));
    arrow.x=5.5f;
    flat_set_block(5,120,7,BLOCK_STONE);
    *p=arrow;
    update_projectiles();
    assert(p->in_ground && p->tile_z==7 && p->in_tile==BLOCK_STONE && fabsf(p->z-8.05f)<.001f);
    assert(g_player_health==20);
    PassiveMob *m=g_passive_mobs;
    *m=(PassiveMob){.active=1,.type=PASSIVE_MOB_COW,.width=.9f,.height=1.3f,
        .health=20,.x=5.5f,.y=120,.z=10};
    *p=arrow;
    update_projectiles();
    assert(!p->active && m->health==11 && g_player_health==20);
    flat_set_block(5,120,7,0);
    *m=(PassiveMob){.active=1,.type=PASSIVE_MOB_COW,.width=.9f,.height=1.3f,
        .health=20,.x=5.5f,.y=120,.z=7};
    *p=(FlatProjectile){.active=1,.type=FLAT_PROJECTILE_LARGE_FIREBALL,.owner_type=1,
        .x=5.5f,.y=120,.z=7.5f,.mz=-1};
    assert(pex_projectile_attack_damage_125(p)==4);
    assert(passive_mobs_attack_from_player() && !p->owner_type && p->mz==1 && m->health==20);
    m->type=PASSIVE_MOB_GHAST;
    assert(pex_projectile_damage_passive_mob(0,p,p->x,p->z) && m->health<=0);
    *m=(PassiveMob){0};
    *p=(FlatProjectile){0};
    flat_set_block(5,120,7,BLOCK_STONE);
    g_vehicles[0]=(FlatVehicle){.active=1,.type=FLAT_VEHICLE_BOAT,.x=5.5f,.y=120.5f,.z=6};
    assert(!flat_raycast().hit);
    g_inventory[0]=(ItemStack){0};
    for (int i=0;i<4;++i) assert(passive_mobs_attack_from_player());
    assert(g_vehicles[0].active && g_vehicles[0].damage_taken==40);
    update_vehicles();
    assert(g_vehicles[0].damage_taken==39);
    flat_set_block_raw(5,120,7,BLOCK_RED_ROSE);
    g_screen=SCREEN_INGAME;
    g_sdl2_mouse_buttons[1]=1;
    mouse_down(0,0);
    assert(!g_vehicles[0].active);
    for (int i=0;i<5;i++) update_breaking();
    assert(flat_get_block(5,120,7)==BLOCK_RED_ROSE && !g_breaking_block);
    g_sdl2_mouse_buttons[1]=0;
    mouse_up(0,0);
    mouse_down(0,0);
    mouse_up(0,0);
    assert(!flat_get_block(5,120,7));
    flat_set_block_raw(5,120,7,BLOCK_RED_ROSE);
    passive_mob_init(m,PASSIVE_MOB_COW,5.5f,120.f,6.f);
    m->health=1;
    g_sdl2_mouse_buttons[1]=1;
    mouse_down(0,0);
    assert(m->death_time>0 && flat_raycast().hit);
    for (int i=0;i<5;i++) update_breaking();
    assert(flat_get_block(5,120,7)==BLOCK_RED_ROSE && !g_breaking_block);
    player_render_begin_frame();
    for (int i=0;i<5;i++) update_breaking();
    assert(!flat_get_block(5,120,7));
    g_sdl2_mouse_buttons[1]=0;
    mouse_up(0,0);
    *m=(PassiveMob){0};
    flat_set_block_raw(5,120,7,BLOCK_STONE);
    g_vehicles[0]=(FlatVehicle){.active=1,.type=FLAT_VEHICLE_MINECART_RIDEABLE,.x=5.5f,.y=120.5f,.z=6};
    float before_x=g_player_x,before_y=g_player_y,before_z=g_player_z;
    assert(passive_mobs_player_interact() && g_ridden_boat==g_vehicles);
    toggle_boat_rider(g_vehicles);
    g_player_x=before_x; g_player_y=before_y; g_player_z=before_z;
    *p=(FlatProjectile){.active=1,.type=FLAT_PROJECTILE_ARROW,.x=5.5f,.y=120.5f,.z=4,.mz=3,.damage=2};
    update_projectiles();
    assert(!p->active && !g_vehicles[0].active);
    g_falling_blocks[0]=(FlatFallingBlock){.active=1,.x=5.5f,.y=120.5f,.z=6};
    assert(!flat_raycast().hit);
    g_falling_blocks[0].active=0;
    assert(flat_raycast().hit);
    flat_set_block(5,120,7,0);
}

static void test_local_targeting(void) {
    g_mp_connected = g_game_mode = g_player_dead = g_selected_hotbar_slot = 0;
    g_player_riding_passive_mob = -1;
    g_screen = SCREEN_INGAME;
    g_player_x = 5.5f; g_player_y = 120.5f; g_player_z = 4.5f;
    g_player_yaw = g_player_pitch = 0;
    for (int z=4; z<=12; ++z) flat_set_block(5,120,z,0);
    PassiveMob *m = g_passive_mobs;
    *m = (PassiveMob){.active=1,.entity_id=22,.type=PASSIVE_MOB_COW,.health=20,
        .x=5.5f,.y=120,.z=8.01f,.width=.8f,.height=1.4f};
    g_inventory[0] = make_stack(ITEM_BUCKET_EMPTY,1,0);
    assert(!passive_mobs_attack_from_player() && !passive_mobs_player_interact());
    m->z = 7.99f;
    flat_set_block(5,120,8,BLOCK_STONE);
    assert(!flat_raycast().hit && passive_mobs_player_can_interact());
    assert(passive_mobs_player_interact() && g_inventory[0].id == ITEM_BUCKET_MILK);
    g_inventory[0] = make_stack(ITEM_BUCKET_EMPTY,1,0);
    flat_set_block(5,120,7,BLOCK_STONE);
    assert(flat_raycast().bz == 7 && !passive_mobs_player_can_interact());
    assert(!passive_mobs_player_interact() && !passive_mobs_attack_from_player());
    flat_set_block(5,120,7,0);
    flat_set_block(5,120,8,0);
    g_game_mode = 1;
    m->z = 11.01f;
    assert(!passive_mobs_attack_from_player());
    m->z = 10.99f;
    assert(passive_mobs_attack_from_player() && m->health == 19);
    memset(m,0,sizeof(*m));
    flat_set_block(5,120,9,BLOCK_STONE);
    assert(flat_raycast().hit);
    flat_set_block(5,120,8,BLOCK_STONE);
    mine_target(flat_raycast(),1);
    assert(!flat_get_block(5,120,8));
    for (int tick=1; tick<=5; ++tick) {
        mine_target(flat_raycast(),0);
        assert(!!flat_get_block(5,120,9) == (tick < 5));
    }
    world_left_mouse_released();
    flat_set_block(5,120,9,BLOCK_STONE);
    g_game_mode = 0;
    assert(!flat_raycast().hit);
    flat_set_block(5,120,9,BLOCK_WATER);
    int clicked = 0;
    ingame_right_click_impl(&clicked);
    assert(g_inventory[0].id == ITEM_BUCKET_WATER && !flat_get_block(5,120,9));
    flat_set_block(5,120,7,BLOCK_LEVER);
    flat_set_meta_raw(5,120,7,5);
    flat_set_block(5,119,7,BLOCK_STONE);
    g_opts.keys[5] = 'S';
    g_gamepad_vk_state['S'] = 1;
    g_inventory[0] = make_stack(BLOCK_STONE,3,0);
    assert(ingame_has_context_use_target());
    ingame_right_click_impl(&clicked);
    assert((flat_get_meta(5,120,7)&8) && g_inventory[0].count == 3);
    g_gamepad_vk_state['S'] = 0;
    flat_set_block(5,120,7,0);
    flat_set_block(5,119,7,0);
}

static void test_travel_and_hits(void) {
    int cx = flat_local_chunk_x(0), cz = flat_local_chunk_z(0);
    g_flat_world_chunk_generated[cz][cx] = 1;
    g_flat_chunk_world_cx[cz][cx] = g_flat_chunk_world_cz[cz][cx] = 0;
    g_opts.sf_particles = 0;
    /* Java 1.2.5 Block.a(0,meta), excluding four invalid piston-head
       orientations where the original throws an array bounds exception. */
    int trees=g_opts.sf_trees;
    g_opts.sf_trees=SF_FANCY;
    uint64_t tiles=0;
    for (int id=1;id<=124;id++) for (int meta=0;meta<16;meta++) {
        if (id==BLOCK_PISTON_EXTENSION && (meta&7)>5) continue;
        tiles=tiles*31+dig_particle_tile_for_block(id,meta);
    }
    assert(tiles==UINT64_C(0xf312a94e77662c49));
    g_opts.sf_trees=trees;
    /* Java uses full-cell destroy positions even for a thin layer. */
    flat_set_block_raw(5,80,5,BLOCK_SNOW_LAYER);
    flat_set_meta_raw(5,80,5,0);
    int snow_start = g_next_dig_particle;
    spawn_block_destroy_particles(5,80,5,BLOCK_SNOW_LAYER);
    assert(g_next_dig_particle == snow_start + 64);
    for (int i=0; i<64; ++i)
        assert(g_dig_particles[(snow_start+i)%MAX_DIG_PARTICLES].y == 80.125f + (i/4%4)*0.25f);
    const int debris[][3]={{BLOCK_TRAPDOOR,0,84},{BLOCK_TRAPDOOR,7,84},{BLOCK_SILVERFISH,1,16},
                          {BLOCK_WOOL,14,129},{BLOCK_PLANKS,2,214},{BLOCK_TORCH,5,80}};
    for (unsigned j=0;j<sizeof(debris)/sizeof(debris[0]);j++) {
        int id=debris[j][0], first=g_next_dig_particle;
        flat_set_block_raw(5,80,5,id);
        flat_set_meta_raw(5,80,5,debris[j][1]);
        for (int face=0;face<6;face++) spawn_block_hit_particle(5,80,5,face,id);
        spawn_block_destroy_particles(5,80,5,id);
        if (id==BLOCK_SILVERFISH) {
            flat_set_block_raw(5,80,5,0);
            passive_mobs_on_block_broken_125(id,1,5,80,5);
            assert(g_passive_mobs[0].active && g_passive_mobs[0].type==PASSIVE_MOB_SILVERFISH);
            g_passive_mobs[0]=(PassiveMob){0};
        }
        assert(g_next_dig_particle==first+70);
        for (int k=0;k<70;k++) {
            DigParticle *p=&g_dig_particles[(first+k)%MAX_DIG_PARTICLES];
            assert(p->active && p->kind==PARTICLE_DIG && p->tile==debris[j][2]);
        }
    }
    flat_set_block(5,80,5,BLOCK_SLAB);
    for (int upper = 0; upper <= 1; ++upper) {
        flat_set_meta_raw(5,80,5,upper * 8);
        for (int face = 0; face < 6; ++face) {
            DigParticle *p = &g_dig_particles[g_next_dig_particle % MAX_DIG_PARTICLES];
            spawn_block_hit_particle(5,80,5,face,BLOCK_SLAB);
            float h = p->y - 80 - upper * .5f;
            assert(p->active && p->kind == PARTICLE_DIG);
            if (face < 2) assert(fabsf(h - (face ? .6f : -.1f)) < .00001f);
            else assert(h >= .09999f && h <= .40001f);
        }
    }
    flat_set_block(5,80,5,BLOCK_CHEST);
    flat_set_block(6,80,5,BLOCK_CHEST);
    DigParticle *p = &g_dig_particles[g_next_dig_particle % MAX_DIG_PARTICLES];
    spawn_block_hit_particle(5,80,5,1,BLOCK_CHEST);
    assert(p->x < 6 && fabsf(p->y - 80.975f) < .00001f);

    g_screen = SCREEN_INGAME;
    g_mp_connected = 1; /* keep the fixture loaded, local travel backend */
    g_opts.keys[0] = 'W'; g_opts.keys[4] = 32; g_opts.keys[5] = 'S';
    g_player_x = 5.5f; g_player_y = 92; g_player_z = 5.5f; g_player_yaw = 0;
    flat_set_block(5,91,5,BLOCK_LADDER);
    flat_set_meta_raw(5,91,5,2);
    assert(!flat_player_in_ladder());
    flat_set_block(5,90,5,BLOCK_VINE);
    assert(flat_player_in_ladder());
    g_player_on_ground = 0;
    g_player_motion_y = -1;
    g_player_motion_x = .4f;
    g_gamepad_vk_state[32] = 1;
    ingame_tick();
    assert(fabsf(g_player_y - 91.85f) < .00001f && fabsf(g_player_x - 5.65f) < .00001f);
    g_gamepad_vk_state[32] = 0;
    g_gamepad_vk_state['S'] = 1;
    ingame_tick();
    assert(fabsf(g_player_y - 91.85f) < .00001f);
    g_gamepad_vk_state['S'] = 0;
    g_gamepad_vk_state['W'] = 1;
    flat_set_block(5,90,5,BLOCK_LADDER);
    flat_set_meta_raw(5,90,5,2);
    g_player_motion_x = g_player_motion_y = g_player_motion_z = 0;
    ingame_tick();
    assert(!g_player_collided_horiz && g_player_motion_y < 0);
    g_player_z = 5.574f;
    ingame_tick();
    assert(g_player_collided_horiz && fabsf(g_player_motion_y - .1176f) < .00001f);
    float y = g_player_y;
    ingame_tick();
    assert(fabsf(g_player_y - y - .1176f) < .00001f);

    /* A low ceiling brings the player back before the repeat timer expires. */
    g_gamepad_vk_state['W'] = 0;
    g_gamepad_vk_state[32] = 1;
    flat_set_block(8,89,8,BLOCK_STONE);
    flat_set_block(8,92,8,BLOCK_STONE);
    g_player_x = g_player_z = 8.5f; g_player_y = 91.62f;
    g_player_motion_x = g_player_motion_y = g_player_motion_z = 0;
    g_player_on_ground = 1;
    for (int i = 0; i < 10; ++i) {
        ingame_tick();
        assert(g_jump_ticks == 10-i);
    }
    assert(g_player_on_ground);
    ingame_tick();
    assert(g_jump_ticks == 10 && !g_player_on_ground);
    g_gamepad_vk_state[32] = 0;
    ingame_tick();
    assert(!g_jump_ticks);
    /* Forward, release, forward+jump. Ground acceleration and the sprint
       impulse both apply before takeoff drag, including on ice. */
    flat_set_block(8,92,8,0);
    g_player_food_level = 20;
    for (int ice = 0; ice <= 1; ++ice) {
        flat_set_block(8,89,8,ice ? BLOCK_ICE : BLOCK_STONE);
        g_player_z = 8.25f; g_player_y = 91.62f;
        g_player_motion_x = g_player_motion_z = 0;
        g_player_motion_y = -.0784f;
        g_player_on_ground = 1;
        g_gamepad_vk_state['W'] = 1;
        ingame_tick();
        assert(!g_player_sprinting && g_sprint_toggle_timer == 7);
        float drag = (ice ? .98f : .6f) * .91f;
        float accel = .098f * .16277136f / (drag * drag * drag);
        assert(fabsf(g_player_z - 8.25f - accel) < .00001f);
        g_gamepad_vk_state['W'] = 0;
        ingame_tick();
        assert(fabsf(g_player_motion_z - accel * drag * drag) < .00001f);
        g_gamepad_vk_state['W'] = g_gamepad_vk_state[32] = 1;
        ingame_tick();
        float speed = accel * drag * drag + .2f + accel * 1.3f;
        assert(g_player_sprinting && !g_player_on_ground);
        assert(fabsf(g_player_motion_z - speed * drag) < .00001f);
        assert(fabsf(g_player_motion_y - .3332f) < .00001f);
        g_gamepad_vk_state['W'] = g_gamepad_vk_state[32] = 0;
        ingame_tick();
        assert(!g_player_sprinting);
    }
    /* A bound sprint key can also start a local sprint mid-stride. */
    g_mp_connected=0;
    int old_sprint=g_opts.keys[PEX_KEY_SPRINT];
    g_opts.keys[PEX_KEY_SPRINT]='R';
    g_player_z=8.25f; g_player_y=91.62f;
    g_player_motion_x=g_player_motion_y=g_player_motion_z=0;
    g_player_on_ground=1;
    g_gamepad_vk_state['W']=g_gamepad_vk_state['R']=1;
    g_player_potion_effects[PEX_POTION_BLINDNESS].duration=10;
    ingame_tick();
    assert(!g_player_sprinting);
    g_player_potion_effects[PEX_POTION_BLINDNESS].duration=0;
    g_player_food_level=6;
    ingame_tick();
    assert(!g_player_sprinting);
    g_player_food_level=20;
    ingame_tick();
    assert(g_player_sprinting);
    g_gamepad_vk_state['R']=0;
    ingame_tick();
    assert(g_player_sprinting);
    g_gamepad_vk_state['W']=0;
    ingame_tick();
    assert(!g_player_sprinting);
    g_opts.keys[PEX_KEY_SPRINT]=old_sprint;
    g_mp_connected=1;
    /* Flying uses the same input damping before the 0.05 air factor. */
    g_game_mode = 1;
    g_creative_flying = 1;
    g_player_on_ground = 0;
    g_player_y = 120.f;
    g_player_z = 8.f;
    g_player_motion_x = g_player_motion_y = g_player_motion_z = 0;
    g_gamepad_vk_state['W'] = 1;
    ingame_tick();
    assert(fabsf(g_player_z - 8.049f) < .00001f);
    assert(fabsf(g_player_motion_z - .049f * .91f) < .00001f);
    g_gamepad_vk_state['W'] = 0;
    g_game_mode = g_creative_flying = 0;
    /* Repeated diagonal jumps cannot turn sub-millimeter contact into
       an ignored initial overlap on the following tick. */
    for (int x=4; x<=9; ++x) for (int z=4; z<=9; ++z) {
        flat_set_block(x,35,z,BLOCK_STONE);
        if (x==9 || z==9) for (int y=36; y<=39; ++y) flat_set_block(x,y,z,BLOCK_STONE);
    }
    assert(flat_player_aabb_collides(8.7005f,37.62f,8));
    assert(flat_player_aabb_collides(8,37.62f,8.7005f));
    g_opts.keys[1] = 'A';
    g_gamepad_vk_state['A'] = g_gamepad_vk_state['W'] = g_gamepad_vk_state[32] = 1;
    g_player_x = g_player_z = 7.5f; g_player_y = 37.62f;
    g_player_motion_x = g_player_motion_z = 0; g_player_motion_y = -.0784f;
    g_player_on_ground = 1;
    for (int i=0; i<80; ++i) {
        ingame_tick();
        assert(g_player_x <= 8.7f && g_player_z <= 8.7f);
        assert(!flat_player_aabb_collides(g_player_x,g_player_y,g_player_z));
    }
    assert(g_player_x > 8.5f && g_player_z > 8.5f);
    g_gamepad_vk_state['A']=g_gamepad_vk_state['W']=g_gamepad_vk_state[32]=0;
    g_mp_connected=g_game_mode=g_creative_flying=g_hearts_life=0;
    g_player_health=20;
    flat_set_block_raw(6,89,6,BLOCK_SAND);
    flat_set_block_raw(6,90,6,BLOCK_CACTUS);
    g_player_x=g_player_z=6.5f;
    g_player_y=91.f+1.62f;
    g_player_motion_x=g_player_motion_z=g_player_fall_distance=0;
    g_player_motion_y=-.1f;
    ingame_tick();
    assert(g_player_on_ground && fabsf(g_player_y-1.62f-90.9375f)<.001f);
    assert(g_player_health==19);
    ingame_tick();
    assert(g_player_health==19);
    flat_set_block_raw(5,89,6,BLOCK_STONE);
    g_player_x=5.65f;
    g_player_y=91.62f;
    g_player_motion_x=.2f;
    g_player_motion_y=-.0784f;
    g_hearts_life=0;
    ingame_tick();
    assert(fabsf(g_player_x-5.7625f)<.001f && g_player_health==18);
    puts("Travel, cactus contact and hit particles passed");
}

static void test_sleep_and_portals(void) {
    strcpy(g_mc_dir, ".");
    Button slider = {.kind=BUTTON_SLIDER,.id=SF_BUTTON_BASE+SF_GAMMA,.w=108};
    g_drag_slider=&slider;
    g_opts.sf_gamma=0;
    for (int i=0;i<1000;++i) update_slider(&slider,4+i%101);
    assert(!file_exists("options.txt") && g_opts.sf_gamma==0);
    finish_slider_drag();
    assert(file_exists("options.txt") && g_opts.sf_gamma==slider.slider_value);
    slider.id=SF_BUTTON_BASE+SF_FRAMERATE_LIMIT;
    g_opts.max_fps=120;
    g_drag_slider=&slider;
    update_slider(&slider,4);
    assert(g_opts.max_fps==120);
    finish_slider_drag();
    assert(g_opts.max_fps==1);
    int cx=flat_local_chunk_x(0), cz=flat_local_chunk_z(0);
    g_flat_world_chunk_generated[cz][cx]=1;
    g_flat_chunk_world_cx[cz][cx]=g_flat_chunk_world_cz[cz][cx]=0;
    PexPortalPlacement landing;
    assert(!dimension_find_portal_creation_spot(8,40,8,2,&landing));
    assert(landing.base_y==70 && landing.axis==1);
    assert(!dimension_find_portal_creation_spot(8,125,8,3,&landing) && landing.base_y==118);
    for (int x=4;x<=12;x++) for (int z=4;z<=12;z++)
        flat_set_block_raw(x,50,z,BLOCK_NETHERRACK);
    for (int rot=0;rot<4;rot++) {
        assert(dimension_find_portal_creation_spot(8.5f,94,8.5f,rot,&landing));
        assert(landing.base_y==51 && landing.axis==1-(rot&1));
        assert(landing.base_x+!landing.axis==(rot==3 ? 7 : 8));
        assert(landing.base_z+landing.axis==(rot==2 ? 7 : 8));
    }
    for (int x=4;x<=12;x++) for (int z=4;z<=12;z++)
        flat_set_block_raw(x,50,z,x==8 ? BLOCK_STONE : BLOCK_STILL_LAVA);
    assert(dimension_find_portal_creation_spot(8,94,8,0,&landing) && landing.base_y==51);
    for (int z=4;z<=12;z++) flat_set_block_raw(8,50,z,BLOCK_STILL_LAVA);
    assert(!dimension_find_portal_creation_spot(8,94,8,0,&landing));
    flat_set_block_raw(9,94,7,BLOCK_STONE);
    dimension_create_nether_portal(&landing);
    for (int x=7;x<=9;x++) for (int z=8;z<=9;z++) {
        assert(flat_get_block(x,93,z)==BLOCK_OBSIDIAN);
        assert(flat_get_block(x,94,z)==(x==8 ? BLOCK_PORTAL : 0));
    }
    assert(flat_get_block(9,94,7)==BLOCK_STONE);
    int obsidian=0;
    for (int x=4;x<=12;x++) for (int z=4;z<=12;z++)
        for (int y=93;y<=97;y++) obsidian+=flat_get_block(x,y,z)==BLOCK_OBSIDIAN;
    assert(obsidian==18);
    for (int x=4;x<=12;x++) for (int z=4;z<=12;z++) {
        flat_set_block_raw(x,50,z,0);
        for (int y=93;y<=97;y++) flat_set_block_raw(x,y,z,0);
    }
    g_screen=SCREEN_INGAME;
    g_player_health=20;
    g_player_x=8.5f; g_player_y=81.62f; g_player_z=7.5f;
    g_player_yaw=0; g_player_pitch=40;
    ItemStack eyes=make_stack(ITEM_EYE_OF_ENDER,2,0);
    g_world_map_features=0;
    assert(!try_throw_item(&eyes,0) && eyes.count==2);
    g_world_map_features=1;
    assert(try_throw_item(&eyes,0) && eyes.count==1);
    FlatProjectile *eye=&g_projectiles[0];
    assert(eye->type==FLAT_PROJECTILE_EYE && fabsf(hypotf(eye->eye_x-eye->x,eye->eye_z-eye->z)-12)<.0001f);
    assert(eye->eye_y==eye->y+8);
    eye->eye_drops=0;
    update_projectiles();
    assert(fabsf(hypotf(eye->mx,eye->mz)-.03f)<.00001f && eye->my==.015f);
    for (int i=1;i<80;i++) update_projectiles();
    assert(eye->active);
    update_projectiles();
    assert(!eye->active);
    for (int x=1;x<=5;x++) for (int z=1;z<=5;z++) {
        if ((x==1 || x==5)==(z==1 || z==5)) continue;
        flat_set_block_raw(x,65,z,BLOCK_END_PORTAL_FRAME);
        flat_set_meta_raw(x,65,z,6);
    }
    assert(!check_end_portal_complete(3,65,1));
    flat_set_meta_raw(3,65,1,4);
    assert(check_end_portal_complete(3,65,1) && flat_get_block(3,65,3)==BLOCK_END_PORTAL);
    for(int z=6;z<=10;z++) for(int x=7;x<=9;x++) flat_set_block_raw(x,79,z,BLOCK_STONE);
    flat_set_block_raw(8,80,8,BLOCK_BED);
    flat_set_block_raw(8,80,9,BLOCK_BED);
    flat_set_meta_raw(8,80,9,8);
    assert(!block_occludes_render_face(BLOCK_BED));
    g_world_time=6000;
    ingame_right_click();
    assert(!g_sleep_ticks);
    g_world_time=18000;
    ingame_right_click();
    assert(g_sleep_ticks==1 && g_sleep_bed.z==9);
    assert(g_screen==SCREEN_CHAT);
    handle_text_input_utf8("resting");
    handle_keydown(VK_RETURN);
    assert(g_screen==SCREEN_CHAT && !*g_chat_input && g_sleep_ticks==1);
    for (int dir=0; dir<4; ++dir) {
        PexPlayerRenderState view = {0};
        bed_camera_pose(&view,g_sleep_bed,dir);
        assert(fabsf(view.y-80.9375f)<.001f);
        assert(fabsf(view.x-8.5f-.4f*bed_dx[dir])<.001f);
        assert(fabsf(view.z-9.5f-.4f*bed_dz[dir])<.001f);
        float angle=view.yaw*(float)M_PI/180;
        assert(sinf(angle)*bed_dx[dir]-cosf(angle)*bed_dz[dir]>.99f);
    }
    Button leave=leave_bed_button();
    g_game_mode=1;
    g_sdl2_mouse_buttons[SDL_BUTTON_LEFT]=1;
    mouse_down(leave.x-1,leave.y);
    assert(g_sleep_ticks);
    g_sdl2_mouse_buttons[SDL_BUTTON_LEFT]=0;
    mouse_up(leave.x-1,leave.y);
    g_sdl2_mouse_buttons[SDL_BUTTON_LEFT]=1;
    mouse_down(leave.x+1,leave.y+1);
    assert(!g_sleep_ticks && !g_home_bed.valid);
    for (int tick=0;tick<12;++tick) {
        ingame_tick();
        assert(bed_is_intact(g_sleep_bed) && !g_breaking_block && !g_break_swing_holding);
    }
    g_sdl2_mouse_buttons[SDL_BUTTON_LEFT]=0;
    mouse_up(leave.x+1,leave.y+1);
    g_sdl2_mouse_buttons[SDL_BUTTON_LEFT]=1;
    mouse_down(0,0);
    assert(!flat_get_block(8,80,8) && !flat_get_block(8,80,9));
    g_sdl2_mouse_buttons[SDL_BUTTON_LEFT]=0;
    mouse_up(0,0);
    g_game_mode=0;
    flat_set_block_raw(8,80,8,BLOCK_BED);
    flat_set_block_raw(8,80,9,BLOCK_BED);
    flat_set_meta_raw(8,80,9,8);
    use_local_bed(8,80,9);
    assert(g_sleep_ticks);
    g_sdl2_mouse_buttons[SDL_BUTTON_LEFT]=1;
    mouse_down(leave.x-1,leave.y);
    handle_keydown(VK_ESCAPE);
    assert(!g_sleep_ticks && !g_home_bed.valid);
    for (int tick=0;tick<12;++tick) {
        ingame_tick();
        assert(bed_is_intact(g_sleep_bed) && !g_breaking_block && !g_break_swing_holding);
    }
    g_sdl2_mouse_buttons[SDL_BUTTON_LEFT]=0;
    mouse_up(leave.x-1,leave.y);
    g_passive_mobs[0]=(PassiveMob){.active=1,.type=PASSIVE_MOB_ZOMBIE,.x=8,.y=80,.z=6};
    use_local_bed(8,80,9);
    assert(!g_sleep_ticks);
    g_passive_mobs[0].active=0;
    use_local_bed(8,80,9);
    assert(g_sleep_ticks);
    for (int tick=0; tick<99; ++tick) ingame_tick();
    assert(g_sleep_ticks==100 && !g_home_bed.valid);
    g_sdl2_mouse_buttons[SDL_BUTTON_LEFT]=1;
    mouse_down(0,0);
    ingame_tick();
    assert(g_screen==SCREEN_INGAME && g_sleep_consumed_attack && bed_is_intact(g_sleep_bed));
    g_sdl2_mouse_buttons[SDL_BUTTON_LEFT]=0;
    mouse_up(0,0);
    assert(g_world_time==24000 && g_home_bed.valid && !g_sleep_ticks);
    g_player_dead=1; g_player_health=0;
    player_respawn();
    assert(!g_player_dead && g_player_health==20 && fabsf(g_player_y-81.62f)<.001f);
    assert(!flat_player_aabb_collides(g_player_x,g_player_y,g_player_z));
    g_dimension_loading=TRAVEL_HOME;
    dimension_spawn_arrival=1;
    g_player_health=13;
    g_player_xp_level=17;
    g_player_x=100;
    dimension_finish_destination();
    assert(g_home_bed.valid && g_player_x<10 && fabsf(g_player_y-81.62f)<.001f);
    assert(g_player_health==13 && g_player_xp_level==17);
    for (int z=7;z<=10;z++) for (int x=7;x<=9;x++) flat_set_block_raw(x,81,z,BLOCK_STONE);
    float bx,by,bz;
    assert(!bed_exit(g_home_bed,&bx,&by,&bz));
    for (int z=7;z<=10;z++) for (int x=7;x<=9;x++) flat_set_block_raw(x,81,z,0);
    flat_set_block_raw(8,80,9,0);
    assert(!bed_is_intact(g_home_bed));
    flat_set_block_raw(8,80,8,BLOCK_PORTAL);
    g_player_x=g_player_z=8.5f;
    g_game_mode=0;
    dimension_tick_portal_collision();
    assert(!g_dimension_request && g_time_in_portal>0);
    g_time_in_portal=0; g_game_mode=1;
    dimension_tick_portal_collision();
    assert(g_dimension_request==TRAVEL_NETHER);
    g_dimension_request=0;
    g_portal_cooldown=10;
    dimension_tick_portal_collision();
    assert(!g_dimension_request);
    g_player_x=6.5f;
    dimension_tick_portal_collision();
    assert(!g_portal_cooldown);
    g_player_x=8.5f;
    dimension_tick_portal_collision();
    assert(g_dimension_request==TRAVEL_NETHER);
    g_dimension_request=0;
    g_current_dimension=PEX_DIM_END;
    flat_set_block_raw(8,80,8,BLOCK_END_PORTAL);
    dimension_tick_portal_collision();
    assert(g_dimension_request==TRAVEL_CREDITS);
    dimension_begin_loading();
    assert(g_screen==SCREEN_END_ROLL && !g_dimension_request && !g_dimension_loading);
    handle_keydown('W');
    assert(!g_dimension_request);
    handle_keydown(VK_ESCAPE);
    assert(g_dimension_request==TRAVEL_HOME);
    g_dimension_request=0;
    set_screen(SCREEN_INGAME);
    g_current_dimension=PEX_DIM_NETHER;
    g_player_dead=1;
    player_respawn();
    assert(g_dimension_request==TRAVEL_RESPAWN && g_player_dead);
    dimension_begin_loading();
    assert(g_screen==SCREEN_GENERATING && !strcmp(g_worldgen.title,"Respawning"));
    /* Missing distant bed, with another tick before the next render. */
    dimension_spawn_arrival=1;
    g_current_dimension=PEX_DIM_OVERWORLD;
    g_flat_world_chunk_generated[cz][cx]=0;
    g_home_bed=(BedPosition){1,2400,80,2400};
    g_worldgen.phase=3;
    dimension_finish_destination();
    assert(g_dimension_request==TRAVEL_RESPAWN && !g_dimension_loading && !g_worldgen.active);
    worldgen_tick();
    assert(g_player_dead && !g_home_bed.valid && g_screen==SCREEN_GENERATING);
    dimension_begin_loading();
    assert(g_dimension_loading==TRAVEL_RESPAWN);
    assert(g_worldgen.progress==-1 && !strcmp(g_worldgen.status,"Building terrain"));
    memset(g_flat_world_chunk_generated,0,sizeof(g_flat_world_chunk_generated));
    g_player_x=-407.5f;
    g_player_z=2400.5f;
    flat_center_origin_near(g_player_x,g_player_z);
    for (int distance=2;distance<=16;distance*=2) {
        g_opts.render_distance=distance;
        stream_generation_queue_clear();
        queue_initial_terrain();
        assert(g_stream_gen_queue_count==17*17);
        for (int i=0;i<17*17;i++) {
            assert(g_stream_gen_queue_cx[i]==-26-8+i/17);
            assert(g_stream_gen_queue_cz[i]==150-8+i%17);
        }
    }
    stream_generation_queue_clear();
    g_dimension_loading=0;
    queue_initial_terrain();
    assert(g_stream_gen_queue_count==33*33);
#ifdef PEX_WIDE_TERRAIN
    stream_generation_queue_clear();
    g_opts.render_distance = 32;
    assert(stream_render_radius() == 32 && generated_render_radius() == 32);
    assert(stream_load_radius() == 33 && current_render_distance_blocks() == 512);
    queue_initial_terrain();
    assert(g_stream_gen_queue_count == 65*65);
    unsigned char seen[65][65] = {{0}};
    for (int i = 0; i < g_stream_gen_queue_count; ++i) {
        int x = g_stream_gen_queue_cx[i] + 26 + 32, z = g_stream_gen_queue_cz[i] - 150 + 32;
        assert(x >= 0 && x < 65 && z >= 0 && z < 65 && !seen[z][x]);
        seen[z][x] = 1;
    }
    stream_generation_queue_clear();
    g_opts.render_distance = 8;
    stream_queue_missing_chunks(g_flat_world_origin_x-16, g_flat_world_origin_z);
    for (int i = 0; i < g_stream_gen_queue_count; ++i) {
        assert(abs(g_stream_gen_queue_cx[i]+26) <= stream_load_radius());
        assert(abs(g_stream_gen_queue_cz[i]-150) <= stream_load_radius());
    }
    stream_generation_queue_clear();
    g_opts.render_distance = 16;
    queue_initial_terrain();
#endif
    /* Complete the pending fallback from the missing bed in a disposable world. */
    g_dimension_loading=TRAVEL_RESPAWN;
    assert(g_worldgen.phase==-1);
    g_world_type=1;
    g_world_seed=42;
    assert(!g_loaded_world_dir[0]);
    double start=now_seconds();
    worldgen_tick();
    assert(g_stream_gen_queue_count==289);
    while(g_worldgen.phase==1 && now_seconds()-start<45) {
        worldgen_tick();
        if(g_worldgen.phase==1) assert(!strcmp(g_worldgen.status,"Building terrain"));
        Sleep(5);
    }
    assert(g_worldgen.phase==3 && !strcmp(g_worldgen.status,"Simulating the world for a bit"));
    worldgen_tick();
    assert(!g_player_dead && g_screen==SCREEN_INGAME && flat_chunk_generated_at_block(0,0));
    printf("Respawn completed in %.3fs at %.1f %.1f %.1f\n",now_seconds()-start,g_player_x,g_player_y,g_player_z);
    world_stream_service_shutdown();
    g_current_dimension=PEX_DIM_END;
    dimension_spawn_arrival=0;
    g_player_x=100; g_player_z=0; g_player_y=50+PEX_PLAYER_EYE_HEIGHT;
    flat_set_block_raw(103,51,0,BLOCK_STONE);
    flat_set_block_raw(98,53,-2,BLOCK_STONE);
    dimension_finish_destination();
    assert(g_player_yaw==90 && g_player_y==52+PEX_PLAYER_EYE_HEIGHT);
    assert(flat_get_block(103,51,0)==BLOCK_STONE);
    for (int x=98;x<=102;x++) for (int z=-2;z<=2;z++) {
        assert(flat_get_block(x,51,z)==BLOCK_OBSIDIAN);
        for (int y=52;y<=54;y++) assert(!flat_get_block(x,y,z));
    }
    flat_set_block_raw(100,52,0,BLOCK_END_PORTAL);
    g_portal_cooldown=0;
    g_inventory[0]=make_stack(ITEM_DIAMOND,7,0);
    g_player_health=12;
    g_player_xp_level=19;
    g_home_bed=(BedPosition){1,2400,80,2400};
    g_opts.render_distance=2;
    dimension_tick_portal_collision();
    dimension_begin_loading();
    assert(g_screen==SCREEN_END_ROLL);
    handle_keydown(VK_ESCAPE);
    dimension_begin_loading();
    assert(g_dimension_loading==TRAVEL_HOME);
    start=now_seconds();
    while (g_worldgen.active && now_seconds()-start<45) {
        worldgen_tick();
        Sleep(5);
    }
    assert(g_current_dimension==PEX_DIM_OVERWORLD && g_screen==SCREEN_INGAME);
    assert(!g_dimension_loading && !g_worldgen.active && !g_player_dead);
    assert(g_player_health==12 && g_player_xp_level==19 && !g_home_bed.valid);
    assert(g_inventory[0].id==ITEM_DIAMOND && g_inventory[0].count==7);
    assert(flat_chunk_generated_at_block((int)g_player_x,(int)g_player_z));
    world_stream_service_shutdown();
    puts("Beds, portal activation, End landing, credits and Overworld return passed");
}

static void test_light_removal(void) {
    /* Keep the queue deterministic and drain it in the same tiles as the workers. */
    flat_begin_persistent_edit();
    for (int z=0;z<3;++z) for (int x=0;x<3;++x) {
        int cx=flat_local_chunk_x(16*x), cz=flat_local_chunk_z(16*z);
        g_flat_world_chunk_generated[cz][cx]=1;
        g_flat_chunk_world_cx[cz][cx]=x;
        g_flat_chunk_world_cz[cz][cx]=z;
        flat_publish_light_ready(cx,cz,1,0);
        flat_set_block_raw(16*x,78,16*z,BLOCK_STONE);
        flat_set_block_raw(16*x,80,16*z,BLOCK_STONE);
    }
    g_screen=SCREEN_INGAME;
    g_opts.keys[5]=VK_SHIFT;
    flat_set_block_raw(20,80,20,BLOCK_REDSTONE_ORE);
    flat_set_block_raw(21,80,20,BLOCK_STONE);
    activate_redstone_ore(20,80,20);
    assert(flat_get_block(20,80,20)==BLOCK_REDSTONE_ORE_GLOWING);
    int sparks=0;
    for (int j=0;j<MAX_DIG_PARTICLES;j++) if (g_dig_particles[j].active && g_dig_particles[j].kind==PARTICLE_RED_DUST) sparks++;
    assert(sparks==4);
    /* Three draws in section 4, then force the first draw in section 5
       of the first loaded chunk to hit its local origin. */
    g_player_x=g_player_z=0;
    flat_set_block_raw(0,80,0,BLOCK_REDSTONE_ORE_GLOWING);
    /* Keep the weather sample from advancing the shared column selector. */
    jr_set_seed(&fire_clock,0);
    fire_lcg=0;
    for (int j=0;j<4;j++) fire_lcg=(fire_lcg-1013904223u)*0xaaaaaaabu;
    fire_random_ticks();
    assert(flat_get_block(0,80,0)==BLOCK_REDSTONE_ORE);
    flat_set_block_raw(0,80,0,BLOCK_STONE);
    flat_set_block_raw(20,80,20,0); flat_set_block_raw(21,80,20,0);
    float c0[3], c1[3], mid[3];
    flat_lightmap_color(64,c0,c0+1,c0+2);
    flat_lightmap_color(80,c1,c1+1,c1+2);
    flat_lightmap_color(72,mid,mid+1,mid+2);
    for (int j=0;j<3;j++) assert(fabsf(mid[j]-(c0[j]+c1[j])*.5f)<.00001f);
    PassiveMob a={.width=.6f};
    float mx=0,mz=0;
    living_push_125(&a,.64f,.64f,.6f,&mx,&mz);
    assert(fabsf(mx-.04f)<.00001f && mx==-a.mx && mz==-a.mz);
    g_player_x=23.5f; g_player_y=80.04f; g_player_z=21.5f;
    g_player_yaw=g_player_pitch=0;
    flat_set_block_raw(23,80,23,BLOCK_STONE);
    flat_set_block_raw(23,79,23,BLOCK_STONE);
    assert(flat_raycast().by==80);
    g_gamepad_vk_state[VK_SHIFT]=1;
    tick_view_drop();
    FlatRayHit low=flat_raycast();
    assert(low.hit && low.by==79 && fabsf(low.hy-79.96f)<.0001f);
    assert(player_view_drop(1)==0 && g_player_y==80.04f);
    g_gamepad_vk_state[VK_SHIFT]=0;
    tick_view_drop();
    assert(fabsf(g_view_drop-.032f)<.00001f);
    g_player_prev_y=g_player_y;
    player_render_capture_current(&g_player_render_frame);
    assert(fabsf(render_eye_y(.5f)-(g_player_y-.056f))<.00001f);
    g_prev_view_drop=g_view_drop=0;
    flat_set_block_raw(23,80,23,0);
    flat_set_block_raw(23,79,23,BLOCK_SLAB);
    float distance=0;
    assert(passive_ray_clear_blocks_125(23.5f,79.8f,21.5f,23.5f,79.8f,25));
    assert(!passive_ray_clear_blocks_125(23.5f,79.2f,21.5f,23.5f,79.2f,25));
    assert(third_person_trace_blocks(23.5f,79.2f,21.5f,23.5f,79.2f,25,&distance));
    assert(fabsf(distance-1.5f)<.0001f);
    assert(!third_person_trace_blocks(23.5f,79.8f,21.5f,23.5f,79.8f,25,&distance));
    g_flat_sky_light[flat_y_index(80)][flat_storage_z_index(23)][flat_storage_index(23)]=13;
    for (int i=-1;i<=1;i++) for (int j=-1;j<=1;j++)
        g_flat_sky_light[flat_y_index(79)][flat_storage_z_index(23+i)][flat_storage_index(23+j)]=0;
    assert(flat_sample_sky_light(23,79,23,1)==13);
    flat_set_block_raw(23,79,23,0);
    DigParticle fx={.kind=PARTICLE_PORTAL,.age=5,.max_age=10};
    assert(particle_light_125(0x200030,&fx,.5f)==0x2f0030);
    fx.kind=PARTICLE_FLAME;
    assert(particle_light_125(0x200030,&fx,0)==0x2000a8);
    assert(particle_light_125(0x2000c0,&fx,0)==0x2000f0);
    assert(mob_light_y(70.f,1.8f)==71 && mob_light_y(70.f,.9f)==70);
    float gamma=g_opts.sf_gamma;
    g_opts.sf_gamma=0;
    float brightness=passive_brightness_at(23,80,23);
    g_opts.sf_gamma=1;
    assert(brightness==passive_brightness_at(23,80,23));
    g_opts.sf_gamma=gamma;
    const int sources[]={BLOCK_TORCH,BLOCK_GLOWSTONE,BLOCK_REDSTONE_TORCH_ON};
    for (int i=0;i<ARRAY_COUNT(sources);++i) {
        int strength=flat_block_light_value_for_id(sources[i]);
        flat_set_block(23,79,23,sources[i]);
        while (flat_lighting_pending_dirty()) flat_flush_pending_lighting();
        assert(flat_get_block_light(24,79,23)==strength-1);
        flat_set_block(23,79,23,0);
        while (flat_lighting_pending_dirty()) flat_flush_pending_lighting();
        printf("Removed %d, remaining light at neighbor %d\n",sources[i],flat_get_block_light(24,79,23));
        fflush(stdout);
        for (int y=65;y<=93;y++) for (int z=9;z<=37;z++) for (int x=9;x<=37;x++)
            assert(flat_get_block_light(x,y,z)==0);
    }
    flat_set_block(15,79,15,BLOCK_GLOWSTONE);
    flat_set_block(19,79,15,BLOCK_TORCH);
    while (flat_lighting_pending_dirty()) flat_flush_pending_lighting();
    int cx=flat_local_chunk_x(16), cz=flat_local_chunk_z(16);
    unsigned revision=g_flat_chunk_light_version[cz][cx];
    flat_set_block(15,79,15,0);
    assert(g_flat_chunk_light_version[cz][cx]!=revision);
    assert(flat_get_block_light(15,79,15)==10 && flat_get_block_light(19,79,15)==14);
    while (flat_lighting_pending_dirty()) flat_flush_pending_lighting();
    assert(flat_get_block_light(15,79,15)==10 && flat_get_block_light(19,79,15)==14);
    flat_set_block(19,79,15,0);
    while (flat_lighting_pending_dirty()) flat_flush_pending_lighting();
    assert(!flat_get_block_light(16,79,15));
    /* Break between the placement preview and the first worker pass. */
    for (int i=0;i<3;i++) {
        int y=i==0 ? FLAT_WORLD_Y_MIN : i==1 ? FLAT_WORLD_Y_MAX : 79;
        flat_set_block(15,y,15,BLOCK_GLOWSTONE);
        assert(flat_get_block_light(16,y,15)==14);
        flat_set_block(15,y,15,0);
        assert(!g_flat_block_light[flat_y_index(y)][flat_storage_z_index(15)][flat_storage_index(16)]);
    }
    while (flat_lighting_pending_dirty()) flat_flush_pending_lighting();
    assert(!flat_get_block_light(16,79,15));
    flat_set_block_raw(14,77,22,BLOCK_STONE);
    /* An enclosed corridor crosses the chunk seam. Neither light channel
       can take a detour around the block at the doorway. */
    for (int x=12; x<=28; ++x) for (int z=21; z<=23; ++z) for (int y=78; y<=80; ++y)
        flat_set_block_raw(x,y,z,(x==12 || x==28 || z!=22 || y!=79) ? BLOCK_STONE : 0);
    while (flat_lighting_pending_dirty()) flat_flush_pending_lighting();
    /* Java 1.2.5 saved light, X=13..27, one hex digit per cell. */
    const char *dark="000000000000000", *torch="dedcba987654321", *sun="efedcba98765432";
    const struct { int x,y,id; const char *block,*sky; } edits[] = {
        {14,79,BLOCK_TORCH,torch,dark},
        {15,79,BLOCK_STONE,"de0000000000000",dark},
        {15,79,0,torch,dark},
        {15,79,BLOCK_GLASS,torch,dark},
        {15,79,BLOCK_ICE,"deba98765432100",dark},
        {15,79,0,torch,dark},
        {14,78,0,dark,dark}, /* Floor removal also dislodges the torch. */
        {14,78,BLOCK_STONE,dark,dark},
        {14,80,0,dark,sun},
        {14,80,BLOCK_STONE,dark,dark},
        {14,80,BLOCK_GLASS,dark,sun},
        {14,80,BLOCK_ICE,dark,"aba987654321000"},
        {14,80,BLOCK_STONE,dark,dark}
    };
    for (int i=0;i<ARRAY_COUNT(edits);i++) {
        flat_set_block(edits[i].x,edits[i].y,22,edits[i].id);
        if (edits[i].id==BLOCK_TORCH) flat_set_meta_raw(14,79,22,5);
        if (edits[i].y==78 && !edits[i].id) {
            unsupported_block_neighbor_cleanup(14,78,22);
            assert(!flat_get_block(14,79,22));
        }
        while (flat_lighting_pending_dirty()) flat_flush_pending_lighting();
        char block[16]={0},sky[16]={0};
        for (int x=13;x<=27;x++) {
            block[x-13]="0123456789abcdef"[flat_get_block_light(x,79,22)];
            sky[x-13]="0123456789abcdef"[flat_get_sky_light(x,79,22)];
        }
        printf("Tunnel edit %d block %s sky %s\n",i,block,sky);
        fflush(stdout);
        assert(!strcmp(block,edits[i].block));
        assert(!strcmp(sky,edits[i].sky));
    }
    flat_end_persistent_edit();
    flat_lighting_worker_shutdown();
    puts("Block light removal passed");
}

static void test_layout_controls(void) {
    memcpy(g_opts.keys,default_keys,sizeof(default_keys));
    g_game_mode=1;
    g_screen=SCREEN_INGAME;
    SDL_Event e={0};
    const SDL_Scancode codes[]={SDL_SCANCODE_W,SDL_SCANCODE_A,SDL_SCANCODE_S,SDL_SCANCODE_D,
                                SDL_SCANCODE_E,SDL_SCANCODE_T};
    const int symbols[]={0x635,0x634,0x633,0x6cc,0x62b,0x641};
    for (int i=0;i<ARRAY_COUNT(codes);i++) {
        e.type=SDL_KEYDOWN;
        e.key.keysym.scancode=codes[i];
        e.key.keysym.sym=symbols[i];
        sdl2_handle_event(&e);
        if (i<4) assert(key_down_vk(g_opts.keys[i]));
        if (i==4) assert(g_screen==SCREEN_CREATIVE);
        if (i==5) assert(g_screen==SCREEN_CHAT);
        e.type=SDL_KEYUP;
        e.key.keysym.sym=SDLK_UNKNOWN;
        sdl2_handle_event(&e);
        assert(!key_down_vk('A'+codes[i]-SDL_SCANCODE_A));
        if (i==4) set_screen(SCREEN_INGAME);
    }
    SDL_Event text={0};
    text.type=SDL_TEXTINPUT;
    strcpy(text.text.text,"سلام");
    sdl2_handle_event(&text);
    assert(!strcmp(g_chat_input,text.text.text));
    chat_key(VK_LEFT,0,0);
    chat_key(VK_BACK,0,0);
    assert(!strcmp(g_chat_input,"سلم"));
    chat_replace("ا");
    assert(!strcmp(g_chat_input,text.text.text));
    chat_key('A',1,0);
    chat_replace("  /say a  b   ");
    handle_keydown(VK_RETURN);
    assert(chat_sent==1 && !strcmp(chat_history[0],"/say a  b"));
    set_screen(SCREEN_CHAT);
    chat_replace("draft");
    handle_keydown(VK_UP);
    assert(!strcmp(g_chat_input,chat_history[0]));
    handle_keydown(VK_DOWN);
    assert(!strcmp(g_chat_input,"draft"));
    handle_keydown(VK_UP);
    handle_keydown(VK_RETURN);
    assert(chat_sent==1);
    set_screen(SCREEN_CHAT);
    chat_replace("left right");
    chat_key(VK_LEFT,1,1);
    chat_replace("new");
    assert(!strcmp(g_chat_input,"left new"));
    chat_key(VK_HOME,0,0);
    chat_key(VK_DELETE,1,0);
    assert(!strcmp(g_chat_input,"new"));
    chat_key('A',1,0);
    chat_replace("§\n");
    assert(!*g_chat_input);
    chat_replace("\xc0\xaf\xed\xa0\x80\xf4\x90\x80\x80\xe2Z\x80");
    assert(!strcmp(g_chat_input,"Z"));
    chat_key(VK_BACK,0,0);
    for (int i=0;i<51;i++) chat_replace("🌍");
    assert(chat_units(g_chat_input)==100 && strlen(g_chat_input)==200);
    chat_key('A',1,0);
    for (int i=0;i<101;i++) chat_replace("雪");
    assert(chat_units(g_chat_input)==100 && strlen(g_chat_input)==300);
    chat_key('A',1,0);
    chat_replace("/tell al");
    int backend=g_mp_join_backend,connected=g_mp_connected;
    g_mp_connected=1;
    g_mp_join_backend=PEX_MP_JOIN_BACKEND_JAVA_PROTOCOL_47JE;
    J47Profile saved[2]={g_j47.profiles[0],g_j47.profiles[1]};
    g_j47.profiles[0]=(J47Profile){.used=1,.listed=1,.name="Alice"};
    g_j47.profiles[1]=(J47Profile){.used=1,.listed=1,.name="Alex"};
    handle_keydown(VK_TAB);
    assert(!strcmp(g_chat_input,"/tell Alice"));
    handle_keydown(VK_TAB);
    assert(!strcmp(g_chat_input,"/tell Alex"));
    handle_keydown(VK_TAB);
    assert(!strcmp(g_chat_input,"/tell Alice"));
    memcpy(g_j47.profiles,saved,sizeof(saved));
    /* Inspect the real protocol queue without connecting to a server. */
    assert(!g_j47.tx && !g_j47.tx_len);
    int state=g_j47.state, threshold=g_j47.compression_threshold, ready=g_mp_world_ready;
    g_j47.state=PEX_JAVA47_PLAY;
    g_mp_world_ready=1;
    g_j47.compression_threshold=-1;
    chat_key('A',1,0);
    chat_replace("  /plugin:cmd  @a ~ -2 ");
    while (chat_units(g_chat_input)<100) chat_replace("雪");
    char expected[CHAT_INPUT_CAP], decoded[CHAT_INPUT_CAP];
    strcpy(expected,g_chat_input+2);
    handle_keydown(VK_RETURN);
    J47Reader packet={.data=g_j47.tx,.len=g_j47.tx_len};
    int32_t length;
    assert(j47_r_varint(&packet,&length) && length==(int32_t)(packet.len-packet.pos));
    assert(j47_r_u8(&packet)==1 && j47_r_string(&packet,decoded,sizeof(decoded)));
    assert(packet.pos==packet.len && strlen(decoded)>100 && !strcmp(decoded,expected));
    free(g_j47.tx);
    g_j47.tx=NULL;
    g_j47.tx_len=g_j47.tx_cap=0;
    g_j47.state=state;
    g_j47.compression_threshold=threshold;
    g_mp_world_ready=ready;
    set_screen(SCREEN_CHAT);
    chat_replace("/tell Alice");
    g_mp_connected=connected;
    g_mp_join_backend=backend;
    for (int i=0;i<105;i++) hud_push_chat_line("message");
    assert(g_chat_count==100);
    handle_keydown(VK_PRIOR);
    chat_wheel(1);
    assert(chat_edit.scroll==26);
    hud_push_chat_line("new");
    assert(chat_edit.scroll==27 && chat_edit.unread);
    chat_scroll(100);
    assert(chat_edit.scroll==80);
    chat_scroll(-100);
    assert(!chat_edit.scroll && !chat_edit.unread);
    assert(!chat_link("file:///tmp/test") && !chat_link("https://a.com@evil.com"));
    /* Layout tests run before the font atlas is loaded. */
    int saved_widths[256];
    memcpy(saved_widths,font_widths,sizeof(saved_widths));
    for (int i=0;i<256;i++) font_widths[i]=6;
    hud_push_chat_line("example.org/path");
    chat_click(4,g_gui_h-48-pex_xinput_hud_bottom_offset());
    assert(!strcmp(chat_edit.link,"http://example.org/path") && chat_edit.link_prefix==7);
    handle_keydown(VK_ESCAPE);
    assert(!chat_link("https://example.org/%zz"));
    assert(!chat_link("http://a.io") && !chat_link("example.com:90") && !chat_link("xyz.info"));
    assert(chat_link("http://hi.io/path"));
    handle_keydown(VK_ESCAPE);
    chat_key('A',1,0);
    chat_replace("a§\n雪 🌍سلام");
    assert(!strcmp(g_chat_input,"a雪 🌍سلام"));
    chat_key('A',1,0);
    chat_replace("/tell Alice");
    int old_width=g_gui_w;
    g_gui_w=128;
    hud_add_chat("https://example.org/path/with/a/long/suffix");
    assert(g_chat_lines[1].continues);
    chat_click(4,g_gui_h-48-pex_xinput_hud_bottom_offset());
    assert(!strcmp(chat_edit.link,"https://example.org/path/with/a/long/suffix"));
    g_gui_w=old_width;
    memcpy(font_widths,saved_widths,sizeof(saved_widths));
    handle_keydown(VK_ESCAPE);
    assert(!*chat_edit.link && g_screen==SCREEN_CHAT && !strcmp(g_chat_input,"/tell Alice"));
    handle_keydown(VK_ESCAPE);
    handle_keydown('/');
    handle_text_input_utf8("/help");
    assert(!strcmp(g_chat_input,"/help"));
    handle_keydown(VK_ESCAPE);
    int focus=g_input_focus_mode;
    g_input_focus_mode=PEX_INPUT_FOCUS_GAMEPAD;
    set_screen(SCREEN_CHAT);
    assert(g_screen==SCREEN_VIRTUAL_KEYBOARD);
    handle_text_input_utf8("雪🌍");
    pex_virtual_keyboard_backspace();
    pex_virtual_keyboard_append('!');
    pex_virtual_keyboard_done();
    assert(g_screen==SCREEN_INGAME && !strcmp(chat_history[chat_sent-1],"雪!"));
    g_input_focus_mode=focus;
    chat_clear();
    assert(!chat_sent && !chat_history && !g_chat_count);
    puts("Chat history, selection, completion, scrolling, links and Unicode limits passed");
    set_screen(SCREEN_INGAME);
    puts("Layout-independent movement, inventory, chat and UTF-8 input passed");
}

static void test_gravity_neighbors(void) {
    g_game_mode=1;
    const int dirs[][3]={{-1,0,0},{1,0,0},{0,-1,0},{0,1,0},{0,0,-1},{0,0,1}};
    for (int i=0;i<6;i++) {
        int id=i%2 ? BLOCK_GRAVEL : BLOCK_SAND;
        int x=15,y=110,z=6;
        g_break_x=x+dirs[i][0]; g_break_y=y+dirs[i][1]; g_break_z=z+dirs[i][2];
        /* Raw terrain writes leave naturally generated overhangs undisturbed. */
        flat_set_block_raw(x,y-4,z,BLOCK_STONE);
        flat_set_block_raw(x,y-3,z,BLOCK_WATER);
        flat_set_block_raw(x,y,z,id);
        flat_set_block_raw(g_break_x,g_break_y,g_break_z,BLOCK_STONE);
        break_target_block();
        update_falling_blocks();
        wake_falling_blocks_around(g_break_x,g_break_y,g_break_z);
        update_falling_blocks();
        assert(flat_get_block(x,y,z)==id);
        update_falling_blocks();
        assert(!flat_get_block(x,y,z) && g_falling_blocks[0].active);
        for (int t=0;t<25;t++) update_falling_blocks();
        assert(flat_get_block(x,y-3,z)==id && !g_falling_blocks[0].active);
    }
    flat_set_block_raw(6,110,6,BLOCK_SAND);
    flat_set_block(7,110,7,BLOCK_STONE);
    for (int i=0;i<4;i++) update_falling_blocks();
    assert(flat_get_block(6,110,6)==BLOCK_SAND);
    flat_set_block(7,110,6,BLOCK_STONE);
    update_falling_blocks();
    flat_set_block(6,109,6,BLOCK_STONE);
    for (int i=0;i<4;i++) update_falling_blocks();
    assert(flat_get_block(6,110,6)==BLOCK_SAND);
    flat_set_block_raw(6,107,6,BLOCK_STONE);
    flat_set_block_raw(6,111,6,BLOCK_GRAVEL);
    flat_set_block(6,109,6,0);
    for (int i=0;i<3;i++) update_falling_blocks();
    assert(!flat_get_block(6,110,6) && flat_get_block(6,111,6)==BLOCK_GRAVEL);
    for (int i=0;i<30;i++) update_falling_blocks();
    assert(flat_get_block(6,108,6)==BLOCK_SAND && flat_get_block(6,109,6)==BLOCK_GRAVEL);
    g_game_mode=0;
    puts("Sand and gravel neighbor timing, cross-chunk breaks, water and stacks passed");
}

static void test_piston_updates(void) {
    /* Registry mobility, hardness and tile entity restrictions. */
    const int fragile[]={6,8,9,10,11,18,26,30,31,32,37,38,39,40,50,51,55,59,64,65,
                         69,70,71,72,75,76,77,78,81,83,86,91,92,93,94,103,104,105,106,111,115,122};
    const int fixed[]={7,23,25,34,36,49,52,54,61,62,63,68,84,90,116,117,119,120};
    for (int id=1;id<=124;id++) {
        int expected=PUSH_MOVE;
        for (int i=0;i<ARRAY_COUNT(fragile);i++) if (id==fragile[i]) expected=PUSH_BREAK;
        for (int i=0;i<ARRAY_COUNT(fixed);i++) if (id==fixed[i]) expected=PUSH_STOP;
        assert(piston_reaction(id,0)==expected);
        assert(piston_reaction(id,8)==(piston_base(id)?PUSH_STOP:expected));
    }
    /* Wooden plate, elbow, straight run into the back of a piston. */
    for (int x=4;x<=8;x++) for (int z=6;z<=9;z++)
        flat_set_block_raw(x,139,z,BLOCK_SAND);
    flat_set_block_raw(5,140,9,BLOCK_WOOD_PRESSURE_PLATE);
    flat_set_block_raw(5,140,8,BLOCK_REDSTONE_WIRE);
    for (int x=5;x<8;x++) flat_set_block_raw(x,140,7,BLOCK_REDSTONE_WIRE);
    flat_set_block_raw(8,140,7,BLOCK_PISTON);
    flat_set_meta_raw(8,140,7,5);
    float px=g_player_x, py=g_player_y, pz=g_player_z;
    g_player_x=9.5f; g_player_y=141.62f; g_player_z=7.5f;
    for (int on=1;on>=0;on--) {
        flat_set_meta_raw(5,140,9,on);
        redstone_update_near(5,140,9);
        if (on) assert(g_player_x==9.5f);
        update_circuits();
        if (on) assert(g_player_x==10.0625f);
        update_circuits();
        update_circuits();
        assert(g_player_x==10.625f);
        assert(flat_get_meta(7,140,7)==12*on);
        assert(flat_get_meta(8,140,7)==5+8*on);
        assert(flat_get_block(9,140,7)==(on?BLOCK_PISTON_EXTENSION:0));
    }
    g_player_x=px; g_player_y=py; g_player_z=pz;
    /* Same plate and elbow, this time with a sticky piston and dyed wool.
       Java leaves the wool behind for pulses shorter than three ticks. */
    for (int pulse=1;pulse<=5;pulse++) {
        flat_set_block_raw(8,140,7,BLOCK_STICKY_PISTON);
        flat_set_meta_raw(8,140,7,5);
        flat_set_block_raw(9,140,7,BLOCK_WOOL);
        flat_set_meta_raw(9,140,7,12);
        flat_set_meta_raw(5,140,9,1);
        redstone_update_near(5,140,9);
        for (int t=0;t<pulse;t++) {
            assert(flat_get_meta(8,140,7)==13);
            assert(flat_get_block(9,140,7)==(t<3?BLOCK_PISTON_MOVING:BLOCK_PISTON_EXTENSION));
            assert(flat_get_block(10,140,7)==(t<3?BLOCK_PISTON_MOVING:BLOCK_WOOL));
            if (t==1) {
                static unsigned char blocks[FLAT_CHUNK_BLOCK_COUNT],meta[FLAT_CHUNK_BLOCK_COUNT];
                int k=flat_chunk_buf_index(9,140,7);
                blocks[k]=blocks[k+1]=BLOCK_PISTON_MOVING;
                snapshot_pistons(0,0,blocks,meta);
                assert(blocks[k]==BLOCK_PISTON_EXTENSION && meta[k]==13);
                assert(blocks[k+1]==BLOCK_WOOL && meta[k+1]==12);
                assert(piston_at(10,140,7)->age==1);
            }
            update_circuits();
        }
        flat_set_meta_raw(5,140,9,0);
        redstone_update_near(5,140,9);
        for (int t=0;t<3;t++) {
            assert(flat_get_block(8,140,7)==BLOCK_PISTON_MOVING);
            assert(flat_get_block(9,140,7)==(pulse<3?0:BLOCK_PISTON_MOVING));
            assert(flat_get_block(10,140,7)==(pulse<3?BLOCK_WOOL:0));
            update_circuits();
        }
        assert(!piston_count && flat_get_block(8,140,7)==BLOCK_STICKY_PISTON);
        int target=pulse<3 ? 10 : 9;
        assert(flat_get_block(target,140,7)==BLOCK_WOOL && flat_get_meta(target,140,7)==12);
        flat_set_block_raw(target,140,7,0);
    }
    for (int x=4;x<=8;x++) for (int z=6;z<=9;z++) for (int y=139;y<=140;y++)
        flat_set_block_raw(x,y,z,0);
    for (int d=0;d<6;d++) for (int sticky=0;sticky<=1;sticky++) {
        int dx=piston_dx[d],dy=piston_dy[d],dz=piston_dz[d];
        int a=8+dx,b=140+dy,c=8+dz;
        flat_set_block_raw(8,140,8,sticky?BLOCK_STICKY_PISTON:BLOCK_PISTON);
        flat_set_meta_raw(8,140,8,d);
        flat_set_block_raw(a,b,c,BLOCK_LEVER);
        flat_set_meta_raw(a,b,c,9);
        redstone_update_near(a,b,c);
        for (int tick=0;tick<3;tick++) update_circuits();
        assert(flat_get_meta(8,140,8)==d);
        flat_set_block_raw(a,b,c,BLOCK_WOOL);
        flat_set_meta_raw(a,b,c,12);
        int sx=8-dx, sy=140-dy, sz=8-dz, mount=dy==1?5:dx?3:1;
        torch_support(mount,&sx,&sy,&sz);
        flat_set_block_raw(sx,sy,sz,BLOCK_STONE);
        flat_set_block_raw(8-dx,140-dy,8-dz,BLOCK_REDSTONE_TORCH_ON);
        flat_set_meta_raw(8-dx,140-dy,8-dz,mount);
        redstone_update_near(8,140,8);
        for (int tick=0;tick<3;tick++) update_circuits();
        assert(flat_get_block(a,b,c)==BLOCK_PISTON_EXTENSION);
        assert(flat_get_meta(a,b,c)==d+8*sticky);
        assert(flat_get_meta(a+dx,b+dy,c+dz)==12);
        flat_set_block_raw(8-dx,140-dy,8-dz,0);
        flat_set_block_raw(sx,sy,sz,0);
        redstone_update_near(8,140,8);
        for (int tick=0;tick<3;tick++) update_circuits();
        assert(flat_get_meta(8,140,8)==d);
        assert(flat_get_block(a,b,c)==(sticky?BLOCK_WOOL:0));
        assert(flat_get_meta(a+dx,b+dy,c+dz)==(sticky?0:12));
        flat_set_block_raw(a,b,c,0);
        flat_set_block_raw(a+dx,b+dy,c+dz,0);
        flat_set_block_raw(8,140,8,0);
    }
    flat_set_block_raw(8,140,8,BLOCK_PISTON);
    flat_set_meta_raw(8,140,8,5);
    flat_set_block_raw(7,140,8,BLOCK_LEVER);
    flat_set_meta_raw(7,140,8,9);
    flat_set_block_raw(6,140,8,BLOCK_STONE);
    for (int x=9;x<=21;x++) flat_set_block_raw(x,140,8,BLOCK_STONE);
    for (int end=0;end<4;end++) {
        const int targets[]={BLOCK_STONE,BLOCK_OBSIDIAN,BLOCK_CHEST,0};
        flat_set_block_raw(21,140,8,targets[end]);
        redstone_update_near(8,140,8);
        for (int tick=0;tick<3;tick++) update_circuits();
        assert(flat_get_meta(8,140,8)==(end==3?13:5));
        assert(flat_get_block(21,140,8)==(end==3?BLOCK_STONE:targets[end]));
    }
    flat_set_block(8,140,8,0);
    assert(!flat_get_block(9,140,8));
    for (int x=6;x<=21;x++) flat_set_block_raw(x,140,8,0);
    for (int floor=0;floor<=1;floor++) {
        flat_set_block_raw(8,140,7,BLOCK_PISTON);
        flat_set_meta_raw(8,140,7,5);
        flat_set_block_raw(6+floor,141-floor,7,BLOCK_STONE);
        flat_set_block_raw(7,141,7,BLOCK_LEVER);
        flat_set_meta_raw(7,141,7,floor?5:1);
        for (int on=1;on>=0;on--) {
            toggle_lever_at(7,141,7);
            assert(flat_get_meta(8,140,7)==5+8*(floor?on:!on));
            flat_set_block(8,140,6,on?BLOCK_STONE:0);
            redstone_update_near(8,140,6);
            assert(flat_get_meta(8,140,7)==5+8*on);
            for (int t=0;t<3;t++) update_circuits();
        }
        flat_set_block_raw(8,140,7,0);
        flat_set_block_raw(7,141,7,0);
        flat_set_block_raw(6+floor,141-floor,7,0);
    }
    flat_set_block_raw(8,140,7,BLOCK_PISTON);
    flat_set_meta_raw(8,140,7,5);
    flat_set_block_raw(7,140,7,BLOCK_LEVER);
    flat_set_meta_raw(7,140,7,13);
    flat_set_block_raw(7,139,7,BLOCK_STONE);
    redstone_update_near(7,140,7);
    assert(piston_at(9,140,7));
    flat_set_block(8,140,7,0);
    assert(!piston_count && !flat_get_block(9,140,7));
    flat_set_block_raw(7,140,7,0);
    flat_set_block_raw(7,139,7,0);
    puts("Piston pressure plate, pulses, quasi-connectivity, sticky pull and push limits passed");
}

static void test_two_torch_clock(void) {
    /* Java 1.2.5 trace from two wall torches under wool, with dust over
       their common support. Compare both axes and every tick after burnout. */
    for (int axis=0;axis<2;axis++) for (int restart=-1;restart<=1;restart++) {
        int dx=axis==0, dz=axis==1;
        torch_change_count=0;
        assert(!g_circuit_count);
        flat_set_block_raw(8,130,8,BLOCK_WOOL);
        for (int side=-1;side<=1;side+=2) {
            int x=8+side*dx,z=8+side*dz;
            flat_set_block_raw(x,130,z,BLOCK_REDSTONE_TORCH_ON);
            flat_set_meta_raw(x,130,z,(axis ? 3 : 1)+(side<0));
            flat_set_block_raw(x,131,z,BLOCK_WOOL);
        }
        flat_set_block_raw(8,131,8,BLOCK_REDSTONE_WIRE);
        redstone_update_near(8,131,8);
        for (int t=0;t<130;t++) {
            if (t==100 && restart) {
                int x=8+restart*dx-dz,z=8+restart*dz-dx;
                flat_set_block(x,130,z,BLOCK_STONE);
                redstone_update_near(x,130,z);
            }
            int high=t<58 && t%4<2;
            int left=high && t<30, right=high && (t<2 || t>=32);
            if (restart && t>=102) {
                int first=t<104, second=!first && t%4<2;
                left=restart<0 ? first : second;
                right=restart>0 ? first : second;
            }
            assert(flat_get_meta(8,131,8)==((left || right) ? 15 : 0));
            assert(flat_get_block(8-dx,130,8-dz)==(left ? BLOCK_REDSTONE_TORCH_ON : BLOCK_REDSTONE_TORCH_OFF));
            assert(flat_get_block(8+dx,130,8+dz)==(right ? BLOCK_REDSTONE_TORCH_ON : BLOCK_REDSTONE_TORCH_OFF));
            ++g_ingame_ticks;
            update_circuits();
        }
        if (restart) flat_set_block_raw(8+restart*dx-dz,130,8+restart*dz-dx,0);
        g_circuit_count=0;
        for (int side=-1;side<=1;side++) for (int y=130;y<=132;y++)
            flat_set_block_raw(8+side*dx,y,8+side*dz,0);
    }
    torch_change_count=0;
    puts("Two-torch clock matched Java for 130 ticks on both axes");
}

static void test_rail_switches(void) {
    const int cases[][3]={{7,7,8},{11,6,9},{13,9,8},{14,6,7},{15,6,6}};
    const int dx[]={0,0,-1,1},dz[]={-1,1,0,0};
    for (int i=0;i<ARRAY_COUNT(cases);i++) {
        flat_set_block_raw(8,139,7,BLOCK_STONE);
        flat_set_block_raw(7,141,7,BLOCK_STONE);
        flat_set_block_raw(8,141,7,BLOCK_LEVER);
        flat_set_meta_raw(8,141,7,1);
        for (int d=0;d<4;d++) {
            flat_set_block_raw(8+dx[d],139,7+dz[d],BLOCK_STONE);
            flat_set_block_raw(8+dx[d],140,7+dz[d],(cases[i][0]&(1<<d))?BLOCK_RAILS:0);
        }
        flat_set_block(8,140,7,BLOCK_RAILS);
        assert(flat_get_meta(8,140,7)==cases[i][1]);
        toggle_lever_at(8,141,7);
        assert(flat_get_meta(8,140,7)==cases[i][2]);
        toggle_lever_at(8,141,7);
        assert(flat_get_meta(8,140,7)==cases[i][1]);
        for (int x=7;x<=9;x++) for (int z=6;z<=8;z++)
            for (int y=139;y<=141;y++) flat_set_block_raw(x,y,z,0);
    }
    puts("Rail junction power transitions passed");
}

static void test_power_neighbors(void) {
    /* A stair run spanning the old vertical scan limit and a chunk seam. */
    for (int i=0;i<10;i++) {
        flat_set_block_raw(11+i,139+i,5,BLOCK_STONE);
        flat_set_block_raw(11+i,140+i,5,BLOCK_REDSTONE_WIRE);
    }
    flat_set_block_raw(10,140,5,BLOCK_LEVER);
    flat_set_meta_raw(10,140,5,5);
    flat_set_block_raw(21,149,5,BLOCK_REDSTONE_LAMP_OFF);
    flat_set_block_raw(8,140,8,BLOCK_WOOD_DOOR);
    flat_set_meta_raw(8,140,8,4);
    flat_set_block_raw(8,141,8,BLOCK_WOOD_DOOR);
    flat_set_meta_raw(8,141,8,12);
    toggle_lever_at(10,140,5);
    for (int i=0;i<10;i++) assert(flat_get_meta(11+i,140+i,5)==15-i);
    assert(flat_get_block(21,149,5)==BLOCK_REDSTONE_LAMP_ON);
    assert(flat_get_meta(8,140,8)&4);
    g_game_mode=1;
    ItemStack block=make_stack(BLOCK_STONE,1,0);
    FlatRayHit hit={.hit=1,.bx=15,.by=144,.bz=5,.face=4};
    place_held_block(&block,hit,BLOCK_REDSTONE_WIRE);
    assert(flat_get_block(14,144,5)==BLOCK_STONE);
    assert(flat_get_meta(14,143,5)==12);
    assert(!flat_get_meta(15,144,5) && !flat_get_meta(20,149,5));
    for (int t=0;t<4;t++) update_circuits();
    assert(flat_get_block(21,149,5)==BLOCK_REDSTONE_LAMP_OFF);
    g_break_x=14; g_break_y=144; g_break_z=5;
    break_target_block();
    assert(flat_get_block(21,149,5)==BLOCK_REDSTONE_LAMP_ON);
    toggle_lever_at(10,140,5);
    for (int i=0;i<10;i++) assert(!flat_get_meta(11+i,140+i,5));
    for (int t=0;t<4;t++) update_circuits();
    assert(flat_get_block(21,149,5)==BLOCK_REDSTONE_LAMP_OFF);
    g_game_mode=0;

    flat_set_block_raw(8,160,8,BLOCK_DETECTOR_RAIL);
    flat_set_meta_raw(8,160,8,3);
    flat_set_block_raw(8,159,8,BLOCK_STONE);
    flat_set_block_raw(8,158,8,BLOCK_REDSTONE_LAMP_OFF);
    flat_set_block_raw(9,160,8,BLOCK_TRAPDOOR);
    flat_set_meta_raw(9,160,8,2);
    flat_set_block_raw(7,160,8,BLOCK_FENCE_GATE);
    flat_set_meta_raw(7,160,8,1);
    FlatVehicle *cart=g_vehicles;
    *cart=(FlatVehicle){.active=1,.type=FLAT_VEHICLE_BOAT,.x=8.5f,.y=160.5f,.z=8.5f};
    update_buttons_and_plates();
    assert(flat_get_meta(8,160,8)==3);
    cart->type=FLAT_VEHICLE_MINECART_RIDEABLE;
    update_buttons_and_plates();
    assert(flat_get_meta(8,160,8)==11);
    assert(flat_get_meta(9,160,8)==6 && flat_get_meta(7,160,8)==5);
    assert(flat_get_block(8,158,8)==BLOCK_REDSTONE_LAMP_ON);
    for (int t=0;t<20;t++) update_buttons_and_plates();
    cart->active=0;
    for (int t=0;t<19;t++) update_buttons_and_plates();
    assert(flat_get_meta(8,160,8)==11);
    update_buttons_and_plates();
    assert(flat_get_meta(8,160,8)==3);
    assert(flat_get_meta(9,160,8)==2 && flat_get_meta(7,160,8)==1);
    for (int t=0;t<4;t++) update_circuits();
    assert(flat_get_block(8,158,8)==BLOCK_REDSTONE_LAMP_OFF);
    /* A branch changes a straight wire into a corner, cutting output
       through the stone even though the wire itself stays at 15. */
    flat_set_block_raw(6,165,5,BLOCK_LEVER);
    flat_set_meta_raw(6,165,5,13);
    flat_set_block_raw(7,165,5,BLOCK_REDSTONE_WIRE);
    flat_set_block_raw(8,165,5,BLOCK_STONE);
    flat_set_block_raw(9,165,5,BLOCK_REDSTONE_LAMP_OFF);
    redstone_update_near(6,165,5);
    assert(flat_get_block(9,165,5)==BLOCK_REDSTONE_LAMP_ON);
    flat_set_block_raw(7,165,6,BLOCK_REDSTONE_WIRE);
    redstone_update_near(7,165,6);
    assert(flat_get_meta(7,165,5)==15);
    for (int t=0;t<4;t++) update_circuits();
    assert(flat_get_block(9,165,5)==BLOCK_REDSTONE_LAMP_OFF);
    flat_set_block_raw(7,165,6,0);
    redstone_update_near(7,165,6);
    assert(flat_get_block(9,165,5)==BLOCK_REDSTONE_LAMP_ON);
    /* One directly powered rail plus eight connected links. Test both
       directions on each axis with a rise in the middle. */
    for (int d=0;d<4;d++) {
        int dx=circuit_dx[d], dz=circuit_dz[d], y=170+4*d;
        int x0=15,z0=dz<0 ? 13 : 2;
        int slopes[]={4,2,5,3};
        for (int n=0;n<11;n++) {
            int x=x0+n*dx,z=z0+n*dz,h=y+(n>3);
            flat_set_block_raw(x,h-1,z,BLOCK_STONE);
            flat_set_block_raw(x,h,z,BLOCK_POWERED_RAIL);
            flat_set_meta_raw(x,h,z,n==3 ? slopes[d] : !!dx);
        }
        flat_set_block_raw(x0-dx,y,z0-dz,BLOCK_LEVER);
        flat_set_meta_raw(x0-dx,y,z0-dz,5);
        for (int on=1;on>=0;on--) {
            toggle_lever_at(x0-dx,y,z0-dz);
            for (int n=0;n<11;n++) {
                int meta=flat_get_meta(x0+n*dx,y+(n>3),z0+n*dz);
                assert((meta&7)==(n==3 ? slopes[d] : !!dx));
                assert(!!(meta&8)==(on && n<=8));
            }
        }
    }
    puts("Vertical dust, obstruction updates, isolated doors, detector and powered rails passed");
}

static void test_support_and_monsters(void) {
    int cx=flat_local_chunk_x(0), cz=flat_local_chunk_z(0);
    g_flat_world_chunk_generated[cz][cx]=1;
    g_flat_chunk_world_cx[cz][cx]=g_flat_chunk_world_cz[cz][cx]=0;
    for (int id=0;id<=124;id++)
        assert(vine_supports_attachment(id)==(block_is_normal_cube_125(id) ||
               id==BLOCK_LEAVES || id==BLOCK_TNT || id==BLOCK_ICE ||
               id==BLOCK_GLOWSTONE || id==BLOCK_END_PORTAL_FRAME));
    static unsigned char jungle[32768];
    GenCanvas canvas={.chunks=1,.blocks=jungle};
    canvas_set(&canvas,8,90,9,BLOCK_VINE);
    assert(!canvas_vine_can_place_side(&canvas,8,90,8,2));
    canvas_set(&canvas,8,90,9,BLOCK_LEAVES);
    assert(canvas_vine_can_place_side(&canvas,8,90,8,2));
    /* A hanging face inherits only the matching face above. */
    flat_set_block(8,104,9,BLOCK_LEAVES);
    flat_set_block(7,104,8,BLOCK_LOG);
    for (int y=104;y>=100;y--) {
        flat_set_block_raw(8,y,8,BLOCK_VINE);
        flat_set_meta_raw(8,y,8,3);
    }
    flat_set_block(7,104,8,0);
    for (int y=104;y>=100;y--) assert(flat_get_meta(8,y,8)==1);
    flat_set_block(8,104,9,0);
    for (int y=104;y>=100;y--) assert(!flat_get_block(8,y,8));
    flat_set_block(8,105,8,BLOCK_STONE);
    flat_set_block_raw(8,104,8,BLOCK_VINE);
    flat_set_block(8,104,9,BLOCK_GLASS);
    assert(flat_get_block(8,104,8)==BLOCK_VINE);
    flat_set_block(8,105,8,0);
    assert(!flat_get_block(8,104,8));
#if defined(__linux__)
    unsigned long long rss,peak;
    get_app_memory_mb(&rss,&peak);
    assert(rss>0 && peak>=rss);
    printf("Process memory %llu MB, peak %llu MB\n",rss,peak);
#endif
    int rails[]={BLOCK_RAILS,BLOCK_POWERED_RAIL,BLOCK_DETECTOR_RAIL};
    int dx[]={1,-1,0,0}, dz[]={0,0,-1,1};
    for (int r=0;r<3;r++) for (int i=0;i<4;i++) {
        int x=8+dx[i], z=8+dz[i];
        flat_set_block(8,79,8,BLOCK_STONE);
        flat_set_block(x,80,z,BLOCK_STONE);
        flat_set_block(8,80,8,rails[r]);
        flat_set_block(x,81,z,rails[r]);
        assert(flat_get_meta(8,80,8)==2+i);
        if (r) flat_set_meta_raw(8,80,8,10+i);
        flat_set_block(x,80,z,BLOCK_DIRT);
        assert(flat_get_block(8,80,8)==rails[r]);
        flat_set_block(x,80,z,0);
        assert(!flat_get_block(8,80,8) && !flat_get_block(x,81,z));
    }
    int east=flat_local_chunk_x(16);
    g_flat_world_chunk_generated[cz][east]=1;
    g_flat_chunk_world_cx[cz][east]=1;
    g_flat_chunk_world_cz[cz][east]=0;
    test_gravity_neighbors();
    test_two_torch_clock();
    test_piston_updates();
    test_rail_switches();
    /* Washing away the only powered wire is a falling edge for a gate. */
    flat_set_block_raw(6,140,7,BLOCK_LEVER);
    flat_set_meta_raw(6,140,7,13);
    flat_set_block_raw(7,139,7,BLOCK_STONE);
    flat_set_block_raw(7,140,7,BLOCK_REDSTONE_WIRE);
    flat_set_block_raw(8,140,7,BLOCK_FENCE_GATE);
    redstone_update_near(6,140,7);
    assert(flat_get_meta(8,140,7)&4);
    fluid_spread_to(7,140,7,1,1);
    assert(block_is_water(flat_get_block(7,140,7)) && !(flat_get_meta(8,140,7)&4));
    for (int x=6;x<=8;x++) flat_set_block_raw(x,140,7,0);
    flat_set_block_raw(7,139,7,0);
    test_power_neighbors();
    flat_set_block(15,79,8,BLOCK_STONE);
    flat_set_block(16,80,8,BLOCK_STONE);
    flat_set_block(15,80,8,BLOCK_RAILS);
    flat_set_block(16,81,8,BLOCK_RAILS);
    assert(flat_get_meta(15,80,8)==2);
    flat_set_block(16,80,8,BLOCK_GLASS);
    assert(!flat_get_block(15,80,8) && !flat_get_block(16,81,8));
    flat_set_block(12,79,8,BLOCK_DIRT);
    flat_set_block(13,79,8,BLOCK_WATER);
    flat_set_block(12,80,8,BLOCK_REEDS);
    flat_set_block(12,81,8,BLOCK_REEDS);
    flat_set_block(13,80,8,BLOCK_LILY_PAD);
    flat_set_block(12,79,8,0);
    assert(!flat_get_block(12,80,8) && !flat_get_block(12,81,8));
    flat_set_fluid(13,79,8,BLOCK_WATER,0);
    assert(flat_get_block(13,80,8)==BLOCK_LILY_PAD);
    flat_set_fluid(13,79,8,BLOCK_WATER,1);
    assert(!flat_get_block(13,80,8));
    flat_set_block(8,79,8,BLOCK_SAND);
    for (int y=80;y<83;y++) flat_set_block(8,y,8,BLOCK_CACTUS);
    flat_set_block(9,81,8,BLOCK_GLASS);
    assert(flat_get_block(8,80,8)==BLOCK_CACTUS);
    assert(!flat_get_block(8,81,8) && !flat_get_block(8,82,8));

    PassiveMob *m=g_passive_mobs;
    *m=(PassiveMob){.active=1,.entity_id=1,.type=PASSIVE_MOB_ZOMBIE,
                    .height=1.8f,.width=.6f,.x=2.5f,.y=90,.z=2.5f};
    int even[]={0,3,4,6},odd[]={0,2,3,4};
    for(int d=0;d<4;d++) {
        g_opts.difficulty=d;
        assert(passive_mob_scaled_attack_damage(m,4)==even[d]);
        assert(pex_difficulty_scaled_mob_damage(3)==odd[d]);
        assert(!pex_difficulty_scaled_mob_damage(0));
    }
    g_player_dead=g_game_mode=g_hearts_life=0;
    g_player_health=20;
    g_player_x=8.5f; g_player_z=2.5f; g_player_y=100.62f;
    m->type=PASSIVE_MOB_SKELETON;
    passive_ai_combat_update(m);
    assert(!g_projectiles[0].active);
    g_player_y=99.62f; /* 6 horizontal and 8 vertical, exactly ten blocks */
    ++g_ingame_ticks;
    passive_ai_combat_update(m);
    assert(g_projectiles[0].active && m->species.ranged_cooldown==60);
    assert(g_projectiles[0].x==3.5f && fabsf(g_projectiles[0].y-91.43f)<.001f);
    g_player_y=91.62f;
    flat_set_block(5,91,2,BLOCK_STONE);
    for (int i=0;i<60;i++) { ++g_ingame_ticks; passive_ai_combat_update(m); }
    assert(!g_projectiles[1].active && !m->species.ranged_visible_ticks);
    flat_set_block(5,91,2,0);
    ++g_ingame_ticks;
    passive_ai_combat_update(m);
    assert(g_projectiles[1].active);
    m->type=PASSIVE_MOB_MAGMA_CUBE;
    m->species.slime_size=1;
    g_player_x=2.8f;
    g_player_y=94.62f;
    passive_ai_combat_update(m);
    assert(g_player_health==20);
    g_player_y=91.62f;
    ++g_ingame_ticks;
    passive_ai_combat_update(m);
    assert(g_player_health==17);
    m->type=PASSIVE_MOB_SPIDER;
    m->width=1.4f; m->height=.9f;
    m->attack_time=0;
    g_player_x=4.5f;
    passive_ai_combat_update(m);
    assert(!m->attack_time);
    g_player_x=2.8f;
    g_player_y=92.62f;
    passive_ai_combat_update(m);
    assert(!m->attack_time);
    g_player_y=91.62f;
    m->type=PASSIVE_MOB_CAVE_SPIDER;
    m->width=.7f; m->height=.5f;
    g_player_x=4.25f;
    ++g_ingame_ticks;
    m->attack_time=0;
    g_player_natural_armor_rating=20;
    passive_ai_combat_update(m);
    assert(!player_has_potion(PEX_POTION_POISON));
    m->attack_time=g_hearts_life=0;
    passive_ai_combat_update(m);
    assert(player_has_potion(PEX_POTION_POISON));
    puts("Rail and plant support, difficulty, ranged AI and contact damage passed");
}

static void test_fortresses(void) {
    /* Supplied StructureNetherBridgeStart, seed 42, regions -3..3. */
    static const uint64_t expected[7][7]={
        [2][1]=0xb9cb47789289951cULL,
        [2][2]=0x80c86a78c338a477ULL,
        [2][4]=0x876d3876f86c4722ULL,
        [2][5]=0xc7c95243c1160f46ULL,
        [3][0]=0xd02e747387f7569eULL,
        [3][2]=0x0e7e1aa41125273bULL,
        [3][3]=0x77304c9734ceaa66ULL,
        [3][5]=0x821d84546590f236ULL,
        [3][6]=0xb76dfce48ca45901ULL,
        [6][0]=0xc22484c2ed779508ULL,
        [6][1]=0x72ad412566fd0845ULL,
        [6][3]=0x1431cd9b2f14baffULL,
        [6][4]=0x16ca71b6985906ebULL,
        [6][6]=0x75a24fce0ae9e62cULL,
    };
    Fortress f;
    int count=0;
    for (int a=-3;a<=3;a++) for (int b=-3;b<=3;b++) {
        count+=fort_layout(&f,42,a,b);
        uint64_t hash=0;
        for (int i=0;i<f.n;i++) {
            FortPiece p=f.p[i];
            int bounds[]={p.dir,p.x,p.y,p.z,p.X,p.Y,p.Z};
            for (int j=0;j<7;j++) hash=hash*31+bounds[j];
        }
        assert(hash==expected[a+3][b+3]);
    }
    assert(count==1681);
    /* Compare isolated piece writes in local column order. Stone marks
       untouched cells, with one air layer for support placement. */
    fort_layout(&f,42,0,0);
    uint64_t volume=0;
    for (int i=0;i<f.n;i++) {
        FortPiece p=f.p[i];
        const FortRule *rule=fort_rules+p.kind;
        static unsigned char blocks[2][2][32768],meta[2][2][16384];
        memset(blocks,1,sizeof(blocks));
        memset(meta,0,sizeof(meta));
        p.X-=p.x; p.Z-=p.z; p.x=p.z=0;
        for (int a=0;a<2;a++) for (int b=0;b<2;b++) {
            FortChunk c={blocks[a][b],meta[a][b],a,b};
            for (int x=0;x<16;x++) for (int z=0;z<16;z++) set_block_local(c.blocks,x,p.y-1,z,0);
            fort_draw(&c,&p);
        }
        for (int u=0;u<rule->width;u++) for (int v=0;v<rule->length;v++) {
            int x=p.dir==1?p.X-v:p.dir==3?v:u,z=p.dir==2?p.Z-v:p.dir==0?v:u;
            for (int h=-1;h<=18;h++) {
                int index=chunk_index(x&15,p.y+h,z&15);
                int id=blocks[x/16][z/16][index];
                int dir=(meta[x/16][z/16][index/2]>>((index&1)*4))&15;
                volume=volume*31+(h==-1 && !id ? 1 : id+256*dir);
            }
        }
    }
    assert(volume==0x46431d62f6d60431ULL);
    assert(fort_query(42,123,60,84,NULL) && !fort_query(42,123,120,84,NULL));
    for (int i=0;i<23;i++) {
        PexSpawnEntry e=fortress_spawn_entry(i);
        assert(e.type==(i<10?PASSIVE_MOB_BLAZE:i<20?PASSIVE_MOB_PIG_ZOMBIE:PASSIVE_MOB_MAGMA_CUBE));
        assert(e.min_group==(i<10?2:4) && e.max_group==(i<10?3:4));
    }
    int old=g_java_terrain,features=g_world_map_features;
    static unsigned char a[FLAT_CHUNK_BLOCK_COUNT],b[sizeof(a)],ma[sizeof(a)],mb[sizeof(a)];
    DimensionTerrain terrain={0};
    g_java_terrain=4;
    g_world_map_features=1;
    for (int i=0;i<3;i++) {
        int cx=i==0?9:i==1?7:6,cz=i==0?4:i==1?5:1;
        dimension_terrain_chunk(&terrain,42,PEX_DIM_NETHER,cx,cz,a,ma);
        generate_chunk_with_loot(cx,cz,b,mb,1,42,NULL,PEX_DIM_NETHER,NULL);
        assert(!memcmp(a,b,sizeof(a)) && !memcmp(ma,mb,sizeof(ma)));
        if (i==1) {
            int index=flat_chunk_buf_index(11,60,4);
            assert(a[index]==BLOCK_MOB_SPAWNER && ma[index]==SPAWN_BLAZE);
        } else if (i==2) {
            int index=flat_chunk_buf_index(13,57,2);
            assert(a[index]==BLOCK_NETHER_BRICK_STAIRS && ma[index]==1);
            assert(a[flat_chunk_buf_index(13,56,4)]==BLOCK_SOUL_SAND);
            assert(a[flat_chunk_buf_index(13,57,4)]==BLOCK_NETHER_WART);
            assert(!a[flat_chunk_buf_index(8,57,2)]);
        }
    }
    g_world_map_features=0;
    dimension_terrain_chunk(&terrain,42,PEX_DIM_NETHER,7,5,a,ma);
    assert(a[flat_chunk_buf_index(11,60,4)]==BLOCK_MOB_SPAWNER);
    g_java_terrain=3;
    g_world_map_features=1;
    dimension_terrain_chunk(&terrain,42,PEX_DIM_NETHER,7,5,a,ma);
    assert(a[flat_chunk_buf_index(11,60,4)]!=BLOCK_MOB_SPAWNER);
    dimension_terrain_reset(&terrain);
    g_java_terrain=old;
    g_world_map_features=features;
    puts("Fortress layouts, spawn table, throne and wart farm passed");
}

static void test_dimension_decorators(void) {
    /* Supplied MapGenCavesHell on solid netherrack, then with a lava plane. */
    const uint64_t expected[]={
        0x264ffdbc2cae9f9bULL,0x6a64b417c6c2bc13ULL,0xacfc8ba8efe99b8dULL,0x152ad9311e8afd40ULL,
        0x68d3ee3896511740ULL,0x2159f3e507e55b74ULL,0x861da573935bddc0ULL,0xdb9ba447a30d8752ULL,
        0x52efb0e112021fbfULL,0x1555d0bb3de07013ULL,0x57eda84c67074f8dULL,0xc01bf5d495a8b140ULL,
        0x13c50adc0d6ecb40ULL,0xcc4b10887f030f74ULL,0x310ec2170a7991c0ULL,0xe4b2ba03b3ac9717ULL,
    };
    static unsigned char blocks[32768];
    for (int mode=0;mode<2;mode++) for (int k=0;k<8;k++) {
        memset(blocks,BLK_NETHERRACK,sizeof(blocks));
        if (mode) for (int i=43;i<32768;i+=128) blocks[i]=BLK_STILL_LAVA;
        nether_caves(31*k-92,k*3-12,7-k*2,blocks);
        uint64_t h=0;
        for (int i=0;i<32768;i++) h=h*31+blocks[i];
        assert(h==expected[mode*8+k]);
    }
    int old=g_java_terrain;
    EndProvider ep;
    end_provider_init(&ep,42);
    g_java_terrain=3;
    /* Radius one, centered exactly on a four-chunk corner. */
    for (int order=0;order<2;order++) for (int j=0;j<4;j++) {
        int i=order ? 3-j : j;
        int cx=(i&1)-1, cz=(i>>1)-2;
        end_fill_blocks(&ep,cx,cz,blocks);
        for (int x=-1;x<=1;x++) for (int z=-17;z<=-15;z++) {
            if (wg_floor_div16(x)!=cx || wg_floor_div16(z)!=cz) continue;
            for (int y=63;y<81;y++) assert(get_block_local(blocks,x&15,y,z&15)==BLK_OBSIDIAN);
            assert((get_block_local(blocks,x&15,81,z&15)==BLK_BEDROCK)==(!x && z==-16));
        }
    }
    /* Seed 21 has 21 caps, three outside the old +/-96 search window.
       Seed before the far chunks arrive, then save after destroying one. */
    long long previous_seed=g_world_seed;
    int previous_dim=g_current_dimension;
    g_current_dimension=PEX_DIM_END;
    g_world_seed=21;
    passive_dragon_crystals_seed_125();
    assert(passive_dragon_crystal_count_active_125()==21);
    int distant=0;
    for (int i=0;i<21;i++) {
        PexDragonCrystalRuntime125 *c=&g_dragon_crystals_125[i];
        assert(c->px==c->x+.5f && c->py==c->y && c->pz==c->z+.5f);
        distant+=abs(c->x)>96 || abs(c->z)>96;
    }
    assert(distant==3);
    g_dragon_crystals_125[0].active=0;
    FILE *fight=tmpfile();
    assert(fight);
    passive_dragon_crystal_state_write_binary_125(fight);
    rewind(fight);
    passive_dragon_crystal_state_read_binary_125(fight,41);
    fclose(fight);
    passive_dragon_crystals_seed_125();
    assert(passive_dragon_crystal_count_active_125()==20);
    memset(g_dragon_crystals_125,0,sizeof(g_dragon_crystals_125));
    g_dragon_crystals_seeded_125=0;
    g_world_seed=previous_seed;
    g_current_dimension=previous_dim;
    g_java_terrain=2;
    end_fill_blocks(&ep,0,-1,blocks);
    assert(get_block_local(blocks,0,81,0)!=BLK_BEDROCK);
    end_provider_free(&ep);
    g_java_terrain=old;
    puts("16 Nether cave masks and four-chunk End spike replay passed");
}

static void test_chunk_loading(void) {
    test_fortresses();
    test_dimension_decorators();
    /* Compare the parallel base pass against serial generation, including
       negative coordinates and a second seed. */
    for (int seed = -1; seed <= 0; ++seed) {
        StreamInitialBetaBatchState batch = {0};
        batch.canvas_chunks = batch.cv.chunks = 5;
        batch.cv.minCx = -3;
        batch.cv.minCz = -2;
        size_t bytes = 25 * 32768;
        batch.cv.blocks = calloc(bytes, 1);
        batch.cv.meta = calloc(bytes, 1);
        batch.tp = malloc(sizeof(*batch.tp));
        assert(batch.cv.blocks && batch.cv.meta && batch.tp);
        terrain_provider_init(batch.tp, seed);
        g_stream_initial_batch_done_units = 0;
        stream_generate_base_canvas(&batch);
        assert(batch.gen_index == 25 && g_stream_initial_batch_done_units == 25);
        GenCanvas serial = batch.cv;
        serial.blocks = calloc(bytes, 1);
        serial.meta = calloc(bytes, 1);
        assert(serial.blocks && serial.meta);
        for (int z = -2; z <= 2; ++z) for (int x = -3; x <= 1; ++x)
            generate_canvas_chunk(batch.tp, &serial, x, z);
        assert(!memcmp(serial.blocks, batch.cv.blocks, bytes));
        assert(!memcmp(serial.meta, batch.cv.meta, bytes));
        terrain_provider_free(batch.tp);
        free(batch.tp);
        free(batch.cv.blocks);
        free(batch.cv.meta);
        free(serial.blocks);
        free(serial.meta);
    }
    static unsigned char ids[FLAT_CHUNK_BLOCK_COUNT], meta[FLAT_CHUNK_BLOCK_COUNT];
    static unsigned char ref[FLAT_CHUNK_BLOCK_COUNT], data[FLAT_CHUNK_BLOCK_COUNT];
    DimensionTerrain *cache = calloc(1, sizeof(*cache));
    assert(cache);
    for (int k = 0; k < 12; ++k) {
        int dimension = (k / 4) % 2 ? PEX_DIM_END : PEX_DIM_NETHER;
        int seed = k / 3;
        dimension_terrain_chunk(cache, seed, dimension, k-6, 3-k, ids, meta);
        flat_generate_chunk_base_with_meta(k-6, 3-k, ref, data, 1, seed, NULL, dimension);
        assert(!memcmp(ids, ref, sizeof(ids)) && !memcmp(meta, data, sizeof(meta)));
    }
    dimension_terrain_reset(cache);
    free(cache);
    for (int i = 0; i < FLAT_CHUNK_BLOCK_COUNT; ++i) ids[i] = (unsigned char)(i*13+i/256);
    for (int dim = -1; dim <= 1; ++dim) {
        flat_compute_chunk_light(ids, ref, data, dim);
        for (int x = 0; x < 16; ++x) for (int z = 0; z < 16; ++z) {
            int light = flat_dimension_has_sky(dim) ? 15 : 0;
            for (int y = FLAT_WORLD_Y_MAX; y >= 0; --y) {
                int i = flat_chunk_buf_index(x,y,z);
                light = flat_sky_light_after_block(light, ids[i]);
                assert(ref[i] == light && data[i] == flat_block_light_value_for_id(ids[i]));
            }
        }
    }

    /* Equal distances, opposite sides of the physical ring wrap. A stale
       portal byte at the center must not win over either loaded chunk. */
    for (int sign = -1; sign <= 1; sign += 2) {
        int x = 17*sign, z = -x;
        int cx = flat_local_chunk_x(x), cz = flat_local_chunk_z(z);
        g_flat_world_chunk_generated[cz][cx] = 1;
        g_flat_chunk_world_cx[cz][cx] = floor_div16(x);
        g_flat_chunk_world_cz[cz][cx] = floor_div16(z);
        g_flat_blocks[60][flat_storage_z_index(z)][flat_storage_index(x)] = BLOCK_PORTAL;
    }
    g_flat_blocks[60][0][0] = BLOCK_PORTAL;
    PexPortalPlacement dest;
    assert(dimension_find_nether_portal(.5f, 62, .5f, &dest));
    assert(dest.player_x == -16.5f && dest.player_z == 17.5f);
    assert(!dimension_find_nether_portal(146, 62, .5f, &dest));
    assert(dimension_find_nether_portal(145, 62, .5f, &dest) && dest.player_x == 17.5f);
    puts("Chunk loading, dimension generation, light and portal checks passed");
}

/* Java 1.2.5 default Overworld, chunks -4..4 in Z/X order, then local
   X/Z/Y. Include the extra ring so neighboring decorators can write across
   chunk edges. Legacy terrain digests are from PexCraft 5eeefdd. */
static void test_seed_regions(void) {
    static const struct { int seed; unsigned raw, ores, legacy; } refs[] = {
        {123456, 0x42a8c249u, 0xaa94e810u, 0xf1e2d9c9u},
        {42, 0x5163b49du, 0xe38ad55eu, 0xcb076e5cu}
    };
    GenCanvas cv = {-5,-5,11,calloc(121,32768),calloc(121,32768)};
    unsigned char *region = malloc(81 * 32768);
    assert(cv.blocks && cv.meta && region);
    for (int i = 0; i < 2; ++i) {
        g_world_seed = refs[i].seed;
        for (int mode = 0; mode <= 1; ++mode) {
            g_java_terrain = mode;
            TerrainProvider *tp = beta_stream_provider();
            assert(tp->javaTerrain == mode);
            for (int z=-5; z<=5; ++z) for (int x=-5; x<=5; ++x)
                generate_canvas_chunk(tp,&cv,x,z);
            for (int pass=0; pass<=mode; ++pass) {
                if (pass) {
                    for (int z=-5; z<=4; ++z) for (int x=-5; x<=4; ++x)
                        qm_populate_canvas(tp,&cv,x,z);
                }
                for (int z=-4; z<=4; ++z)
                    memcpy(region+(z+4)*9*32768,cv.blocks+canvas_chunk_slot(&cv,-4,z)*32768,9*32768);
                if (pass) {
                    for (int k=0; k<81*32768; ++k) {
                        int id = region[k];
                        if (id!=14 && id!=15 && id!=16 && id!=21 && id!=56 && id!=73) region[k]=0;
                    }
                }
                unsigned expected = pass ? refs[i].ores : mode ? refs[i].raw : refs[i].legacy;
                assert(crc32_bytes(region,81*32768) == expected);
            }
        }
    }
    /* A water spring crosses a chunk edge, falls and hardens lava below. */
    memset(cv.blocks,BLK_STONE,121*32768);
    memset(cv.meta,0,121*32768);
    canvas_set(&cv,16,25,0,0);
    canvas_set(&cv,16,24,0,0);
    canvas_set(&cv,16,23,0,BLK_STILL_LAVA);
    canvas_place_liquid_spring(&cv,BLK_WATER,15,25,0,1);
    assert(canvas_get(&cv,15,25,0)==BLK_STILL_WATER);
    assert(canvas_get_meta(&cv,16,25,0)==1 && canvas_get_meta(&cv,16,24,0)==9);
    assert(canvas_get(&cv,16,23,0)==BLK_OBSIDIAN);
    free(region);
    free(cv.blocks);
    free(cv.meta);
}

static void test_twin_villages(void) {
    /* Java 1.2.5 seed 1523398331, lower halves of all 18 village doors. */
    const int doors[][3] = {
        {-679,65,192},{-678,66,188},{-674,66,183},{-674,65,210},{-662,66,188},
        {-659,66,198},{-654,66,194},{-654,66,228},{-650,67,193},{-649,66,244},
        {-510,69,201},{-510,73,246},{-506,68,258},{-502,69,230},{-501,69,226},
        {-488,73,261},{-473,70,250},{-469,69,243}
    };
    TerrainProvider *tp=malloc(sizeof(*tp));
    GenCanvas cv={-46,6,21,calloc(441,32768),calloc(441,32768)};
    assert(tp && cv.blocks && cv.meta);
    terrain_provider_init(tp,1523398331);
    for (int z=6; z<=26; ++z) for (int x=-46; x<=-26; ++x)
        generate_canvas_chunk(tp,&cv,x,z);
    int prev=g_world_map_features;
    g_world_map_features=0;
    worldgen_place_batch_structures(tp,&cv);
    assert(canvas_get(&cv,-652,70,212)!=BLK_COBBLESTONE);
    g_world_map_features=1;
    worldgen_place_batch_structures(tp,&cv);
    for (int z=6; z<26; ++z) for (int x=-46; x<-26; ++x)
        qm_populate_canvas(tp,&cv,x,z);
    assert(canvas_get(&cv,-540,61,260)==BLK_STILL_LAVA);
    assert(canvas_get(&cv,-652,70,212)==BLK_COBBLESTONE && canvas_get(&cv,-652,66,212)==BLK_WATER);
    assert(canvas_get(&cv,-508,72,228)==BLK_COBBLESTONE && canvas_get(&cv,-508,68,228)==BLK_WATER);
    for (size_t i=0; i<sizeof(doors)/sizeof(doors[0]); ++i) {
        int x=doors[i][0],y=doors[i][1],z=doors[i][2];
        assert(canvas_get(&cv,x,y,z)==64 && canvas_get(&cv,x,y+1,z)==64);
    }
    g_world_map_features=prev;
    terrain_provider_free(tp);
    free(tp);
    free(cv.blocks);
    free(cv.meta);
}

static void test_mines_and_spawn(void) {
    int terrain=g_java_terrain, features=g_world_map_features;
    long long seed=g_world_seed;
    g_java_terrain=2;
    g_world_map_features=1;
    /* Compare all 27 slots, including overwrites, for 256 random seeds
       per table in metadata order (library, mine, smith, hall, crossing). */
    const unsigned loot_hashes[]={0x7b05eb01u,0x95c6a08du,0x9c88cc01u,0x7e45df01u,0xd3d5bd01u};
    for (int kind=LOOT_LIBRARY;kind<=LOOT_CROSS;kind++) {
        unsigned hash=1;
        for (int i=0;i<256;i++) {
            JavaRandom r;
            jr_set_seed(&r,i);
            WorldgenLootItem slots[27]={0};
            structure_loot(&r,kind,slots);
            for (int j=0;j<27;j++)
                hash=hash*31u+slots[j].id*65536u+slots[j].count*256u+slots[j].damage;
        }
        assert(hash==loot_hashes[kind-LOOT_LIBRARY]);
    }
    /* Ordered six-coordinate bounds and world spawn from the local reference.
       The last two layouts exercise forced starts, independent of eligibility. */
    const struct { int seed,cx,cz,count,x,z; unsigned hash; } cases[]={
        {42,9,5,110,-256,-124,0x44b99902u},
        {123456,-22,31,118,243,41,0x1b697293u},
        {1523398331,14,-8,122,-98,189,0x82c85492u}
    };
    for (int i=0;i<3;i++) {
        int x,z;
        assert(worldgen_select_spawn(cases[i].seed,&x,&z));
        assert(x==cases[i].x && z==cases[i].z);
        MineLayout m=mine_layout(cases[i].seed,cases[i].cx,cases[i].cz);
        assert(m.count==cases[i].count);
        unsigned hash=2166136261u;
        for (int j=0;j<m.count;j++) {
            VillageBox125 b=m.pieces[j].box;
            int values[]={b.minX,b.minY,b.minZ,b.maxX,b.maxY,b.maxZ};
            for (int k=0;k<6;k++) hash=(hash^(unsigned)values[k])*16777619u;
        }
        assert(hash==cases[i].hash);
        free(m.pieces);
    }
    g_world_seed=42;
    TerrainProvider *tp=malloc(sizeof(*tp));
    GenCanvas cv={7,2,5,calloc(25,32768),calloc(25,32768)};
    assert(tp && cv.blocks && cv.meta);
    terrain_provider_init(tp,42);
    for (int z=2;z<=6;z++) for (int x=7;x<=11;x++) generate_canvas_chunk(tp,&cv,x,z);
    g_world_map_features=0;
    worldgen_place_batch_structures(tp,&cv);
    assert(!tp->mineCount);
    g_world_map_features=1;
    worldgen_place_batch_structures(tp,&cv);
    assert(tp->mineCount);
    DungeonQuery q={.x=149,.y=41,.z=54};
    for (int z=2;z<6;z++) for (int x=7;x<11;x++) populate_with_loot(tp,&cv,x,z,&q);
    assert(q.found && canvas_get(&cv,q.x,q.y,q.z)==BLK_CHEST);
    assert(canvas_get_meta(&cv,q.x,q.y,q.z)==LOOT_MINE);
    ChestTile chest={.x=q.x,.y=q.y,.z=q.z};
    assert(generated_chest_fill(&chest,LOOT_MINE));
    int occupied=0;
    for (int i=0;i<27;i++) {
        assert(chest.slots[i].id==q.slots[i].id && chest.slots[i].count==q.slots[i].count);
        occupied+=q.slots[i].id!=0;
    }
    assert(occupied==5);
    terrain_provider_free(tp);
    free(tp);
    free(cv.blocks);
    free(cv.meta);
    g_java_terrain=terrain;
    g_world_map_features=features;
    g_world_seed=seed;
    puts("350 mine piece bounds, three spawn points and batch chest replay passed");
}

static void test_generation_reference(void) {
    test_mines_and_spawn();
    test_seed_regions();
    test_twin_villages();
    test_chunk_loading();
    /* xq.a() with the default biome manager, three centers per world. */
    const int centers[][6]={
        {-88,-696,760,424,-776,552},{-72,-728,856,488,-776,632},
        {-168,-968,824,360,-456,536},{24,-552,840,440,-792,808},
        {-120,-1096,1016,552,-760,584},{-88,-568,712,312,-632,600},
        {-168,-808,1000,552,-712,728},{-72,-904,1048,536,-648,568}
    };
    for (int seed=0;seed<8;seed++) {
        int x[3],z[3];
        worldgen_get_stronghold_coords(seed,x,z);
        for (int j=0;j<3;j++)
            assert(x[j]*16+8==centers[seed][2*j] && z[j]*16+8==centers[seed][2*j+1]);
    }
    /* Digest of the ordered 1.2.5 StructureStart lists, including every
       piece type, direction, depth and all six post-offset coordinates. */
    uint64_t graph=0;
    int pieces=0, directions=0;
    for (int seed=0;seed<32;seed++) {
        StrongPlan *p=sh_plan(seed,seed-7,seed*2-30);
        assert(p && p->portal && p->n<SH_CAP);
        for (int j=0;j<p->n;j++) {
            StrongPiece a=p->parts[j];
            int fields[]={a.kind,a.dir,a.depth,a.x,a.y,a.z,a.X,a.Y,a.Z};
            for (int k=0;k<9;k++) graph=graph*31+fields[k];
            pieces++;
        }
        StrongPiece *a=&p->parts[p->portal];
        directions|=1<<a->dir;
        GenCanvas cv={wg_floor_div16(a->x),wg_floor_div16(a->z),2,calloc(4,32768),calloc(4,32768)};
        assert(cv.blocks && cv.meta);
        struct_place_stronghold(&cv,seed,seed-7,seed*2-30);
        int px=sh_x(a,5,10),pz=sh_z(a,5,10);
        assert(canvas_get(&cv,sh_x(a,5,6),a->y+3,sh_z(a,5,6))==BLK_MOB_SPAWNER);
        for (int j=-1;j<=1;j++) for (int face=0;face<4;face++) {
            int x=px+(face&1 ? face==1?2:-2 : j);
            int z=pz+(face&1 ? j : face==0?-2:2);
            assert(canvas_get(&cv,x,a->y+3,z)==BLK_END_PORTAL_FRAME);
            assert((canvas_get_meta(&cv,x,a->y+3,z)&3)==face);
        }
        free(cv.blocks); free(cv.meta); free(p);
    }
    assert(graph==UINT64_C(0x48fc408f0f5999f1) && pieces==5040 && directions==15);
    const double flight[][3]={
        {3.11256616,82.60909550,4.15008812},{7.23171107,87.66261574,9.64228370},
        {7.19959719,88.00624318,9.59946288},{7.19999517,88.00695248,9.59999356}
    };
    FlatProjectile eye={.y=80};
    eye_set_course(&eye,48,70,64);
    for (int i=0;i<4;i++) {
        for (int j=0;j<20;j++) { ++eye.age; tick_eye(&eye); }
        assert(fabs(eye.x-flight[i][0])<.00003 && fabs(eye.y-flight[i][1])<.00003 &&
               fabs(eye.z-flight[i][2])<.00003);
    }
    for (int x=0;x<2;x++) for (int z=0;z<2;z++) {
        int cx=flat_local_chunk_x(16*x),cz=flat_local_chunk_z(16*z);
        g_flat_world_chunk_generated[cz][cx]=1;
        g_flat_chunk_world_cx[cz][cx]=x;
        g_flat_chunk_world_cz[cz][cx]=z;
    }
    /* Java zc and ahx, full block and metadata volumes over 32 seeds.
       Oak, spruce, birch, jungle, brown, red, then 2x2 jungle. */
    const uint64_t expected[]={
        UINT64_C(0x7b642dd384170090),UINT64_C(0x4cb8aba03a42c897),
        UINT64_C(0x99f0b80f1586fccb),UINT64_C(0xedbe0029696eda4d),
        UINT64_C(0x6884cb4e1503f0a0),UINT64_C(0x3db1c5b7b4b1ea60),UINT64_C(0xacb8c9b3d9785a9e)
    };
    for (int k=0;k<7;k++) {
        uint64_t hash=0;
        for (int seed=0;seed<32;seed++) {
            int mushroom=k==4 || k==5;
            int id=mushroom ? (k==4 ? BLOCK_BROWN_MUSHROOM : BLOCK_RED_MUSHROOM) : BLOCK_SAPLING;
            for (int x=0;x<32;x++) for (int z=0;z<32;z++)
                flat_set_block_raw(x,9,z,mushroom ? BLOCK_MYCELIUM : BLOCK_DIRT);
            int end=k==6 ? 17 : 16;
            for (int x=16;x<=end;x++) for (int z=16;z<=end;z++) {
                flat_set_block_raw(x,10,z,id);
                flat_set_meta_raw(x,10,z,k==6 ? 3 : k<4 ? k : 0);
            }
            JavaRandom r;
            jr_set_seed(&r,seed);
            assert(grow_large_plant(16,10,16,&r));
            for (int x=0;x<32;x++) for (int y=9;y<52;y++) for (int z=0;z<32;z++) {
                int block=flat_get_block(x,y,z);
                hash=hash*31+block+(flat_get_meta(x,y,z)<<8);
                if (block) flat_set_block_raw(x,y,z,0);
            }
        }
        assert(hash==expected[k]);
    }
    puts("24 Java stronghold centers, 5040 room bounds, Eye trajectory and 224 plant layouts passed");
}

static void test_inventory_parity(void) {
    strcpy(g_mc_dir, ".");
    strcpy(g_opts.username, "Profile_A");
    g_game_mode = 0;
    for (g_world_type = 0; g_world_type < 2; ++g_world_type) {
        g_inventory[1] = make_stack(ITEM_DIAMOND, 3, 0);
        inventory_reset();
        for (int i=0; i<36; ++i) assert(stack_empty(&g_inventory[i]));
        assert(stack_empty(&g_equipped_item));
    }
    inventory_reset();
    assert(g_inventory[1].id == ITEM_STONE_PICKAXE && g_inventory[25].id == ITEM_SADDLE);
    assert(!mkdir("debug", 0700));
    assert(write_level_dat("debug","debug",123,0,65,0,0));
    assert(read_world_type_for_dir("debug") == PEX_WORLD_DEBUG);
    g_world_type = 1;
    inventory_reset();
    g_gui_w = 320; g_gui_h = 240;
    set_screen(SCREEN_INVENTORY);
    assert(pex_achievement_unlocked(PEX_ACH_OPEN_INVENTORY));
    pex_achievement_on_item_picked(BLOCK_LOG, 3);
    strcpy(g_opts.username, "Profile_B");
    assert(!pex_achievement_unlocked(PEX_ACH_OPEN_INVENTORY));
    assert(!pex_achievement_unlock(PEX_ACH_MINE_WOOD));
    strcpy(g_opts.username, "Profile_A");
    assert(pex_achievement_unlocked(PEX_ACH_MINE_WOOD) && g_pex_profile_stats.picked[BLOCK_LOG] == 3);
    int x=(g_gui_w-176)/2, y=(g_gui_h-166)/2;
    g_inventory[0]=make_stack(BLOCK_LOG,7,0);
    g_inventory[10]=make_stack(BLOCK_LOG,62,0);
    g_gamepad_vk_state[VK_SHIFT]=1;
    inventory_mouse_click(x+9,y+143,0);
    g_gamepad_vk_state[VK_SHIFT]=0;
    assert(stack_empty(g_inventory) && g_inventory[10].count==64 && g_inventory[9].count==5);
    g_carried_stack=make_stack(BLOCK_STONE,3,0);
    inventory_mouse_click(x+9,y+85,1);
    assert(g_inventory[9].id==BLOCK_STONE && g_carried_stack.id==BLOCK_LOG);
    g_craft_grid[0]=make_stack(BLOCK_LOG,3,0);
    inventory_shift_click(104);
    assert(g_inventory[8].id==BLOCK_PLANKS && g_inventory[8].count==12 && stack_empty(g_craft_grid));
    assert(g_carried_stack.id==BLOCK_LOG && g_carried_stack.count==5);
    for (int i=0;i<36;i++) g_inventory[i]=make_stack(BLOCK_STONE,64,0);
    g_inventory[0]=make_stack(BLOCK_PLANKS,63,0);
    g_craft_grid[0]=make_stack(BLOCK_LOG,1,0);
    inventory_shift_click(104);
    assert(g_inventory[0].count==63 && g_craft_grid[0].count==1);
    memset(g_inventory,0,sizeof(g_inventory));
    g_carried_stack=make_stack(BLOCK_PUMPKIN,3,0);
    inventory_mouse_click(x+9,y+9,0);
    assert(g_armor_inventory[3].count==1 && g_carried_stack.count==2);
    g_screen=SCREEN_WORKBENCH;
    assert(inventory_slot_at(x+9,y+9)==-1 && inventory_slot_at(x+92,y+50)!=101);
    g_screen=SCREEN_CHEST;
    g_open_chest_count=1; g_open_chest_indices[0]=0; g_chest_tiles[0].active=1;
    g_inventory[2]=make_stack(BLOCK_LOG,4,2);
    inventory_shift_click(2);
    assert(chest_get_open_slot_ptr(0)->damage==2 && stack_empty(&g_inventory[2]));
    inventory_shift_click(200);
    assert(g_inventory[8].count==4);
    g_screen=SCREEN_FURNACE;
    g_open_furnace_index=0; g_furnace_tiles[0].active=1;
    g_inventory[1]=make_stack(BLOCK_IRON_ORE,3,0);
    g_inventory[2]=make_stack(ITEM_COAL,2,0);
    inventory_shift_click(1); inventory_shift_click(2);
    assert(furnace_get_slot_ptr(0)->count==3 && furnace_get_slot_ptr(1)->count==2);
    *furnace_get_slot_ptr(2)=make_stack(ITEM_INGOT_IRON,4,0);
    g_carried_stack=make_stack(ITEM_INGOT_IRON,61,0);
    inventory_mouse_click(x+117,y+36,1);
    assert(g_carried_stack.count==61 && furnace_get_slot_ptr(2)->count==4);
    g_pex_profile_stats.achievements[PEX_ACH_BUILD_FURNACE]=1;
    inventory_shift_click(402);
    assert(g_inventory[7].count==4 && pex_achievement_unlocked(PEX_ACH_ACQUIRE_IRON));
    g_screen=SCREEN_CHEST; g_open_chest_rows=2;
    ChestTile *stand=&g_chest_tiles[0];
    stand->x=stand->z=8; stand->y=64;
    assert(chest_open_slot_count()==4 && inventory_slot_at(x+80,y+18)==203);
    assert(!inventory_slot_accepts_stack(200,&g_carried_stack));
    g_inventory[1]=make_stack(ITEM_POTION,1,0);
    inventory_shift_click(1);
    assert(g_inventory[9].id==ITEM_POTION && stack_empty(stand->slots));
    stack_clear(&g_carried_stack);
    inventory_mouse_click(x+9,y+85,0);
    inventory_mouse_click(x+57,y+47,0);
    assert(stack_empty(&g_carried_stack) && stand->slots[0].id==ITEM_POTION);
    g_carried_stack=make_stack(ITEM_NETHER_WART,2,0);
    inventory_mouse_click(x+80,y+18,0);
    brewing_tick(stand);
    assert(stand->brew_ticks==400);
    stand->slots[3].id=ITEM_SUGAR;
    brewing_tick(stand);
    assert(!stand->brew_ticks);
    stand->slots[3].id=ITEM_NETHER_WART;
    for (int i=0;i<=400;i++) brewing_tick(stand);
    assert(stand->slots[0].damage==16 && stand->slots[3].count==1);
    stand->slots[3]=make_stack(ITEM_SUGAR,1,0);
    for (int i=0;i<=400;i++) brewing_tick(stand);
    assert(stand->slots[0].damage==8194 && stack_empty(&stand->slots[3]));
    assert(brew_bottle(stand->slots,ITEM_GUNPOWDER)==16386);
    g_pex_profile_stats.achievements[PEX_ACH_BLAZE_ROD]=1;
    assert(!pex_achievement_unlocked(PEX_ACH_POTION));
    inventory_shift_click(200);
    assert(pex_achievement_unlocked(PEX_ACH_POTION));
    g_pex_stats_prev_position_valid=0;
    for (int i=0;i<=1001;i++) {
        g_player_x=i+.5f;
        pex_stats_track_player_position(0,0,0,0,1,0);
        assert(pex_achievement_unlocked(PEX_ACH_ON_A_RAIL)==(i==1001));
    }
    pex_stats_track_player_position(0,0,0,0,0,0);
    assert(!rail_start_valid);
    g_screen=SCREEN_WORKBENCH;
    g_workbench_grid[8]=make_stack(ITEM_DIAMOND,2,0);
    g_carried_stack=make_stack(BLOCK_STONE,11,0);
    set_screen(SCREEN_INGAME);
    assert(stack_empty(&g_carried_stack) && stack_empty(g_workbench_grid+8));
    assert(g_drops[0].stack.count==11 && g_drops[1].stack.count==2);
    assert(g_drops[0].pickup_delay==40 && g_drops[1].pickup_delay==40);
    static const int ingredients[]={372,353,370,375,376,382,377,378,331,348,289};
    static const uint64_t expected[]={
        0x8b0e2cfc87c04000ULL,0xc3f0c77370c80000ULL,0x2cd6a6cbf4440000ULL,
        0xf22508c269d00000ULL,0x5dc8c5953fd80000ULL,0x893f2969e6540000ULL,
        0xe5a7ac07d8640000ULL,0x5b0ae81aed4c0000ULL,0x63598c130e004000ULL,
        0xcb5b3e64ed004000ULL,0x8433de5b1fc02000ULL};
    for (int i=0;i<11;i++) {
        uint64_t hash=0;
        for (int d=0;d<32768;d++) hash=hash*31+brewing_result(d,ingredients[i]);
        assert(hash==expected[i]);
    }
    puts("Inventory, debug world, profile and achievement checks passed");
}

int main(int argc, char **argv) {
    char dir[] = "/tmp/pex-gameplay-XXXXXX";
    assert(mkdtemp(dir) && !chdir(dir));
    g_opts.sound = 0;
    if (argc == 2 && !strcmp(argv[1], "--inventory")) { test_inventory_parity(); return 0; }
    if (argc == 2 && !strcmp(argv[1], "--generation")) { test_generation_reference(); return 0; }
    if (argc == 2 && !strcmp(argv[1], "--updates")) { test_support_and_monsters(); return 0; }
    if (argc == 2 && !strcmp(argv[1], "--place")) { test_block_placement(); return 0; }
    if (argc == 2 && !strcmp(argv[1], "--swim")) { test_swimming_and_chests(); return 0; }
    if (argc == 2 && !strcmp(argv[1], "--travel")) { test_travel_and_hits(); return 0; }
    if (argc == 2 && !strcmp(argv[1], "--light")) { test_light_removal(); return 0; }
    if (argc == 2 && !strcmp(argv[1], "--beds")) { test_sleep_and_portals(); return 0; }
    test_layout_controls();
    test_snow_generation();
    test_release_recipes();
    g_screen=SCREEN_WORKBENCH;
    for (int k=0;k<2;k++) {
        g_player_x=100+500*k;
        g_current_dimension=k ? PEX_DIM_NETHER : PEX_DIM_OVERWORLD;
        for (int j=0;j<9;j++) g_workbench_grid[j]=make_stack(j==4?ITEM_COMPASS:ITEM_PAPER,1,0);
        assert(current_crafting_output().id==ITEM_MAP && g_next_map_id==k);
        assert(inventory_take_crafting_output() && g_carried_stack.damage==k);
        PexMapData *m=pex_map_find(k,0);
        assert(m && m->dimension==g_current_dimension && m->x_center==100+500*k);
        stack_clear(&g_carried_stack);
    }
    pex_map_update_data(g_map_data);
    assert(!g_map_data[0].tick);
    memset(g_map_data,0,sizeof(g_map_data));
    g_next_map_id=g_current_dimension=0;
    g_player_x=0;
    g_lang_list_loaded = 1;
    assert(pex_lang_table_set("selectWorld.gameMode", "Game Mode:"));
    g_screen = SCREEN_CREATE_WORLD;
    g_pending_game_mode = 1;
    rebuild_screen();
    int found_mode = 0;
    for (int i = 0; i < g_button_count; ++i) {
        if (g_buttons[i].id != 2) continue;
        assert(!strcmp(g_buttons[i].label, "Game Mode: Creative"));
        found_mode = 1;
    }
    assert(found_mode);
    assert(pex_lang_table_set("selectWorld.mapFeatures", "Generate Structures:"));
    assert(pex_lang_table_set("selectWorld.mapType", "World Type:"));
    g_create_more_options = 1;
    for (int enabled = 0; enabled <= 1; ++enabled) {
        g_pending_map_features = g_pending_world_type = enabled;
        rebuild_screen();
        int found = 0;
        for (int i = 0; i < g_button_count; ++i) {
            if (g_buttons[i].id == 4) {
                assert(!strcmp(g_buttons[i].label, enabled ? "Generate Structures: ON" : "Generate Structures: OFF"));
                found |= 1;
            } else if (g_buttons[i].id == 5) {
                assert(!strcmp(g_buttons[i].label, enabled ? "World Type: Default" : "World Type: Superflat"));
                found |= 2;
            }
        }
        assert(found == 3);
    }
    Button world_button={.id=5,.enabled=1};
    on_button(&world_button);
    assert(g_pending_world_type==0);
    on_button(&world_button);
    assert(g_pending_world_type==PEX_WORLD_DEBUG);
    int debug_label=0;
    for (int i=0;i<g_button_count;i++) if (g_buttons[i].id==5)
        debug_label=strstr(g_buttons[i].label,"PexCraft Debug")!=NULL;
    assert(debug_label);
    on_button(&world_button);
    assert(g_pending_world_type==1);
    g_create_more_options = 0;
    int cx = flat_local_chunk_x(0), cz = flat_local_chunk_z(0);
    g_flat_world_chunk_generated[cz][cx] = 1;
    g_flat_chunk_world_cx[cz][cx] = g_flat_chunk_world_cz[cz][cx] = 0;
    assert(flat_chunk_generated_at_block(5, 5));
    test_repair_boundaries();
    test_selection_and_items();

    restart_hand_swing();
    advance_hand_swing();
    assert(g_hand_swing_active && g_hand_swing_ticks == 0);
    for (int i = 0; i < 6; ++i) {
        g_prev_hand_swing = g_hand_swing;
        advance_hand_swing();
        assert(fabsf(interpolated_hand_swing(0.5f) - (i + 0.5f)/6) < 1e-5f);
    }
    assert(!g_hand_swing_active && !g_hand_swing_ticks);

    g_air_swing_consumed = 0;
    start_air_swing_once();
    advance_hand_swing();
    for (int i = 0; i < 4; ++i) advance_hand_swing();
    g_air_swing_consumed = 0;
    start_air_swing_once();
    assert(g_hand_swing_ticks == 4);
    advance_hand_swing();
    advance_hand_swing();
    assert(!g_hand_swing_active);

    /* Holding on a target repeats at half duration plus the wrap tick.
       Do not let a block break or the hit cooldown reset the pose. */
    g_player_x = 8.5f; g_player_y = 94.5f; g_player_z = 8.5f;
    g_player_pitch = g_player_yaw = 0;
    g_game_mode = 0;
    flat_set_block(8,94,10,BLOCK_STONE);
    flat_set_block(8,94,11,BLOCK_STONE);
    g_sdl2_mouse_buttons[1] = 1;
    for (int tick = 0; tick < 12; ++tick) {
        g_prev_hand_swing = g_hand_swing;
        if (tick == 3) g_break_damage = 1.0f;
        update_breaking();
        assert(g_break_swing_holding);
        advance_hand_swing();
        assert(g_hand_swing_ticks == tick % 4);
        if (tick == 3) assert(g_block_hit_delay == 5 && !flat_get_block(8,94,10));
        if (tick == 4) assert(fabsf(interpolated_hand_swing(0.5f) - 0.75f) < 1e-5f);
    }
    g_sdl2_mouse_buttons[1] = 0;
    world_left_mouse_released();
    for (int tick = 0; tick < 3; ++tick) advance_hand_swing();
    assert(!g_hand_swing_active && g_hand_swing == 0);
    g_player_potion_effects[PEX_POTION_HASTE].duration = 10;
    assert(hand_swing_duration() == 5);
    g_player_potion_effects[PEX_POTION_HASTE].duration = 0;
    g_player_potion_effects[PEX_POTION_MINING_FATIGUE].duration = 10;
    assert(hand_swing_duration() == 8);
    g_player_potion_effects[PEX_POTION_MINING_FATIGUE].duration = 0;
    memset(g_drops, 0, sizeof(g_drops));
    g_opts.fov = 110;
    g_prev_fov_modifier_hand = g_fov_modifier_hand = 1.1f;
    assert(player_projection_fov(1) == 70.0 && player_projection_fov(0) > 120);
    assert(block_item_is_3d(BLOCK_END_PORTAL_FRAME));
    for (int face = 0; face < 6; ++face) {
        assert(block_texture_resolve(BLOCK_NOTE_BLOCK, 0, face) == 74);
        assert(block_texture_resolve(BLOCK_JUKEBOX, 0, face) == (face == 1 ? 75 : 74));
    }
    assert(block_item_tile_for_id(BLOCK_NOTE_BLOCK) == 74);
    assert(dig_particle_tile_for_block(BLOCK_NOTE_BLOCK,0) == 74);
    ItemStack torch = make_stack(BLOCK_TORCH, 1, 0);
    assert(!render_item_as_block_id(torch.id) && item_block_tile_for_stack(&torch) == 80);
    assert(!render_item_as_block_id(BLOCK_REDSTONE_TORCH_ON));
    ItemStack birch = make_stack(BLOCK_LEAVES, 1, BLOCK_META_WOOD_BIRCH);
    assert(java125_item_block_tint(&birch) == 0x80A755);

    g_player_x = 6.5f;
    g_player_z = 5.5f;
    g_player_y = 65.3f;
    g_player_motion_y = -4.0f;
    flat_set_block(6, 60, 5, BLOCK_ICE);
    move_player_vertical_local();
    assert(g_player_on_ground && !g_player_motion_y && fabsf(g_player_y - 62.62f) < 0.001f);
    assert(fabsf(player_ground_drag() - 0.8918f) < 0.0001f);
    for (int i = 0; i < 20; ++i) {
        g_player_motion_y = -0.08f;
        move_player_vertical_local();
        assert(g_player_on_ground && fabsf(g_player_y - 62.62f) < 0.001f);
    }
    flat_set_fluid(5, 60, 5, BLOCK_STILL_WATER, 0);
    assert(!liquid_face_exposed(5, 60, 5, 5));
    FlatDirectMeshBuilder mesh;
    flat_direct_begin(&mesh);
    emit_ice_faces(6, 60, 5);
    flat_direct_end();
    int ice_side = 0;
    for (unsigned i = 0; i < mesh.vcount; i += 4) {
        if (mesh.v[i].x != 6 || mesh.v[i+1].x != 6 ||
            mesh.v[i+2].x != 6 || mesh.v[i+3].x != 6) continue;
        int bottom = 0, top = 0;
        for (int j = 0; j < 4; ++j) {
            bottom += mesh.v[i+j].y == 60;
            top += mesh.v[i+j].y == 61;
        }
        assert(bottom == 2 && top == 2);
        ice_side++;
    }
    assert(ice_side == 1);
    flat_direct_free_builder(&mesh);
    assert(flat_face_exposed_for_block(BLOCK_STONE, 5, 60, 5, 5));
    assert(!flat_face_exposed_for_block(BLOCK_ICE, 5, 60, 5, 5));
    flat_set_block(6, 60, 5, BLOCK_GLASS);
    assert(fabsf(player_ground_drag() - 0.546f) < 0.0001f);
    assert(!flat_face_exposed_for_block(BLOCK_GLASS, 5, 60, 5, 5));
    assert(flat_face_exposed_for_block(BLOCK_STONE, 5, 60, 5, 5));

    g_player_x = 4.8f;
    g_player_z = 5.5f;
    flat_set_fluid(5, 60, 5, BLOCK_STILL_WATER, 7);
    g_player_y = 62.22f;
    assert(!flat_player_in_water());
    g_player_y = 62.21f;
    assert(flat_player_in_water());
    g_player_x = 5.5f;
    g_player_y = 60.11f;
    assert(!flat_player_head_in_water());
    g_player_y = 60.09f;
    assert(flat_player_head_in_water());
    g_player_y = 61.62f;
    flat_set_fluid(4, 60, 5, BLOCK_STILL_WATER, 0);
    assert(player_fluid_contact(1, 1) && g_player_motion_x > 0.013f);
    flat_set_fluid(8, 60, 5, BLOCK_STILL_LAVA, 0);
    flat_set_fluid(9, 60, 5, BLOCK_WATER, 2);
    assert(flat_get_block(8, 60, 5) == BLOCK_OBSIDIAN);
    flat_set_fluid(10, 60, 5, BLOCK_LAVA, 3);
    assert(flat_get_block(10, 60, 5) == BLOCK_COBBLESTONE);
    flat_set_fluid(7, 60, 9, BLOCK_STILL_WATER, 0);
    flat_set_fluid(7, 61, 9, BLOCK_LAVA, 0);
    flat_set_fluid(4, 61, 12, BLOCK_WATER, 0);
    g_ingame_ticks = 30;
    update_liquids();
    assert(flat_get_block(7, 60, 9) == BLOCK_STONE);
    assert(block_is_water(flat_get_block(4, 60, 12)) && flat_get_level(4, 60, 12) == 8);

    /* The downward lava flow just replaced the water around the player. */
    int prev_mode=g_game_mode;
    g_player_x=7.5f; g_player_z=9.5f; g_player_y=60.62f;
    assert(flat_player_suffocation_block()==BLOCK_STONE);
    assert(player_wall_texture_block()==BLOCK_STONE);
    g_player_health=20; g_hearts_life=0;
    g_game_mode=1;
    player_tick_suffocation();
    assert(g_player_health==20);
    g_game_mode=0;
    for (int tick=0;tick<=10;tick++) {
        if (g_hearts_life) --g_hearts_life;
        player_tick_suffocation();
        assert(g_player_health==(tick<10?19:18));
    }
    g_player_health=20; g_hearts_life=g_player_hurt_time=0;
    g_game_mode=prev_mode;
    player_capabilities_apply_game_mode();
    g_player_y=61.1f;
    assert(!flat_player_suffocation_block()); /* only the torso intersects */
    g_player_y=60.92f;
    assert(flat_player_suffocation_block()==BLOCK_STONE);
    g_player_y=60.94f;
    assert(!flat_player_suffocation_block());
    g_player_y=60.62f; g_player_z=10.23f;
    assert(flat_player_suffocation_block()==BLOCK_STONE);
    g_player_z=10.25f;
    assert(!flat_player_suffocation_block());
    g_player_z=9.5f;
    g_sleep_ticks=1;
    assert(!flat_player_suffocation_block());
    g_sleep_ticks=0;
    g_java47_precise_position_valid=0;
    g_player_motion_x=g_player_motion_z=0;
    assert(java47_player_push_out_of_blocks());
    assert(g_player_motion_x==.1f);
    java47_player_move_entity(g_player_motion_x,0,g_player_motion_z,0,0);
    assert(fabsf(g_player_x-7.6f)<.0001f);
    g_player_x=8.24f;
    g_player_motion_x=.035f;
    assert(java47_player_push_out_of_blocks() && g_player_motion_x==.035f);
    java47_player_move_entity(g_player_motion_x,0,0,0,0);
    assert(g_player_x>8.27f);
    g_player_x=8.31f;
    assert(!java47_player_push_out_of_blocks());
    g_java47_precise_position_valid=0;
    g_player_motion_x=g_player_motion_z=0;
    g_player_x=5.5f; g_player_y=61.62f; g_player_z=5.5f;
    puts("Lava-formed stone, eye bounds, wall damage and escape passed");

    /* Isolate the budget fixture from pending ticks in the pool above. */
    fluid_reset();
    /* One evaporating cell leaves an odd budget for the falling sources. */
    flat_set_fluid(5, 85, 5, BLOCK_WATER, 7);
    for (int i = 0; i < 48; ++i)
        flat_set_fluid(1 + i % 12, 80, 1 + i / 12, BLOCK_WATER, 0);
    g_ingame_ticks = 34;
    update_liquids();
    assert(flat_get_block(5,85,5)==BLOCK_WATER && !flat_get_block(1,79,1));
    g_ingame_ticks = 35;
    update_liquids();
    assert(flat_get_block(5, 85, 5) == 0);
    assert(block_is_water(flat_get_block(12, 79, 2)));
    for (int i = 0; i < 48; ++i) {
        int x = 1 + i % 12, z = 1 + i / 12;
        if (flat_get_block(x, 80, z) == BLOCK_STILL_WATER)
            assert(block_is_water(flat_get_block(x, 79, z)));
    }

    assert(!flat_get_block(12,79,4));
    g_ingame_ticks=36;
    update_liquids();
    assert(block_is_water(flat_get_block(12,79,4)));

    fluid_reset();
    g_ingame_ticks=37;
    flat_set_fluid(12,180,12,BLOCK_LAVA,0);
    flat_set_fluid(3,180,12,BLOCK_WATER,0);
    g_ingame_ticks=40;
    update_liquids();
    assert(!flat_get_block(3,179,12));
    g_ingame_ticks=42;
    update_liquids();
    assert(block_is_water(flat_get_block(3,179,12)));
    g_ingame_ticks=66;
    update_liquids();
    assert(!flat_get_block(12,179,12));
    g_ingame_ticks=67;
    update_liquids();
    assert(block_is_lava(flat_get_block(12,179,12)));
    assert(item_is_placeable_block_id(BLOCK_MYCELIUM));
    assert(!item_is_placeable_block_id(BLOCK_END_PORTAL));
    assert(!item_is_placeable_block_id(ITEM_APPLE_RED));
    g_screen = SCREEN_INGAME;
    g_player_x = 8.5f; g_player_y = 68.5f; g_player_z = 8.5f;
    g_player_yaw = g_player_pitch = 0;
    flat_set_block(8, 68, 11, BLOCK_STONE);
    g_inventory[g_selected_hotbar_slot] = make_stack(BLOCK_MYCELIUM, 2, 0);
    ingame_right_click();
    assert(flat_get_block(8, 68, 10) == BLOCK_MYCELIUM);
    assert(block_drop_id(BLOCK_MYCELIUM) == BLOCK_DIRT);
    flat_direct_begin(&mesh);
    draw_block_item_model_with_meta(BLOCK_MYCELIUM, 0, 0, 0, 0, 0x300020);
    flat_direct_end();
    assert(mesh.vcount == 24);
    for (unsigned i = 0; i < mesh.vcount; ++i) assert(mesh.v[i].light == 0x300020);
    assert(item_model_light() == flat_fullbright_packed_light());
    flat_direct_free_builder(&mesh);

    /* A mixed section must emit lava only into the depth-writing mesh. */
    flat_set_fluid(4, 99, 4, BLOCK_LAVA, 2);
    flat_set_fluid(9, 99, 9, BLOCK_WATER, 0);
    FlatDirectMeshBuilder blended;
    static unsigned char pixels[256 * 256 * 4];
    tex_terrain.rgba = pixels;
    tex_terrain.w = tex_terrain.h = 256;
    g_flat_direct_capture_only = 1;
    g_flat_direct_capture_out0 = &mesh;
    g_flat_direct_capture_out1 = &blended;
    rebuild_flat_section_mesh(99 / FLAT_RENDER_SECTION, cx, cz);
    assert(g_flat_direct_capture_success && mesh.vcount == 24 && blended.vcount == 24);
    for (unsigned i = 0; i < mesh.vcount; ++i) assert(mesh.v[i].x <= 5);
    for (unsigned i = 0; i < blended.vcount; ++i) assert(blended.v[i].x >= 9);
    flat_direct_free_builder(&mesh);
    flat_direct_free_builder(&blended);
    g_flat_direct_capture_only = 0;
    g_flat_direct_capture_out0 = g_flat_direct_capture_out1 = NULL;
    tex_terrain.rgba = NULL;

    assert(pex_sound_angle(0,1,0) == 0 && pex_sound_angle(-1,0,0) == 90);
    assert(pex_sound_angle(0,1,90) == 270 && pex_sound_angle(-1,0,90) == 0);
    assert(pex_sound_gain(1,16) == 0 && pex_sound_gain(4,32) == 0.5f);
    assert(pex_sound_gain(0.5f,8) == 0.25f && pex_sound_gain(4,0) == 1);
    assert(pex_splash_volume(0,-2,0) == 0.4f && pex_splash_volume(0,-8,0) == 1);
    assert(!strcmp(pex_block_step_sound_125(BLOCK_SAND).break_key, "dig.sand"));
    assert(!strcmp(pex_block_step_sound_125(BLOCK_SAND).place_key, "dig.sand"));
    assert(!strcmp(pex_block_step_sound_125(BLOCK_SNOW_LAYER).step_key, "step.snow"));
    assert(!strcmp(pex_block_step_sound_125(BLOCK_GLASS).break_key, "random.glass"));
    assert(!strcmp(pex_block_step_sound_125(BLOCK_GLASS).place_key, "dig.stone"));
    assert(!strcmp(pex_block_step_sound_125(BLOCK_PLANKS).break_key, "dig.wood"));
    test_dropped_items();
    ItemStack shrub = make_stack(BLOCK_TALL_GRASS, 1, 0);
    assert(!strcmp(item_stack_display_name(&shrub), "Shrub"));
    g_break_x = 7; g_break_y = 84; g_break_z = 7;
    int seeds = 0;
    for (int i = 0; i < 128; ++i) {
        flat_set_block(7,84,7,BLOCK_TALL_GRASS);
        flat_set_meta_raw(7,84,7,1);
        break_target_block();
        if (g_drops[0].active) {
            assert(g_drops[0].stack.id == ITEM_SEEDS && g_drops[0].stack.count == 1);
            ++seeds;
            g_drops[0].active = 0;
        }
    }
    assert(seeds > 0 && seeds < 128);
    g_inventory[0] = make_stack(ITEM_SHEARS, 1, 0);
    for (int variant = 1; variant <= 2; ++variant) {
        flat_set_block(7,84,7,BLOCK_TALL_GRASS);
        flat_set_meta_raw(7,84,7,variant);
        break_target_block();
        assert(g_drops[0].active && g_drops[0].stack.id == BLOCK_TALL_GRASS);
        assert(g_drops[0].stack.damage == variant);
        g_drops[0].active = 0;
    }
    /* Down and up in the same frame, with no simulation tick between them. */
    g_player_x = 8.5f; g_player_y = 94.5f; g_player_z = 8.5f;
    g_player_yaw = g_player_pitch = 0;
    g_player_on_ground = 0;
    stack_clear(&g_inventory[0]);
    flat_set_block(8,93,10,BLOCK_DIRT);
    flat_set_block(8,93,11,BLOCK_DIRT);
    flat_set_block(8,94,10,BLOCK_TALL_GRASS);
    flat_set_meta_raw(8,94,10,1);
    flat_set_block(8,94,11,BLOCK_RED_ROSE);
    for (int z = 10; z <= 11; ++z) {
        g_sdl2_mouse_buttons[1] = 1;
        mouse_down(0,0);
        g_sdl2_mouse_buttons[1] = 0;
        mouse_up(0,0);
        assert(flat_get_block(8,94,z) == 0 && !g_breaking_block && !g_block_hit_delay);
        if (z == 10) assert(flat_get_block(8,94,11) == BLOCK_RED_ROSE);
    }
    g_player_on_ground = 1;
    flat_set_block(8,94,10,BLOCK_SNOW_BLOCK);
    mouse_down(0,0);
    assert(g_breaking_block && g_break_damage == 0);
    mouse_up(0,0);
    assert(flat_get_block(8,94,10) == BLOCK_SNOW_BLOCK);
    g_inventory[0] = make_stack(ITEM_SHOVEL_DIAMOND, 1, 0);
    mouse_down(0,0);
    mouse_up(0,0);
    assert(flat_get_block(8,94,10) == 0);
    flat_set_block(8,94,10,BLOCK_BEDROCK);
    mouse_down(0,0);
    mouse_up(0,0);
    assert(flat_get_block(8,94,10) == BLOCK_BEDROCK);

    assert(furnace_smelting_result(ITEM_BEEF_RAW) == ITEM_BEEF_COOKED);
    assert(furnace_smelting_result(ITEM_CHICKEN_RAW) == ITEM_CHICKEN_COOKED);
    /* Hold to eat, cancel on release or slot change, consume only on completion. */
    g_opts.sf_particles = 0;
    int before_bites = g_next_dig_particle;
    g_player_food_level = 10;
    g_player_food_saturation = 0;
    g_inventory[0] = make_stack(ITEM_BEEF_COOKED, 2, 0);
    g_right_use_button_down = 1;
    g_right_click_delay_timer = 0;
    ingame_right_click();
    assert(g_food_ticks_left == 32 && player_is_using_item_125());
    for (int i = 0; i < 31; ++i) update_food_use_tick();
    assert(g_next_dig_particle == before_bites + 6 * 5);
    assert(g_player_food_level == 10 && g_inventory[0].count == 2);
    ingame_right_release();
    assert(!player_is_using_item_125() && g_inventory[0].count == 2);
    assert(try_eat_held_food(&g_inventory[0]));
    g_selected_hotbar_slot = 1;
    update_food_use_tick();
    assert(!player_is_using_item_125() && g_inventory[0].count == 2);
    g_selected_hotbar_slot = 0;
    assert(try_eat_held_food(&g_inventory[0]));
    for (int i = 0; i < 32; ++i) update_food_use_tick();
    assert(g_player_food_level == 18 && g_inventory[0].count == 1);
    assert(fabsf(g_player_food_saturation - 12.8f) < 0.001f);
    g_player_food_level = 20;
    assert(!try_eat_held_food(&g_inventory[0]));
    g_inventory[0] = make_stack(ITEM_APPLE_GOLD, 1, 0);
    assert(try_eat_held_food(&g_inventory[0]));
    for (int i = 0; i < 32; ++i) update_food_use_tick();
    assert(stack_empty(&g_inventory[0]) && g_player_potion_effects[PEX_POTION_REGENERATION].duration == 100);
    g_player_food_level = 8;
    g_inventory[0] = make_stack(ITEM_BOWL_SOUP, 1, 0);
    assert(try_eat_held_food(&g_inventory[0]));
    for (int i = 0; i < 32; ++i) update_food_use_tick();
    assert(g_inventory[0].id == ITEM_BOWL_EMPTY && g_player_food_level == 16);

    g_mp_connected = 1;
    g_inventory[0] = make_stack(ITEM_CHICKEN_COOKED, 1, 0);
    assert(try_eat_held_food(&g_inventory[0]));
    for (int i = 0; i < 32; ++i) update_food_use_tick();
    assert(g_player_food_level == 16 && g_inventory[0].count == 1);
    g_mp_connected = 0;

    test_use_actions();
    /* The final tick starts closer to the wall than the player radius. */
    flat_set_block(10,85,8,BLOCK_STONE);
    g_player_dead = 0;
    g_player_health = 20;
    g_projectiles[0] = (FlatProjectile){.active=1,.type=FLAT_PROJECTILE_PEARL,
        .x=9.95f,.y=85.2f,.z=8.5f,.mx=1.2f};
    update_projectiles();
    assert(!g_projectiles[0].active && g_player_x>9.6f && g_player_x<=9.7f);
    assert(!flat_player_aabb_collides(g_player_x,g_player_y,g_player_z));
    g_projectiles[0] = (FlatProjectile){.active=1,.type=FLAT_PROJECTILE_PEARL,
        .x=10.5f,.y=86.4f,.z=8.5f,.my=-0.8f};
    update_projectiles();
    assert(!g_projectiles[0].active && fabsf(g_player_y-88.02f)<0.001f);
    g_projectiles[0] = (FlatProjectile){.active=1,.type=FLAT_PROJECTILE_PEARL,
        .x=10.5f,.y=84.95f,.z=8.5f,.my=0.8f};
    update_projectiles();
    assert(!g_projectiles[0].active && fabsf(g_player_y-84.82f)<0.05f);
    assert(!flat_player_aabb_collides(g_player_x,g_player_y,g_player_z));
    /* A one-block tunnel cannot fit a standing player. The pearl must
       still move the thrower instead of disappearing at the end wall. */
    flat_set_block(9,86,8,BLOCK_STONE);
    flat_set_block(10,86,8,BLOCK_STONE);
    g_projectiles[0] = (FlatProjectile){.active=1,.type=FLAT_PROJECTILE_PEARL,
        .x=9.6f,.y=85.25f,.z=8.5f,.mx=0.8f};
    g_player_fall_distance = 12.f;
    update_projectiles();
    assert(!g_projectiles[0].active && fabsf(g_player_x-9.6f)<0.001f);
    assert(fabsf(g_player_y-86.87f)<0.001f && g_player_fall_distance==0.f);
    flat_set_block(9,86,8,0);
    flat_set_block(10,86,8,0);
    flat_set_block(10,85,8,0);
    assert(g_current_dimension == PEX_DIM_OVERWORLD);
    g_passive_mobs[0] = (PassiveMob){.active=1,.type=PASSIVE_MOB_ENDER_DRAGON};
    update_passive_mobs();
    assert(!passive_dragon_exists_125() && !g_passive_dragon_killed_125);
    /* Empty air, an opaque roof and a transparent neighbor in the test chunk. */
    for (int id = 0; id <= 124; ++id)
        assert(flat_id_is_light_source(id) == (flat_block_light_value_for_id(id) > 0));
    assert(flat_light_opacity_for_id(BLOCK_BED) == 0);
    assert(flat_light_opacity_for_id(BLOCK_BREWING_STAND) == 0);
    assert(flat_uses_neighbor_brightness(BLOCK_NETHER_BRICK_STAIRS));
    assert(!flat_uses_neighbor_brightness(BLOCK_WALL_SIGN));
    /* A cave open only toward an unloaded chunk must not import the mesh
       fallback of sky 15. A real opening above it must still light the tunnel. */
    assert(!flat_chunk_generated_at_block(8, 16));
    for (int z = 12; z <= 15; ++z)
        for (int x = 7; x <= 9; ++x)
            for (int y = 109; y <= 111; ++y)
                if (x != 8 || y != 110 || z == 12) flat_set_block(x, y, z, BLOCK_STONE);
    flat_recalculate_lighting_region(0, 0, 15, 15);
    assert(flat_get_sky_light(8, 110, 15) == 0);
    assert(flat_get_sky_light(8, 110, 13) == 0);
    flat_set_block(8, 111, 15, 0);
    flat_recalculate_lighting_region(0, 0, 15, 15);
    assert(flat_get_sky_light(8, 110, 15) == 15);
    assert(flat_get_sky_light(8, 110, 13) == 13);
    for (int z = 12; z <= 15; ++z)
        for (int x = 7; x <= 9; ++x)
            for (int y = 109; y <= 111; ++y) flat_set_block(x, y, z, 0);

    flat_set_block(8, 110, 8, BLOCK_TORCH);
    flat_set_block(9, 110, 8, BLOCK_GLASS);
    flat_set_block(8, 111, 8, BLOCK_STONE);
    flat_relight_region(0, 0, 15, 15, 16, 1);
    assert(flat_get_block_light(8, 110, 8) == 14);
    assert(flat_get_block_light(9, 110, 8) == 13);
    assert(flat_get_block_light(10, 110, 8) == 12);
    assert(flat_get_block_light(8, 111, 8) == 0);
    assert(flat_get_sky_light(8, 111, 8) == 0);
    assert(flat_get_sky_light(8, 110, 8) == 14);
    assert(flat_estimate_neighbor_sky_light(8, 110, 8) == 14);
    flat_set_block(8, 110, 8, 0);
    flat_relight_region(0, 0, 15, 15, 16, 1);
    assert(flat_get_block_light(9, 110, 8) == 0);
    flat_set_block(8, 110, 8, BLOCK_TORCH);
    flat_seed_edit_visual_block_light(8, 110, 8, 0, 14);
    assert(flat_get_block_light(9, 110, 8) == 13);
    assert(flat_get_block_light(8, 111, 8) == 0);
    assert(flat_get_block_light(8, 112, 8) == 0);

    /* Snow cannot inherit the last face's torchlight, even at a section edge. */
    flat_set_block(0, 112, 5, BLOCK_SNOW_LAYER);
    flat_set_preview_light_kind(FLAT_JAVA_LIGHT_KIND_BLOCK, 1, 112, 5, 14, 0);
    world_light_set_pos(8, 112, 8);
    flat_direct_begin(&mesh);
    emit_snow_layer_block(0, 112, 5);
    flat_direct_end();
    assert(mesh.vcount >= 4);
    assert(((mesh.v[0].light >> 4) & 15) == 14);
    flat_direct_free_builder(&mesh);
    flat_set_preview_light_kind(FLAT_JAVA_LIGHT_KIND_BLOCK, 1, 112, 5, 0, 0);
    world_light_set_pos(8, 110, 8);
    flat_direct_begin(&mesh);
    emit_snow_layer_block(0, 112, 5);
    flat_direct_end();
    assert(((mesh.v[0].light >> 4) & 15) == 0);
    flat_direct_free_builder(&mesh);

    /* Aim through the empty part of the torch cell, then directly at the stem. */
    g_player_yaw = g_player_pitch = 0;
    g_player_x = 5.2f; g_player_y = 120.4f; g_player_z = 4.5f;
    flat_set_block(5, 120, 6, BLOCK_TORCH);
    flat_set_meta_raw(5, 120, 6, 5);
    flat_set_block(5, 120, 7, BLOCK_STONE);
    FlatRayHit pick = flat_raycast();
    assert(pick.hit && pick.bz == 7 && pick.face == 2);
    g_player_x = 5.5f;
    pick = flat_raycast();
    assert(pick.hit && pick.bz == 6 && pick.face == 2 && fabsf(pick.hz - 6.4f) < 0.001f);
    g_player_y = 120.8f;
    assert(flat_raycast().bz == 7);
    flat_set_meta_raw(5, 120, 6, 1);
    g_player_y = 120.4f;
    assert(flat_raycast().bz == 7);
    g_player_x = 5.2f;
    assert(flat_raycast().bz == 6);

    test_local_targeting();
    test_entity_boxes();
    test_breeding_and_spawn_lists();
    test_revenge_and_ocelots();
    test_entity_movement();
    test_boat_riding();
    test_end_rails_commands();

    g_game_mode = g_mp_connected = g_player_dead = g_hearts_life = 0;
    g_player_health = 20;
    g_player_x = 5; g_player_z = 5; g_player_yaw = 0;
    g_player_motion_x = 0.2f; g_player_motion_y = -0.2f; g_player_motion_z = 0.4f;
    PexDamageSource hit = pex_damage_source_simple(PEX_DAMAGE_MOB);
    hit.true_kind = PEX_DAMAGE_ENTITY_MOB;
    hit.true_x = 6; hit.true_z = 5;
    assert(player_attack_entity_from(hit, 2));
    assert(fabsf(g_player_motion_x+0.3f)<1e-5f && fabsf(g_player_motion_y-0.3f)<1e-5f);
    assert(fabsf(g_player_motion_z-0.2f)<1e-5f);
    assert(!player_attack_entity_from(hit, 2));
    assert(player_attack_entity_from(hit, 3));
    assert(fabsf(g_player_motion_x+0.3f)<1e-5f);
    PassiveMob target = {.active=1,.type=PASSIVE_MOB_COW,.health=10,.x=5,.z=7,.mz=-0.2f,.my=0.1f};
    assert(pex_mob_attack_entity_from(&target,pex_damage_source_player(),1));
    assert(fabsf(target.mz-0.3f)<1e-5f && fabsf(target.my-0.4f)<1e-5f);
    player_set_sprinting_125(1);
    player_melee_bonus_impulse(&target,1);
    assert(!g_player_sprinting && fabsf(target.mz-1.3f)<1e-5f && fabsf(target.my-0.5f)<1e-5f);
    assert(fabsf(g_player_motion_z-0.12f)<1e-5f);
    g_selected_hotbar_slot = 0;
    g_inventory[0] = make_stack(ITEM_BOW,1,0);
    item_stack_set_enchant_125(g_inventory,PEX_ENCHANT_PUNCH,2);
    memset(g_projectiles,0,sizeof(g_projectiles));
    assert(pex_spawn_projectile_with_speed(FLAT_PROJECTILE_ARROW,0,3,2,1));
    assert(g_projectiles[0].arrow_knockback==2);
    test_bow_enchantments();
    test_harvest_and_melee();
    test_enchanting_and_maps();
    test_survival_modifiers();
    const char *assets = getenv("PEX_TEST_ASSETS");
    if (assets) {
        snprintf(g_mc_dir, sizeof(g_mc_dir), "%s", assets);
        SDL_setenv("SDL_AUDIODRIVER", "dummy", 1);
        const char *keys[] = {"dig.wood","dig.stone","dig.sand","dig.gravel","dig.grass",
                              "dig.snow","dig.cloth","random.glass","liquid.splash","liquid.swim","random.fizz",
                              "damage.hurtflesh","random.hurt","random.eat","random.burp","random.chestopen","random.chestclosed"};
        for (size_t i = 0; i < ARRAY_COUNT(keys); ++i) {
            const char *path = pex_sound_find_file(keys[i]);
            if (!path || !pex_sound_backend_play_file(path, 0.5f, 0.8f)) {
                fprintf(stderr, "Audio check failed for %s\n", keys[i]);
                return 1;
            }
        }
        assert(strstr(pex_sound_find_file("dig.glass"), "/random/glass"));
        assert(strstr(pex_sound_find_file("game.player.hurt"), "/damage/hit"));
        assert(strstr(pex_sound_find_file("game.neutral.swim"), "/liquid/swim"));
        assert(strstr(pex_sound_find_file("game.hostile.hurt.fall.big"), "/damage/fallbig"));
        assert(strstr(pex_sound_find_file("gui.button.press"), "/random/click"));
        sound_backend_stop_all_audio();
        g_opts.sound = 1;
        pex_sound_play("random.click", 1, 1);
        assert(pMix_Volume(0, -1) == 32);
        sound_backend_stop_all_audio();
        pex_sound_play_at("note.harp", g_player_x-24, g_player_y, g_player_z, 3, 0.5f);
        assert(g_voices[0].spatial && pMix_Volume(0, -1) == 64);
        Mix_Chunk *held = g_voices[0].chunk;
        Uint8 *original = held->abuf;
        const char *click = pex_sound_find_file("random.click");
        Mix_Chunk *base = pex_sound_load_chunk_cached(click);
        for (int i = 0; i < 160; ++i)
            assert(pex_sound_get_pitched_chunk(click, base, 0.5f + i * 0.005f));
        assert(pMix_Playing(0) && held->abuf == original);
        g_player_x -= 12;
        pex_sound_tick_record_stream();
        assert(pMix_Volume(0, -1) == 96);
        sound_backend_stop_all_audio();
        J47Writer packet;
        J47Reader input;
        j47_writer_init(&packet, 64);
        j47_w_string(&packet, "minecraft:note.harp");
        j47_w_be32(&packet, -12);
        j47_w_be32(&packet, 640);
        j47_w_be32(&packet, 4);
        j47_w_float(&packet, 1);
        j47_w_u8(&packet, 63);
        g_player_x = g_player_z = 0;
        g_player_y = 80;
        j47_reader_init(&input, packet.data, packet.len-1);
        j47_handle_play_packet(0x29, &input);
        assert(input.failed && !pMix_Playing(0));
        j47_reader_init(&input, packet.data, packet.len);
        j47_handle_play_packet(0x29, &input);
        assert(!input.failed && pMix_Playing(0) && g_voices[0].x == -1.5f && g_voices[0].z == 0.5f);
        sound_backend_stop_all_audio();
        packet.len = 0;
        j47_write_block_pos(&packet, 1, 80, -2);
        j47_w_u8(&packet, 4);
        j47_w_u8(&packet, 12);
        j47_w_varint(&packet, BLOCK_NOTE_BLOCK);
        j47_reader_init(&input, packet.data, packet.len);
        j47_handle_play_packet(0x24, &input);
        assert(!input.failed && pMix_Playing(0) && g_voices[0].volume == 3);
        sound_backend_stop_all_audio();
        j47_writer_free(&packet);
        test_music_routing();
        for (int i = 0; i < g_pex_sound_count; ++i) {
            if (!pex_sound_load_chunk_cached(g_pex_sounds[i].path)) {
                fprintf(stderr, "Decode failed for %s\n", g_pex_sounds[i].path);
                return 1;
            }
        }
        printf("Decoded %d effects and checked SDL playback, pitch cache and positioning\n", g_pex_sound_count);
        pex_sound_shutdown();
    }
    /* A camera below a sealed floor must see even disconnected chunks. */
    memset(g_flat_world_chunk_generated,0,sizeof(g_flat_world_chunk_generated));
    int mid = FLAT_RENDER_CHUNKS/2;
    int x0 = g_flat_world_origin_x + mid*16, z0 = g_flat_world_origin_z + mid*16;
    g_player_render_frame = (PexPlayerRenderState){.x=x0,.prev_x=x0,.z=z0,.prev_z=z0,.y=-10,.prev_y=-10};
    for (int c=mid-1; c<=mid+1; c+=2) {
        int wx=floor_div16(g_flat_world_origin_x)+c, wz=floor_div16(z0);
        g_flat_chunk_world_cx[mid][c]=wx;
        g_flat_chunk_world_cz[mid][c]=wz;
        g_flat_world_chunk_generated[mid][c]=g_flat_chunk_light_ready[mid][c]=1;
        g_flat_section_valid[0][mid][c]=0;
        flat_set_block_raw(wx*16,0,z0,BLOCK_BEDROCK);
        assert(flat_face_exposed_for_block(BLOCK_BEDROCK,wx*16,0,z0,0));
        assert(!flat_face_exposed_for_block(BLOCK_STONE,wx*16,1,z0,0));
        flat_store_section_visibility(c,mid,0,g_flat_section_mesh_version[0][mid][c],wx,wz,0);
    }
    FlatRenderSectionRef floor_refs[3];
    assert(build_flat_visible_sections(&(FlatFrustum){0},floor_refs,3)==2);
    assert(floor_refs[0].cx!=floor_refs[1].cx && !floor_refs[0].sy && !floor_refs[1].sy);
    puts("Gameplay checks passed");
    return 0;
}
