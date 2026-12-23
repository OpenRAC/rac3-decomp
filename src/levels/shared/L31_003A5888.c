#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L31_003A5888 */
extern s32 D_L31_001DF340;
extern void func_L30_0034CCD0(s32 a0, f32 *a1, f32 *a2, f32 *a3, f32 *t0);
/* Returns 1 if the moby is more than r outside its cuboid in x or z, but never during the
   level's first six frames. */
s32 func_L31_003A5888(u8 *moby, f32 margin) {
    f32 bounds[4];
    func_L30_0034CCD0(*(s32 *)(*(u8 **)(moby + 104) + 436), &bounds[0], &bounds[1], &bounds[2], &bounds[3]);
    if (bounds[1] + margin < *(f32 *)(moby + 16) || *(f32 *)(moby + 16) < bounds[0] - margin
        || bounds[3] + margin < *(f32 *)(moby + 24) || *(f32 *)(moby + 24) < bounds[2] - margin) {
        if (D_L31_001DF340 >= 6) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L31_003A5888 */

/* localdecomp:start func_L31_003A5948 */
/* Clears the pvar word at +0x1C4. */
void func_L31_003A5948(void *moby) {
    *(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x1C4) = 0;
}
/* localdecomp:end func_L31_003A5948 */
