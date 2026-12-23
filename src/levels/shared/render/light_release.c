#include "common.h"


/* localdecomp:start func_L30_0034DAC0 */
extern void func_L01_00424D88(s32);

/* Frees the light held by a handle, if any, and sets the handle to -1. */
void func_L30_0034DAC0(s32 *light_handle) {
    if (*light_handle != -1) {
        func_L01_00424D88(*light_handle);
        *light_handle = -1;
    }
}
/* localdecomp:end func_L30_0034DAC0 */

LINKER_REMNANT("asm/levels", func_L30_0034DB08);

/* localdecomp:start func_L30_0034DB30 */
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
extern f32 D_001A4C60[];
extern f32 D_L30_001DD4B8;
extern s32 func_003D3CB0(Vec4 *, Vec4 *, s32, u8 *, s32);
/* Casts a line to the moby from just to the hero's side of it on the x axis, and returns 1 when
   something is in the way. */
s32 func_L30_0034DB30(u8 *moby) {
    Vec4 from;
    f32 hero_x = D_001A4C60[0];
    from.q = ((Vec4 *)(moby + 16))->q;
    if (hero_x < ((Vec4 *)(moby + 16))->f[0]) {
        from.f[0] = hero_x - D_L30_001DD4B8;
    } else {
        from.f[0] = hero_x + D_L30_001DD4B8;
    }
    return func_003D3CB0(&from, (Vec4 *)(moby + 16), 2, moby, 0) != 0;
}
/* localdecomp:end func_L30_0034DB30 */

/* localdecomp:start func_L30_0034DBA0 */
extern s32 func_00382498(s32, s32);

/* Returns a random color with each of its four bytes chosen between the matching bytes of two
   colors. */
s32 func_L30_0034DBA0(s32 color_a, s32 color_b) {
    s32 a0 = (color_a >> 24) & 0xFF;
    s32 a1 = (color_a >> 16) & 0xFF;
    s32 a2 = (color_a >> 8) & 0xFF;
    s32 a3 = color_a & 0xFF;
    s32 b0 = (color_b >> 24) & 0xFF;
    s32 b1 = (color_b >> 16) & 0xFF;
    s32 b2 = (color_b >> 8) & 0xFF;
    s32 b3 = color_b & 0xFF;
    s32 c0 = func_00382498(a0, b0);
    s32 c1 = func_00382498(a1, b1);
    s32 c2 = func_00382498(a2, b2);
    s32 c3 = func_00382498(a3, b3);
    return (c0 << 24) | (c1 << 16) | (c2 << 8) | c3;
}
/* localdecomp:end func_L30_0034DBA0 */
