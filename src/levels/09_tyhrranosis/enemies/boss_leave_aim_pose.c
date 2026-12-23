#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L09_003BE330.c, which this file was cut from */
extern s32 timer_tick_short(void *);
extern f32 cosine_ease(f32, f32, f32);
extern void vec_scale(void *, void *, f32);
extern void matrix_from_angles_xyz(void *, void *);

/* localdecomp:start func_L09_003BE450 */
extern s32 timer_tick_short(void *);
extern f32 angle_between(f32, f32);
extern f32 cosine_ease(f32, f32, f32);
extern void vec_scale(void *, void *, f32);
extern f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern void matrix_from_angles_xyz(void *, void *);
extern u128_t zero_vector_phoenix_attack;

/* Eases the boss back out of its aiming pose, returning the aim angle to 0. Returns 1 once it is
   out of the pose. */
s32 boss_leave_aim_pose(u8 *boss) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    f32 angles[4];
    if (pvars[0xD41] == 1) {
        pvars[0xD41] = 2;
        *(s16 *)(pvars + 0xD3A) = 50;
        *(f32 *)(pvars + 0xD3C) = 0.02f;
    }
    if (timer_tick_short(pvars + 0xD3A) != 0 && angle_between(*(f32 *)(pvars + 0xCDC), 0.0f) < 0.017453292f ||
        pvars[0xD41] == 0) {
        pvars[0xD41] = 0;
        return 1;
    }
    if (pvars[0xD41] == 2) {
        *(f32 *)(pvars + 0xC30) = cosine_ease(0.0f, -(*(f32 *)(boss + 0x18) - 332.0f + -2.0f),
                                            (f32)*(s16 *)(pvars + 0xD3A) * *(f32 *)(pvars + 0xD3C));
        vec_scale(pvars + 0xC30, pvars + 0xC30, 1024.0f);
        *(u128_t *)angles = zero_vector_phoenix_attack;
        angles[1] = 0.0f;
        angles[0] = *(f32 *)(pvars + 0xCDC);
        angle_approach(angles, pvars + 0xCD8, 0, 0.0f, 0.00502654864f, 0.00502654864f, 0.50265485f);
        *(f32 *)(pvars + 0xCDC) = angles[0];
        matrix_from_angles_xyz(pvars + 0xC50, angles);
    }
    return 0;
}
/* localdecomp:end func_L09_003BE450 */
