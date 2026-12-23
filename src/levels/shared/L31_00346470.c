#include "common.h"

/* localdecomp:start func_L31_00346470 */
extern f32 D_001A4C60[];
extern s32 func_L31_003464C0(u8 *, f32, f32, f32, s32, f32, f32, f32, f32);

/* Turns a moby's yaw towards a or b, whichever faces the hero's side along x; returns 1 once it
   is within tolerance f. */
void func_L31_00346470(u8 *moby, s32 turn_speed, f32 yaw_left, f32 yaw_right, f32 c, f32 d, f32 e, f32 tolerance) {
    func_L31_003464C0(moby, D_001A4C60[0], yaw_left, yaw_right, turn_speed, c, d, e, tolerance);
}
/* localdecomp:end func_L31_00346470 */

/* localdecomp:start func_L31_003464C0 */
#include "vu0.h"

extern f32 func_0038DB00(f32, f32);
extern f32 func_L01_00448890(u8 *, f32, s32, f32, f32, f32, s32);

/* Turns a moby's yaw (+0xF8) towards C when it is left of x = A, else towards B, with the given
   turn limits; returns 1 once it is within G of that yaw, else 0. */
s32 func_L31_003464C0(u8 *moby, f32 target_x, f32 B, f32 C, s32 turn_speed, f32 D, f32 E, f32 F, f32 tolerance) {
    f32 yaw;
    s32 direction;
    f32 diff;

    if (*(f32 *)(moby + 0x10) < target_x) {
        yaw = C;
        direction = 1;
    } else {
        yaw = B;
        direction = -1;
    }
    diff = func_0038DB00(*(f32 *)(moby + 0xF8), yaw);
    if (tolerance < fabs_asm(diff)) {
        func_L01_00448890(moby + 0xF8, yaw, turn_speed, E, F, D, direction);
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L31_003464C0 */
