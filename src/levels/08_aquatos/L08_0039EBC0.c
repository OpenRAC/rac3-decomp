#include "common.h"

/* localdecomp:start func_L08_0039EBC0 */
extern s32 func_0038CAD0(void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern void func_L01_00404808(void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_L08_0039F4E8(void *);
extern u8 D_L08_001E1D40[];
__asm__(".extern D_L08_001E1D40, 16");

/* Per-frame visuals of the medium splitting enemy: ticks its timers, queues its draw callback
   and ground probe when visible and pulses its glow color. */
void func_L08_0039EBC0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 phase;

    func_0038CAD0(pvars + 0x190);
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L08_001E1D40, moby + 0x10) < 1024.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 30;
        }
        if (moby[0x31] != 0) {
            func_L01_00404808(func_L08_0039F4E8, moby);
        }
    }
    phase = func_0038DAB8(*(f32 *)(pvars + 0x1D0), 0.13962635f);
    *(f32 *)(pvars + 0x1D0) = phase;
    *(s32 *)(moby + 0x78) = func_0038DBD8(0x8000B0B0, 0x80004040, (func_0038D0B0(phase) + 1.0f) * 0.5f);
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        *(u16 *)(moby + 0x96) += 1;
    }
}
/* localdecomp:end func_L08_0039EBC0 */
