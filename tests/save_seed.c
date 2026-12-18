/* Linux regression checks. Run in an empty temporary directory. */
#define main pexcraft_main
#include "../main_sdl2.c"
#undef main
#include <assert.h>

static void check_seed(const char *text, int64_t expected) {
    snprintf(g_pending_seed_text, sizeof(g_pending_seed_text), "%s", text);
    create_world_parse_seed();
    assert(g_pending_seed_set && g_pending_world_seed == expected);
}

int main(void) {
    char dir[] = "/tmp/pexcraft-test-XXXXXX";
    assert(mkdtemp(dir) && chdir(dir) == 0);
    printf("Test directory %s\n", dir);
    check_seed("42", 42);
    check_seed("-9223372036854775808", INT64_MIN);
    check_seed("9223372036854775807", INT64_MAX);
    check_seed("9223372036854775808", -1773151197);
    check_seed("-9223372036854775809", 1304595159);
    check_seed(" 42 ", 1004866);
    check_seed("PexCraft", 635331293);
    check_seed("سلام", 48870191);
    check_seed("🌱", 1773173);
    pex_utf8_backspace(g_pending_seed_text);
    assert(!g_pending_seed_text[0]);

    /* Reference sequences from java.util.Random, including rejection sampling. */
    JavaRandom r;
    jr_set_seed(&r, 42);
    assert(jr_next_long(&r) == -INT64_C(5025562857975149833));
    assert(jr_next_int_bound(&r, 1073741825) == 102948884);
    assert(jr_next_double(&r) == 0x1.3c20f3f12bbb4p-2);
    assert(jr_next_int_bound(&r, 16) == 4);
    assert(jr_next_int(&r) == -1255373459);
    jr_set_seed(&r, -1);
    assert(jr_next_long(&r) == INT64_C(4961115982468162243));
    assert(jr_next_int_bound(&r, 1073741825) == 26349579);
    assert(jr_next_double(&r) == 0x1.1897ff54bf2f3p-1);

    strcpy(g_save_dir, ".");
    strcpy(g_loaded_world_dir, "world");
    assert(mkdir("world", 0700) == 0);
    g_player_potion_effects[1].duration = 1234;
    g_map_data[0].active = 1;
    g_map_data[0].id = 12;
    g_map_data[0].colors[37] = 62;
    g_next_map_id = 13;
    g_player_health = 17;
    g_drops[0].active = 1;
    g_drops[0].health = 2;
    g_drops[0].stack.id = 1;
    g_drops[0].stack.count = 1;
    save_world_state_sync();
    assert(load_current_world_state());
    assert(g_player_potion_effects[1].duration == 1234);
    assert(g_map_data[0].active && g_map_data[0].colors[37] == 62 && g_next_map_id == 13);
    assert(g_drops[0].active && g_drops[0].health == 2);
    scan_world_saves();
    assert(g_world_save_count == 1);
    g_selected_world_index = 0;
    strcpy(g_rename_world_text, "Renamed");
    rename_selected_world_save();
    save_world_state_sync();
    assert(file_exists("world/level.dat_old"));
    scan_world_saves();
    assert(!strcmp(g_world_saves[0].display_name, "Renamed"));
    assert(!write_gzip_store("/dev/full", (const unsigned char *)"test", 4));
    assert(symlink("/dev/full", "world/level.dat_new") == 0);
    g_player_health = 3;
    save_world_state_sync();
    assert(g_save_failed && g_save_dirty && load_current_world_state() && g_player_health == 17);
    puts("Save and seed checks passed");
    return 0;
}
