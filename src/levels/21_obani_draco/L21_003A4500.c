#include "common.h"

/* declared by functions of L21_003A3BA0.c, which this file was cut from */
extern s32 func_00382468(s32 a0);

/* localdecomp:start func_L21_003A4500 */
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L21_003A3F30(u8 *a0);
extern void func_L21_003A41F8(u8 *a0, u8 *a1);
extern void func_L21_003A43E8(u8 *a0, u8 *a1);
extern s32 D_L21_001DE0E8[];
extern s32 D_L21_001E0FF0[];

/* Update for a floating moby with blinking lights: unless pvars +0x58 is set, any damage
   destroys it; otherwise it sets itself up, then keeps aiming at the hero and blinking. */
void func_L21_003A4500(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i;

    if (*(s32 *)(pvars + 0x58) == 0 && func_L01_00447490(moby, -1, 0)) {
        func_L21_003A3F30(moby);
        return;
    }
    switch (moby[0x20]) {
    case 0:
        func_L21_003A4148(moby, pvars);
        *(s32 *)(pvars + 0x50) = func_00382468(3);
        for (i = 0; i < 3; i++) {
            D_L21_001E0FF0[i] = D_L21_001DE0E8[func_00382468(4)];
        }
        break;
    case 1:
        func_L21_003A41F8(moby, pvars);
        func_L21_003A43E8(moby, pvars);
        break;
    }
}
/* localdecomp:end func_L21_003A4500 */
