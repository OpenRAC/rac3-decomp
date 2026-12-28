#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L20_003FEF08 */
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
__asm__(".extern D_001DF650, 4");
__asm__(".extern D_001DF660, 4");
extern f32 soldier_bot_l20_ahead_min_distance;
extern f32 soldier_bot_l20_ahead_angle_degrees;

/* Returns 1 if the target moby (pvars +0x230) is farther than a set distance and lies within a
   set angle of the direction this moby faces. */
s32 soldier_bot_l20_target_ahead(struct Moby *moby) {
    s32 result = 0;
    struct SoldierBotVars *pvars = moby->pvar;
    f32 distance;

    distance = vec_distance_xy(&moby->position, (void *)pvars->target + 0x10);
    if (soldier_bot_l20_ahead_min_distance < distance) {
        struct Moby *target = pvars->target;
        f32 angle_off = angle_between(moby->rotation.z,
                              fast_atan2(target->position.x - moby->position.x,
                                            target->position.y - moby->position.y));
        if (angle_off < soldier_bot_l20_ahead_angle_degrees * DEG_TO_RAD(1.0f)) {
            result = 1;
        }
    }
    return result;
}
/* localdecomp:end func_L20_003FEF08 */
