#include "common.h"

/* declared by functions of L32_003A0228.c, which this file was cut from */
extern f32 func_L03_0034B440(s32, s32, s32, f32, f32, f32);
extern void func_L03_0034B248(void *, void *);
extern void func_L30_0034C8A8(void *, void *);
extern void func_L32_003A25B0(void *, f32, f32);
extern void func_L32_003A2508(void *, f32, s32);
extern void func_L32_003A14C8(void *, s32);
extern s32 func_0038CAD0(void *);
extern f32 D_L32_001DE6CC;
extern f32 D_L32_001DE6C8;
extern u8 D_L32_001E2240[];
extern u8 D_L32_001E2280[] __attribute__((section(".sdata")));

/* localdecomp:start func_L32_003A09F0 */
extern f32 func_L03_0034B440(s32, s32, s32, f32, f32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern void func_L03_0034B248(void *, void *);
extern void func_L30_0034C8A8(void *, void *);
extern void func_L32_003A25B0(void *, f32, f32);
extern void func_L32_003A2508(void *, f32, s32);
extern void func_L32_003A14C8(void *, s32);
extern s32 func_0038CAD0(void *);
extern s32 D_L32_001DE6E8;
extern f32 D_L32_001DE6CC;
extern f32 D_L32_001DE6D0;
extern f32 D_L32_001DE6C8;
extern f32 D_L32_001DE6C4;
extern f32 D_L32_001DE784;
extern f32 D_L32_001E2284[];
extern u8 D_L32_001E2280[];
extern u8 D_L32_001E2240[];

/* Updates the ring boss's particle emitter for the given moby. */
static __inline__ void emitter_003A09F0(void *moby) {
    func_L30_0034C8A8(D_L32_001E2240, moby);
}

/* Ring state 3: over the state timer, moves the ring's spin and radius towards the beam attack's
   settings, updates the emitters and then starts ring state 2. */
void func_L32_003A09F0(void *moby) {
    void *pvars;
    f32 one;
    f32 progress;
    f32 spin;

    pvars = *(void **)((u8 *)moby + 0x68);
    one = 1.0f;
    progress = func_L03_0034B440(1, 0, 0, (f32)*(s32 *)((u8 *)pvars + 0x220), (f32)D_L32_001DE6E8, one);
    spin = func_003C4088(D_L32_001DE6CC, D_L32_001DE6D0, progress);
    func_L32_003A25B0(moby, spin, func_003C4088(D_L32_001DE6C8, D_L32_001DE6C4, progress));
    func_L32_003A2508(moby, one, 2);
    D_L32_001E2284[0] = D_L32_001DE784;
    func_L03_0034B248(D_L32_001E2280, moby);
    emitter_003A09F0(moby);
    emitter_003A09F0(moby);
    if (func_0038CAD0((u8 *)pvars + 0x220) != 0) {
        func_L32_003A14C8(moby, 2);
    }
}
/* localdecomp:end func_L32_003A09F0 */
