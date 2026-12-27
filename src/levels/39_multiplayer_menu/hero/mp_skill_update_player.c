#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/hero/mp_skill_update_player.h"
#include "structs/multiplayer_menu_records.h"

/* declared by functions of L39_006DC228.c, which this file was cut from */
extern f32 net_rating_settings[];
extern void mp_skill_paired_ratio(struct MpSkillStats *arg0, s32 arg1, s32 arg2, s32 arg3);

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
s32 mp_source_to_stat_slot(s32);
void mp_skill_update_clan_result(s32);
void mp_skill_ratio(struct MpSkillStats *, s32, s32, s32);
void mp_skill_paired_ratio(struct MpSkillStats *, s32, s32, s32);
f32 lerp(f32, f32, f32);

/*
 * Fold this match into lifetime, weapon and mode totals. Recompute ratios and phase in the rating
 * as the number of games increases.
 */
void mp_skill_update_player(struct MpSkillStats *stats, s32 slot, f32 rating) {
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
    stats->unk_08 += win;
    stats->unk_0C += lose;
    mp_skill_paired_ratio(stats, 4, 2, 3);
    stats->unk_14 += mp_results_block.combat[slot][0];
    stats->unk_18 += mp_results_block.combat[slot][1];
    mp_skill_paired_ratio(stats, 8, 5, 6);
    if (mp_results_block.mode != 2) {
        teamContribution = mp_results_block.teamContribution[team];
        if (0.0f < teamContribution) {
            stats->unk_24 += (s32)(mp_results_block.contribution[slot] * 100.0f / teamContribution);
        }
        stats->unk_28 += mp_results_block.objectives[slot];
    }
    stats->unk_1C += mp_results_block.suicides[slot];
    /* Stat 11 counts all matches and gates the derived averages. */
    stats->divisor += 1;
    stats->unk_164 += mp_results_block.extraTotalA;
    stats->unk_170 += mp_results_block.extraTotalB;
    stats->unk_17C += mp_results_block.extraTotalC;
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
        stats->unk_34 += win;
        stats->unk_38 += lose;
    }
    weapon = mp_source_to_stat_slot(1);
    stats->unk_50 += mp_results_block.weaponStats[slot][weapon].kills;
    stats->unk_54 += mp_results_block.weaponStats[slot][weapon].deaths;
    weapon = mp_source_to_stat_slot(2);
    stats->unk_80 += mp_results_block.weaponStats[slot][weapon].kills;
    stats->unk_84 += mp_results_block.weaponStats[slot][weapon].deaths;
    weapon = mp_source_to_stat_slot(7);
    stats->unk_58 += mp_results_block.weaponStats[slot][weapon].kills;
    stats->unk_5C += mp_results_block.weaponStats[slot][weapon].deaths;
    weapon = mp_source_to_stat_slot(5);
    stats->unk_60 += mp_results_block.weaponStats[slot][weapon].kills;
    stats->unk_64 += mp_results_block.weaponStats[slot][weapon].deaths;
    weapon = mp_source_to_stat_slot(3);
    stats->unk_68 += mp_results_block.weaponStats[slot][weapon].kills;
    stats->unk_6C += mp_results_block.weaponStats[slot][weapon].deaths;
    weapon = mp_source_to_stat_slot(6);
    stats->unk_70 += mp_results_block.weaponStats[slot][weapon].kills;
    stats->unk_74 += mp_results_block.weaponStats[slot][weapon].deaths;
    weapon = mp_source_to_stat_slot(9);
    stats->unk_78 += mp_results_block.weaponStats[slot][weapon].kills;
    stats->unk_7C += mp_results_block.weaponStats[slot][weapon].deaths;
    weapon = mp_source_to_stat_slot(4);
    stats->unk_88 += mp_results_block.weaponStats[slot][weapon].kills;
    stats->unk_8C += mp_results_block.weaponStats[slot][weapon].deaths;
    weapon = mp_source_to_stat_slot(10);
    stats->unk_90 += mp_results_block.weaponStats[slot][weapon].kills;
    stats->unk_94 += mp_results_block.weaponStats[slot][weapon].deaths;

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
            stats->unk_B0 += (s32)(mp_results_block.contribution[slot] * 100.0f / teamContribution);
        }
        stats->unk_B4 += mp_results_block.objectives[slot];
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
            stats->unk_F0 += (s32)(mp_results_block.contribution[slot] * 100.0f / teamContribution);
        }
        stats->unk_F4 += mp_results_block.objectives[slot];
        stats->unk_F8 += mp_results_block.captures[slot];
        stats->unk_FC += mp_results_block.returns[slot];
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
    ((s32 *)stats)[winsIndex] += win;
    ((s32 *)stats)[lossesIndex] += lose;
    mp_skill_paired_ratio(stats, winRatioIndex, winsIndex, lossesIndex);
    ((s32 *)stats)[killsIndex] += mp_results_block.combat[slot][0];
    ((s32 *)stats)[deathsIndex] += mp_results_block.combat[slot][1];
    mp_skill_paired_ratio(stats, killRatioIndex, killsIndex, deathsIndex);
    ((s32 *)stats)[suicidesIndex] += mp_results_block.suicides[slot];
    mp_skill_ratio(stats, killsAverage, killsIndex, gamesIndex);
    mp_skill_ratio(stats, deathsAverage, deathsIndex, gamesIndex);
    mp_skill_ratio(stats, suicidesAverage, suicidesIndex, gamesIndex);
    ((s32 *)stats)[gamesIndex]++;
    gamesPlayed = (f32)((s32 *)stats)[gamesIndex];
    if (gamesPlayed < net_rating_settings[0xEC / 4]) {
        if (net_rating_settings[0xF0 / 4] < gamesPlayed) {
            ((s32 *)stats)[ratingIndex] = (s32)lerp(0.0f, rating * 100.0f,
                                      (gamesPlayed - net_rating_settings[0xF0 / 4]) / (net_rating_settings[0xEC / 4] - net_rating_settings[0xF0 / 4]));
        } else {
            ((s32 *)stats)[ratingIndex] = 0;
        }
    } else {
        ((s32 *)stats)[ratingIndex] = (s32)(rating * 100.0f);
    }
    stats->unk_04 = (s32)((f32)(stats->unk_44 + stats->unk_4C + stats->unk_48) / 3.0f);
    for (i = 0; i < 100; i++) {
        /* These three slots can retain signed values. */
        if (i != 0 && i != 12 && i != 65 && ((s32 *)stats)[i] < 0) {
            ((s32 *)stats)[i] = 0;
        }
    }
}
/* localdecomp:end func_L39_006DF760 */
