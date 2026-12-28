#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/mp_loading_types.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"

void transition_scene_load_mp_us(s32, s32);

/* localdecomp:start func_L39_006755F0 */
extern void font_color_codes_set(s32);
extern u8 font_color_codes_locked;


extern InitMatchLoadingScreenMpMatchLoadingScreen D_L39_00352DE0;
extern struct MpMatchSettings *D_001D5F30_sda_006755F0;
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

/* Fills a menu's text buffers with the lines for the current player's settings, choosing each
 * string with text_get by flags in the player data, calls `select_loading_rows_mp_us`, and stores a few
 * option values; returns 1. */
s32 init_match_loading_screen_mp_us(void) {
    InitMatchLoadingScreenMpMatchLoadingScreen *g;
    transition_scene_load_mp_us(0, 0);
#ifdef VERSION_ASIA
    font_color_codes_locked = 1;
    font_color_codes_set(0);
#endif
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
    g->map_index = D_001D5F30_sda_006755F0->level % 10;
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
    if (D_001D5F30_sda_006755F0->mode == 1) {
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
    switch (D_001D5F30_sda_006755F0->mode) {
    case 0:
        if (D_001D5F30_sda_006755F0->options.variant == 0) {
            mp_sprintf_us(D_L39_00352DE0.unk_180, D_L39_002467A8, text_get_us(0x1024), text_get_us(0x1658));
        } else {
            mp_sprintf_us(D_L39_00352DE0.unk_180, D_L39_002467A8, text_get_us(0x1024), text_get_us(0x18B6));
        }
        break;
    case 1:
        if (D_001D5F30_sda_006755F0->options.variant == 0) {
            mp_sprintf_us(D_L39_00352DE0.unk_180, D_L39_002467A8, text_get_us(0x10E2), text_get_us(0x1658));
        } else {
            mp_sprintf_us(D_L39_00352DE0.unk_180, D_L39_002467A8, text_get_us(0x10E2), text_get_us(0x1659));
        }
        if (D_001D5F30_sda_006755F0->options.capture_limit == 0) {
            mp_sprintf_us(D_L39_00352DE0.unk_1C0, D_L39_002467B8, text_get_us(0x1657));
        } else {
            mp_sprintf_us(D_L39_00352DE0.unk_1C0, D_L39_002467B0, D_001D5F30_sda_006755F0->options.capture_limit);
        }
        break;
    case 2:
        mp_strcpy_us(D_L39_00352DE0.unk_180, text_get_us(0x1026));
        if (D_001D5F30_sda_006755F0->options.frag_limit != 0) {
            mp_sprintf_us(D_L39_00352DE0.unk_1C0, D_L39_002467B0, D_001D5F30_sda_006755F0->options.frag_limit);
        } else {
            mp_strcpy_us(D_L39_00352DE0.unk_1C0, text_get_us(0x1328));
        }
        break;
    }
    if (D_001D5F30_sda_006755F0->player_names != 0) {
        mp_sprintf_us(D_L39_00352DE0.unk_1E0, D_L39_002467C0, text_get_us(0x1642), text_get_us(0xF3E));
    } else {
        mp_sprintf_us(D_L39_00352DE0.unk_1E0, D_L39_002467C0, text_get_us(0x1642), text_get_us(0xF3F));
    }
    if (D_001D5F30_sda_006755F0->options.vehicles[0] != 0) {
        mp_sprintf_us(D_L39_00352DE0.unk_200, text_get_us(0x1673));
    } else {
        mp_sprintf_us(D_L39_00352DE0.unk_200, text_get_us(0x1674));
    }
    if (D_001D5F30_sda_006755F0->options.nodes != 0) {
        mp_sprintf_us(D_L39_00352DE0.unk_220, text_get_us(0x192E));
    } else {
        mp_sprintf_us(D_L39_00352DE0.unk_220, text_get_us(0x192D));
    }
    if (D_001D5F30_sda_006755F0->options.base_defenses != 0) {
        mp_sprintf_us(D_L39_00352DE0.unk_240, text_get_us(0x1933));
    } else {
        mp_sprintf_us(D_L39_00352DE0.unk_240, text_get_us(0x1934));
    }
    if (D_001D5F30_sda_006755F0->options.unlimited_ammo != 0) {
        mp_sprintf_us(D_L39_00352DE0.unk_260, text_get_us(0x17F1));
    }
    if (D_001D5F30_sda_006755F0->options.charge_boots != 0) {
        mp_sprintf_us(D_L39_00352DE0.unk_280, text_get_us(0x1931));
    }
    if (D_001D5F30_sda_006755F0->options.spawn_with_weapons != 0) {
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
/* localdecomp:end func_L39_006755F0 */
