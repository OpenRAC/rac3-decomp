#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_00454940 */
extern s32 func_L05_00454970(u8 *a0, f32 *a1);

/* Turns a walking moby towards a point. Returns what the turn towards that direction returns. */
s32 func_L05_00454940(u8 *moby, u8 *point) {
    vu0_v4 direction;
    vec_sub_ab(&direction, point, moby + 0x10);
    return func_L05_00454970(moby, &direction.x);
}
/* localdecomp:end func_L05_00454940 */

/* localdecomp:start func_L05_00454970 */
extern s32 D_L05_001D673C;
extern f32 func_0038D160(f32, f32);
extern s32 func_L01_0045BD10(u8 *, f32);
extern u8 *func_L01_0045B958(u8 *);
extern f32 func_L01_0045CC18(u8 *, u8 *, f32 *, s32);
/* Turns a walking moby towards a direction, by yaw, or in levels with varying gravity about its
   own up axis. In the latter case returns 1 once the leftover turn is within the walker's
   tolerance (+0x30). */
s32 func_L05_00454970(u8 *moby, f32 *direction) {
    u8 *walker;
    if (D_L05_001D673C == 0) {
        return func_L01_0045BD10(moby, func_0038D160(direction[0], direction[1]));
    }
    walker = func_L01_0045B958(moby);
    if (walker == 0) {
        return 0;
    }
    if (*(f32 *)(walker + 48) < func_L01_0045CC18(moby, walker, direction, 0)) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L05_00454970 */
