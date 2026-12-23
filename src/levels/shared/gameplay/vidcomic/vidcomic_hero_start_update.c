#include "common.h"

/* localdecomp:start func_L30_0031AC60 */
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;

extern u8 D_001A4BE0[];
extern s32 D_L30_001DF71C;

extern void func_L30_003C2D80(Vec4 *a, Vec4 *b, u8 *moby, f32 f);
extern void func_L30_004BB3E0(s32 a, s32 b, u8 *moby);
extern void func_L01_004450F0(u8 *moby, s32 a, s32 b);

/* Update function that acts once, in state 0: calls func_L30_003C2D80 with the up and Y axes and
   a value of 15, starts sound or event 154 (mode 5), records the moby numbered by pvars[0] in
   the hero data at +0x1B00, and moves to state 1. */
void func_L30_0031AC60(u8 *moby) {
    Vec4 up_axis;
    Vec4 y_axis;
    s32 *pvars = *(s32 **)(moby + 104);
    u8 *base;
    if (moby[32] != 0) {
        return;
    }
    up_axis.q = 0;
    y_axis.q = 0;
    up_axis.f[2] = 1.0f;
    up_axis.f[3] = 1.0f;
    y_axis.f[1] = 1.0f;
    y_axis.f[3] = 1.0f;
    func_L30_003C2D80(&up_axis, &y_axis, moby, 15.0f);
    func_L30_004BB3E0(5, 154, moby);
    base = D_001A4BE0;
    *(s32 *)(base + 6912) = D_L30_001DF71C + (pvars[0] << 8);
    *(s32 *)(base + 6916) = 0;
    *(s32 *)(base + 6920) = 0;
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L30_0031AC60 */
