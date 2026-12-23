#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006A74F8 (src/levels/39_multiplayer_menu/L39_006A74F8.c) */
/* localdecomp:start func_L39_006A4CE8 */
typedef struct V_006A74F8 {
    u8 pad0[0x44];
    void (*f44)(void *, s32, f32, f32);
} V_006A74F8;

typedef struct ResultsWidget {
    u8 pad0[0x60];
    V_006A74F8 *f60;
} ResultsWidget;

typedef struct ResultsBytesRef {
    u8 b[0x16];
} ResultsBytesRef;

typedef struct ResultsAccountIdsData {
    u8 pad0[0x150];
    s32 f150[8];
    u8 pad1[0x17C - 0x170];
    s16 f17C;
    u8 pad2[0x188 - 0x17E];
    ResultsBytesRef f188;
} ResultsAccountIdsData;

typedef struct ResultsMenuStack {
    u8 pad0[0x94];
    s32 f94;
    u8 pad1[0xE0 - 0x98];
    s32 fE0;
    u8 pad2[0x284 - 0xE4];
    s32 f284;
} ResultsMenuStack;

typedef struct ResultsAccountData {
    u8 pad0[0x30];
    s32 *f30;
    u8 pad1[8];
    s32 f3C;
    u8 pad2[8];
    s32 f48;
    s32 f4C;
} ResultsAccountData;

typedef struct ResultsLocalPlayersData {
    u8 pad0[0xC];
    s32 fC;
    u8 pad1[8];
    s32 f18;
    u8 pad2[0x18];
    s32 f34;
    u8 pad3[0x40];
    s32 f78;
    u8 pad4[0x82];
    u8 fFE[0x72];
    s32 f170;
    s32 f174;
    u8 pad5[0x634 - 0x178];
    s32 f634;
} ResultsLocalPlayersData;

typedef struct ResultsPromptData {
    u8 pad0[0x114];
    ResultsWidget *f114;
    u8 pad1[0x470 - 0x118];
    s32 f470;
    u8 f474;
    u8 pad2[3];
    s32 f478;
    u8 pad3[4];
    s32 f480;
    u8 pad4[8];
    s32 f48C;
    u8 f490;
} ResultsPromptData;

extern ResultsAccountData *mp_lobby_context_us;
extern ResultsMenuStack *D_L39_00247A74_006A4CE8;
extern ResultsAccountIdsData *mp_match_settings_ptr_us;
extern s32 *mp_local_player_count_us;
extern ResultsBytesRef mp_match_option_bytes_us __attribute__((section(".sdata")));
extern ResultsLocalPlayersData mp_network_state_us;
extern f32 mp_results_prompt_text_offset_us[];
extern u8 mp_results_empty_text_us[];
extern u8 D_L39_00248A18_006A4CE8[];

extern void mp_results_rematch_prompt_us(void *, s32);
extern s32 mp_menu_input(void *, s32);
extern void func_00199190(void);
extern s32 mp_game_leave_us(s32);
extern s32 mp_channel_join_us(s32, s32, s32);
extern void mp_city_set_channel_us(s32, s32);
extern void level_sound_play_now(s32, s32, s32);
extern void mp_create_prepare_us(s32, s32, s32, s32, s32);
extern s32 func_00120048(u8 *, u8 *, ...);
extern void mp_player_lookup_send_private_us(s32, s32, u8 *, s32);
extern s32 mp_game_join_us(s32, s32, u8 *, s32, s32, s32);
extern s32 func_0037DF98(s32);
extern void mp_menu_message_box(ResultsMenuStack *, void *, void *, s32, s32, f32);
extern void level_request_mp(s32, s32);
extern void mp_results_return_to_city_us(void);

s32 mp_results_input_us(ResultsPromptData *arg0, s32 arg1) {
    u8 buf[0x10];
    s32 i;
    s32 v;
    s32 x;
    ResultsLocalPlayersData *k;
    ResultsLocalPlayersData *p;
    ResultsLocalPlayersData *q;
    ResultsMenuStack *h;
    ResultsAccountData *g;
    s32 t;
    ResultsMenuStack *r;
    s32 e1;
    s32 e2;

    mp_results_rematch_prompt_us(arg0, 0);
    arg0->f114->f60->f44(arg0->f114, 1, mp_results_prompt_text_offset_us[0], 0.0f);
    if (mp_menu_input(arg0, arg1) != 1) {
        if (arg0->f48C) {
            if (--arg0->f48C == 0) {
                mp_match_option_bytes_us = mp_match_settings_ptr_us->f188;
                func_00199190();
                mp_game_leave_us(mp_lobby_context_us->f3C);
                e1 = D_L39_00247A74_006A4CE8->fE0;
                p = &mp_network_state_us;
                mp_channel_join_us(mp_lobby_context_us->f4C, p->f78, 0);
                mp_city_set_channel_us(e1, p->f78);
                D_L39_00247A74_006A4CE8->f284 = 0xC;
            }
        } else {
            k = &mp_network_state_us;
            if (k->f170 == 0) {
                h = D_L39_00247A74_006A4CE8;
                g = mp_lobby_context_us;
                if (arg1 == 7) {
                    if (k->f174 == 0) {
                        if (arg0->f474 && arg0->f470 == -1) {
                            level_sound_play_now(4, 0, 0);
                            mp_create_prepare_us(h->f94, 4, -1, -1, -1);
                            func_00120048(buf, D_L39_00248A18_006A4CE8, 0x52, *mp_lobby_context_us->f30);
                            for (i = 0; i < 8; i++) {
                                v = mp_match_settings_ptr_us->f150[i];
                                if (v != -1 && mp_network_state_us.f34 != v) {
                                    mp_player_lookup_send_private_us(mp_lobby_context_us->f48, v, buf, 1);
                                }
                            }
                            arg0->f48C = 0x1E;
                        } else if (arg0->f478 >= 0) {
                            level_sound_play_now(4, 0, 0);
                            func_00199190();
                            mp_game_leave_us(g->f3C);
                            e2 = D_L39_00247A74_006A4CE8->fE0;
                            q = &mp_network_state_us;
                            mp_channel_join_us(mp_lobby_context_us->f4C, q->f78, 0);
                            mp_city_set_channel_us(e2, q->f78);
                            if (mp_game_join_us(g->f3C, arg0->f478, q->fFE, q->fC, q->f18, arg0->f480)) {
                                D_L39_00247A74_006A4CE8->f284 = 0x21;
                            }
                        }
                    } else {
                        x = mp_match_settings_ptr_us->f17C;
                        if (*mp_local_player_count_us >= 2 && x <= 0x2D) {
                            x += 10;
                        }
                        level_request_mp(x, 0);
                    }
                    return 1;
                }
            }
            if (arg0->f490) {
                t = func_0037DF98(0x173A);
                mp_menu_message_box(D_L39_00247A74_006A4CE8, mp_results_empty_text_us, (void *)t, 4, 0, 0.6f);
                arg0->f490 = 0;
            } else {
                if (arg1 != 5) {
                    return 0;
                }
                mp_results_return_to_city_us();
            }
        }
    }
    return 1;
}
/* localdecomp:end func_L39_006A4CE8 */
