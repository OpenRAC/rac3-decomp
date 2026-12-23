#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/hero/mp_skill_update_player.h"

/* declared by functions of L39_006DC228.c, which this file was cut from */
extern f32 net_rating_settings[];
extern void mp_skill_paired_ratio(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);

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
/* `mp_results_block` is declared later in this file as S_006E0150; this alias needs
   ``mp_results_block` = 0x1FD7E8;` in symbol_addrs_resolved.txt. */
extern UpdatePlayerMatch mp_results_block;
extern f32 net_rating_settings[];
s32 mp_source_to_stat_slot(s32);
void mp_skill_update_clan_result(s32);
void mp_skill_ratio(s32 *, s32, s32, s32);
void mp_skill_paired_ratio(s32 *, s32, s32, s32);
f32 lerp(f32, f32, f32);

/* mp_skill_update_player: (stats, slot, rating) Fold this match into lifetime, weapon and mode
 * totals. Recompute ratios and phase in the rating as the number of games increases. */
void mp_skill_update_player(s32 *stats, s32 slot, f32 rating) {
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
    team = mp_results_block.team[slot];
    winner = mp_results_block.winner;
    if (winner != -1) {
        if (winner == team) {
            win = 1;
        } else {
            lose = 1;
        }
    }
    stats[2] += win;
    stats[3] += lose;
    mp_skill_paired_ratio(stats, 4, 2, 3);
    stats[5] += mp_results_block.combat[slot][0];
    stats[6] += mp_results_block.combat[slot][1];
    mp_skill_paired_ratio(stats, 8, 5, 6);
    if (mp_results_block.mode != 2) {
        teamContribution = mp_results_block.teamContribution[team];
        if (0.0f < teamContribution) {
            stats[9] += (s32)(mp_results_block.contribution[slot] * 100.0f / teamContribution);
        }
        stats[10] += mp_results_block.objectives[slot];
    }
    stats[7] += mp_results_block.suicides[slot];
    /* Stat 11 counts all matches and gates the derived averages. */
    stats[11] += 1;
    stats[0x59] += mp_results_block.extraTotalA;
    stats[0x5C] += mp_results_block.extraTotalB;
    stats[0x5F] += mp_results_block.extraTotalC;
    mp_skill_ratio(stats, 0x5A, 0x59, 0xB);
    mp_skill_ratio(stats, 0x5D, 0x5C, 0xB);
    mp_skill_ratio(stats, 0x60, 0x5F, 0xB);
    mp_skill_paired_ratio(stats, 0x5B, 0x59, 5);
    mp_skill_paired_ratio(stats, 0x5E, 0x5C, 6);
    mp_skill_ratio(stats, 0x45, 5, 0xB);
    mp_skill_ratio(stats, 0x46, 6, 0xB);
    mp_skill_ratio(stats, 0x47, 7, 0xB);
    mp_skill_ratio(stats, 0x48, 0xA, 0xB);
    mp_skill_ratio(stats, 0x49, 9, 0xB);
    if (mp_results_block.rulesSet == 2) {
        mp_skill_update_clan_result(slot);
        stats[0xD] += win;
        stats[0xE] += lose;
    }
    weapon = mp_source_to_stat_slot(1);
    stats[20] += mp_results_block.weaponStats[slot][weapon].kills;
    stats[21] += mp_results_block.weaponStats[slot][weapon].deaths;
    weapon = mp_source_to_stat_slot(2);
    stats[32] += mp_results_block.weaponStats[slot][weapon].kills;
    stats[33] += mp_results_block.weaponStats[slot][weapon].deaths;
    weapon = mp_source_to_stat_slot(7);
    stats[22] += mp_results_block.weaponStats[slot][weapon].kills;
    stats[23] += mp_results_block.weaponStats[slot][weapon].deaths;
    weapon = mp_source_to_stat_slot(5);
    stats[24] += mp_results_block.weaponStats[slot][weapon].kills;
    stats[25] += mp_results_block.weaponStats[slot][weapon].deaths;
    weapon = mp_source_to_stat_slot(3);
    stats[26] += mp_results_block.weaponStats[slot][weapon].kills;
    stats[27] += mp_results_block.weaponStats[slot][weapon].deaths;
    weapon = mp_source_to_stat_slot(6);
    stats[28] += mp_results_block.weaponStats[slot][weapon].kills;
    stats[29] += mp_results_block.weaponStats[slot][weapon].deaths;
    weapon = mp_source_to_stat_slot(9);
    stats[30] += mp_results_block.weaponStats[slot][weapon].kills;
    stats[31] += mp_results_block.weaponStats[slot][weapon].deaths;
    weapon = mp_source_to_stat_slot(4);
    stats[34] += mp_results_block.weaponStats[slot][weapon].kills;
    stats[35] += mp_results_block.weaponStats[slot][weapon].deaths;
    weapon = mp_source_to_stat_slot(10);
    stats[36] += mp_results_block.weaponStats[slot][weapon].kills;
    stats[37] += mp_results_block.weaponStats[slot][weapon].deaths;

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
    switch (mp_results_block.mode) {
    case 0:
        teamContribution = mp_results_block.teamContribution[team];
        if (0.0f < teamContribution) {
            stats[44] += (s32)(mp_results_block.contribution[slot] * 100.0f / teamContribution);
        }
        stats[45] += mp_results_block.objectives[slot];
        gamesIndex = 0x2E;
        mp_skill_ratio(stats, 0x4D, 0x2C, gamesIndex);
        killsIndex = 0x29;
        deathsIndex = 0x2A;
        mp_skill_ratio(stats, 0x4C, 0x2D, gamesIndex);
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
        teamContribution = mp_results_block.teamContribution[team];
        if (0.0f < teamContribution) {
            stats[60] += (s32)(mp_results_block.contribution[slot] * 100.0f / teamContribution);
        }
        stats[61] += mp_results_block.objectives[slot];
        stats[62] += mp_results_block.captures[slot];
        stats[63] += mp_results_block.returns[slot];
        killsIndex = 0x39;
        gamesIndex = 0x40;
        deathsIndex = 0x3A;
        killRatioIndex = 0x3B;
        suicidesIndex = 0x43;
        killsAverage = 0x4F;
        deathsAverage = 0x50;
        suicidesAverage = 0x55;
        ratingIndex = 0x13;
        mp_skill_ratio(stats, 0x52, 0x3C, 0x40);
        mp_skill_ratio(stats, 0x51, 0x3D, 0x40);
        mp_skill_ratio(stats, 0x53, 0x3E, 0x40);
        mp_skill_ratio(stats, 0x54, 0x3F, 0x40);
        winsIndex = 0x36;
        lossesIndex = 0x37;
        winRatioIndex = 0x38;
        break;
    }
    stats[winsIndex] += win;
    stats[lossesIndex] += lose;
    mp_skill_paired_ratio(stats, winRatioIndex, winsIndex, lossesIndex);
    stats[killsIndex] += mp_results_block.combat[slot][0];
    stats[deathsIndex] += mp_results_block.combat[slot][1];
    mp_skill_paired_ratio(stats, killRatioIndex, killsIndex, deathsIndex);
    stats[suicidesIndex] += mp_results_block.suicides[slot];
    mp_skill_ratio(stats, killsAverage, killsIndex, gamesIndex);
    mp_skill_ratio(stats, deathsAverage, deathsIndex, gamesIndex);
    mp_skill_ratio(stats, suicidesAverage, suicidesIndex, gamesIndex);
    stats[gamesIndex]++;
    gamesPlayed = (f32)stats[gamesIndex];
    if (gamesPlayed < net_rating_settings[0xEC / 4]) {
        if (net_rating_settings[0xF0 / 4] < gamesPlayed) {
            stats[ratingIndex] = (s32)lerp(0.0f, rating * 100.0f,
                                      (gamesPlayed - net_rating_settings[0xF0 / 4]) / (net_rating_settings[0xEC / 4] - net_rating_settings[0xF0 / 4]));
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
