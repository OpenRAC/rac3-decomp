#include "common.h"


/* localdecomp:start func_L02_003A5030 */
extern s32 func_0038CAD0(void *);
extern s32 func_0038CB00(void *);
extern void func_L01_00451DF8(void *, void *, s32, s32, f32);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern void func_L01_0044EAE0(void *, void *, void *, f32, f32, f32);
extern void func_L02_003A3898(void *, void *, f32);
extern u8 D_L02_001E1300[];
extern f32 D_L02_001DDD24, D_L02_001DDD28;
__asm__(".extern D_L02_001DDD24, 4");
__asm__(".extern D_L02_001DDD28, 4");

/* End-of-frame upkeep for the flying enemy: ticks its two timers and state frame counter,
   updates a joint layer, probes the ground when it is drawn and within 24 units of
   D_L02_001E1300, bobs it and banks it into its motion. */
void func_L02_003A5030(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0x68);
    u16 state_frames;

    func_0038CAD0(vars + 0x2D0);
    func_0038CB00(vars + 0x2D4);
    state_frames = *(u16 *)(moby + 0x96);
    if (state_frames <= 0xFFFEu) {
        *(u16 *)(moby + 0x96) = state_frames + 1;
    }
    func_L01_00451DF8(moby, vars + 0x240, 1, 1, 2.5f);
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L02_001E1300, moby + 0x10) < 576.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x16;
        }
    }
    func_L01_0044EAE0(moby, vars + 0x308, vars + 0x30C, D_L02_001DDD24, D_L02_001DDD28 * 0.017453292f * 0.020000001f, -1.0f);
    func_L02_003A3898(moby, vars + 0x110, *(f32 *)(vars + 0x124));
}
/* localdecomp:end func_L02_003A5030 */
