#include "common.h"

/* localdecomp:start func_L13_003C66C8 */
/* PAL version of the NTSC-U draft of func_L13_003C4500 (nonmatching/levels/func_L13_003C66C8.c) */
typedef int u128_003C66C8 __attribute__((mode(TI)));

extern u128_003C66C8 D_L13_001DEBD0[];
extern u8 D_L13_001D66E0[] __attribute__((section(".sdata")));
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);

/* Particle emitter: every 25 to 75 frames sprays a puff from one of two offsets, chosen at
   random. The timer at 0x96 counts down in between. */
void func_L13_003C66C8(u8 *moby) {
    f32 spray_velocity[4] __attribute__((aligned(16)));
    u128_003C66C8 offsets[2];
    u16 frames_left;
    f32 spray_scale;

    frames_left = *(u16 *)(moby + 0x96);
    if (frames_left == 0) {
        offsets[0] = D_L13_001DEBD0[0];
        offsets[1] = D_L13_001DEBD0[1];
        *(u16 *)(moby + 0x96) = func_00382498(25, 75);
        spray_scale = 0.07000001f;
        func_0038CE20(spray_velocity, D_L13_001D66E0, spray_scale);
        func_L02_003E2E38(moby, &offsets[func_00382468(2)], 3.0f, spray_velocity, 10, 0, spray_scale, 1.0f, 10.0f, 1.0f, 0);
    } else {
        *(u16 *)(moby + 0x96) = frames_left - 1;
    }
}
/* localdecomp:end func_L13_003C66C8 */
