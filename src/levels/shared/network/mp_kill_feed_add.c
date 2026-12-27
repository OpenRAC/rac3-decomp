#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/mp_kill_feed_add.h"
#include "structs/mp_hero.h"
#include "structs/globals_ui.h"
#include "structs/network_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_00670968 */
typedef struct {
    s32 killer;
    s32 victim;
    s32 verb;
    s32 min_time;
    s32 unk_10;
} MpKillMessage;

typedef struct {
    u8 pad0[0x1A8];
    s32 counter;
    MpKillMessage e[3];
} G_00670968;

typedef struct {
    u8 pad0[0x2544];
    s32 unk_2544;
} R_00670968;

extern G_00670968 mp_score_table;
extern s32 *mp_local_player_count;
extern R_00670968 *hero_local_get(s32);

/* Adds a kill message for killer arg0 and victim arg1 with verb arg2, replacing the entry with
   the least time left. It shows later and longer when player 0 of this console is the killer. */
void mp_kill_feed_add(s32 killer, s32 victim, s32 verb) {
    s32 slot = 0;
    s32 min_time;
    s32 i;
    s32 local_index;
    R_00670968 *ratchet;

    mp_score_table.counter++;
    min_time = mp_score_table.e[0].min_time;
    if (*mp_local_player_count < 3) {
        if (mp_score_table.counter >= 4) {
            mp_score_table.counter = 3;
        }
    } else {
        if (mp_score_table.counter >= 3) {
            mp_score_table.counter = 2;
        }
    }
    if (min_time > 0) {
        for (i = 0; i < (*mp_local_player_count < 3 ? 3 : 2); i++) {
            if (mp_score_table.e[i].min_time < min_time) {
                min_time = mp_score_table.e[i].min_time;
                slot = i;
            }
        }
    }
    local_index = -1;
    ratchet = hero_local_get(0);
    if (ratchet != 0) {
        local_index = ratchet->unk_2544;
    }
    if (killer == local_index) {
        mp_score_table.e[slot].unk_10 = 0x2D;
        mp_score_table.e[slot].min_time = 0xB4;
    } else {
        mp_score_table.e[slot].unk_10 = 0xF;
        mp_score_table.e[slot].min_time = 0x78;
    }
    mp_score_table.e[slot].killer = killer;
    mp_score_table.e[slot].victim = victim;
    mp_score_table.e[slot].verb = verb;
}
/* localdecomp:end func_L39_00670968 */

/* localdecomp:start func_L39_00670AE0 */
typedef struct {
    u16 counter;
    u16 counter2;
} MpKillDeathCount;

typedef struct {
    u8 pad0[0x18];
    MpKillDeathCount unk_18[24];
    MpKillDeathCount unk_78[8][9];
    u16 unk_198[16];
    u8 pad1B8[0x1F0 - 0x1B8];
    s32 unk_1F0;
} G_00670AE0;

typedef struct {
    s8 unk_00;
    s8 unk_01;
    s8 victim;
    s8 unk_03;
    s8 verb;
    u8 pad5[3];
    u32 unk_08;
} MpKillEvent;


extern G_00670AE0 mp_score_table_00670AE0;
extern struct MpHero *mp_player_objects[8] __attribute__((section(".sdata")));
extern s32 mp_source_to_stat_slot(s32);
extern void hero_count_weapon_kill_mp(struct MpHero *, MpKillEvent *);
extern void mp_kill_feed_add(s32, s32, s32);
extern void mp_match_settings_loop_empty(void);

/* Records a kill event: counts the killer's kill and the victim's death, in total and per damage
   source, adds the kill message and, for a local killer, calls `hero_count_weapon_kill_mp`. */
void mp_kill_record(MpKillEvent *event) {
    s32 source_slot = mp_source_to_stat_slot(event->unk_03);
    struct MpHero *killer_hero;
    if (mp_score_table_00670AE0.unk_1F0 != 0) {
        return;
    }
    if (event->unk_00 >= 0) {
        mp_score_table_00670AE0.unk_18[event->unk_00].counter++;
        killer_hero = mp_player_objects[event->unk_00];
        if (killer_hero != 0 && killer_hero->is_local != 0) {
            hero_count_weapon_kill_mp(killer_hero, event);
        }
        if (source_slot >= 0) {
            mp_score_table_00670AE0.unk_78[event->unk_00][source_slot].counter++;
        }
    }
    if (event->victim >= 0) {
        mp_score_table_00670AE0.unk_18[event->victim].counter2++;
        if (source_slot >= 0) {
            mp_score_table_00670AE0.unk_78[event->victim][source_slot].counter2++;
        }
        if (event->unk_08 == 0xFFFFFFFF) {
            mp_score_table_00670AE0.unk_198[event->victim]++;
        }
    }
    mp_kill_feed_add(event->unk_00, event->victim, event->verb);
    mp_match_settings_loop_empty();
}
/* localdecomp:end func_L39_00670AE0 */

/* localdecomp:start func_L39_00670C50 */

typedef struct {
    s32 unk_00;
    s32 unk_04;
    u8 pad8[4];
    u8 unk_0C;
    u8 pad_D[3];
    s32 unk_10;
    u8 pad14[4];
    MpMatchEndBroadcastView unk_18;
    MpKillFeedAddView unk_38;
    u8 pad40[8];
    MpKillFeedAddView unk_48;
    MpKillFeedAddView unk_50;
    u8 pad58[0x198 - 0x58];
    MpMatchStateSendView unk_198;
    u8 pad1A8[0x210 - 0x1A8];
    struct { u8 pad0[8]; u16 h8; u16 hA; u16 hC; } *unk_210;
} G_00670C50;


typedef struct {
    u8 pad0[4];
    s32 connection;
    u8 pad8[0x160];
    u8 unk_168;
    u8 pad169[7];
    s32 unk_170;
    u8 pad174[0x7D4 - 0x174];
    u8 unk_7D4;
} S_00670C50;

extern S_00670C50 mp_network_state;
extern G_00670C50 mp_score_table_00670C50;
extern s32 D_L39_002405BC;
extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern void mp_match_finish(s32);

/* On the host, broadcasts the final match state with the reason the match ended (arg0) and ends
   the match locally. */
void mp_match_end_broadcast(s32 reason) {
    MpMatchEndMessage msg;
    if (mp_network_state.unk_168 != 0) {
        msg.unk_0C = 0x82;
        msg.unk_0D = mp_score_table_00670C50.unk_0C;
        msg.unk_04 = mp_score_table_00670C50.unk_00;
        msg.unk_08 = mp_score_table_00670C50.unk_04;
        msg.reason = reason;
        msg.unk_1C = mp_score_table_00670C50.unk_10;
        msg.unk_10 = mp_score_table_00670C50.unk_210->hC;
        msg.unk_0E = mp_score_table_00670C50.unk_210->h8;
        msg.unk_20 = mp_score_table_00670C50.unk_18;
        msg.unk_40 = mp_score_table_00670C50.unk_198;
        msg.unk_50 = mp_score_table_00670C50.unk_38;
        msg.unk_58 = mp_score_table_00670C50.unk_48;
        msg.unk_60 = mp_score_table_00670C50.unk_50;
        if (mp_network_state.unk_170 == 0) {
            dme_send_app(mp_network_state.unk_7D4 | 0x40, mp_network_state.connection, -1, D_L39_002405BC, 0x68, &msg);
        }
        mp_match_finish(reason);
    }
}
/* localdecomp:end func_L39_00670C50 */

/* localdecomp:start func_L39_00670D90 */
typedef struct Q_00670D90 {
    u8 pad0[0x88];
    s32 unk_88;
    u8 pad8C[0x7C];
    f32 unk_108;
    f32 unk_10C;
} Q_00670D90;


typedef struct MpScoreTable {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    u8 padC[4];
    s32 unk_10;
    u8 pad14[4];
    struct { u16 a; u16 b; } unk_18[8];
    u8 unk_38[8];
    u8 unk_40[8];
    u8 unk_48[8];
    u8 unk_50[8];
    f32 unk_58[8];
    u8 unk_78[0x120];
    s16 unk_198[8];
    u8 pad1A8[0x44];
    s32 reason;
    s32 unk_1F0;
    u8 pad1F4[0xC];
    s32 unk_200;
    s32 unk_204;
    s32 unk_208;
    Q_00670D90 *unk_20C;
    MpTeamScores *unk_210;
} MpScoreTable;


typedef struct N_00670D90 {
    u8 pad0[0x128];
    s32 unk_128;
} N_00670D90;

typedef struct B_00670D90 {
    u8 b[0x120];
} B_00670D90;

typedef struct Z_00670D90 {
    u8 pad0[0x2524];
    s32 unk_2524;
} Z_00670D90;

extern MpScoreTable mp_score_table_00670D90;
extern MpMatchResults mp_results_block;
extern N_00670D90 mp_network_state_00670D90;
__asm__(".extern D_L39_00241640, 16");
extern struct MpMatchSettings *mp_match_settings_ptr;
extern struct MpMatchSettings *mp_staging_match_settings;
extern struct MpHero *mp_player_objects_00670D90[8] __attribute__((section(".sdata")));
extern void mp_rating_penalty_refund(void);
extern void *mp_memset(void *, s32, s32);
extern void mp_strcpy(void *, void *);
extern void rumble_stop_all(s32);
extern void frame_draw_callback_add(void *, s32);
extern s32 mp_match_result_banner_draw(void);

/* Ends the match: fills the results block with names, statistics and team rosters, picks the
   winner by game mode or end reason arg0, and starts drawing the result banner. */
void mp_match_finish(s32 reason) {
    s32 i;

    mp_score_table_00670D90.unk_08 = 2;
    mp_score_table_00670D90.unk_1F0 = 1;
    mp_score_table_00670D90.reason = reason;
    mp_rating_penalty_refund();
    mp_memset(&mp_results_block, 0, 0x82C);
    mp_results_block.unk_80C = mp_match_settings_ptr->mode;
    mp_results_block.unk_808 = mp_match_settings_ptr->unk_184;
    mp_results_block.unk_828 = mp_match_settings_ptr->options.team_play;
    mp_results_block.unk_818 = reason;
    if (mp_score_table_00670D90.unk_20C->unk_88 == 0) {
        mp_results_block.unk_1A0 = mp_score_table_00670D90.unk_20C->unk_108;
        mp_results_block.unk_1A4 = mp_score_table_00670D90.unk_20C->unk_10C;
    } else {
        mp_results_block.unk_1A4 = mp_score_table_00670D90.unk_20C->unk_108;
        mp_results_block.unk_1A0 = mp_score_table_00670D90.unk_20C->unk_10C;
    }
    if (mp_score_table_00670D90.unk_210 != 0) {
        mp_results_block.unk_1AC = mp_staging_match_settings->options.capture_limit;
    }
    *(B_00670D90 *)mp_results_block.unk_1C8 = *(B_00670D90 *)mp_score_table_00670D90.unk_78;
    mp_results_block.unk_81C = mp_score_table_00670D90.unk_200;
    mp_results_block.unk_820 = mp_score_table_00670D90.unk_204;
    mp_results_block.unk_824 = mp_score_table_00670D90.unk_208;
    for (i = 0; i < 8; i++) {
        if (mp_match_settings_ptr != 0 && mp_match_settings_ptr->names[i][0] != 0) {
            mp_strcpy(mp_results_block.names[i], mp_match_settings_ptr->names[i]);
        } else {
            mp_results_block.names[i][0] = 0;
        }
        mp_results_block.unk_100[i] = 0;
        if (mp_player_objects_00670D90[i] != 0) {
            s32 n;
            if (mp_player_objects_00670D90[i]->is_local != 0) {
                mp_results_block.unk_100[i] = 1;
                rumble_stop_all((s32)mp_player_objects_00670D90[i]->pad);
            }
            mp_results_block.unk_120[i] = mp_player_objects_00670D90[i]->team;
            n = mp_results_block.teams[mp_player_objects_00670D90[i]->team].count;
            mp_results_block.teams[mp_player_objects_00670D90[i]->team].ratings[n] = mp_match_settings_ptr->ratings[i];
            mp_results_block.teams[mp_player_objects_00670D90[i]->team].deviations[n] = mp_match_settings_ptr->deviations[i];
            mp_results_block.teams[mp_player_objects_00670D90[i]->team].ids[n] = i;
            mp_results_block.teams[mp_player_objects_00670D90[i]->team].count++;
        }
        mp_results_block.unk_140[i][0] = mp_score_table_00670D90.unk_18[i].a;
        mp_results_block.unk_140[i][1] = mp_score_table_00670D90.unk_18[i].b;
        mp_results_block.unk_160[i] = mp_score_table_00670D90.unk_38[i];
        mp_results_block.unk_168[i] = mp_score_table_00670D90.unk_40[i];
        mp_results_block.unk_180[i] = mp_score_table_00670D90.unk_58[i];
        mp_results_block.unk_170[i] = mp_score_table_00670D90.unk_48[i];
        mp_results_block.unk_178[i] = mp_score_table_00670D90.unk_50[i];
        mp_results_block.unk_1B8[i] = mp_score_table_00670D90.unk_198[i];
    }
    mp_results_block.unk_814 = mp_network_state_00670D90.unk_128 - mp_score_table_00670D90.unk_04;
    if (mp_score_table_00670D90.unk_00 != -1) {
        mp_results_block.unk_814 = (mp_results_block.unk_814 < mp_score_table_00670D90.unk_00) ? mp_results_block.unk_814 : mp_score_table_00670D90.unk_00;
    }
    switch (reason) {
    case 1:
    case 5:
        if (mp_results_block.unk_80C == 2) {
            if (mp_match_settings_ptr->options.team_play != 0) {
                s32 t;
                s32 bestIdx = -1;
                s32 best1 = -1;
                s32 best2 = -1;
                s32 tie = 0;
                for (t = 0; t < 8; t++) {
                    s32 j;
                    s32 sum1 = 0;
                    s32 sum2 = 0;
                    for (j = 0; j < 8; j++) {
                        if (mp_match_settings_ptr->clients[j] != -1 && mp_match_settings_ptr->teams[j] == t) {
                            sum1 += mp_results_block.unk_140[j][0] - mp_results_block.unk_1B8[j];
                            sum2 += mp_results_block.unk_140[j][1];
                        }
                    }
                    if (best1 < sum1 || (sum1 == best1 && sum2 < best2)) {
                        best1 = sum1;
                        best2 = sum2;
                        bestIdx = t;
                        tie = 0;
                    } else if (sum1 == best1 && sum2 == best2) {
                        tie = 1;
                    }
                }
                if (tie == 0) {
                    mp_results_block.unk_1A8 = bestIdx;
                } else {
                    mp_results_block.unk_1A8 = -1;
                }
            } else {
                s32 j;
                s32 bestIdx = -1;
                s32 best1 = -1;
                s32 tie = 0;
                for (j = 0; j < 8; j++) {
                    if (mp_match_settings_ptr->clients[j] != -1) {
                        s32 d = mp_results_block.unk_140[j][0] - mp_results_block.unk_1B8[j];
                        if (best1 < d) {
                            best1 = d;
                            bestIdx = j;
                        } else if (d == best1) {
                            if (mp_results_block.unk_140[j][1] < mp_results_block.unk_140[bestIdx][1]) {
                                best1 = d;
                                bestIdx = j;
                                tie = 0;
                            } else if (mp_results_block.unk_140[j][1] == mp_results_block.unk_140[bestIdx][1]) {
                                tie = 1;
                            }
                        }
                    }
                }
                if (tie == 0) {
                    mp_results_block.unk_1A8 = mp_results_block.unk_120[bestIdx];
                } else {
                    mp_results_block.unk_1A8 = -1;
                }
            }
        } else if (mp_results_block.unk_80C == 1) {
            if (mp_score_table_00670D90.unk_210->unk_08 > mp_score_table_00670D90.unk_210->unk_0C) {
                mp_results_block.unk_1A8 = 0;
            } else if (mp_score_table_00670D90.unk_210->unk_0C > mp_score_table_00670D90.unk_210->unk_08) {
                mp_results_block.unk_1A8 = 1;
            } else {
                mp_results_block.unk_1A8 = -1;
            }
        } else if (mp_results_block.unk_80C == 0) {
            mp_results_block.unk_1A8 = -1;
        }
        break;
    case 2:
    case 3:
    case 4:
        do {
            mp_results_block.unk_1A8 = mp_score_table_00670D90.unk_10;
        } while (0);
        break;
    }
    frame_draw_callback_add(mp_match_result_banner_draw, ((Z_00670D90 *)hero_local_get(0))->unk_2524);
}
/* localdecomp:end func_L39_00670D90 */
