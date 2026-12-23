#include "common.h"
#include "vu0.h"

/* declared by functions of L32_003A0BB8.c, which this file was cut from */
extern u8 D_1A4C60[];

/* localdecomp:start func_L32_003A4270 */
extern f32 D_L32_001DE9C4;
extern f32 D_L32_001DE930;

/* Picks the x the boss jumps towards (pvars +0xE0): the hero's x or a spot near one end of the
   arena, depending on the current mode (+0xF4), and notes its own height and the ground height. */
void func_L32_003A4270(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    f32 left_x = *(f32 *)(pvars + 0x178) + D_L32_001DE9C4;
    f32 right_x = *(f32 *)(pvars + 0x180) - D_L32_001DE9C4;
    s32 mode;

    *(f32 *)(pvars + 0xE4) = *(f32 *)((u8 *)moby + 0x14);
    *(f32 *)(pvars + 0xE8) = *(f32 *)(pvars + 0x174);
    mode = *(s32 *)(pvars + 0xF4);
    if (mode == 0 || mode == 2 || mode == -1) {
        if (*(f32 *)((u8 *)moby + 0x10) < *(f32 *)(pvars + 0x178) + D_L32_001DE9C4 + D_L32_001DE930) {
            *(f32 *)(pvars + 0xE0) = right_x;
        } else if (*(f32 *)(pvars + 0x180) - D_L32_001DE9C4 - D_L32_001DE930 < *(f32 *)((u8 *)moby + 0x10)) {
            *(f32 *)(pvars + 0xE0) = left_x;
        } else {
            *(f32 *)(pvars + 0xE0) = *(s32 *)(pvars + 0x100) != 0 ? left_x : right_x;
        }
    } else if (mode == 1) {
        if (*(s32 *)(pvars + 0xFC) != 0) {
            *(f32 *)(pvars + 0xE0) = *(f32 *)D_1A4C60;
        } else {
            *(f32 *)(pvars + 0xE0) = *(f32 *)((u8 *)moby + 0x10) < *(f32 *)D_1A4C60 ? left_x : right_x;
        }
    }
}
/* localdecomp:end func_L32_003A4270 */

/* localdecomp:start func_L32_003A4360 */
extern f32 D_L32_001DE9C0;
extern f32 D_L32_001DE9C4;
extern f32 func_003824E0(f32, f32);

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003A4360;

/* Picks the x the boss walks to (pvars +0xE0), away from the hero: in mode 1 a random spot
   behind itself on the far side from him, otherwise the arena end opposite him. */
void func_L32_003A4360(void *moby) {
    u8 *self = moby;
    u8 *pvars = *(u8 **)(self + 0x68);
    f32 left_x = *(f32 *)(pvars + 0x178) + D_L32_001DE9C4;
    f32 right_x = *(f32 *)(pvars + 0x180) - D_L32_001DE9C4;
    f32 near_x;
    s32 mode;

    *(V_003A4360 *)(pvars + 0xE0) = *(V_003A4360 *)(self + 0x10);
    *(f32 *)(pvars + 0xE8) = *(f32 *)(pvars + 0x174);
    mode = *(s32 *)(pvars + 0xF4);
    if (mode == 1) {
        if (*(f32 *)(self + 0x10) < *(f32 *)D_1A4C60) {
            near_x = *(f32 *)(self + 0x10) - D_L32_001DE9C0;
            if (near_x < *(f32 *)(pvars + 0x178) + D_L32_001DE9C4) {
                near_x = *(f32 *)(pvars + 0x178) + D_L32_001DE9C4;
            }
            if (*(f32 *)(pvars + 0xE0) < left_x || near_x < *(f32 *)(pvars + 0xE0)) {
                *(f32 *)(pvars + 0xE0) = func_003824E0(left_x, near_x);
            }
        } else {
            near_x = *(f32 *)(self + 0x10) + D_L32_001DE9C0;
            if (*(f32 *)(pvars + 0x180) - D_L32_001DE9C4 < near_x) {
                near_x = *(f32 *)(pvars + 0x180) - D_L32_001DE9C4;
            }
            if (*(f32 *)(pvars + 0xE0) < near_x || right_x < *(f32 *)(pvars + 0xE0)) {
                *(f32 *)(pvars + 0xE0) = func_003824E0(near_x, right_x);
            }
        }
    } else if (mode == 2 || mode == 0 || mode == -1) {
        *(f32 *)(pvars + 0xE0) = *(f32 *)(self + 0x10) < *(f32 *)D_1A4C60 ? left_x : right_x;
    }
}
/* localdecomp:end func_L32_003A4360 */
