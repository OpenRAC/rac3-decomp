#include "common.h"

/* localdecomp:start func_L14_003CF628 */
s32 func_00382380(void *, s32, s32);
extern s8 D_00142760[];
extern u8 D_001A4C60[];

/* Sets the byte at D_00142760 while the hero is inside the cuboid named by the first pvar word. */
void func_L14_003CF628(void *moby) {
    if (func_00382380(D_001A4C60, *(*(s32 **)((u8 *)moby + 0x68)), 0) != 0) {
        D_00142760[0] = 1;
    }
}
/* localdecomp:end func_L14_003CF628 */
