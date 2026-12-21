#include "common.h"

/* declared by functions of L39_006DC228.c, which this file was cut from */
extern f32 D_001A6950[];
extern void func_L39_006DF4E8(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);

/* localdecomp:start func_L39_006DF760 */
typedef struct {
    s16 deaths;
    s16 kills;
} UpdatePlayerWeaponStats;
typedef struct {
    char _p0[0x120];
    s32 team[8];
    s16 combat[8][2];
    u8 objectives[16];
    u8 captures[8];
    u8 returns[8];
    f32 contribution[8];
    f32 teamContribution[2];
    s32 winner;
    char _p1AC[0x1B8 - 0x1AC];
    s16 suicides[8];
    UpdatePlayerWeaponStats weaponStats[8][9];
    char _p2E8[0x808 - 0x2E8];
    s32 rulesSet;
    s32 mode;
    char _p810[0x81C - 0x810];
    s32 extraTotalA;
    s32 extraTotalB;
    s32 extraTotalC;
} UpdatePlayerMatch;
/* D_001FD7E8 is declared later in this file as S_006E0150; this alias needs
   `D_001FD7E8_006DF760 = 0x1FD7E8;` in symbol_addrs_resolved.txt. */
extern UpdatePlayerMatch D_001FD7E8_006DF760;
extern f32 D_001A6950[];
s32 func_L39_00672118(s32);
void func_L39_006DF640(s32);
void func_L39_006DF450(s32 *, s32, s32, s32);
void func_L39_006DF4E8(s32 *, s32, s32, s32);
f32 func_003C4088(f32, f32, f32);

/* mp_skill_update_player: (stats, slot, rating) Fold this match into lifetime, weapon and mode
 * totals. Recompute ratios and phase in the rating as the number of games increases. */
void func_L39_006DF760(s32 *stats, s32 slot, f32 rating) {
    s32 win;
    s32 lose;
    s32 team;
    s32 winner;
    s32 weapon;
    s32 ratingIndex, killsIndex, killRatioIndex, suicidesIndex, killsAverage, deathsAverage, suicidesAverage;
    s32 winsIndex, lossesIndex, winRatioIndex, gamesIndex, deathsIndex;
    f32 teamContribution;
    f32 gamesPlayed;
    s32 i;

    win = 0;
    lose = 0;
    team = D_001FD7E8_006DF760.team[slot];
    winner = D_001FD7E8_006DF760.winner;
    if (winner != -1) {
        if (winner == team) {
            win = 1;
        } else {
            lose = 1;
        }
    }
    stats[2] += win;
    stats[3] += lose;
    func_L39_006DF4E8(stats, 4, 2, 3);
    stats[5] += D_001FD7E8_006DF760.combat[slot][0];
    stats[6] += D_001FD7E8_006DF760.combat[slot][1];
    func_L39_006DF4E8(stats, 8, 5, 6);
    if (D_001FD7E8_006DF760.mode != 2) {
        teamContribution = D_001FD7E8_006DF760.teamContribution[team];
        if (0.0f < teamContribution) {
            stats[9] += (s32)(D_001FD7E8_006DF760.contribution[slot] * 100.0f / teamContribution);
        }
        stats[10] += D_001FD7E8_006DF760.objectives[slot];
    }
    stats[7] += D_001FD7E8_006DF760.suicides[slot];
    /* Stat 11 counts all matches and gates the derived averages. */
    stats[11] += 1;
    stats[0x59] += D_001FD7E8_006DF760.extraTotalA;
    stats[0x5C] += D_001FD7E8_006DF760.extraTotalB;
    stats[0x5F] += D_001FD7E8_006DF760.extraTotalC;
    func_L39_006DF450(stats, 0x5A, 0x59, 0xB);
    func_L39_006DF450(stats, 0x5D, 0x5C, 0xB);
    func_L39_006DF450(stats, 0x60, 0x5F, 0xB);
    func_L39_006DF4E8(stats, 0x5B, 0x59, 5);
    func_L39_006DF4E8(stats, 0x5E, 0x5C, 6);
    func_L39_006DF450(stats, 0x45, 5, 0xB);
    func_L39_006DF450(stats, 0x46, 6, 0xB);
    func_L39_006DF450(stats, 0x47, 7, 0xB);
    func_L39_006DF450(stats, 0x48, 0xA, 0xB);
    func_L39_006DF450(stats, 0x49, 9, 0xB);
    if (D_001FD7E8_006DF760.rulesSet == 2) {
        func_L39_006DF640(slot);
        stats[0xD] += win;
        stats[0xE] += lose;
    }
    weapon = func_L39_00672118(1);
    stats[20] += D_001FD7E8_006DF760.weaponStats[slot][weapon].kills;
    stats[21] += D_001FD7E8_006DF760.weaponStats[slot][weapon].deaths;
    weapon = func_L39_00672118(2);
    stats[32] += D_001FD7E8_006DF760.weaponStats[slot][weapon].kills;
    stats[33] += D_001FD7E8_006DF760.weaponStats[slot][weapon].deaths;
    weapon = func_L39_00672118(7);
    stats[22] += D_001FD7E8_006DF760.weaponStats[slot][weapon].kills;
    stats[23] += D_001FD7E8_006DF760.weaponStats[slot][weapon].deaths;
    weapon = func_L39_00672118(5);
    stats[24] += D_001FD7E8_006DF760.weaponStats[slot][weapon].kills;
    stats[25] += D_001FD7E8_006DF760.weaponStats[slot][weapon].deaths;
    weapon = func_L39_00672118(3);
    stats[26] += D_001FD7E8_006DF760.weaponStats[slot][weapon].kills;
    stats[27] += D_001FD7E8_006DF760.weaponStats[slot][weapon].deaths;
    weapon = func_L39_00672118(6);
    stats[28] += D_001FD7E8_006DF760.weaponStats[slot][weapon].kills;
    stats[29] += D_001FD7E8_006DF760.weaponStats[slot][weapon].deaths;
    weapon = func_L39_00672118(9);
    stats[30] += D_001FD7E8_006DF760.weaponStats[slot][weapon].kills;
    stats[31] += D_001FD7E8_006DF760.weaponStats[slot][weapon].deaths;
    weapon = func_L39_00672118(4);
    stats[34] += D_001FD7E8_006DF760.weaponStats[slot][weapon].kills;
    stats[35] += D_001FD7E8_006DF760.weaponStats[slot][weapon].deaths;
    weapon = func_L39_00672118(10);
    stats[36] += D_001FD7E8_006DF760.weaponStats[slot][weapon].kills;
    stats[37] += D_001FD7E8_006DF760.weaponStats[slot][weapon].deaths;

    ratingIndex = 0;
    killsIndex = 0;
    killRatioIndex = 0;
    gamesIndex = 0;
    deathsIndex = 0;
    suicidesIndex = 0;
    killsAverage = 0;
    deathsAverage = 0;
    suicidesAverage = 0;
    winsIndex = 0;
    lossesIndex = 0;
    winRatioIndex = 0;
    /* Each mode keeps separate win, loss, combat and rating indices. */
    switch (D_001FD7E8_006DF760.mode) {
    case 0:
        teamContribution = D_001FD7E8_006DF760.teamContribution[team];
        if (0.0f < teamContribution) {
            stats[44] += (s32)(D_001FD7E8_006DF760.contribution[slot] * 100.0f / teamContribution);
        }
        stats[45] += D_001FD7E8_006DF760.objectives[slot];
        gamesIndex = 0x2E;
        func_L39_006DF450(stats, 0x4D, 0x2C, gamesIndex);
        killsIndex = 0x29;
        deathsIndex = 0x2A;
        func_L39_006DF450(stats, 0x4C, 0x2D, gamesIndex);
        winsIndex = 0x26;
        lossesIndex = 0x27;
        winRatioIndex = 0x28;
        killRatioIndex = 0x2B;
        suicidesIndex = 0x42;
        killsAverage = 0x4A;
        deathsAverage = 0x4B;
        suicidesAverage = 0x4E;
        ratingIndex = 0x11;
        break;
    case 2:
        gamesIndex = 0x35;
        winsIndex = 0x2F;
        lossesIndex = 0x30;
        winRatioIndex = 0x31;
        deathsIndex = 0x33;
        killsIndex = 0x32;
        killRatioIndex = 0x34;
        suicidesIndex = 0x44;
        killsAverage = 0x56;
        deathsAverage = 0x57;
        suicidesAverage = 0x58;
        ratingIndex = 0x12;
        break;
    case 1:
        teamContribution = D_001FD7E8_006DF760.teamContribution[team];
        if (0.0f < teamContribution) {
            stats[60] += (s32)(D_001FD7E8_006DF760.contribution[slot] * 100.0f / teamContribution);
        }
        stats[61] += D_001FD7E8_006DF760.objectives[slot];
        stats[62] += D_001FD7E8_006DF760.captures[slot];
        stats[63] += D_001FD7E8_006DF760.returns[slot];
        killsIndex = 0x39;
        gamesIndex = 0x40;
        deathsIndex = 0x3A;
        killRatioIndex = 0x3B;
        suicidesIndex = 0x43;
        killsAverage = 0x4F;
        deathsAverage = 0x50;
        suicidesAverage = 0x55;
        ratingIndex = 0x13;
        func_L39_006DF450(stats, 0x52, 0x3C, 0x40);
        func_L39_006DF450(stats, 0x51, 0x3D, 0x40);
        func_L39_006DF450(stats, 0x53, 0x3E, 0x40);
        func_L39_006DF450(stats, 0x54, 0x3F, 0x40);
        winsIndex = 0x36;
        lossesIndex = 0x37;
        winRatioIndex = 0x38;
        break;
    }
    stats[winsIndex] += win;
    stats[lossesIndex] += lose;
    func_L39_006DF4E8(stats, winRatioIndex, winsIndex, lossesIndex);
    stats[killsIndex] += D_001FD7E8_006DF760.combat[slot][0];
    stats[deathsIndex] += D_001FD7E8_006DF760.combat[slot][1];
    func_L39_006DF4E8(stats, killRatioIndex, killsIndex, deathsIndex);
    stats[suicidesIndex] += D_001FD7E8_006DF760.suicides[slot];
    func_L39_006DF450(stats, killsAverage, killsIndex, gamesIndex);
    func_L39_006DF450(stats, deathsAverage, deathsIndex, gamesIndex);
    func_L39_006DF450(stats, suicidesAverage, suicidesIndex, gamesIndex);
    stats[gamesIndex]++;
    gamesPlayed = (f32)stats[gamesIndex];
    if (gamesPlayed < D_001A6950[0xEC / 4]) {
        if (D_001A6950[0xF0 / 4] < gamesPlayed) {
            stats[ratingIndex] = (s32)func_003C4088(0.0f, rating * 100.0f,
                                      (gamesPlayed - D_001A6950[0xF0 / 4]) / (D_001A6950[0xEC / 4] - D_001A6950[0xF0 / 4]));
        } else {
            stats[ratingIndex] = 0;
        }
    } else {
        stats[ratingIndex] = (s32)(rating * 100.0f);
    }
    stats[1] = (s32)((f32)(stats[17] + stats[19] + stats[18]) / 3.0f);
    for (i = 0; i < 100; i++) {
        /* These three slots can retain signed values. */
        if (i != 0 && i != 12 && i != 65 && stats[i] < 0) {
            stats[i] = 0;
        }
    }
}
/* localdecomp:end func_L39_006DF760 */
