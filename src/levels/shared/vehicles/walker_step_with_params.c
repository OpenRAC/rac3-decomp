#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_00431568 */
extern u8 *moby_get_walker(void *);
extern s32 walker_step(void *, void *, f32);

/* Runs one walker_step toward the target with the walker's flags replaced and, for values above
   zero, its top speed, acceleration and deceleration too; restores them afterwards. Returns 8 if
   the moby has no walker. */
s32 walker_step_with_params(void *moby, void *target, s32 flags, f32 yaw, f32 max_speed, f32 acceleration, f32 deceleration) {
    u8 *walker;
    s32 old_flags;
    f32 old_max_speed;
    f32 old_acceleration;
    f32 old_deceleration;

    walker = moby_get_walker(moby);
    if (walker == 0)
        return 8;
    old_flags = *(s32 *)(walker + 0x38);
    old_max_speed = *(f32 *)(walker + 0x28);
    *(s32 *)(walker + 0x38) = flags;
    if (0.0f < max_speed)
        *(f32 *)(walker + 0x28) = max_speed;
    old_acceleration = *(f32 *)(walker + 0x20);
    if (0.0f < acceleration)
        *(f32 *)(walker + 0x20) = acceleration;
    old_deceleration = *(f32 *)(walker + 0x24);
    if (0.0f < deceleration)
        *(f32 *)(walker + 0x24) = deceleration;
    {
        s32 result = walker_step(moby, target, yaw);
        *(s32 *)(walker + 0x38) = old_flags;
        *(f32 *)(walker + 0x28) = old_max_speed;
        *(f32 *)(walker + 0x20) = old_acceleration;
        *(f32 *)(walker + 0x24) = old_deceleration;
        return result;
    }
}
/* localdecomp:end func_L02_00431568 */
