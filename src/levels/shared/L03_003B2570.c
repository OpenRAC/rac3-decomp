#include "common.h"

/* localdecomp:start func_L03_003B2570 */
typedef struct {
    u8 p0[0x128];
    s32 fidget_timer;
} S_003B2570;

extern s32 D_L03_001D6694;
extern u8 D_00142CBE[];
__asm__(".extern D_00142CBE, 16");
extern u8 D_00142CC2[];
__asm__(".extern D_00142CC2, 16");
extern s32 func_L01_004BA800();
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C2880(void *);
extern s32 func_0038CAD0(void *);
extern s32 func_L01_004561B8(void *);
extern s32 func_00382498(s32, s32);
extern void func_L03_003B27D0_003B2570(void *);

/* Update of an animated character present only once item 0x1E is owned: plays the sequence for
   each state with an occasional idle fidget and hides during cutscenes. */
void func_L03_003B2570(u8 *moby) {
    S_003B2570 *vars = *(S_003B2570 **)(moby + 0x68);

    switch (moby[0x20]) {
    case 0:
        if (D_00142CBE[0] != 0) {
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
            func_L01_004450F0(moby, 3, -1);
        } else {
            func_003C2880(moby);
            return;
        }
    case 3:
        if (func_L01_004561B8(moby) != 0) {
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
            vars->fidget_timer = (func_00382498(0x226, 0x352) * 5 + 2) / 6;
        }
        if (func_0038CAD0(&vars->fidget_timer) != 0) {
            vars->fidget_timer = (func_00382498(0x226, 0x352) * 5 + 2) / 6;
            if (moby[0x43] != 1) {
                func_003C3A10(moby, 1, 0, 0x11);
            }
        } else if ((moby[0x60] & 2) != 0) {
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
    if (D_L03_001D6694 == 2) {
        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) |= 1;
        return;
    }
    if (func_L01_004BA800() == 0 && D_00142CC2[0] == 0) {
        moby[0x31] = 1;
        *(u16 *)(moby + 0x34) &= 0xFFFE;
    }
    func_L03_003B27D0_003B2570(moby);
}
/* localdecomp:end func_L03_003B2570 */
