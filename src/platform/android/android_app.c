/* Android native SDL2 window, OpenGL ES context, renderer-present, and main loop.
   Adds touchscreen handling while keeping SDL keyboard/controller fallback. */

static int init_gl(SDL_Window *window) {
    (void)window;
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);

    g_glrc = SDL_GL_CreateContext(g_hwnd);
    if (!g_glrc) return 0;
    SDL_GL_MakeCurrent(g_hwnd, g_glrc);
    apply_vsync_setting();

    if (!gles2_renderer_init()) return 0;
    glClearColor(0,0,0,0);
    glDisable(GL_DITHER);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    scan_texture_packs();
    if (!load_default_textures()) return 0;
    if (g_selected_texpack > 0) apply_texture_pack_index(g_selected_texpack);
    else { if (g_opts.skin_path[0]) load_custom_skin_path(g_opts.skin_path, 0); init_font_widths(); }
    return 1;
}

static int pex_renderer_backend_init(SDL_Window *window) {
    g_runtime_renderer_backend = RENDERER_OPENGL;
    g_selected_renderer_backend = RENDERER_OPENGL;
    return init_gl(window);
}
static int pex_renderer_begin_frame(void) { pex_android_tv_begin_frame(); return 1; }
static void pex_renderer_present(void) { pex_android_tv_flush(); SDL_GL_SwapWindow(g_hwnd); }
static void pex_renderer_resize(int w, int h) { (void)w; (void)h; }
static void pex_renderer_shutdown(void) { gles2_renderer_shutdown(); }
static void pex_gl_suppress_immediate(int on) { (void)on; }

static void apply_vsync_setting(void) {
    if (!g_hwnd) return;
    SDL_GL_SetSwapInterval((g_opts.anaglyph && g_opts.max_fps > 0) ? 1 : 0);
}

static void refresh_window_size_after_mode(void) {
    if (!g_hwnd) return;
    SDL_GetWindowSize(g_hwnd, &g_win_w, &g_win_h);
    if (g_win_w < 1) g_win_w = 1;
    if (g_win_h < 1) g_win_h = 1;
    /* SDL window coordinates and the GLES drawable are not always the same on
       high-density Android displays.  The world-resolution percentage is based
       on the real framebuffer, while input remains based on logical window
       coordinates.  Storing only the percentage makes the setting portable
       between 720p, 1080p and 4K displays. */
    if (g_glrc) SDL_GL_GetDrawableSize(g_hwnd, &g_render_w, &g_render_h);
    else { g_render_w = g_win_w; g_render_h = g_win_h; }
    if (g_render_w < 1) g_render_w = g_win_w;
    if (g_render_h < 1) g_render_h = g_win_h;
    setup_scale();
    rebuild_screen();
    if (g_screen == SCREEN_INGAME) set_mouse_grabbed(1);
}

static void set_fullscreen_enabled(int enabled) {
    (void)enabled;
    g_opts.fullscreen = 1;
    if (g_hwnd) {
        SDL_SetWindowFullscreen(g_hwnd, SDL_WINDOW_FULLSCREEN);
        refresh_window_size_after_mode();
    }
    save_options();
}

static void toggle_fullscreen(void) { set_fullscreen_enabled(1); }

static int sdl2_vk_from_key(SDL_Keycode key) {
    if (key >= 'a' && key <= 'z') return (int)(key - 'a' + 'A');
    if (key >= '0' && key <= '9') return (int)key;
    switch (key) {
        case SDLK_SPACE: return VK_SPACE;
        case SDLK_LSHIFT: case SDLK_RSHIFT: return VK_SHIFT;
        case SDLK_LCTRL: case SDLK_RCTRL: return VK_CONTROL;
        case SDLK_LALT: case SDLK_RALT: return VK_MENU;
        case SDLK_RETURN: case SDLK_KP_ENTER: case SDLK_SELECT: return VK_RETURN;
        case SDLK_AC_BACK: case SDLK_ESCAPE: return VK_ESCAPE;
        case SDLK_BACKSPACE: return VK_BACK;
        case SDLK_TAB: return VK_TAB;
        case SDLK_HOME: return VK_HOME;
        case SDLK_END: return VK_END;
        case SDLK_DELETE: return VK_DELETE;
        case SDLK_PAGEUP: return VK_PRIOR;
        case SDLK_PAGEDOWN: return VK_NEXT;
        case SDLK_SLASH: case SDLK_KP_DIVIDE: return '/';
        case SDLK_LEFT: return VK_LEFT;
        case SDLK_RIGHT: return VK_RIGHT;
        case SDLK_UP: return VK_UP;
        case SDLK_DOWN: return VK_DOWN;
        case SDLK_F3: return VK_F3;
        case SDLK_F5: return VK_F5;
        case SDLK_F11: return VK_F11;
        default: return 0;
    }
}

static void sdl2_handle_text_input(const SDL_TextInputEvent *txt) {
    if (!txt || !txt->text[0]) return;
    handle_text_input_utf8(txt->text);
}

static void sdl2_handle_event(SDL_Event *e) {
    switch (e->type) {
        case SDL_QUIT:
            save_world_state_for_exit();
            set_mouse_grabbed(0);
            g_running = 0;
            break;
        case SDL_APP_WILLENTERBACKGROUND:
        case SDL_APP_TERMINATING:
            save_world_state_for_exit();
            set_mouse_grabbed(0);
            break;
        case SDL_APP_DIDENTERFOREGROUND:
            if (g_screen == SCREEN_INGAME) set_mouse_grabbed(1);
            break;
        case SDL_WINDOWEVENT:
            if (e->window.event == SDL_WINDOWEVENT_SIZE_CHANGED || e->window.event == SDL_WINDOWEVENT_RESIZED) {
                g_win_w = e->window.data1; g_win_h = e->window.data2;
                if (g_win_w < 1) g_win_w = 1;
                if (g_win_h < 1) g_win_h = 1;
                if (g_glrc) SDL_GL_GetDrawableSize(g_hwnd, &g_render_w, &g_render_h);
                else { g_render_w = g_win_w; g_render_h = g_win_h; }
                if (g_render_w < 1) g_render_w = g_win_w;
                if (g_render_h < 1) g_render_h = g_win_h;
                setup_scale();
                pex_renderer_resize(g_render_w, g_render_h);
                rebuild_screen();
            } else if (e->window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
                set_mouse_grabbed(0);
            } else if (e->window.event == SDL_WINDOWEVENT_FOCUS_GAINED && g_screen == SCREEN_INGAME) {
                set_mouse_grabbed(1);
            }
            break;
        case SDL_FINGERDOWN:
        case SDL_FINGERMOTION:
        case SDL_FINGERUP:
            pex_android_handle_touch_event(e);
            break;
        case SDL_MOUSEMOTION:
            if (e->motion.which == SDL_TOUCH_MOUSEID) break;
            if (!g_mouse_grabbed) pex_input_focus_set(PEX_INPUT_FOCUS_MOUSE);
            if (g_mouse_grabbed && g_screen == SCREEN_INGAME) {
                handle_grabbed_mouse_move(e->motion.xrel, e->motion.yrel);
                g_mouse_x = g_gui_w / 2; g_mouse_y = g_gui_h / 2;
            } else {
                int old_mouse_y = g_mouse_y;
                g_mouse_x = e->motion.x * g_gui_w / (g_win_w ? g_win_w : 1);
                g_mouse_y = e->motion.y * g_gui_h / (g_win_h ? g_win_h : 1);
                if (g_mouse_down && g_drag_slider) update_slider(g_drag_slider, g_mouse_x);
                if (g_mouse_down && g_screen == SCREEN_TEXPACK) texpack_mouse_drag(g_mouse_y);
                if (g_mouse_down && g_screen == SCREEN_ACHIEVEMENTS) pex_achievements_mouse_drag(g_mouse_x, g_mouse_y);
                if (g_mouse_down && g_screen == SCREEN_STATISTICS) pex_statistics_mouse_drag(g_mouse_x, g_mouse_y);
                if (g_mouse_down && g_screen == SCREEN_CREATIVE) creative_mouse_drag(g_mouse_y);
                if (g_mouse_down && g_screen == SCREEN_LANGUAGE) language_drag_scroll(g_mouse_y - old_mouse_y);
                if (g_mouse_down && (g_screen == SCREEN_WORLD_SELECT || g_screen == SCREEN_WORLD_DELETE)) world_save_drag_scroll(g_mouse_y - old_mouse_y);
                if (g_mouse_down && g_screen == SCREEN_MULTIPLAYER && pex_mp_server_mode_get() == 0) pex_mp_server_scrollbar_drag(g_mouse_y - old_mouse_y);
            }
            break;
        case SDL_MOUSEBUTTONDOWN:
            if (e->button.which == SDL_TOUCH_MOUSEID) break;
            pex_input_focus_set(PEX_INPUT_FOCUS_MOUSE);
            if (e->button.button < ARRAY_COUNT(g_sdl2_mouse_buttons)) g_sdl2_mouse_buttons[e->button.button] = 1;
            g_mouse_x = e->button.x * g_gui_w / (g_win_w ? g_win_w : 1);
            g_mouse_y = e->button.y * g_gui_h / (g_win_h ? g_win_h : 1);
            if (e->button.button == SDL_BUTTON_LEFT) mouse_down(g_mouse_x, g_mouse_y);
            else if (e->button.button == SDL_BUTTON_RIGHT) mouse_right_down(g_mouse_x, g_mouse_y);
            break;
        case SDL_MOUSEBUTTONUP:
            if (e->button.which == SDL_TOUCH_MOUSEID) break;
            pex_input_focus_set(PEX_INPUT_FOCUS_MOUSE);
            if (e->button.button < ARRAY_COUNT(g_sdl2_mouse_buttons)) g_sdl2_mouse_buttons[e->button.button] = 0;
            g_mouse_x = e->button.x * g_gui_w / (g_win_w ? g_win_w : 1);
            g_mouse_y = e->button.y * g_gui_h / (g_win_h ? g_win_h : 1);
            if (e->button.button == SDL_BUTTON_LEFT) mouse_up(g_mouse_x, g_mouse_y);
            else if (e->button.button == SDL_BUTTON_RIGHT) mouse_right_up(g_mouse_x, g_mouse_y);
            break;
        case SDL_MOUSEWHEEL:
            if (g_screen == SCREEN_CHAT) chat_wheel(e->wheel.y);
            else if (g_screen == SCREEN_CREATIVE) {
                if (e->wheel.y > 0) creative_scroll_by(-1);
                else if (e->wheel.y < 0) creative_scroll_by(1);
            } else if (g_screen == SCREEN_LANGUAGE) {
                if (e->wheel.y > 0) language_scroll_by(-1);
                else if (e->wheel.y < 0) language_scroll_by(1);
            } else if (g_screen == SCREEN_WORLD_SELECT || g_screen == SCREEN_WORLD_DELETE) {
                if (e->wheel.y > 0) world_save_scroll_by(-1);
                else if (e->wheel.y < 0) world_save_scroll_by(1);
            } else if (g_screen == SCREEN_MULTIPLAYER && pex_mp_server_mode_get() == 0) {
                if (e->wheel.y > 0) pex_mp_server_scroll_by(-1);
                else if (e->wheel.y < 0) pex_mp_server_scroll_by(1);
                rebuild_screen();
            } else if (g_screen == SCREEN_STATISTICS) {
                if (e->wheel.y > 0) pex_statistics_scroll_by(-1);
                else if (e->wheel.y < 0) pex_statistics_scroll_by(1);
            } else if (g_screen == SCREEN_INGAME) {
                if (e->wheel.y > 0) g_selected_hotbar_slot = (g_selected_hotbar_slot + 8) % 9;
                else if (e->wheel.y < 0) g_selected_hotbar_slot = (g_selected_hotbar_slot + 1) % 9;
            }
            break;
        case SDL_KEYDOWN: {
            int vk = sdl2_vk_from_key(e->key.keysym.sym);
            if (vk) {
                g_sdl2_key_state[sdl2_vk_index(vk)] = 1;
                if (vk != VK_F11 || e->key.repeat == 0) handle_keydown((WPARAM)vk);
            }
            break;
        }
        case SDL_KEYUP: {
            int vk = sdl2_vk_from_key(e->key.keysym.sym);
            if (vk) g_sdl2_key_state[sdl2_vk_index(vk)] = 0;
            break;
        }
        case SDL_TEXTINPUT:
            sdl2_handle_text_input(&e->text);
            break;
    }
}

static void pex_join_save_thread_for_exit(void) {
    if (g_save_thread != NULL) {
        EnterCriticalSection(&g_save_cs);
        g_save_thread_shutdown = 1;
        LeaveCriticalSection(&g_save_cs);
        if (g_save_event) SetEvent(g_save_event);
        WaitForSingleObject(g_save_thread, INFINITE);
        CloseHandle(g_save_thread);
        g_save_thread = NULL;
        g_save_thread_done = 1;
    }
    if (g_save_event != NULL) {
        CloseHandle(g_save_event);
        g_save_event = NULL;
    }
    while (g_save_queue_head) {
        PexSaveSnapshot *ss = g_save_queue_head;
        g_save_queue_head = ss->next;
        pex_save_snapshot_free(ss);
    }
    g_save_queue_tail = NULL;
    g_save_thread_shutdown = 0;
}

static void save_world_state_for_exit(void) {
    pex_stats_flush();
    if (world_quit_is_active()) return;
    pex_join_save_thread_for_exit();
    if (g_mp_connected) {
        pex_net_disconnect();
        return;
    }
    save_world_state_sync();
}

static void sleep_for_max_fps(double frame_start_time) {
    double sleep_start_time = now_seconds();
    if (g_opts.max_fps <= 0) {
        g_sleep_ms_last = (now_seconds() - sleep_start_time) * 1000.0;
        return;
    }
    double target = 1.0 / (double)g_opts.max_fps;
    for (;;) {
        double elapsed = now_seconds() - frame_start_time;
        double remaining = target - elapsed;
        if (remaining <= 0.0) break;
        if (remaining > 0.002) SDL_Delay((Uint32)(remaining * 1000.0));
        else SDL_Delay(0);
    }
    g_sleep_ms_last = (now_seconds() - sleep_start_time) * 1000.0;
}

static void main_loop(void) {
    g_last_time = now_seconds();
    double tick_accum = 0.0;
    while (g_running) {
        profile_begin_frame();
        double prof_start = profile_begin();
        SDL_Event e;
        while (SDL_PollEvent(&e)) sdl2_handle_event(&e);
        profile_add_time(PROF_PUMP, prof_start);
        pex_gamepad_update();
        if (g_mp_connected || pex_net_is_connecting()) {
            prof_start = profile_begin();
            pex_net_poll();
            profile_add_time(PROF_NET_POLL, prof_start);
        }
        double frame_start_time = now_seconds();
        double t = frame_start_time;
        double dt = t - g_last_time;
        if (dt < 0) dt = 0;
        if (dt > 0.25) dt = 0.25;
        g_last_time = t;
        tick_accum += dt * 20.0;
        int ticks_this_frame = 0;
        while (tick_accum >= 1.0 && ticks_this_frame < 3) {
            double tick_start = profile_begin();
            g_ticks++;
            if (g_screen == SCREEN_TITLE) tick_title_blocks();
            if (g_screen == SCREEN_GENERATING) {
                double t_worldgen = profile_begin();
                worldgen_tick();
                profile_add_time(PROF_WORLDGEN_TICK, t_worldgen);
            }
            if (g_screen == SCREEN_TEXPACK_INSTALL) pack_install_tick();
            if (g_screen == SCREEN_INGAME || g_screen == SCREEN_CHAT ||
                g_screen == SCREEN_INVENTORY || g_screen == SCREEN_CREATIVE || g_screen == SCREEN_WORKBENCH ||
                g_screen == SCREEN_FURNACE || g_screen == SCREEN_CHEST ||
                g_screen == SCREEN_DEATH || (g_mp_connected && g_screen == SCREEN_PAUSE)) ingame_tick_async_queue();
            profile_add_time(PROF_TICK_TOTAL, tick_start);
            tick_accum -= 1.0;
            ticks_this_frame++;
        }
        if (ticks_this_frame >= 3 && tick_accum > 1.0) tick_accum = 1.0;
        float partial = ingame_tick_async_render_partial((float)tick_accum);
        if (g_mp_connected) pex_net_update_smoothing();
        ingame_pump_async_tick();
        render(partial);
        sleep_for_max_fps(frame_start_time);
        profile_end_frame();
    }
    SDL_StopTextInput();
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    pex_log_init();
    pex_install_crash_handlers();
    pex_logf("app main enter: %s", APP_TITLE);
    /* Android exposes the accelerometer as a fake joystick unless this hint is
       disabled before SDL_Init().  If it is left on, the shared gamepad camera
       code treats tilt as a controller stick and the view drifts forever. */
#ifdef SDL_HINT_ACCELEROMETER_AS_JOYSTICK
    SDL_SetHint(SDL_HINT_ACCELEROMETER_AS_JOYSTICK, "0");
#else
    SDL_SetHint("SDL_ANDROID_ACCELEROMETER_AS_JOYSTICK", "0");
#endif
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
    SDL_SetHint(SDL_HINT_MOUSE_TOUCH_EVENTS, "0");
#ifdef SDL_HINT_IME_SHOW_UI
    SDL_SetHint(SDL_HINT_IME_SHOW_UI, "1");
#else
    SDL_SetHint("SDL_IME_SHOW_UI", "1");
#endif
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_EVENTS | SDL_INIT_GAMECONTROLLER | SDL_INIT_JOYSTICK) != 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }
    init_dirs();
    load_options();
    g_runtime_renderer_backend = RENDERER_OPENGL;
    g_selected_renderer_backend = RENDERER_OPENGL;
    snprintf(g_multiplayer_ip, sizeof(g_multiplayer_ip), "%s", g_opts.last_server);
    snprintf(g_multiplayer_username, sizeof(g_multiplayer_username), "%s", g_opts.username[0] ? g_opts.username : "Player");

    int requested_w = 1920, requested_h = 1080;
    SDL_DisplayMode display_mode;
    memset(&display_mode, 0, sizeof(display_mode));
    if (SDL_GetCurrentDisplayMode(0, &display_mode) == 0 && display_mode.w > 0 && display_mode.h > 0) {
        requested_w = display_mode.w;
        requested_h = display_mode.h;
    }
    Uint32 flags = SDL_WINDOW_OPENGL | SDL_WINDOW_FULLSCREEN | SDL_WINDOW_ALLOW_HIGHDPI;
    g_hwnd = SDL_CreateWindow(APP_TITLE, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                              requested_w, requested_h, flags);
    if (!g_hwnd) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 2;
    }
    SDL_GetWindowSize(g_hwnd, &g_win_w, &g_win_h);
    g_render_w = g_win_w; g_render_h = g_win_h;
    setup_scale();
    if (!pex_renderer_backend_init(g_hwnd)) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, APP_TITLE, "PEXCRAFT failed to initialize Android SDL2/OpenGL ES or load assets.", g_hwnd);
        SDL_DestroyWindow(g_hwnd); SDL_Quit();
        return 3;
    }
    /* Context creation reveals the actual GLES drawable size (which can differ
       from SDL's logical window size on phones and UHD televisions). Do not
       rebuild a screen until the startup screen has actually been selected. */
    SDL_GL_GetDrawableSize(g_hwnd, &g_render_w, &g_render_h);
    if (g_render_w < 1) g_render_w = g_win_w;
    if (g_render_h < 1) g_render_h = g_win_h;
    setup_scale();
    if (g_opts.fullscreen) set_fullscreen_enabled(1);
    if (should_show_pack_download_prompt()) set_screen(SCREEN_CLASSIC_PACK_DOWNLOAD_PROMPT);
    else if (!strcmp(g_opts.skin, CLASSIC_PACK_NAME) && classic_resources_need_update()) set_screen(SCREEN_CLASSIC_PACK_WARNING);
    else set_screen(pex_startup_screen());
    InitializeCriticalSection(&g_save_cs);
    main_loop();
    set_mouse_grabbed(0);
    /* Stop world-state producers before consumers, then destroy shared locks. */
    world_quit_shutdown_for_app_exit();
    ingame_tick_async_shutdown();
    world_stream_service_shutdown();
    async_section_mesh_shutdown();
    passive_render_worker_shutdown();
    pex_mp_cache_save_shutdown();
    world_stream_shared_locks_shutdown();
    free_texture(&tex_bg); free_texture(&tex_gui); free_texture(&tex_font); free_texture(&tex_terrain);
    free_texture(&tex_black); free_texture(&tex_pack); free_texture(&tex_default_pack_icon); free_texture(&tex_unknown_pack);
    free_texture(&tex_icons); free_texture(&tex_xinput); free_texture(&tex_inventory); free_texture(&tex_items); free_texture(&tex_steve); free_texture(&tex_mob_pig); free_texture(&tex_mob_sheep); free_texture(&tex_mob_sheep_fur); free_texture(&tex_mob_cow); free_texture(&tex_mob_chicken); free_texture(&tex_mob_saddle);
    free_texture(&tex_chest_entity); free_texture(&tex_large_chest_entity); free_texture_pack_icons();
    pex_gamepad_shutdown();
    pex_renderer_shutdown();
    if (g_glrc) { SDL_GL_DeleteContext(g_glrc); g_glrc = NULL; }
    pex_join_save_thread_for_exit();
    DeleteCriticalSection(&g_save_cs);
    if (g_hwnd) SDL_DestroyWindow(g_hwnd);
    SDL_Quit();
    pex_logf("app main exit");
    pex_log_shutdown();
    return 0;
}
