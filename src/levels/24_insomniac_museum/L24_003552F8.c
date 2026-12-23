#include "common.h"

/* localdecomp:start func_L24_003552F8 */
extern s32 func_0038CAD0(void *);
extern s32 func_0038CB00(void *);
extern void func_L01_00446BC8(u8 *, u8 *, s32, u8 *, f32);
extern void func_L01_00451DF8(u8 *, void *, s32, s32, f32);
extern void func_L01_004472C0(void *);
extern f32 func_L01_0040E548(void *, void *);
extern u8 D_L24_001E2200[];

/* Late part of the walker's frame: ticks its timers and frame counter, breaks a crate it has
   been touching for 26 frames or more (probably), and probes the ground when the moby is visible
   and within 24 units of a reference point, probably the camera. */
void func_L24_003552F8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *crate;

    func_0038CAD0(pvars + 0x2D0);
    func_0038CB00(pvars + 0x2D4);
    if (*(u16 *)(moby + 0x96) <= 0xFFFE) {
        *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
    }
    if (*(s32 *)(pvars + 0xF0) >= 0x1A) {
        crate = *(u8 **)(pvars + 0xF4);
        if (crate != 0) {
            if (*(s16 *)(crate + 0xAA) == 0x1F4) {
                func_L01_00446BC8(crate, moby, 0x10000, crate + 0x10, 10.0f);
            }
        }
    }
    func_L01_00451DF8(moby, pvars + 0x240, 2, 1, 2.5f);
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L24_001E2200, moby + 0x10) < 576.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x16;
        }
    }
}
/* localdecomp:end func_L24_003552F8 */
