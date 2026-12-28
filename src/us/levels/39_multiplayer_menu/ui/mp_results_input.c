#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_006A4CE8 */
typedef struct V_006A74F8 {
    u8 pad0[0x44];
    void (*unk_44)(void *, s32, f32, f32);
} V_006A74F8;

typedef struct ResultsWidget {
    u8 pad0[0x60];
    V_006A74F8 *unk_60;
} ResultsWidget;





typedef struct ResultsPromptData {
    u8 pad0[0x114];
    ResultsWidget *prompt;
    u8 pad1[0x470 - 0x118];
    s32 inviter;
    u8 can_offer_rematch;
    u8 pad2[3];
    s32 rematch_world;
    u8 pad3[4];
    s32 join_option;
    u8 pad4[8];
    s32 rematch_delay;
    u8 leaving;
} ResultsPromptData;

extern struct MpLobbyContext *mp_lobby_context_us;
extern struct MpMenuManager *D_L39_00247A74_006A4CE8;
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern s32 *mp_local_player_count_us;
extern struct MpMatchOptions mp_match_option_bytes_us __attribute__((section(".sdata")));
extern struct MpNetworkState mp_network_state_us;
extern f32 mp_results_prompt_text_offset_us[];
extern u8 mp_results_empty_text_us[];
extern u8 D_L39_00248A18_006A4CE8[];

extern void mp_results_rematch_prompt_us(void *, s32);
extern s32 mp_menu_input(void *, s32);
extern void net_reset_room_data_us(void);
extern s32 mp_game_leave_us(s32);
extern s32 mp_channel_join_us(s32, s32, s32);
extern void mp_city_set_channel_us(s32, s32);
extern void level_sound_play_now(s32, s32, s32);
extern void mp_create_prepare_us(s32, s32, s32, s32, s32);
extern s32 mp_sprintf_us(u8 *, u8 *, ...);
extern void mp_player_lookup_send_private_us(s32, s32, u8 *, s32);
extern s32 mp_game_join_us(s32, s32, u8 *, s32, s32, s32);
extern s32 text_get_us(s32);
extern void mp_menu_message_box(struct Hero *, void *, void *, s32, s32, f32);
extern void level_request_mp_us(s32, s32);
extern void mp_results_return_to_city_us(void);

/* Send rematch invitations, follow the new host or return to the lobby. Count down 30 frames
   before recreating a game. Return 1 for a handled event, 0 otherwise. */
s32 mp_results_input_us(ResultsPromptData *menu, s32 event) {
    u8 buf[0x10];
    s32 i;
    s32 v;
    s32 x;
    struct MpNetworkState *k;
    struct MpNetworkState *p;
    struct MpNetworkState *q;
    struct MpMenuManager *h;
    struct MpLobbyContext *g;
    s32 t;
    struct Hero *r;
    s32 e1;
    s32 e2;

    mp_results_rematch_prompt_us(menu, 0);
    menu->prompt->unk_60->unk_44(menu->prompt, 1, mp_results_prompt_text_offset_us[0], 0.0f);
    if (mp_menu_input(menu, event) != 1) {
        if (menu->rematch_delay) {
            if (--menu->rematch_delay == 0) {
                mp_match_option_bytes_us = mp_match_settings_ptr_us->options;
                net_reset_room_data_us();
                mp_game_leave_us((s32)mp_lobby_context_us->games);
                e1 = D_L39_00247A74_006A4CE8->screens[31];
                p = &mp_network_state_us;
                mp_channel_join_us((s32)mp_lobby_context_us->channels, p->channel_id, 0);
                mp_city_set_channel_us(e1, p->channel_id);
                D_L39_00247A74_006A4CE8->goto_id = 0xC;
            }
        } else {
            k = &mp_network_state_us;
            if (k->offline == 0) {
                h = D_L39_00247A74_006A4CE8;
                g = mp_lobby_context_us;
                if (event == 7 KOREA_ONLY(|| event == 6)) {
                    if (k->game_type == 0) {
                        if (menu->can_offer_rematch && menu->inviter == -1) {
                            level_sound_play_now(4, 0, 0);
                            mp_create_prepare_us(h->screens[12], 4, -1, -1, -1);
                            mp_sprintf_us(buf, D_L39_00248A18_006A4CE8, 0x52, *(s32 *)mp_lobby_context_us->account);
                            for (i = 0; i < 8; i++) {
                                v = mp_match_settings_ptr_us->account_ids[i];
                                if (v != -1 && mp_network_state_us.account != v) {
                                    mp_player_lookup_send_private_us((s32)mp_lobby_context_us->accounts, v, buf, 1);
                                }
                            }
                            menu->rematch_delay = 0x1E;
                        } else if (menu->rematch_world >= 0) {
                            level_sound_play_now(4, 0, 0);
                            net_reset_room_data_us();
                            mp_game_leave_us((s32)g->games);
                            e2 = D_L39_00247A74_006A4CE8->screens[31];
                            q = &mp_network_state_us;
                            mp_channel_join_us((s32)mp_lobby_context_us->channels, q->channel_id, 0);
                            mp_city_set_channel_us(e2, q->channel_id);
                            if (mp_game_join_us((s32)g->games, menu->rematch_world, q->password, q->local_count, q->team, menu->join_option)) {
                                D_L39_00247A74_006A4CE8->goto_id = 0x21;
                            }
                        }
                    } else {
                        x = mp_match_settings_ptr_us->level;
                        if (*mp_local_player_count_us >= 2 && x <= 0x2D) {
                            x += 10;
                        }
                        level_request_mp_us(x, 0);
                    }
                    return 1;
                }
            }
            if (menu->leaving) {
                t = text_get_us(0x173A);
                mp_menu_message_box(D_L39_00247A74_006A4CE8, mp_results_empty_text_us, (void *)t, 4, 0, 0.6f);
                menu->leaving = 0;
            } else {
                if (event != 5) {
                    return 0;
                }
                mp_results_return_to_city_us();
            }
        }
    }
    return 1;
}
/* localdecomp:end func_L39_006A4CE8 */
