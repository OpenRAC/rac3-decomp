#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"

/* declared by functions of L39_006DC228.c, which this file was cut from */
extern struct MpResultsBlock mp_results_block;

/* localdecomp:start func_L39_006E0730 */
typedef struct {
    /* 0x00 */ s16 kills;
    /* 0x02 */ s16 pad;
} TeamKillRangeRecord;
extern TeamKillRangeRecord mp_results_combat_counts[];

/* Write the smallest and largest total kills among nonempty teams. */
void mp_skill_team_kill_range(s32 *minimum, s32 *maximum) {
    s32 i, j, teamKills;

    *maximum = 0;
    *minimum = 10000;
    for (i = 0; i < 8; i++) {
        if (mp_results_block.teams_2E8[i].count > 0) {
            teamKills = 0;
            for (j = 0; j < mp_results_block.teams_2E8[i].count; j++) {
                teamKills += (mp_results_combat_counts + mp_results_block.teams_2E8[i].ids[j])->kills;
            }
            if (teamKills < *minimum) {
                *minimum = teamKills;
            }
            if (teamKills > *maximum) {
                *maximum = teamKills;
            }
        }
    }
}
/* localdecomp:end func_L39_006E0730 */

/* localdecomp:start func_L39_006E07E8 */
/* Find the lowest and highest individual kill counts across all participating teams. */
void mp_skill_kill_range(s32 *minimum, s32 *maximum) {
    s32 i, j, kills;

    *maximum = 0;
    *minimum = 10000;
    for (i = 0; i < 8; i++) {
        if (mp_results_block.teams_2E8[i].count > 0) {
            for (j = 0; j < mp_results_block.teams_2E8[i].count; j++) {
                kills = (mp_results_combat_counts + mp_results_block.teams_2E8[i].ids[j])->kills;
                if (kills < *minimum) {
                    *minimum = kills;
                }
                if (kills > *maximum) {
                    *maximum = kills;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006E07E8 */
