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

/* localdecomp:start func_L39_006E0B18 */
extern void func_L39_006E0298();
 
/* mp_skill_team_callback: Forward the rating callback to the two-team calculation. The matched
 * wrapper leaves its arguments implicit. */
void func_L39_006E0B18(void) {
    func_L39_006E0298();
}
/* localdecomp:end func_L39_006E0B18 */

/* localdecomp:start func_L39_006E0B38 */
typedef struct {
    char _p0[0xC];
    s32 localPlayers;
    char _p10[0x88 - 0x10];
    f32 ratings[3];
    f32 meanRating;
    f32 deviations[3];
    f32 meanDeviation;
    char _pA8[0x170 - 0xA8];
    s32 offline;
} FinishMatchRecord;
typedef struct {
    char _p0[0x30];
    s32 *account;
    char _p34[0x44 - 0x34];
    s32 stats;
} FinishMatchLobby;

s32 func_00197550(s32);
void func_00196700(f32 *, s32);
f32 func_L39_006E0FF8(s32, f32 *);
void func_L39_006DF760(s32 *, s32, f32);
void func_L39_006E1108(void);
void func_L39_006DEDF8(void);
extern s32 D_001FDFF4 __attribute__((section(".data")));
extern f32 D_001A6A58 __attribute__((section(".data")));
typedef void (*F_006E0B38)(f32 *, f32 *, s32, s32, s32, s32, s32);
extern F_006E0B38 D_001DE9C8_sda[2];

/* mp_skill_finish_match: Skip offline or ineligible matches. Update this mode and the
 * three-mode averages, publish player stats and optionally send the match summary. */
void func_L39_006E0B38(void) {
    s32 stats[100];
    s32 playerCount;
    s32 teamCount;
    s32 localSlot;
    s32 memberIndex;
    f32 rating;
    f32 deviation;
    FinishMatchRecord *network;
    FinishMatchLobby *lobby;
    s32 localPlayers;
    s32 mode;
    s32 ladder;

    network = (FinishMatchRecord *)D_001A5CD0;
    localPlayers = network->localPlayers;
    playerCount = 0;
    teamCount = 0;
    localSlot = -1;
    memberIndex = -1;

    mode = func_00197550(D_001FDFF4);
    if (network->offline != 0) {
        return;
    }
    func_L39_006E0150(&playerCount, &teamCount, &localSlot, &memberIndex);
    if (func_L39_006E0220(playerCount, teamCount, localPlayers) == 0) {
        return;
    }
    lobby = D_001E2050_sda;
    ladder = lobby->stats;
    if (func_L39_006D6E50(ladder, *lobby->account, 0, stats) == 0) {
        return;
    }
    /* The per-mode calculation uses team averages and score spread. */
    func_L39_006DEDF8();
    D_001DE9C8_sda[mode](&rating, &deviation, playerCount, teamCount, localSlot, memberIndex, mode);
    network->ratings[mode] = rating;
    network->deviations[mode] = deviation;
    /* Index three stores the mean of the three mode ratings. */
    network->meanRating = func_L39_006E0FF8(3, network->ratings);
    network->meanDeviation = func_L39_006E0FF8(3, network->deviations);
    func_L39_006DF760(stats, localSlot, rating);
    func_00196700(network->ratings, 1);
    ((s32 (*)(s32, s32, s32 *))func_L39_006D6E30)(ladder, 0, stats);
    if (D_001A6A58 > 0.0f) {
        func_L39_006E1108();
    }
}
/* localdecomp:end func_L39_006E0B38 */
