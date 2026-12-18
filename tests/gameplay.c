#define main pexcraft_main
#include "../main_sdl2.c"
#undef main
#include <assert.h>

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
    int cx = flat_local_chunk_x(0), cz = flat_local_chunk_z(0);
    g_flat_world_chunk_generated[cz][cx] = 1;
    g_flat_chunk_world_cx[cz][cx] = g_flat_chunk_world_cz[cz][cx] = 0;
    assert(flat_chunk_generated_at_block(5, 5));

    restart_hand_swing();
    for (int i = 0; i < 6; ++i) {
        g_prev_hand_swing = g_hand_swing;
        advance_hand_swing();
        assert(fabsf(interpolated_hand_swing(0.5f) - (i + 0.5f)/6) < 1e-5f);
    }
    assert(!g_hand_swing_active && !g_hand_swing_ticks);

    flat_set_block(6, 60, 5, BLOCK_ICE);
    assert(flat_face_exposed_for_block(BLOCK_STONE, 5, 60, 5, 5));
    assert(!flat_face_exposed_for_block(BLOCK_ICE, 5, 60, 5, 5));
    flat_set_block(6, 60, 5, BLOCK_GLASS);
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

    assert(!strcmp(pex_block_step_sound_125(BLOCK_GLASS).break_key, "random.glass"));
    assert(!strcmp(pex_block_step_sound_125(BLOCK_GLASS).place_key, "dig.stone"));
    assert(!strcmp(pex_block_step_sound_125(BLOCK_PLANKS).break_key, "dig.wood"));
    const char *assets = getenv("PEX_TEST_ASSETS");
    if (assets) {
        snprintf(g_mc_dir, sizeof(g_mc_dir), "%s", assets);
        SDL_setenv("SDL_AUDIODRIVER", "dummy", 1);
        const char *keys[] = {"dig.wood","dig.stone","dig.sand","dig.gravel","dig.grass",
                              "dig.snow","dig.cloth","random.glass","liquid.splash","liquid.swim","random.fizz"};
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
