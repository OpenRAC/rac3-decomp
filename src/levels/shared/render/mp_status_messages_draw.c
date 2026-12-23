#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/mp_status_messages_draw.h"

/* localdecomp:start func_L39_006702A0 */
typedef struct { u8 pad[0x1A8]; s32 f1A8; } S_006702A0;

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
        f32 y = 0x186 - (mp_score_table.f1A8 + i) * 15;
        font_draw_string(15.0f, y, 0xB080FFFF, mp_status_message_texts[i], mp_strlen(mp_status_message_texts[i]), 1.0f, 1.0f, 0, 0, 0x80000000, 0.0f, 0.0f);
    }
    return 0;
}
/* localdecomp:end func_L39_006702A0 */

/* localdecomp:start func_L39_006703B0 */
extern char mp_status_message_texts[][0x30];
extern s32 mp_status_message_count;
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
typedef struct { s16 a; s16 b; } MpKillDeathPair;
typedef struct { s32 a; s32 b; s32 pad[2]; s32 f10; } MpFeedTimer;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[4];
    MpKillDeathPair f18[8];
    u8 pad38[0x198 - 0x38];
    s16 f198[8];
    s32 f1A8;
    u8 pad1AC[0x1B8 - 0x1AC];
    MpFeedTimer f1B8[3];
    u8 pad1F4[0x210 - 0x1F4];
    s32 *f210;
} MpMatchState;
typedef struct {
    u8 pad0[0xD0];
    s16 hD0[8];
    s16 hE0[8];
    u8 padF0[0x180 - 0xF0];
    s32 f180;
    u8 pad184[0x197 - 0x184];
    s8 b197;
    s8 b198;
    u8 pad199[4];
    s8 b19D;
} MpGameRules;
typedef struct {
    u8 pad0[0xBC];
    u8 bBC;
    u8 padBD[0x128 - 0xBD];
    s32 f128;
    s32 f12C;
    u8 pad130[0x168 - 0x130];
    u8 b168;
} MpMatchNetState;
typedef struct { u8 pad0[0x40]; s32 f40; } V_00670438;
typedef struct { s32 f0; V_00670438 *f4; } W_00670438;
typedef struct { u8 pad[0x2558]; W_00670438 *f2558; } Z_00670438;
typedef struct { u8 pad[0x2524]; s32 f2524; u8 pad2528[0x2534 - 0x2528]; s32 f2534; } X_00670438;

extern MpMatchState mp_score_table_00670438;
extern u8 mp_status_message_texts_00670438[][0x30];
extern s32 mp_status_message_timers[] __attribute__((section(".sdata")));
extern s32 mp_status_message_count;
extern s32 *mp_local_player_count;
extern MpGameRules *mp_match_settings_ptr;
extern MpMatchNetState mp_network_state;
extern s32 D_001A5E40[];
extern f32 mp_rating_penalty_after_seconds[];
__asm__(".extern D_L39_002463C0, 1");
extern s32 mp_menu_entry_mode;
extern s32 mp_last_local_player_index;
extern u8 mp_match_end_requested;
extern Z_00670438 *mp_player_objects[] __attribute__((section(".sdata")));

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
    if (mp_score_table_00670438.f1B8[2].f10 != 0) {
        for (i = 0; i < *mp_local_player_count; i++) {
            rumble_stop_all(hero_local_get(i)->f2534);
        }
        do { mp_score_table_00670438.f1B8[2].f10++; } while (0);
        frame_draw_callback_add(mp_match_result_banner_draw, hero_local_get(0)->f2524);
        if (mp_score_table_00670438.f1B8[2].f10 >= 250) {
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
    mp_score_table_00670438.fC = mp_network_state.f12C;
    if (mp_score_table_00670438.f4 == -1) {
        mp_score_table_00670438.f4 = mp_network_state.f128;
        mp_score_table_00670438.f8 = 1;
        if (mp_network_state.b168 != 0) {
            mp_match_state_send(-1);
        }
    }
    if (mp_match_end_requested != 0 || (mp_score_table_00670438.f0 != -1 && mp_network_state.f128 - mp_score_table_00670438.f4 >= mp_score_table_00670438.f0)) {
        mp_match_end_broadcast(1);
    }
    {
        s32 elapsed = mp_network_state.f128 - mp_score_table_00670438.f4;
        if (mp_network_state.bBC == 0 && elapsed > 0 && mp_rating_penalty_after_seconds[0] * 1000.0f < (f32)elapsed) {
            mp_rating_penalty_apply();
        }
    }
    if (mp_network_state.b168 != 0 && mp_score_table_00670438.f1B8[2].f10 == 0) {
        switch (mp_match_settings_ptr->f180) {
        case 0:
            if (mp_score_table_00670438.f10 != -1) {
                mp_match_end_broadcast(3);
            }
            break;
        case 1: {
            s32 n = mp_match_settings_ptr->b198;
            if (n > 0) {
                s32 *scores = mp_score_table_00670438.f210;
                if (scores[2] >= n) {
                    mp_score_table_00670438.f10 = 0;
                } else {
                    if (scores[3] < n) {
                        break;
                    }
                    mp_score_table_00670438.f10 = 1;
                }
                mp_match_end_broadcast(4);
            }
            break;
        }
        case 2:
            if (mp_match_settings_ptr != 0 && mp_match_settings_ptr->b197 > 0) {
                s32 i;
                for (i = 0; i < 8; i++) {
                    if (mp_match_settings_ptr->b19D != 0) {
                        s32 kills = 0;
                        s32 j;
                        for (j = 0; j < 8; j++) {
                            if (mp_match_settings_ptr->hE0[j] != -1 && mp_match_settings_ptr->hD0[j] == i) {
                                kills += mp_score_table_00670438.f18[j].a - mp_score_table_00670438.f198[j];
                            }
                        }
                        if (kills >= mp_match_settings_ptr->b197) {
                            mp_score_table_00670438.f10 = i;
                            mp_match_end_broadcast(2);
                            break;
                        }
                    } else if (mp_match_settings_ptr->hE0[i] != -1 && mp_score_table_00670438.f18[i].a - mp_score_table_00670438.f198[i] >= mp_match_settings_ptr->b197) {
                        mp_score_table_00670438.f10 = mp_player_objects[i]->f2558->f4->f40;
                        mp_match_end_broadcast(2);
                        break;
                    }
                }
            }
            break;
        }
    }
    if (mp_score_table_00670438.f1A8 != 0 && mp_match_settings_ptr != 0) {
        s32 entry;
        frame_draw_callback_add(mp_kill_feed_draw, 0);
        for (entry = 0; entry < 3; entry++) {
            if (mp_score_table_00670438.f1B8[entry].b != 0) {
                mp_score_table_00670438.f1B8[entry].b--;
            } else if (mp_score_table_00670438.f1B8[entry].a != 0) {
                if (--mp_score_table_00670438.f1B8[entry].a == 0) {
                    mp_score_table_00670438.f1A8--;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_00670438 */
