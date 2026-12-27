#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/draw_splash_caption_mp.h"
#include "structs/shared_render_records.h"
#include "structs/globals_ui.h"
#include "structs/globals_vehicles.h"
#include "structs/mp_loading_types.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"

/* declared by functions of L39_00677D08.c, which this file was cut from */
void transition_scene_load_mp(s32, s32);
extern void draw_splash_caption_mp(void);

/* localdecomp:start func_L39_00677F28 */
extern void font_print_centered_mp(s32, s32, s32, s32, s32, f32);
extern s32 mp_splash_caption_alpha;
__asm__(".extern D_L39_00246618, 4");
extern s32 mp_splash_caption_pulse_dir;
__asm__(".extern D_L39_0024661C, 4");
extern f32 mp_splash_caption_height_fraction;
__asm__(".extern D_L39_00246620, 4");
extern s32 mp_loading_caption_by_language[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_00246600, 4");
extern s32 screen_width_l39;
extern s32 screen_height_l39;
extern u8 mp_menu_language_index[];

/* Draws the caption in the menu language at the middle of the screen, pulsing its alpha between
   32 and 128. */
void draw_splash_caption_mp(void) {
    s32 color = (mp_splash_caption_alpha << 24) | 0x66CCFF;
    s32 center_x = screen_width_l39 >> 1;
    mp_splash_caption_alpha += mp_splash_caption_pulse_dir * 2;
    if (mp_splash_caption_alpha < 32) { mp_splash_caption_pulse_dir = 1; } else if (mp_splash_caption_alpha > 128) { mp_splash_caption_pulse_dir = -1; }
    font_print_centered_mp(center_x, (s32)(mp_splash_caption_height_fraction * (f32)screen_height_l39), color, mp_loading_caption_by_language[mp_menu_language_index[0]], -1, 1.2f);
}
/* localdecomp:end func_L39_00677F28 */

/* localdecomp:start func_L39_00677FD8 */
typedef struct {
    u8 pad0[0xC];
    s32 map_index;
    s32 timer;
    s32 phase;
    u8 pad18[8];
    f32 camera_x;
    f32 camera_y;
    s32 camera_z;
    u8 pad2C[4];
    f32 rotation_x;
    f32 rotation_y;
    f32 rotation_z;
    u8 pad3C[4];
    char unk_40[0x20];
    char unk_60[0x20];
    char unk_80[0x20];
    char unk_A0[0x20];
    char unk_C0[0x20];
    char unk_E0[0x20];
    char unk_100[0x20];
    char unk_120[0x20];
    char unk_140[0x20];
    char unk_160[0x20];
    char text[0x20];
    char text2[0x20];
    char text3[0x20];
    char unk_1E0[0x20];
    char unk_200[0x20];
    char unk_220[0x20];
    char unk_240[0x21];
    char unk_261[0x20];
    char unk_281[0x20];
    char unk_2A1[0x20];
    char unk_2C1[0x20];
    char unk_2E1[0x20];
    char unk_301[0x20];
    char unk_321[0x20];
    char unk_341[0x20];
    char unk_361[0x20];
    char unk_381[0x20];
    char unk_3A1[0x20];
    char unk_3C1[0x20];
    char unk_3E1[0x20];
    char unk_401[0x20];
    char unk_421[0x20];
    u8 pad441[0x160];
    char unk_5A1[0x20];
    u8 pad5C1[0xE3];
    s32 unk_6A4;
    s32 time_limit;
    u8 unk_6AC;
    u8 unk_6AD;
    u8 unk_6AE;
    u8 unk_6AF;
    u8 unk_6B0;
    u8 unk_6B1;
    u8 unk_6B2;
    u8 unk_6B3;
} MpMatchLoadingScreen;


extern MpMatchLoadingScreen D_L39_00352CE0;
extern struct MpMatchSettings *mp_staging_match_settings;
extern struct MpNetworkState mp_network_state;
extern s32 D_L39_0024062C[2];
extern char D_L39_00246628[];
extern char D_L39_00246630[];
extern char D_L39_00246638[];
extern char D_L39_00246640[];
extern s32 text_get(s32);
extern s32 mp_strcpy(char *, s32);
extern s32 mp_sprintf(char *, char *, ...);
extern void select_loading_rows_mp(void);
extern s32 select_loading_tip_mp(void);
extern s32 weapon_enabled_mp();

/* Builds the match loading screen from the match settings: the map and rule texts in the
   player's language, which rows to hide, a tip and the enabled weapons. Returns 1. */
s32 init_match_loading_screen_mp(void) {
    MpMatchLoadingScreen *screen;
    transition_scene_load_mp(0, 0);
    screen = &D_L39_00352CE0;
    screen->camera_y = 0.0f;
    screen->timer = 0xC;
    screen->camera_x = -4.0f;
    screen->rotation_z = screen->camera_y;
    screen->rotation_y = screen->camera_y;
    screen->rotation_x = screen->camera_y;
    screen->camera_z = 0;
    screen->phase = 0;
    screen->time_limit = 0;
    screen->map_index = mp_staging_match_settings->level % 10;
    mp_strcpy(screen->unk_40, text_get(0xBB1));
    mp_strcpy(screen->unk_60, text_get(0xBB2));
    mp_strcpy(screen->unk_80, text_get(0xDA));
    mp_strcpy(screen->unk_A0, text_get(0xBB4));
    mp_strcpy(screen->unk_C0, text_get(0xD8));
    mp_strcpy(screen->unk_E0, text_get(0xD4));
    mp_strcpy(screen->unk_100, text_get(0x18C4));
    mp_strcpy(screen->unk_120, text_get(0x18C5));
    mp_strcpy(screen->unk_140, text_get(0x18C6));
    mp_strcpy(screen->unk_160, text_get(0x18C7));
    mp_strcpy(screen->unk_2C1, text_get(0x116D));
    mp_strcpy(screen->unk_2E1, text_get(0xFE9));
    mp_strcpy(screen->unk_301, text_get(0xFEA));
    if (mp_staging_match_settings->mode == 1) {
        mp_strcpy(screen->unk_321, text_get(0x1656));
    } else {
        mp_strcpy(screen->unk_321, text_get(0xF52));
    }
    mp_strcpy(D_L39_00352CE0.unk_341, text_get(0x10E7));
    mp_strcpy(D_L39_00352CE0.unk_361, text_get(0x1642));
    mp_strcpy(D_L39_00352CE0.unk_381, text_get(0x1673));
    mp_strcpy(D_L39_00352CE0.unk_3A1, text_get(0xF37));
    mp_strcpy(D_L39_00352CE0.unk_3C1, text_get(0x17F0));
    mp_strcpy(D_L39_00352CE0.unk_3E1, text_get(0x17F1));
    mp_strcpy(D_L39_00352CE0.unk_401, text_get(0x1931));
    mp_strcpy(D_L39_00352CE0.unk_421, text_get(0x17F2));
    switch (mp_staging_match_settings->mode) {
    case 0:
        if (mp_staging_match_settings->options.variant == 0) {
            mp_sprintf(D_L39_00352CE0.text, D_L39_00246628, text_get(0x1024), text_get(0x1658));
        } else {
            mp_sprintf(D_L39_00352CE0.text, D_L39_00246628, text_get(0x1024), text_get(0x18B6));
        }
        break;
    case 1:
        if (mp_staging_match_settings->options.variant == 0) {
            mp_sprintf(D_L39_00352CE0.text, D_L39_00246628, text_get(0x10E2), text_get(0x1658));
        } else {
            mp_sprintf(D_L39_00352CE0.text, D_L39_00246628, text_get(0x10E2), text_get(0x1659));
        }
        if (mp_staging_match_settings->options.capture_limit == 0) {
            mp_sprintf(D_L39_00352CE0.text3, D_L39_00246638, text_get(0x1657));
        } else {
            mp_sprintf(D_L39_00352CE0.text3, D_L39_00246630, mp_staging_match_settings->options.capture_limit);
        }
        break;
    case 2:
        mp_strcpy(D_L39_00352CE0.text, text_get(0x1026));
        if (mp_staging_match_settings->options.frag_limit != 0) {
            mp_sprintf(D_L39_00352CE0.text3, D_L39_00246630, mp_staging_match_settings->options.frag_limit);
        } else {
            mp_strcpy(D_L39_00352CE0.text3, text_get(0x1328));
        }
        break;
    }
    if (mp_staging_match_settings->player_names != 0) {
        mp_sprintf(D_L39_00352CE0.unk_1E0, D_L39_00246640, text_get(0x1642), text_get(0xF3E));
    } else {
        mp_sprintf(D_L39_00352CE0.unk_1E0, D_L39_00246640, text_get(0x1642), text_get(0xF3F));
    }
    if (mp_staging_match_settings->options.vehicles[0] != 0) {
        mp_sprintf(D_L39_00352CE0.unk_200, text_get(0x1673));
    } else {
        mp_sprintf(D_L39_00352CE0.unk_200, text_get(0x1674));
    }
    if (mp_staging_match_settings->options.nodes != 0) {
        mp_sprintf(D_L39_00352CE0.unk_220, text_get(0x192E));
    } else {
        mp_sprintf(D_L39_00352CE0.unk_220, text_get(0x192D));
    }
    if (mp_staging_match_settings->options.base_defenses != 0) {
        mp_sprintf(D_L39_00352CE0.unk_240, text_get(0x1933));
    } else {
        mp_sprintf(D_L39_00352CE0.unk_240, text_get(0x1934));
    }
    if (mp_staging_match_settings->options.unlimited_ammo != 0) {
        mp_sprintf(D_L39_00352CE0.unk_261, text_get(0x17F1));
    }
    if (mp_staging_match_settings->options.charge_boots != 0) {
        mp_sprintf(D_L39_00352CE0.unk_281, text_get(0x1931));
    }
    if (mp_staging_match_settings->options.spawn_with_weapons != 0) {
        mp_sprintf(D_L39_00352CE0.unk_2A1, text_get(0x192F));
    }
    D_L39_00352CE0.time_limit = 0;
    if (mp_network_state.offline == 0) {
        D_L39_00352CE0.time_limit = (mp_network_state.room_options & 7) * 5;
    } else {
        D_L39_00352CE0.time_limit = D_L39_0024062C[1];
    }
    if (D_L39_00352CE0.time_limit != 0) {
        mp_sprintf(D_L39_00352CE0.text2, text_get(0x116B), D_L39_00352CE0.time_limit);
    } else {
        mp_sprintf(D_L39_00352CE0.text2, text_get(0xF3F));
    }
    select_loading_rows_mp();
    D_L39_00352CE0.unk_6A4 = select_loading_tip_mp();
    mp_strcpy(D_L39_00352CE0.unk_5A1, text_get(D_L39_00352CE0.unk_6A4));
    D_L39_00352CE0.unk_6AC = weapon_enabled_mp(3);
    D_L39_00352CE0.unk_6AD = weapon_enabled_mp(1);
    D_L39_00352CE0.unk_6AE = weapon_enabled_mp(2);
    D_L39_00352CE0.unk_6AF = weapon_enabled_mp(4);
    D_L39_00352CE0.unk_6B0 = weapon_enabled_mp(5);
    D_L39_00352CE0.unk_6B1 = weapon_enabled_mp(6);
    D_L39_00352CE0.unk_6B2 = weapon_enabled_mp(9);
    D_L39_00352CE0.unk_6B3 = weapon_enabled_mp(7);
    return 1;
}
/* localdecomp:end func_L39_00677FD8 */

/* localdecomp:start func_L39_006787B0 */
#include "vu0.h"
typedef struct {
    u8 unk_00, unk_01, unk_02, unk_03, unk_04, unk_05, unk_06, unk_07, unk_08, unk_09, unk_0A;
    u8 pad[0x6A8 - 0xB];
    s32 time_limit;
} DrawSplashCaptionMpPreviewHiddenRows;
extern struct MpMatchSettings *mp_match_settings_ptr_006787B0;
__asm__(".extern D_L39_00241640_006787B0, 16");

/* Marks which of the 11 rows of the match preview are hidden (1 = hidden), depending on the
   match mode and on rules left at their defaults. */
void select_loading_rows_mp(void) {
    struct MpMatchSettings *settings = mp_match_settings_ptr_006787B0;
    switch (settings->mode) {
    case 0: {
        DrawSplashCaptionMpPreviewHiddenRows *screen;
        *(u8 *)&D_L39_00352CE0 = 0;
        screen = (DrawSplashCaptionMpPreviewHiddenRows *)&D_L39_00352CE0;
        screen->unk_01 = 0;
        screen->unk_02 = 1;
        screen->unk_03 = screen->time_limit == 0;
        screen->unk_04 = settings->player_names != 0;
        screen->unk_05 = settings->options.vehicles[0] != 0;
        screen->unk_06 = settings->options.nodes != 0;
        screen->unk_07 = settings->options.base_defenses != 0;
        screen->unk_08 = settings->options.unlimited_ammo == 0;
        screen->unk_09 = settings->options.charge_boots == 0;
        screen->unk_0A = settings->options.spawn_with_weapons == 0;
        break;
    }
    case 1: {
        DrawSplashCaptionMpPreviewHiddenRows *screen;
        *(u8 *)&D_L39_00352CE0 = 0;
        screen = (DrawSplashCaptionMpPreviewHiddenRows *)&D_L39_00352CE0;
        screen->unk_01 = 0;
        screen->unk_02 = 0;
        screen->unk_03 = screen->time_limit == 0;
        screen->unk_04 = settings->player_names != 0;
        screen->unk_05 = settings->options.vehicles[0] != 0;
        screen->unk_06 = settings->options.nodes != 0;
        screen->unk_07 = settings->options.base_defenses == 0;
        screen->unk_08 = settings->options.unlimited_ammo == 0;
        screen->unk_09 = settings->options.charge_boots == 0;
        screen->unk_0A = settings->options.spawn_with_weapons == 0;
        break;
    }
    case 2: {
        DrawSplashCaptionMpPreviewHiddenRows *screen;
        *(u8 *)&D_L39_00352CE0 = 0;
        screen = (DrawSplashCaptionMpPreviewHiddenRows *)&D_L39_00352CE0;
        screen->unk_01 = 0;
        screen->unk_02 = 0;
        screen->unk_03 = screen->time_limit == 0;
        screen->unk_04 = settings->player_names != 0;
        screen->unk_05 = settings->options.vehicles[0] != 0;
        screen->unk_06 = settings->options.nodes == 0;
        screen->unk_07 = settings->options.base_defenses == 0;
        screen->unk_08 = settings->options.unlimited_ammo == 0;
        screen->unk_09 = settings->options.charge_boots == 0;
        screen->unk_0A = settings->options.spawn_with_weapons == 0;
        break;
    }
    }
}
/* localdecomp:end func_L39_006787B0 */

/* localdecomp:start func_L39_006788F8 */
extern s32 timer_tick(void *);
extern void screen_fade_set(f32);
extern MpLoadingFade D_L39_00352CE0_006788F8;

/* Per-frame update of the match loading screen: a first delay, a 25-frame fade in, a 250-frame
   hold, then a 25-frame fade out once the argument says loading is ready. Returns 1 when
   finished. */
s32 update_match_loading_screen_mp(s32 ready) {
    MpLoadingFade *screen = &D_L39_00352CE0_006788F8;
    s32 done = 0;
    switch (screen->state) {
    case 0:
        if (timer_tick(&screen->timer)) {
            screen->state = 1;
            screen->timer = 25;
        }
        screen_fade_set(1.0f);
        break;
    case 1:
        if (timer_tick(&screen->timer)) {
            screen->state = 2;
            screen->timer = 250;
        }
        screen_fade_set((f32)screen->timer / 25.0f);
        break;
    case 2:
        if (timer_tick(&screen->timer)) {
            screen->state = 3;
            screen->timer = 25;
        }
        screen_fade_set(0.0f);
        break;
    case 3:
        if (ready != 0) {
            if (timer_tick(&screen->timer)) {
                done = 1;
            }
        }
        screen_fade_set(1.0f - (f32)screen->timer / 25.0f);
        break;
    }
    return done;
}
/* localdecomp:end func_L39_006788F8 */

/* localdecomp:start func_L39_00678A50 */
extern MpMatchLoadingScreen D_L39_00352CE0_00678A50;
extern s32 screen_width_l39_00678A50;
extern s32 screen_height_l39_00678A50;
extern f32 D_L39_00246648_00678A50;
__asm__(".extern D_L39_00246648_00678A50, 4");
extern f32 D_L39_0024664C_00678A50;
__asm__(".extern D_L39_0024664C_00678A50, 4");
extern f32 D_L39_00246650_00678A50;
__asm__(".extern D_L39_00246650_00678A50, 4");
extern f32 D_L39_00246654_00678A50;
__asm__(".extern D_L39_00246654_00678A50, 4");
extern f32 D_L39_00246658_00678A50;
__asm__(".extern D_L39_00246658_00678A50, 4");
extern f32 D_L39_0024665C_00678A50;
__asm__(".extern D_L39_0024665C_00678A50, 4");
extern s32 D_L39_00246660_00678A50;
__asm__(".extern D_L39_00246660_00678A50, 4");
extern unsigned long texture_tex0_get_00678A50(s32);
extern void draw_textured_rect_mp_00678A50(f32, f32, f32, f32, s32, s32, s32, s32, long, unsigned long);

/* Draws the eight weapon icons of the match preview in two columns of four, tinted when the
   weapon is enabled and grey when it is not. */
void draw_loading_weapons_mp(void) {
    if (D_L39_00352CE0_00678A50.unk_6AC) {
        draw_textured_rect_mp_00678A50(D_L39_00246658_00678A50 * (f32)screen_width_l39_00678A50, D_L39_00246650_00678A50 * (f32)screen_height_l39_00678A50,
                          D_L39_00246648_00678A50 * (f32)screen_width_l39_00678A50, D_L39_0024664C_00678A50 * (f32)screen_height_l39_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x8066CCFF, texture_tex0_get_00678A50(0x24));
    } else {
        draw_textured_rect_mp_00678A50(D_L39_00246658_00678A50 * (f32)screen_width_l39_00678A50, D_L39_00246650_00678A50 * (f32)screen_height_l39_00678A50,
                          D_L39_00246648_00678A50 * (f32)screen_width_l39_00678A50, D_L39_0024664C_00678A50 * (f32)screen_height_l39_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x80808080, texture_tex0_get_00678A50(0x24));
    }
    if (D_L39_00352CE0_00678A50.unk_6AD) {
        draw_textured_rect_mp_00678A50(D_L39_00246658_00678A50 * (f32)screen_width_l39_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50) * (f32)screen_height_l39_00678A50,
                          D_L39_00246648_00678A50 * (f32)screen_width_l39_00678A50, D_L39_0024664C_00678A50 * (f32)screen_height_l39_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x8066CCFF, texture_tex0_get_00678A50(0x25));
    } else {
        draw_textured_rect_mp_00678A50(D_L39_00246658_00678A50 * (f32)screen_width_l39_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50) * (f32)screen_height_l39_00678A50,
                          D_L39_00246648_00678A50 * (f32)screen_width_l39_00678A50, D_L39_0024664C_00678A50 * (f32)screen_height_l39_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x80808080, texture_tex0_get_00678A50(0x25));
    }
    if (D_L39_00352CE0_00678A50.unk_6AE) {
        draw_textured_rect_mp_00678A50(D_L39_00246658_00678A50 * (f32)screen_width_l39_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50 * 2.0f) * (f32)screen_height_l39_00678A50,
                          D_L39_00246648_00678A50 * (f32)screen_width_l39_00678A50, D_L39_0024664C_00678A50 * (f32)screen_height_l39_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x8066CCFF, texture_tex0_get_00678A50(0x26));
    } else {
        draw_textured_rect_mp_00678A50(D_L39_00246658_00678A50 * (f32)screen_width_l39_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50 * 2.0f) * (f32)screen_height_l39_00678A50,
                          D_L39_00246648_00678A50 * (f32)screen_width_l39_00678A50, D_L39_0024664C_00678A50 * (f32)screen_height_l39_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x80808080, texture_tex0_get_00678A50(0x26));
    }
    if (D_L39_00352CE0_00678A50.unk_6AF) {
        draw_textured_rect_mp_00678A50(D_L39_00246658_00678A50 * (f32)screen_width_l39_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50 * 3.0f) * (f32)screen_height_l39_00678A50,
                          D_L39_00246648_00678A50 * (f32)screen_width_l39_00678A50, D_L39_0024664C_00678A50 * (f32)screen_height_l39_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x8066CCFF, texture_tex0_get_00678A50(0x27));
    } else {
        draw_textured_rect_mp_00678A50(D_L39_00246658_00678A50 * (f32)screen_width_l39_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50 * 3.0f) * (f32)screen_height_l39_00678A50,
                          D_L39_00246648_00678A50 * (f32)screen_width_l39_00678A50, D_L39_0024664C_00678A50 * (f32)screen_height_l39_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x80808080, texture_tex0_get_00678A50(0x27));
    }
    if (D_L39_00352CE0_00678A50.unk_6B0) {
        draw_textured_rect_mp_00678A50(D_L39_0024665C_00678A50 * (f32)screen_width_l39_00678A50, D_L39_00246650_00678A50 * (f32)screen_height_l39_00678A50,
                          D_L39_00246648_00678A50 * (f32)screen_width_l39_00678A50, D_L39_0024664C_00678A50 * (f32)screen_height_l39_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x8066CCFF, texture_tex0_get_00678A50(0x28));
    } else {
        draw_textured_rect_mp_00678A50(D_L39_0024665C_00678A50 * (f32)screen_width_l39_00678A50, D_L39_00246650_00678A50 * (f32)screen_height_l39_00678A50,
                          D_L39_00246648_00678A50 * (f32)screen_width_l39_00678A50, D_L39_0024664C_00678A50 * (f32)screen_height_l39_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x80808080, texture_tex0_get_00678A50(0x28));
    }
    if (D_L39_00352CE0_00678A50.unk_6B1) {
        draw_textured_rect_mp_00678A50(D_L39_0024665C_00678A50 * (f32)screen_width_l39_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50) * (f32)screen_height_l39_00678A50,
                          D_L39_00246648_00678A50 * (f32)screen_width_l39_00678A50, D_L39_0024664C_00678A50 * (f32)screen_height_l39_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x8066CCFF, texture_tex0_get_00678A50(0x29));
    } else {
        draw_textured_rect_mp_00678A50(D_L39_0024665C_00678A50 * (f32)screen_width_l39_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50) * (f32)screen_height_l39_00678A50,
                          D_L39_00246648_00678A50 * (f32)screen_width_l39_00678A50, D_L39_0024664C_00678A50 * (f32)screen_height_l39_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x80808080, texture_tex0_get_00678A50(0x29));
    }
    if (D_L39_00352CE0_00678A50.unk_6B2) {
        draw_textured_rect_mp_00678A50(D_L39_0024665C_00678A50 * (f32)screen_width_l39_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50 * 2.0f) * (f32)screen_height_l39_00678A50,
                          D_L39_00246648_00678A50 * (f32)screen_width_l39_00678A50, D_L39_0024664C_00678A50 * (f32)screen_height_l39_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x8066CCFF, texture_tex0_get_00678A50(0x2A));
    } else {
        draw_textured_rect_mp_00678A50(D_L39_0024665C_00678A50 * (f32)screen_width_l39_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50 * 2.0f) * (f32)screen_height_l39_00678A50,
                          D_L39_00246648_00678A50 * (f32)screen_width_l39_00678A50, D_L39_0024664C_00678A50 * (f32)screen_height_l39_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x80808080, texture_tex0_get_00678A50(0x2A));
    }
    if (D_L39_00352CE0_00678A50.unk_6B3) {
        draw_textured_rect_mp_00678A50(D_L39_0024665C_00678A50 * (f32)screen_width_l39_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50 * 3.0f) * (f32)screen_height_l39_00678A50,
                          D_L39_00246648_00678A50 * (f32)screen_width_l39_00678A50, D_L39_0024664C_00678A50 * (f32)screen_height_l39_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x8066CCFF, texture_tex0_get_00678A50(0x2B));
    } else {
        draw_textured_rect_mp_00678A50(D_L39_0024665C_00678A50 * (f32)screen_width_l39_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50 * 3.0f) * (f32)screen_height_l39_00678A50,
                          D_L39_00246648_00678A50 * (f32)screen_width_l39_00678A50, D_L39_0024664C_00678A50 * (f32)screen_height_l39_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x80808080, texture_tex0_get_00678A50(0x2B));
    }
}
/* localdecomp:end func_L39_00678A50 */

/* localdecomp:start func_L39_006792F8 */
extern s32 mp_strlen(char *);
extern void draw_text_in_box_mp(s32, s32, s32, s32, unsigned long, char *, s32);
extern f32 mp_loading_tip_box_x;
__asm__(".extern D_L39_00246664, 4");
extern f32 mp_loading_tip_box_y;
__asm__(".extern D_L39_00246668, 4");
extern f32 mp_loading_tip_box_width;
__asm__(".extern D_L39_0024666C, 4");
extern f32 mp_loading_tip_box_height;
__asm__(".extern D_L39_00246670, 4");
extern u8 D_L39_00242854;
extern char mp_loading_tip_text[];

/* Draws the chosen tip in a box sized relative to the screen. */
void draw_loading_tip_mp(void) {
    f32 display_width = (f32)screen_width_l39;
    f32 display_height = (f32)screen_height_l39;
    s32 x = (s32)(mp_loading_tip_box_x * display_width);
    s32 y = (s32)(mp_loading_tip_box_y * display_height);
    s32 width = (s32)(mp_loading_tip_box_width * display_width);
    s32 height = (s32)(mp_loading_tip_box_height * display_height);
    D_L39_00242854 = 1;
    draw_text_in_box_mp(x, y, width, height, 0x8066CCFF, mp_loading_tip_text, mp_strlen(mp_loading_tip_text));
    D_L39_00242854 = 0;
}
/* localdecomp:end func_L39_006792F8 */

/* localdecomp:start func_L39_006793D8 */
__asm__(".extern D_L39_00240300, 16");
__asm__(".extern D_L39_00240304, 16");
extern f32 mp_map_scroll_width;
__asm__(".extern D_L39_0024CFE8, 4");
extern s32 mp_map_scroll_width_ready;
__asm__(".extern D_L39_0024CFEC, 4");
extern f32 D_L39_0024CFF0;
__asm__(".extern D_L39_0024CFF0, 4");
extern s32 D_L39_0024CFF4;
__asm__(".extern D_L39_0024CFF4, 4");
extern f32 D_L39_0024CFF8;
__asm__(".extern D_L39_0024CFF8, 4");
extern s32 D_L39_0024CFFC;
__asm__(".extern D_L39_0024CFFC, 4");
extern f32 mp_map_scroll_second_x;
__asm__(".extern D_L39_0024D000, 4");
extern s32 mp_map_scroll_second_x_ready;
__asm__(".extern D_L39_0024D004, 4");
extern f32 D_L39_0024D008;
__asm__(".extern D_L39_0024D008, 4");
extern s32 D_L39_0024D00C;
__asm__(".extern D_L39_0024D00C, 4");
extern f32 mp_map_scroll_x;
__asm__(".extern D_L39_00246674, 4");
extern f32 mp_map_scroll_speed;
__asm__(".extern D_L39_00246678, 4");
extern unsigned long texture_tex0_get(s32);
extern void draw_textured_rect_mp(f32, f32, f32, f32, s32, s32, s32, s32, long, unsigned long);

/* Scrolls two copies of the given map texture across the screen; a negative texture number draws
   nothing. */
void scroll_map_backdrop_mp(s32 texture) {
    double d;

    if (texture < 0) {
        return;
    }
    if (mp_map_scroll_width_ready == 0) {
        mp_map_scroll_width_ready = 1;
        mp_map_scroll_width = (f32)screen_width_l39 + (f32)screen_width_l39;
    }
    if (D_L39_0024CFF4 == 0) {
        D_L39_0024CFF4 = 1;
        D_L39_0024CFF0 = (f32)screen_width_l39;
    }
    if (D_L39_0024CFFC == 0) {
        D_L39_0024CFFC = 1;
        D_L39_0024CFF8 = (f32)screen_height_l39;
    }
    if (mp_map_scroll_second_x_ready == 0) {
        mp_map_scroll_second_x_ready = 1;
        mp_map_scroll_second_x = mp_map_scroll_width;
    }
    if (D_L39_0024D00C == 0) {
        D_L39_0024D00C = 1;
        D_L39_0024D008 = (f32)screen_height_l39 * 0.5f;
    }
    mp_map_scroll_x += mp_map_scroll_speed;
    mp_map_scroll_second_x += mp_map_scroll_speed;
    d = mp_map_scroll_x;
    if (d < 0.0) d = -d;
    if (d > mp_map_scroll_width) mp_map_scroll_x = mp_map_scroll_second_x + mp_map_scroll_width;
    d = mp_map_scroll_second_x;
    if (d < 0.0) d = -d;
    if (d > mp_map_scroll_width) mp_map_scroll_second_x = mp_map_scroll_x + mp_map_scroll_width;
    draw_textured_rect_mp(mp_map_scroll_x, 0.0f, mp_map_scroll_width, (f32)screen_height_l39, 0, 0, 0x100, 0x100, 0x69696969, texture_tex0_get(texture));
    draw_textured_rect_mp(mp_map_scroll_second_x, 0.0f, mp_map_scroll_width, (f32)screen_height_l39, 0, 0, 0x100, 0x100, 0x69696969, texture_tex0_get(texture));
}
/* localdecomp:end func_L39_006793D8 */

/* localdecomp:start func_L39_00679630 */
__asm__(".extern D_L39_0024667C, 4");
__asm__(".extern D_L39_00246680, 4");
__asm__(".extern D_L39_00246684, 4");
__asm__(".extern D_L39_00246688, 4");
__asm__(".extern D_L39_0024668C, 4");
__asm__(".extern D_L39_00246690_00679630, 4");
__asm__(".extern D_L39_00246694, 4");
__asm__(".extern D_L39_00246698, 4");
__asm__(".extern D_L39_0024669C, 4");
__asm__(".extern D_L39_0024D010, 4");
__asm__(".extern D_L39_0024D014, 4");
__asm__(".extern D_L39_0024B9C8, 16");
extern f32 mp_backdrop_scroll_x;
extern f32 mp_backdrop_scroll_speed;
extern f32 mp_backdrop_logo_x;
extern f32 mp_backdrop_logo_y;
extern f32 mp_backdrop_logo_width;
extern f32 D_L39_00246690_00679630;
extern f32 mp_backdrop_spinner_x;
extern f32 mp_backdrop_spinner_y;
extern f32 mp_backdrop_spinner_size;
extern f32 mp_backdrop_scroll_second_x;
extern s32 mp_backdrop_scroll_ready;
extern s32 mp_menu_frame_count;
__asm__(".extern D_L39_0024D03C, 16");
extern f32 mp_backdrop_fade;
extern void packet_set_gs_register(s32, unsigned long);
extern void screen_fill_rgba_mp(s32, s32, s32, s32);
extern void draw_rotated_quad(f32, f32, f32, f32, f32, s32, s32, unsigned long);

/* Draws the splash backdrop: a scrolling four-tile panorama, darkened by the splash fade, then
   the logo and a spinner that turns once every 120 frames. */
void draw_splash_backdrop_mp(void) {
    f32 display_width = (f32)screen_width_l39;
    f32 half_height = (f32)screen_height_l39 * 0.5f;
    f32 wrap_width = display_width + display_width;
    double d;
    f32 angle;
    f32 x, y, ww, hh;
    if (mp_backdrop_scroll_ready == 0) {
        mp_backdrop_scroll_second_x = wrap_width;
        mp_backdrop_scroll_ready = 1;
    }
    mp_backdrop_scroll_x += mp_backdrop_scroll_speed;
    mp_backdrop_scroll_second_x += mp_backdrop_scroll_speed;
    d = mp_backdrop_scroll_x;
    if (d < 0.0) d = -d;
    if (d > wrap_width) mp_backdrop_scroll_x = mp_backdrop_scroll_second_x + wrap_width;
    d = mp_backdrop_scroll_second_x;
    if (d < 0.0) d = -d;
    if (d > wrap_width) mp_backdrop_scroll_second_x = mp_backdrop_scroll_x + wrap_width;
    packet_set_gs_register(8, 5);
    packet_set_gs_register(0x42, 0x8000000044UL);
    packet_set_gs_register(0x47, 0x3004B);
    draw_textured_rect_mp(mp_backdrop_scroll_x, 0.0f, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, texture_tex0_get(0x2D));
    draw_textured_rect_mp(mp_backdrop_scroll_x + display_width, 0.0f, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, texture_tex0_get(0x2C));
    draw_textured_rect_mp(mp_backdrop_scroll_x, half_height, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, texture_tex0_get(0x2F));
    draw_textured_rect_mp(mp_backdrop_scroll_x + display_width, half_height, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, texture_tex0_get(0x2E));
    draw_textured_rect_mp(mp_backdrop_scroll_second_x, 0.0f, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, texture_tex0_get(0x2D));
    draw_textured_rect_mp(mp_backdrop_scroll_second_x + display_width, 0.0f, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, texture_tex0_get(0x2C));
    draw_textured_rect_mp(mp_backdrop_scroll_second_x, half_height, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, texture_tex0_get(0x2F));
    draw_textured_rect_mp(mp_backdrop_scroll_second_x + display_width, half_height, display_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, texture_tex0_get(0x2E));
    screen_fill_rgba_mp(0, 0, 0, (s32)((mp_backdrop_fade * 0.5f + 0.5f) * 128.0f));
    x = mp_backdrop_logo_x * (f32)screen_width_l39;
    y = mp_backdrop_logo_y * (f32)screen_height_l39;
    ww = mp_backdrop_logo_width * (f32)screen_width_l39;
    hh = D_L39_00246690_00679630 * (f32)screen_height_l39;
    draw_textured_rect_mp(x, y, ww, hh, 0, 0, 0x100, 0x100, 0x8066CCFFL, texture_tex0_get(0x30));
    x = mp_backdrop_spinner_x * (f32)screen_width_l39 * 16.0f;
    y = mp_backdrop_spinner_y * (f32)screen_height_l39 * 16.0f;
    ww = mp_backdrop_spinner_size * (f32)screen_width_l39 * 16.0f;
    angle = (f32)(mp_menu_frame_count % 120) * -6.2831855f / 120.0f;
    draw_rotated_quad(x, y, ww, ww, angle, 0x80, 0x80, texture_tex0_get(0x31));
}
/* localdecomp:end func_L39_00679630 */

/* localdecomp:start func_L39_00679AE0 */
__asm__(".extern D_L39_00246600, 4");
extern s32 mp_match_loading_caption_alpha;
__asm__(".extern D_L39_002466A0, 4");
extern s32 mp_match_loading_caption_pulse_dir;
__asm__(".extern D_L39_002466A4, 4");
extern f32 mp_match_loading_caption_height_fraction;
__asm__(".extern D_L39_002466A8, 4");

/* Draws the pulsing loading caption of the match loading screen, centered on the x that the
   first argument points to. */
void draw_match_loading_caption_mp(s32 *center_x) {
    s32 color = (mp_match_loading_caption_alpha << 24) | 0x66CCFF;
    mp_match_loading_caption_alpha += mp_match_loading_caption_pulse_dir * 2;
    if (mp_match_loading_caption_alpha < 32) { mp_match_loading_caption_pulse_dir = 1; } else if (mp_match_loading_caption_alpha > 128) { mp_match_loading_caption_pulse_dir = -1; }
    font_print_centered_mp(*center_x, (s32)(mp_match_loading_caption_height_fraction * (f32)screen_height_l39), color, mp_loading_caption_by_language[mp_menu_language_index[0]], -1, 1.2f);
}
/* localdecomp:end func_L39_00679AE0 */

/* localdecomp:start func_L39_00679B88 */
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
extern void font_draw_centered_scaled_no_shadow(s32, s32, s32, s32, s32, f32);
extern f32 mp_preview_row_spacing;
__asm__(".extern D_L39_002466B8, 4");
extern f32 mp_preview_divider_top;
__asm__(".extern D_L39_002466B4, 4");
extern f32 mp_preview_left_x;
__asm__(".extern D_L39_002466BC, 4");
extern f32 mp_preview_divider_width;
__asm__(".extern D_L39_002466C0, 4");
extern f32 mp_preview_rule_x;
__asm__(".extern D_L39_002466C4, 4");
extern f32 mp_preview_rule_bottom;
__asm__(".extern D_L39_002466CC, 4");
extern f32 mp_preview_rule_top;
__asm__(".extern D_L39_002466C8, 4");
extern f32 mp_preview_line_right_x;
__asm__(".extern D_L39_002466D4, 4");
extern f32 mp_preview_line_left_x;
__asm__(".extern D_L39_002466D0, 4");
extern f32 mp_preview_line_spacing;
__asm__(".extern D_L39_002466D8, 4");
extern f32 mp_preview_heading_y;
__asm__(".extern D_L39_002466DC, 4");

/* Draws the lines of the match preview panel: the given number of row dividers, a vertical rule
   with four horizontal ones, and the heading. */
void draw_loading_grid_mp(s32 divider_count) {
    s32 i;
    s32 j;
    s32 x;
    s32 w;
    s32 y;
    for (i = 0; i < divider_count; i++) {
        x = (s32)(mp_preview_left_x * (f32)screen_width_l39);
        w = (s32)(mp_preview_divider_width * (f32)screen_width_l39);
        y = (s32)((mp_preview_divider_top + (f32)i * mp_preview_row_spacing) * (f32)screen_height_l39);
        fx_screen_rect(y, y + 2, x, x + w, 0x332299DE);
    }
    x = (s32)(mp_preview_rule_x * (f32)screen_width_l39);
    fx_screen_rect((s32)(mp_preview_rule_top * (f32)screen_height_l39), (s32)(mp_preview_rule_bottom * (f32)screen_height_l39), x, x + 2, 0x80808080);
    x = (s32)(mp_preview_line_left_x * (f32)screen_width_l39);
    w = (s32)(mp_preview_line_right_x * (f32)screen_width_l39);
    for (j = 0; j < 4; j++) {
        y = (s32)((mp_preview_rule_top + mp_preview_line_spacing * (f32)j) * (f32)screen_height_l39);
        fx_screen_rect(y, y + 2, x, w, 0x80808080);
    }
    ((void (*)(s32, s32, unsigned long, char *, s32, f32))font_draw_centered_scaled_no_shadow)((s32)(mp_preview_rule_x * (f32)screen_width_l39), (s32)(mp_preview_heading_y * (f32)screen_height_l39), 0x8066CCFF, D_L39_00352CE0.unk_2C1, -1, 0.9f);
}
/* localdecomp:end func_L39_00679B88 */

/* localdecomp:start func_L39_00679DA0 */
extern void sce_cd_read_clock(u8 *);
extern void mp_srand(s32);
extern s32 rand_below_mp(s32);
extern struct MpMatchSettings *mp_match_settings_ptr;
__asm__(".extern D_L39_00241640, 16");
extern struct MpPlayerProfiles mp_player_profiles;

/* Returns the text id of the tip to show: the one for this match mode and variant the first
   time, marking it seen in the profile, and afterwards a random one of 36 general tips. */
s32 select_loading_tip_mp(void) {
    u8 buf[8];
    struct MpMatchSettings *settings;
    sce_cd_read_clock(buf);
    mp_srand((buf[1] << 24 | buf[2] << 16 | buf[3] << 8 | buf[5]) ^ *(volatile s32 *)0x10000800 /* T0_COUNT */);
    settings = mp_match_settings_ptr;
    switch (settings->mode) {
    case 0:
        if (settings->options.variant == 0) {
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
        if (settings->options.variant == 0) {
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
        if (settings->options.frag_limit != 0) {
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
    return rand_below_mp(0x24) + 0x18E4;
}
/* localdecomp:end func_L39_00679DA0 */

/* localdecomp:start func_L39_00679F08 */
extern f32 mp_preview_row_top;
__asm__(".extern D_L39_002466AC, 4");
extern f32 mp_preview_value_offset_x;
__asm__(".extern D_L39_002466B0, 4");
__asm__(".extern D_L39_002466B8, 4");
__asm__(".extern D_L39_002466BC, 4");
extern f32 mp_preview_text_scale;
__asm__(".extern D_L39_002466E0, 4");
/* Draws the rows of the match preview that are not hidden. The first four have a label and a
   right-hand value; the rest are single lines. */
void draw_loading_rules_mp(void) {
    extern void font_print_scaled_no_shadow(unsigned long, char *, s32, f32, f32, f32);
    extern void font_print_right_mp(s32, s32, unsigned long, s32, s32);
    s32 label_x = (s32)(mp_preview_left_x * (f32)screen_width_l39);
    s32 value_x = (s32)((mp_preview_left_x + mp_preview_value_offset_x) * (f32)screen_width_l39);
    f32 top = mp_preview_row_top;
    f32 display_height = (f32)screen_height_l39;
    s32 y;
    s32 i;
    i = 0;
    if (D_L39_00352CE0.pad0[0] == 0) {
        y = (s32)((top + mp_preview_row_spacing * (f32)i) * display_height);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352CE0.unk_2E1, -1, (f32)label_x, (f32)y, mp_preview_text_scale);
        font_print_right_mp(value_x, y, 0x8066CCFFUL, (s32)(D_L39_00352CE0.unk_40 + (D_L39_00352CE0.map_index << 5)), -1);
    }
    i = 1;
    if (D_L39_00352CE0.pad0[1] == 0) {
        y = (s32)((mp_preview_row_top + mp_preview_row_spacing * (f32)i) * (f32)screen_height_l39);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352CE0.unk_301, -1, (f32)label_x, (f32)y, mp_preview_text_scale);
        font_print_right_mp(value_x, y, 0x8066CCFFUL, (s32)D_L39_00352CE0.text, -1);
    }
    i = 2;
    if (D_L39_00352CE0.pad0[2] == 0) {
        y = (s32)((mp_preview_row_top + mp_preview_row_spacing * (f32)i) * (f32)screen_height_l39);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352CE0.unk_321, -1, (f32)label_x, (f32)y, mp_preview_text_scale);
        font_print_right_mp(value_x, y, 0x8066CCFFUL, (s32)D_L39_00352CE0.text3, -1);
    }
    i = 3;
    if (D_L39_00352CE0.pad0[3] == 0) {
        y = (s32)((mp_preview_row_top + mp_preview_row_spacing * (f32)i) * (f32)screen_height_l39);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352CE0.unk_341, -1, (f32)label_x, (f32)y, mp_preview_text_scale);
        font_print_right_mp(value_x, y, 0x8066CCFFUL, (s32)D_L39_00352CE0.text2, -1);
    }
    i = 4;
    if (D_L39_00352CE0.pad0[4] == 0) {
        y = (s32)((mp_preview_row_top + mp_preview_row_spacing * (f32)i) * (f32)screen_height_l39);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352CE0.unk_1E0, -1, (f32)label_x, (f32)y, mp_preview_text_scale);
    }
    i = 5;
    if (D_L39_00352CE0.pad0[5] == 0) {
        y = (s32)((mp_preview_row_top + mp_preview_row_spacing * (f32)i) * (f32)screen_height_l39);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352CE0.unk_200, -1, (f32)label_x, (f32)y, mp_preview_text_scale);
    }
    i = 6;
    if (D_L39_00352CE0.pad0[6] == 0) {
        y = (s32)((mp_preview_row_top + mp_preview_row_spacing * (f32)i) * (f32)screen_height_l39);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352CE0.unk_220, -1, (f32)label_x, (f32)y, mp_preview_text_scale);
    }
    i = 7;
    if (D_L39_00352CE0.pad0[7] == 0) {
        y = (s32)((mp_preview_row_top + mp_preview_row_spacing * (f32)i) * (f32)screen_height_l39);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352CE0.unk_240, -1, (f32)label_x, (f32)y, mp_preview_text_scale);
    }
    i = 8;
    if (D_L39_00352CE0.pad0[8] == 0) {
        y = (s32)((mp_preview_row_top + mp_preview_row_spacing * (f32)i) * (f32)screen_height_l39);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352CE0.unk_261, -1, (f32)label_x, (f32)y, mp_preview_text_scale);
    }
    i = 9;
    if (D_L39_00352CE0.pad0[9] == 0) {
        y = (s32)((mp_preview_row_top + mp_preview_row_spacing * (f32)i) * (f32)screen_height_l39);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352CE0.unk_281, -1, (f32)label_x, (f32)y, mp_preview_text_scale);
    }
    i = 10;
    if (D_L39_00352CE0.pad0[10] == 0) {
        y = (s32)((mp_preview_row_top + mp_preview_row_spacing * (f32)i) * (f32)screen_height_l39);
        font_print_scaled_no_shadow(0x8066CCFFUL, D_L39_00352CE0.unk_2A1, -1, (f32)label_x, (f32)y, mp_preview_text_scale);
    }
}
/* localdecomp:end func_L39_00679F08 */
