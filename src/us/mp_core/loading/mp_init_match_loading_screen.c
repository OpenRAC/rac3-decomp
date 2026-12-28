#include "common.h"
#include "version.h"
#include "names/us/mp_core.h"
#include "structs/mp_loading_types.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"

/* NTSC-U version of func_00296320 (src/mp_core/loading/match_screen.c): 12 -> 15; the record `mp_match_loading_screen_us` laid out as NTSC-U has it (a 0x20-byte string at +0x240 where PAL has 0x21 bytes, the fields from PAL +0x6A4 four bytes lower) */

/* localdecomp:start func_U_00296310 */
#ifdef VERSION_ASIA
extern void font_color_codes_set(s32);
extern u8 font_color_codes_locked;


extern InitMatchLoadingScreenMpMatchLoadingScreen D_L39_00352DE0;
extern struct MpMatchSettings *D_001D5F30_sda_00296310;
extern struct MpNetworkState mp_network_state_us;
extern s32 D_L39_002407AC[2];
extern char D_L39_002467A8[];
extern char D_L39_002467B0[];
extern char D_L39_002467B8[];
extern char D_L39_002467C0[];
extern s32 text_get_us(s32);
extern s32 mp_strcpy_us(char *, s32);
extern s32 mp_sprintf_us(char *, char *, ...);
extern void select_loading_rows_mp_us(void);
extern s32 select_loading_tip_mp_us(void);
extern s32 weapon_enabled_mp();

s32 mp_init_match_loading_screen_us(void) {
    InitMatchLoadingScreenMpMatchLoadingScreen *g;
    transition_scene_load_mp_us(0, 0);
    font_color_codes_locked = 1;
    font_color_codes_set(0);
    g = &D_L39_00352DE0;
    g->camera_y = 0.0f;
    g->timer = 0xF;
    g->camera_x = -4.0f;
    g->rotation_z = g->camera_y;
    g->rotation_y = g->camera_y;
    g->rotation_x = g->camera_y;
    g->camera_z = 0;
    g->phase = 0;
    g->time_limit = 0;
    g->map_index = D_001D5F30_sda_00296310->level % 10;
    mp_strcpy_us(g->unk_40, text_get_us(0xBB1));
    mp_strcpy_us(g->unk_60, text_get_us(0xBB2));
    mp_strcpy_us(g->unk_80, text_get_us(0xDA));
    mp_strcpy_us(g->unk_A0, text_get_us(0xBB4));
    mp_strcpy_us(g->unk_C0, text_get_us(0xD8));
    mp_strcpy_us(g->unk_E0, text_get_us(0xD4));
    mp_strcpy_us(g->unk_100, text_get_us(0x18C4));
    mp_strcpy_us(g->unk_120, text_get_us(0x18C5));
    mp_strcpy_us(g->unk_140, text_get_us(0x18C6));
    mp_strcpy_us(g->unk_160, text_get_us(0x18C7));
    mp_strcpy_us(g->unk_2C0, text_get_us(0x116D));
    mp_strcpy_us(g->unk_2E0, text_get_us(0xFE9));
    mp_strcpy_us(g->unk_300, text_get_us(0xFEA));
    if (D_001D5F30_sda_00296310->mode == 1) {
        mp_strcpy_us(g->unk_320, text_get_us(0x1656));
    } else {
        mp_strcpy_us(g->unk_320, text_get_us(0xF52));
    }
    mp_strcpy_us(D_L39_00352DE0.unk_340, text_get_us(0x10E7));
    mp_strcpy_us(D_L39_00352DE0.unk_360, text_get_us(0x1642));
    mp_strcpy_us(D_L39_00352DE0.unk_380, text_get_us(0x1673));
    mp_strcpy_us(D_L39_00352DE0.unk_3A0, text_get_us(0xF37));
    mp_strcpy_us(D_L39_00352DE0.unk_3C0, text_get_us(0x17F0));
    mp_strcpy_us(D_L39_00352DE0.unk_3E0, text_get_us(0x17F1));
    mp_strcpy_us(D_L39_00352DE0.unk_400, text_get_us(0x1931));
    mp_strcpy_us(D_L39_00352DE0.unk_420, text_get_us(0x17F2));
    switch (D_001D5F30_sda_00296310->mode) {
    case 0:
        if (D_001D5F30_sda_00296310->options.variant == 0) {
            mp_sprintf_us(D_L39_00352DE0.unk_180, D_L39_002467A8, text_get_us(0x1024), text_get_us(0x1658));
        } else {
            mp_sprintf_us(D_L39_00352DE0.unk_180, D_L39_002467A8, text_get_us(0x1024), text_get_us(0x18B6));
        }
        break;
    case 1:
        if (D_001D5F30_sda_00296310->options.variant == 0) {
            mp_sprintf_us(D_L39_00352DE0.unk_180, D_L39_002467A8, text_get_us(0x10E2), text_get_us(0x1658));
        } else {
            mp_sprintf_us(D_L39_00352DE0.unk_180, D_L39_002467A8, text_get_us(0x10E2), text_get_us(0x1659));
        }
        if (D_001D5F30_sda_00296310->options.capture_limit == 0) {
            mp_sprintf_us(D_L39_00352DE0.unk_1C0, D_L39_002467B8, text_get_us(0x1657));
        } else {
            mp_sprintf_us(D_L39_00352DE0.unk_1C0, D_L39_002467B0, D_001D5F30_sda_00296310->options.capture_limit);
        }
        break;
    case 2:
        mp_strcpy_us(D_L39_00352DE0.unk_180, text_get_us(0x1026));
        if (D_001D5F30_sda_00296310->options.frag_limit != 0) {
            mp_sprintf_us(D_L39_00352DE0.unk_1C0, D_L39_002467B0, D_001D5F30_sda_00296310->options.frag_limit);
        } else {
            mp_strcpy_us(D_L39_00352DE0.unk_1C0, text_get_us(0x1328));
        }
        break;
    }
    if (D_001D5F30_sda_00296310->player_names != 0) {
        mp_sprintf_us(D_L39_00352DE0.unk_1E0, D_L39_002467C0, text_get_us(0x1642), text_get_us(0xF3E));
    } else {
        mp_sprintf_us(D_L39_00352DE0.unk_1E0, D_L39_002467C0, text_get_us(0x1642), text_get_us(0xF3F));
    }
    if (D_001D5F30_sda_00296310->options.vehicles[0] != 0) {
        mp_sprintf_us(D_L39_00352DE0.unk_200, text_get_us(0x1673));
    } else {
        mp_sprintf_us(D_L39_00352DE0.unk_200, text_get_us(0x1674));
    }
    if (D_001D5F30_sda_00296310->options.nodes != 0) {
        mp_sprintf_us(D_L39_00352DE0.unk_220, text_get_us(0x192E));
    } else {
        mp_sprintf_us(D_L39_00352DE0.unk_220, text_get_us(0x192D));
    }
    if (D_001D5F30_sda_00296310->options.base_defenses != 0) {
        mp_sprintf_us(D_L39_00352DE0.unk_240, text_get_us(0x1933));
    } else {
        mp_sprintf_us(D_L39_00352DE0.unk_240, text_get_us(0x1934));
    }
    if (D_001D5F30_sda_00296310->options.unlimited_ammo != 0) {
        mp_sprintf_us(D_L39_00352DE0.unk_260, text_get_us(0x17F1));
    }
    if (D_001D5F30_sda_00296310->options.charge_boots != 0) {
        mp_sprintf_us(D_L39_00352DE0.unk_280, text_get_us(0x1931));
    }
    if (D_001D5F30_sda_00296310->options.spawn_with_weapons != 0) {
        mp_sprintf_us(D_L39_00352DE0.unk_2A0, text_get_us(0x192F));
    }
    D_L39_00352DE0.time_limit = 0;
    if (mp_network_state_us.offline == 0) {
        D_L39_00352DE0.time_limit = (mp_network_state_us.room_options & 7) * 5;
    } else {
        D_L39_00352DE0.time_limit = D_L39_002407AC[1];
    }
    if (D_L39_00352DE0.time_limit != 0) {
        mp_sprintf_us(D_L39_00352DE0.unk_1A0, text_get_us(0x116B), D_L39_00352DE0.time_limit);
    } else {
        mp_sprintf_us(D_L39_00352DE0.unk_1A0, text_get_us(0xF3F));
    }
    select_loading_rows_mp_us();
    D_L39_00352DE0.unk_6A0 = select_loading_tip_mp_us();
    mp_strcpy_us(D_L39_00352DE0.unk_5A0, text_get_us(D_L39_00352DE0.unk_6A0));
    D_L39_00352DE0.unk_6A8 = weapon_enabled_mp(3);
    D_L39_00352DE0.unk_6A9 = weapon_enabled_mp(1);
    D_L39_00352DE0.unk_6AA = weapon_enabled_mp(2);
    D_L39_00352DE0.unk_6AB = weapon_enabled_mp(4);
    D_L39_00352DE0.unk_6AC = weapon_enabled_mp(5);
    D_L39_00352DE0.unk_6AD = weapon_enabled_mp(6);
    D_L39_00352DE0.unk_6AE = weapon_enabled_mp(9);
    D_L39_00352DE0.unk_6AF = weapon_enabled_mp(7);
    return 1;
}
#else
void mp_load_transition_scene_us(s32, s32);


extern InitMatchLoadingScreenMpMatchLoadingScreen mp_match_loading_screen_us;
extern MpLoadingMatchSettings *D_U_002417C0;
extern MpLoadingNetworkState D_U_001A5E50;
extern s32 D_U_002407AC[2];
extern char D_U_00243BD0[];
extern char D_U_00243BD8[];
extern char D_U_00243BE0[];
extern char D_U_00243BE8[];
extern char *func_U_0027B958_00296320(s32);
extern s32 func_U_001206F4_00296320(char *, const char *);
extern s32 func_U_00120048(char *, char *, ...);
extern void mp_select_loading_rows_us(void);
extern s32 func_U_002980C8(void);
extern s32 func_U_00298A70();

/* Prepare the match preview from the room's settings. Format the map and rules in the player's
   language, choose a tip and mark the enabled weapons. Return 1. */
s32 mp_init_match_loading_screen_us(void) {
    InitMatchLoadingScreenMpMatchLoadingScreen *g;
    mp_load_transition_scene_us(0, 0);
    g = &mp_match_loading_screen_us;
    g->camera_y = 0.0f;
    g->timer = 0xF;
    g->camera_x = -4.0f;
    g->rotation_z = g->camera_y;
    g->rotation_y = g->camera_y;
    g->rotation_x = g->camera_y;
    g->camera_z = 0;
    g->phase = 0;
    g->time_limit = 0;
    g->map_index = D_U_002417C0->unk_17C % 10;
    func_U_001206F4_00296320(g->unk_40, func_U_0027B958_00296320(0xBB1));
    func_U_001206F4_00296320(g->unk_60, func_U_0027B958_00296320(0xBB2));
    func_U_001206F4_00296320(g->unk_80, func_U_0027B958_00296320(0xDA));
    func_U_001206F4_00296320(g->unk_A0, func_U_0027B958_00296320(0xBB4));
    func_U_001206F4_00296320(g->unk_C0, func_U_0027B958_00296320(0xD8));
    func_U_001206F4_00296320(g->unk_E0, func_U_0027B958_00296320(0xD4));
    func_U_001206F4_00296320(g->unk_100, func_U_0027B958_00296320(0x18C4));
    func_U_001206F4_00296320(g->unk_120, func_U_0027B958_00296320(0x18C5));
    func_U_001206F4_00296320(g->unk_140, func_U_0027B958_00296320(0x18C6));
    func_U_001206F4_00296320(g->unk_160, func_U_0027B958_00296320(0x18C7));
    func_U_001206F4_00296320(g->unk_2C0, func_U_0027B958_00296320(0x116D));
    func_U_001206F4_00296320(g->unk_2E0, func_U_0027B958_00296320(0xFE9));
    func_U_001206F4_00296320(g->unk_300, func_U_0027B958_00296320(0xFEA));
    if (D_U_002417C0->state == 1) {
        func_U_001206F4_00296320(g->unk_320, func_U_0027B958_00296320(0x1656));
    } else {
        func_U_001206F4_00296320(g->unk_320, func_U_0027B958_00296320(0xF52));
    }
    func_U_001206F4_00296320(mp_match_loading_screen_us.unk_340, func_U_0027B958_00296320(0x10E7));
    func_U_001206F4_00296320(mp_match_loading_screen_us.unk_360, func_U_0027B958_00296320(0x1642));
    func_U_001206F4_00296320(mp_match_loading_screen_us.unk_380, func_U_0027B958_00296320(0x1673));
    func_U_001206F4_00296320(mp_match_loading_screen_us.unk_3A0, func_U_0027B958_00296320(0xF37));
    func_U_001206F4_00296320(mp_match_loading_screen_us.unk_3C0, func_U_0027B958_00296320(0x17F0));
    func_U_001206F4_00296320(mp_match_loading_screen_us.unk_3E0, func_U_0027B958_00296320(0x17F1));
    func_U_001206F4_00296320(mp_match_loading_screen_us.unk_400, func_U_0027B958_00296320(0x1931));
    func_U_001206F4_00296320(mp_match_loading_screen_us.unk_420, func_U_0027B958_00296320(0x17F2));
    switch (D_U_002417C0->state) {
    case 0:
        if (D_U_002417C0->unk_196 == 0) {
            func_U_00120048(mp_match_loading_screen_us.unk_180, D_U_00243BD0, func_U_0027B958_00296320(0x1024), func_U_0027B958_00296320(0x1658));
        } else {
            func_U_00120048(mp_match_loading_screen_us.unk_180, D_U_00243BD0, func_U_0027B958_00296320(0x1024), func_U_0027B958_00296320(0x18B6));
        }
        break;
    case 1:
        if (D_U_002417C0->unk_196 == 0) {
            func_U_00120048(mp_match_loading_screen_us.unk_180, D_U_00243BD0, func_U_0027B958_00296320(0x10E2), func_U_0027B958_00296320(0x1658));
        } else {
            func_U_00120048(mp_match_loading_screen_us.unk_180, D_U_00243BD0, func_U_0027B958_00296320(0x10E2), func_U_0027B958_00296320(0x1659));
        }
        if (D_U_002417C0->unk_198 == 0) {
            func_U_00120048(mp_match_loading_screen_us.unk_1C0, D_U_00243BE0, func_U_0027B958_00296320(0x1657));
        } else {
            func_U_00120048(mp_match_loading_screen_us.unk_1C0, D_U_00243BD8, D_U_002417C0->unk_198);
        }
        break;
    case 2:
        func_U_001206F4_00296320(mp_match_loading_screen_us.unk_180, func_U_0027B958_00296320(0x1026));
        if (D_U_002417C0->unk_197 != 0) {
            func_U_00120048(mp_match_loading_screen_us.unk_1C0, D_U_00243BD8, D_U_002417C0->unk_197);
        } else {
            func_U_001206F4_00296320(mp_match_loading_screen_us.unk_1C0, func_U_0027B958_00296320(0x1328));
        }
        break;
    }
    if (D_U_002417C0->unk_19F != 0) {
        func_U_00120048(mp_match_loading_screen_us.unk_1E0, D_U_00243BE8, func_U_0027B958_00296320(0x1642), func_U_0027B958_00296320(0xF3E));
    } else {
        func_U_00120048(mp_match_loading_screen_us.unk_1E0, D_U_00243BE8, func_U_0027B958_00296320(0x1642), func_U_0027B958_00296320(0xF3F));
    }
    if (D_U_002417C0->unk_188 != 0) {
        func_U_00120048(mp_match_loading_screen_us.unk_200, func_U_0027B958_00296320(0x1673));
    } else {
        func_U_00120048(mp_match_loading_screen_us.unk_200, func_U_0027B958_00296320(0x1674));
    }
    if (D_U_002417C0->unk_18F != 0) {
        func_U_00120048(mp_match_loading_screen_us.unk_220, func_U_0027B958_00296320(0x192E));
    } else {
        func_U_00120048(mp_match_loading_screen_us.unk_220, func_U_0027B958_00296320(0x192D));
    }
    if (D_U_002417C0->unk_194 != 0) {
        func_U_00120048(mp_match_loading_screen_us.unk_240, func_U_0027B958_00296320(0x1933));
    } else {
        func_U_00120048(mp_match_loading_screen_us.unk_240, func_U_0027B958_00296320(0x1934));
    }
    if (D_U_002417C0->unk_19B != 0) {
        func_U_00120048(mp_match_loading_screen_us.unk_260, func_U_0027B958_00296320(0x17F1));
    }
    if (D_U_002417C0->unk_19A != 0) {
        func_U_00120048(mp_match_loading_screen_us.unk_280, func_U_0027B958_00296320(0x1931));
    }
    if (D_U_002417C0->unk_19C != 0) {
        func_U_00120048(mp_match_loading_screen_us.unk_2A0, func_U_0027B958_00296320(0x192F));
    }
    mp_match_loading_screen_us.time_limit = 0;
    if (D_U_001A5E50.unk_170 == 0) {
        mp_match_loading_screen_us.time_limit = (D_U_001A5E50.unk_604 & 7) * 5;
    } else {
        mp_match_loading_screen_us.time_limit = D_U_002407AC[1];
    }
    if (mp_match_loading_screen_us.time_limit != 0) {
        func_U_00120048(mp_match_loading_screen_us.unk_1A0, func_U_0027B958_00296320(0x116B), mp_match_loading_screen_us.time_limit);
    } else {
        func_U_00120048(mp_match_loading_screen_us.unk_1A0, func_U_0027B958_00296320(0xF3F));
    }
    mp_select_loading_rows_us();
    mp_match_loading_screen_us.unk_6A0 = func_U_002980C8();
    func_U_001206F4_00296320(mp_match_loading_screen_us.unk_5A0, func_U_0027B958_00296320(mp_match_loading_screen_us.unk_6A0));
    mp_match_loading_screen_us.unk_6A8 = func_U_00298A70(3);
    mp_match_loading_screen_us.unk_6A9 = func_U_00298A70(1);
    mp_match_loading_screen_us.unk_6AA = func_U_00298A70(2);
    mp_match_loading_screen_us.unk_6AB = func_U_00298A70(4);
    mp_match_loading_screen_us.unk_6AC = func_U_00298A70(5);
    mp_match_loading_screen_us.unk_6AD = func_U_00298A70(6);
    mp_match_loading_screen_us.unk_6AE = func_U_00298A70(9);
    mp_match_loading_screen_us.unk_6AF = func_U_00298A70(7);
    return 1;
}
#endif
/* localdecomp:end func_U_00296310 */
