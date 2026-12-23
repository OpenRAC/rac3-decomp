#include "common.h"


/* localdecomp:start func_L32_003A0AF8 */
extern f32 func_L03_0034B440(s32, s32, s32, f32, f32, f32);
extern void func_L03_0034B248(void *, void *);
extern void func_L32_003A25B0(void *, f32, f32);
extern void func_L32_003A2508(void *, f32, s32);
extern void func_L32_003A14C8(void *, s32);
extern s32 func_0038CAD0(void *);
extern s32 D_L32_001DE6EC;
extern f32 D_L32_001DE6D4;
extern f32 D_L32_001DE6C8;
extern f32 D_L32_001DE788;
extern f32 D_L32_001E2284[];
extern u8 D_L32_001E2280[];

/* Ring state 1 of the boss with six orbiting mobys: slows the ring's spin as the state timer
   (pvars +0x220) runs down, keeping the radius, zeroes the orbiters' mode value, updates one
   particle emitter, and returns to ring state 0 when the timer ends. */
void func_L32_003A0AF8(void *moby) {
    void *pvars;
    f32 spin_scale;
    f32 curve;

    pvars = *(void **)((u8 *)moby + 0x68);
    spin_scale = 1.0f;
    curve = func_L03_0034B440(1, 0, 0, (f32)*(s32 *)((u8 *)pvars + 0x220), (f32)D_L32_001DE6EC, spin_scale);
    spin_scale = spin_scale - curve;
    func_L32_003A25B0(moby, spin_scale * D_L32_001DE6D4, D_L32_001DE6C8);
    func_L32_003A2508(moby, 0.0f, 1);
    D_L32_001E2284[0] = D_L32_001DE788;
    func_L03_0034B248(D_L32_001E2280, moby);
    if (func_0038CAD0((u8 *)pvars + 0x220) != 0) {
        func_L32_003A14C8(moby, 0);
    }
}
/* localdecomp:end func_L32_003A0AF8 */
