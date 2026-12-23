#include "common.h"

/* localdecomp:start func_L02_003516C8 */
extern s32 func_0038CAD0(void *);
extern s32 func_0038CB00(void *);
extern void func_L01_00451DF8(void *, void *, s32, s32, f32);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern u8 D_L02_001E1300[];

/* End of frame for the Swamp Monster: counts down two timers, counts frames in the state, drives
   a joint spring and probes the ground when it is within 24 units of the camera. */
void func_L02_003516C8(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    u16 frames;

    func_0038CAD0(pvars + 0x2D0);
    func_0038CB00(pvars + 0x2D4);
    frames = *(u16 *)(moby + 0x96);
    if (frames <= 0xFFFEu) {
        *(u16 *)(moby + 0x96) = frames + 1;
    }
    func_L01_00451DF8(moby, pvars + 0x240, 3, 1, 2.5f);
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L02_001E1300, moby + 0x10) < 576.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x16;
        }
    }
}
/* localdecomp:end func_L02_003516C8 */
