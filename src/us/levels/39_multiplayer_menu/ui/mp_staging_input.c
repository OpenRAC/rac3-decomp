#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006C1730 (src/levels/39_multiplayer_menu/L39_006C1730.c) */
/* localdecomp:start func_L39_006BEC18 */
__asm__(".extern D_L39_00247A74_006BEC18, 16");
__asm__(".extern D_L39_002417C0, 16");
__asm__(".extern D_L39_0024D860, 16");
__asm__(".extern D_001DC1E4_sda, 4");

typedef struct S_006C1730_Z {
    u8 pad[0x1C];
    s32 w1C;
} S_006C1730_Z;

typedef struct S_006C1730_I {
    s32 w0;
    s32 w4;
    S_006C1730_Z **w8;
} S_006C1730_I;

typedef struct S_006C1730_Q {
    u8 b0;
    u8 pad1[3];
    s32 w4;
    u8 pad8[0x20];
    S_006C1730_I items[1];
} S_006C1730_Q;

typedef struct S_006C1730_X {
    u8 pad[0x40];
    S_006C1730_Q *w40;
} S_006C1730_X;

typedef struct S_006C1730_P {
    char name[8][16];
    u8 pad80[0x60];
    s16 hE0[8];
    s16 hF0[8];
    u8 pad100[0x50];
    s32 w150[8];
    s32 w170;
    s32 w174;
} S_006C1730_P;

typedef struct S_006C1730_G {
    u8 pad0[0x110];
    s32 w110[0x40];
    u8 pad210[0x64];
    s32 w274;
} S_006C1730_G;

typedef struct S_006C1730_D {
    u8 pad0[0x128];
    s32 w128;
    s32 w12C;
    s32 w130;
    s32 w134;
    s32 w138;
    s32 w13C;
    u8 pad140[0x28];
    u8 b168;
    u8 b169;
    u8 pad16A[0x182];
    s32 w2EC;
    u8 pad2F0[0x304];
    s32 w5F4;
} S_006C1730_D;

typedef struct S_006C1730_VT {
    u8 pad[0x30];
    void (*f30)(void *, s32 *, f32 *);
} S_006C1730_VT;

typedef struct S_006C1730_E {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x58];
    S_006C1730_VT *vt;
} S_006C1730_E;

typedef struct S_006C1730_O {
    u8 pad0[0x110];
    S_006C1730_E *e[0x37];
    u8 pad1EC[0xA4];
    s32 w290;
    u8 pad294[0x14];
    u8 b2A8;
    u8 pad2A9[0xF];
    s32 w2B8;
    s32 w2BC;
    u8 pad2C0[0xC];
    s32 w2CC;
    u8 pad2D0[4];
    s32 w2D4;
    u8 f2D8[8];
    s32 w2E0;
    u8 b2E4;
    u8 b2E5;
    u8 pad2E6[2];
    s32 w2E8;
    s32 w2EC;
    s32 w2F0;
    u8 pad2F4[0xC];
    u8 b300;
    u8 b301;
    u8 b302;
    u8 b303;
} S_006C1730_O;

extern S_006C1730_G *D_L39_00247A74_006BEC18;
extern S_006C1730_P *mp_match_settings_ptr_us;
extern S_006C1730_X *mp_lobby_context_us;
extern S_006C1730_G *D_001DC1E4_sda;
extern S_006C1730_D mp_network_state_us;
extern s32 net_client_index_us[];
extern u8 mp_staging_empty_text_us[];

extern void mp_staging_fill_rows_us(void *);
extern s32 mp_staging_leave(void *, s32, s32, s32);
extern void mp_staging_refresh_match_us(void *);
extern void mp_staging_update_actions_us(void *);
extern void mp_staging_update_skill_us(void *);
extern s32 mp_staging_check_clan_us(void *);
extern s32 mp_staging_update_ready_us(void *);
extern void mp_staging_start_match_us(void *);
extern s32 level_sound_play_now(s32, s32, s32);
extern s32 mp_staging_local_player_us(void *, s32, s32 *);
extern s32 mp_staging_row_to_slot(void *, s32);
extern void mp_staging_request_team_change_us(void *, s32);
extern s32 func_0037DF98(s32);
extern s32 mp_menu_two_choice_popup(void *, s32, s32, s32);
extern s32 mp_menu_message_box(void *, s32, s32, s32, s32, f32);
extern void mp_menu_run_invite_screen(void *, void *, s32, s32);
extern void mp_menu_select_item_us(void *, s32, s32);
extern void mp_staging_edit_player(void *, s32, s32);
extern void mp_staging_request_slot_change_us(void *, s32, s32);
extern s32 mp_staging_local_row_us(void *, s32);
extern s32 mp_game_settings_extract_option(s32, s32);
extern void mp_game_settings_insert_option(s32, void *, s32);
extern s32 mp_menu_input(void *, s32);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void mp_menu_run_ctf_options(void *, s32, s32, s32, u8, s32, s32, u8 *, u8, u8, u8, u8, s32);
extern void int_approach(s32 *, s32, s32);
extern void func_0019CC50(s32, s32);
extern s32 func_00120048(char *, char *, ...);
extern void func_0019B728(s32);
extern void func_00199B60(void);


s32 mp_staging_input_us(S_006C1730_O *obj, s32 arg1) {
    s32 ent;
    S_006C1730_G *ctx;
    S_006C1730_G *g;
    S_006C1730_G *g2;
    S_006C1730_Q *q;
    S_006C1730_I *t;
    s32 i;
    s32 k;
    s32 m;
    s32 kk;
    s32 ty;
    s32 w;
    s32 v;
    s32 mm;
    s32 j;
    s32 h;
    s32 idx;
    s32 n;
    s32 r;
    s32 loc;
    s32 first;
    s32 last;
    s32 flags;
    s32 flags2;
    s32 un;
    f32 fl;
    char buf[0x100];

    g = D_L39_00247A74_006BEC18;
    if (g->w274 >= 0) {
        ent = g->w110[g->w274];
    } else {
        ent = 0;
    }
    if (ent != 0) {
        mp_staging_fill_rows_us(obj);
        return 1;
    }
    if (mp_network_state_us.b169 != 0 || mp_network_state_us.w2EC != 0) {
        mp_staging_leave(obj, 1, 0, -1);
        mp_network_state_us.b169 = 0;
        return 1;
    }
    if (arg1 != 0) {
        obj->w2BC = 0;
    } else {
        obj->w2BC = obj->w2BC + 1;
    }
    mp_staging_refresh_match_us(obj);
    mp_staging_update_actions_us(obj);
    mp_staging_fill_rows_us(obj);
    mp_staging_update_skill_us(obj);
    if (mp_staging_check_clan_us(obj) != 0) {
        return 1;
    }
    if (mp_match_settings_ptr_us != 0) {
        if (mp_match_settings_ptr_us->hF0[0] < 7 && mp_staging_update_ready_us(obj) != 0) {
            return 1;
        }
        if (mp_match_settings_ptr_us->hF0[0] >= 7
            && (mp_network_state_us.w128 + 0x1388 < mp_match_settings_ptr_us->w174
                || (mp_match_settings_ptr_us->hF0[0] >= 7 && mp_network_state_us.w128 >= mp_match_settings_ptr_us->w174))) {
            mp_staging_start_match_us(obj);
            return 1;
        }
        for (k = 0; k < 8; k++) {
            if (mp_match_settings_ptr_us->hE0[k] == net_client_index_us[0] && mp_match_settings_ptr_us->hF0[k] == 5) {
                mp_staging_leave(obj, 1, 0, 0x1600);
                return 1;
            }
        }
    }
    q = mp_lobby_context_us->w40;
    t = 0;
    if (q->b0 != 0 && q->w4 >= 0) {
        t = &q->items[q->w4];
    }
    do {
        if (t != 0) {
            if (mp_match_settings_ptr_us != 0) {
                for (i = 0; i < 8; i++) {
                    h = mp_match_settings_ptr_us->hE0[i];
                    if (h >= 0) {
                        func_0019CC50(h, 0);
                        do {
                            for (j = 0; j < t->w4; j++) {
                                if (mp_match_settings_ptr_us->w150[i] == t->w8[j]->w1C) {
                                    func_0019CC50(h, 1);
                                    break;
                                }
                            }
                        } while (0);
                    }
                }
            }
        }
    } while (0);
    if (mp_match_settings_ptr_us != 0) {
        if (mp_match_settings_ptr_us->hF0[0] >= 7) {
            return 1;
        }
    }
    if (arg1 == 7 && mp_match_settings_ptr_us != 0) {
        level_sound_play_now(4, 0, 0);
        idx = obj->w290 - 15;
        if ((u32)idx < 0x28 && obj->w2B8 == 0) {
            mp_staging_local_player_us(obj, idx, &loc);
            n = mp_staging_row_to_slot(obj, idx);
            if (mp_network_state_us.b168 != 0 && n >= 0 && loc < 0) {
                ctx = D_001DC1E4_sda;
                if (obj->w2E0 == 2) {
                    if (obj->b2E5 == 0) {
                        r = 1;
                    } else {
                        ctx = D_L39_00247A74_006BEC18;
                        r = mp_menu_two_choice_popup(ctx, func_0037DF98(0x16CB), func_0037DF98(0x15FE), 0);
                    }
                } else {
                    r = mp_menu_two_choice_popup(ctx, func_0037DF98(0x16CB), func_0037DF98(0x15FE), 0);
                }
                if (r == 0) {
                    mp_staging_request_team_change_us(obj, idx);
                    g2 = D_L39_00247A74_006BEC18;
                    mp_menu_message_box(g2, func_0037DF98(0x1720), (s32)mp_staging_empty_text_us, 4, 0, 0.6f);
                    return 1;
                }
                if (r == 1) {
                    func_00120048(buf, (char *)func_0037DF98(0x15FF), mp_match_settings_ptr_us->name[n]);
                    g2 = D_L39_00247A74_006BEC18;
                    if (mp_menu_message_box(g2, (s32)buf, func_0037DF98(0x1031), 3, 0, 0.6f) == 1) {
                        mp_match_settings_ptr_us->hF0[n] = 5;
                    }
                }
                return 1;
            } else if (mp_network_state_us.b168 != 0 && n < 0) {
                if (idx - mp_network_state_us.w130 >= mp_network_state_us.w138) {
                    int_approach(&mp_network_state_us.w13C, 0, 1);
                } else {
                    int_approach(&mp_network_state_us.w138, 0, 1);
                }
                if (idx >= mp_network_state_us.w130 + mp_network_state_us.w138 + mp_network_state_us.w13C) {
                    mp_menu_select_item_us(obj, obj->w290 - 1, 0);
                }
            } else if (n >= 0 && loc >= 0 && mp_match_settings_ptr_us->hF0[0] < 7) {
                if (mp_match_settings_ptr_us->hF0[n] == 0) {
                    mp_staging_edit_player(obj, idx, 1);
                    return 1;
                } else if (mp_match_settings_ptr_us->hF0[n] == 6) {
                    if (mp_network_state_us.b168 != 0) {
                        mp_match_settings_ptr_us->hF0[n] = 0;
                        mp_staging_edit_player(obj, idx, 1);
                        return 1;
                    }
                    if (loc == 0) {
                        v = 1;
                    } else {
                        v = 3;
                    }
                    mp_staging_request_slot_change_us(obj, v, loc);
                }
                return 1;
            }
        }
        if (obj->w290 == 3 && obj->w2B8 == 0) {
            kk = mp_staging_local_row_us(obj, 0);
            if (kk >= 0) {
                mm = mp_staging_row_to_slot(obj, kk);
                if (mp_network_state_us.b168 != 0 && mm >= 0) {
                    mp_match_settings_ptr_us->hF0[mm] = 0;
                }
                if (mp_match_settings_ptr_us->hF0[mm] == 0 && mm >= 0) {
                    mp_menu_run_invite_screen(D_L39_00247A74_006BEC18, mp_staging_empty_text_us, 3, (u32)(obj->w2CC - 1) < 2);
                    return 1;
                } else {
                    mp_staging_request_slot_change_us(obj, 4, 0);
                    return 1;
                }
            }
        }
        if (obj->w290 == 5) {
            S_006C1730_G *g3 = D_L39_00247A74_006BEC18;
            mp_menu_run_ctf_options(g3, obj->w2E0, obj->w2D4, obj->w2E8, obj->b2E4, obj->w2EC, obj->w2F0, obj->f2D8,
                              obj->b300, obj->b301, obj->b302, obj->b303, obj->b2E5);
            return 1;
        }
        if (obj->w290 == 4 && mp_network_state_us.b168 != 0) {
            if (obj->b2A8 == 0) {
                return 1;
            }
            w = mp_game_settings_extract_option(3, mp_network_state_us.w5F4);
            if (w < 8) {
                mp_game_settings_insert_option(3, &mp_network_state_us.w5F4, w + 8);
            }
            mp_match_settings_ptr_us->hF0[0] = 7;
            mp_match_settings_ptr_us->w174 = mp_network_state_us.w128 + 0xFA0;
            func_0019B728(2);
            func_00199B60();
            return 1;
        }
    }
    if (arg1 == 8) {
        S_006C1730_G *g3 = D_L39_00247A74_006BEC18;
        mp_menu_run_ctf_options(g3, obj->w2E0, obj->w2D4, obj->w2E8, obj->b2E4, obj->w2EC, obj->w2F0, obj->f2D8,
                          obj->b300, obj->b301, obj->b302, obj->b303, obj->b2E5);
        return 1;
    }
    if (arg1 == 5) {
        level_sound_play_now(0x17, 0, 0);
        mp_staging_leave(obj, 0, 1, -1);
        return 1;
    }
    if (mp_menu_input(obj, arg1) != 0) {
        return 1;
    }
    if ((u32)(obj->w290 - 15) < 0x28) {
        obj->e[obj->w290]->vt->f30(obj->e[obj->w290], &un, &fl);
        first = -1;
        last = -1;
        for (m = 15; m < 0x37; m++) {
            if ((ty = obj->e[m]->w4) == 3 || ty == 4 || ty == 5) {
                if (first == -1) {
                    first = m;
                }
                last = m;
            }
        }
        flags = obj->w290 != first;
        if (obj->w290 != last) {
            flags |= 2;
        }
        mp_menu_highlight_set(obj, flags, 3, 3, 0.5f, fl, 0.805f, 0.035f, 0.041f, 1.0f);
    } else {
        obj->e[obj->w290]->vt->f30(obj->e[obj->w290], &un, &fl);
        first = -1;
        last = -1;
        for (m = 3; m < 5; m++) {
            if ((ty = obj->e[m]->w4) == 3 || ty == 4 || ty == 5) {
                if (first == -1) {
                    first = m;
                }
                last = m;
            }
        }
        flags2 = obj->w290 != first;
        if (obj->w290 != last) {
            flags2 |= 2;
        }
        mp_menu_highlight_set(obj, flags2, 3, 3, 0.287f, fl, 0.38f, 0.035f, 0.041f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L39_006BEC18 */
