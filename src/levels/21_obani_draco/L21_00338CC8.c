#include "common.h"

/* declared by functions of L21_00336EF0.c, which this file was cut from */
extern s32 D_L21_001DED9C[];

/* localdecomp:start func_L21_00338CC8 */
extern s32 D_L21_001DED9C[];

/* Returns 1 if the boss's health is below the given percentage of its maximum; 0 if not, or if
   percent is null. */
s32 func_L21_00338CC8(void *moby, u8 *percent) {
    s32 boss;
    s32 scaled_max;
    s32 below;
    u8 *boss_pvars;
    f32 threshold;
    boss = D_L21_001DED9C[0];
    boss += *(s32 *)((u8 *)(*(void **)((u8 *)moby + 0x68)) + 0x24) << 8;
    boss_pvars = *(u8 **)(boss + 0x68);
    if (percent != 0) {
        scaled_max = *(s16 *)(boss_pvars + 0x34) * *percent;
        threshold = (f32)scaled_max * 0.01f;
        below = 1;
        if (!(*(f32 *)(boss_pvars + 0x30) < threshold)) {
            below = 0;
        }
        return below;
    }
    return 0;
}
/* localdecomp:end func_L21_00338CC8 */
