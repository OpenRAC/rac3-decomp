#include "common.h"

/* localdecomp:start func_L11_003AB590 */
extern void func_0038CAD0(void *);
extern void func_0038CB00(void *);
extern void func_L01_00451DF8(u8 *, void *, s32, s32, f32);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(u8 *);
extern u8 D_L11_001E1780[];

/* Moby update: ticks the two timers at pvar +0x2D0 and +0x2D4, counts frames at moby +0x96 and
   drives the joint layer at pvar +0x240 towards scale 2.5. While the moby is drawn and within 32
   units of the camera it also probes the ground under it. */
void func_L11_003AB590(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0x68);
    u16 frames;

    func_0038CAD0(vars + 0x2D0);
    func_0038CB00(vars + 0x2D4);
    frames = *(u16 *)(moby + 0x96);
    if (frames <= 0xFFFEu) {
        *(u16 *)(moby + 0x96) = frames + 1;
    }
    func_L01_00451DF8(moby, vars + 0x240, 1, 1, 2.5f);
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L11_001E1780, moby + 0x10) < 1024.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 30;
        }
    }
}
/* localdecomp:end func_L11_003AB590 */
