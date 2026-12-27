#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_006DC988 */
extern f32 net_rating_settings_us[];

/* Stores in values[target] a ratio of two entries (left times a global scale, divided by right)
 * when their sum exceeds a global limit and another entry passes a threshold; otherwise stores 0. */
void mp_skill_paired_ratio_us(struct MpSkillStats *values, s32 target, s32 first, s32 second) {
    s32 left = ((s32 *)values)[first];
    s32 right = ((s32 *)values)[second];

    if (net_rating_settings_us[52] < (f32)(left + right)) {
        if (right > 0 && net_rating_settings_us[59] <= (f32)values->divisor) {
            ((s32 *)values)[target] = (s32)(net_rating_settings_us[53] * (f32)left / (f32)right);
            return;
        }
    }
    ((s32 *)values)[target] = 0;
}
/* localdecomp:end func_L39_006DC988 */
