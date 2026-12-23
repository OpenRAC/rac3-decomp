#include "common.h"

/* localdecomp:start func_L30_00345990 */
__asm__(".extern D_L30_001DF2C0, 16");
extern s32 D_L30_001DF2C0;
typedef int u128_00345990 __attribute__((mode(TI)));
extern s32 func_L05_00328FF8(u8 *);
extern void func_003A52A0(s32, s32, u8 *);
extern f32 func_L03_0034B148(s32, s32, f32);
extern void func_L30_00343798(u8 *, f32);

/* Update of a one-way platform on a clock: it travels from start to end (state 0x11), moves on
   the end point while shrinking to nothing (0x12), then grows back at the start (0x10).
   Collision is off while it is small. */
void func_L30_00345990(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 cycle_time;
    s32 fade_time;
    f32 progress;

    if (pvars[0x1B8] == 0 && func_L05_00328FF8(moby) && *(s16 *)(moby + 0xAA) == 0x1745) {
        func_003A52A0(0, 0, moby);
    }
    fade_time = *(s32 *)(pvars + 0x190);
    cycle_time = (D_L30_001DF2C0 + *(s32 *)(pvars + 0x188)) % (fade_time * 2 + *(s32 *)(pvars + 0x17C));
    if (cycle_time < *(s32 *)(pvars + 0x17C)) {
        moby[0x20] = 0x11;
        progress = 1.0f - func_L03_0034B148(cycle_time, *(s32 *)(pvars + 0x17C), 0.0f);
        *(f32 *)(pvars + 0x1A4) = 1.0f;
        *(f32 *)(pvars + 0x1A8) = 1.0f;
        *(f32 *)(pvars + 0x160) = progress;
        func_L30_00343798(moby, progress);
        if (*(s32 *)(pvars + 0x198) == 1) {
            *(s32 *)(pvars + 0x198) = 2;
        }
        if (*(s32 *)(pvars + 0x198) == 0) {
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
        return;
    }
    cycle_time -= *(s32 *)(pvars + 0x17C);
    if (cycle_time < fade_time) {
        moby[0x20] = 0x12;
        *(u128_00345990 *)(pvars + 0x130) = *(u128_00345990 *)(pvars + 0x150);
        progress = 1.0f - func_L03_0034B148(cycle_time, *(s32 *)(pvars + 0x190), 0.0f);
        *(f32 *)(pvars + 0x160) = progress;
        *(f32 *)(pvars + 0x1A4) = 1.0f - progress;
        *(f32 *)(pvars + 0x1A8) = 1.0f - progress;
        if (progress > 0.75f) {
            if (*(s32 *)(pvars + 0x198) == 2) {
                *(s32 *)(pvars + 0x198) = 1;
            }
            if (*(s32 *)(pvars + 0x198) == 0) {
                *(s32 *)(moby + 0x98) = 0;
            }
        }
        return;
    }
    moby[0x20] = 0x10;
    *(u128_00345990 *)(pvars + 0x130) = *(u128_00345990 *)(pvars + 0x140);
    *(f32 *)(pvars + 0x160) = 1.0f - func_L03_0034B148(cycle_time - fade_time, *(s32 *)(pvars + 0x190), 0.0f);
    *(f32 *)(pvars + 0x1A4) = *(f32 *)(pvars + 0x160);
    *(f32 *)(pvars + 0x1A8) = *(f32 *)(pvars + 0x160);
    if (*(f32 *)(pvars + 0x160) > 0.25f) {
        if (*(s32 *)(pvars + 0x198) == 1) {
            *(s32 *)(pvars + 0x198) = 2;
        }
        if (*(s32 *)(pvars + 0x198) == 0) {
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
    }
}
/* localdecomp:end func_L30_00345990 */

/* localdecomp:start func_L30_00345B68 */
extern s32 func_L05_00328FF8(u8 *);
extern void func_003A52A0(s32, s32, u8 *);
/* For a class 0x1745 platform in state 0x13, plays sound 0 on the first frame the hero stands on
   it. */
void func_L30_00345B68(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    if (moby[32] == 19 && pvars[440] == 0 && func_L05_00328FF8(moby) && *(s16 *)(moby + 170) == 5957) {
        func_003A52A0(0, 0, moby);
    }
}
/* localdecomp:end func_L30_00345B68 */
