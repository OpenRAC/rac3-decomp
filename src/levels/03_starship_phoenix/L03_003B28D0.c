#include "common.h"

/* localdecomp:start func_L03_003B28D0 */
typedef struct S_003B28D0 { char pad[0x128]; s32 fidget_frames; s32 f12C; } S_003B28D0;
typedef struct O_003B28D0 { char p0[0x20]; u8 k20; char p1[0x10]; u8 k31; char p2[2]; u16 f34; char p3[0x0D]; u8 k43; char p4[0x1C]; u8 k60; char p5[7]; S_003B28D0 *p68; } O_003B28D0;
extern u8 D_00142CBE[];
__asm__(".extern D_00142CBE, 16");
extern s32 D_L03_001D6694;
__asm__(".extern D_L03_001D6694, 16");

void func_L03_003B2B30(O_003B28D0 *);

/* Update for a further ship character: removed on state 0 unless pvars+0x12C or a progress flag
   is set. Plays idle, fidget and gesture animations; hidden in mode 2, otherwise shown outside
   cutscenes and kept attached to its parent. */
void func_L03_003B28D0(O_003B28D0 *moby) {
    S_003B28D0 *pvars = moby->p68;
    switch (moby->k20) {
    case 0:
        if (pvars->f12C != 0 || D_00142CBE[0] == 0) {
            if (moby->k43 != 1) func_003C3A10(moby, 1, 0, 8);
            func_L01_004450F0(moby, 2, -1);
        } else {
            func_003C2880(moby);
            return;
        }
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            if (moby->k43 != 1) func_003C3A10(moby, 1, 0, 8);
            pvars->fidget_frames = (func_00382498(0x226, 0x352) * 5 + 2) / 6;
        }
        if (func_0038CAD0(&pvars->fidget_frames) != 0) {
            pvars->fidget_frames = (func_00382498(0x226, 0x352) * 5 + 2) / 6;
            if (moby->k43 != 2) {
                func_003C3A10(moby, 2, 0, 0x11);
            }
        } else if ((moby->k60 & 2) && moby->k43 != 1) {
            func_003C3A10(moby, 1, 0, 0x11);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby) != 0 && moby->k43 != 3) {
            func_003C3A10(moby, 3, 0, 8);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby) != 0 && moby->k43 != 4) {
            func_003C3A10(moby, 4, 0, 8);
        }
        break;
    case 5:
        if (func_L01_004561B8(moby) != 0 && moby->k43 != 5) func_003C3A10(moby, 5, 0, 8);
        break;
    }
    if (D_L03_001D6694 == 2) {
        moby->k31 = 0;
        moby->f34 |= 1;
    } else {
        if (func_L01_004BA800() == 0) {
            moby->k31 = 1;
            moby->f34 &= 0xFFFE;
        }
        func_L03_003B2B30(moby);
    }
}
/* localdecomp:end func_L03_003B28D0 */
