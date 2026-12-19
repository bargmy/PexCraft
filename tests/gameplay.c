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

int main(void) {
    char dir[] = "/tmp/pex-gameplay-XXXXXX";
    assert(mkdtemp(dir) && !chdir(dir));
    g_opts.sound = 0;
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
    g_create_more_options = 0;
    int cx = flat_local_chunk_x(0), cz = flat_local_chunk_z(0);
    g_flat_world_chunk_generated[cz][cx] = 1;
    g_flat_chunk_world_cx[cz][cx] = g_flat_chunk_world_cz[cz][cx] = 0;
    assert(flat_chunk_generated_at_block(5, 5));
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
    assert(dig_particle_tile_for_block(BLOCK_NOTE_BLOCK) == 74);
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
    int rim = 0;
    for (unsigned i = 0; i < mesh.vcount; i += 4) {
        if (mesh.v[i].x != 6 || mesh.v[i+1].x != 6 ||
            mesh.v[i+2].x != 6 || mesh.v[i+3].x != 6) continue;
        for (int j = 0; j < 4; ++j) assert(mesh.v[i+j].y > 60.5f);
        rim++;
    }
    assert(rim == 1);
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
    g_player_y = 61.82f;
    assert(!flat_player_in_water());
    g_player_y = 61.67f;
    assert(flat_player_in_water());
    g_player_x = 5.5f;
    g_player_y = 60.2f;
    assert(!flat_player_head_in_water());
    g_player_y = 60.05f;
    assert(flat_player_head_in_water());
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

    /* One evaporating cell leaves an odd budget for the falling sources. */
    flat_set_fluid(5, 85, 5, BLOCK_WATER, 7);
    for (int i = 0; i < 48; ++i)
        flat_set_fluid(1 + i % 12, 80, 1 + i / 12, BLOCK_WATER, 0);
    g_ingame_ticks = 35;
    update_liquids();
    assert(flat_get_block(5, 85, 5) == 0);
    assert(block_is_water(flat_get_block(12, 79, 2)));
    for (int i = 0; i < 48; ++i) {
        int x = 1 + i % 12, z = 1 + i / 12;
        if (flat_get_block(x, 80, z) == BLOCK_STILL_WATER)
            assert(block_is_water(flat_get_block(x, 79, z)));
    }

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

    /* Empty air, an opaque roof and a transparent neighbor in the test chunk. */
    for (int id = 0; id <= 124; ++id)
        assert(flat_id_is_light_source(id) == (flat_block_light_value_for_id(id) > 0));
    assert(flat_light_opacity_for_id(BLOCK_BED) == 0);
    assert(flat_light_opacity_for_id(BLOCK_BREWING_STAND) == 0);
    assert(flat_uses_neighbor_brightness(BLOCK_NETHER_BRICK_STAIRS));
    assert(!flat_uses_neighbor_brightness(BLOCK_WALL_SIGN));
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

    const char *assets = getenv("PEX_TEST_ASSETS");
    if (assets) {
        snprintf(g_mc_dir, sizeof(g_mc_dir), "%s", assets);
        SDL_setenv("SDL_AUDIODRIVER", "dummy", 1);
        const char *keys[] = {"dig.wood","dig.stone","dig.sand","dig.gravel","dig.grass",
                              "dig.snow","dig.cloth","random.glass","liquid.splash","liquid.swim","random.fizz",
                              "damage.hurtflesh","random.hurt","random.eat","random.burp"};
        for (size_t i = 0; i < ARRAY_COUNT(keys); ++i) {
            const char *path = pex_sound_find_file(keys[i]);
            if (!path || !pex_sound_backend_play_file(path, 0.5f, 0.8f)) {
                fprintf(stderr, "Audio check failed for %s\n", keys[i]);
                return 1;
            }
        }
        puts("Sound playback checks passed on SDL dummy output");
    }
    puts("Gameplay checks passed");
    return 0;
}
