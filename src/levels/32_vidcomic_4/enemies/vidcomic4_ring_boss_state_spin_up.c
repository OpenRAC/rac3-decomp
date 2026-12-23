#include "common.h"

/* localdecomp:start func_L32_003A05F0 */
/* follows func_L32_003A0AF8 (same file family) */
extern f32 func_L03_0034B440(s32, s32, s32, f32, f32, f32);
extern void func_L03_0034B248(void *, void *);
extern void func_L30_0034C8A8(void *, void *);
extern void func_L32_003A25B0(void *, f32, f32);
extern void func_L32_003A2508(void *, f32, s32);
extern void func_L32_003A14C8(void *, s32);
extern s32 func_0038CAD0(void *);
extern s32 D_L32_001DE6DC;
extern f32 D_L32_001DE6CC;
extern f32 D_L32_001DE6C8;
extern f32 D_L32_001DE780;
extern u8 D_L32_001E2240[];
extern u8 D_L32_001E2280[] __attribute__((section(".sdata")));

/* Ring state 0: spins the ring up as the state timer runs, keeps the orbiters in their spinning
   mode, updates two particle emitters and then goes to ring state 3. */
void func_L32_003A05F0(void *moby) {
    void *pvars;
    f32 spin_scale;

    pvars = *(void **)((u8 *)moby + 0x68);
    spin_scale = func_L03_0034B440(1, 0, 0, (f32)*(s32 *)((u8 *)pvars + 0x220), (f32)D_L32_001DE6DC, 1.0f);
    func_L32_003A25B0(moby, spin_scale * D_L32_001DE6CC, D_L32_001DE6C8);
    func_L32_003A2508(moby, spin_scale, 2);
    *(f32 *)(D_L32_001E2280 + 4) = D_L32_001DE780;
    func_L30_0034C8A8(D_L32_001E2240, moby);
    func_L03_0034B248(D_L32_001E2280, moby);
    if (func_0038CAD0((u8 *)pvars + 0x220) != 0) {
        func_L32_003A14C8(moby, 3);
    }
}
/* localdecomp:end func_L32_003A05F0 */
