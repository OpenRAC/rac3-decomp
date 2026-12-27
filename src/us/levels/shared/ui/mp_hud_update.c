#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/globals_ui.h"
#include "structs/globals_weapons.h"
#include "structs/ui_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_00671A50 */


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


typedef struct {
    u8 pad0[0x108];
    f32 unk_108[2];
    u8 pad110[0x128 - 0x110];
    f32 unk_128[2];
    u8 pad130[0x148 - 0x130];
    f32 unk_148[2];
} MpHudTeamValues;

typedef struct {
    s32 unk_00;
    u8 pad4[0x20C - 4];
    MpHudTeamValues *unk_20C;
    struct {
        u8 pad0[8];
        s32 s8;
        s32 sC;
    } *unk_210;
} G_00674398;


extern s32 *D_001D5A10_sda;
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern G_00674398 D_L39_00352A40;
extern struct MpWeaponTable mp_weapon_table_us[];
extern u8 hero_weapon_bits_decode_table_us[];
extern u8 hero_value_decode_table_us[];
extern s32 mp_local_profile_indices_us[] __attribute__((section(".sdata")));
extern struct MpPlayerProfiles mp_player_profiles_us_l39[];
extern s32 D_L39_00246628[2];
extern s32 D_L39_00246608[2];
extern s32 D_L39_00246648;
extern s32 D_L39_0024664C;
__asm__(".extern D_L39_00246628, 8");
__asm__(".extern D_L39_00246608, 8");
__asm__(".extern D_L39_00246648, 4");
__asm__(".extern D_L39_0024664C, 4");

extern MpHudHero *func_L39_006197C0_00671A50(s32);
extern s32 hero_held_item_mp(void *);
extern s32 hero_weapon_upgraded_mp_us(void *, s32);
extern void mp_health_readout_show(s32, void *);
extern void mp_hud_text_line_set(s32, s32, s32, s32);
extern void mp_hud_ammo_counter_set(s32, s32, s32);
extern void mp_weapon_hud_keep_alive(s32, s32);
extern void mp_hud_button_prompt_show_us(s32, s32, s32);
extern void mp_hud_weapon_upgrade_gauge_set(s32, void *);
extern s32 fast_subtract_rotations_cf(void *);
extern void timer_tick_us(s32 *);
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

static inline u8 DecB_00674398(u8 *qp) {
    u8 *q;
    MpHudUpdateView buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    q = qp;
    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 row;

        row = ((k + i) & 7) * 209;
        *d++ = hero_weapon_bits_decode_table_us[row + m];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.b[4];
}

static inline u16 DecH_00674398(u8 *qp) {
    u8 *q;
    MpHudUpdateView buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    q = qp;
    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 row;

        row = ((k + i) & 7) * 209;
        *d++ = hero_weapon_bits_decode_table_us[row + m];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

static inline u32 DecW_00674398(u8 *qp) {
    u8 *q;
    MpHudUpdateView buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    q = qp;
    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Per-frame HUD update for the local players: weapon, ammo and quick select lines or vehicle
   lines, help timers, the radar or map toggle, and the team bars and match timer. */
void mp_hud_update_us(void) {
    f32 a[2];
    f32 b[2];
    s32 found;
    s32 ok;
    s32 i;
    s32 j;
    s32 k;
    s16 v;

    found = 0;
    for (i = 0; i < *D_001D5A10_sda; i++) {
        MpHudHero *p;
        s32 idx;
        struct MpWeaponTable *e;
        MpHudVehicle *obj;

        p = func_L39_006197C0_00671A50(i);
        if (p->unk_2518 != 0) {
            mp_health_readout_show(0, p);
            found = 1;
            continue;
        }
        idx = hero_held_item_mp(p);
        e = 0;
        if (idx != -1) {
            e = &mp_weapon_table_us[idx];
        }
        obj = p->vehicle;
        if (obj != 0) {
            s32 x;
            s32 y;
            s32 z;

            y = 5;
            x = 0xED36;
            if (obj->unk_2FC == 1) {
                x = 0xED37;
                if (p->vehicle_mode == 5 || p->vehicle_mode == 3) {
                    y = 8;
                    z = obj->unk_2D0->unk_68->s3D4;
                } else {
                    z = obj->unk_2D0->unk_68->s3DC;
                }
            } else if (obj->unk_2FC == 2) {
                x = 0xED4B;
                z = 5;
            } else {
                z = 5;
            }
            mp_hud_text_line_set(x, 0, 0, p->player);
            mp_hud_text_line_set(-1, 0, 1, p->player);
            mp_hud_ammo_counter_set(z, y, p->player);
            mp_weapon_hud_keep_alive(p->player, 10);
            mp_health_readout_show(10, p);
            mp_hud_button_prompt_show_us(x, p->vehicle->unk_2D8 != 0, p->vehicle->unk_2DC != 0);
        } else if (e != 0) {
            for (k = 0; k < 3; k++) {
                if ((v = DecB_00674398(&p->unk_1A32[k])) != 0) {
                    struct MpWeaponTable *e2;

                    if (hero_weapon_upgraded_mp_us(p, v)) {
                        e2 = &mp_weapon_table_us[mp_weapon_table_us[v].mp_weapon_index2];
                    } else {
                        e2 = &mp_weapon_table_us[v];
                    }
                    mp_hud_text_line_set(e2->text_id, ((s16)DecH_00674398(&p->unk_1A41) >> v) & 1, k, p->player);
                    if (k == 0) {
                        if (v != 9) {
                            s16 w;
                            struct MpWeaponTable *e3;

                            w = DecH_00674398(&p->unk_1A52[v]);
                            if (hero_weapon_upgraded_mp_us(p, v)) {
                                e3 = &mp_weapon_table_us[mp_weapon_table_us[v].mp_weapon_index2];
                            } else {
                                e3 = &mp_weapon_table_us[v];
                            }
                            mp_hud_ammo_counter_set(w, e3->enabled, p->player);
                        }
                        mp_hud_weapon_upgrade_gauge_set(v, p);
                        if (mp_weapon_table_us[idx].unk_08 != 0 || idx == 12) {
                            mp_weapon_hud_keep_alive(p->player, 10);
                        }
                    }
                } else {
                    mp_hud_text_line_set(0, 0, k, p->player);
                }
            }
        }
        if (p->unk_2514 == 0) {
            if (p->unk_2534->pressed & 0x200) {
                if ((DecW_00674398(&p->state) ^ 0x31) != 0) {
                    p->unk_2514 = 360;
                }
            }
        }
        if (p->unk_2518 == 0) {
            struct MpPlayerProfiles *r;
            s32 t;
            s32 flag;

            if (p->unk_2514 > 0) {
                mp_health_readout_show(p->unk_2514, p);
                p->unk_2514 = 0;
            }
            t = mp_local_profile_indices_us[p->player];
            r = mp_player_profiles_us_l39;
            flag = 0;
            switch (r[t].name[48]) {
            case 0:
                flag = (p->unk_2534->menu_pressed >> 8) & 1;
                break;
            case 1:
                flag = (p->unk_2534->menu_pressed >> 10) & 1;
                break;
            case 2:
                flag = (*(unsigned long *)&p->unk_2534->menu_held & 0x50000000000) != 0;
                break;
            }
            if (flag) {
                p->unk_44F0 = 10;
                if (p->unk_2534->menu_pressed & 0x100) {
                    overlay_set_second_flag_mp(i, (overlay_get_second_flag_mp(i) ^ 1) & 0xFF);
                }
            } else if (fast_subtract_rotations_cf(&p->unk_44F0) == 2) {
                if (p->unk_2534->menu_held & 0x400) {
                    overlay_set_second_flag_mp(i, (overlay_get_second_flag_mp(i) ^ 1) & 0xFF);
                }
            }
            if (overlay_is_requested_mp(i) == 0) {
                mp_radar_keep_alive(i, 10);
                if (D_L39_00352A40.unk_00 != -1) {
                    mp_match_timer_keep_alive(i, 10);
                }
            } else {
                overlay_hold_mp(i, 10);
            }
        }
    }
    ok = 1;
    if (mp_match_settings_ptr_us->mode == 0) {
        for (j = 0; j < 2; j++) {
            if (D_L39_00352A40.unk_20C->unk_128[j] != D_L39_00352A40.unk_20C->unk_148[j]) {
                D_L39_00246628[j] = D_L39_00246648;
                D_L39_00352A40.unk_20C->unk_128[j] = D_L39_00352A40.unk_20C->unk_148[j];
            }
            if (D_L39_00246628[j] > 0 && D_L39_00246608[j] <= 0) {
                D_L39_00246608[j] = D_L39_0024664C;
            }
            b[j] = D_L39_00246608[j] / D_L39_0024664C;
            a[j] = D_L39_00352A40.unk_20C->unk_128[j] / D_L39_00352A40.unk_20C->unk_108[j];
            if (a[j] > 1.0f) {
                a[j] = 1.0f;
            }
            if (a[j] < 0.0f) {
                a[j] = 0.0f;
            }
            timer_tick_us(&D_L39_00246608[j]);
            timer_tick_us(&D_L39_00246628[j]);
        }
    } else if (mp_match_settings_ptr_us->mode == 1) {
        f32 f;
        f32 x;

        f = 3.0f;
        if (mp_match_settings_ptr_us->options.capture_limit > 0) {
            f = mp_match_settings_ptr_us->options.capture_limit;
        } else {
            x = D_L39_00352A40.unk_210->s8;
            f = x < f ? f : x;
            x = D_L39_00352A40.unk_210->sC;
            f = x < f ? f : x;
        }
        a[0] = D_L39_00352A40.unk_210->s8 / f;
        a[1] = D_L39_00352A40.unk_210->sC / f;
        b[0] = 0.0f;
        b[1] = 0.0f;
        if (a[0] > 1.0f) {
            a[0] = 1.0f;
        }
        if (a[0] < 0.0f) {
            a[0] = 0.0f;
        }
        if (a[1] > 1.0f) {
            a[1] = 1.0f;
        }
        if (a[1] < 0.0f) {
            a[1] = 0.0f;
        }
    } else {
        ok = 0;
    }
    if (ok) {
        if (found == 0 || *D_001D5A10_sda == 2) {
            mp_match_hud_set_team_bars(10, a, b);
        }
    }
    if (*D_001D5A10_sda == 2) {
        mp_splitscreen_filler_show_2p(10);
    } else if (*D_001D5A10_sda == 3) {
        mp_splitscreen_filler_show_3p(10);
    }
    if (D_L39_00352A40.unk_00 != -1 && (found == 0 || *D_001D5A10_sda == 2) && *D_001D5A10_sda < 3) {
        mp_match_timer_keep_alive(0, 10);
    } else {
        mp_match_timer_dismiss();
    }
}
/* localdecomp:end func_L39_00671A50 */
