#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/mp_status_messages_draw.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/mp_hero.h"
#include "structs/render_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_006702A0 */
typedef struct {
    /* 0x000 */ u8 pad[0x1A8];
    /* 0x1A8 */ s32 unk_1A8;
} S_006702A0;

extern s32 hud_gui_update_blocked_mp;
extern s32 mp_status_message_count;
extern S_006702A0 mp_score_table;
extern char mp_status_message_texts[][0x30];
extern s32 mp_strlen(char *);
extern void font_draw_string(f32, f32, unsigned long, char *, s32, f32, f32, s32, s32, unsigned long, f32, f32);

/* Draws the queued status messages below the kill messages. Returns 0. */
s32 mp_status_messages_draw(void) {
    s32 i;
    if (hud_gui_update_blocked_mp != 0) {
        return 0;
    }
    for (i = 0; i < mp_status_message_count; i++) {
        f32 y = 0x186 - (mp_score_table.unk_1A8 + i) * 15;
        font_draw_string(15.0f, y, 0xB080FFFF, mp_status_message_texts[i], mp_strlen(mp_status_message_texts[i]), 1.0f, 1.0f, 0, 0, 0x80000000, 0.0f, 0.0f);
    }
    return 0;
}
/* localdecomp:end func_L39_006702A0 */

/* localdecomp:start func_L39_006703B0 */
extern s32 mp_status_message_timers[] __attribute__((section(".sdata")));
extern s32 text_get(s32);
extern s32 mp_sprintf(char *, char *, ...);

/* Adds a status message, made from text 0x1877 and arg0, that stays for 1800 frames. */
void mp_status_message_add(s32 arg0) {
    mp_sprintf(mp_status_message_texts[mp_status_message_count], (char *)text_get(0x1877), arg0);
    mp_status_message_timers[mp_status_message_count] = 0x708;
    mp_status_message_count++;
}
/* localdecomp:end func_L39_006703B0 */

/* localdecomp:start func_L39_00670438 */
typedef struct {
    s32 unk_00;
    s32 time;
    s32 unk_08;
    s32 client_count;
    s32 unk_10;
    u8 pad14[4];
    struct MpScoreTableUnk18 unk_18[8];
    u8 pad38[0x198 - 0x38];
    s16 unk_198[8];
    s32 timer;
    u8 pad1AC[0x1B8 - 0x1AC];
    MpFeedTimer unk_1B8[3];
    u8 pad1F4[0x210 - 0x1F4];
    s32 *scores;
} MpMatchState;
typedef struct {
    /* 0x0000 */ u8 pad[0x2524];
    /* 0x2524 */ s32 body_moby;
    /* 0x2528 */ u8 pad2528[0x2534 - 0x2528];
    /* 0x2534 */ s32 unk_2534;
} X_00670438;

extern MpMatchState mp_score_table_00670438;
extern u8 mp_status_message_texts_00670438[][0x30];
extern s32 *mp_local_player_count;
extern struct MpMatchSettings *mp_match_settings_ptr;
extern struct MpNetworkState mp_network_state;
extern s32 D_001A5E40[];
extern f32 mp_rating_penalty_after_seconds[];
__asm__(".extern D_L39_002463C0, 1");
extern s32 mp_menu_entry_mode;
extern s32 mp_last_local_player_index;
extern u8 mp_match_end_requested;
extern struct MpHero *mp_player_objects[] __attribute__((section(".sdata")));

extern X_00670438 *hero_local_get(s32);
extern void rumble_stop_all(s32);
extern void frame_draw_callback_add(void (*)(void), s32);
extern s32 mp_match_result_banner_draw(void);
extern s32 mp_status_messages_draw(void);
extern s32 mp_kill_feed_draw(void);
extern void level_request_mp(s32, s32);
extern void mp_strcpy(u8 *, u8 *);
extern void mp_match_state_send(s32);
extern void mp_match_end_broadcast(s32);
extern void mp_rating_penalty_apply(void);

/* Per-frame match update: ages messages and kill entries, ends the match on the time limit, base
   loss, capture limit or kill limit (the host decides), and leaves for the next screen 250
   frames after the end. */
void mp_match_update(void) {
    s32 i;
    if (mp_score_table_00670438.unk_1B8[2].counter != 0) {
        for (i = 0; i < *mp_local_player_count; i++) {
            rumble_stop_all(hero_local_get(i)->unk_2534);
        }
        do { mp_score_table_00670438.unk_1B8[2].counter++; } while (0);
        frame_draw_callback_add(mp_match_result_banner_draw, hero_local_get(0)->body_moby);
        if (mp_score_table_00670438.unk_1B8[2].counter >= 250) {
            do {
                if (D_001A5E40[0] != 0) { mp_menu_entry_mode = 3; } else { mp_menu_entry_mode = 4; }
                mp_last_local_player_index = 0;
            } while (0);
            level_request_mp(0x27, 1);
        }
        return;
    }
    if (mp_status_message_count != 0) {
        for (i = 0; i < mp_status_message_count; i++) {
            if (--mp_status_message_timers[i] == 0) {
                s32 n = mp_status_message_count - 1;
                mp_status_message_count = n;
                if (i < n) {
                    mp_status_message_timers[i] = mp_status_message_timers[n];
                    mp_strcpy(mp_status_message_texts_00670438[i], mp_status_message_texts_00670438[n]);
                }
            }
        }
        frame_draw_callback_add((void (*)(void))mp_status_messages_draw, 0);
    }
    mp_score_table_00670438.client_count = mp_network_state.client_count;
    if (mp_score_table_00670438.time == -1) {
        mp_score_table_00670438.time = mp_network_state.time;
        mp_score_table_00670438.unk_08 = 1;
        if (mp_network_state.host != 0) {
            mp_match_state_send(-1);
        }
    }
    if (mp_match_end_requested != 0 || (mp_score_table_00670438.unk_00 != -1 && mp_network_state.time - mp_score_table_00670438.time >= mp_score_table_00670438.unk_00)) {
        mp_match_end_broadcast(1);
    }
    {
        s32 elapsed = mp_network_state.time - mp_score_table_00670438.time;
        if (mp_network_state.unk_BC == 0 && elapsed > 0 && mp_rating_penalty_after_seconds[0] * 1000.0f < (f32)elapsed) {
            mp_rating_penalty_apply();
        }
    }
    if (mp_network_state.host != 0 && mp_score_table_00670438.unk_1B8[2].counter == 0) {
        switch (mp_match_settings_ptr->mode) {
        case 0:
            if (mp_score_table_00670438.unk_10 != -1) {
                mp_match_end_broadcast(3);
            }
            break;
        case 1: {
            s32 n = mp_match_settings_ptr->options.capture_limit;
            if (n > 0) {
                s32 *scores = mp_score_table_00670438.scores;
                if (scores[2] >= n) {
                    mp_score_table_00670438.unk_10 = 0;
                } else {
                    if (scores[3] < n) {
                        break;
                    }
                    mp_score_table_00670438.unk_10 = 1;
                }
                mp_match_end_broadcast(4);
            }
            break;
        }
        case 2:
            if (mp_match_settings_ptr != 0 && mp_match_settings_ptr->options.frag_limit > 0) {
                s32 i;
                for (i = 0; i < 8; i++) {
                    if (mp_match_settings_ptr->options.team_play != 0) {
                        s32 kills = 0;
                        s32 j;
                        for (j = 0; j < 8; j++) {
                            if (mp_match_settings_ptr->clients[j] != -1 && mp_match_settings_ptr->teams[j] == i) {
                                kills += mp_score_table_00670438.unk_18[j].unk_00 - mp_score_table_00670438.unk_198[j];
                            }
                        }
                        if (kills >= mp_match_settings_ptr->options.frag_limit) {
                            mp_score_table_00670438.unk_10 = i;
                            mp_match_end_broadcast(2);
                            break;
                        }
                    } else if (mp_match_settings_ptr->clients[i] != -1 && mp_score_table_00670438.unk_18[i].unk_00 - mp_score_table_00670438.unk_198[i] >= mp_match_settings_ptr->options.frag_limit) {
                        mp_score_table_00670438.unk_10 = ((MpMatchUpdateView *)mp_player_objects[i]->net_data)->unk_04->unk_40;
                        mp_match_end_broadcast(2);
                        break;
                    }
                }
            }
            break;
        }
    }
    if (mp_score_table_00670438.timer != 0 && mp_match_settings_ptr != 0) {
        s32 entry;
        frame_draw_callback_add(mp_kill_feed_draw, 0);
        for (entry = 0; entry < 3; entry++) {
            if (mp_score_table_00670438.unk_1B8[entry].b != 0) {
                mp_score_table_00670438.unk_1B8[entry].b--;
            } else if (mp_score_table_00670438.unk_1B8[entry].a != 0) {
                if (--mp_score_table_00670438.unk_1B8[entry].a == 0) {
                    mp_score_table_00670438.timer--;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_00670438 */
