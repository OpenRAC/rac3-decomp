#include "common.h"
#include "vu0.h"

typedef struct {
    u8 p0[0xE];
    u8 b14;
} T_44F090;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
} E_0044F2E8;
typedef int s128_44FB80 __attribute__((mode(TI)));
typedef union {
    s128_44FB80 q;
    f32 f[4];
} Vec_0044FB80;

/* localdecomp:start func_L01_00451A68 */
typedef struct {
    f32 v[4][4];
    s32 c40, c44, c48, c4C;
    s32 x50, x54, x58;
    f32 x5C, x60;
    s32 x64;
    f32 x68, x6C;
    long x70, x78, x80, x88;
    f32 axis[4];
    f32 m[4][4];
    f32 e[4];
} Q_451A68;

extern vu0_v4 D_L01_001E29C0;
extern u8 D_L01_001D7C50[8];
__asm__(".extern D_L01_001D7C50, 8");
extern long func_00389598(s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern void func_003D2DA0(void *, s32, s32);

/* Draws a camera-facing quad at each of n points, each in its own color. sa scales the corners
   and sb moves the quad towards the camera. */
void func_L01_00451A68(s32 count, vu0_q *points, s32 *colors, f32 size, f32 camera_offset) {
    Q_451A68 quad;
    s32 i;
    s32 k;
    s32 color;
    s32 c;
    f32 *t;
    f32 *p;

    *(vu0_q *)quad.axis = 0;
    quad.axis[2] = 1.0f;
    quad.axis[3] = 1.0f;
    quad.x78 = func_00389598(11);
    color = colors[0];
    quad.x88 = 0x8000000048L;
    quad.x80 = 0xFF9000000260L;
    quad.x70 = 5;
    quad.x50 = 0;
    quad.x54 = 0;
    quad.x58 = 0;
    quad.x5C = 1.0f;
    quad.x60 = 1.0f;
    quad.x64 = 0;
    quad.x68 = 1.0f;
    quad.x6C = 1.0f;
    quad.c4C = color;
    quad.c48 = color;
    quad.c44 = color;
    quad.c40 = color;
    for (i = 0; i < count; i++) {
        *(vu0_q *)quad.m[3] = points[i];
        vec_sub_ab(quad.m[0], &D_L01_001E29C0, quad.m[3]);
        func_0038CF68(quad.m[0], quad.m[0], 1.0f);
        func_0038CE90(quad.m[1], quad.m[0], quad.axis);
        func_0038CF68(quad.m[1], quad.m[1], 1.0f);
        func_0038CE90(quad.m[2], quad.m[1], quad.m[0]);
        func_0038CE20(quad.e, quad.m[0], camera_offset);
        vec_add_ab(quad.m[3], quad.m[3], quad.e);
        c = colors[i];
        if (c != color) {
            quad.c4C = c;
            quad.c48 = c;
            quad.c44 = c;
            quad.c40 = c;
            color = c;
        }
        t = (f32 *)D_L01_001D7C50;
        p = quad.v[0];
        for (k = 3; k >= 0; k--) {
            func_0038CE20(p, t, size);
            t += 4;
            func_0038D028(p, p, quad.m[0]);
            p += 4;
        }
        func_003D2DA0(&quad, 0, 0);
    }
}
/* localdecomp:end func_L01_00451A68 */

/* localdecomp:start func_L01_00451C98 */
/* m2c3 */
f32 func_L01_00451C98_00451C98(s32 arg0, s32 arg1) __asm__("func_L01_00451C98");
/* Returns the angle, from -pi to pi, of item arg0 in a ring of arg1 items. */
f32 func_L01_00451C98_00451C98(s32 index, s32 count) {
    return ((2.0f * (f32) (index % count) * 3.1415927f) / (f32) count) - 3.1415927f;
}
/* localdecomp:end func_L01_00451C98 */

/* localdecomp:start func_L01_00451CD8 */
extern f32 func_L01_00451C98(void *, void *);
extern f32 func_0038D0B0(f32);
extern void func_0038DBD8(void *, void *, f32);

/* Blends two colors by the sine of the item's ring angle, so a row of items shows a gradient. */
void func_L01_00451CD8(void *index, void *count, void *color_a, void *color_b) {
    f32 wave = func_0038D0B0(func_L01_00451C98(index, count));
    func_0038DBD8(color_a, color_b, wave * 0.5f + 0.5f);
}
/* localdecomp:end func_L01_00451CD8 */

LINKER_REMNANT("asm/levels", func_L01_00451D30);

/* localdecomp:start func_L01_00451D38 */
extern void func_0038DBD8(void *, void *, f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);

/* Returns the blend of two colors by sin(phase) / 2 + 0.5 and advances the phase by step. */
void func_L01_00451D38(f32 *phase, s32 color_a, s32 color_b, f32 step) {
    f32 t;

    t = func_0038D0B0(*phase) * 0.5f + 0.5f;
    *phase = func_0038DAB8(*phase, step);
    ((void (*)(s32, s32, f32))func_0038DBD8)(color_a, color_b, t);
}
/* localdecomp:end func_L01_00451D38 */

/* localdecomp:start func_L01_00451DB8 */
extern void func_L01_00451D38(f32 *a, s32 b, s32 c, f32 step);

/* Advances the phase and sets the moby's color (+0x78) to the pulsing blend of the two colors. */
void func_L01_00451DB8(u8 *moby, s32 phase, s32 color_a, s32 color_b) {
    *(s32 *)(moby + 120) = ((s32 (*)(s32 phase, s32 color_a, s32 color_b))func_L01_00451D38)(phase, color_a, color_b);
}
/* localdecomp:end func_L01_00451DB8 */

LINKER_REMNANT("asm/levels", func_L01_00451DF0);

/* localdecomp:start func_L01_00451DF8 */
extern u8 D_001D5473 __attribute__((section(".sdata")));
extern void func_L01_0044E850(void *a0, void *a1, int a2, float f12, float f13);

/* from rac2-decomp's func_002B0990 */
void func_L01_00451DF8(void *moby, float *layer, float scale, int point, int drive)
{
    if (D_001D5473 != 0) {
        layer[28] = scale;
    } else {
        layer[28] = 1.0f;
    }
    if (drive != 0) {
        if (layer[28] != layer[8]) {
            func_L01_0044E850(moby, layer, point, 0.0432f, 0.43200004f);
        }
    }
}
/* localdecomp:end func_L01_00451DF8 */

LINKER_REMNANT("asm/levels", func_L01_00451E70);

/* localdecomp:start func_L01_00451E78 */
extern u8 D_001A4C60[];
extern u32 D_001D545C;
extern s32 D_L01_002BBD60[];
extern u8 D_001426BA[];
extern f32 func_0038CF00(void *, void *);
extern void func_L01_0044D360(void *, s32, s32, s32, s32, s32, f32);

/* Drops the level's bolt amount times a1, less one, scaled by the challenge-mode multiplier and
   doubled while the hero's byte at +0x2848 is set. It splits into 3 drops when the moby is
   within 7 of the hero, else 1. */
void func_L01_00451E78(u8 *moby, s32 times, f32 height) {
    u8 *hero_pos = D_001A4C60;
    s32 drops = 1;
    u32 level;
    s32 amount;
    if (func_0038CF00(moby + 16, hero_pos) < 7.0f) {
        drops = 3;
    }
    level = D_001D545C;
    if (level >= 60) {
        level = 59;
    }
    amount = (D_L01_002BBD60[level] * times - 1) * ((D_001426BA[0] + 1) << hero_pos[10312]);
    func_L01_0044D360(moby, amount, amount, drops, -1, 0, height);
}
/* localdecomp:end func_L01_00451E78 */

LINKER_REMNANT("asm/levels", func_L01_00451F58);

/* localdecomp:start func_L01_00451F60 */
extern void func_0038E150(s32);
extern s32 func_00381FF0(s32);
extern void func_L01_00436660(s32, s32, s32);
/* Plays sound 1 through func_0038E150 (probably a menu sound) and shows the text for the given
   number of frames. */
void func_L01_00451F60(s32 text, s32 frames, s32 line) {
    func_0038E150(1);
    func_L01_00436660(func_00381FF0(text), frames, line);
}
/* localdecomp:end func_L01_00451F60 */

/* localdecomp:start func_L01_00451FB8 */
extern void func_L01_004365D8_00451FB8();

/* Shows a HUD message with a count; its arguments are passed straight on to func_L01_004365D8. */
void func_L01_00451FB8(void) {
    func_L01_004365D8_00451FB8();
}
/* localdecomp:end func_L01_00451FB8 */

LINKER_REMNANT("asm/levels", func_L01_00451FD8);
