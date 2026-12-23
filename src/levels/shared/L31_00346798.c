#include "common.h"

/* localdecomp:start func_L31_00346798 */
typedef struct {
    u8 pad0[0x10];
    f32 f10;
    u8 pad14[0xF8 - 0x14];
    f32 fF8;
} S_345C88;

extern f32 D_001A4C60[];
extern f32 func_0038DB00(f32 a, f32 b);

/* Returns 1 if the moby's yaw is within c of the direction towards the hero's side along x (b
   when the hero is to its right, else a). */
s32 func_L31_00346798(S_345C88 *moby, f32 yaw_left, f32 yaw_right, f32 tolerance) {
    f32 yaw = yaw_left;
    if (moby->f10 < D_001A4C60[0]) {
        yaw = yaw_right;
    }
    if (tolerance < __builtin_fabsf(func_0038DB00(moby->fF8, yaw))) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L31_00346798 */

/* localdecomp:start func_L31_00346800 */
#include "vu0.h"

extern s32 func_L31_00346838(void *, void *, vu0_v4 *, s32, f32, f32);

/* Casts straight down from height f above the position and snaps it onto the ground found;
   returns 1 if the ray hit. */
s32 func_L31_00346800(void *moby, void *pos, s32 force, f32 height) {
    vu0_v4 down;

    qzero(&down);
    down.z = -1.0f;
    return func_L31_00346838(moby, pos, &down, force, height, height);
}
/* localdecomp:end func_L31_00346800 */
