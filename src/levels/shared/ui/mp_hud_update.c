#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/mp_hud_update.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/globals_vehicles.h"
#include "structs/globals_weapons.h"
#include "structs/ui_types.h"
#include "structs/mp_hero.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_00674398 */


typedef struct {
    u8 pad0[0x68];
    struct {
        u8 pad0[0x3D4];
        s32 s3D4;
        u8 pad3D8[4];
        s32 s3DC;
    } *unk_68;
} Q_00674398;

typedef struct {
    u8 pad0[0x2D0];
    Q_00674398 *unk_2D0;
    s32 unk_2D4;
    s32 unk_2D8;
    s32 unk_2DC;
    u8 pad2E0[0x2FC - 0x2E0];
    s16 unk_2FC;
} MpHudVehicle;


typedef struct {
    u8 pad0[0x19E4];
    u8 state;
    u8 pad19E5[0x1A32 - 0x19E5];
    u8 unk_1A32[3];
    u8 pad1A35[0x1A41 - 0x1A35];
    u8 unk_1A41;
    u8 pad1A42[0x1A52 - 0x1A42];
    u8 unk_1A52[10];
    u8 pad1A5C[0x24C9 - 0x1A5C];
    u8 player;
    u8 pad24CA[0x2514 - 0x24CA];
    s32 unk_2514;
    u8 unk_2518;
    u8 pad2519[0x2528 - 0x2519];
    MpHudVehicle *vehicle;
    u8 pad252C[0x2534 - 0x252C];
    MpHudPad *unk_2534;
    u8 pad2538[0x254C - 0x2538];
    s32 vehicle_mode;
    u8 pad2550[0x44F0 - 0x2550];
    u8 unk_44F0;
} MpHudHero;


extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00241120, 16");
extern struct MpMatchSettings *mp_match_settings_ptr;
__asm__(".extern D_L39_00241640, 16");
extern struct MpScoreTable mp_score_table;
extern struct MpWeaponTable mp_weapon_table[];
extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_value_decode_table[];
extern s32 mp_local_profile_indices[] __attribute__((section(".sdata")));
extern struct MpPlayerProfiles mp_player_profiles[];
extern s32 mp_team_bar_flash_holds[2];
extern s32 mp_team_bar_flash_timers[2];
extern s32 mp_team_bar_flash_hold_frames;
extern s32 mp_team_bar_flash_frames;
__asm__(".extern D_L39_002464A8, 8");
__asm__(".extern D_L39_00246488, 8");
__asm__(".extern D_L39_002464C8, 4");
__asm__(".extern D_L39_002464CC, 4");

extern MpHudHero *hero_local_get_00674398(s32);
extern s32 hero_held_item_mp(void *);
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern void mp_health_readout_show(s32, void *);
extern void mp_hud_text_line_set(s32, s32, s32, s32);
extern void mp_hud_ammo_counter_set(s32, s32, s32);
extern void mp_weapon_hud_keep_alive(s32, s32);
extern void mp_hud_button_prompt_show(s32, s32, s32);
extern void mp_hud_weapon_upgrade_gauge_set(s32, void *);
extern s32 fast_subtract_rotations_cf(void *);
extern void timer_tick(s32 *);
extern s32 overlay_get_second_flag_mp(s32);
extern void overlay_set_second_flag_mp(s32, s32);
extern s32 overlay_is_requested_mp(s32);
extern void overlay_hold_mp(s32, s32);
extern void mp_radar_keep_alive(s32, s32);
extern void mp_match_timer_keep_alive(s32, s32);
extern void mp_match_timer_dismiss(void);
extern void mp_match_hud_set_team_bars(s32, f32 *, f32 *);
extern void mp_splitscreen_filler_show_2p(s32);
extern void mp_splitscreen_filler_show_3p(s32);

/* Reads the scrambled byte at qp; 0 when it was never set. */
static inline u8 DecB_00674398(u8 *cell_ptr) {
    u8 *cell;
    MpHudUpdateView plain;
    u32 low;
    u32 high;
    s32 seed;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *dst;

    cell = cell_ptr;
    if (*cell == 0) {
        return 0;
    }
    seed = *cell;
    rotation = ((u32)cell - seed) & 7;
    column = seed + 1;
    dst = plain.b;
    for (i = 0; i < 24; i += 3) {
        s32 row;

        row = ((rotation + i) & 7) * 209;
        *dst++ = hero_weapon_bits_decode_table[row + column];
    }
    low = plain.w[0] ^ (u32)cell;
    high = plain.w[1] ^ low;
    plain.w[0] = low;
    plain.w[1] = (high >> 16) / (((high ^ (high >> 16)) << 16) + 1);
    return plain.b[4];
}

/* Reads the scrambled 16-bit value at qp; 0 when it was never set. */
static inline u16 DecH_00674398(u8 *cell_ptr) {
    u8 *cell;
    MpHudUpdateView plain;
    u32 low;
    u32 high;
    s32 seed;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *dst;

    cell = cell_ptr;
    if (*cell == 0) {
        return 0;
    }
    seed = *cell;
    rotation = ((u32)cell - seed) & 7;
    column = seed + 1;
    dst = plain.b;
    for (i = 0; i < 24; i += 3) {
        s32 row;

        row = ((rotation + i) & 7) * 209;
        *dst++ = hero_weapon_bits_decode_table[row + column];
    }
    low = plain.w[0] ^ (u32)cell;
    high = plain.w[1] ^ low;
    plain.w[0] = low;
    plain.w[1] = (high >> 16) / (((high ^ (high >> 16)) << 16) + 1);
    return plain.h[2];
}

/* Reads the scrambled 32-bit value at qp; 0 when it was never set. */
static inline u32 DecW_00674398(u8 *cell_ptr) {
    u8 *cell;
    MpHudUpdateView plain;
    u32 low;
    u32 high;
    s32 seed;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *dst;

    cell = cell_ptr;
    if (*cell == 0) {
        return 0;
    }
    seed = *cell;
    rotation = ((u32)cell - seed) & 7;
    column = seed + 1;
    dst = plain.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_value_decode_table[column + ((rotation + i) & 7) * 255];
    }
    low = plain.w[0] ^ (u32)cell;
    high = plain.w[1] ^ low;
    plain.w[0] = low;
    plain.w[1] = high;
    return high;
}

/* Per-frame HUD update for the local players: weapon, ammo and quick select lines or vehicle
   lines, help timers, the radar or map toggle, and the team bars and match timer. */
void mp_hud_update(void) {
    f32 bar_fractions[2];
    f32 bar_flashes[2];
    s32 found;
    s32 show_bars;
    s32 i;
    s32 j;
    s32 k;
    s16 v;

    found = 0;
    for (i = 0; i < *mp_local_player_count; i++) {
        MpHudHero *ratchet;
        s32 held_weapon;
        struct MpWeaponTable *weapon;
        MpHudVehicle *vehicle;

        ratchet = hero_local_get_00674398(i);
        if (ratchet->unk_2518 != 0) {
            mp_health_readout_show(0, ratchet);
            found = 1;
            continue;
        }
        held_weapon = hero_held_item_mp(ratchet);
        weapon = 0;
        if (held_weapon != -1) {
            weapon = &mp_weapon_table[held_weapon];
        }
        vehicle = ratchet->vehicle;
        if (vehicle != 0) {
            s32 x;
            s32 y;
            s32 z;

            y = 5;
            x = 0xED36;
            if (vehicle->unk_2FC == 1) {
                x = 0xED37;
                if (ratchet->vehicle_mode == 5 || ratchet->vehicle_mode == 3) {
                    y = 8;
                    z = vehicle->unk_2D0->unk_68->s3D4;
                } else {
                    z = vehicle->unk_2D0->unk_68->s3DC;
                }
            } else if (vehicle->unk_2FC == 2) {
                x = 0xED4B;
                z = 5;
            } else {
                z = 5;
            }
            mp_hud_text_line_set(x, 0, 0, ratchet->player);
            mp_hud_text_line_set(-1, 0, 1, ratchet->player);
            mp_hud_ammo_counter_set(z, y, ratchet->player);
            mp_weapon_hud_keep_alive(ratchet->player, 8);
            mp_health_readout_show(8, ratchet);
            mp_hud_button_prompt_show(x, ratchet->vehicle->unk_2D8 != 0, ratchet->vehicle->unk_2DC != 0);
        } else if (weapon != 0) {
            for (k = 0; k < 3; k++) {
                if ((v = DecB_00674398(&ratchet->unk_1A32[k])) != 0) {
                    struct MpWeaponTable *e2;

                    if (hero_weapon_upgraded_mp(ratchet, v)) {
                        e2 = &mp_weapon_table[mp_weapon_table[v].mp_weapon_index2];
                    } else {
                        e2 = &mp_weapon_table[v];
                    }
                    mp_hud_text_line_set(e2->text_id, ((s16)DecH_00674398(&ratchet->unk_1A41) >> v) & 1, k, ratchet->player);
                    if (k == 0) {
                        if (v != 9) {
                            s16 w;
                            struct MpWeaponTable *e3;

                            w = DecH_00674398(&ratchet->unk_1A52[v]);
                            if (hero_weapon_upgraded_mp(ratchet, v)) {
                                e3 = &mp_weapon_table[mp_weapon_table[v].mp_weapon_index2];
                            } else {
                                e3 = &mp_weapon_table[v];
                            }
                            mp_hud_ammo_counter_set(w, e3->enabled, ratchet->player);
                        }
                        mp_hud_weapon_upgrade_gauge_set(v, ratchet);
                        if (mp_weapon_table[held_weapon].unk_08 != 0 || held_weapon == 12) {
                            mp_weapon_hud_keep_alive(ratchet->player, 8);
                        }
                    }
                } else {
                    mp_hud_text_line_set(0, 0, k, ratchet->player);
                }
            }
        }
        if (ratchet->unk_2514 == 0) {
            if (ratchet->unk_2534->pressed & 0x200) {
                if ((DecW_00674398(&ratchet->state) ^ 0x31) != 0) {
                    ratchet->unk_2514 = 300;
                }
            }
        }
        if (ratchet->unk_2518 == 0) {
            struct MpPlayerProfiles *r;
            s32 t;
            s32 flag;

            if (ratchet->unk_2514 > 0) {
                mp_health_readout_show(ratchet->unk_2514, ratchet);
                ratchet->unk_2514 = 0;
            }
            t = mp_local_profile_indices[ratchet->player];
            r = mp_player_profiles;
            flag = 0;
            switch (r[t].name[48]) {
            case 0:
                flag = (ratchet->unk_2534->menu_pressed >> 8) & 1;
                break;
            case 1:
                flag = (ratchet->unk_2534->menu_pressed >> 10) & 1;
                break;
            case 2:
                flag = (*(unsigned long *)&ratchet->unk_2534->menu_held & 0x50000000000) != 0;
                break;
            }
            if (flag) {
                ratchet->unk_44F0 = 8;
                if (ratchet->unk_2534->menu_pressed & 0x100) {
                    overlay_set_second_flag_mp(i, (overlay_get_second_flag_mp(i) ^ 1) & 0xFF);
                }
            } else if (fast_subtract_rotations_cf(&ratchet->unk_44F0) == 2) {
                if (ratchet->unk_2534->menu_held & 0x400) {
                    overlay_set_second_flag_mp(i, (overlay_get_second_flag_mp(i) ^ 1) & 0xFF);
                }
            }
            if (overlay_is_requested_mp(i) == 0) {
                mp_radar_keep_alive(i, 10);
                if (mp_score_table.unk_00 != -1) {
                    mp_match_timer_keep_alive(i, 10);
                }
            } else {
                overlay_hold_mp(i, 10);
            }
        }
    }
    show_bars = 1;
    if (mp_match_settings_ptr->mode == 0) {
        for (j = 0; j < 2; j++) {
            if (mp_score_table.tbl->unk_128[j] != mp_score_table.tbl->unk_148[j]) {
                mp_team_bar_flash_holds[j] = (mp_team_bar_flash_hold_frames * 5 + 2) / 6;
                mp_score_table.tbl->unk_128[j] = mp_score_table.tbl->unk_148[j];
            }
            if (mp_team_bar_flash_holds[j] > 0 && mp_team_bar_flash_timers[j] <= 0) {
                mp_team_bar_flash_timers[j] = (mp_team_bar_flash_frames * 5 + 2) / 6;
            }
            bar_flashes[j] = mp_team_bar_flash_timers[j] / ((mp_team_bar_flash_frames * 5 + 2) / 6);
            bar_fractions[j] = mp_score_table.tbl->unk_128[j] / mp_score_table.tbl->unk_108[j];
            if (bar_fractions[j] > 1.0f) {
                bar_fractions[j] = 1.0f;
            }
            if (bar_fractions[j] < 0.0f) {
                bar_fractions[j] = 0.0f;
            }
            timer_tick(&mp_team_bar_flash_timers[j]);
            timer_tick(&mp_team_bar_flash_holds[j]);
        }
    } else if (mp_match_settings_ptr->mode == 1) {
        f32 f;
        f32 x;

        f = 3.0f;
        if (mp_match_settings_ptr->options.capture_limit > 0) {
            f = mp_match_settings_ptr->options.capture_limit;
        } else {
            x = mp_score_table.unk_210->unk_08;
            f = x < f ? f : x;
            x = mp_score_table.unk_210->unk_0C;
            f = x < f ? f : x;
        }
        bar_fractions[0] = mp_score_table.unk_210->unk_08 / f;
        bar_fractions[1] = mp_score_table.unk_210->unk_0C / f;
        bar_flashes[0] = 0.0f;
        bar_flashes[1] = 0.0f;
        if (bar_fractions[0] > 1.0f) {
            bar_fractions[0] = 1.0f;
        }
        if (bar_fractions[0] < 0.0f) {
            bar_fractions[0] = 0.0f;
        }
        if (bar_fractions[1] > 1.0f) {
            bar_fractions[1] = 1.0f;
        }
        if (bar_fractions[1] < 0.0f) {
            bar_fractions[1] = 0.0f;
        }
    } else {
        show_bars = 0;
    }
    if (show_bars) {
        if (found == 0 || *mp_local_player_count == 2) {
            mp_match_hud_set_team_bars(10, bar_fractions, bar_flashes);
        }
    }
    if (*mp_local_player_count == 2) {
        mp_splitscreen_filler_show_2p(10);
    } else if (*mp_local_player_count == 3) {
        mp_splitscreen_filler_show_3p(10);
    }
    if (mp_score_table.unk_00 != -1 && (found == 0 || *mp_local_player_count == 2) && *mp_local_player_count < 3) {
        mp_match_timer_keep_alive(0, 10);
    } else {
        mp_match_timer_dismiss();
    }
}
/* localdecomp:end func_L39_00674398 */

/* localdecomp:start func_L39_00674E08 */
typedef struct {
    u8 pad0[0x18A0];
    u8 arr[4][0xB50];
} MpQuickSelectDrawMenus;
__asm__(".extern D_L39_002464D4, 4");
__asm__(".extern D_L39_002464D8, 4");
extern s32 split_screen_view_index;
extern struct MpHudGui *mp_hud_gui;
extern struct MpRequestSlots mp_request_slots[];
extern s32 mp_quick_select_extra_x;
extern s32 mp_quick_select_extra_y;
extern struct MpHero *hero_local_get(s32);
extern void quick_select_layout_mp(void *);
extern void quick_l39_select_draw_mp(void *, s32);
extern u32 hud_player_panel_alpha(void *);
extern void mp_radial_menu_draw(void *, s32, s32, s32, u32);

/* Draw callback for the quick select menus: lays them out in split screen, draws the current
   player's and, for a single player, its extra part. Returns 0. */
s32 mp_quick_select_draw(void) {
    struct MpHero *ratchet = hero_local_get(split_screen_view_index);
    s32 i;
    u32 color;
    MpQuickSelectDrawMenus *menus;
    MpQuickSelectDrawMenus *current_menus;
    if (*mp_local_player_count >= 2) {
        for (i = 0; i < 4; i++) {
            MpQuickSelectDrawMenus *split_menus = &mp_hud_gui->rooms;
            quick_select_layout_mp(&split_menus->arr[i]);
        }
    }
    current_menus = &mp_hud_gui->rooms;
    quick_l39_select_draw_mp(&current_menus->arr[split_screen_view_index], split_screen_view_index);
    if (mp_request_slots[ratchet->player_index].unk_00 == 0) {
        if (*mp_local_player_count == 1) {
            menus = &mp_hud_gui->rooms;
            color = hud_player_panel_alpha(&menus->arr[split_screen_view_index]);
            mp_radial_menu_draw(menus, split_screen_view_index, mp_quick_select_extra_x, mp_quick_select_extra_y, color >> 24);
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00674E08 */

/* localdecomp:start func_L39_00674F50 */

typedef struct MpQuickSelectFillHero {
    u8 pad0[0x1A11];
    u8 unk_1A11;
    u8 pad1A12[0x1A40 - 0x1A12];
    u8 cell;
    u8 pad1A41[0x24C9 - 0x1A41];
    u8 unk_24C9;
} MpQuickSelectFillHero;

typedef struct MpQuickSelectFillEntry {
    s32 unk_00;
    u8 pad4[0x14];
    s32 unk_18;
} MpQuickSelectFillEntry;

typedef struct MpQuickSelectFillPage {
    MpQuickSelectFillEntry e[8];
} MpQuickSelectFillPage;

extern s32 quick_select_slot_count_mp[] __attribute__((section(".sdata")));
extern s32 *mp_quick_select_slot_pages[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_00246500, 8");
__asm__(".extern D_L39_00246510, 8");
__asm__(".extern D_L39_00246518, 8");
extern s32 quick_select_page_mp[] __attribute__((section(".sdata")));
extern u8 quick_select_second_page_timers_mp[] __attribute__((section(".sdata")));
extern s32 mp_quick_select_page_lists[] __attribute__((section(".sdata")));
extern MpQuickSelectFillPage mp_quick_select_entries[];
extern u16 mp_weapon_icon_id_1[];
extern u16 mp_weapon_icon_id_2[];
extern u16 mp_weapon_icon_id_3[];
extern u16 mp_weapon_icon_id_4[];
extern u16 mp_weapon_icon_id_5[];
extern u16 mp_weapon_icon_id_6[];
extern u16 mp_weapon_icon_id_7[];
extern u16 mp_weapon_icon_id_9[];
extern u16 mp_weapon_icon_id_11[];
extern u16 mp_weapon_icon_id_12[];

/* Reads the scrambled 16-bit value at q; 0 when it was never set. */
static __inline__ u16 Dec2_00674F50(u8 *cell) {
    MpHudUpdateView plain;
    u32 low;
    u32 high;
    s32 seed;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *dst;

    if (*cell == 0) {
        return 0;
    }
    seed = *cell;
    rotation = ((u32)cell - seed) & 7;
    column = seed + 1;
    dst = plain.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = hero_weapon_bits_decode_table[((rotation + i) & 7) * 209 + column];
    }
    low = plain.w[0] ^ (u32)cell;
    high = plain.w[1] ^ low;
    plain.w[0] = low;
    plain.w[1] = (high >> 16) / (((high ^ (high >> 16)) << 16) + 1);
    return plain.h[2];
}

/* Fills a local player's quick select menu with the weapons the hero owns, or with the second
   page of gadgets and other entries. */
void mp_quick_select_fill(u8 *hero_ptr) {
    MpQuickSelectFillHero *ratchet = (MpQuickSelectFillHero *)hero_ptr;
    s32 player = ratchet->unk_24C9;
    s32 j;
    unsigned long owned;

    quick_select_page_mp[player] = 0;
    mp_quick_select_slot_pages[player] = &mp_quick_select_page_lists[player];
    quick_select_slot_count_mp[0] = 8;
    for (j = 0; j < 8; j++) {
        mp_quick_select_entries[player].e[j].unk_00 = 0;
        mp_quick_select_entries[player].e[j].unk_18 = 0;
    }
    if (quick_select_second_page_timers_mp[player] != 0) {
        if ((Dec2_00674F50(&ratchet->cell) >> 11) & 1) {
            mp_quick_select_entries[player].e[0].unk_00 = mp_weapon_icon_id_11[0];
            mp_quick_select_entries[player].e[0].unk_18 = 11;
        }
        if ((Dec2_00674F50(&ratchet->cell) >> 12) & 1) {
            mp_quick_select_entries[player].e[1].unk_00 = mp_weapon_icon_id_12[0];
            mp_quick_select_entries[player].e[1].unk_18 = 12;
        }
        mp_quick_select_entries[player].e[2].unk_00 = 0xED49;
        mp_quick_select_entries[player].e[2].unk_18 = -2;
        mp_quick_select_entries[player].e[4].unk_00 = 0xED4C;
        mp_quick_select_entries[player].e[4].unk_18 = -4;
        if (ratchet->unk_1A11 != 0) {
            mp_quick_select_entries[player].e[5].unk_00 = 0xED3A;
            mp_quick_select_entries[player].e[5].unk_18 = -1;
        }
        mp_quick_select_entries[player].e[6].unk_00 = 0xED4E;
        mp_quick_select_entries[player].e[6].unk_18 = -3;
    } else {
        owned = Dec2_00674F50(&ratchet->cell);
        if (((owned >> 1) & 1) == 1) {
            mp_quick_select_entries[player].e[0].unk_00 = mp_weapon_icon_id_1[0];
            mp_quick_select_entries[player].e[0].unk_18 = 1;
        }
        owned = Dec2_00674F50(&ratchet->cell);
        if (((owned >> 5) & 1) == 1) {
            mp_quick_select_entries[player].e[1].unk_00 = mp_weapon_icon_id_5[0];
            mp_quick_select_entries[player].e[1].unk_18 = 5;
        }
        owned = Dec2_00674F50(&ratchet->cell);
        if (((owned >> 4) & 1) == 1) {
            mp_quick_select_entries[player].e[2].unk_00 = mp_weapon_icon_id_4[0];
            mp_quick_select_entries[player].e[2].unk_18 = 4;
        }
        owned = Dec2_00674F50(&ratchet->cell);
        if (((owned >> 7) & 1) == 1) {
            mp_quick_select_entries[player].e[3].unk_00 = mp_weapon_icon_id_7[0];
            mp_quick_select_entries[player].e[3].unk_18 = 7;
        }
        owned = Dec2_00674F50(&ratchet->cell);
        if (((owned >> 2) & 1) == 1) {
            mp_quick_select_entries[player].e[4].unk_00 = mp_weapon_icon_id_2[0];
            mp_quick_select_entries[player].e[4].unk_18 = 2;
        }
        owned = Dec2_00674F50(&ratchet->cell);
        if (((owned >> 6) & 1) == 1) {
            mp_quick_select_entries[player].e[5].unk_00 = mp_weapon_icon_id_6[0];
            mp_quick_select_entries[player].e[5].unk_18 = 6;
        }
        owned = Dec2_00674F50(&ratchet->cell);
        if (((owned >> 3) & 1) == 1) {
            mp_quick_select_entries[player].e[6].unk_00 = mp_weapon_icon_id_3[0];
            mp_quick_select_entries[player].e[6].unk_18 = 3;
        }
        if ((Dec2_00674F50(&ratchet->cell) >> 9) & 1) {
            mp_quick_select_entries[player].e[7].unk_00 = mp_weapon_icon_id_9[0];
            mp_quick_select_entries[player].e[7].unk_18 = 9;
        }
    }
}
/* localdecomp:end func_L39_00674F50 */
