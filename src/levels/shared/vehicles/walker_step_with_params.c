#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"

/* localdecomp:start func_L02_00431568 */
extern struct WalkerStepWithRecord *moby_get_walker(void *);
extern s32 walker_step(void *, void *, f32);

/* Runs one walker_step toward the target with the walker's flags replaced and, for values above
   zero, its top speed, acceleration and deceleration too; restores them afterwards. Returns 8 if
   the moby has no walker. */
s32 walker_step_with_params(struct Moby *moby, void *target, s32 flags, f32 yaw, f32 max_speed, f32 acceleration, f32 deceleration) {
    struct WalkerStepWithRecord *walker;
    s32 old_flags;
    f32 old_max_speed;
    f32 old_acceleration;
    f32 old_deceleration;

    walker = moby_get_walker(moby);
    if (walker == 0)
        return 8;
    old_flags = walker->old_flags;
    old_max_speed = walker->old_max_speed;
    walker->old_flags = flags;
    if (0.0f < max_speed)
        walker->old_max_speed = max_speed;
    old_acceleration = walker->old_acceleration;
    if (0.0f < acceleration)
        walker->old_acceleration = acceleration;
    old_deceleration = walker->old_deceleration;
    if (0.0f < deceleration)
        walker->old_deceleration = deceleration;
    {
        s32 result = walker_step(moby, target, yaw);
        walker->old_flags = old_flags;
        walker->old_max_speed = old_max_speed;
        walker->old_acceleration = old_acceleration;
        walker->old_deceleration = old_deceleration;
        return result;
    }
}
/* localdecomp:end func_L02_00431568 */
