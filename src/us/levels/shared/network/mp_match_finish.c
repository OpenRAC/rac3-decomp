#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/globals_ui.h"
#include "structs/network_types.h"
#include "structs/mp_match.h"

/*
 * NTSC-U version of `mp_match_finish` in src/levels/shared/network/mp_kill_feed_add.c: the clock
 * global is at 0x1A5E50.
 */
/* localdecomp:start func_L39_0066E440 */
typedef struct Q_0066E440 {
    u8 pad0[0x88];
    s32 unk_88;
    u8 pad8C[0x7C];
    f32 unk_108;
    f32 unk_10C;
} Q_0066E440;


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
    Q_0066E440 *unk_20C;
    MpTeamScores *unk_210;
} MpScoreTable;


typedef struct N_0066E440 {
    u8 pad0[0x128];
    s32 unk_128;
} N_0066E440;

typedef struct B_0066E440 {
    u8 b[0x120];
} B_0066E440;

typedef struct Z_0066E440 {
    u8 pad0[0x2524];
    s32 unk_2524;
} Z_0066E440;

extern MpScoreTable D_L39_00352A40;
extern MpMatchResults mp_results_block_us;
extern N_0066E440 mp_network_state_us;
__asm__(".extern D_L39_002417C0, 16");
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern struct MpMatchSettings *D_001D5F30_sda;
extern struct MpHero *mp_player_objects_us[8] __attribute__((section(".sdata")));
extern void mp_rating_penalty_refund_us(void);
extern void *mp_memset_us(void *, s32, s32);
extern void mp_strcpy_us(void *, void *);
extern void rumble_stop_all(s32);
extern void frame_draw_callback_add(void *, s32);
extern void mp_match_result_banner_draw(void);
extern u8 *hero_local_get_us(s32);

/* Ends the match: fills the results block with names, statistics and team rosters, picks the
   winner by game mode or end reason arg0, and starts drawing the result banner. */
void mp_match_finish_us(s32 reason) {
    s32 i;

    D_L39_00352A40.unk_08 = 2;
    D_L39_00352A40.unk_1F0 = 1;
    D_L39_00352A40.reason = reason;
    mp_rating_penalty_refund_us();
    mp_memset_us(&mp_results_block_us, 0, 0x82C);
    mp_results_block_us.unk_80C = mp_match_settings_ptr_us->mode;
    mp_results_block_us.unk_808 = mp_match_settings_ptr_us->unk_184;
    mp_results_block_us.unk_828 = mp_match_settings_ptr_us->options.team_play;
    mp_results_block_us.unk_818 = reason;
    if (D_L39_00352A40.unk_20C->unk_88 == 0) {
        mp_results_block_us.unk_1A0 = D_L39_00352A40.unk_20C->unk_108;
        mp_results_block_us.unk_1A4 = D_L39_00352A40.unk_20C->unk_10C;
    } else {
        mp_results_block_us.unk_1A4 = D_L39_00352A40.unk_20C->unk_108;
        mp_results_block_us.unk_1A0 = D_L39_00352A40.unk_20C->unk_10C;
    }
    if (D_L39_00352A40.unk_210 != 0) {
        mp_results_block_us.unk_1AC = D_001D5F30_sda->options.capture_limit;
    }
    *(B_0066E440 *)mp_results_block_us.unk_1C8 = *(B_0066E440 *)D_L39_00352A40.unk_78;
    mp_results_block_us.unk_81C = D_L39_00352A40.unk_200;
    mp_results_block_us.unk_820 = D_L39_00352A40.unk_204;
    mp_results_block_us.unk_824 = D_L39_00352A40.unk_208;
    for (i = 0; i < 8; i++) {
        if (mp_match_settings_ptr_us != 0 && mp_match_settings_ptr_us->names[i][0] != 0) {
            mp_strcpy_us(mp_results_block_us.names[i], mp_match_settings_ptr_us->names[i]);
        } else {
            mp_results_block_us.names[i][0] = 0;
        }
        mp_results_block_us.unk_100[i] = 0;
        if (mp_player_objects_us[i] != 0) {
            s32 n;
            if (mp_player_objects_us[i]->is_local != 0) {
                mp_results_block_us.unk_100[i] = 1;
                rumble_stop_all((s32)mp_player_objects_us[i]->pad);
            }
            mp_results_block_us.unk_120[i] = mp_player_objects_us[i]->team;
            n = mp_results_block_us.teams[mp_player_objects_us[i]->team].count;
            mp_results_block_us.teams[mp_player_objects_us[i]->team].ratings[n] = mp_match_settings_ptr_us->ratings[i];
            mp_results_block_us.teams[mp_player_objects_us[i]->team].deviations[n] = mp_match_settings_ptr_us->deviations[i];
            mp_results_block_us.teams[mp_player_objects_us[i]->team].ids[n] = i;
            mp_results_block_us.teams[mp_player_objects_us[i]->team].count++;
        }
        mp_results_block_us.unk_140[i][0] = D_L39_00352A40.unk_18[i].a;
        mp_results_block_us.unk_140[i][1] = D_L39_00352A40.unk_18[i].b;
        mp_results_block_us.unk_160[i] = D_L39_00352A40.unk_38[i];
        mp_results_block_us.unk_168[i] = D_L39_00352A40.unk_40[i];
        mp_results_block_us.unk_180[i] = D_L39_00352A40.unk_58[i];
        mp_results_block_us.unk_170[i] = D_L39_00352A40.unk_48[i];
        mp_results_block_us.unk_178[i] = D_L39_00352A40.unk_50[i];
        mp_results_block_us.unk_1B8[i] = D_L39_00352A40.unk_198[i];
    }
    mp_results_block_us.unk_814 = mp_network_state_us.unk_128 - D_L39_00352A40.unk_04;
    if (D_L39_00352A40.unk_00 != -1) {
        mp_results_block_us.unk_814 = (mp_results_block_us.unk_814 < D_L39_00352A40.unk_00) ? mp_results_block_us.unk_814 : D_L39_00352A40.unk_00;
    }
    switch (reason) {
    case 1:
    case 5:
        if (mp_results_block_us.unk_80C == 2) {
            if (mp_match_settings_ptr_us->options.team_play != 0) {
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
                        if (mp_match_settings_ptr_us->clients[j] != -1 && mp_match_settings_ptr_us->teams[j] == t) {
                            sum1 += mp_results_block_us.unk_140[j][0] - mp_results_block_us.unk_1B8[j];
                            sum2 += mp_results_block_us.unk_140[j][1];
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
                    mp_results_block_us.unk_1A8 = bestIdx;
                } else {
                    mp_results_block_us.unk_1A8 = -1;
                }
            } else {
                s32 j;
                s32 bestIdx = -1;
                s32 best1 = -1;
                s32 tie = 0;
                for (j = 0; j < 8; j++) {
                    if (mp_match_settings_ptr_us->clients[j] != -1) {
                        s32 d = mp_results_block_us.unk_140[j][0] - mp_results_block_us.unk_1B8[j];
                        if (best1 < d) {
                            best1 = d;
                            bestIdx = j;
                        } else if (d == best1) {
                            if (mp_results_block_us.unk_140[j][1] < mp_results_block_us.unk_140[bestIdx][1]) {
                                best1 = d;
                                bestIdx = j;
                                tie = 0;
                            } else if (mp_results_block_us.unk_140[j][1] == mp_results_block_us.unk_140[bestIdx][1]) {
                                tie = 1;
                            }
                        }
                    }
                }
                if (tie == 0) {
                    mp_results_block_us.unk_1A8 = mp_results_block_us.unk_120[bestIdx];
                } else {
                    mp_results_block_us.unk_1A8 = -1;
                }
            }
        } else if (mp_results_block_us.unk_80C == 1) {
            if (D_L39_00352A40.unk_210->unk_08 > D_L39_00352A40.unk_210->unk_0C) {
                mp_results_block_us.unk_1A8 = 0;
            } else if (D_L39_00352A40.unk_210->unk_0C > D_L39_00352A40.unk_210->unk_08) {
                mp_results_block_us.unk_1A8 = 1;
            } else {
                mp_results_block_us.unk_1A8 = -1;
            }
        } else if (mp_results_block_us.unk_80C == 0) {
            mp_results_block_us.unk_1A8 = -1;
        }
        break;
    case 2:
    case 3:
    case 4:
        do {
            mp_results_block_us.unk_1A8 = D_L39_00352A40.unk_10;
        } while (0);
        break;
    }
    frame_draw_callback_add(mp_match_result_banner_draw, ((Z_0066E440 *)hero_local_get_us(0))->unk_2524);
}
/* localdecomp:end func_L39_0066E440 */
