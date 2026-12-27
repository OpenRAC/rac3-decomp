#include "common.h"
#include "names/levels/level_09.h"
#include "pvars/tyhrranosis.h"
#include "vu0.h"
#include "structs/moby.h"


/* localdecomp:start func_L09_003BD860 */
/* Returns 1 when the boss's health has fallen to the current phase threshold (a fraction of its
   maximum). */
s32 boss_at_health_threshold(struct Moby *boss) {
    s32 result;
    struct BossVars *pvars;

    pvars = boss->pvar;
    result = 1;
    if (!(((pvars->damage.health) + 1.0f) <= ((f32) (pvars->damage.max_health) * (pvars->unk_D4C)))) {
        result = 0;
    }
    return result;
}
/* localdecomp:end func_L09_003BD860 */
