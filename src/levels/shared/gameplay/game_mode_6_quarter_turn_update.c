#include "common.h"

/* localdecomp:start func_L03_0039D7F8 */
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_003C3BE8(f32, f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern s32 D_001D6694;

/* Turns the moby's rotation at +0xF4 by up to -90 degrees, with an eased motion, while the game
   is in mode 6, and back again afterwards. pvars +0 is the progress (0 to 1) and +8 the starting
   angle. */
void func_L03_0039D7F8(u8 *moby) {
    f32 *pvars = *(f32 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        pvars[0] = 0.0f;
        pvars[2] = *(f32 *)(moby + 0xF4);
        func_L01_004450F0(moby, 1, -1);
    }
    switch (moby[0x20]) {
    case 1:
        if (D_001D6694 == 6) {
            func_L01_004450F0(moby, 2, -1);
        }
        return;
    case 2:
        pvars[0] += 0.012f;
        if (pvars[0] >= 1.0f) {
            pvars[0] = 1.0f;
            func_L01_004450F0(moby, 3, -1);
        } else if (D_001D6694 != 6) {
            func_L01_004450F0(moby, 4, -1);
        }
        *(f32 *)(moby + 0xF4) = func_0038DAB8(pvars[2], func_003C3BE8(0.0f, -1.5707964f, pvars[0]));
        break;
    case 3:
        if (D_001D6694 != 6) {
            func_L01_004450F0(moby, 4, -1);
        }
        return;
    case 4:
        pvars[0] -= 0.012f;
        if (pvars[0] <= 0.0f) {
            pvars[0] = 0.0f;
            func_L01_004450F0(moby, 1, -1);
        } else if (D_001D6694 == 6) {
            func_L01_004450F0(moby, 2, -1);
        }
        *(f32 *)(moby + 0xF4) = func_0038DAB8(pvars[2], func_003C3BE8(0.0f, -1.5707964f, pvars[0]));
        break;
    }
}
/* localdecomp:end func_L03_0039D7F8 */
