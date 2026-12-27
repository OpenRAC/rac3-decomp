#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_006DC8F0 */
extern u8 net_rating_settings_us[];

/* Writes into values[target] the integer left * total / values[second], scaled by global floats,
 * when values[first] exceeds a global threshold and the divisor and values[11] pass checks;
 * otherwise writes 0. */
void mp_skill_ratio_us(struct MpSkillStats *values, s32 target, s32 first, s32 second) {
    s32 result;
    f32 left;
    f32 right;
    f32 total;
    struct NetRatingSetting *global;

    global = net_rating_settings_us;
    total = (f32)((s32 *)values)[first];
    if (global->unk_D0 < total) {
        result = ((s32 *)values)[second];
        if (result > 0) {
            right = (f32)values->divisor;
            if (global->unk_EC <= right) {
                left = global->scale;
                right = (f32)result;
                ((s32 *)values)[target] = (s32)(left * total / right);
                return;
            }
        }
    }
    ((s32 *)values)[target] = 0;
}
/* localdecomp:end func_L39_006DC8F0 */
