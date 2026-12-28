#include "common.h"
#include "version.h"
#include "structs/mp_core_records.h"
#include "structs/mp_loading_match_screen.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_ui.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_draw_splash_backdrop(void);
extern void mp_draw_splash_caption(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_draw_splash_caption */
#ifdef VERSION_ASIA
extern u8 mp_caption_1_ucs2[] __attribute__((section(".sdata")));
__asm__(".extern mp_caption_1_ucs2, 4");
extern u8 mp_caption_1_text[] __attribute__((section(".sdata")));
__asm__(".extern mp_caption_1_text, 4");
extern u8 mp_caption_2_ucs2[] __attribute__((section(".sdata")));
__asm__(".extern mp_caption_2_ucs2, 4");
extern u8 mp_caption_2_text[] __attribute__((section(".sdata")));
__asm__(".extern mp_caption_2_text, 4");
extern void ucs2_to_charset(void *, void *);
extern void font_print_centered_mp(s32, s32, s32, s32, s32, f32);
extern s32 mp_splash_caption_alpha_us;
__asm__(".extern mp_splash_caption_alpha_us, 4");
extern s32 mp_splash_caption_pulse_dir_us;
__asm__(".extern mp_splash_caption_pulse_dir_us, 4");
extern f32 mp_splash_caption_height_fraction_us;
__asm__(".extern mp_splash_caption_height_fraction_us, 4");
extern s32 D_L39_00246780_00296270[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_00246780_00296270, 4");
extern s32 D_L39_00240480;
extern s32 D_L39_00240484;
extern u8 mp_menu_language_index_us[];

void mp_draw_splash_caption(void) {
    s32 col = (mp_splash_caption_alpha_us << 24) | 0x66CCFF;
    s32 half = D_L39_00240480 >> 1;
    mp_splash_caption_alpha_us += mp_splash_caption_pulse_dir_us * 2;
    if (mp_splash_caption_alpha_us < 32) { mp_splash_caption_pulse_dir_us = 1; } else if (mp_splash_caption_alpha_us > 128) { mp_splash_caption_pulse_dir_us = -1; }
    ucs2_to_charset(mp_caption_1_ucs2, mp_caption_1_text);
    ucs2_to_charset(mp_caption_2_ucs2, mp_caption_2_text);
    font_print_centered_mp(half, (s32)(mp_splash_caption_height_fraction_us * (f32)D_L39_00240484), col, D_L39_00246780_00296270[mp_menu_language_index_us[0]], -1, 1.2f);
}
#else
extern void mp_draw_centered_text(s32, s32, s32, s32, s32, f32);
extern s32 mp_splash_text_alpha;
__asm__(".extern mp_splash_text_alpha, 4");
extern s32 mp_splash_pulse_direction;
__asm__(".extern mp_splash_pulse_direction, 4");
extern f32 mp_splash_caption_y;
__asm__(".extern mp_splash_caption_y, 4");
extern s32 mp_loading_strings[] __attribute__((section(".sdata")));
__asm__(".extern mp_loading_strings, 4");
extern s32 mp_screen_width;
extern s32 mp_screen_height;
extern u8 mp_menu_language_index[];

/*
 * Pulse the alpha of the centered loading message between 32 and 128. Select the language from the
 * boot settings.
 */
void mp_draw_splash_caption(void) {
    s32 colour = (mp_splash_text_alpha << 24) | 0x66CCFF;
    s32 centerX = mp_screen_width >> 1;
    mp_splash_text_alpha += mp_splash_pulse_direction * 2;
    if (mp_splash_text_alpha < 32) { mp_splash_pulse_direction = 1; } else if (mp_splash_text_alpha > 128) { mp_splash_pulse_direction = -1; }
    mp_draw_centered_text(centerX, (s32)(mp_splash_caption_y * (f32)mp_screen_height), colour, mp_loading_strings[mp_menu_language_index[0]], -1, 1.2f);
}
#endif
/* localdecomp:end mp_draw_splash_caption */

/* localdecomp:start mp_init_match_loading_screen */
void mp_load_transition_scene(s32, s32);


extern struct MpMatchLoadingScreen mp_match_loading_screen;
extern struct MpMatchSettings *net_game_settings;
extern struct MpNetworkState mp_network_state;
extern s32 net_game_rules[2];
extern char mp_match_mode_format[];
extern char mp_match_score_format[];
extern char mp_match_no_capture_limit_format[];
extern char mp_match_option_22_format[];
extern char *mp_get_string_00296320(s32);
extern s32 func_001206F4_00296320(char *, const char *);
extern s32 func_00120048(char *, char *, ...);
extern void mp_select_loading_rows(void);
extern s32 mp_select_loading_tip(void);
extern s32 mp_loading_weapon_enabled();

/*
 * Prepare the match preview from the room's settings. Format the map and rules in the player's
 * language, choose a tip and mark the enabled weapons. Return 1.
 */
s32 mp_init_match_loading_screen(void) {
    struct MpMatchLoadingScreen *screen;
    mp_load_transition_scene(0, 0);
    screen = &mp_match_loading_screen;
    screen->camera_y = 0.0f;
    screen->timer = 0xC;
    screen->camera_x = -4.0f;
    screen->rotation_z = screen->camera_y;
    screen->rotation_y = screen->camera_y;
    screen->rotation_x = screen->camera_y;
    screen->camera_z = 0;
    screen->phase = 0;
    screen->time_limit = 0;
    /* The map names occupy ten consecutive 32-byte slots. */
    screen->map_index = net_game_settings->level % 10;
    func_001206F4_00296320(screen->map_name0, mp_get_string_00296320(0xBB1));
    func_001206F4_00296320(screen->map_name1, mp_get_string_00296320(0xBB2));
    func_001206F4_00296320(screen->map_name2, mp_get_string_00296320(0xDA));
    func_001206F4_00296320(screen->map_name3, mp_get_string_00296320(0xBB4));
    func_001206F4_00296320(screen->map_name4, mp_get_string_00296320(0xD8));
    func_001206F4_00296320(screen->map_name5, mp_get_string_00296320(0xD4));
    func_001206F4_00296320(screen->map_name6, mp_get_string_00296320(0x18C4));
    func_001206F4_00296320(screen->map_name7, mp_get_string_00296320(0x18C5));
    func_001206F4_00296320(screen->map_name8, mp_get_string_00296320(0x18C6));
    func_001206F4_00296320(screen->map_name9, mp_get_string_00296320(0x18C7));
    func_001206F4_00296320((&screen->unk_2C0[1]), mp_get_string_00296320(0x116D));
    func_001206F4_00296320((&screen->unk_2E0[1]), mp_get_string_00296320(0xFE9));
    func_001206F4_00296320((&screen->unk_300[1]), mp_get_string_00296320(0xFEA));
    if (net_game_settings->mode == 1) {
        func_001206F4_00296320((&screen->unk_320[1]), mp_get_string_00296320(0x1656));
    } else {
        func_001206F4_00296320((&screen->unk_320[1]), mp_get_string_00296320(0xF52));
    }
    func_001206F4_00296320((&mp_match_loading_screen.unk_340[1]), mp_get_string_00296320(0x10E7));
    func_001206F4_00296320((&mp_match_loading_screen.unk_360[1]), mp_get_string_00296320(0x1642));
    func_001206F4_00296320((&mp_match_loading_screen.unk_380[1]), mp_get_string_00296320(0x1673));
    func_001206F4_00296320((&mp_match_loading_screen.unk_3A0[1]), mp_get_string_00296320(0xF37));
    func_001206F4_00296320((&mp_match_loading_screen.unk_3C0[1]), mp_get_string_00296320(0x17F0));
    func_001206F4_00296320((&mp_match_loading_screen.unk_3E0[1]), mp_get_string_00296320(0x17F1));
    func_001206F4_00296320((&mp_match_loading_screen.unk_400[1]), mp_get_string_00296320(0x1931));
    func_001206F4_00296320((&mp_match_loading_screen.unk_420[1]), mp_get_string_00296320(0x17F2));
    /* The modes are Siege, Capture the Flag and Deathmatch, in that order. */
    switch (net_game_settings->mode) {
    case 0:
        if (net_game_settings->options.variant == 0) {
            func_00120048(mp_match_loading_screen.mode_text, mp_match_mode_format, mp_get_string_00296320(0x1024), mp_get_string_00296320(0x1658));
        } else {
            func_00120048(mp_match_loading_screen.mode_text, mp_match_mode_format, mp_get_string_00296320(0x1024), mp_get_string_00296320(0x18B6));
        }
        break;
    case 1:
        if (net_game_settings->options.variant == 0) {
            func_00120048(mp_match_loading_screen.mode_text, mp_match_mode_format, mp_get_string_00296320(0x10E2), mp_get_string_00296320(0x1658));
        } else {
            func_00120048(mp_match_loading_screen.mode_text, mp_match_mode_format, mp_get_string_00296320(0x10E2), mp_get_string_00296320(0x1659));
        }
        if (net_game_settings->options.capture_limit == 0) {
            func_00120048(mp_match_loading_screen.score_text, mp_match_no_capture_limit_format, mp_get_string_00296320(0x1657));
        } else {
            func_00120048(mp_match_loading_screen.score_text, mp_match_score_format, net_game_settings->options.capture_limit);
        }
        break;
    case 2:
        func_001206F4_00296320(mp_match_loading_screen.mode_text, mp_get_string_00296320(0x1026));
        if (net_game_settings->options.frag_limit != 0) {
            func_00120048(mp_match_loading_screen.score_text, mp_match_score_format, net_game_settings->options.frag_limit);
        } else {
            func_001206F4_00296320(mp_match_loading_screen.score_text, mp_get_string_00296320(0x1328));
        }
        break;
    }
    if (net_game_settings->player_names != 0) {
        func_00120048(mp_match_loading_screen.option22_text, mp_match_option_22_format, mp_get_string_00296320(0x1642), mp_get_string_00296320(0xF3E));
    } else {
        func_00120048(mp_match_loading_screen.option22_text, mp_match_option_22_format, mp_get_string_00296320(0x1642), mp_get_string_00296320(0xF3F));
    }
    if (net_game_settings->options.vehicles[0] != 0) {
        func_00120048(mp_match_loading_screen.option0_text, mp_get_string_00296320(0x1673));
    } else {
        func_00120048(mp_match_loading_screen.option0_text, mp_get_string_00296320(0x1674));
    }
    if (net_game_settings->options.nodes != 0) {
        func_00120048(mp_match_loading_screen.option7_text, mp_get_string_00296320(0x192E));
    } else {
        func_00120048(mp_match_loading_screen.option7_text, mp_get_string_00296320(0x192D));
    }
    if (net_game_settings->options.base_defenses != 0) {
        func_00120048(mp_match_loading_screen.option12_text, mp_get_string_00296320(0x1933));
    } else {
        func_00120048(mp_match_loading_screen.option12_text, mp_get_string_00296320(0x1934));
    }
    if (net_game_settings->options.unlimited_ammo != 0) {
        func_00120048(mp_match_loading_screen.option19_text, mp_get_string_00296320(0x17F1));
    }
    if (net_game_settings->options.charge_boots != 0) {
        func_00120048((&mp_match_loading_screen.unk_280[1]), mp_get_string_00296320(0x1931));
    }
    if (net_game_settings->options.spawn_with_weapons != 0) {
        func_00120048((&mp_match_loading_screen.unk_2A0[1]), mp_get_string_00296320(0x192F));
    }
    mp_match_loading_screen.time_limit = 0;
    /* Online play stores the time limit in five-minute units in the low three bits. */
    if (mp_network_state.offline == 0) {
        mp_match_loading_screen.time_limit = (mp_network_state.room_options & 7) * 5;
    } else {
        mp_match_loading_screen.time_limit = net_game_rules[1];
    }
    if (mp_match_loading_screen.time_limit != 0) {
        func_00120048(mp_match_loading_screen.time_text, mp_get_string_00296320(0x116B), mp_match_loading_screen.time_limit);
    } else {
        func_00120048(mp_match_loading_screen.time_text, mp_get_string_00296320(0xF3F));
    }
    mp_select_loading_rows();
    mp_match_loading_screen.tip_id = mp_select_loading_tip();
    func_001206F4_00296320((&mp_match_loading_screen.unk_5A0[1]), mp_get_string_00296320(mp_match_loading_screen.tip_id));
    mp_match_loading_screen.weapon3 = mp_loading_weapon_enabled(3);
    mp_match_loading_screen.weapon1 = mp_loading_weapon_enabled(1);
    mp_match_loading_screen.weapon2 = mp_loading_weapon_enabled(2);
    mp_match_loading_screen.weapon4 = mp_loading_weapon_enabled(4);
    mp_match_loading_screen.weapon5 = mp_loading_weapon_enabled(5);
    mp_match_loading_screen.weapon6 = mp_loading_weapon_enabled(6);
    mp_match_loading_screen.weapon9 = mp_loading_weapon_enabled(9);
    mp_match_loading_screen.weapon7 = mp_loading_weapon_enabled(7);
    return 1;
}
/* localdecomp:end mp_init_match_loading_screen */

/* localdecomp:start mp_select_loading_rows */

#include "vu0.h"
typedef struct {
    u8 map, mode, score, time, option22, option0, option7, option12, option19, option18, option20;
    u8 pad[0x6A8 - 0xB];
    s32 timeLimit;
} HiddenLoadingRows;
extern struct MpMatchSettings *net_game_settings_00296AF8;
__asm__(".extern net_game_settings_00296AF8, 16");

/*
 * Mark rows to hide on the match preview. Siege omits the score target and each mode suppresses
 * its default rules.
 */
void mp_select_loading_rows(void) {
    struct MpMatchSettings *settings = net_game_settings_00296AF8;
    switch (settings->mode) {
    case 0: {
        HiddenLoadingRows *hidden;
        *(u8 *)&mp_match_loading_screen = 0;
        hidden = (HiddenLoadingRows *)&mp_match_loading_screen;
        hidden->mode = 0;
        hidden->score = 1;
        hidden->time = hidden->timeLimit == 0;
        hidden->option22 = settings->player_names != 0;
        hidden->option0 = settings->options.vehicles[0] != 0;
        hidden->option7 = settings->options.nodes != 0;
        hidden->option12 = settings->options.base_defenses != 0;
        hidden->option19 = settings->options.unlimited_ammo == 0;
        hidden->option18 = settings->options.charge_boots == 0;
        hidden->option20 = settings->options.spawn_with_weapons == 0;
        break;
    }
    case 1: {
        HiddenLoadingRows *hidden;
        *(u8 *)&mp_match_loading_screen = 0;
        hidden = (HiddenLoadingRows *)&mp_match_loading_screen;
        hidden->mode = 0;
        hidden->score = 0;
        hidden->time = hidden->timeLimit == 0;
        hidden->option22 = settings->player_names != 0;
        hidden->option0 = settings->options.vehicles[0] != 0;
        hidden->option7 = settings->options.nodes != 0;
        hidden->option12 = settings->options.base_defenses == 0;
        hidden->option19 = settings->options.unlimited_ammo == 0;
        hidden->option18 = settings->options.charge_boots == 0;
        hidden->option20 = settings->options.spawn_with_weapons == 0;
        break;
    }
    case 2: {
        HiddenLoadingRows *hidden;
        *(u8 *)&mp_match_loading_screen = 0;
        hidden = (HiddenLoadingRows *)&mp_match_loading_screen;
        hidden->mode = 0;
        hidden->score = 0;
        hidden->time = hidden->timeLimit == 0;
        hidden->option22 = settings->player_names != 0;
        hidden->option0 = settings->options.vehicles[0] != 0;
        hidden->option7 = settings->options.nodes == 0;
        hidden->option12 = settings->options.base_defenses == 0;
        hidden->option19 = settings->options.unlimited_ammo == 0;
        hidden->option18 = settings->options.charge_boots == 0;
        hidden->option20 = settings->options.spawn_with_weapons == 0;
        break;
    }
    }
}
/* localdecomp:end mp_select_loading_rows */

/* localdecomp:start mp_update_match_loading_screen */
extern s32 func_00280088(void *);
extern void mp_set_transition_fade(f32);
extern struct MpMatchLoadingScreen mp_match_loading_screen_00296C40;

/*
 * Advance the initial delay, 25-frame fade in and 250-frame hold. Count down the fade out only
 * when assets are ready. Return 1 when finished, otherwise 0.
 */
s32 mp_update_match_loading_screen(s32 assetsReady) {
    struct MpMatchLoadingScreen *screen = &mp_match_loading_screen_00296C40;
    s32 finished = 0;
    switch (screen->phase) {
    case 0:
        if (func_00280088(&screen->timer)) {
            screen->phase = 1;
            screen->timer = 25;
        }
        mp_set_transition_fade(1.0f);
        break;
    case 1:
        if (func_00280088(&screen->timer)) {
            screen->phase = 2;
            screen->timer = 250;
        }
        mp_set_transition_fade((f32)screen->timer / 25.0f);
        break;
    case 2:
        if (func_00280088(&screen->timer)) {
            screen->phase = 3;
            screen->timer = 25;
        }
        mp_set_transition_fade(0.0f);
        break;
    /* Hold the last visible frame until the loader catches up. */
    case 3:
        if (assetsReady != 0) {
            if (func_00280088(&screen->timer)) {
                finished = 1;
            }
        }
        mp_set_transition_fade(1.0f - (f32)screen->timer / 25.0f);
        break;
    }
    return finished;
}
/* localdecomp:end mp_update_match_loading_screen */

/* localdecomp:start mp_draw_loading_weapons */
extern struct MpMatchLoadingScreen mp_match_loading_screen_00296D98;
extern s32 mp_screen_width_00296D98;
extern s32 mp_screen_height_00296D98;
extern f32 mp_weapon_icon_width;
__asm__(".extern mp_weapon_icon_width, 4");
extern f32 mp_weapon_icon_height;
__asm__(".extern mp_weapon_icon_height, 4");
extern f32 mp_weapon_grid_top;
__asm__(".extern mp_weapon_grid_top, 4");
extern f32 mp_weapon_row_spacing;
__asm__(".extern mp_weapon_row_spacing, 4");
extern f32 mp_weapon_left_column;
__asm__(".extern mp_weapon_left_column, 4");
extern f32 mp_weapon_right_column;
__asm__(".extern mp_weapon_right_column, 4");
extern s32 mp_weapon_icon_uv_size;
__asm__(".extern mp_weapon_icon_uv_size, 4");
extern unsigned long mp_effect_tex0_00296D98(s32);
extern void mp_draw_glyph_quad_float_00296D98(f32, f32, f32, f32, s32, s32, s32, s32, long, unsigned long);

/*
 * Draw two columns of four weapon icons. Tint the weapons enabled by the room's mask and leave the
 * rest grey.
 */
void mp_draw_loading_weapons(void) {
    if (mp_match_loading_screen_00296D98.weapon3) {
        mp_draw_glyph_quad_float_00296D98(mp_weapon_left_column * (f32)mp_screen_width_00296D98, mp_weapon_grid_top * (f32)mp_screen_height_00296D98,
                          mp_weapon_icon_width * (f32)mp_screen_width_00296D98, mp_weapon_icon_height * (f32)mp_screen_height_00296D98,
                          0, 0, mp_weapon_icon_uv_size, mp_weapon_icon_uv_size, 0x8066CCFF, mp_effect_tex0_00296D98(0x24));
    } else {
        mp_draw_glyph_quad_float_00296D98(mp_weapon_left_column * (f32)mp_screen_width_00296D98, mp_weapon_grid_top * (f32)mp_screen_height_00296D98,
                          mp_weapon_icon_width * (f32)mp_screen_width_00296D98, mp_weapon_icon_height * (f32)mp_screen_height_00296D98,
                          0, 0, mp_weapon_icon_uv_size, mp_weapon_icon_uv_size, 0x80808080, mp_effect_tex0_00296D98(0x24));
    }
    if (mp_match_loading_screen_00296D98.weapon1) {
        mp_draw_glyph_quad_float_00296D98(mp_weapon_left_column * (f32)mp_screen_width_00296D98, (mp_weapon_grid_top + mp_weapon_row_spacing) * (f32)mp_screen_height_00296D98,
                          mp_weapon_icon_width * (f32)mp_screen_width_00296D98, mp_weapon_icon_height * (f32)mp_screen_height_00296D98,
                          0, 0, mp_weapon_icon_uv_size, mp_weapon_icon_uv_size, 0x8066CCFF, mp_effect_tex0_00296D98(0x25));
    } else {
        mp_draw_glyph_quad_float_00296D98(mp_weapon_left_column * (f32)mp_screen_width_00296D98, (mp_weapon_grid_top + mp_weapon_row_spacing) * (f32)mp_screen_height_00296D98,
                          mp_weapon_icon_width * (f32)mp_screen_width_00296D98, mp_weapon_icon_height * (f32)mp_screen_height_00296D98,
                          0, 0, mp_weapon_icon_uv_size, mp_weapon_icon_uv_size, 0x80808080, mp_effect_tex0_00296D98(0x25));
    }
    if (mp_match_loading_screen_00296D98.weapon2) {
        mp_draw_glyph_quad_float_00296D98(mp_weapon_left_column * (f32)mp_screen_width_00296D98, (mp_weapon_grid_top + mp_weapon_row_spacing * 2.0f) * (f32)mp_screen_height_00296D98,
                          mp_weapon_icon_width * (f32)mp_screen_width_00296D98, mp_weapon_icon_height * (f32)mp_screen_height_00296D98,
                          0, 0, mp_weapon_icon_uv_size, mp_weapon_icon_uv_size, 0x8066CCFF, mp_effect_tex0_00296D98(0x26));
    } else {
        mp_draw_glyph_quad_float_00296D98(mp_weapon_left_column * (f32)mp_screen_width_00296D98, (mp_weapon_grid_top + mp_weapon_row_spacing * 2.0f) * (f32)mp_screen_height_00296D98,
                          mp_weapon_icon_width * (f32)mp_screen_width_00296D98, mp_weapon_icon_height * (f32)mp_screen_height_00296D98,
                          0, 0, mp_weapon_icon_uv_size, mp_weapon_icon_uv_size, 0x80808080, mp_effect_tex0_00296D98(0x26));
    }
    if (mp_match_loading_screen_00296D98.weapon4) {
        mp_draw_glyph_quad_float_00296D98(mp_weapon_left_column * (f32)mp_screen_width_00296D98, (mp_weapon_grid_top + mp_weapon_row_spacing * 3.0f) * (f32)mp_screen_height_00296D98,
                          mp_weapon_icon_width * (f32)mp_screen_width_00296D98, mp_weapon_icon_height * (f32)mp_screen_height_00296D98,
                          0, 0, mp_weapon_icon_uv_size, mp_weapon_icon_uv_size, 0x8066CCFF, mp_effect_tex0_00296D98(0x27));
    } else {
        mp_draw_glyph_quad_float_00296D98(mp_weapon_left_column * (f32)mp_screen_width_00296D98, (mp_weapon_grid_top + mp_weapon_row_spacing * 3.0f) * (f32)mp_screen_height_00296D98,
                          mp_weapon_icon_width * (f32)mp_screen_width_00296D98, mp_weapon_icon_height * (f32)mp_screen_height_00296D98,
                          0, 0, mp_weapon_icon_uv_size, mp_weapon_icon_uv_size, 0x80808080, mp_effect_tex0_00296D98(0x27));
    }
    if (mp_match_loading_screen_00296D98.weapon5) {
        mp_draw_glyph_quad_float_00296D98(mp_weapon_right_column * (f32)mp_screen_width_00296D98, mp_weapon_grid_top * (f32)mp_screen_height_00296D98,
                          mp_weapon_icon_width * (f32)mp_screen_width_00296D98, mp_weapon_icon_height * (f32)mp_screen_height_00296D98,
                          0, 0, mp_weapon_icon_uv_size, mp_weapon_icon_uv_size, 0x8066CCFF, mp_effect_tex0_00296D98(0x28));
    } else {
        mp_draw_glyph_quad_float_00296D98(mp_weapon_right_column * (f32)mp_screen_width_00296D98, mp_weapon_grid_top * (f32)mp_screen_height_00296D98,
                          mp_weapon_icon_width * (f32)mp_screen_width_00296D98, mp_weapon_icon_height * (f32)mp_screen_height_00296D98,
                          0, 0, mp_weapon_icon_uv_size, mp_weapon_icon_uv_size, 0x80808080, mp_effect_tex0_00296D98(0x28));
    }
    if (mp_match_loading_screen_00296D98.weapon6) {
        mp_draw_glyph_quad_float_00296D98(mp_weapon_right_column * (f32)mp_screen_width_00296D98, (mp_weapon_grid_top + mp_weapon_row_spacing) * (f32)mp_screen_height_00296D98,
                          mp_weapon_icon_width * (f32)mp_screen_width_00296D98, mp_weapon_icon_height * (f32)mp_screen_height_00296D98,
                          0, 0, mp_weapon_icon_uv_size, mp_weapon_icon_uv_size, 0x8066CCFF, mp_effect_tex0_00296D98(0x29));
    } else {
        mp_draw_glyph_quad_float_00296D98(mp_weapon_right_column * (f32)mp_screen_width_00296D98, (mp_weapon_grid_top + mp_weapon_row_spacing) * (f32)mp_screen_height_00296D98,
                          mp_weapon_icon_width * (f32)mp_screen_width_00296D98, mp_weapon_icon_height * (f32)mp_screen_height_00296D98,
                          0, 0, mp_weapon_icon_uv_size, mp_weapon_icon_uv_size, 0x80808080, mp_effect_tex0_00296D98(0x29));
    }
    if (mp_match_loading_screen_00296D98.weapon9) {
        mp_draw_glyph_quad_float_00296D98(mp_weapon_right_column * (f32)mp_screen_width_00296D98, (mp_weapon_grid_top + mp_weapon_row_spacing * 2.0f) * (f32)mp_screen_height_00296D98,
                          mp_weapon_icon_width * (f32)mp_screen_width_00296D98, mp_weapon_icon_height * (f32)mp_screen_height_00296D98,
                          0, 0, mp_weapon_icon_uv_size, mp_weapon_icon_uv_size, 0x8066CCFF, mp_effect_tex0_00296D98(0x2A));
    } else {
        mp_draw_glyph_quad_float_00296D98(mp_weapon_right_column * (f32)mp_screen_width_00296D98, (mp_weapon_grid_top + mp_weapon_row_spacing * 2.0f) * (f32)mp_screen_height_00296D98,
                          mp_weapon_icon_width * (f32)mp_screen_width_00296D98, mp_weapon_icon_height * (f32)mp_screen_height_00296D98,
                          0, 0, mp_weapon_icon_uv_size, mp_weapon_icon_uv_size, 0x80808080, mp_effect_tex0_00296D98(0x2A));
    }
    if (mp_match_loading_screen_00296D98.weapon7) {
        mp_draw_glyph_quad_float_00296D98(mp_weapon_right_column * (f32)mp_screen_width_00296D98, (mp_weapon_grid_top + mp_weapon_row_spacing * 3.0f) * (f32)mp_screen_height_00296D98,
                          mp_weapon_icon_width * (f32)mp_screen_width_00296D98, mp_weapon_icon_height * (f32)mp_screen_height_00296D98,
                          0, 0, mp_weapon_icon_uv_size, mp_weapon_icon_uv_size, 0x8066CCFF, mp_effect_tex0_00296D98(0x2B));
    } else {
        mp_draw_glyph_quad_float_00296D98(mp_weapon_right_column * (f32)mp_screen_width_00296D98, (mp_weapon_grid_top + mp_weapon_row_spacing * 3.0f) * (f32)mp_screen_height_00296D98,
                          mp_weapon_icon_width * (f32)mp_screen_width_00296D98, mp_weapon_icon_height * (f32)mp_screen_height_00296D98,
                          0, 0, mp_weapon_icon_uv_size, mp_weapon_icon_uv_size, 0x80808080, mp_effect_tex0_00296D98(0x2B));
    }
}
/* localdecomp:end mp_draw_loading_weapons */

/* localdecomp:start mp_draw_loading_tip */
extern s32 func_00120884(char *);
extern void mp_draw_text_box(s32, s32, s32, s32, unsigned long, char *, s32);
extern f32 mp_tip_box_left;
__asm__(".extern mp_tip_box_left, 4");
extern f32 mp_tip_box_top;
__asm__(".extern mp_tip_box_top, 4");
extern f32 mp_tip_box_width;
__asm__(".extern mp_tip_box_width, 4");
extern f32 mp_tip_box_height;
__asm__(".extern mp_tip_box_height, 4");
extern u8 mp_fit_text_box;
extern char mp_match_tip_text[];

/*
 * Fit the chosen localized tip into a box scaled to the screen dimensions. Restore the text
 * drawing flag afterwards.
 */
void mp_draw_loading_tip(void) {
    f32 screenWidth = (f32)mp_screen_width;
    f32 screenHeight = (f32)mp_screen_height;
    s32 left = (s32)(mp_tip_box_left * screenWidth);
    s32 top = (s32)(mp_tip_box_top * screenHeight);
    s32 width = (s32)(mp_tip_box_width * screenWidth);
    s32 height = (s32)(mp_tip_box_height * screenHeight);
    mp_fit_text_box = 1;
    mp_draw_text_box(left, top, width, height, 0x8066CCFF, mp_match_tip_text, func_00120884(mp_match_tip_text));
    mp_fit_text_box = 0;
}
/* localdecomp:end mp_draw_loading_tip */

/* localdecomp:start mp_scroll_map_backdrop */
extern s32 mp_screen_width_00297720[] __attribute__((section(".sdata")));
extern s32 mp_backdrop_span_ready;
__asm__(".extern mp_backdrop_span_ready, 4");
extern f32 mp_backdrop_span;
__asm__(".extern mp_backdrop_span, 4");
extern s32 mp_backdrop_width_ready;
__asm__(".extern mp_backdrop_width_ready, 4");
extern f32 mp_backdrop_width;
__asm__(".extern mp_backdrop_width, 4");
extern s32 mp_backdrop_height_ready;
__asm__(".extern mp_backdrop_height_ready, 4");
extern f32 mp_backdrop_height;
__asm__(".extern mp_backdrop_height, 4");
extern s32 mp_backdrop_second_x_ready;
__asm__(".extern mp_backdrop_second_x_ready, 4");
extern f32 mp_backdrop_second_x;
__asm__(".extern mp_backdrop_second_x, 4");
extern s32 mp_backdrop_half_height_ready;
__asm__(".extern mp_backdrop_half_height_ready, 4");
extern f32 mp_backdrop_half_height;
__asm__(".extern mp_backdrop_half_height, 4");
extern f32 mp_map_scroll_step;
__asm__(".extern mp_map_scroll_step, 4");
extern f32 mp_map_backdrop_x;
__asm__(".extern mp_map_backdrop_x, 4");
extern long mp_effect_tex0(s32);
/* The float parameters come first here: EABI passes them in $f12-$f15 either way, and only this
   order gives retail's argument moves (27F5E8.c's definition lists them last). */
extern void mp_draw_glyph_quad_float(f32 fx, f32 fy, f32 fw, f32 fh, s32 x, s32 y, s32 w, s32 h, unsigned long rgba, unsigned long tex);

/*
 * Scroll two copies of the map texture across the loading screen. A negative texture index skips
 * the backdrop.
 */
void mp_scroll_map_backdrop(s32 textureIndex)
{
    f32 firstHeight;
    f32 secondHeight;

    if (textureIndex < 0)
        return;
    if (!mp_backdrop_span_ready) {
        mp_backdrop_span_ready = 1;
        mp_backdrop_span = (f32)mp_screen_width_00297720[0] + (f32)mp_screen_width_00297720[0];
    }
    if (!mp_backdrop_width_ready) {
        mp_backdrop_width_ready = 1;
        mp_backdrop_width = (f32)mp_screen_width_00297720[0];
    }
    if (!mp_backdrop_height_ready) {
        mp_backdrop_height_ready = 1;
        mp_backdrop_height = (f32)mp_screen_width_00297720[1];
    }
    if (!mp_backdrop_second_x_ready) {
        mp_backdrop_second_x_ready = 1;
        mp_backdrop_second_x = mp_backdrop_span;
    }
    if (!mp_backdrop_half_height_ready) {
        mp_backdrop_half_height_ready = 1;
        mp_backdrop_half_height = (f32)mp_screen_width_00297720[1] * 0.5f;
    }
    mp_map_backdrop_x += mp_map_scroll_step;
    mp_backdrop_second_x += mp_map_scroll_step;
    /* Each image spans two screens. Move the departing image behind its partner. */
    if (fabs(mp_map_backdrop_x) > mp_backdrop_span)
        mp_map_backdrop_x = mp_backdrop_second_x + mp_backdrop_span;
    if (fabs(mp_backdrop_second_x) > mp_backdrop_span)
        mp_backdrop_second_x = mp_map_backdrop_x + mp_backdrop_span;
    firstHeight = (f32)mp_screen_width_00297720[1];
    mp_draw_glyph_quad_float(mp_map_backdrop_x, 0.0f, mp_backdrop_span, firstHeight, 0, 0, 0x100, 0x100, 0x69696969, mp_effect_tex0(textureIndex));
    secondHeight = (f32)mp_screen_width_00297720[1];
    mp_draw_glyph_quad_float(mp_backdrop_second_x, 0.0f, mp_backdrop_span, secondHeight, 0, 0, 0x100, 0x100, 0x69696969, mp_effect_tex0(textureIndex));
}
/* localdecomp:end mp_scroll_map_backdrop */
/* localdecomp:start mp_draw_splash_backdrop */
extern s32 mp_panorama_second_x_ready;
__asm__(".extern mp_panorama_second_x_ready, 4");
extern f32 mp_panorama_second_x;
__asm__(".extern mp_panorama_second_x, 4");
extern f32 mp_splash_panorama_x;
__asm__(".extern mp_splash_panorama_x, 4");
extern f32 mp_splash_scroll_step;
__asm__(".extern mp_splash_scroll_step, 4");
extern f32 mp_splash_logo_left;
__asm__(".extern mp_splash_logo_left, 4");
extern f32 mp_splash_logo_top;
__asm__(".extern mp_splash_logo_top, 4");
extern f32 mp_splash_logo_width;
__asm__(".extern mp_splash_logo_width, 4");
extern f32 mp_splash_logo_height;
__asm__(".extern mp_splash_logo_height, 4");
extern f32 mp_splash_spinner_x;
__asm__(".extern mp_splash_spinner_x, 4");
extern f32 mp_splash_spinner_y;
__asm__(".extern mp_splash_spinner_y, 4");
extern f32 mp_splash_spinner_size;
__asm__(".extern mp_splash_spinner_size, 4");
extern f32 mp_splash_fade;
/* The frame counter, read through %hi/%lo here (other files store it through $gp). */
extern s32 mp_frame_number_00297978;
__asm__(".extern mp_frame_number_00297978, 16");
extern void mp_queue_gs_register(s32, unsigned long);
extern void mp_darken_picture(s32, s32, s32, s32);
/* Floats first, as func_0027F5E8 above: EABI passes them in $f12-$f16 either way, and only this
   order evaluates them before the texture call, as retail does (284F58.c lists them last). */
extern void mp_draw_hud_quad_turned(f32 x, f32 y, f32 w, f32 h, f32 ang, s32 tw, s32 th, unsigned long tex);

/* The scrolling backdrop: two copies of a 2x2 tiled picture side by side, then a full-screen
   tint and a turning sprite. */
/*
 * Scroll a four-tile panorama, darken it according to the splash fade, then draw the logo and a
 * spinner that turns once every 120 frames.
 */
void mp_draw_splash_backdrop(void) {
    f32 screenWidth;
    f32 halfHeight;
    f32 span;
    /* x0, y0 and x1 serve both sprites: set twice, they are not tied to their loads. */
    f32 left, top, width, height;

    halfHeight = (f32)mp_screen_width_00297720[1] * 0.5f;
    screenWidth = (f32)mp_screen_width_00297720[0];
    span = screenWidth + screenWidth;
    if (!mp_panorama_second_x_ready) {
        mp_panorama_second_x = span;
        mp_panorama_second_x_ready = 1;
    }
    mp_splash_panorama_x += mp_splash_scroll_step;
    mp_panorama_second_x += mp_splash_scroll_step;
    if (fabs(mp_splash_panorama_x) > span)
        mp_splash_panorama_x = mp_panorama_second_x + span;
    if (fabs(mp_panorama_second_x) > span)
        mp_panorama_second_x = mp_splash_panorama_x + span;
    mp_queue_gs_register(8, 5);
    mp_queue_gs_register(0x42, 0x8000000044UL);
    mp_queue_gs_register(0x47, 0x3004B);
    mp_draw_glyph_quad_float(mp_splash_panorama_x, 0.0f, screenWidth, halfHeight, 0, 0, 0x100, 0x100, 0x69696969, mp_effect_tex0(0x2D));
    mp_draw_glyph_quad_float(mp_splash_panorama_x + screenWidth, 0.0f, screenWidth, halfHeight, 0, 0, 0x100, 0x100, 0x69696969, mp_effect_tex0(0x2C));
    mp_draw_glyph_quad_float(mp_splash_panorama_x, halfHeight, screenWidth, halfHeight, 0, 0, 0x100, 0x100, 0x69696969, mp_effect_tex0(0x2F));
    mp_draw_glyph_quad_float(mp_splash_panorama_x + screenWidth, halfHeight, screenWidth, halfHeight, 0, 0, 0x100, 0x100, 0x69696969, mp_effect_tex0(0x2E));
    mp_draw_glyph_quad_float(mp_panorama_second_x, 0.0f, screenWidth, halfHeight, 0, 0, 0x100, 0x100, 0x69696969, mp_effect_tex0(0x2D));
    mp_draw_glyph_quad_float(mp_panorama_second_x + screenWidth, 0.0f, screenWidth, halfHeight, 0, 0, 0x100, 0x100, 0x69696969, mp_effect_tex0(0x2C));
    mp_draw_glyph_quad_float(mp_panorama_second_x, halfHeight, screenWidth, halfHeight, 0, 0, 0x100, 0x100, 0x69696969, mp_effect_tex0(0x2F));
    mp_draw_glyph_quad_float(mp_panorama_second_x + screenWidth, halfHeight, screenWidth, halfHeight, 0, 0, 0x100, 0x100, 0x69696969, mp_effect_tex0(0x2E));
    mp_darken_picture(0, 0, 0, (s32)((mp_splash_fade * 0.5f + 0.5f) * 128.0f));
    left = mp_splash_logo_left * (f32)mp_screen_width_00297720[0];
    top = mp_splash_logo_top * (f32)mp_screen_width_00297720[1];
    width = mp_splash_logo_width * (f32)mp_screen_width_00297720[0];
    height = mp_splash_logo_height * (f32)mp_screen_width_00297720[1];
    mp_draw_glyph_quad_float(left, top, width, height, 0, 0, 0x100, 0x100, 0x8066CCFF, mp_effect_tex0(0x30));
    left = mp_splash_spinner_x * (f32)mp_screen_width_00297720[0] * 16.0f;
    top = mp_splash_spinner_y * (f32)mp_screen_width_00297720[1] * 16.0f;
    width = mp_splash_spinner_size * (f32)mp_screen_width_00297720[0] * 16.0f;
    mp_draw_hud_quad_turned(left, top, width, width, (f32)(mp_frame_number_00297978 % 120) * -6.2831855f / 120.0f, 0x80, 0x80, mp_effect_tex0(0x31));
}
/* localdecomp:end mp_draw_splash_backdrop */

/* localdecomp:start mp_draw_match_loading_caption */
#ifdef VERSION_ASIA
extern s32 D_L39_00246780_00297E28[] __attribute__((section(".sdata")));
extern u8 mp_caption_1_ucs2[] __attribute__((section(".sdata")));
__asm__(".extern mp_caption_1_ucs2, 4");
extern u8 mp_caption_1_text[] __attribute__((section(".sdata")));
__asm__(".extern mp_caption_1_text, 4");
extern u8 mp_caption_2_ucs2[] __attribute__((section(".sdata")));
__asm__(".extern mp_caption_2_ucs2, 4");
extern u8 mp_caption_2_text[] __attribute__((section(".sdata")));
__asm__(".extern mp_caption_2_text, 4");
extern void ucs2_to_charset(void *, void *);
__asm__(".extern D_L39_00246780_00297E28, 4");
extern s32 mp_match_loading_caption_alpha_us;
__asm__(".extern mp_match_loading_caption_alpha_us, 4");
extern s32 mp_match_loading_caption_pulse_dir_us;
__asm__(".extern mp_match_loading_caption_pulse_dir_us, 4");
extern f32 mp_match_loading_caption_height_fraction_us;
__asm__(".extern mp_match_loading_caption_height_fraction_us, 4");

void mp_draw_match_loading_caption(s32 *p) {
    s32 col = (mp_match_loading_caption_alpha_us << 24) | 0x66CCFF;
    mp_match_loading_caption_alpha_us += mp_match_loading_caption_pulse_dir_us * 2;
    if (mp_match_loading_caption_alpha_us < 32) { mp_match_loading_caption_pulse_dir_us = 1; } else if (mp_match_loading_caption_alpha_us > 128) { mp_match_loading_caption_pulse_dir_us = -1; }
    ucs2_to_charset(mp_caption_1_ucs2, mp_caption_1_text);
    ucs2_to_charset(mp_caption_2_ucs2, mp_caption_2_text);
    font_print_centered_mp(*p, (s32)(mp_match_loading_caption_height_fraction_us * (f32)D_L39_00240484), col, D_L39_00246780_00297E28[mp_menu_language_index_us[0]], -1, 1.2f);
}
#else
__asm__(".extern mp_loading_strings, 4");
__asm__(".extern mp_screen_height, 16");
__asm__(".extern mp_loading_strings, 4");
extern s32 mp_match_caption_alpha;
__asm__(".extern mp_match_caption_alpha, 4");
extern s32 mp_match_pulse_direction;
__asm__(".extern mp_match_pulse_direction, 4");
extern f32 mp_match_caption_y;
__asm__(".extern mp_match_caption_y, 4");

/* Pulse the localized loading message at the horizontal center supplied by the caller. */
void mp_draw_match_loading_caption(s32 *centerX) {
    s32 colour = (mp_match_caption_alpha << 24) | 0x66CCFF;
    mp_match_caption_alpha += mp_match_pulse_direction * 2;
    if (mp_match_caption_alpha < 32) { mp_match_pulse_direction = 1; } else if (mp_match_caption_alpha > 128) { mp_match_pulse_direction = -1; }
    mp_draw_centered_text(*centerX, (s32)(mp_match_caption_y * (f32)mp_screen_height), colour, mp_loading_strings[mp_menu_language_index[0]], -1, 1.2f);
}
#endif
/* localdecomp:end mp_draw_match_loading_caption */

/* localdecomp:start mp_draw_loading_grid */
__asm__(".extern mp_screen_width, 16");
__asm__(".extern mp_screen_height, 16");
extern void mp_draw_flat_box(s32, s32, s32, s32, unsigned long);
extern void mp_draw_centered_label(s32, s32, s32, s32, s32, f32);
extern f32 mp_loading_row_spacing;
__asm__(".extern mp_loading_row_spacing, 4");
extern f32 mp_loading_divider_top;
__asm__(".extern mp_loading_divider_top, 4");
extern f32 mp_loading_rules_left;
__asm__(".extern mp_loading_rules_left, 4");
extern f32 mp_loading_divider_width;
__asm__(".extern mp_loading_divider_width, 4");
extern f32 mp_weapon_grid_center;
__asm__(".extern mp_weapon_grid_center, 4");
extern f32 mp_weapon_grid_line_bottom;
__asm__(".extern mp_weapon_grid_line_bottom, 4");
extern f32 mp_weapon_grid_line_top;
__asm__(".extern mp_weapon_grid_line_top, 4");
extern f32 mp_weapon_grid_line_right;
__asm__(".extern mp_weapon_grid_line_right, 4");
extern f32 mp_weapon_grid_line_left;
__asm__(".extern mp_weapon_grid_line_left, 4");
extern f32 mp_weapon_grid_line_spacing;
__asm__(".extern mp_weapon_grid_line_spacing, 4");
extern f32 mp_weapon_heading_y;
__asm__(".extern mp_weapon_heading_y, 4");

/*
 * Draw the requested number of rule dividers beside a four-row weapon panel. Center the heading
 * above its icons.
 */
void mp_draw_loading_grid(s32 dividerCount) {
    s32 divider;
    s32 weaponRow;
    s32 left;
    s32 widthOrRight;
    s32 top;
    for (divider = 0; divider < dividerCount; divider++) {
        left = (s32)(mp_loading_rules_left * (f32)mp_screen_width);
        widthOrRight = (s32)(mp_loading_divider_width * (f32)mp_screen_width);
        top = (s32)((mp_loading_divider_top + (f32)divider * mp_loading_row_spacing) * (f32)mp_screen_height);
        mp_draw_flat_box(top, top + 2, left, left + widthOrRight, 0x332299DE);
    }
    left = (s32)(mp_weapon_grid_center * (f32)mp_screen_width);
    mp_draw_flat_box((s32)(mp_weapon_grid_line_top * (f32)mp_screen_height), (s32)(mp_weapon_grid_line_bottom * (f32)mp_screen_height), left, left + 2, 0x80808080);
    left = (s32)(mp_weapon_grid_line_left * (f32)mp_screen_width);
    widthOrRight = (s32)(mp_weapon_grid_line_right * (f32)mp_screen_width);
    for (weaponRow = 0; weaponRow < 4; weaponRow++) {
        top = (s32)((mp_weapon_grid_line_top + mp_weapon_grid_line_spacing * (f32)weaponRow) * (f32)mp_screen_height);
        mp_draw_flat_box(top, top + 2, left, widthOrRight, 0x80808080);
    }
    ((void (*)(s32, s32, unsigned long, char *, s32, f32))mp_draw_centered_label)((s32)(mp_weapon_grid_center * (f32)mp_screen_width), (s32)(mp_weapon_heading_y * (f32)mp_screen_height), 0x8066CCFF, (&mp_match_loading_screen.unk_2C0[1]), -1, 0.9f);
}
/* localdecomp:end mp_draw_loading_grid */

/* localdecomp:start mp_select_loading_tip */
extern void sce_cd_read_clock(u8 *);
extern void func_0019D500(s32);
extern s32 mp_random_below(s32);
extern struct MpMatchSettings *net_game_settings_00297E28;
__asm__(".extern net_game_settings_00297E28, 16");
extern struct MpPlayerProfiles mp_player_profiles;

/*
 * Return a text ID for the current mode and rule variant the first time it appears. Mark it seen
 * in the profile. Later visits pick one of 36 general tips.
 */
s32 mp_select_loading_tip(void) {
    u8 clockBytes[8];
    struct NetGameSetting *settings;
    sce_cd_read_clock(clockBytes);
    func_0019D500((clockBytes[1] << 24 | clockBytes[2] << 16 | clockBytes[3] << 8 | clockBytes[5]) ^ *(volatile s32 *)0x10000800 /* T0_COUNT */);
    settings = net_game_settings_00297E28;
    /* The room stores its mode at 0x180 and the variant and kill limit at 0x196 and 0x197. */
    switch (settings->state) {
    case 0:
        if (settings->unk_196 == 0) {
            if (mp_player_profiles.siege_seen == 0) {
                mp_player_profiles.siege_seen = 1;
                return 0x18DE;
            }
        } else {
            if (mp_player_profiles.siege_variant_seen == 0) {
                mp_player_profiles.siege_variant_seen = 1;
                return 0x18DF;
            }
        }
        break;
    case 1:
        if (settings->unk_196 == 0) {
            if (mp_player_profiles.ctf_seen == 0) {
                mp_player_profiles.ctf_seen = 1;
                return 0x18E0;
            }
        } else {
            if (mp_player_profiles.ctf_variant_seen == 0) {
                mp_player_profiles.ctf_variant_seen = 1;
                return 0x18E1;
            }
        }
        break;
    case 2:
        if (settings->unk_197 != 0) {
            if (mp_player_profiles.limited_deathmatch_seen == 0) {
                mp_player_profiles.limited_deathmatch_seen = 1;
                return 0x18E2;
            }
        } else {
            if (mp_player_profiles.unlimited_deathmatch_seen == 0) {
                mp_player_profiles.unlimited_deathmatch_seen = 1;
                return 0x18E3;
            }
        }
        break;
    }
    return mp_random_below(0x24) + 0x18E4;
}
/* localdecomp:end mp_select_loading_tip */

/* localdecomp:start mp_draw_loading_rules */
__asm__(".extern mp_screen_width, 16");
__asm__(".extern mp_screen_height, 16");
__asm__(".extern mp_loading_row_spacing, 4");
__asm__(".extern mp_loading_rules_left, 4");
extern f32 mp_loading_rules_top;
__asm__(".extern mp_loading_rules_top, 4");
extern f32 mp_loading_rules_width;
__asm__(".extern mp_loading_rules_width, 4");
__asm__(".extern mp_loading_row_spacing, 4");
__asm__(".extern mp_loading_rules_left, 4");
extern f32 mp_loading_rule_scale;
__asm__(".extern mp_loading_rule_scale, 4");
/*
 * Draw the visible rows of the match preview. Right-align the map, mode and limits opposite their
 * labels. The remaining rows use full lines of text.
 */
void mp_draw_loading_rules(void) {
    extern void mp_draw_left_text(unsigned long, char *, s32, f32, f32, f32);
    extern void mp_draw_right_label(s32, s32, unsigned long, s32, s32);
    s32 left = (s32)(mp_loading_rules_left * (f32)mp_screen_width);
    s32 right = (s32)((mp_loading_rules_left + mp_loading_rules_width) * (f32)mp_screen_width);
    f32 top = mp_loading_rules_top;
    f32 screenHeight = (f32)mp_screen_height;
    s32 y;
    s32 row;
    row = 0;
    /* Keep each row at its assigned height even when an earlier row is hidden. */
    if (mp_match_loading_screen.unk_00 == 0) {
        y = (s32)((top + mp_loading_row_spacing * (f32)row) * screenHeight);
        mp_draw_left_text(0x8066CCFFUL, (&mp_match_loading_screen.unk_2E0[1]), -1, (f32)left, (f32)y, mp_loading_rule_scale);
        mp_draw_right_label(right, y, 0x8066CCFFUL, (s32)(mp_match_loading_screen.map_name0 + (mp_match_loading_screen.map_index << 5)), -1);
    }
    row = 1;
    if (mp_match_loading_screen.unk_01 == 0) {
        y = (s32)((mp_loading_rules_top + mp_loading_row_spacing * (f32)row) * (f32)mp_screen_height);
        mp_draw_left_text(0x8066CCFFUL, (&mp_match_loading_screen.unk_300[1]), -1, (f32)left, (f32)y, mp_loading_rule_scale);
        mp_draw_right_label(right, y, 0x8066CCFFUL, (s32)mp_match_loading_screen.mode_text, -1);
    }
    row = 2;
    if (mp_match_loading_screen.unk_02 == 0) {
        y = (s32)((mp_loading_rules_top + mp_loading_row_spacing * (f32)row) * (f32)mp_screen_height);
        mp_draw_left_text(0x8066CCFFUL, ((s8 *)&mp_match_loading_screen.unk_320[1]), -1, (f32)left, (f32)y, mp_loading_rule_scale);
        mp_draw_right_label(right, y, 0x8066CCFFUL, (s32)mp_match_loading_screen.score_text, -1);
    }
    row = 3;
    if (mp_match_loading_screen.unk_03 == 0) {
        y = (s32)((mp_loading_rules_top + mp_loading_row_spacing * (f32)row) * (f32)mp_screen_height);
        mp_draw_left_text(0x8066CCFFUL, ((s8 *)&mp_match_loading_screen.unk_340[1]), -1, (f32)left, (f32)y, mp_loading_rule_scale);
        mp_draw_right_label(right, y, 0x8066CCFFUL, (s32)mp_match_loading_screen.time_text, -1);
    }
    row = 4;
    if (mp_match_loading_screen.unk_04 == 0) {
        y = (s32)((mp_loading_rules_top + mp_loading_row_spacing * (f32)row) * (f32)mp_screen_height);
        mp_draw_left_text(0x8066CCFFUL, mp_match_loading_screen.option22_text, -1, (f32)left, (f32)y, mp_loading_rule_scale);
    }
    row = 5;
    if (mp_match_loading_screen.unk_05 == 0) {
        y = (s32)((mp_loading_rules_top + mp_loading_row_spacing * (f32)row) * (f32)mp_screen_height);
        mp_draw_left_text(0x8066CCFFUL, mp_match_loading_screen.option0_text, -1, (f32)left, (f32)y, mp_loading_rule_scale);
    }
    row = 6;
    if (mp_match_loading_screen.unk_06 == 0) {
        y = (s32)((mp_loading_rules_top + mp_loading_row_spacing * (f32)row) * (f32)mp_screen_height);
        mp_draw_left_text(0x8066CCFFUL, mp_match_loading_screen.option7_text, -1, (f32)left, (f32)y, mp_loading_rule_scale);
    }
    row = 7;
    if (mp_match_loading_screen.unk_07 == 0) {
        y = (s32)((mp_loading_rules_top + mp_loading_row_spacing * (f32)row) * (f32)mp_screen_height);
        mp_draw_left_text(0x8066CCFFUL, mp_match_loading_screen.option12_text, -1, (f32)left, (f32)y, mp_loading_rule_scale);
    }
    row = 8;
    if (mp_match_loading_screen.unk_08 == 0) {
        y = (s32)((mp_loading_rules_top + mp_loading_row_spacing * (f32)row) * (f32)mp_screen_height);
        mp_draw_left_text(0x8066CCFFUL, mp_match_loading_screen.option19_text, -1, (f32)left, (f32)y, mp_loading_rule_scale);
    }
    row = 9;
    if (mp_match_loading_screen.unk_09 == 0) {
        y = (s32)((mp_loading_rules_top + mp_loading_row_spacing * (f32)row) * (f32)mp_screen_height);
        mp_draw_left_text(0x8066CCFFUL, ((s8 *)&mp_match_loading_screen.unk_280[1]), -1, (f32)left, (f32)y, mp_loading_rule_scale);
    }
    row = 10;
    if (mp_match_loading_screen.unk_0A == 0) {
        y = (s32)((mp_loading_rules_top + mp_loading_row_spacing * (f32)row) * (f32)mp_screen_height);
        mp_draw_left_text(0x8066CCFFUL, ((s8 *)&mp_match_loading_screen.unk_2A0[1]), -1, (f32)left, (f32)y, mp_loading_rule_scale);
    }
}
/* localdecomp:end mp_draw_loading_rules */
