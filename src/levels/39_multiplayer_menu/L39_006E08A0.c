#include "common.h"

/* declared by functions of L39_006DC228.c, which this file was cut from */
extern u8 D_001A5CD0[];
extern void *D_001E2050_sda;
extern s32 func_L39_006D6E50(s32, s32, s32, s32 *);
extern void func_L39_006D6E30(s32, s32, s32 *);
typedef struct {
    s32 ids[8];
    f32 a[8];
    f32 b[8];
    char pad[0x8C - 0x60];
    s32 count;
    char pad2[0xA4 - 0x90];
} S_006E0150_Ent;
typedef struct {
    char pad[0x100];
    s32 active[8];
    char pad2[0x2E8 - 0x120];
    S_006E0150_Ent ent[8];
} S_006E0150;
extern S_006E0150 D_001FD7E8;

/* localdecomp:start func_L39_006E08A0 */
typedef struct {
    s16 kills;
    s16 _pad;
} UpdateByKillsRecord;
typedef struct {
    char _p0[0x8C];
    s32 count;
    char _p90[0xA4 - 0x90];
} UpdateByKillsRecord4;
typedef struct {
    char _p0[0x120];
    s32 teams[8];
    UpdateByKillsRecord combat[8];
    char _p160[0x1A8 - 0x160];
    s32 winner;
    char _p1AC[0x2E8 - 0x1AC];
    UpdateByKillsRecord4 teamResults[8];
} UpdateByKillsRecord5;
typedef struct {
    char _p0[0x88];
    f32 ratings[4];
    f32 deviations[4];
} UpdateByKillsRecord6;

f32 func_L39_006E05C0(s32);
f32 func_L39_006E0688(s32, s32);
void func_L39_006E0730(s32 *, s32 *);
void func_L39_006E07E8(s32 *, s32 *);
extern f32 (*D_L39_0024A0D4)(f32, f32, f32, f32, f32);
extern f32 D_001A6950[];
extern UpdateByKillsRecord5 D_001FD7E8_006E08A0;

/* mp_skill_update_by_kills: (ratingOut, deviationOut, playerCount, teamCount, slot, teamIndex,
 * mode) Estimate the result from the player's kills relative to the field. Apply the rating
 * delta and reduce deviation within the configured limits. */
void func_L39_006E08A0(f32 *ratingOut, f32 *deviationOut, s32 playerCount, s32 teamCount, s32 slot, s32 teamIndex, s32 mode) {
    s32 ranges[4];
    f32 rating;
    f32 deviation;
    f32 opponentRating;
    f32 opponentDeviation;
    f32 killShare;
    f32 shareThreshold;
    f32 killRange;
    f32 outcome;

    rating = ((UpdateByKillsRecord6 *)D_001A5CD0)->ratings[mode];
    deviation = ((UpdateByKillsRecord6 *)D_001A5CD0)->deviations[mode];
    opponentRating = func_L39_006E05C0(slot);
    opponentDeviation = func_L39_006E0688(slot, playerCount);
    func_L39_006E0730(&ranges[0], &ranges[1]);
    func_L39_006E07E8(&ranges[2], &ranges[3]);
    killShare = (f32)D_001FD7E8_006E08A0.combat[slot].kills / (f32)ranges[1];
    shareThreshold = 1.0f / (f32)(D_001FD7E8_006E08A0.teamResults[teamIndex].count + 1);
    outcome = 0.5f;
    killRange = (f32)(ranges[3] - ranges[2]);
    if (D_001FD7E8_006E08A0.teams[slot] == D_001FD7E8_006E08A0.winner && shareThreshold < killShare) {
        outcome = 1.0f;
    } else if (0.0f < killRange) {
        outcome = ((f32)D_001FD7E8_006E08A0.combat[slot].kills - (f32)ranges[2]) / killRange;
        /* Reserve the full point for a winning player above the contribution threshold. */
        if (0.9f < outcome) {
            outcome = 0.9f;
        }
        if (outcome < 0.0f) {
            outcome = 0.0f;
        }
    }
    *ratingOut = rating + D_L39_0024A0D4(rating, opponentRating, deviation, opponentDeviation, outcome);
    if (D_001A6950[0xE4 / 4] < deviation) {
        *deviationOut = deviation - D_001A6950[0xE8 / 4];
        if (D_001A6950[0xDC / 4] < *deviationOut) {
            *deviationOut = D_001A6950[0xDC / 4];
        }
        if (*deviationOut < D_001A6950[0xE4 / 4]) {
            *deviationOut = D_001A6950[0xE4 / 4];
        }
    }
}
/* localdecomp:end func_L39_006E08A0 */
