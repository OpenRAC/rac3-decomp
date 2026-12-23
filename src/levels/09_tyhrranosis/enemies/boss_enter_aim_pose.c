#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L09_003BE330 */
extern s32 timer_tick_short(void *);
extern f32 cosine_ease(f32, f32, f32);
extern void vec_scale(void *, void *, f32);
extern void matrix_from_angles_xyz(void *, void *);
extern void quat_from_axis_rotation(void *, s32, f32);

/* Eases the boss into its aiming pose over 50 ticks, moving a joint layer down by up to 6 units
   (probably crouching) and turning another towards the given angles. Returns 1 once the pose is
   reached. */
s32 boss_enter_aim_pose(u8 *boss, void *angles) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    if (pvars[0xD41] == 0) {
        pvars[0xD41] = 2;
        *(s16 *)(pvars + 0xD3A) = 50;
        *(f32 *)(pvars + 0xD3C) = 0.02f;
    }
    if (timer_tick_short(pvars + 0xD3A) != 0 || pvars[0xD41] == 1) {
        pvars[0xD41] = 1;
        return 1;
    }
    if (pvars[0xD41] == 2) {
        *(f32 *)(pvars + 0xC30) = cosine_ease(-(*(f32 *)(boss + 0x18) - 332.0f + -2.0f), 0.0f,
                                            (f32)*(s16 *)(pvars + 0xD3A) * *(f32 *)(pvars + 0xD3C));
        vec_scale(pvars + 0xC30, pvars + 0xC30, 1024.0f);
        if (angles != 0)
            matrix_from_angles_xyz(pvars + 0xC50, angles);
        else
            quat_from_axis_rotation(pvars + 0xC50, 1, -0.017453292f);
    }
    return 0;
}
/* localdecomp:end func_L09_003BE330 */
