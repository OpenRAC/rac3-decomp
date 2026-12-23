#include "common.h"

/* localdecomp:start func_L01_0045D158 */
extern s32 func_L01_00448FF0(u8 *);
extern f32 func_L01_00451580(u8 *);
extern s32 D_L01_001D673C_0045D158 __attribute__((section(".sdata")));

/* Returns 1 when the moby, while above its ground, is more than 0.5 below the height of its zone
   (probably the water surface). */
s32 func_L01_0045D158(u8 *moby, u8 *walker) {
    u8 *zone;
    s32 submerged;
    f32 height;
    if (*(f32 *)(moby + 0x18) <= *(f32 *)(walker + 0x90)) {
        return 0;
    }
    zone = func_L01_00448FF0(moby);
    if (zone == 0) {
        return 0;
    }
    submerged = 0;
    if (D_L01_001D673C_0045D158 != 0) {
        height = func_L01_00451580(moby + 0x10);
        if (height < *(f32 *)(zone + 0x40) - 0.5f) {
            submerged = 1;
        }
    } else {
        height = *(f32 *)(moby + 0x18);
        if (height < *(f32 *)(zone + 0x40) - 0.5f) {
            submerged = 1;
        }
    }
    return submerged;
}
/* localdecomp:end func_L01_0045D158 */
