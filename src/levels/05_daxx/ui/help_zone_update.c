#include "common.h"

/* localdecomp:start func_L05_00332598 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_332598;
extern u8 D_001A4BE0[];
extern u8 D_001A4C60[];
extern u8 D_001A7C10[];
extern s32 D_001D4C38_sda;
__asm__(".extern D_001D4C38_sda, 4");
extern s32 func_L01_004450F0(u8 *, s32, s32);
extern s32 func_00382380(u8 *, s32, s32);
extern s32 func_L01_0041A5B0(s32, s32);
extern s32 func_L02_003E6F38(f32, f32, f32);

/* Update of a help message trigger. When the hero is in the cuboid at pvars+0, it asks for help
   message 0xB7D, unless that was shown in the last 3000 frames or at least five times. After
   showing it, it waits until a counter of frames in which the hero moved passes 6000 before
   arming again. */
void func_L05_00332598(u8 *self) {
    u8 state;
    u8 *help_record;
    u8 *hero;
    if (*(u8 **)(self + 0x68) == 0) {
        return;
    }
    state = self[0x20];
    if (state == 0) {
        /* +0xF0 and +0x96 serve as scratch storage here: the hero's last position and the
           movement counter. */
        *(u16 *)(self + 0x34) |= 0x100;
        self[0x30] = 0xFF;
        *(V4_332598 *)(self + 0xF0) = *(V4_332598 *)D_001A4C60;
        func_L01_004450F0(self, 1, -1);
    } else if (state == 1) {
        if (func_00382380(D_001A4C60, *(s32 *)*(u8 **)(self + 0x68), 0) == 0) {
            goto tail;
        }
        help_record = D_001A7C10;
        if (*(u16 *)(help_record + 0x60) == 0) {
            goto l670;
        }
        if ((u32)((D_001D4C38_sda * 5 + 2) / 6 - *(s32 *)(help_record + 0x64)) < 0xBB9) {
            goto tail;
        }
        if (*(u16 *)(help_record + 0x60) >= 5) {
            goto tail;
        }
l670:
        if (func_L01_0041A5B0(0xB7D, 0x20) == 0) {
            goto tail;
        }
        func_L01_004450F0(self, 2, -1);
    } else if (state == 2) {
        f32 tolerance = 0.01f;
        hero = D_001A4BE0;
        self[0x95] = 1;
        if (func_L02_003E6F38(*(f32 *)(hero + 0x80), *(f32 *)(self + 0xF0), tolerance)) {
            /* A still hero cancels the increment made at the end of the frame. */
            if (func_L02_003E6F38(*(f32 *)(hero + 0x84), *(f32 *)(self + 0xF4), tolerance)) {
                if (func_L02_003E6F38(*(f32 *)(hero + 0x88), *(f32 *)(self + 0xF8), tolerance)) {
                    if (*(u16 *)(self + 0x96) != 0) {
                        *(u16 *)(self + 0x96) = *(u16 *)(self + 0x96) - 1;
                    }
                }
            }
        }
        if (*(u16 *)(self + 0x96) >= 0x1771) {
            func_L01_004450F0(self, 1, -1);
        }
    }
tail:
    *(V4_332598 *)(self + 0xF0) = *(V4_332598 *)D_001A4C60;
    *(u16 *)(self + 0x96) = *(u16 *)(self + 0x96) + 1;
}
/* localdecomp:end func_L05_00332598 */
