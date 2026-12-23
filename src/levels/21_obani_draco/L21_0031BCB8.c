#include "common.h"

/* localdecomp:start func_L21_0031BCB8 */
extern u8 D_001A4C60[];
s32 func_00382380(void *, s32, s32);
s32 func_L01_00456500(void *, s32);
void func_L02_003F4BE8(s32, s32);

/* Trigger moby: when the hero is inside the shape group given by its third pvar, calls
   func_L02_003F4BE8. It also tests the hero against two cuboids without using the result. */
void func_L21_0031BCB8(u8 *moby)
{
    s32 *pvars = *(s32 **)(moby + 0x68);

    if (*(u8 *)(moby + 0x20) == 0) {
        *(u8 *)(moby + 0x20) = 1;
        *(u8 *)(moby + 0x30) = 0xFF;
    }
    if (func_00382380(D_001A4C60, pvars[0], 0) == 0) {
        func_00382380(D_001A4C60, pvars[1], 0);
    }
    if (func_L01_00456500(D_001A4C60, pvars[2]) != 0) {
        func_L02_003F4BE8(0xCD8, 0x1770);
    }
}
/* localdecomp:end func_L21_0031BCB8 */
