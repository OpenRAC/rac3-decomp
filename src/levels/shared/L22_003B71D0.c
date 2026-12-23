#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L22_003B71D0 */
/* from the NTSC-U draft nonmatching/levels/func_L22_003B71D0.c (func_L22_003B5980) */
extern u8 *D_001D52FC;
extern u8 D_001D5477 __attribute__((section(".data")));

extern s32 D_L22_001E2080;
__asm__(".extern D_L22_001E2080, 16");
extern void func_L01_0050FB40(s32, s32, f32);

/* Turns the held pad buttons into a conversation button code (1 triangle, 2 circle, 3 cross, 4
   square, 5 up, 7 down, 6 and 8 left and right, swapped by D_001D5477; 0 for none) and, when it
   differs from the last one, plays the matching hero animation. Returns the code. */
s32 func_L22_003B71D0(u8 *moby, u8 *target) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 button = 0;
    s32 held;

    if (*(s32 *)(pvars + 0x480) != 0) {
        if (target[0x60] & 2) {
            *(s32 *)(pvars + 0x480) = 0;
        }
    }
    held = *(s32 *)(D_001D52FC + 0x1A0);
    if (held & 0x10) {
        button = 1;
    } else if (held & 0x20) {
        button = 2;
    } else if (held & 0x40) {
        button = 3;
    } else if (held & 0x80) {
        button = 4;
    } else if (held & 0x1000) {
        button = 5;
    } else if (held & 0x4000) {
        button = 7;
    } else if (held & 0x2000) {
        button = D_001D5477 == 0 ? 6 : 8;
    } else if (held & 0x8000) {
        button = D_001D5477 == 0 ? 8 : 6;
    }
    if (D_L22_001E2080 != button) {
        if (*(s32 *)(pvars + 0x480) == 0 || button > 0) {
            func_L01_0050FB40(button == 0 ? 1 : button + 5, 0, 10.0f);
        }
    }
    return button;
}
/* localdecomp:end func_L22_003B71D0 */
