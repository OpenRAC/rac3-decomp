#include "common.h"

/* localdecomp:start func_L08_003A0D90 */
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern void func_L01_00404808(void *, void *);
extern void func_L08_003A16C8(void);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(f32, s32, s32);
extern void func_0038CAD0(void *);
extern u8 D_L08_001E1D40[];
__asm__(".extern D_L08_001E1D40, 16");

/* Per-frame visuals of the small splitting enemy: queues its draw callback and ground probe when
   visible, pulses its glow color and ticks its timers. */
void func_L08_003A0D90(void *moby) {
    u8 *pvars;
    f32 distance_sq;
    f32 phase;
    u16 frames;

    pvars = *(u8 **)((u8 *)moby + 0x68);
    if (*(u8 *)((u8 *)moby + 0x31) != 0) {
        distance_sq = func_L01_0040E548(D_L08_001E1D40, (u8 *)moby + 0x10);
        if (distance_sq < 1024.0f) {
            func_L01_004472C0(moby);
            *(u8 *)((u8 *)moby + 0x6F) = 30;
        }
        if (*(u8 *)((u8 *)moby + 0x31) != 0) {
            func_L01_00404808((void *) func_L08_003A16C8, moby);
        }
    }
    phase = func_0038DAB8(*(f32 *)(pvars + 0x1D0), 0.139626354f);
    *(f32 *)(pvars + 0x1D0) = phase;
    phase = func_0038D0B0(phase);
    *(s32 *)((u8 *)moby + 0x78) = func_0038DBD8((phase + 1.0f) * 0.5f, 0x8000B0B0, 0x80004040);
    func_0038CAD0(pvars + 0x190);
    frames = *(u16 *)((u8 *)moby + 0x96);
    if (frames < 0xFFFF) {
        *(u16 *)((u8 *)moby + 0x96) = frames + 1;
    }
}
/* localdecomp:end func_L08_003A0D90 */
