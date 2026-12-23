#include "common.h"

/* localdecomp:start func_L03_003B11C8 */
typedef struct {
    u8 p0[0x11C];
    s32 f11C;
    u8 p120[8];
    s32 f128;
} S_L03_003B11C8;

extern s32 D_L03_001D6694;
__asm__(".extern D_L03_001D6694, 16");
extern s32 D_00142C40[];
__asm__(".extern D_00142C40, 16");
extern u8 D_00142CBE[];
__asm__(".extern D_00142CBE, 16");
extern s32 func_L01_004BA800();
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C2880(void *);
extern s32 func_0038CAD0(void *);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern s32 func_L01_004561B8(void *);
extern s32 func_00382498(s32, s32);
extern void func_L03_003B1520(void *);
extern void func_L03_003B18E0(void *);

/* Update for a second ship character: hidden in mode 2 or during cutscenes, removed on state 0
   unless a progress flag is set. Plays random idle and gesture animations, then turns its head
   and runs func_L03_003B18E0. */
void func_L03_003B11C8(u8 *moby) {
    S_L03_003B11C8 *pvars = *(S_L03_003B11C8 **)(moby + 0x68);
    s32 anim;
    unsigned long word;

    if (D_L03_001D6694 == 2) {
        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) |= 1;
        return;
    }
    if (func_L01_004BA800() == 0) {
        word = D_00142C40[0];
        if (((word >> 1) & 1) == 0) {
            moby[0x31] = 1;
            *(u16 *)(moby + 0x34) &= 0xFFFE;
        }
    }
    switch (moby[0x20]) {
    case 0:
        if (D_00142CBE[0] != 0) {
            *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.25f;
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
            func_L01_004450F0(moby, 1, -1);
        } else {
            func_003C2880(moby);
            return;
        }
    case 1:
        if (func_0038CAD0(&pvars->f11C) != 0) {
            pvars->f11C = (func_003824E0(1200.0f, 2400.0f) * 5.0f + 2.0f) / 6.0f;
            anim = func_00382468(3) == 0;
            if (moby[0x43] != anim) {
                func_003C3A10(moby, anim, 0, 8);
            }
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        if ((moby[0x60] & 2) != 0) {
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby) != 0) {
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
            pvars->f128 = (func_00382498(600, 800) * 5 + 2) / 6;
        }
        if (func_0038CAD0(&pvars->f128) != 0) {
            pvars->f128 = (func_00382498(600, 800) * 5 + 2) / 6;
            if (moby[0x43] != 1) {
                func_003C3A10(moby, 1, 0, 0x11);
            }
        }
        if ((moby[0x60] & 2) != 0) {
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 0x11);
            }
        }
        break;
    case 5:
        if (func_L01_004561B8(moby) != 0) {
            if (moby[0x43] != 2) {
                func_003C3A10(moby, 2, 0, 8);
            }
        }
        break;
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            if (moby[0x43] != 3) {
                func_003C3A10(moby, 3, 0, 8);
            }
        }
        break;
    case 6:
        if (func_L01_004561B8(moby) != 0) {
            if (moby[0x43] != 4) {
                func_003C3A10(moby, 4, 0, 8);
            }
        }
        break;
    }
    func_L03_003B1520(moby);
    func_L03_003B18E0(moby);
}
/* localdecomp:end func_L03_003B11C8 */
