#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006E0150 */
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
} MpSkillMatchResult;
extern MpSkillMatchResult mp_results_block;

/* mp_skill_count_players: (playerCount, teamCount, localSlot, memberIndex) Add the sizes of
 * nonempty teams and count them. Find the first active local slot and its position in a team. */
void mp_skill_count_players(s32 *playerCount, s32 *teamCount, s32 *localSlot, s32 *memberIndex) {
    s32 i;
    s32 j;

    for (i = 0; i < 8; i++) {
        if (mp_results_block.active[i] != 0 && *localSlot == -1) {
            *localSlot = i;
        }
        if (mp_results_block.ent[i].count > 0) {
            *playerCount += mp_results_block.ent[i].count;
            (*teamCount)++;
        }
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < mp_results_block.ent[i].count; j++) {
            if (mp_results_block.ent[i].ids[j] == *localSlot) {
                *memberIndex = j;
                break;
            }
        }
    }
}
/* localdecomp:end func_L39_006E0150 */

/* localdecomp:start func_L39_006E0220 */
extern u8 mp_rating_eligible_flag[];
extern u8 mp_rating_eligible_settings[];

/* mp_skill_eligible: (playerCount, teamCount, localPlayers) Return 1 if at least two players
 * and teams qualify and rating updates are enabled for this console, otherwise 0. */
s32 mp_skill_eligible(s32 playerCount, s32 teamCount, s32 localPlayers) {
    s32 eligible = 0;
    f32 *settings;

    if (mp_rating_eligible_flag[0] != 0) {
        if (playerCount >= 2) {
            eligible = teamCount >= 2;
        }
    }
    teamCount = eligible;
    if (teamCount != 0) {
        settings = (f32 *)mp_rating_eligible_settings;
        if (settings[0x110 / 4] <= 0.0f) {
            teamCount = 0;
        } else if (localPlayers >= 2) {
            if (settings[0x10C / 4] <= 0.0f) {
                teamCount = 0;
            }
        }
    }
    return teamCount;
}
/* localdecomp:end func_L39_006E0220 */
