/* Split from original monolithic main.c. Included by src/main.c unity build. */

static void hud_push_chat_line(const char *text) {
    if (!text || !text[0]) return;
    memmove(&g_chat_lines[1], &g_chat_lines[0], sizeof(ChatLine) * (MAX_CHAT_LINES - 1));
    snprintf(g_chat_lines[0].text, sizeof(g_chat_lines[0].text), "%s", text);
    g_chat_lines[0].age = g_chat_lines[0].continues = 0;
    if (g_chat_count < MAX_CHAT_LINES) g_chat_count++;
    if (g_screen == SCREEN_CHAT && chat_edit.scroll) {
        chat_scroll(1);
        chat_edit.unread = 1;
    }
}

static int hud_chat_format_token_len(const unsigned char *p) {
    if (!p || !p[0]) return 0;
    if (p[0] == 0xC2 && p[1] == 0xA7 && p[2]) return 3;
    if (p[0] == 0xA7 && p[1]) return 2;
    return 0;
}

static int hud_chat_utf8_len(const unsigned char *p) {
    if (!p || !p[0]) return 0;
    if (p[0] < 0x80) return 1;
    if ((p[0] & 0xE0) == 0xC0 && p[1]) return 2;
    if ((p[0] & 0xF0) == 0xE0 && p[1] && p[2]) return 3;
    if ((p[0] & 0xF8) == 0xF0 && p[1] && p[2] && p[3]) return 4;
    return 1;
}

static int hud_chat_visible_width(const char *text) {
    char plain[512];
    size_t n = 0;
    const unsigned char *p = (const unsigned char *)text;
    while (*p && n + 1 < sizeof(plain)) {
        int fmt = hud_chat_format_token_len(p);
        if (fmt) { p += fmt; continue; }
        int bytes = hud_chat_utf8_len(p);
        if (bytes <= 0) break;
        if (n + (size_t)bytes >= sizeof(plain)) break;
        memcpy(plain + n, p, (size_t)bytes);
        n += (size_t)bytes;
        p += bytes;
    }
    plain[n] = 0;
    return text_width_chat_plain(plain);
}

typedef struct HudChatFormatState {
    char color;
    unsigned char obfuscated;
    unsigned char bold;
    unsigned char strikethrough;
    unsigned char underlined;
    unsigned char italic;
} HudChatFormatState;

static void hud_chat_format_state_apply(HudChatFormatState *state, char code) {
    if (!state) return;
    if (code >= 'A' && code <= 'Z') code = (char)(code - 'A' + 'a');
    if ((code >= '0' && code <= '9') || (code >= 'a' && code <= 'f')) {
        memset(state, 0, sizeof(*state));
        state->color = code;
    } else if (code == 'k') state->obfuscated = 1;
    else if (code == 'l') state->bold = 1;
    else if (code == 'm') state->strikethrough = 1;
    else if (code == 'n') state->underlined = 1;
    else if (code == 'o') state->italic = 1;
    else if (code == 'r') memset(state, 0, sizeof(*state));
}

static void hud_chat_append_format_code(char *line, size_t cap, size_t *line_len, char code) {
    if (!line || !line_len || *line_len + 3 >= cap) return;
    line[(*line_len)++] = (char)0xC2;
    line[(*line_len)++] = (char)0xA7;
    line[(*line_len)++] = code;
    line[*line_len] = 0;
}

static void hud_chat_begin_wrapped_line(char *line, size_t cap, size_t *line_len,
                                        const HudChatFormatState *state) {
    *line_len = 0;
    line[0] = 0;
    if (!state) return;
    if (state->color) hud_chat_append_format_code(line, cap, line_len, state->color);
    if (state->obfuscated) hud_chat_append_format_code(line, cap, line_len, 'k');
    if (state->bold) hud_chat_append_format_code(line, cap, line_len, 'l');
    if (state->strikethrough) hud_chat_append_format_code(line, cap, line_len, 'm');
    if (state->underlined) hud_chat_append_format_code(line, cap, line_len, 'n');
    if (state->italic) hud_chat_append_format_code(line, cap, line_len, 'o');
}

static size_t text_continuation_prefix(const char *text,char *prefix,size_t cap) {
    HudChatFormatState state={0};
    for (const unsigned char *q=(const unsigned char *)text;*q;) {
        int n=hud_chat_format_token_len(q);
        if (n) hud_chat_format_state_apply(&state,q[n-1]);
        q+=n ? n : hud_chat_utf8_len(q);
    }
    size_t len;
    hud_chat_begin_wrapped_line(prefix,cap,&len,&state);
    return len;
}

static void hud_chat_emit_wrapped_line(char *line, size_t *line_len) {
    while (*line_len > 0 && (line[*line_len - 1] == ' ' || line[*line_len - 1] == '\t')) {
        line[--(*line_len)] = 0;
    }
    if (hud_chat_visible_width(line) > 0) hud_push_chat_line(line);
}

static void hud_add_chat(const char *msg) {
    if (!msg || !msg[0]) return;
    pex_logf("chat: %s", msg);

    int max_width = g_gui_w - 8;
    if (max_width > 320) max_width = 320;
    if (max_width < 80) max_width = 80;

    char line[512];
    size_t line_len = 0;
    HudChatFormatState format_state;
    memset(&format_state, 0, sizeof(format_state));
    hud_chat_begin_wrapped_line(line, sizeof(line), &line_len, &format_state);

    const unsigned char *p = (const unsigned char *)msg;
    while (*p) {
        if (*p == '\r') { p++; continue; }
        if (*p == '\n') {
            hud_chat_emit_wrapped_line(line, &line_len);
            hud_chat_begin_wrapped_line(line, sizeof(line), &line_len, &format_state);
            p++;
            continue;
        }

        int fmt = hud_chat_format_token_len(p);
        if (fmt) {
            char code = (char)p[fmt - 1];
            if (line_len + (size_t)fmt < sizeof(line)) {
                memcpy(line + line_len, p, (size_t)fmt);
                line_len += (size_t)fmt;
                line[line_len] = 0;
            }
            hud_chat_format_state_apply(&format_state, code);
            p += fmt;
            continue;
        }

        if (*p == ' ' || *p == '\t') {
            if (hud_chat_visible_width(line) > 0 && line_len + 1 < sizeof(line)) {
                line[line_len++] = ' ';
                line[line_len] = 0;
            }
            p++;
            continue;
        }

        /* Consume a word. Formatting tokens intentionally terminate a word so
           their zero-width state can be handled by the outer loop. */
        const unsigned char *word = p;
        size_t word_len = 0;
        while (word[word_len] && word[word_len] != ' ' && word[word_len] != '\t' &&
               word[word_len] != '\r' && word[word_len] != '\n' &&
               !hud_chat_format_token_len(word + word_len)) {
            int bytes = hud_chat_utf8_len(word + word_len);
            if (bytes <= 0) break;
            word_len += (size_t)bytes;
        }

        char trial[768];
        if (line_len + word_len + 1 < sizeof(trial)) {
            memcpy(trial, line, line_len);
            memcpy(trial + line_len, word, word_len);
            trial[line_len + word_len] = 0;
        } else {
            trial[0] = 0;
        }

        if (trial[0] && hud_chat_visible_width(trial) <= max_width && line_len + word_len < sizeof(line)) {
            memcpy(line + line_len, word, word_len);
            line_len += word_len;
            line[line_len] = 0;
            p += word_len;
            continue;
        }

        if (hud_chat_visible_width(line) > 0) {
            hud_chat_emit_wrapped_line(line, &line_len);
            hud_chat_begin_wrapped_line(line, sizeof(line), &line_len, &format_state);
        }

        /* A single unbroken word can still exceed the HUD. Split it only at
           UTF-8 codepoint boundaries. */
        size_t used = 0;
        while (used < word_len) {
            int bytes = hud_chat_utf8_len(word + used);
            if (bytes <= 0 || used + (size_t)bytes > word_len) bytes = 1;
            if (line_len + (size_t)bytes >= sizeof(line)) {
                hud_chat_emit_wrapped_line(line, &line_len);
                g_chat_lines[0].continues = 1;
                hud_chat_begin_wrapped_line(line, sizeof(line), &line_len, &format_state);
            }
            memcpy(line + line_len, word + used, (size_t)bytes);
            line_len += (size_t)bytes;
            line[line_len] = 0;
            if (hud_chat_visible_width(line) > max_width) {
                line_len -= (size_t)bytes;
                line[line_len] = 0;
                hud_chat_emit_wrapped_line(line, &line_len);
                g_chat_lines[0].continues = 1;
                hud_chat_begin_wrapped_line(line, sizeof(line), &line_len, &format_state);
                memcpy(line + line_len, word + used, (size_t)bytes);
                line_len += (size_t)bytes;
                line[line_len] = 0;
            }
            used += (size_t)bytes;
        }
        p += word_len;
    }

    hud_chat_emit_wrapped_line(line, &line_len);
}

static int death_reason_code_from_text(const char *reason) {
    if (!reason) return PEX_DEATH_GENERIC;
    if (strstr(reason, "lava")) return PEX_DEATH_LAVA;
    if (strstr(reason, "suffocated")) return PEX_DEATH_SUFFOCATION;
    if (strstr(reason, "out of the world")) return PEX_DEATH_VOID;
    if (strstr(reason, "fell") || strstr(reason, "ground")) return PEX_DEATH_FALL;
    return PEX_DEATH_GENERIC;
}

static const char *death_message_from_reason(const char *reason) {
    int code = death_reason_code_from_text(reason);
    switch (code) {
        case PEX_DEATH_FALL: return "Player hit the ground too hard";
        case PEX_DEATH_LAVA: return "Player tried to swim in lava";
        case PEX_DEATH_SUFFOCATION: return "Player suffocated in a wall";
        case PEX_DEATH_VOID: return "Player fell out of the world";
        default:
            if (reason && strstr(reason, "slain")) return "Player was slain";
            return "Player died";
    }
}

static const char *pex_damage_type_name(PexDamageType type) {
    switch (type) {
        case PEX_DAMAGE_IN_FIRE: return "inFire";
        case PEX_DAMAGE_ON_FIRE: return "onFire";
        case PEX_DAMAGE_LAVA: return "lava";
        case PEX_DAMAGE_IN_WALL: return "inWall";
        case PEX_DAMAGE_DROWN: return "drown";
        case PEX_DAMAGE_STARVE: return "starve";
        case PEX_DAMAGE_CACTUS: return "cactus";
        case PEX_DAMAGE_FALL: return "fall";
        case PEX_DAMAGE_OUT_OF_WORLD: return "outOfWorld";
        case PEX_DAMAGE_EXPLOSION: return "explosion";
        case PEX_DAMAGE_MAGIC: return "magic";
        case PEX_DAMAGE_MOB: return "mob";
        case PEX_DAMAGE_PLAYER: return "player";
        case PEX_DAMAGE_ARROW: return "arrow";
        case PEX_DAMAGE_FIREBALL: return "fireball";
        case PEX_DAMAGE_THROWN: return "thrown";
        case PEX_DAMAGE_INDIRECT_MAGIC: return "indirectMagic";
        case PEX_DAMAGE_GENERIC:
        default: return "generic";
    }
}

static PexDamageSource pex_damage_source_simple(PexDamageType type) {
    PexDamageSource s;
    memset(&s, 0, sizeof(s));
    s.type = type;
    s.damage_type = pex_damage_type_name(type);
    s.hunger_damage = 0.3f;
    switch (type) {
        case PEX_DAMAGE_ON_FIRE:
        case PEX_DAMAGE_IN_WALL:
        case PEX_DAMAGE_DROWN:
        case PEX_DAMAGE_STARVE:
        case PEX_DAMAGE_FALL:
        case PEX_DAMAGE_OUT_OF_WORLD:
        case PEX_DAMAGE_GENERIC:
        case PEX_DAMAGE_MAGIC:
        case PEX_DAMAGE_INDIRECT_MAGIC:
            s.unblockable = 1;
            s.hunger_damage = 0.0f;
            break;
        default:
            break;
    }
    if (type == PEX_DAMAGE_IN_FIRE || type == PEX_DAMAGE_ON_FIRE || type == PEX_DAMAGE_LAVA || type == PEX_DAMAGE_FIREBALL) s.fire_damage = 1;
    if (type == PEX_DAMAGE_OUT_OF_WORLD) s.creative_allowed = 1;
    if (type == PEX_DAMAGE_ARROW || type == PEX_DAMAGE_FIREBALL || type == PEX_DAMAGE_THROWN) s.projectile = 1;
    return s;
}

static PexDamageSource pex_damage_source_player(void) {
    PexDamageSource s = pex_damage_source_simple(PEX_DAMAGE_PLAYER);
    s.direct_kind = PEX_DAMAGE_ENTITY_PLAYER;
    s.true_kind = PEX_DAMAGE_ENTITY_PLAYER;
    s.direct_x = s.true_x = g_player_x;
    s.direct_y = s.true_y = g_player_y;
    s.direct_z = s.true_z = g_player_z;
    return s;
}

static const char *pex_damage_source_death_reason(const PexDamageSource *source) {
    if (!source) return "died";
    switch (source->type) {
        case PEX_DAMAGE_DROWN: return "drowned";
        case PEX_DAMAGE_LAVA: return "tried to swim in lava";
        case PEX_DAMAGE_IN_WALL: return "suffocated in a wall";
        case PEX_DAMAGE_OUT_OF_WORLD: return "fell out of the world";
        case PEX_DAMAGE_FALL: return "fell from a high place";
        case PEX_DAMAGE_STARVE: return "starved to death";
        case PEX_DAMAGE_MAGIC:
        case PEX_DAMAGE_INDIRECT_MAGIC: return "magic";
        case PEX_DAMAGE_ARROW: return "was shot by Skeleton";
        case PEX_DAMAGE_FIREBALL:
        case PEX_DAMAGE_THROWN: return "was hit by projectile";
        case PEX_DAMAGE_EXPLOSION: return "Creeper";
        case PEX_DAMAGE_MOB: return source->true_mob_type ? "mob" : "mob";
        default: return source->damage_type ? source->damage_type : "died";
    }
}

static void drop_player_experience(void) {
    int points = g_player_xp_level >= 15 ? 100 : g_player_xp_level * 7;
    player_xp_reset();
    while (points > 0) {
        int value = pex_xp_orb_split_value(points);
        pex_spawn_xp_orb(g_player_x,g_player_y-1.62f,g_player_z,value);
        points -= value;
    }
}

static void player_die(const char *reason) {
    if (g_player_dead) return;
    cancel_bow_use();
    cancel_sword_item_use();
    cancel_food_use();
    g_right_use_button_down = 0;
    g_ridden_boat = NULL;
    g_player_dead = 1;
    g_sleep_ticks = 0;
    g_jump_ticks = 0;
    g_player_fire_ticks = 0;
    pex_stats_add_general(PEX_STAT_DEATHS, 1);
    g_player_death_time = 0;
    if (g_player_health > 0) player_health_set_hearts(0);
    else g_player_health = 0;
    g_player_hurt_time = g_player_max_hurt_time;
    g_player_motion_x = g_player_motion_z = 0.0f;
    g_player_motion_y = 0.10f; /* EntityPlayer.onDeath sets small upward motion. */
    g_player_sprinting = 0;
    g_sprinting_ticks_left = 0;
    g_sprint_toggle_timer = 0;
    g_prev_sprint_forward = 0;
    passive_mobs_on_player_death_125();
    if (!g_mp_connected) {
        inventory_drop_death_items();
        drop_player_experience();
    }
    if (g_mp_connected) {
        pex_net_send_player_state();
        pex_net_send_player_action(PEX_ACTION_DIED, 0, 0, 0, 0, death_reason_code_from_text(reason));
    }

    char msg[160];
    snprintf(msg, sizeof(msg), "%s", death_message_from_reason(reason));
    if (!g_mp_connected) hud_add_chat(msg);
    set_screen(SCREEN_DEATH);
    if (!g_mp_connected) save_current_world_state();
}

static void player_die_from_source(const PexDamageSource *source) {
    player_die(pex_damage_source_death_reason(source));
}

static int player_apply_potion_damage_reduction(int amount, int *carryover) {
    if (player_has_potion(PEX_POTION_RESISTANCE)) {
        int amp = player_potion_amplifier(PEX_POTION_RESISTANCE);
        int reduce = (amp + 1) * 5;
        if (reduce > 20) reduce = 20;
        int scaled = amount * (25 - reduce) + (carryover ? *carryover : 0);
        amount = scaled / 25;
        if (carryover) *carryover = scaled % 25;
    }
    return amount;
}

static int player_attack_entity_from(PexDamageSource source, int amount) {
    /* The server owns multiplayer health and death.  Local collision, fire,
       projectiles, potion ticks and mob AI may still run for visuals/prediction,
       but none of them may alter health while connected. */
    if (g_mp_connected) return 0;
    if (player_damage_disabled() && !source.creative_allowed) return 0;
    if (amount <= 0 || g_player_dead) return 0;
    if (source.true_kind==PEX_DAMAGE_ENTITY_MOB && source.true_mob_index>=0 && source.true_mob_index<MAX_PASSIVE_MOBS) {
        PassiveMob *attacker=&g_passive_mobs[source.true_mob_index];
        if(attacker->active){g_player_last_hurt_by_mob_entity_id=attacker->entity_id;g_player_last_hurt_by_mob_ticks=100;}
    }
    if (source.fire_damage && player_has_potion(PEX_POTION_FIRE_RESISTANCE)) return 0;

    int incoming = amount;
    int play_hurt = 1;
    if (g_hearts_life > PEX_HEARTS_HALVES_LIFE / 2) {
        if (amount <= g_player_natural_armor_rating) return 0;
        incoming = amount - g_player_natural_armor_rating;
        g_player_natural_armor_rating = amount;
        play_hurt = 0;
    } else {
        g_player_natural_armor_rating = amount;
        g_player_prev_health = player_health_clamp(g_player_health);
        g_hearts_life = PEX_HEARTS_HALVES_LIFE;
    }

    if (play_hurt) {
        g_player_attacked_at_yaw = 0.f;
        if (source.true_kind == PEX_DAMAGE_ENTITY_MOB || source.true_kind == PEX_DAMAGE_ENTITY_PLAYER)
            g_player_attacked_at_yaw = living_hit_impulse(g_player_x,g_player_z,
                &g_player_motion_x,&g_player_motion_y,&g_player_motion_z,&source) - g_player_yaw;
    }

    /* EntityPlayer.damageEntity in 1.2.5 halves all blockable damage before
       armor and potion calculations, rounding odd values upward. */
    if (!source.unblockable && player_is_blocking_125()) incoming = (incoming + 1) >> 1;

    int raw_amount = incoming;
    if (!g_mp_connected && !source.unblockable) incoming = armor_apply_damage_reduction(incoming);
    incoming = player_apply_potion_damage_reduction(incoming, &g_player_damage_remainder);
    if (!g_mp_connected && incoming>0) incoming=apply_enchanted_protection(incoming,source);
    if (incoming <= 0 && raw_amount > 0) {
        player_health_damage_hearts();
        g_player_hurt_time = g_player_max_hurt_time;
        if (play_hurt) pex_sound_play("damage.hurtflesh", 1.0f, pex_living_sound_pitch_125());
        g_save_dirty = 1;
        return 1;
    }
    if (play_hurt) g_player_hurt_time = g_player_max_hurt_time;
    pex_stats_add_general(PEX_STAT_DAMAGE_TAKEN, incoming);
    player_health_set_hearts(g_player_health - incoming);
    if (play_hurt) pex_sound_play("damage.hurtflesh", 1.0f, pex_living_sound_pitch_125());
    player_add_exhaustion(source.hunger_damage);
    pex_logf("player damage amount=%d source=%s health=%d", incoming, source.damage_type ? source.damage_type : "", g_player_health);
    if (g_player_health <= 0) {
        player_die_from_source(&source);
    } else {
        g_save_dirty = 1;
    }
    return 1;
}

static int player_should_heal(void) {
    return !g_player_dead && g_player_health > 0 && g_player_health < 20;
}

static void player_foodstats_update(void) {
    int difficulty = g_opts.difficulty & 3; /* 0 Peaceful, 1 Easy, 2 Normal, 3 Hard. */
    g_player_prev_food_level = player_food_clamp(g_player_food_level);

    if (g_player_food_exhaustion > 4.0f) {
        g_player_food_exhaustion -= 4.0f;
        if (g_player_food_saturation > 0.0f) {
            g_player_food_saturation -= 1.0f;
            if (g_player_food_saturation < 0.0f) g_player_food_saturation = 0.0f;
        } else if (difficulty > 0) {
            g_player_food_level = player_food_clamp(g_player_food_level - 1);
        }
        g_save_dirty = 1;
    }

    if (difficulty == 0 && player_should_heal() && (g_ingame_ticks % 20) == 0) {
        /* EntityPlayer.onLivingUpdate: peaceful heals one half-heart every 20 ticks. */
        player_health_set_hearts(g_player_health + 1);
        g_save_dirty = 1;
    }

    if (g_player_food_level >= 18 && player_should_heal()) {
        g_player_food_timer++;
        if (g_player_food_timer >= 80) {
            player_health_set_hearts(g_player_health + 1);
            g_player_food_timer = 0;
            g_save_dirty = 1;
        }
    } else if (g_player_food_level <= 0) {
        g_player_food_timer++;
        if (g_player_food_timer >= 80) {
            if (g_player_health > 10 || difficulty >= 3 || (g_player_health > 1 && difficulty >= 2)) {
                (void)player_attack_entity_from(pex_damage_source_simple(PEX_DAMAGE_STARVE), 1);
            }
            g_player_food_timer = 0;
            g_save_dirty = 1;
        }
    } else {
        g_player_food_timer = 0;
    }

    player_food_sanitize();
}


static int equipped_stack_matches_current(const ItemStack *cur) {
    if (stack_empty(cur) && stack_empty(&g_equipped_item)) return 1;
    if (g_equipped_slot != g_selected_hotbar_slot) return 0;
    return stack_same_item(cur, &g_equipped_item);
}

static void update_equipped_item(void) {
    ItemStack *cur = &g_inventory[g_selected_hotbar_slot];
    g_prev_equipped_progress = g_equipped_progress;
    float target = equipped_stack_matches_current(cur) ? 1.0f : 0.0f;
    float delta = target - g_equipped_progress;
    if (delta < -0.4f) delta = -0.4f;
    if (delta > 0.4f) delta = 0.4f;
    g_equipped_progress += delta;
    if (g_equipped_progress < 0.1f) {
        g_equipped_item = *cur;
        g_equipped_slot = g_selected_hotbar_slot;
    }
}

static void player_respawn(void) {
    cancel_bow_use();
    cancel_sword_item_use();
    cancel_food_use();
    g_right_use_button_down = 0;
    if (g_mp_connected) {
        g_chat_input[0] = 0;
        g_mp_pending_respawn_sync = 1;
        pex_net_send_respawn();
        set_screen(SCREEN_INGAME);
        return;
    }
    int spawn_x,spawn_z;
    world_spawn_center(&spawn_x,&spawn_z);
    if (g_current_dimension != PEX_DIM_OVERWORLD || (!g_dimension_loading &&
        !flat_chunk_generated_at_block(g_home_bed.valid ? g_home_bed.x : spawn_x,
                                       g_home_bed.valid ? g_home_bed.z : spawn_z))) {
        InterlockedExchange(&g_dimension_request, TRAVEL_RESPAWN);
        return;
    }
    float bx, by, bz;
    int use_bed = bed_exit(g_home_bed,&bx,&by,&bz);
    if (!use_bed && g_home_bed.valid) {
        g_home_bed.valid = 0;
        hud_add_chat(tr_key_default("tile.bed.notValid","Your home bed was missing or obstructed"));
        if (!flat_chunk_generated_at_block(spawn_x,spawn_z)) {
            InterlockedExchange(&g_dimension_request, TRAVEL_RESPAWN);
            return;
        }
    }
    g_player_dead = 0;
    g_player_fire_ticks = 0;
    g_player_death_time = 0;
    player_health_set_silent(20);
    player_food_reset();
    g_player_air = 300;
    player_xp_reset();
    armor_sync_player_armor();
    g_player_damage_remainder = 0;
    g_hearts_life = 0;
    g_player_hurt_time = 0;
    g_player_attacked_at_yaw = 0.0f;
    if (use_bed) reset_player_at_spawn(bx, by, bz);
    else reset_flat_player_spawn();
    g_chat_input[0] = 0;
    hud_add_chat("Respawned.");
    g_save_dirty = 1;
    set_screen(SCREEN_INGAME);
}

static int flat_player_try_step_move(float nx, float base_y, float nz) {
    /* Entity stepHeight behavior for stairs/half-height obstacles. Java 1.8.8
       uses 0.6F; retain the old 0.5 block behavior for the native backends. */
    if (!g_player_on_ground) return 0;
    if (g_player_y > base_y + 0.01f) return 0;
    const float step = (g_mp_join_backend == PEX_MP_JOIN_BACKEND_JAVA_PROTOCOL_47JE) ? 0.6f : 0.5f;
    if (flat_player_aabb_collides(nx, base_y + step, nz)) return 0;
    g_player_x = nx;
    g_player_y = base_y + step;
    g_player_z = nz;
    if (g_player_motion_y < 0.0f) g_player_motion_y = 0.0f;
    return 1;
}


/* Sweep in short segments so a fast fall cannot skip the floor. Resolve
   only the blocked segment, keeping the free part of the final tick. */
static void move_player_vertical_local(void) {
    float dy = g_player_motion_y;
    int steps = (int)ceilf(fabsf(dy) / 0.5f);
    float start = g_player_y;
    g_player_on_ground = g_player_server_on_ground = 0;
    for (int i = 1; i <= steps; ++i) {
        float target = start + dy * ((float)i / steps);
        if (!player_collision_query(g_player_x, target, g_player_z, 1)) {
            g_player_y = target;
            continue;
        }
        float free_y = g_player_y, blocked_y = target;
        for (int j = 0; j < 12 && fabsf(blocked_y - free_y) > 0.0002f; ++j) {
            float mid = (free_y + blocked_y) * 0.5f;
            if (player_collision_query(g_player_x, mid, g_player_z, 1)) blocked_y = mid;
            else free_y = mid;
        }
        /* The body collision box is inset by 0.001 at both ends. */
        g_player_y = dy < 0 ? fminf(g_player_y, free_y + 0.001f)
                            : fmaxf(g_player_y, free_y - 0.001f);
        g_player_motion_y = 0;
        g_player_on_ground = g_player_server_on_ground = dy < 0;
        return;
    }
    if (dy <= 0 && player_collision_query(g_player_x, g_player_y - 0.002f, g_player_z, 1))
        g_player_on_ground = g_player_server_on_ground = 1;
}

static float player_ground_drag(void) {
    if (!g_player_on_ground) return 0.91f;
    int y = (int)floorf(g_player_y - 1.62f + 0.001f) - 1;
    int below = flat_get_block((int)floorf(g_player_x), y, (int)floorf(g_player_z));
    return block_slipperiness_for_item(below) * 0.91f;
}

typedef struct Java47AABB {
    double minx, miny, minz, maxx, maxy, maxz;
} Java47AABB;

/* Keep the protocol-47 player position in doubles, as Entity/AxisAlignedBB do
   in Java 1.8.8. Rendering and the old shared gameplay code still consume
   floats, but repeatedly rebuilding the network AABB from float eye height
   introduced small wall-edge penetrations and correction gaps. */
static double g_java47_precise_x = 0.0;
static double g_java47_precise_feet_y = 0.0;
static double g_java47_precise_z = 0.0;
static int g_java47_precise_position_valid = 0;

static void java47_player_network_position_reset(double x, double feet_y, double z) {
    g_java47_precise_x = x;
    g_java47_precise_feet_y = feet_y;
    g_java47_precise_z = z;
    g_java47_precise_position_valid = 1;
}

static void java47_player_precise_position_ensure(void) {
    double float_feet = (double)g_player_y - 1.62;
    if (!g_java47_precise_position_valid ||
        fabs((double)g_player_x - g_java47_precise_x) > 0.02 ||
        fabs(float_feet - g_java47_precise_feet_y) > 0.02 ||
        fabs((double)g_player_z - g_java47_precise_z) > 0.02) {
        java47_player_network_position_reset((double)g_player_x, float_feet, (double)g_player_z);
    }
}

static Java47AABB java47_player_box(void) {
    java47_player_precise_position_ensure();
    /* setSize(0.6F, 1.8F) stores float-derived dimensions in a double
       AxisAlignedBB. Preserve those exact values at wall boundaries. */
    const double half_width = (double)(0.6f * 0.5f);
    const double height = (double)1.8f;
    Java47AABB box = {
        g_java47_precise_x - half_width, g_java47_precise_feet_y, g_java47_precise_z - half_width,
        g_java47_precise_x + half_width, g_java47_precise_feet_y + height, g_java47_precise_z + half_width
    };
    return box;
}

static void java47_player_network_position(double *x, double *feet_y, double *z) {
    java47_player_precise_position_ensure();
    if (x) *x = g_java47_precise_x;
    if (feet_y) *feet_y = g_java47_precise_feet_y;
    if (z) *z = g_java47_precise_z;
}

static Java47AABB java47_aabb_add_coord(Java47AABB box, double dx, double dy, double dz) {
    if (dx < 0.0) box.minx += dx; else box.maxx += dx;
    if (dy < 0.0) box.miny += dy; else box.maxy += dy;
    if (dz < 0.0) box.minz += dz; else box.maxz += dz;
    return box;
}

static void java47_aabb_offset(Java47AABB *a, double dx, double dy, double dz) {
    a->minx += dx; a->maxx += dx;
    a->miny += dy; a->maxy += dy;
    a->minz += dz; a->maxz += dz;
}

static int java47_get_collision_boxes(const Java47AABB *query, FlatAABB *boxes, int max_boxes) {
    /* Expand the float lookup mask by a tiny amount so converting the precise
       double sweep to the legacy block-box collector never drops a box that
       exactly touches an edge. Actual clipping below remains strict. */
    FlatAABB q = {
        (float)(query->minx - 1.0e-7), (float)(query->miny - 1.0e-7), (float)(query->minz - 1.0e-7),
        (float)(query->maxx + 1.0e-7), (float)(query->maxy + 1.0e-7), (float)(query->maxz + 1.0e-7)
    };
    return movement_boxes(&q, boxes, max_boxes, g_ridden_boat);
}

static double java47_clip_x(const FlatAABB *b, const Java47AABB *a, double dx) {
    if (a->maxy <= (double)b->miny || a->miny >= (double)b->maxy ||
        a->maxz <= (double)b->minz || a->minz >= (double)b->maxz) return dx;
    if (dx > 0.0 && a->maxx <= (double)b->minx) {
        double v = (double)b->minx - a->maxx; if (v < dx) dx = v;
    }
    if (dx < 0.0 && a->minx >= (double)b->maxx) {
        double v = (double)b->maxx - a->minx; if (v > dx) dx = v;
    }
    return dx;
}

static double java47_clip_y(const FlatAABB *b, const Java47AABB *a, double dy) {
    if (a->maxx <= (double)b->minx || a->minx >= (double)b->maxx ||
        a->maxz <= (double)b->minz || a->minz >= (double)b->maxz) return dy;
    if (dy > 0.0 && a->maxy <= (double)b->miny) {
        double v = (double)b->miny - a->maxy; if (v < dy) dy = v;
    }
    if (dy < 0.0 && a->miny >= (double)b->maxy) {
        double v = (double)b->maxy - a->miny; if (v > dy) dy = v;
    }
    return dy;
}

static double java47_clip_z(const FlatAABB *b, const Java47AABB *a, double dz) {
    if (a->maxx <= (double)b->minx || a->minx >= (double)b->maxx ||
        a->maxy <= (double)b->miny || a->miny >= (double)b->maxy) return dz;
    if (dz > 0.0 && a->maxz <= (double)b->minz) {
        double v = (double)b->minz - a->maxz; if (v < dz) dz = v;
    }
    if (dz < 0.0 && a->minz >= (double)b->maxz) {
        double v = (double)b->maxz - a->minz; if (v > dz) dz = v;
    }
    return dz;
}

static int java47_aabb_offset_has_collision(const Java47AABB *box, double dx, double dy, double dz) {
    Java47AABB query = *box;
    java47_aabb_offset(&query, dx, dy, dz);
    FlatAABB boxes[192];
    return java47_get_collision_boxes(&query, boxes, (int)(sizeof(boxes) / sizeof(boxes[0]))) > 0;
}

static int java47_player_intersects_block(int block_id) {
    Java47AABB box = java47_player_box();
    int x0=(int)floor(box.minx),x1=(int)floor(box.maxx-1.0e-7);
    int y0=(int)floor(box.miny),y1=(int)floor(box.maxy-1.0e-7);
    int z0=(int)floor(box.minz),z1=(int)floor(box.maxz-1.0e-7);
    for(int y=y0;y<=y1;y++)for(int z=z0;z<=z1;z++)for(int x=x0;x<=x1;x++)
        if(flat_get_block(x,y,z)==block_id)return 1;
    return 0;
}

static int java47_normal_cube_at(int x, int y, int z) {
    int id = flat_get_block(x, y, z);
    if (!g_mp_connected) return block_is_normal_cube_125(id);
    return id != 0 && flat_light_opacity_for_id(id) >= 255 && flat_block_is_solid(id);
}

static int java47_open_block_space(int x, int y, int z) {
    return !java47_normal_cube_at(x, y, z) && !java47_normal_cube_at(x, y + 1, z);
}

static int java47_push_out_of_blocks_sample(double x, double y, double z) {
    int bx = (int)floor(x), by = (int)floor(y), bz = (int)floor(z);
    double local_x = x - (double)bx, local_z = z - (double)bz;
    if (java47_open_block_space(bx, by, bz)) return 0;

    int direction = -1;
    double nearest = 9999.0;
    if (java47_open_block_space(bx - 1, by, bz) && local_x < nearest) { nearest = local_x; direction = 0; }
    if (java47_open_block_space(bx + 1, by, bz) && 1.0 - local_x < nearest) { nearest = 1.0 - local_x; direction = 1; }
    if (java47_open_block_space(bx, by, bz - 1) && local_z < nearest) { nearest = local_z; direction = 4; }
    if (java47_open_block_space(bx, by, bz + 1) && 1.0 - local_z < nearest) { direction = 5; }

    if (direction == 0) g_player_motion_x = -0.1f;
    else if (direction == 1) g_player_motion_x = 0.1f;
    else if (direction == 4) g_player_motion_z = -0.1f;
    else if (direction == 5) g_player_motion_z = 0.1f;
    return 1;
}

static int java47_player_push_out_of_blocks(void) {
    java47_player_precise_position_ensure();
    int embedded=0;
    const double corner = (double)0.6f * 0.35;
    double y = g_java47_precise_feet_y + 0.5;
    embedded |= java47_push_out_of_blocks_sample(g_java47_precise_x - corner, y, g_java47_precise_z + corner);
    embedded |= java47_push_out_of_blocks_sample(g_java47_precise_x - corner, y, g_java47_precise_z - corner);
    embedded |= java47_push_out_of_blocks_sample(g_java47_precise_x + corner, y, g_java47_precise_z - corner);
    embedded |= java47_push_out_of_blocks_sample(g_java47_precise_x + corner, y, g_java47_precise_z + corner);
    /* Push probes stop 0.09 blocks inside the body. Keep clipping motion
       through the final sliver of overlap without applying another push. */
    if (!embedded && !g_mp_connected) {
        int x0=(int)floorf(g_player_x-.30f),x1=(int)ceilf(g_player_x+.30f)-1;
        int z0=(int)floorf(g_player_z-.30f),z1=(int)ceilf(g_player_z+.30f)-1;
        for (int x=x0;x<=x1;x++) for (int z=z0;z<=z1;z++)
            if (!java47_open_block_space(x,(int)floor(y),z)) return 1;
    }
    return embedded;
}

/* Port of the collision order and both step candidates in 1.8.8
   Entity.moveEntity, using double precision for the protocol-owned player. */
static void java47_player_move_entity(float move_x, float move_y, float move_z,
                                      int sneaking, int was_on_ground) {
    Java47AABB box = java47_player_box();
    double x=(double)move_x,y=(double)move_y,z=(double)move_z;
    double original_x=x,original_y=y,original_z=z;

    flat_world_map_enter();

    if (was_on_ground && sneaking) {
        const double edge_step=0.05;
        while(x!=0.0&&!java47_aabb_offset_has_collision(&box,x,-1.0,0.0)){
            if(x<edge_step&&x>=-edge_step)x=0.0;else x+=x>0.0?-edge_step:edge_step;
            original_x=x;
        }
        while(z!=0.0&&!java47_aabb_offset_has_collision(&box,0.0,-1.0,z)){
            if(z<edge_step&&z>=-edge_step)z=0.0;else z+=z>0.0?-edge_step:edge_step;
            original_z=z;
        }
        while(x!=0.0&&z!=0.0&&!java47_aabb_offset_has_collision(&box,x,-1.0,z)){
            if(x<edge_step&&x>=-edge_step)x=0.0;else x+=x>0.0?-edge_step:edge_step;
            if(z<edge_step&&z>=-edge_step)z=0.0;else z+=z>0.0?-edge_step:edge_step;
            original_x=x;original_z=z;
        }
    }

    Java47AABB start_box=box;
    Java47AABB sweep=java47_aabb_add_coord(box,x,y,z);
    FlatAABB boxes[192];
    int count=java47_get_collision_boxes(&sweep,boxes,(int)(sizeof(boxes)/sizeof(boxes[0])));

    for(int i=0;i<count;i++)y=java47_clip_y(&boxes[i],&box,y);
    java47_aabb_offset(&box,0.0,y,0.0);
    int may_step=was_on_ground||(original_y!=y&&original_y<0.0);
    for(int i=0;i<count;i++)x=java47_clip_x(&boxes[i],&box,x);
    java47_aabb_offset(&box,x,0.0,0.0);
    for(int i=0;i<count;i++)z=java47_clip_z(&boxes[i],&box,z);
    java47_aabb_offset(&box,0.0,0.0,z);

    if(may_step&&(original_x!=x||original_z!=z)){
        double clipped_x=x,clipped_y=y,clipped_z=z;
        Java47AABB clipped_box=box;
        double step_y = g_mp_join_backend == PEX_MP_JOIN_BACKEND_JAVA_PROTOCOL_47JE ? 0.6f : 0.5f;
        Java47AABB step_sweep=java47_aabb_add_coord(start_box,original_x,step_y,original_z);
        FlatAABB step_boxes[192];
        int step_count=java47_get_collision_boxes(&step_sweep,step_boxes,(int)(sizeof(step_boxes)/sizeof(step_boxes[0])));

        Java47AABB path_a=start_box;
        Java47AABB horizontal_a=java47_aabb_add_coord(path_a,original_x,0.0,original_z);
        double rise_a=step_y;
        for(int i=0;i<step_count;i++)rise_a=java47_clip_y(&step_boxes[i],&horizontal_a,rise_a);
        java47_aabb_offset(&path_a,0.0,rise_a,0.0);
        double ax=original_x;
        for(int i=0;i<step_count;i++)ax=java47_clip_x(&step_boxes[i],&path_a,ax);
        java47_aabb_offset(&path_a,ax,0.0,0.0);
        double az=original_z;
        for(int i=0;i<step_count;i++)az=java47_clip_z(&step_boxes[i],&path_a,az);
        java47_aabb_offset(&path_a,0.0,0.0,az);

        Java47AABB path_b=start_box;
        double rise_b=step_y;
        for(int i=0;i<step_count;i++)rise_b=java47_clip_y(&step_boxes[i],&path_b,rise_b);
        java47_aabb_offset(&path_b,0.0,rise_b,0.0);
        double bx=original_x;
        for(int i=0;i<step_count;i++)bx=java47_clip_x(&step_boxes[i],&path_b,bx);
        java47_aabb_offset(&path_b,bx,0.0,0.0);
        double bz=original_z;
        for(int i=0;i<step_count;i++)bz=java47_clip_z(&step_boxes[i],&path_b,bz);
        java47_aabb_offset(&path_b,0.0,0.0,bz);

        if(ax*ax+az*az>bx*bx+bz*bz){box=path_a;x=ax;z=az;y=-rise_a;}
        else {box=path_b;x=bx;z=bz;y=-rise_b;}
        for(int i=0;i<step_count;i++)y=java47_clip_y(&step_boxes[i],&box,y);
        java47_aabb_offset(&box,0.0,y,0.0);

        if(clipped_x*clipped_x+clipped_z*clipped_z>=x*x+z*z){
            box=clipped_box;x=clipped_x;y=clipped_y;z=clipped_z;
        }
    }

    flat_world_map_leave();

    g_java47_precise_x=(box.minx+box.maxx)*0.5;
    g_java47_precise_feet_y=box.miny;
    g_java47_precise_z=(box.minz+box.maxz)*0.5;
    g_java47_precise_position_valid=1;
    g_player_x=(float)g_java47_precise_x;
    g_player_y=(float)(g_java47_precise_feet_y+1.62);
    g_player_z=(float)g_java47_precise_z;
    g_player_collided_horiz=(original_x!=x||original_z!=z);
    g_player_on_ground=(original_y!=y&&original_y<0.0)?1:0;
    g_player_server_on_ground=g_player_on_ground;
    if(original_x!=x)g_player_motion_x=0.0f;
    if(original_y!=y)g_player_motion_y=0.0f;
    if(original_z!=z)g_player_motion_z=0.0f;
}


/* acq.a_ checks the post-drag horizontal offset and the pre-move
   height. nn.e rejects both solid collisions and any liquid cell. */
static void finish_fluid_travel(double start_feet, float drag) {
    g_player_motion_x *= drag;
    g_player_motion_y = g_player_motion_y * drag - .02f;
    g_player_motion_z *= drag;
    if (!g_player_collided_horiz) return;
    Java47AABB box = java47_player_box();
    java47_aabb_offset(&box, g_player_motion_x,
                       start_feet + .6f + g_player_motion_y - box.miny, g_player_motion_z);
    FlatAABB obstacles[192];
    int n = java47_get_collision_boxes(&box, obstacles, 192);
    for (int i = 0; i < n; ++i) {
        FlatAABB b = obstacles[i];
        if (b.maxx > box.minx && b.minx < box.maxx && b.maxy > box.miny &&
            b.miny < box.maxy && b.maxz > box.minz && b.minz < box.maxz) return;
    }
    for (int x = (int)floor(box.minx); x <= (int)floor(box.maxx); ++x)
        for (int y = (int)floor(box.miny); y <= (int)floor(box.maxy); ++y)
            for (int z = (int)floor(box.minz); z <= (int)floor(box.maxz); ++z)
                if (block_is_liquid(flat_get_block(x,y,z))) return;
    g_player_motion_y = .30f;
}

/* Async tick context flags are defined before ingame_tick() because the
   synchronous function checks whether it is currently running on the tick
   worker. */
static PEX_THREAD_LOCAL int g_ingame_tick_async_worker_context = 0;
static volatile int g_ingame_tick_async_needs_main_pump = 0;

#define PEX_ASYNC_INGAME_TICK 0

#if PEX_ASYNC_INGAME_TICK
static CRITICAL_SECTION g_ingame_tick_async_cs;
static HANDLE g_ingame_tick_async_thread = NULL;
static int g_ingame_tick_async_initialized = 0;
static volatile LONG g_ingame_tick_async_stop = 0;
static int g_ingame_tick_async_busy_flag = 0;
static int g_ingame_tick_async_failed = 0;
static int g_ingame_tick_async_completed = 0;
/* Time of the simulated tick boundary represented by the newest published
   prev/current player pair.  This is intentionally NOT tick-completion time:
   completion time varies with chunk/lighting/entity work, and using it as the
   render clock makes walking hold, then burst, on every platform where ticks
   take a non-zero or variable amount of time. */
static double g_ingame_tick_async_last_completed_time = 0.0;
#endif

static void player_render_capture_current(PexPlayerRenderState *s) {
    if (!s) return;
    s->x = g_player_x;
    s->y = g_player_y;
    s->z = g_player_z;
    s->prev_x = g_player_prev_x;
    s->prev_y = g_player_prev_y;
    s->view_drop=g_view_drop; s->prev_view_drop=g_prev_view_drop;
    s->prev_z = g_player_prev_z;
    s->yaw = g_player_yaw;
    s->pitch = g_player_pitch;
    s->prev_yaw = g_player_prev_yaw;
    s->prev_pitch = g_player_prev_pitch;
    s->distance_walked = g_distance_walked;
    s->prev_distance_walked = g_prev_distance_walked;
    s->limb_swing = g_limb_swing;
    s->prev_limb_swing = g_prev_limb_swing;
    s->limb_swing_amount = g_limb_swing_amount;
    s->prev_limb_swing_amount = g_prev_limb_swing_amount;
    s->camera_yaw = g_camera_yaw;
    s->prev_camera_yaw = g_prev_camera_yaw;
    s->camera_pitch = g_camera_pitch;
    s->prev_camera_pitch = g_prev_camera_pitch;
    s->render_arm_yaw = g_render_arm_yaw;
    s->prev_render_arm_yaw = g_prev_render_arm_yaw;
    s->render_arm_pitch = g_render_arm_pitch;
    s->prev_render_arm_pitch = g_prev_render_arm_pitch;
    /* Publish both poses at one simulation boundary. The worker may
       already be moving the live hull while this frame is drawn. */
    s->riding_boat = g_ridden_boat ? (int)(g_ridden_boat-g_vehicles)+1 : 0;
    s->ridden_hull = g_ridden_boat ? *g_ridden_boat : (FlatVehicle){0};
    s->dead = g_player_dead;
    s->death_time = g_player_death_time;
    s->hurt_time = g_player_hurt_time;
    s->max_hurt_time = g_player_max_hurt_time;
    s->attacked_at_yaw = g_player_attacked_at_yaw;
    s->ingame_ticks = g_ingame_ticks;
}

static void player_render_publish_after_tick(void) {
#if PEX_ASYNC_INGAME_TICK
    /* The async worker publishes player snapshot and tick-boundary timestamp
       together after ingame_tick() returns.  Publishing the snapshot here first
       would allow one render frame to see new position with the old partial
       clock, which looks exactly like a walking micro-stutter. */
    if (g_ingame_tick_async_worker_context) return;
#endif
    PexPlayerRenderState s;
    player_render_capture_current(&s);
    g_player_render_published = s;
    g_player_render_frame = s;
    g_player_render_published_valid = 1;
}

static void player_render_overlay_live_look(PexPlayerRenderState *s) {
    if (!s) return;
    /* Mouse/touch/gamepad look is render-rate input.  Keep it live so fixing the
       worker position snapshot does not make camera rotation fall back to 20 Hz. */
    s->yaw = g_player_yaw;
    s->pitch = g_player_pitch;
    s->prev_yaw = g_player_prev_yaw;
    s->prev_pitch = g_player_prev_pitch;
}

static void player_render_begin_frame(void) {
    /* A new frame refreshes the crosshair target for held mining. */
    g_entity_hit_this_frame = 0;
    if (world_quit_is_active() || g_screen == SCREEN_SAVING_QUIT) return;
#if PEX_ASYNC_INGAME_TICK
    if (g_player_render_frame_from_async_partial) {
        g_player_render_frame_from_async_partial = 0;
        player_render_overlay_live_look(&g_player_render_frame);
        return;
    }
    if (g_ingame_tick_async_initialized && g_ingame_tick_async_thread &&
        !g_ingame_tick_async_failed && !g_mp_connected && !pex_net_is_connecting()) {
        int valid = 0;
        EnterCriticalSection(&g_ingame_tick_async_cs);
        valid = g_player_render_published_valid;
        if (valid) g_player_render_frame = g_player_render_published;
        LeaveCriticalSection(&g_ingame_tick_async_cs);
        if (valid) {
            player_render_overlay_live_look(&g_player_render_frame);
            return;
        }
    }
#endif
    player_render_capture_current(&g_player_render_frame);
}

static void player_set_sprinting_125(int sprinting) {
    sprinting = sprinting ? 1 : 0;
    if (g_player_sprinting == sprinting) {
        if (sprinting && g_sprinting_ticks_left <= 0) g_sprinting_ticks_left = 600;
        return;
    }
    g_player_sprinting = sprinting;
    g_sprinting_ticks_left = sprinting ? 600 : 0;
}

static int player_can_sprint_125(void) {
    return g_player_food_level > 6 || (g_mp_connected && player_is_creative());
}

static int player_is_using_bow_125(void) {
    return g_bow_item_in_use;
}

static int player_bow_use_duration_125(void) {
    return g_bow_item_in_use ? g_bow_use_ticks : 0;
}

static float player_fov_target_multiplier_125(void) {
    /* EntityPlayerSP.getFOVMultiplier(): flying widens by 1.1 and sprinting
       comes from landMovementFactor/speedOnGround = 1.3. */
    float m = 1.0f;
    if (g_creative_flying) m *= 1.1f;
    float speed_ratio = g_player_sprinting ? 1.3f : 1.0f;
    m *= (speed_ratio + 1.0f) * 0.5f;
    if (player_is_using_bow_125()) {
        float draw = (float)player_bow_use_duration_125() / 20.0f;
        if (draw > 1.0f) draw = 1.0f;
        else draw *= draw;
        m *= 1.0f - draw * 0.15f;
    }
    return m;
}

static float player_fov_multiplier_125(void) {
    /* EntityRenderer interpolates fovModifierHandPrev -> fovModifierHand. */
    float partial = g_frame_partial;
    if (partial < 0.0f) partial = 0.0f;
    if (partial > 1.0f) partial = 1.0f;
    return g_prev_fov_modifier_hand + (g_fov_modifier_hand - g_prev_fov_modifier_hand) * partial;
}

static void pex_update_time_light_bucket(void) {
    int sub = flat_skylight_subtracted();
    g_prof_skylight_subtracted_last = sub;
}

static void player_tick_air(void) {
    if (!flat_player_head_in_water() || player_is_creative() ||
        player_has_potion(PEX_POTION_WATER_BREATHING)) {
        g_player_air = 300;
        return;
    }
    int level = item_stack_enchant_level_125(&g_armor_inventory[3], PEX_ENCHANT_RESPIRATION);
    if (level && rand() % (level + 1)) return;
    if (--g_player_air > -20) return;
    g_player_air = 0;
    for (int i = 0; i < 8; ++i) {
        float x = g_player_x + pex_rand_float01() - pex_rand_float01();
        float y = g_player_y + pex_rand_float01() - pex_rand_float01();
        float z = g_player_z + pex_rand_float01() - pex_rand_float01();
        add_bubble_particle(x,y,z,g_player_motion_x,g_player_motion_y,g_player_motion_z);
    }
    (void)player_attack_entity_from(pex_damage_source_simple(PEX_DAMAGE_DROWN), 2);
}

static int player_touches_block(int id) {
    return entity_block_contacts(g_player_x,g_player_y-1.62f,g_player_z,.3f,1.8f,id)>0;
}

static int player_tick_fire(int in_water) {
    int contact=player_touches_block(BLOCK_FIRE);
    int wet=in_water || ((contact || g_player_fire_ticks>0) &&
        fire_rain_at((int)floorf(g_player_x),(int)floorf(g_player_y),(int)floorf(g_player_z)));
    if (wet && g_player_fire_ticks > 0) {
        pex_sound_play("random.fizz", 0.7f, 1.6f + (pex_rand_float01() - pex_rand_float01()) * 0.4f);
        g_player_fire_ticks = 0;
    }
    if (g_player_fire_ticks > 0) {
        if ((g_player_fire_ticks % 20) == 0)
            (void)player_attack_entity_from(pex_damage_source_simple(PEX_DAMAGE_ON_FIRE), 1);
        if (g_player_dead) return wet;
        --g_player_fire_ticks;
    }
    if (contact) {
        if (!wet && !player_is_creative())
            g_player_fire_ticks = g_player_fire_ticks>0 ? g_player_fire_ticks+1 : 160;
        (void)player_attack_entity_from(pex_damage_source_simple(PEX_DAMAGE_IN_FIRE), 1);
        if (g_player_dead) return wet;
    }
    return wet;
}

static int player_near_boat(void) {
    if (g_mp_connected) return 0;
    for (int i=0;i<MAX_VEHICLE_ENTITIES;++i) {
        FlatVehicle *v=&g_vehicles[i];
        if (v->active && v->type==FLAT_VEHICLE_BOAT &&
            fabsf(v->x-g_player_x)<1.1f+fabsf(g_player_motion_x) &&
            fabsf(v->z-g_player_z)<1.1f+fabsf(g_player_motion_z) &&
            fabsf(v->y-g_player_y)<2.f+fabsf(g_player_motion_y)) return 1;
    }
    return 0;
}

/* Apply the hull turn after computing this tick's movement from the
   rider's view. The remaining turn carries over even if the hull stops. */
static void follow_boat_turn(const FlatVehicle *v) {
    double pending = g_boat_rider_yaw_pending + (v->yaw - v->prev_yaw);
    pending -= 360.0 * floor((pending + 180.0) / 360.0);
    double step = fmax(-10.0, fmin(10.0, pending * .5));
    g_boat_rider_yaw_pending = pending - step;
    g_player_yaw = (float)(g_player_yaw + step);
}

static void travel_boat_rider(float strafe,float forward,int water,int lava) {
    float a=g_player_yaw*(float)M_PI/180.f;
    float drag=water ? .8f : lava ? .5f : .91f;
    float gain=.02f/fmaxf(1.f,hypotf(strafe,forward));
    g_player_motion_x=(g_player_motion_x+(strafe*cosf(a)-forward*sinf(a))*gain)*drag;
    g_player_motion_z=(g_player_motion_z+(forward*cosf(a)+strafe*sinf(a))*gain)*drag;
    g_player_motion_y=0;
    seat_boat_rider(g_ridden_boat);
    g_camera_yaw=g_camera_pitch=g_limb_swing_amount=0;
}

static void player_tick_suffocation(void) {
    /* Let normal hurt resistance throttle repeated one-point hits. */
    if (!g_mp_connected && g_ingame_ticks>=g_stream_suffocation_grace_until_tick &&
        !stream_generation_near_player_pending(1) && flat_player_suffocation_block())
        (void)player_attack_entity_from(pex_damage_source_simple(PEX_DAMAGE_IN_WALL),1);
}

static void ingame_tick(void) {
    player_capabilities_apply_game_mode();
    double prof_ingame_start = profile_begin();
    double prof_part = 0.0;
    int input_active = (g_screen == SCREEN_INGAME && !g_player_dead);

    g_ingame_ticks++;
    tick_local_weather();
    chest_tick_lids();
    if (!(g_mp_connected && pex_java47_is_playing() && !pex_java47_daylight_cycle_enabled())) g_world_time++;
    pex_stats_tick();
    prof_part = profile_begin();
    pex_update_time_light_bucket();
    profile_add_time(PROF_DAYLIGHT_MESH, prof_part);
    if (g_hearts_life > 0) g_hearts_life--;
    if (g_save_message_ticks > 0) g_save_message_ticks--;
    if (g_record_playing_up_for > 0) g_record_playing_up_for--;
    for (int i = 0; i < g_chat_count; i++) g_chat_lines[i].age++;
    prof_part = profile_begin();
    inventory_tick();
    update_equipped_item();
    profile_add_time(PROF_INVENTORY, prof_part);
    prof_part = profile_begin();
    furnace_tick_all();
    brewing_tick_all();
    profile_add_time(PROF_FURNACE, prof_part);
    if (g_player_hurt_time > 0) g_player_hurt_time--;
    prof_part = profile_begin();
    update_dropped_items();
    if (g_screen==SCREEN_WORKBENCH && g_enchant.active) enchant_tick();
    update_vehicles();
    update_projectiles();
    update_xp_orbs();
    profile_add_time(PROF_DROPS, prof_part);
    prof_part = profile_begin();
    update_passive_mobs();
    profile_add_time(PROF_ENTITY_PASSIVE_MOBS, prof_part);
    prof_part = profile_begin();
    update_dig_particles();
    update_portal_ambient_effects();
    profile_add_time(PROF_PARTICLES, prof_part);
    if (!g_mp_connected) {
        prof_part = profile_begin();
        update_falling_blocks();
        profile_add_time(PROF_FALLING, prof_part);
        prof_part = profile_begin();
#if defined(PEX_PLATFORM_ANDROID) || defined(PEX_PLATFORM_ANDROID_TV) || defined(PEX_PLATFORM_PSP) || defined(PEX_PLATFORM_WII) || defined(PEX_PLATFORM_WASM)
        update_infinite_world_streaming();
        flat_flush_pending_lighting();
#else
        world_stream_service_ensure();
#endif
        profile_add_time(PROF_WORLD_STREAM, prof_part);
        prof_part = profile_begin();
        update_fire();
        update_circuits();
        update_dispensers();
        update_liquids();
        profile_add_time(PROF_LIQUIDS, prof_part);
        dimension_tick_portal_collision();
        if (g_dimension_request) return;
    }
    prof_part = profile_begin();
    update_buttons_and_plates();
    profile_add_time(PROF_BUTTONS, prof_part);
    double prof_player_logic_start = profile_begin();

    if (g_player_dead) {
        g_player_death_time++;
        if (!g_local_autosave_paused && g_loaded_world_dir[0] && g_save_dirty &&
            (g_ingame_ticks - g_last_autosave_tick) >= AUTOSAVE_INTERVAL_TICKS) {
            if (!g_mp_connected) save_current_world_state();
        }
        if (g_mp_connected) pex_net_send_player_state();
        player_render_publish_after_tick();
        profile_add_time(PROF_PLAYER_LOGIC, prof_player_logic_start);
        profile_add_time(PROF_INGAME_TOTAL, prof_ingame_start);
        return;
    }

#if defined(PEX_PLATFORM_PSP)
    if (!psp_player_terrain_ready_or_hold()) {
        player_render_publish_after_tick();
        profile_add_time(PROF_PLAYER_LOGIC, prof_player_logic_start);
        profile_add_time(PROF_INGAME_TOTAL, prof_ingame_start);
        return;
    }
#endif

    if (g_right_click_delay_timer > 0) {
        if (g_right_click_delay_just_set) g_right_click_delay_just_set = 0;
        else g_right_click_delay_timer--;
    }
    if (g_left_click_counter > 0) {
        if (g_left_click_counter_just_set) g_left_click_counter_just_set = 0;
        else g_left_click_counter--;
    }
    g_break_swing_holding = 0;
    g_prev_hand_swing = g_hand_swing;
    if (g_sleep_ticks) {
        if (!bed_is_intact(g_sleep_bed) || g_player_hurt_time || g_player_dead) bed_wake(0);
        else if (++g_sleep_ticks >= 101) bed_wake(1);
        return;
    }
    if (input_active) {
        g_right_use_button_down = key_down_vk(VK_RBUTTON);
        /* Minecraft.runTick repeats use every four ticks while the key is
           held, but not while eating, drawing a bow, or blocking. */
        if (g_right_use_button_down && g_right_click_delay_timer == 0 && !player_is_using_item_125())
            ingame_right_click();
        if (g_left_click_counter <= 0 && !player_is_using_item_125()) update_breaking();
        else reset_breaking_state();
        /* A held-use repeat can set the timer from inside this tick.  Its four
           full following ticks begin on the next tick, so do not carry the
           event-edge protection flag forward. */
        g_right_click_delay_just_set = 0;
    } else {
        g_right_use_button_down = 0;
        reset_breaking_state();
        g_block_hit_delay = 0;
    }

    advance_hand_swing();

    player_potion_update_tick();
    update_held_map_item_tick();
    update_bow_item_use_tick();
    update_sword_item_use_tick();
    update_food_use_tick();

    g_player_prev_x = g_player_x;
    g_player_prev_y = g_player_y;
    tick_view_drop();
    g_player_prev_z = g_player_z;
    g_player_prev_yaw = g_player_yaw;
    g_player_prev_pitch = g_player_pitch;
    g_prev_distance_walked = g_distance_walked;
    g_prev_limb_swing = g_limb_swing;
    g_prev_limb_swing_amount = g_limb_swing_amount;
    g_prev_camera_yaw = g_camera_yaw;
    g_prev_camera_pitch = g_camera_pitch;
    g_prev_render_arm_yaw = g_render_arm_yaw;
    g_prev_render_arm_pitch = g_render_arm_pitch;

    /* nn.O clears last tick's rider motion before water acceleration. */
    if (g_ridden_boat) g_player_motion_x=g_player_motion_y=g_player_motion_z=0;
    int wet=0;
    int in_water = flat_player_in_water();
    int in_lava = flat_player_in_lava();
    if (!g_mp_connected) {
        player_tick_suffocation();
        if (g_player_dead) return;
        player_tick_air();
        if (g_player_dead) return;
    }
    int leaving_water = !in_water && g_player_was_in_water && !in_lava;
    if (in_water && !g_player_was_in_water) {
        spawn_water_entry_particles(g_player_x, g_player_y - 1.62f, g_player_z, g_player_motion_x, g_player_motion_y, g_player_motion_z, .6f);
        pex_sound_play("random.splash", pex_splash_volume(g_player_motion_x, g_player_motion_y, g_player_motion_z),
                       1.0f + (pex_rand_float01() - pex_rand_float01()) * 0.4f);
    }
    g_player_was_in_water = in_water;
    if (!g_mp_connected) {
        wet=player_tick_fire(in_water);
        if (g_player_dead) return;
    }
    int in_ladder = !in_water && flat_player_in_ladder();
    if (in_water || in_lava || in_ladder) {
        g_player_fall_distance = 0.0f;
        if (in_water && !g_creative_flying) player_fluid_contact(1, 1);
        if (in_lava && !g_mp_connected) {
            (void)player_attack_entity_from(pex_damage_source_simple(PEX_DAMAGE_LAVA), 4);
            if (g_player_dead) return;
            if (!wet && !player_is_creative() && g_player_fire_ticks < 300) g_player_fire_ticks = 300;
        }
    }

    if (g_sprinting_ticks_left > 0) {
        g_sprinting_ticks_left--;
        if (g_sprinting_ticks_left == 0) player_set_sprinting_125(0);
    }
    if (g_sprint_toggle_timer > 0) g_sprint_toggle_timer--;

    int embedded=0;
    /* EntityLivingBase.onLivingUpdate clears tiny residual velocity before
       reading movement input. Leaving sub-0.005 drift alive changes both the
       position threshold cadence and the horizontal deltas seen by movement
       checks. */
    if (g_mp_join_backend == PEX_MP_JOIN_BACKEND_JAVA_PROTOCOL_47JE) {
        if (fabsf(g_player_motion_x) < 0.005f) g_player_motion_x = 0.0f;
        if (fabsf(g_player_motion_y) < 0.005f) g_player_motion_y = 0.0f;
        if (fabsf(g_player_motion_z) < 0.005f) g_player_motion_z = 0.0f;
        /* EntityPlayerSP runs its four-corner pushOutOfBlocks check before
           sprint/jump travel. This is velocity-only; it never teleports or
           quantizes the player like the old PexCraft correction did. */
        java47_player_push_out_of_blocks();
    } else {
        /* Keep sub-float position between swim ticks, including at banks.
           Invalidate immediately on external moves or when leaving water. */
        if ((!in_water && !leaving_water) || g_player_x != (float)g_java47_precise_x ||
            g_player_y != (float)(g_java47_precise_feet_y + 1.62) ||
            g_player_z != (float)g_java47_precise_z)
            g_java47_precise_position_valid = 0;
    }

    if (!g_mp_connected && !g_ridden_boat && !g_sleep_ticks &&
        g_mp_join_backend!=PEX_MP_JOIN_BACKEND_JAVA_PROTOCOL_47JE &&
        !g_stream_remap_in_progress && !stream_generation_near_player_pending(1))
        embedded=java47_player_push_out_of_blocks();

    float strafe = 0.0f;
    float forward = 0.0f;
    float raw_forward_input = 0.0f;
    int jumping = 0;
    int sneaking = 0;
    int sprint_key_down = 0;
    int forward_for_sprint = 0;
    int using_item = player_is_using_item_125();
    if (input_active) {
        if (key_down_vk(g_opts.keys[0])) { forward += 1.0f; raw_forward_input += 1.0f; }
        if (key_down_vk(g_opts.keys[2])) { forward -= 1.0f; raw_forward_input -= 1.0f; }
        if (key_down_vk(g_opts.keys[1])) strafe += 1.0f;
        if (key_down_vk(g_opts.keys[3])) strafe -= 1.0f;
        jumping = key_down_vk(g_opts.keys[4]);
        sneaking = key_down_vk(g_opts.keys[5]);
        sprint_key_down = key_down_vk(g_opts.keys[PEX_KEY_SPRINT]);
        forward_for_sprint = (raw_forward_input >= 0.8f) ? 1 : 0;

        /* Keep Java 1.2.5's double-tap-forward sprint, and also expose the
           protocol-47-era sprint key in the same legacy controls screen.  The
           bound key defaults to LWJGL key 29 (left Control), matching 1.8.8.
           A held sprint key can start sprinting whenever forward input and the
           normal food/item/sneak gates permit it; releasing the key does not
           cancel an already-started sprint, matching EntityPlayerSP 1.8.8. */
        int can_start_sprint = !g_player_sprinting && forward_for_sprint &&
            player_can_sprint_125() && !sneaking && !using_item &&
            (g_mp_connected || !player_has_potion(PEX_POTION_BLINDNESS));
        if (can_start_sprint && g_player_on_ground && !g_prev_sprint_forward) {
            if (g_sprint_toggle_timer == 0 && !sprint_key_down) {
                g_sprint_toggle_timer = 7;
            } else {
                player_set_sprinting_125(1);
                g_sprint_toggle_timer = 0;
            }
        }
        if (can_start_sprint && sprint_key_down && !g_player_sprinting) {
            player_set_sprinting_125(1);
            g_sprint_toggle_timer = 0;
        }
        if (sneaking) {
            g_sprint_toggle_timer = 0;
            strafe *= 0.3f;
            forward *= 0.3f;
        }
        /* EntityPlayerSP applies the same 20% movement multiplier to every
           active item use, including a blocking sword, and clears sprint
           activation while the item remains in use. */
        if (using_item) {
            g_sprint_toggle_timer = 0;
            strafe *= 0.2f;
            forward *= 0.2f;
        }
        if (g_player_sprinting && (sneaking || using_item || !forward_for_sprint || g_player_collided_horiz || !player_can_sprint_125())) {
            player_set_sprinting_125(0);
        }
    } else {
        player_set_sprinting_125(0);
        g_sprint_toggle_timer = 0;
        g_prev_sprint_forward = 0;
    }

    if (!player_is_creative() || g_ridden_boat) {
        g_creative_flying = 0;
        g_creative_fly_toggle_timer = 0;
    } else {
        /* Java EntityPlayerSP: double-tap jump within 7 ticks toggles
           capabilities.isFlying; while flying, sneak moves down and jump moves up. */
        if (g_creative_fly_toggle_timer > 0) g_creative_fly_toggle_timer--;
        if (!g_prev_jump_down && jumping) {
            if (g_creative_fly_toggle_timer == 0) {
                g_creative_fly_toggle_timer = 7;
            } else {
                g_creative_flying = !g_creative_flying;
                g_creative_fly_toggle_timer = 0;
                g_player_fall_distance = 0.0f;
            }
        }
        if (g_creative_flying) {
            if (sneaking) g_player_motion_y -= 0.15f;
            if (jumping)  g_player_motion_y += 0.15f;
            g_player_fall_distance = 0.0f;
        }
    }
    g_prev_jump_down = jumping;

    g_prev_fov_modifier_hand = g_fov_modifier_hand;
    g_fov_modifier_hand += (player_fov_target_multiplier_125() - g_fov_modifier_hand) * 0.5f;

    int normal_jump = jumping && !(player_is_creative() && g_creative_flying);
    if (!normal_jump) g_jump_ticks = 0;
    else if (g_jump_ticks > 0) --g_jump_ticks;

    int swimming = (in_water || in_lava) && !g_creative_flying;

    if (g_ridden_boat) {
        travel_boat_rider(strafe*.98f,forward*.98f,in_water,in_lava);
        goto finish_player_travel;
    }
    if (normal_jump && (in_water || in_lava)) {
        g_player_motion_y += 0.04f;
    } else if (normal_jump && g_player_on_ground && g_jump_ticks == 0) {
        pex_stats_add_general(PEX_STAT_JUMPS, 1);
        g_player_motion_y = 0.42f;
        g_jump_ticks = 10;
        if (player_has_potion(PEX_POTION_JUMP)) g_player_motion_y += 0.10f * (float)(player_potion_amplifier(PEX_POTION_JUMP) + 1);
        if (g_player_sprinting) {
            float yaw_rad = g_player_yaw * (float)M_PI / 180.0f;
            g_player_motion_x -= sinf(yaw_rad) * 0.20f;
            g_player_motion_z += cosf(yaw_rad) * 0.20f;
        }
        /* Vanilla jump() sets motionY/isAirBorne but leaves onGround true
           until moveEntity resolves the jump.  Keeping it true here is
           important: the jump tick still receives ground acceleration and
           ground slipperiness before the vertical move makes the player
           airborne. */
        player_add_exhaustion(g_player_sprinting ? 0.8f : 0.2f);
    }

    /* Use the same support block for acceleration and drag through takeoff. */
    float ground_drag = player_ground_drag();

    /* Living input is damped before the flight acceleration override. */
    strafe *= 0.98f;
    forward *= 0.98f;

    float input_len = sqrtf(strafe * strafe + forward * forward);
    if (input_len >= 0.01f) {
        if (input_len < 1.0f) input_len = 1.0f;
        float accel = g_creative_flying ? 0.05f : (in_water ? 0.02f : (in_lava ? 0.02f : (g_player_on_ground ? 0.1f : 0.02f)));
        if (g_player_on_ground && !g_creative_flying && !in_water && !in_lava)
            accel *= 0.16277136f / (ground_drag * ground_drag * ground_drag);
        if (g_player_sprinting && !g_creative_flying && !in_water && !in_lava) accel *= 1.3f;
        if (!g_creative_flying && !in_water && !in_lava) {
            if (g_mp_join_backend == PEX_MP_JOIN_BACKEND_JAVA_PROTOCOL_47JE) {
                /* In 1.8.8 generic.movementSpeed and speed/slowness affect the
                   ground movement factor. Air control stays at jumpMovementFactor
                   (0.02, or 0.026 while sprinting). Applying potion multipliers
                   again in mid-air makes hop/sprint deltas fail strict checks. */
                if (g_player_on_ground) {
                    accel *= pex_java47_movement_speed_scale();
                    if (player_has_potion(PEX_POTION_SPEED)) accel *= 1.0f + 0.20f * (float)(player_potion_amplifier(PEX_POTION_SPEED) + 1);
                    if (player_has_potion(PEX_POTION_SLOWNESS)) accel *= 1.0f - 0.15f * (float)(player_potion_amplifier(PEX_POTION_SLOWNESS) + 1);
                }
            } else {
                if (player_has_potion(PEX_POTION_SPEED)) accel *= 1.0f + 0.20f * (float)(player_potion_amplifier(PEX_POTION_SPEED) + 1);
                if (player_has_potion(PEX_POTION_SLOWNESS)) accel *= 1.0f - 0.15f * (float)(player_potion_amplifier(PEX_POTION_SLOWNESS) + 1);
            }
            if (accel < 0.002f) accel = 0.002f;
        }
        strafe = strafe * accel / input_len;
        forward = forward * accel / input_len;
        float yaw_rad = g_player_yaw * (float)M_PI / 180.0f;
        float sy = sinf(yaw_rad);
        float cy = cosf(yaw_rad);
        g_player_motion_x += strafe * cy - forward * sy;
        g_player_motion_z += forward * cy + strafe * sy;
    }

    /* Preserve the full first airborne displacement when leaving water. */
    int delayed_gravity = !g_creative_flying && !in_water && !in_lava;
    if (in_ladder && !g_creative_flying) {
        g_player_motion_x = fmaxf(-.15f, fminf(.15f, g_player_motion_x));
        g_player_motion_z = fmaxf(-.15f, fminf(.15f, g_player_motion_z));
        g_player_motion_y = fmaxf(sneaking ? 0.f : -.15f, g_player_motion_y);
    }

    if (g_mp_join_backend != PEX_MP_JOIN_BACKEND_JAVA_PROTOCOL_47JE &&
        !swimming && !g_creative_flying && input_active && sneaking && g_player_on_ground) {
        const float step = 0.05f;
        while (fabsf(g_player_motion_x) > 0.00001f &&
               !flat_player_has_sneak_support(g_player_x + g_player_motion_x, g_player_y, g_player_z)) {
            if (fabsf(g_player_motion_x) <= step) g_player_motion_x = 0.0f;
            else g_player_motion_x += (g_player_motion_x > 0.0f) ? -step : step;
        }
        while (fabsf(g_player_motion_z) > 0.00001f &&
               !flat_player_has_sneak_support(g_player_x, g_player_y, g_player_z + g_player_motion_z)) {
            if (fabsf(g_player_motion_z) <= step) g_player_motion_z = 0.0f;
            else g_player_motion_z += (g_player_motion_z > 0.0f) ? -step : step;
        }
        while (g_player_motion_x && g_player_motion_z &&
               !flat_player_has_sneak_support(g_player_x+g_player_motion_x,g_player_y,g_player_z+g_player_motion_z)) {
            g_player_motion_x -= copysignf(fminf(step,fabsf(g_player_motion_x)),g_player_motion_x);
            g_player_motion_z -= copysignf(fminf(step,fabsf(g_player_motion_z)),g_player_motion_z);
        }
    }

    int was_on_ground = g_player_on_ground;
    double start_feet = swimming ? java47_player_box().miny : 0;

    if (g_mp_join_backend == PEX_MP_JOIN_BACKEND_JAVA_PROTOCOL_47JE) {
        int java_in_web = java47_player_intersects_block(BLOCK_WEB);
        if (java_in_web) {
            /* Entity.moveEntity consumes a web flag by scaling this tick's
               displacement, then zeroing motion before gravity/drag. */
            g_player_motion_x *= 0.25f;
            g_player_motion_y *= 0.05000000074505806f;
            g_player_motion_z *= 0.25f;
        }
        java47_player_move_entity(g_player_motion_x, g_player_motion_y, g_player_motion_z,
                                  input_active && sneaking, was_on_ground);
        if (java47_player_intersects_block(BLOCK_SOUL_SAND)) {
            g_player_motion_x *= 0.4f;
            g_player_motion_z *= 0.4f;
        }
        if (java_in_web) g_player_motion_x = g_player_motion_y = g_player_motion_z = 0.0f;
    } else if (embedded || swimming || player_near_boat() || (leaving_water && !in_ladder && !g_creative_flying) ||
               (!g_mp_connected && entity_block_contacts(g_player_x+g_player_motion_x,
                   g_player_y-1.62f,g_player_z+g_player_motion_z,.3f,1.8f,BLOCK_CACTUS))) {
        /* Axis clipping permits leaving a block already intersecting the body.
           Clip to the inset cactus face. Rejecting the entire horizontal
           step can leave the player outside the block's damage region.
           Vertical clipping first also lets the player clear a bank on
           the first dry tick after leaving water. */
        java47_player_move_entity(g_player_motion_x, g_player_motion_y, g_player_motion_z,
                                  input_active && sneaking, was_on_ground);
    } else {
        int player_collided_horiz_this_tick = 0;
        float step_base_y = g_player_y;

        float old_x = g_player_x;
        float try_x = old_x + g_player_motion_x;
        if (!player_collision_query(try_x, g_player_y, g_player_z, 1)) {
            g_player_x = try_x;
        } else {
            if (!flat_player_try_step_move(try_x, step_base_y, g_player_z)) {
                g_player_motion_x = 0.0f;
                player_collided_horiz_this_tick = 1;
            }
        }

        float old_z = g_player_z;
        float try_z = old_z + g_player_motion_z;
        if (!player_collision_query(g_player_x, g_player_y, try_z, 1)) {
            g_player_z = try_z;
        } else {
            if (!flat_player_try_step_move(g_player_x, step_base_y, try_z)) {
                g_player_motion_z = 0.0f;
                player_collided_horiz_this_tick = 1;
            }
        }

        g_player_collided_horiz = player_collided_horiz_this_tick;
        move_player_vertical_local();
    }

    if (!g_mp_connected && player_touches_block(BLOCK_CACTUS))
        (void)player_attack_entity_from(pex_damage_source_simple(PEX_DAMAGE_CACTUS),1);

    /* Contact starts the climb on the next tick, after gravity and drag. */
    if (delayed_gravity && g_player_collided_horiz && flat_player_in_ladder())
        g_player_motion_y = 0.20f;

    if (g_player_sprinting && g_player_collided_horiz) player_set_sprinting_125(0);

    if (!in_water && !in_lava && !in_ladder && !g_creative_flying && g_player_y < g_player_prev_y) {
        /* A fast fall can enter water and reach the bed in the same tick. */
        if (flat_player_in_water() || flat_player_in_lava()) g_player_fall_distance = 0.0f;
        else g_player_fall_distance += g_player_prev_y - g_player_y;
    }

    /* Deobf EntityLiving.fall: damage is ceil(fallDistance - 3).  In
       multiplayer, only the server's health/status packets may apply damage. */
    if (g_player_on_ground) {
        if (!g_mp_connected) {
            if (!was_on_ground && !g_creative_flying && g_player_fall_distance>0)
                trample_farmland((int)floorf(g_player_x),(int)floorf(g_player_y-1.62f-.2f),
                                 (int)floorf(g_player_z),g_player_fall_distance);
            if (!was_on_ground && !g_creative_flying && g_player_fall_distance >= 2.0f) {
                pex_stats_add_general(PEX_STAT_FALL_CM, (long long)floorf(g_player_fall_distance * 100.0f + 0.5f));
            }
            if (!was_on_ground && g_player_fall_distance > 3.0f) {
                pex_sound_play(g_player_fall_distance > 7.0f ? "damage.fallbig" : "damage.fallsmall", 1.0f, 1.0f);
                int dmg = (int)ceilf(g_player_fall_distance - 3.0f);
                if (dmg > 0) (void)player_attack_entity_from(pex_damage_source_simple(PEX_DAMAGE_FALL), dmg);
                int ground = flat_get_block((int)floorf(g_player_x), (int)floorf(g_player_y - 1.82f), (int)floorf(g_player_z));
                if (ground > 0) {
                    PexBlockStepSound125 sound = pex_block_step_sound_125(ground);
                    pex_sound_play(sound.step_key, sound.volume * 0.5f, sound.pitch * 0.75f);
                }
            }
        }
        g_player_fall_distance = 0.0f;
    }

    if (!g_mp_connected && g_player_y < -64.0f) {
        (void)player_attack_entity_from(pex_damage_source_simple(PEX_DAMAGE_OUT_OF_WORLD), 4);
    }

    if (g_creative_flying && g_player_on_ground) {
        g_creative_flying = 0;
        g_creative_fly_toggle_timer = 0;
    }

    if (delayed_gravity) {
        /* Vanilla applies gravity after moveEntity(), even on a grounded tick;
           the next tick's downward collision is what keeps onGround true. */
        g_player_motion_y -= 0.08f;
    }

    if (g_creative_flying) {
        g_player_motion_y *= 0.60f;
        g_player_motion_x *= 0.91f;
        g_player_motion_z *= 0.91f;
    } else if (in_water || in_lava) {
        finish_fluid_travel(start_feet, in_water ? .8f : .5f);
    } else {
        g_player_motion_y *= 0.98f;
        g_player_motion_x *= ground_drag;
        g_player_motion_z *= ground_drag;
    }

    float dx = g_player_x - g_player_prev_x;
    float dy = g_player_y - g_player_prev_y;
    float dz = g_player_z - g_player_prev_z;
    float horizontal = sqrtf(dx * dx + dz * dz);
    int diving = flat_player_head_in_water();
    if (in_water || diving) {
        float distance = diving ? sqrtf(dx * dx + dy * dy + dz * dz) : horizontal;
        int dist_cm = (int)floorf(distance * 100.0f + 0.5f);
        if (dist_cm > 0) player_add_exhaustion(0.015f * (float)dist_cm * 0.01f);
    } else if (g_player_on_ground) {
        int dist_cm = (int)floorf(horizontal * 100.0f + 0.5f);
        if (dist_cm > 0) {
            if (g_player_sprinting) player_add_exhaustion(10.0f * 0.01f * (float)dist_cm * 0.01f);
            else player_add_exhaustion(0.01f * (float)dist_cm * 0.01f);
        }
    }
    g_distance_walked += horizontal * 0.6f;
    if (!sneaking && !g_creative_flying && g_player_on_ground && horizontal > 0 &&
        g_distance_walked > g_next_footstep_distance) {
        int bx = (int)floorf(g_player_x), bz = (int)floorf(g_player_z);
        int by = (int)floorf(g_player_y - 1.62f - 0.2f);
        int step_block = flat_get_block(bx, by, bz);
        activate_redstone_ore(bx,by,bz);
        if (flat_get_block(bx, by + 1, bz) == BLOCK_SNOW_LAYER) step_block = BLOCK_SNOW_LAYER;
        if (step_block > 0 && !block_is_liquid(step_block)) {
            PexBlockStepSound125 sound = pex_block_step_sound_125(step_block);
            pex_sound_play(sound.step_key, sound.volume * 0.15f, sound.pitch);
            g_next_footstep_distance = floorf(g_distance_walked) + 1.0f;
        }
    }

    float target_limb = horizontal * 4.0f;
    if (target_limb > 1.0f) target_limb = 1.0f;
    if (!g_player_on_ground) target_limb = 0.0f;
    g_limb_swing_amount += (target_limb - g_limb_swing_amount) * 0.4f;
    g_limb_swing += g_limb_swing_amount;

    float target_yaw = sqrtf(g_player_motion_x * g_player_motion_x + g_player_motion_z * g_player_motion_z);
    float target_pitch = atanf(-g_player_motion_y * 0.2f) * 15.0f;
    if (target_yaw > 0.1f) target_yaw = 0.1f;
    if (!g_player_on_ground) target_yaw = 0.0f;
    if (g_player_on_ground) target_pitch = 0.0f;
    g_camera_yaw += (target_yaw - g_camera_yaw) * 0.4f;
    g_camera_pitch += (target_pitch - g_camera_pitch) * 0.8f;
finish_player_travel:
    if (!g_mp_connected && !g_player_dead)
        push_boats_after_travel(g_player_x,g_player_y-1.62f,g_player_z,.6f,1.8f,
                                &g_player_motion_x,&g_player_motion_z,g_ridden_boat);
    /* Java 1.2.5 EntityPlayerSP.updateEntityActionState(): the first-person
       hand/item uses smoothed renderArmYaw/renderArmPitch, which lag half-way
       toward the real rotation and create the familiar item sway when looking
       around. */
    g_render_arm_pitch += (g_player_pitch - g_render_arm_pitch) * 0.5f;
    g_render_arm_yaw += (g_player_yaw - g_render_arm_yaw) * 0.5f;
    if (g_ridden_boat && g_ridden_boat->type == FLAT_VEHICLE_BOAT) follow_boat_turn(g_ridden_boat);
    passive_mobs_apply_riding();
    {
        int riding_pig = 0;
        if (g_player_riding_passive_mob >= 0 && g_player_riding_passive_mob < MAX_PASSIVE_MOBS) {
            PassiveMob *mount = &g_passive_mobs[g_player_riding_passive_mob];
            riding_pig = mount->active && mount->type == PASSIVE_MOB_PIG;
        }
        pex_stats_track_player_position(in_water, in_ladder, g_creative_flying, riding_pig,
            g_ridden_boat && g_ridden_boat->type==FLAT_VEHICLE_MINECART_RIDEABLE,
            g_ridden_boat && g_ridden_boat->type==FLAT_VEHICLE_BOAT);
    }

    g_prev_sprint_forward = (input_active && !sneaking && !using_item && forward_for_sprint) ? 1 : 0;

    if (!g_player_dead && !g_mp_connected && !player_is_creative()) player_foodstats_update();

    if (!g_local_autosave_paused && g_loaded_world_dir[0] && g_save_dirty &&
        (g_ingame_ticks - g_last_autosave_tick) >= AUTOSAVE_INTERVAL_TICKS) {
        if (!g_mp_connected) save_current_world_state();
    }
    if (g_mp_connected) pex_net_send_player_state();
    player_render_publish_after_tick();
    profile_add_time(PROF_PLAYER_LOGIC, prof_player_logic_start);
    profile_add_time(PROF_INGAME_TOTAL, prof_ingame_start);
}



/* -------------------------------------------------------------------------
   Desktop async ingame/simulation worker

   The render thread must keep all GL/D3D calls, window messages, and final mesh
   uploads.  Gameplay simulation and in-game world streaming are paced by this
   worker instead of by the frame loop.  The old async path still let the main
   thread enqueue/drop tick requests; when terrain work made the worker late,
   walking advanced in visible bursts.  The worker below owns the 20 Hz clock,
   keeps at most one simulation step in flight, and publishes a stable player render snapshot plus the simulated tick boundary
   time for interpolation.
   ------------------------------------------------------------------------- */

static int ingame_screen_allows_tick(void) {
    return g_screen == SCREEN_INGAME || g_screen == SCREEN_CHAT ||
           g_screen == SCREEN_INVENTORY || g_screen == SCREEN_CREATIVE || g_screen == SCREEN_WORKBENCH ||
           g_screen == SCREEN_FURNACE || g_screen == SCREEN_CHEST ||
           g_screen == SCREEN_DEATH || (g_mp_connected && g_screen == SCREEN_PAUSE);
}

#if PEX_ASYNC_INGAME_TICK
static void ingame_tick_async_wait_until(double target_time) {
    /* SDL_Delay(1)/Sleep(1) can oversleep by an entire scheduler quantum on
       Linux/Android, which makes the worker's 20 Hz movement clock uneven even
       when rendering is perfectly smooth.  Sleep only while far away, yield in
       the guard band, and spin for the final tiny slice so completed tick
       boundaries are regular. */
    for (;;) {
        double now = now_seconds();
        double wait = target_time - now;
        if (wait <= 0.0) break;
        if (wait > 0.006) {
            Sleep(1);
        } else if (wait > 0.0015) {
            Sleep(0);
        } else {
            do {
                now = now_seconds();
            } while (now < target_time);
            break;
        }
    }
}

static DWORD WINAPI ingame_tick_async_worker_proc(LPVOID unused) {
    (void)unused;
    g_pex_profile_thread_role = PEX_PROFILE_ROLE_ASYNC_TICK;
    const double tick_dt = 1.0 / 20.0;
    double next_tick_time = now_seconds() + tick_dt;

    for (;;) {
        int stop = 0;
        EnterCriticalSection(&g_ingame_tick_async_cs);
        stop = g_ingame_tick_async_stop;
        LeaveCriticalSection(&g_ingame_tick_async_cs);
        if (stop) break;

        double now = now_seconds();
        if (next_tick_time > now) {
            ingame_tick_async_wait_until(next_tick_time);
            continue;
        }

        /* Do not spiral after a breakpoint, alt-tab, shader compile, or very
           slow chunk install.  The timestamp published for interpolation must
           remain the tick boundary, not the later completion time. */
        double tick_boundary_time = next_tick_time;
        if (now - tick_boundary_time > 0.25) tick_boundary_time = now;
        next_tick_time = tick_boundary_time + tick_dt;

        if (!ingame_screen_allows_tick() || g_mp_connected || pex_net_is_connecting()) {
            Sleep(1);
            continue;
        }

        EnterCriticalSection(&g_ingame_tick_async_cs);
        g_ingame_tick_async_busy_flag = 1;
        LeaveCriticalSection(&g_ingame_tick_async_cs);

        double tick_start = now_seconds();
        g_ingame_tick_async_worker_context = 1;
        ingame_tick();
        g_ingame_tick_async_worker_context = 0;
        PexPlayerRenderState render_state;
        player_render_capture_current(&render_state);
        double tick_ms = (now_seconds() - tick_start) * 1000.0;
        if (tick_ms < 0.0) tick_ms = 0.0;

        EnterCriticalSection(&g_ingame_tick_async_cs);
        g_player_render_published = render_state;
        g_player_render_published_valid = 1;
        g_ingame_tick_async_busy_flag = 0;
        g_ingame_tick_async_completed++;
        g_ingame_tick_async_last_completed_time = tick_boundary_time;
        g_prof_async_tick_last_ms = tick_ms;
        if (g_prof_async_tick_samples <= 0) g_prof_async_tick_avg_ms = tick_ms;
        else g_prof_async_tick_avg_ms = g_prof_async_tick_avg_ms * 0.90 + tick_ms * 0.10;
        g_prof_async_tick_samples++;
        LeaveCriticalSection(&g_ingame_tick_async_cs);
    }
    return 0;
}

static void ingame_tick_async_init(void) {
    if (g_ingame_tick_async_initialized || g_ingame_tick_async_failed) return;
    /* Save-and-quit destroys world-session locks after all workers stop.  Recreate
       the map lock before a new world's simulation worker can enter world code. */
    flat_world_map_lock_ensure();
    g_ingame_tick_async_initialized = 1;
    g_ingame_tick_async_stop = 0;
    g_ingame_tick_async_busy_flag = 0;
    g_ingame_tick_async_completed = 0;
    g_ingame_tick_async_last_completed_time = now_seconds();
    g_player_render_published_valid = 0;
    g_player_render_frame_from_async_partial = 0;
    InitializeCriticalSection(&g_ingame_tick_async_cs);
    /* Give the worker enough stack for the legacy C tick path and collision
       helpers.  A tiny stack caused 0xC00000FD in previous worker attempts. */
    g_ingame_tick_async_thread = CreateThread(NULL, 0x400000, ingame_tick_async_worker_proc, NULL, 0, NULL);
    if (!g_ingame_tick_async_thread) { g_ingame_tick_async_failed = 1; return; }
    SetThreadPriority(g_ingame_tick_async_thread, THREAD_PRIORITY_ABOVE_NORMAL);
    pex_logf("async ingame simulation worker started");
}
#endif

static void ingame_tick_async_queue(void) {
#if PEX_ASYNC_INGAME_TICK
    /* Multiplayer still applies network state and sends packets from the main
       frame path until that path is explicitly double-buffered.  Single-player
       desktop simulation is owned by the worker and this call only ensures the
       worker exists; it does not enqueue or execute gameplay on the main thread. */
    if (g_mp_connected || pex_net_is_connecting()) { ingame_tick(); return; }
    ingame_tick_async_init();
    if (g_ingame_tick_async_failed || !g_ingame_tick_async_thread) {
        ingame_tick();
        return;
    }
#else
    ingame_tick();
#endif
}

static float ingame_tick_async_render_partial(float fallback_partial) {
#if PEX_ASYNC_INGAME_TICK
    if (world_quit_is_active() || g_screen == SCREEN_SAVING_QUIT) return fallback_partial;
    if (!g_ingame_tick_async_initialized || g_ingame_tick_async_failed ||
        !g_ingame_tick_async_thread || g_mp_connected || pex_net_is_connecting()) {
        g_player_render_frame_from_async_partial = 0;
        return fallback_partial;
    }
    double last = 0.0;
    int valid = 0;
    EnterCriticalSection(&g_ingame_tick_async_cs);
    last = g_ingame_tick_async_last_completed_time;
    valid = g_player_render_published_valid;
    if (valid) {
        g_player_render_frame = g_player_render_published;
        g_player_render_frame_from_async_partial = 1;
    } else {
        g_player_render_frame_from_async_partial = 0;
    }
    LeaveCriticalSection(&g_ingame_tick_async_cs);
    if (last <= 0.0 || !valid) return fallback_partial;
    float p = (float)((now_seconds() - last) * 20.0);
    if (p < 0.0f) p = 0.0f;
    if (p > 1.0f) p = 1.0f;
    return p;
#else
    return fallback_partial;
#endif
}

static void ingame_pump_async_tick(void) {
#if PEX_ASYNC_INGAME_TICK
    if (world_quit_is_active() || g_screen == SCREEN_SAVING_QUIT) return;
    if (!g_ingame_tick_async_needs_main_pump) return;
    g_ingame_tick_async_needs_main_pump = 0;
    /* No main-thread streaming pump here.  Gameplay streaming is serviced by
       the async ingame/simulation worker only. */
#endif
}

static void ingame_tick_async_request_stop(void) {
#if PEX_ASYNC_INGAME_TICK
    if (!g_ingame_tick_async_initialized) return;
    InterlockedExchange(&g_ingame_tick_async_stop, 1);
    if (g_ingame_tick_async_thread) SetThreadPriority(g_ingame_tick_async_thread, THREAD_PRIORITY_BELOW_NORMAL);
#endif
}

static void ingame_tick_async_shutdown(void) {
#if PEX_ASYNC_INGAME_TICK
    if (!g_ingame_tick_async_initialized) return;
    ingame_tick_async_request_stop();
    if (g_ingame_tick_async_thread) {
        WaitForSingleObject(g_ingame_tick_async_thread, INFINITE);
        CloseHandle(g_ingame_tick_async_thread);
        g_ingame_tick_async_thread = NULL;
    }
    DeleteCriticalSection(&g_ingame_tick_async_cs);
    g_ingame_tick_async_initialized = 0;
    g_ingame_tick_async_stop = 0;
    g_ingame_tick_async_busy_flag = 0;
    g_player_render_published_valid = 0;
    g_player_render_frame_from_async_partial = 0;
    pex_logf("async ingame simulation worker stopped; completed=%d", g_ingame_tick_async_completed);
#endif
}

static int ingame_tick_async_pending_count(void) {
#if PEX_ASYNC_INGAME_TICK
    /* The worker owns its 20 Hz clock now, so there is no main-thread tick
       request queue to backlog. */
    return 0;
#else
    return 0;
#endif
}

static int ingame_tick_async_busy(void) {
    if (world_quit_is_active()) return 0;
#if PEX_ASYNC_INGAME_TICK
    if (!g_ingame_tick_async_initialized) return 0;
    int v;
    EnterCriticalSection(&g_ingame_tick_async_cs);
    v = g_ingame_tick_async_busy_flag;
    LeaveCriticalSection(&g_ingame_tick_async_cs);
    return v;
#else
    return 0;
#endif
}

static double ingame_tick_async_last_ms(void) {
    if (world_quit_is_active()) return 0;
#if PEX_ASYNC_INGAME_TICK
    if (!g_ingame_tick_async_initialized) return 0.0;
    double v = 0.0;
    EnterCriticalSection(&g_ingame_tick_async_cs);
    v = g_prof_async_tick_last_ms;
    LeaveCriticalSection(&g_ingame_tick_async_cs);
    return v;
#else
    return 0.0;
#endif
}

static double ingame_tick_async_avg_ms(void) {
    if (world_quit_is_active()) return 0;
#if PEX_ASYNC_INGAME_TICK
    if (!g_ingame_tick_async_initialized) return 0.0;
    double v = 0.0;
    EnterCriticalSection(&g_ingame_tick_async_cs);
    v = g_prof_async_tick_avg_ms;
    LeaveCriticalSection(&g_ingame_tick_async_cs);
    return v;
#else
    return 0.0;
#endif
}

static int ingame_tick_async_dropped_count(void) {
#if PEX_ASYNC_INGAME_TICK
    return 0;
#else
    return 0;
#endif
}
