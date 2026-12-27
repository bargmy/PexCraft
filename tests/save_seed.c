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

static void check_death_save(void) {
    const int levels[] = {0, 1, 10, 14, 15};
    const int rewards[] = {0, 7, 70, 98, 100};
    for (int t = 0; t < 5; ++t) {
        memset(g_xp_orbs, 0, sizeof(g_xp_orbs));
        for (int i = 0; i < MAX_XP_ORBS; ++i) pex_spawn_xp_orb(0, 80, 0, 1);
        g_player_xp_level = levels[t];
        drop_player_experience();
        drop_player_experience();
        int total = 0;
        for (int i = 0; i < MAX_XP_ORBS; ++i) total += g_xp_orbs[i].value;
        assert(!g_player_xp_level && total == MAX_XP_ORBS + rewards[t]);
    }
    for (int room = 0; room <= 3; ++room) {
        memset(g_drops, 0, sizeof(g_drops));
        for (int i = 0; i < MAX_DROP_ENTITIES - room; ++i) {
            g_drops[i].active = 1;
            g_drops[i].stack = make_stack(1, 64, 0);
            g_drops[i].health = 5;
        }
        g_inventory[0] = make_stack(264, 64, 0);
        g_armor_inventory[0] = make_stack(313, 1, 0);
        assert(item_stack_set_enchant_125(&g_armor_inventory[0], 0, 3));
        assert(item_stack_set_enchant_125(&g_armor_inventory[0], 2, 1));
        g_carried_stack = make_stack(265, 7, 0);
        g_craft_grid[0] = make_stack(266, 4, 0);
        g_workbench_grid[8] = make_stack(4, 3, 0);
        inventory_drop_death_items();
        inventory_drop_death_items();
        assert(g_pending_drop_count == 5 - room);
        assert(stack_empty(g_inventory) && stack_empty(g_armor_inventory) &&
               stack_empty(&g_carried_stack) && stack_empty(g_craft_grid) && stack_empty(g_workbench_grid+8));
        g_player_dead = 1;
        g_player_fire_ticks = 100; /* Simulate an older save made while burning. */
        save_world_state_sync();
        g_pending_drop_count = 0;
        memset(g_xp_orbs, 0, sizeof(g_xp_orbs));
        assert(load_current_world_state() && g_player_dead && !g_player_fire_ticks);
        assert(g_pending_drop_count == 5 - room);
        int xp = 0;
        for (int i = 0; i < MAX_XP_ORBS; ++i) if (g_xp_orbs[i].active) xp += g_xp_orbs[i].value;
        assert(xp == MAX_XP_ORBS + 100);
        g_player_fire_ticks = 10;
        player_respawn();
        assert(!g_player_dead && !g_player_fire_ticks);
        for (int i = 0; i < MAX_DROP_ENTITIES - room; ++i) {
            assert(g_drops[i].active && g_drops[i].stack.id == 1 && g_drops[i].stack.count == 64);
            g_drops[i].active = 0;
        }
        activate_pending_drops();
        assert(!g_pending_drop_count);
        int counts[314] = {0};
        for (int i = 0; i < MAX_DROP_ENTITIES; ++i) if (g_drops[i].active) {
            ItemStack *s = &g_drops[i].stack;
            assert(s->id > 0 && s->id < 314);
            counts[s->id] += s->count;
            if (s->id == 313) assert(item_stack_enchant_level_125(s,0) == 3 && item_stack_enchant_level_125(s,2) == 1);
        }
        assert(counts[264]==64 && counts[313]==1 && counts[265]==7 && counts[266]==4 && counts[4]==3);
    }
}

int main(void) {
    char dir[] = "/tmp/pexcraft-test-XXXXXX";
    assert(mkdtemp(dir) && chdir(dir) == 0);
    printf("Test directory %s\n", dir);
    /* A short raw delta must not partially replace a generated chunk. */
    unsigned char *blocks=malloc(FLAT_CHUNK_BLOCK_COUNT), *metadata=malloc(FLAT_CHUNK_BLOCK_COUNT);
    assert(blocks && metadata && mkdir("staging",0700)==0 && mkdir("staging/chunks",0700)==0);
    memset(blocks,1,FLAT_CHUNK_BLOCK_COUNT);
    memset(metadata,2,FLAT_CHUNK_BLOCK_COUNT);
    FILE *delta=fopen("staging/chunks/c.0.0.dat","wb");
    int header[]={0,0,FLAT_CHUNK_BLOCK_COUNT};
    assert(delta && fwrite("CHNKDLT2",1,8,delta)==8 && fwrite(header,sizeof(int),3,delta)==3);
    assert(fwrite(metadata,1,FLAT_CHUNK_BLOCK_COUNT,delta)==FLAT_CHUNK_BLOCK_COUNT && !fclose(delta));
    flat_load_chunk_delta_for_dimension_dir("staging",0,0,0,blocks,metadata);
    for (int i=0;i<FLAT_CHUNK_BLOCK_COUNT;i++) assert(blocks[i]==1 && metadata[i]==2);
    /* An edit to metadata alone still needs a delta. Reverting to the
       generated base must remove it, including at a negative chunk origin. */
    flat_generate_chunk_base_with_meta(-1,-1,blocks,metadata,0,42,NULL,PEX_DIM_OVERWORLD);
    int last = FLAT_CHUNK_BLOCK_COUNT - 1;
    metadata[last] = 7;
    const char *path = "staging/chunks/c.-1.-1.dat";
    assert(save_chunk_if_changed(path,-1,-1,blocks,metadata,0,42,0,NULL));
    metadata[last] = 0;
    flat_load_chunk_delta_for_dimension_dir("staging",0,-1,-1,blocks,metadata);
    assert(metadata[last] == 7);
    metadata[last] = 0;
    assert(save_chunk_if_changed(path,-1,-1,blocks,metadata,0,42,0,NULL));
    assert(!file_exists(path));
    free(blocks); free(metadata);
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
    assert(mkdir("staging/terrain",0700)==0);
    strcpy(g_loaded_world_dir,"staging/terrain");
    g_world_type=1;
    g_load_state_skip_terrain_rebuild=1;
    for (int mode=4; mode>=0; --mode) {
        g_java_terrain=mode;
        g_world_map_features=0;
        assert(write_level_dat("staging/terrain","staging/terrain",42,-256,64,-124,0));
        int sx,sz;
        world_spawn_center(&sx,&sz);
        assert(sx==(mode>=2 ? -256 : 0) && sz==(mode>=2 ? -124 : 0));
        assert(read_java_terrain_for_dir("staging/terrain")==mode);
        int rain=mode&1, thunder=(mode>>1)&1;
        g_local_downfall=rain;
        local_weather=(LocalWeather){rain,123,thunder,456,.25f,.75f};
        PexSaveSnapshot *ss=pex_save_snapshot_metadata(1);
        assert(ss && save_snapshot_world_state(ss));
        pex_save_snapshot_free(ss);
        g_java_terrain=!mode;
        g_world_map_features=1;
        assert(load_current_world_state() && g_java_terrain==mode);
        if (mode) assert(!g_world_map_features);
        assert(g_local_downfall==rain && local_weather.thunder==thunder);
        assert(local_weather.rain_time==123 && local_weather.thunder_time==456);
        assert(local_weather.rain_strength==rain && local_weather.thunder_strength==(rain && thunder));
    }
    g_load_state_skip_terrain_rebuild=0;
    strcpy(g_loaded_world_dir,"world");
    g_world_type=0;
    int cx=flat_local_chunk_x(0), cz=flat_local_chunk_z(0);
    g_flat_world_chunk_generated[cz][cx]=1;
    g_flat_chunk_world_cx[cz][cx]=g_flat_chunk_world_cz[cz][cx]=0;
    flat_begin_persistent_edit();
    flat_set_block_raw(11,70,6,BLOCK_OBSIDIAN);
    flat_set_block_raw(9,240,8,BLOCK_STONE);
    flat_set_block_raw(9,240,8,0);
    assert(passive_spawn_height(8,8)==240);
    g_player_x=11.5f; g_player_y=70.62f; g_player_z=6.5f;
    g_player_yaw=-37.25f; g_player_pitch=-51.25f;
    long long saved_seed=g_world_seed;
    for (int x=4;x<=5;++x) {
        flat_set_block_raw(x,70,6,BLOCK_STONE);
        flat_set_block_raw(x,71,6,x==4 ? BLOCK_STONE_PRESSURE_PLATE : BLOCK_WOOD_PRESSURE_PLATE);
        flat_set_meta_raw(x,71,6,1);
    }
    flat_end_persistent_edit();
    flat_begin_persistent_edit();
    piston_move(6,72,6,BLOCK_STONE,0,5,1,0);
    piston_moves[0].age=1;
    flat_end_persistent_edit();
    /* The stone plate has no timer, as in an orphaned legacy chunk. */
    g_pressure_plate_timers[1]=(PressurePlateTimer){1,5,71,6,7};
    g_player_potion_effects[1].duration = 1234;
    g_map_data[0].active = 1;
    g_map_data[0].id = 12;
    g_map_data[0].colors[37] = 62;
    g_next_map_id = 13;
    g_inventory[0]=make_stack(ITEM_DIAMOND,7,0);
    g_armor_inventory[3]=make_stack(BLOCK_PUMPKIN,1,0);
    g_player_health = 17;
    g_drops[0].active = 1;
    g_drops[0].health = 2;
    g_drops[0].stack.id = 1;
    g_drops[0].stack.count = 1;
    g_notes[0] = (PexNote){7, 65, -8, 0, 24};
    g_note_count = 1;
    g_home_bed = (BedPosition){1, -22, 65, 33};
    g_vehicles[3]=(FlatVehicle){.active=1,.type=FLAT_VEHICLE_BOAT,.x=-5.5f,.y=65.25f,.z=4,
        .mx=.125f,.yaw=83,.hit_ticks=7,.damage_taken=15};
    g_falling_blocks[3]=(FlatFallingBlock){.active=1,.block_id=BLOCK_TNT,.x=-3.5f,.y=64,.z=4,.my=.125f,.fuse=19};
    g_falling_blocks[4]=(FlatFallingBlock){.active=1,.block_id=BLOCK_SAND,.x=8.5f,.y=80,.z=4,.my=-.25f,.age=8};
    gravity_ticks=malloc(sizeof(GravityTick));
    assert(gravity_ticks);
    gravity_count=gravity_capacity=1;
    gravity_ticks[0]=(GravityTick){99999,64,3,BLOCK_GRAVEL,2};
    circuit_schedule(2,65,3,BLOCK_REDSTONE_REPEATER_OFF,6);
    g_button_timers[0]=(ButtonTimer){1,-5,67,9,13};
    g_pressure_plate_timers[0]=(PressurePlateTimer){1,2,68,-7,4};
    g_chest_tiles[7]=(ChestTile){.active=1,.x=8,.y=65,.z=9};
    g_chest_tiles[11]=(ChestTile){.active=1,.x=9,.y=65,.z=9};
    g_chest_tiles[15]=(ChestTile){.active=1,.x=11,.y=65,.z=9,.brew_ticks=237,.brew_ingredient=ITEM_SUGAR};
    dispenser_due[7]=g_ingame_ticks+2;
    dispenser_powered[11]=1;
    fluid_schedule_at(4,70,6,BLOCK_WATER,g_ingame_ticks+3);
    fire_schedule(5,70,6);
    int delay=fire_updates[0].due-g_ingame_ticks;
    local_weather=(LocalWeather){0,1,0,1};
    tick_local_weather();
    assert(g_local_downfall && local_weather.thunder);
    tick_local_weather();
    assert(local_weather.rain_time>=12000 && local_weather.rain_time<24000);
    assert(local_weather.thunder_time>=3600 && local_weather.thunder_time<15600);
    save_world_state_sync();
    stack_clear(g_inventory);
    stack_clear(g_armor_inventory+3);
    g_note_count = 0;
    g_home_bed.valid = 0;
    memset(g_falling_blocks,0,sizeof(g_falling_blocks));
    gravity_count=0;
    g_circuit_count=0;
    g_button_timers[0].active=g_pressure_plate_timers[0].active=0;
    g_ingame_ticks+=100;
    g_player_x=g_player_y=g_player_z=0;
    g_player_yaw=g_player_pitch=0;
    assert(load_current_world_state());
    assert(passive_spawn_height(8,8)==128);
    assert(flat_player_suffocation_block()==BLOCK_OBSIDIAN);
    finish_prepared_world_entry(1);
    assert(g_player_x==11.5f && g_player_y==70.62f && g_player_z==6.5f);
    assert(g_player_yaw==-37.25f && g_player_pitch==-51.25f);
    assert(g_player_health==17 && g_world_seed==saved_seed && g_screen==SCREEN_INGAME);
    assert(flat_player_suffocation_block()==BLOCK_OBSIDIAN);
    puts("Reload inside obsidian preserves location, rotation, health and seed");
    assert(g_inventory[0].id==ITEM_DIAMOND && g_inventory[0].count==7 && g_armor_inventory[3].id==BLOCK_PUMPKIN);
    assert(g_chest_tiles[2].brew_ticks==237 && g_chest_tiles[2].brew_ingredient==ITEM_SUGAR);
    assert(piston_count==1 && piston_moves[0].age==1 && flat_get_block(6,72,6)==BLOCK_PISTON_MOVING);
    piston_advance();
    assert(piston_count && piston_moves[0].age==2);
    piston_advance();
    assert(!piston_count && flat_get_block(6,72,6)==BLOCK_STONE);
    assert(fluid_count && fluid_pending[0].due==g_ingame_ticks+3);
    assert(fire_count && fire_updates[0].due==g_ingame_ticks+delay);
    assert(local_weather.thunder && g_local_downfall);
    assert(g_vehicles[0].active && g_vehicles[0].type==FLAT_VEHICLE_BOAT && g_vehicles[0].x==-5.5f);
    assert(g_vehicles[0].prev_y==65.25f && g_vehicles[0].mx==.125f && g_vehicles[0].prev_yaw==83);
    assert(!g_vehicles[0].hit_ticks && !g_vehicles[0].damage_taken && !g_ridden_boat);
    assert(g_falling_blocks[0].active && g_falling_blocks[0].fuse==19 && g_falling_blocks[0].my==.125f);
    assert(g_falling_blocks[0].prev_x==-3.5f && g_falling_blocks[0].block_id==BLOCK_TNT);
    assert(g_falling_blocks[1].block_id==BLOCK_SAND && g_falling_blocks[1].age==8);
    assert(g_falling_blocks[1].prev_y==80 && g_falling_blocks[1].my==-.25f);
    tick_gravity_updates();
    assert(gravity_count==1 && gravity_ticks[0].id==BLOCK_GRAVEL && gravity_ticks[0].remaining==2);
    assert(g_button_timers[0].active && g_button_timers[0].ticks_left==13 && g_button_timers[0].x==-5);
    assert(g_pressure_plate_timers[0].active && g_pressure_plate_timers[0].ticks_left==4 && g_pressure_plate_timers[0].z==-7);
    assert(g_circuit_count==1 && g_circuit_ticks[0].remaining==6);
    int pending=chest_find_tile(8,65,9), latched=chest_find_tile(9,65,9);
    assert(pending>=0 && latched>=0);
    assert(dispenser_due[pending]==g_ingame_ticks+2 && !dispenser_powered[pending]);
    assert(!dispenser_due[latched] && dispenser_powered[latched]);
    assert(g_home_bed.valid && g_home_bed.x == -22 && g_home_bed.y == 65 && g_home_bed.z == 33);
    assert(g_note_count == 1 && g_notes[0].x == 7 && g_notes[0].z == -8 && g_notes[0].pitch == 24);
    assert(g_player_potion_effects[1].duration == 1234);
    assert(g_map_data[0].active && g_map_data[0].colors[37] == 62 && g_next_map_id == 13);
    assert(g_drops[0].active && g_drops[0].health == 2);
    for (int t=0;t<=20;++t) {
        assert(flat_get_meta(4,71,6)==(t<20));
        assert(flat_get_meta(5,71,6)==(t<7));
        update_buttons_and_plates();
    }
    puts("Reloaded stone and wood plate checks passed");
    g_chest_tiles[pending].slots[0]=make_stack(ITEM_DIAMOND,11,0);
    assert(dimension_switch_local(PEX_DIM_NETHER));
    g_current_dimension=PEX_DIM_NETHER;
    assert(!fire_count && !fluid_count);
    assert(chest_find_tile(8,65,9)<0 && !g_vehicles[0].active && !gravity_count);
    assert(g_next_map_id==13 && g_home_bed.valid && g_player_potion_effects[1].duration==1234);
    int nether=chest_alloc_tile(8,65,9);
    assert(nether>=0);
    g_chest_tiles[nether].slots[0]=make_stack(ITEM_ARROW,3,0);
    assert(dimension_switch_local(PEX_DIM_OVERWORLD));
    g_current_dimension=PEX_DIM_OVERWORLD;
    assert(fire_count && fluid_count && local_weather.thunder);
    int overworld=chest_find_tile(8,65,9);
    assert(overworld>=0 && g_chest_tiles[overworld].slots[0].count==11 && g_vehicles[0].active);
    assert(gravity_count==1 && g_falling_blocks[1].age==8);
    assert(dimension_switch_local(PEX_DIM_NETHER));
    g_current_dimension=PEX_DIM_NETHER;
    nether=chest_find_tile(8,65,9);
    assert(nether>=0 && g_chest_tiles[nether].slots[0].count==3 && !g_vehicles[0].active);
    assert(dimension_switch_local(PEX_DIM_OVERWORLD));
    g_current_dimension=PEX_DIM_OVERWORLD;
    puts("Dimension-local entities and shared player state passed");
    scan_world_saves();
    assert(g_world_save_count == 1);
    g_selected_world_index = 0;
    strcpy(g_rename_world_text, "Renamed");
    rename_selected_world_save();
    save_world_state_sync();
    assert(file_exists("world/level.dat_old"));
    scan_world_saves();
    assert(!strcmp(g_world_saves[0].display_name, "Renamed"));
    stack_clear(g_armor_inventory+3);
    check_death_save();
    g_player_health = 17;
    save_world_state_sync();
    assert(!write_gzip_store("/dev/full", (const unsigned char *)"test", 4));
    assert(symlink("/dev/full", "world/level.dat_new") == 0);
    g_player_health = 3;
    save_world_state_sync();
    assert(g_save_failed && g_save_dirty && load_current_world_state() && g_player_health == 17);
    /* Truncate a disposable copy halfway through the map pixels. */
    FILE *source=open_world_state_file();
    assert(source && !fseek(source,0,SEEK_END));
    long length=ftell(source);
    rewind(source);
    unsigned char *data=malloc(length);
    assert(data && fread(data,1,length,source)==(size_t)length);
    fclose(source);
    unsigned char *pixels=memmem(data,length,g_map_data[0].colors,sizeof(g_map_data[0].colors));
    assert(pixels && mkdir("partial",0700)==0);
    FILE *partial=fopen("partial/level.dat","wb");
    size_t cut=(pixels-data)+sizeof(g_map_data[0].colors)/2;
    assert(partial && fwrite(data,1,cut,partial)==cut && !fclose(partial));
    /* A complete older world ends before ENV1. A version 39 copy must
       have both the environment and the completion marker. */
    unsigned char *env=memmem(data+cut,length-cut,"ENV1",4);
    assert(env && mkdir("legacy",0700)==0);
    FILE *legacy=fopen("legacy/level.dat","wb");
    int old_version=38;
    memcpy(data+8,&old_version,sizeof(int));
    int old_width = 576;
    memcpy(data+12,&old_width,sizeof(int));
    assert(legacy && fwrite(data,1,env-data,legacy)==(size_t)(env-data) && !fclose(legacy));
    strcpy(g_loaded_world_dir,"legacy");
    g_load_state_skip_terrain_rebuild=1;
    assert(load_current_world_state() && !world_state_read_failed);
    g_load_state_skip_terrain_rebuild=0;
    free(data);
    strcpy(g_loaded_world_dir,"partial");
    assert(!load_current_world_state() && world_state_read_failed);
    assert(mkdir("broken",0700)==0);
    FILE *bad=fopen("broken/level.dat","wb");
    assert(bad && fwrite("LEVELST1",1,8,bad)==8 && !fclose(bad));
    strcpy(g_worldgen.world_dir,"broken");
    enter_world_from_job();
    assert(!g_loaded_world_dir[0] && g_screen==SCREEN_WORLD_SELECT && !g_save_dirty);
    save_world_state_sync();
    struct stat st;
    assert(!stat("broken/level.dat",&st) && st.st_size==8);
    puts("Save and seed checks passed");
    return 0;
}
