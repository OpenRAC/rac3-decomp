#include "common.h"
#include "names/levels/level_21.h"
#include "structs/moby.h"
#include "structs/obani_draco_records.h"

/* declared by functions of L21_00336EF0.c, which this file was cut from */
extern s32 level_moby_array_base[];

/* localdecomp:start func_L21_00338CC8 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 unk_24;
} BossFightHealthBelowPercentVars;


/* Returns 1 if the boss's health is below the given percentage of its maximum; 0 if not, or if
   percent is null. */
s32 boss_fight_health_below_percent(struct Moby *moby, u8 *percent) {
    s32 boss;
    s32 scaled_max;
    s32 below;
    struct BossFightHealthBelowPercentBossPvars *boss_pvars;
    f32 threshold;
    boss = level_moby_array_base[0];
    boss += ((BossFightHealthBelowPercentVars *)moby->pvar)->unk_24 << 8;
    boss_pvars = ((struct Moby *)boss)->pvar;
    if (percent != 0) {
        scaled_max = boss_pvars->unk_34 * *percent;
        threshold = (f32)scaled_max * 0.01f;
        below = 1;
        if (!(boss_pvars->unk_30 < threshold)) {
            below = 0;
        }
        return below;
    }
    return 0;
}
/* localdecomp:end func_L21_00338CC8 */
