#include "common.h"

/* localdecomp:start func_L39_00554888 */
extern f32 func_0038DAB8(f32, f32);
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);
extern f32 func_L39_005B44C8(void);

/* Draw callback of the deployable in flight: advances a spin angle and draws seven billboards
   around it at different rates and colors. */
void func_L39_00554888(u8 *moby) {
    u8 *pvars;
    u8 *pos;
    if (moby != 0 && moby[0x20] != 0xFE && moby[0x20] != 0xFD) {
        pvars = *(u8 **)(moby + 0x68);
        if (pvars != 0) {
            *(f32 *)(pvars + 0x10) = func_0038DAB8(*(f32 *)(pvars + 0x10), 0.017453292f);
            pos = moby + 0x10;
            func_003D9508(pos, 0x39, 0x40505050, 1, 0.5f, 0.08f,
                          func_0038DAB8(*(f32 *)(pvars + 0x10) * 2.5f, 0.0f));
            func_003D9508(pos, 0x2A, 0x207F2040, 1, 0.5f, 0.08f,
                          func_0038DAB8(-*(f32 *)(pvars + 0x10) * 1.5f, 0.0f));
            func_003D9508(pos, 0x2C, 0x207F2040, 1, 0.5f, 0.08f,
                          func_0038DAB8(*(f32 *)(pvars + 0x10), 0.0f));
            func_003D9508(pos, 0x31, 0x20FF7F00, 1, 0.36f, 0.08f, *(f32 *)(pvars + 0x10) * 0.5f);
            func_003D9508(pos, 0x31, 0x20FF7F, 1, 0.36f, 0.08f, *(f32 *)(pvars + 0x10) * -0.5f);
            func_003D9508(pos, 0x2F, 0x507F7F7F, 1, 0.11f, 0.08f, func_L39_005B44C8());
        }
    }
}
/* localdecomp:end func_L39_00554888 */
