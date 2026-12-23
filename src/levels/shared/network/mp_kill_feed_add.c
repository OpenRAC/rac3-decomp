#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/mp_kill_feed_add.h"

/* localdecomp:start func_L39_00670968 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} MpKillMessage;

typedef struct {
    u8 pad0[0x1A8];
    s32 f1A8;
    MpKillMessage e[3];
} G_00670968;

typedef struct {
    u8 pad0[0x2544];
    s32 f2544;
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

    mp_score_table.f1A8++;
    min_time = mp_score_table.e[0].fC;
    if (*mp_local_player_count < 3) {
        if (mp_score_table.f1A8 >= 4) {
            mp_score_table.f1A8 = 3;
        }
    } else {
        if (mp_score_table.f1A8 >= 3) {
            mp_score_table.f1A8 = 2;
        }
    }
    if (min_time > 0) {
        for (i = 0; i < (*mp_local_player_count < 3 ? 3 : 2); i++) {
            if (mp_score_table.e[i].fC < min_time) {
                min_time = mp_score_table.e[i].fC;
                slot = i;
            }
        }
    }
    local_index = -1;
    ratchet = hero_local_get(0);
    if (ratchet != 0) {
        local_index = ratchet->f2544;
    }
    if (killer == local_index) {
        mp_score_table.e[slot].f10 = 0x2D;
        mp_score_table.e[slot].fC = 0xB4;
    } else {
        mp_score_table.e[slot].f10 = 0xF;
        mp_score_table.e[slot].fC = 0x78;
    }
    mp_score_table.e[slot].f0 = killer;
    mp_score_table.e[slot].f4 = victim;
    mp_score_table.e[slot].f8 = verb;
}
/* localdecomp:end func_L39_00670968 */

/* localdecomp:start func_L39_00670AE0 */
typedef struct {
    u16 h0;
    u16 h2;
} MpKillDeathCount;

typedef struct {
    u8 pad0[0x18];
    MpKillDeathCount f18[24];
    MpKillDeathCount f78[8][9];
    u16 f198[16];
    u8 pad1B8[0x1F0 - 0x1B8];
    s32 f1F0;
} G_00670AE0;

typedef struct {
    s8 b0;
    s8 b1;
    s8 b2;
    s8 b3;
    s8 b4;
    u8 pad5[3];
    u32 w8;
} MpKillEvent;

typedef struct {
    u8 pad0[0x1A14];
    u8 b1A14;
} Q_00670AE0;

extern G_00670AE0 mp_score_table_00670AE0;
extern Q_00670AE0 *mp_player_objects[8] __attribute__((section(".sdata")));
extern s32 mp_source_to_stat_slot(s32);
extern void hero_count_weapon_kill_mp(Q_00670AE0 *, MpKillEvent *);
extern void mp_kill_feed_add(s32, s32, s32);
extern void func_L39_00670930(void);

/* Records a kill event: counts the killer's kill and the victim's death, in total and per damage
   source, adds the kill message and, for a local killer, calls `hero_count_weapon_kill_mp`. */
void mp_kill_record(MpKillEvent *event) {
    s32 source_slot = mp_source_to_stat_slot(event->b3);
    Q_00670AE0 *killer_hero;
    if (mp_score_table_00670AE0.f1F0 != 0) {
        return;
    }
    if (event->b0 >= 0) {
        mp_score_table_00670AE0.f18[event->b0].h0++;
        killer_hero = mp_player_objects[event->b0];
        if (killer_hero != 0 && killer_hero->b1A14 != 0) {
            hero_count_weapon_kill_mp(killer_hero, event);
        }
        if (source_slot >= 0) {
            mp_score_table_00670AE0.f78[event->b0][source_slot].h0++;
        }
    }
    if (event->b2 >= 0) {
        mp_score_table_00670AE0.f18[event->b2].h2++;
        if (source_slot >= 0) {
            mp_score_table_00670AE0.f78[event->b2][source_slot].h2++;
        }
        if (event->w8 == 0xFFFFFFFF) {
            mp_score_table_00670AE0.f198[event->b2]++;
        }
    }
    mp_kill_feed_add(event->b0, event->b2, event->b4);
    func_L39_00670930();
}
/* localdecomp:end func_L39_00670AE0 */

/* localdecomp:start func_L39_00670C50 */
typedef struct { u8 b[8]; } T8_00670C50;
typedef struct { u8 b[16]; } T16_00670C50;
typedef struct { u8 b[32]; } T32_00670C50;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[4];
    u8 bC;
    u8 pad_D[3];
    s32 f10;
    u8 pad14[4];
    T32_00670C50 f18;
    T8_00670C50 f38;
    u8 pad40[8];
    T8_00670C50 f48;
    T8_00670C50 f50;
    u8 pad58[0x198 - 0x58];
    T16_00670C50 f198;
    u8 pad1A8[0x210 - 0x1A8];
    struct { u8 pad0[8]; u16 h8; u16 hA; u16 hC; } *f210;
} G_00670C50;

typedef struct {
    u8 b0;
    u8 pad1[3];
    s32 f4;
    s32 f8;
    u8 bC;
    u8 bD;
    u16 hE;
    u16 h10;
    u8 pad12[10];
    s32 f1C;
    T32_00670C50 f20;
    T16_00670C50 f40;
    T8_00670C50 f50;
    T8_00670C50 f58;
    T8_00670C50 f60;
} MpMatchEndMessage;

typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x160];
    u8 b168;
    u8 pad169[7];
    s32 w170;
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;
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
    if (mp_network_state.b168 != 0) {
        msg.bC = 0x82;
        msg.bD = mp_score_table_00670C50.bC;
        msg.f4 = mp_score_table_00670C50.f0;
        msg.f8 = mp_score_table_00670C50.f4;
        msg.b0 = reason;
        msg.f1C = mp_score_table_00670C50.f10;
        msg.h10 = mp_score_table_00670C50.f210->hC;
        msg.hE = mp_score_table_00670C50.f210->h8;
        msg.f20 = mp_score_table_00670C50.f18;
        msg.f40 = mp_score_table_00670C50.f198;
        msg.f50 = mp_score_table_00670C50.f38;
        msg.f58 = mp_score_table_00670C50.f48;
        msg.f60 = mp_score_table_00670C50.f50;
        if (mp_network_state.w170 == 0) {
            dme_send_app(mp_network_state.b7D4 | 0x40, mp_network_state.w4, -1, D_L39_002405BC, 0x68, &msg);
        }
        mp_match_finish(reason);
    }
}
/* localdecomp:end func_L39_00670C50 */

/* localdecomp:start func_L39_00670D90 */
typedef struct Q_00670D90 {
    u8 pad0[0x88];
    s32 f88;
    u8 pad8C[0x7C];
    f32 f108;
    f32 f10C;
} Q_00670D90;

typedef struct MpTeamScores {
    u8 pad0[8];
    s32 f8;
    s32 fC;
} MpTeamScores;

typedef struct MpScoreTable {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[4];
    s32 f10;
    u8 pad14[4];
    struct { u16 a; u16 b; } f18[8];
    u8 f38[8];
    u8 f40[8];
    u8 f48[8];
    u8 f50[8];
    f32 f58[8];
    u8 f78[0x120];
    s16 f198[8];
    u8 pad1A8[0x44];
    s32 f1EC;
    s32 f1F0;
    u8 pad1F4[0xC];
    s32 f200;
    s32 f204;
    s32 f208;
    Q_00670D90 *f20C;
    MpTeamScores *f210;
} MpScoreTable;

typedef struct MpTeamRoster {
    s32 idx[8];
    f32 a[8];
    f32 b[8];
    u8 pad[0x8C - 0x60];
    s32 cnt;
    u8 pad90[0x14];
} MpTeamRoster;

typedef struct C_00670D90 {
    s32 cnt;
    u8 pad4[0xA0];
} C_00670D90;

typedef struct MpMatchResults {
    u8 names[8][0x20];
    s32 f100[8];
    s32 f120[8];
    s16 f140[8][2];
    u8 f160[8];
    u8 f168[8];
    u8 f170[8];
    u8 f178[8];
    f32 f180[8];
    f32 f1A0;
    f32 f1A4;
    s32 f1A8;
    s32 f1AC;
    u8 pad1B0[8];
    s16 f1B8[8];
    u8 f1C8[0x120];
    MpTeamRoster teams[8];
    s32 f808;
    s32 f80C;
    s32 f810;
    s32 f814;
    s32 f818;
    s32 f81C;
    s32 f820;
    s32 f824;
    s32 f828;
} MpMatchResults;

typedef struct MpMatchSetup {
    u8 names[8][0x10];
    u8 pad80[0x50];
    s16 fD0[8];
    s16 fE0[8];
    u8 padF0[0x20];
    f32 f110[8];
    f32 f130[8];
    u8 pad150[0x30];
    s32 f180;
    s32 f184;
    u8 pad188[0x10];
    s8 f198;
    u8 pad199[4];
    s8 f19D;
} MpMatchSetup;

typedef struct P_00670D90 {
    u8 pad0[0x1A14];
    u8 f1A14;
    u8 pad1A15[0xB1F];
    s32 f2534;
    u8 pad2538[0x10];
    s32 f2548;
    u8 pad254C[0x4];
    s32 f2550;
} P_00670D90;

typedef struct N_00670D90 {
    u8 pad0[0x128];
    s32 f128;
} N_00670D90;

typedef struct B_00670D90 {
    u8 b[0x120];
} B_00670D90;

typedef struct Z_00670D90 {
    u8 pad0[0x2524];
    s32 f2524;
} Z_00670D90;

extern MpScoreTable mp_score_table_00670D90;
extern MpMatchResults mp_results_block;
extern N_00670D90 mp_network_state_00670D90;
__asm__(".extern D_L39_00241640, 16");
extern MpMatchSetup *mp_match_settings_ptr;
extern MpMatchSetup *mp_staging_match_roster;
extern P_00670D90 *mp_player_objects_00670D90[8] __attribute__((section(".sdata")));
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

    mp_score_table_00670D90.f8 = 2;
    mp_score_table_00670D90.f1F0 = 1;
    mp_score_table_00670D90.f1EC = reason;
    mp_rating_penalty_refund();
    mp_memset(&mp_results_block, 0, 0x82C);
    mp_results_block.f80C = mp_match_settings_ptr->f180;
    mp_results_block.f808 = mp_match_settings_ptr->f184;
    mp_results_block.f828 = mp_match_settings_ptr->f19D;
    mp_results_block.f818 = reason;
    if (mp_score_table_00670D90.f20C->f88 == 0) {
        mp_results_block.f1A0 = mp_score_table_00670D90.f20C->f108;
        mp_results_block.f1A4 = mp_score_table_00670D90.f20C->f10C;
    } else {
        mp_results_block.f1A4 = mp_score_table_00670D90.f20C->f108;
        mp_results_block.f1A0 = mp_score_table_00670D90.f20C->f10C;
    }
    if (mp_score_table_00670D90.f210 != 0) {
        mp_results_block.f1AC = mp_staging_match_roster->f198;
    }
    *(B_00670D90 *)mp_results_block.f1C8 = *(B_00670D90 *)mp_score_table_00670D90.f78;
    mp_results_block.f81C = mp_score_table_00670D90.f200;
    mp_results_block.f820 = mp_score_table_00670D90.f204;
    mp_results_block.f824 = mp_score_table_00670D90.f208;
    for (i = 0; i < 8; i++) {
        if (mp_match_settings_ptr != 0 && mp_match_settings_ptr->names[i][0] != 0) {
            mp_strcpy(mp_results_block.names[i], mp_match_settings_ptr->names[i]);
        } else {
            mp_results_block.names[i][0] = 0;
        }
        mp_results_block.f100[i] = 0;
        if (mp_player_objects_00670D90[i] != 0) {
            s32 n;
            if (mp_player_objects_00670D90[i]->f1A14 != 0) {
                mp_results_block.f100[i] = 1;
                rumble_stop_all(mp_player_objects_00670D90[i]->f2534);
            }
            mp_results_block.f120[i] = mp_player_objects_00670D90[i]->f2548;
            n = mp_results_block.teams[mp_player_objects_00670D90[i]->f2548].cnt;
            mp_results_block.teams[mp_player_objects_00670D90[i]->f2548].a[n] = mp_match_settings_ptr->f110[i];
            mp_results_block.teams[mp_player_objects_00670D90[i]->f2548].b[n] = mp_match_settings_ptr->f130[i];
            mp_results_block.teams[mp_player_objects_00670D90[i]->f2548].idx[n] = i;
            mp_results_block.teams[mp_player_objects_00670D90[i]->f2548].cnt++;
        }
        mp_results_block.f140[i][0] = mp_score_table_00670D90.f18[i].a;
        mp_results_block.f140[i][1] = mp_score_table_00670D90.f18[i].b;
        mp_results_block.f160[i] = mp_score_table_00670D90.f38[i];
        mp_results_block.f168[i] = mp_score_table_00670D90.f40[i];
        mp_results_block.f180[i] = mp_score_table_00670D90.f58[i];
        mp_results_block.f170[i] = mp_score_table_00670D90.f48[i];
        mp_results_block.f178[i] = mp_score_table_00670D90.f50[i];
        mp_results_block.f1B8[i] = mp_score_table_00670D90.f198[i];
    }
    mp_results_block.f814 = mp_network_state_00670D90.f128 - mp_score_table_00670D90.f4;
    if (mp_score_table_00670D90.f0 != -1) {
        mp_results_block.f814 = (mp_results_block.f814 < mp_score_table_00670D90.f0) ? mp_results_block.f814 : mp_score_table_00670D90.f0;
    }
    switch (reason) {
    case 1:
    case 5:
        if (mp_results_block.f80C == 2) {
            if (mp_match_settings_ptr->f19D != 0) {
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
                        if (mp_match_settings_ptr->fE0[j] != -1 && mp_match_settings_ptr->fD0[j] == t) {
                            sum1 += mp_results_block.f140[j][0] - mp_results_block.f1B8[j];
                            sum2 += mp_results_block.f140[j][1];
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
                    mp_results_block.f1A8 = bestIdx;
                } else {
                    mp_results_block.f1A8 = -1;
                }
            } else {
                s32 j;
                s32 bestIdx = -1;
                s32 best1 = -1;
                s32 tie = 0;
                for (j = 0; j < 8; j++) {
                    if (mp_match_settings_ptr->fE0[j] != -1) {
                        s32 d = mp_results_block.f140[j][0] - mp_results_block.f1B8[j];
                        if (best1 < d) {
                            best1 = d;
                            bestIdx = j;
                        } else if (d == best1) {
                            if (mp_results_block.f140[j][1] < mp_results_block.f140[bestIdx][1]) {
                                best1 = d;
                                bestIdx = j;
                                tie = 0;
                            } else if (mp_results_block.f140[j][1] == mp_results_block.f140[bestIdx][1]) {
                                tie = 1;
                            }
                        }
                    }
                }
                if (tie == 0) {
                    mp_results_block.f1A8 = mp_results_block.f120[bestIdx];
                } else {
                    mp_results_block.f1A8 = -1;
                }
            }
        } else if (mp_results_block.f80C == 1) {
            if (mp_score_table_00670D90.f210->f8 > mp_score_table_00670D90.f210->fC) {
                mp_results_block.f1A8 = 0;
            } else if (mp_score_table_00670D90.f210->fC > mp_score_table_00670D90.f210->f8) {
                mp_results_block.f1A8 = 1;
            } else {
                mp_results_block.f1A8 = -1;
            }
        } else if (mp_results_block.f80C == 0) {
            mp_results_block.f1A8 = -1;
        }
        break;
    case 2:
    case 3:
    case 4:
        do {
            mp_results_block.f1A8 = mp_score_table_00670D90.f10;
        } while (0);
        break;
    }
    frame_draw_callback_add(mp_match_result_banner_draw, ((Z_00670D90 *)hero_local_get(0))->f2524);
}
/* localdecomp:end func_L39_00670D90 */
