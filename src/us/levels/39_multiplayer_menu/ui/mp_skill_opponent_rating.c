#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L39_006DDA60 */
extern struct MpResultsTeamView mp_results_team_view_us;
extern f32 net_rating_settings_us[];

/* Returns a weighted average of the stored values of the 8 entries, skipping the entry selected by
 * arg0, with each weight taken from global constants minus the entry's second value. */
f32 mp_skill_opponent_rating_us(s32 slot) {
    s32 skip = mp_results_team_view_us.teams[slot];
    f32 num = 0.0f;
    f32 den = num;
    s32 i;

    for (i = 0; i < 8; i++) {
        s32 j;
        if (skip != i) {
            for (j = 0; j < *(&mp_results_team_view_us.team_results[i].count); j++) {
                f32 w = net_rating_settings_us[0xDC / 4] - (mp_results_team_view_us.team_results + i)->deviations[j] + net_rating_settings_us[0xE4 / 4];
                num += mp_results_team_view_us.team_results[i].ratings[j] * w;
                den += w;
            }
        }
    }
    return num / den;
}
/* localdecomp:end func_L39_006DDA60 */
