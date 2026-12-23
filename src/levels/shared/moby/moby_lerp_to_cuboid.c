#include "common.h"

/* localdecomp:start func_L05_004512F8 */
extern u8 *D_L05_001DFC80[];
extern void func_L05_00451228(u8 *a0, u8 *a1, s32 a2, s32 a3, u8 *t0, u8 *t1);
/* Places a moby part of the way from a start pose to a cuboid's position and rotation. The
   fraction is passed through in a float register; a cuboid index of -1 does nothing. */
void func_L05_004512F8(u8 *moby, s32 from_position, s32 from_angles, s32 cuboid) {
    if (cuboid != -1) {
        u8 *cuboid_data = D_L05_001DFC80[0] + (cuboid << 7);
        func_L05_00451228(moby + 16, moby + 240, from_position, from_angles, cuboid_data + 48, cuboid_data + 112);
    }
}
/* localdecomp:end func_L05_004512F8 */
