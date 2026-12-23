#include "common.h"

/* localdecomp:start func_L09_003EA810 */
extern s32 D_L09_001F2EC0[];
extern void func_L01_004450F0(void *, s32, s32);

/* On the lift's first frame records its base height and picks the starting state from its
   variant (pvars+0x76) and the current level chunk, placing it 10 units above or below the base
   where needed. */
void func_L09_003EA810(u8 *moby) {
    u8 *pvars;
    if (moby[0x20] != 0) return;
    pvars = *(u8 **)(moby + 0x68);
    moby[0x30] = 0xFF;
    *(f32 *)(pvars + 0x7C) = *(f32 *)(moby + 0x18);
    if (*(s16 *)(pvars + 0x76) == 0) {
        s32 chunk = D_L09_001F2EC0[0];
        if (chunk == 0 || chunk == 2) {
            func_L01_004450F0(moby, 1, -1);
        } else {
            *(f32 *)(moby + 0x18) += 10.0f;
            func_L01_004450F0(moby, 3, -1);
        }
    } else {
        if (D_L09_001F2EC0[0] == 1) {
            func_L01_004450F0(moby, 7, -1);
        } else {
            *(f32 *)(moby + 0x18) -= 10.0f;
            func_L01_004450F0(moby, 5, -1);
        }
    }
}
/* localdecomp:end func_L09_003EA810 */
