#include "common.h"
#include "vu0.h"

typedef struct Foo_003102A8 {
    u8 pad30[0x30];
    u8 b30;
    u8 b31;
    u8 b32;
    u8 pad33[0x15];
    f32 f48;
} Foo_003102A8;

typedef struct Gfx_0030FF48 {
    s32 f00;
    u8 pad04[0x20];
    f32 f24;
    u8 pad28[0xB];
    u8 b33;
    u8 pad34[3];
    u8 b37;
    u8 pad38;
    u8 b39;
    u8 b3A;
    u8 b3B;
    u8 b3C;
    u8 pad3D[0x23];
    f32 f60;
    s8 c64;
    s8 c65;
    s8 c66;
    s8 c67;
    s8 c68;
    s8 c69;
    u8 b6A;
} Gfx_0030FF48;
typedef unsigned long UL_0030FF48;

typedef struct Ent_003104A8 {
    f32 f00;
    f32 pad04[2];
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
} Ent_003104A8;

typedef struct Obj_00310838 {
    s32 w0;
    s32 w4;
    u8 pad8[0x1C];
    f32 f24;
    f32 f28;
    f32 f2C;
    u8 b30;
    u8 b31;
    u8 b32;
    u8 pad33;
    u8 b34;
    u8 b35;
    u8 b36;
    u8 pad37[0x15];
    f32 f4C;
    u8 pad50[0x14];
    s8 c64[6];
} Obj_00310838;
typedef struct Stk_00310838 {
    vu0_v4 m[3];
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 v70;
    vu0_v4 v80;
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 vB0;
    vu0_v4 vC0;
    vu0_v4 vD0;
    vu0_v4 vE0;
    vu0_v4 vF0;
    vu0_v4 v100;
    vu0_v4 v110;
} Stk_00310838;

/* localdecomp:start func_L02_0030FA80 */
extern s32 func_00382380(void *, s32, s32);
extern void func_L01_004048D0(void *, void *);
extern void func_L02_00310428(u8*a0);
extern void func_L02_00310838(void *);
extern u8 D_001A4BE0[];
extern u8 D_L02_001E1280[];
extern s32 D_L02_001F1580[];

/* Update of a water surface moby: unless the camera is outside its optional cuboid, sets it up
   on the first frame and queues its draw, except while the camera is inside either of two
   excluding cuboids. */
void func_L02_0030FA80(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (*(s32 *)(pvars + 0x5C) != -1 && func_00382380(D_L02_001E1280, *(s32 *)(pvars + 0x5C), 0) == 0) {
        return;
    }
    *(s16 *)(D_001A4BE0 + 0x1FE) = 2;
    if (moby[0x20] == 0) {
        func_L02_00310428(moby);
    }
    if (D_L02_001F1580[0] == *(s32 *)(pvars + 0x50)) {
        if (func_00382380(D_L02_001E1280, *(s32 *)(pvars + 0x54), 0) == 0) {
            if (func_00382380(D_L02_001E1280, *(s32 *)(pvars + 0x58), 0) == 0) {
                func_L01_004048D0(func_L02_00310838, moby);
            }
        }
    }
}
/* localdecomp:end func_L02_0030FA80 */

/* localdecomp:start func_L02_0030FB58 */
/* Wraps an angle in radians into -pi..pi. */
f32 func_L02_0030FB58(f32 angle) {
    if (angle < 0.0f) {
        angle = 3.1415927f - angle;
        angle -= (f32)(s32)(angle / 6.2831855f) * 6.2831855f;
        return 3.1415927f - angle;
    }
    angle += 3.1415927f;
    angle -= (f32)(s32)(angle / 6.2831855f) * 6.2831855f;
    return angle - 3.1415927f;
}
/* localdecomp:end func_L02_0030FB58 */

/* localdecomp:start func_L02_0030FC08 */
/* Returns the fractional part of x in 0..1, counting upwards from the integer below for negative
   values. */
f32 func_L02_0030FC08(f32 x) {
    if (x < 0.0f) {
        x = -x;
        x = x - (f32)(s32)x;
        return 1.0f - x;
    }
    return x - (f32)(s32)x;
}
/* localdecomp:end func_L02_0030FC08 */

/* localdecomp:start func_L02_0030FC68 */
typedef struct { f32 f00, f04, f08, f0C, f10, f14, f18; } Ent_0030FC68;
typedef struct {
    u8 pad0[8];
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
} P_0030FC68;

extern Ent_0030FC68 D_L02_0026EB80_0030FC68[8];
extern s32 D_L02_001DC570[2];
__asm__(".extern D_L02_001DC570, 8");
extern f32 D_L02_001E00BC;
__asm__(".extern D_L02_001E00BC, 16");
extern f32 D_L02_001E00D8_0030FC68;
__asm__(".extern D_L02_001E00D8_0030FC68, 16");
extern f32 D_L02_001E00DC_0030FC68;
__asm__(".extern D_L02_001E00DC_0030FC68, 16");
extern f32 func_L02_0030FB58_0030FC68(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

/* Builds the eight waves of a water surface from its settings (+0x08 to +0x20): direction,
   wavelength, amplitude, phase, wave vector and deep-water frequency. Also stores the gravity
   used and the total slope and height of the waves. */
void func_L02_0030FC68(P_0030FC68 *settings) {
    s32 i;
    s32 j;
    f32 length_a = settings->f10;
    f32 length_b = settings->f14;
    f32 slope_x;
    f32 slope_y;
    f32 total_amplitude = 0.0f;
    f32 length_mid;
    f32 amplitude;
    f32 wavelength;
    f32 direction;
    f32 dir_sin;
    f32 dir_cos;
    f32 omega_sq;
    f32 wave_x;
    f32 wave_y;

    slope_y = total_amplitude;
    slope_x = total_amplitude;
    length_mid = sqrt_asm(length_a * length_b);
    for (i = 0; i < 8; i++) {
        D_L02_0026EB80_0030FC68[i].f04 = (settings->f18 + settings->f1C * 45.0f * ((f32)D_L02_001DC570[i] - 3.5f)) * 0.0174532924f;
        if (i < 4) {
            D_L02_0026EB80_0030FC68[i].f08 = length_b + (length_mid - length_b) * settings->f20 * (f32)i * 0.291666657f;
        } else {
            D_L02_0026EB80_0030FC68[i].f08 = length_a + (length_mid - length_a) * settings->f20 * (f32)(7 - i) * 0.291666657f;
        }
        D_L02_0026EB80_0030FC68[i].f00 = D_L02_0026EB80_0030FC68[i].f08 * settings->f0C;
        D_L02_0026EB80_0030FC68[i].f0C = (f32)i * 0.785398185f;
    }
    D_L02_001E00BC = settings->f08 * 6.28318548f * settings->f08 * 2.0f / (length_b + D_L02_0026EB80_0030FC68[3].f08);
    for (j = 0; j < 8; j++) {
        wavelength = D_L02_0026EB80_0030FC68[j].f08;
        amplitude = D_L02_0026EB80_0030FC68[j].f00;
        direction = func_L02_0030FB58_0030FC68(D_L02_0026EB80_0030FC68[j].f04);
        dir_sin = func_0038D098(direction);
        dir_cos = func_0038D0B0(direction);
        wave_x = dir_sin * 6.28318548f / wavelength;
        wave_y = dir_cos * 6.28318548f / wavelength;
        omega_sq = D_L02_001E00BC * 6.28318548f / wavelength;
        D_L02_0026EB80_0030FC68[j].f10 = wave_x;
        D_L02_0026EB80_0030FC68[j].f14 = wave_y;
        D_L02_0026EB80_0030FC68[j].f18 = -sqrt_asm(omega_sq);
        if (0.0f <= wave_x) {
            slope_x += amplitude * wave_x;
        } else {
            slope_x -= amplitude * wave_x;
        }
        if (0.0f <= wave_y) {
            slope_y += amplitude * wave_y;
        } else {
            slope_y -= amplitude * wave_y;
        }
        total_amplitude += amplitude;
    }
    D_L02_001E00D8_0030FC68 = sqrt_asm(slope_x * slope_x + slope_y * slope_y);
    D_L02_001E00DC_0030FC68 = total_amplitude;
}
/* localdecomp:end func_L02_0030FC68 */

/* localdecomp:start func_L02_0030FF48 */
extern UL_0030FF48 D_L02_0026EC60[];
extern s32 D_L02_001E00C4;
extern s32 D_L02_001E00C8;
extern s32 D_L02_001E00CC;
extern s32 D_L02_001E00D0;
extern f32 D_L02_001E5E40[];
extern long func_00389598(s32);
extern f32 func_0038CB30(f32);

/* Builds the water surface's GS register packet (blending, pixel tests, wrapping, fog color,
   texture filtering) and, when it has mipmap textures, counts them and packs their buffer
   widths. */
void func_L02_0030FF48(Gfx_0030FF48 *surface) {
    s32 i;
    s32 texture_width;
    UL_0030FF48 tex0;
    UL_0030FF48 buffer_width;
    f32 lod_bias;

    i = 0;
    D_L02_0026EC60[i++] = 0x1000000000008000UL;
    D_L02_0026EC60[i++] = 0xE;
    D_L02_0026EC60[i++] = ((UL_0030FF48)surface->b33 << 32) | (surface->b39 ? 0x68 : 0x64);
    D_L02_0026EC60[i++] = 0x42;
    D_L02_0026EC60[i++] = ((UL_0030FF48)surface->b37 << 32) | 0x64;
    D_L02_0026EC60[i++] = 0x43;
    D_L02_0026EC60[i++] = 0x50000;
    D_L02_0026EC60[i++] = 0x47;
    D_L02_0026EC60[i++] = 0x51001;
    D_L02_0026EC60[i++] = 0x48;
    D_L02_0026EC60[i++] = 0;
    D_L02_0026EC60[i++] = 8;
    D_L02_0026EC60[i++] = 0;
    D_L02_0026EC60[i++] = 9;
    D_L02_0026EC60[i++] = 0x60;
    D_L02_0026EC60[i++] = 0x15;
    D_L02_0026EC60[i++] = surface->b3A | ((UL_0030FF48)surface->b3B << 8) | ((UL_0030FF48)surface->b3C << 16);
    D_L02_0026EC60[i++] = 0x3D;
    D_L02_001E00C8 = 0;
    D_L02_001E00CC = 0;
    D_L02_001E00D0 = 0;
    texture_width = 0;
    if (surface->f00 >= 0) {
        tex0 = func_00389598(surface->f00 + 0x64);
        texture_width = 1 << (s32)((tex0 >> 26) & 0xF);
        buffer_width = (tex0 >> 14) & 0x3F;
        if (surface->c64 >= 0) {
            D_L02_001E00C8 = 1;
            buffer_width = (buffer_width + 1) >> 1;
            D_L02_001E00CC |= (s32)buffer_width << 14;
            if (surface->c65 >= 0) {
                D_L02_001E00C8 = 2;
                buffer_width = (buffer_width + 1) >> 1;
                if (surface->c66 >= 0) {
                    D_L02_001E00C8 = 3;
                    buffer_width = (buffer_width + 1) >> 1;
                    if (surface->c67 >= 0) {
                        buffer_width = (buffer_width + 1) >> 1;
                        D_L02_001E00D0 |= (s32)buffer_width << 14;
                        D_L02_001E00C8 = 4;
                        if (surface->c68 >= 0) {
                            D_L02_001E00C8 = 5;
                            if (surface->c69 >= 0) {
                                D_L02_001E00C8 = 6;
                            }
                        }
                    }
                }
            }
        }
    }
    if (D_L02_001E00C8 > 0) {
        s32 min_filter;
        UL_0030FF48 k_field;
        UL_0030FF48 filter;
        lod_bias = func_0038CB30(surface->f24 * D_L02_001E5E40[0x84] * 1024.0f /
                          ((f32)texture_width * D_L02_001E5E40[0x2C] * D_L02_001E5E40[0x28]));
        k_field = (UL_0030FF48)(s32)((surface->f60 - lod_bias) * 16.0f) << 32;
        min_filter = surface->b6A ? 5 : 4;
        filter = ((UL_0030FF48)min_filter << 6) | 0x20;
        D_L02_0026EC60[i++] = ((UL_0030FF48)D_L02_001E00C8 << 2) | filter | k_field;
        D_L02_0026EC60[i++] = 0x14;
    } else {
        D_L02_0026EC60[i++] = 0x60;
        D_L02_0026EC60[i++] = 0x14;
    }
    D_L02_0026EC60[0] |= (i >> 1) - 1;
    D_L02_001E00C4 = i >> 1;
}
/* localdecomp:end func_L02_0030FF48 */

/* localdecomp:start func_L02_003102A8 */
extern f32 D_L02_001E00D4;
extern f32 D_L02_001E00D8;

/* Sets the factor D_L02_001E00D4, probably the surface's highlight strength: the value at +0x48
   over the waves' total slope, reduced when the brightest color channel is 128 or more. */
void func_L02_003102A8(Foo_003102A8 *surface) {
    Foo_003102A8 *p;
    f32 headroom;
    u32 green;
    u32 blue;
    u32 brightest;

    p = surface;
    D_L02_001E00D4 = 1.0f;
    brightest = p->b30;
    green = p->b31;
    blue = p->b32;
    if (brightest < green) {
        brightest = green;
    }
    if (brightest < blue) {
        brightest = blue;
    }
    if (brightest >= 0x80) {
        headroom = (f32)(u32)(0xFF - brightest);
        D_L02_001E00D4 = D_L02_001E00D4 * (headroom * 0.0078125f);
    }
    D_L02_001E00D4 = D_L02_001E00D4 * (p->f48 / D_L02_001E00D8);
}
/* localdecomp:end func_L02_003102A8 */

/* localdecomp:start func_L02_00310368 */
__asm__(".extern D_L02_001E00E0_00310368, 16");
__asm__(".extern D_L02_001E00E4_00310368, 16");
__asm__(".extern D_L02_001E00EC_00310368, 16");
__asm__(".extern D_L02_001E5EE0_00310368, 16");
typedef struct { f32 f0; f32 f4; } S_E4_00310368;
extern f32 D_L02_001E00E0_00310368;
extern S_E4_00310368 D_L02_001E00E4_00310368;
extern f32 D_L02_001E00EC_00310368;
extern f32 D_L02_001E5EE0_00310368[];

/* Computes the surface's linear fog ramp from its near and far fog percentages (+0x3D, +0x3E)
   and distances (+0x40, +0x44). */
void func_L02_00310368(void *surface) {
    u8 *p = surface;
    f32 near_fog = (100.0f - (f32)p[0x3D]) * 2.55f;
    f32 far_fog = (100.0f - (f32)p[0x3E]) * 2.55f;
    f32 near_z = *(f32 *)(p + 0x40) * 1024.0f;
    f32 far_z = *(f32 *)(p + 0x44) * 1024.0f;
    f32 inv_range;

    D_L02_001E00E4_00310368.f0 = far_fog;
    D_L02_001E00E0_00310368 = near_fog;
    inv_range = 1.0f / (far_z - near_z);
    D_L02_001E00E4_00310368.f4 = (far_fog - near_fog) * D_L02_001E5EE0_00310368[0] * inv_range;
    D_L02_001E00EC_00310368 = (near_fog * far_z - far_fog * near_z) * inv_range;
}
/* localdecomp:end func_L02_00310368 */

/* localdecomp:start func_L02_00310428 */
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L02_0030FC68_00310428(void *);

/* Sets up a water surface moby: plays its sound 1 and builds the waves, reflection factor, fog
   ramp and register packet from its pvars. */
void func_L02_00310428(u8 *moby) {
    u8 *pvars;

    func_L01_004450F0(moby, 1, -1);
    pvars = *(u8 **)(moby + 0x68);
    moby[0x30] = 0xFF;
    if (*(s32 *)pvars >= 0) {
        if (pvars[0x33] < 0x10) {
            *(s32 *)pvars = -1;
        }
    }
    func_L02_0030FC68_00310428(pvars);
    func_L02_003102A8((Foo_003102A8 *)pvars);
    func_L02_00310368(pvars);
    func_L02_0030FF48((Gfx_0030FF48 *)pvars);
}
/* localdecomp:end func_L02_00310428 */

/* localdecomp:start func_L02_003104A8 */
extern Ent_003104A8 D_L02_0026EB80[];
extern f32 D_L02_001E00B8;
extern f32 *D_L02_001E00C0;
extern f32 func_L02_0030FB58(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

/* Fills the draw program's per-wave table for this frame: for each of the eight waves, the sine
   and cosine of its phase at the given time and offsets along the three vectors. */
void func_L02_003104A8(f32 *origin, f32 *axis_u, f32 *axis_v, f32 time) {
    s32 i;
    f32 wave_x, wave_y, r0, r1, r2, r3, r4, r5, r6, r7;
    f32 angle, amplitude, frequency, phase;
    f32 *p18;

    for (i = 0; i < 8; i++) {
        amplitude = *(f32 *)((u8 *)D_L02_0026EB80 + i * 0x1C);
        wave_x = D_L02_0026EB80[i].f10;
        wave_y = D_L02_0026EB80[i].f14;
        phase = D_L02_0026EB80[i].f0C;
        p18 = &D_L02_0026EB80[0].f18;
        frequency =*(f32 *)((u8 *)p18 + i * 0x1C);
        angle = func_L02_0030FB58(wave_x * origin[0] + wave_y * origin[1] + frequency * time + phase);
        r0 = amplitude * func_0038D098(angle);
        r1 = amplitude * func_0038D0B0(angle);
        angle = func_L02_0030FB58(wave_x * axis_u[0] + wave_y * axis_u[1]);
        r2 = func_0038D098(angle);
        r3 = func_0038D0B0(angle);
        angle = func_L02_0030FB58(wave_x * axis_v[0] + wave_y * axis_v[1]);
        r4 = func_0038D098(angle);
        r5 = func_0038D0B0(angle);
        angle = func_L02_0030FB58(D_L02_001E00B8 * (wave_x * axis_u[0] + wave_y * axis_u[1]));
        r6 = func_0038D098(angle);
        r7 = func_0038D0B0(angle);
        D_L02_001E00C0[i] = r0;
        D_L02_001E00C0[i + 8] = r1;
        D_L02_001E00C0[i + 16] = r2;
        D_L02_001E00C0[i + 24] = r3;
        D_L02_001E00C0[i + 32] = r4;
        D_L02_001E00C0[i + 40] = r5;
        D_L02_001E00C0[i + 48] = -wave_x;
        D_L02_001E00C0[i + 56] = -wave_y;
        D_L02_001E00C0[i + 116] = r6;
        D_L02_001E00C0[i + 124] = r7;
    }
}
/* localdecomp:end func_L02_003104A8 */

/* localdecomp:start func_L02_00310730 */
#include "vu0.h"
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE20(void *, void *, f32);

/* Writes to dst the point where the line through a with direction b meets the plane through c
   with normal d. */
void func_L02_00310730(void *dst, void *origin, void *direction, void *plane_point, void *plane_normal) {
    vu0_v4 v0;
    vu0_v4 v10;
    f32 distance;
    f32 t;

    vec_sub_ba(&v0, plane_point, origin);
    distance = func_0038CE68(plane_normal, &v0);
    t = distance / func_0038CE68(plane_normal, direction);
    func_0038CE20(&v10, direction, t);
    vec_add_ab(dst, origin, &v10);
}
/* localdecomp:end func_L02_00310730 */

/* localdecomp:start func_L02_003107D8 */
#include "vu0.h"
extern void func_0038CE20(void *, void *, f32);
/* Writes to out the point on the line through a with direction b at which z equals t. */
void func_L02_003107D8(void *out, f32 *origin, f32 *direction, f32 height) {
    f32 v[4];
    func_0038CE20(v, direction, (height - origin[2]) / direction[2]);
    vec_add_ba(out, v, origin);
}
/* localdecomp:end func_L02_003107D8 */

/* localdecomp:start func_L02_00310838 */
__asm__(".extern D_L02_001DC568, 4");

extern f32 D_L02_001DC568;
extern s32 D_L02_001DE4C0;
extern s32 D_L02_001DE4DC;
extern f32 D_L02_001E00DC;
extern f32 D_L02_001E00E0;
extern f32 D_L02_001E00E4;
extern f32 D_L02_001E00E8;
extern f32 D_L02_001E00EC;
extern f32 D_L02_001E5EF0[];
extern f32 D_L02_001E5EF4[];
extern u32 *D_L02_001DF9E8;
extern u8 D_L02_001E1140[];
extern u8 D_L02_001E1260[];
extern u8 D_L02_001E12B0[];
extern u8 D_00116070[];
extern u16 D_00116060[];
extern u8 D_L02_001D5477;

extern void func_0038CE50(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038D028(void *, void *, void *);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038D160(f32, f32);
extern void func_003A9338(void *, s32);
extern void func_003A9440(s32, long);
extern void func_L01_0040EE50(void *, void *);
extern void func_L02_00310730(void *, void *, void *, void *, void *);
extern f32 func_L02_0030FC08(f32);
extern void func_L02_003107D8(void *, f32 *, f32 *, f32);
extern void func_L02_003104A8(f32 *, f32 *, f32 *, f32);

#define C0(T, o) (*(T *)((u8 *)D_L02_001E00C0 + (o)))
#define CC(o) (*(f32 *)(c + (o)))

/* Draw callback of a water surface moby: from the camera, works out the stretch of the plane
   that is on screen, then sends the material registers, the wave table and the matrices to the
   vector unit. */
void func_L02_00310838(void *moby) {
    Stk_00310838 work;
    Obj_00310838 *surface;
    f32 cur;
    f32 lim;
    f32 f26;
    f32 ang;
    f32 n0;
    f32 n1;
    f32 inv;
    f32 d;
    f32 ox;
    f32 nx;
    f32 q;
    f32 u1;
    f32 t;
    f32 r1;
    f32 r2;
    u32 k;
    long a;
    long b;
    long lo;
    long hi;
    u8 *cam;

    surface = *(Obj_00310838 **)((u8 *)moby + 0x68);
    if (D_L02_001D5477) {
        func_0038CE20(D_L02_001E12B0, D_L02_001E12B0, -1.0f);
    }
    cur = surface->f4C;
    f26 = (f32)D_L02_001DE4C0 * 0.020000001f;
    cam = D_L02_001E1140;
    lim = *(f32 *)(cam + 0x148);
    if (lim <= cur) {
        return;
    }
    if (lim <= cur + 0.5f) {
        cur = lim - 0.5f;
    }
    cur += D_L02_001E00DC;
    ang = func_0038D160(*(f32 *)(cam + 0x188), *(f32 *)(cam + 0x178));
    n1 = *(f32 *)(cam + 0x160);
    n0 = -*(f32 *)(cam + 0x164);
    inv = 1.0f / sqrt_asm(n1 * n1 + n0 * n0);
    n1 = n1 * inv;
    n0 = n0 * inv;
    func_L01_0040EE50(&work, cam + 0x160);
    ang = ang * 1.2732395f;
    ang = ang + 8.0f;
    work.v40.x = 1.0f;
    k = (s32)ang & 7;
    work.v40.w = 0.0f;
    switch (k) {
    case 0:
    case 1:
        work.v40.y = -D_L02_001E5E40[0x2C];
        work.v40.z = -D_L02_001E5E40[0x2D];
        break;
    case 2:
    case 3:
        work.v40.y = -D_L02_001E5E40[0x2C];
        work.v40.z = D_L02_001E5E40[0x2D];
        break;
    case 4:
    case 5:
        work.v40.y = D_L02_001E5E40[0x2C];
        work.v40.z = D_L02_001E5E40[0x2D];
        break;
    case 6:
    case 7:
        work.v40.y = D_L02_001E5E40[0x2C];
        work.v40.z = -D_L02_001E5E40[0x2D];
        break;
    }
    func_0038D000(&work.v30, &work.v40, D_L02_001E1280 + 0x20);
    if (0.0f <= work.v30.z) {
        return;
    }
    func_L02_003107D8(&work.v50, (f32 *)(D_L02_001E1280), (f32 *)&work.v30, cur);
    work.v80.w = 0.0f;
    switch (k) {
    case 0:
    case 3:
        work.v80.y = -1.0f;
        work.v80.x = D_L02_001E5EF0[0];
        work.v80.z = 0.0f;
        break;
    case 1:
    case 6:
        work.v80.z = -1.0f;
        work.v80.x = D_L02_001E5EF4[0];
        work.v80.y = 0.0f;
        break;
    case 2:
    case 5:
        work.v80.z = 1.0f;
        work.v80.x = D_L02_001E5EF4[0];
        work.v80.y = 0.0f;
        break;
    case 4:
    case 7:
        work.v80.y = 1.0f;
        work.v80.x = D_L02_001E5EF0[0];
        work.v80.z = 0.0f;
        break;
    }
    func_0038D000(&work.v70, &work.v80, D_L02_001E1280 + 0x20);
        work.v110.x = n0;
    work.v110.y = n1;
    work.v110.z = 0.0f;
    work.v110.w = 0.0f;
    func_L02_00310730(&work.v60, &work.v50, &work.v110, D_L02_001E1280, &work.v70);
    d = func_0038CF00(&work.v50, &work.v60);
    vec_add_ab(&work.vD0, &work.v50, &work.v60);
    func_0038CE20(&work.vD0, &work.vD0, 0.5f);
    vec_sub_ab(&work.v100, &work.vD0, D_L02_001E1280);
    func_0038D000(&work.v100, &work.v100, &work.m);
    ox = work.v100.x;
    vec_sub_ba(&work.v100, &work.vD0, D_L02_001E1280);
    work.v100.x = work.v100.x + n1 * 650.0f;
    work.v100.y = work.v100.y + -n0 * 650.0f;
    func_0038D000(&work.v100, &work.v100, &work.m);
    nx = work.v100.x;
    q = d * nx / ox;
    if (d < 32.0f) {
        d = 32.0f;
    }
    D_L02_001E00B8 = (q - d) * D_L02_001DC568 / ((nx - ox) * d);
    work.vD0.z = work.vD0.z - D_L02_001E00DC;
    func_0038CE20(&work.v90, &work.v110, d * 0.015625f);
    switch (k) {
    case 0:
    case 7:
        {
            u8 *c = D_L02_001E1140;
            work.vB0.z = 0.0f;
            work.vB0.x = CC(0x174);
            work.vB0.y = -CC(0x170);
            work.vB0.w = 0.0f;
        }
        break;
    case 1:
    case 2:
        {
            u8 *c = D_L02_001E1140;
            work.vB0.z = 0.0f;
            work.vB0.x = -CC(0x184);
            work.vB0.y = CC(0x180);
            work.vB0.w = 0.0f;
        }
        break;
    case 3:
    case 4:
        {
            u8 *c = D_L02_001E1140;
            work.vB0.z = 0.0f;
            work.vB0.x = -CC(0x174);
            work.vB0.y = CC(0x170);
            work.vB0.w = 0.0f;
        }
        break;
    case 5:
    case 6:
        {
            u8 *c = D_L02_001E1140;
            work.vB0.z = 0.0f;
            work.vB0.x = CC(0x184);
            work.vB0.y = -CC(0x180);
            work.vB0.w = 0.0f;
        }
        break;
    }
    inv = 1.0f / sqrt_asm(work.vB0.x * work.vB0.x + work.vB0.y * work.vB0.y);
    func_0038CE20(&work.vB0, &work.vB0, inv * D_L02_001DC568);
    vec_sub_ab(&work.vE0, &work.vD0, D_L02_001E1280);
    work.vE0.w = 1.0f;
    func_0038CE20(&work.v100, &work.vE0, 1024.0f);
    func_0038D028(&work.vF0, &work.v100, D_L02_001E1280 - 0x40);
    func_0038CE20(&work.v100, &work.v90, 1024.0f);
    func_0038D028(&work.vA0, &work.v100, D_L02_001E1280 - 0x40);
    func_0038CE20(&work.v100, &work.vB0, 1024.0f);
    func_0038D028(&work.vC0, &work.v100, D_L02_001E1280 - 0x40);
    if (D_L02_001DE4DC != 10) {
        func_003A9338(D_00116070, D_00116060[0]);
        D_L02_001DE4DC = 10;
    }
    D_L02_001DF9E8[0] = D_L02_001E00C4 | 0x30000000;
    D_L02_001DF9E8[1] = (u32)D_L02_0026EC60;
    D_L02_001DF9E8[2] = 0x13000000;
    a = 0;
    b = 0;
    D_L02_001DF9E8[3] = D_L02_001E00C4 | 0x50000000;
    D_L02_001DF9E8 = D_L02_001DF9E8 + 4;
    if (surface->w0 >= 0) {
        a = func_00389598(surface->w0 + 0x64);
        if (D_L02_001E00C8 > 0) {
            lo = D_L02_001E00CC;
            hi = D_L02_001E00D0;
            lo |= func_00389598(surface->c64[0] + 0x64) & 0x3FFF;
            if (D_L02_001E00C8 > 1) {
                lo |= (func_00389598(surface->c64[1] + 0x64) & 0x3FFF) << 20;
                if (D_L02_001E00C8 > 2) {
                    lo |= (func_00389598(surface->c64[2] + 0x64) & 0x3FFF) << 40;
                    if (D_L02_001E00C8 > 3) {
                        hi |= func_00389598(surface->c64[3] + 0x64) & 0x3FFF;
                        if (D_L02_001E00C8 > 4) {
                            hi |= (func_00389598(surface->c64[4] + 0x64) & 0x3FFF) << 20;
                            if (D_L02_001E00C8 > 5) {
                                hi |= (func_00389598(surface->c64[5] + 0x64) & 0x3FFF) << 40;
                            }
                        }
                        func_003A9440(0x36, hi);
                    }
                }
            }
            func_003A9440(0x34, lo);
        }
    }
    if (surface->w4 >= 0) {
        b = func_00389598(surface->w4 + 0x64);
    }
    D_L02_001DF9E8[0] = 0x1000002B;
    D_L02_001DF9E8[1] = 0;
    D_L02_001DF9E8[2] = 0x1000404;
    D_L02_001DF9E8[3] = 0x6C2B0000;
    {
        u32 *w = D_L02_001DF9E8;
        D_L02_001E00C0 = (f32 *)(w + 4);
        D_L02_001DF9E8 = w + 0xB0;
        w[0xB0] = 0x10000000;
    }
    D_L02_001DF9E8[1] = 0;
    D_L02_001DF9E8[2] = 0x14000000;
    D_L02_001DF9E8[3] = 0x11000000;
    D_L02_001DF9E8 = D_L02_001DF9E8 + 4;
    func_L02_003104A8((f32 *)&work.vD0, (f32 *)&work.v90, (f32 *)&work.vB0, f26);
    C0(f32, 0x160) = (f32)surface->b30;
    C0(f32, 0x164) = (f32)surface->b31;
    C0(f32, 0x168) = (f32)surface->b32;
    C0(f32, 0x16C) = 0.0f;
    C0(vu0_q, 0x100) = *(vu0_q *)&work.vF0;
    C0(vu0_q, 0x110) = *(vu0_q *)&work.vA0;
    C0(vu0_q, 0x120) = *(vu0_q *)&work.vC0;
    u1 = 1.0f / surface->f24;
    r1 = func_0038D098(func_L02_0030FB58(surface->f28 * 0.017453292f));
    t = surface->f2C * r1;
    r2 = func_0038D0B0(func_L02_0030FB58(surface->f28 * 0.017453292f));
    C0(f32, 0x130) = func_L02_0030FC08((-work.vD0.y + f26 * (surface->f2C * r2)) * u1);
    C0(f32, 0x134) = func_L02_0030FC08((work.vD0.x - f26 * t) * u1);
    C0(f32, 0x138) = 1.0f;
    C0(f32, 0x140) = -work.v90.y * u1;
    C0(f32, 0x144) = work.v90.x * u1;
    C0(f32, 0x150) = -work.vB0.y * u1;
    C0(f32, 0x154) = work.vB0.x * u1;
    C0(f32, 0x118) = D_L02_001E00B8;
    C0(f32, 0x13C) = 0.0f;
    C0(f32, 0x15C) = 1.0f;
    func_0038CE50((u8 *)D_L02_001E00C0 + 0x180, D_L02_001E1260, 1024.0f);
    C0(vu0_q, 0x190) = *(vu0_q *)((u8 *)D_L02_001E5E40 + 0x190);
    C0(f32, 0x190) = C0(f32, 0x190) * D_L02_001E5E40[0x74];
    C0(f32, 0x194) = C0(f32, 0x194) * D_L02_001E5E40[0x75];
    C0(vu0_q, 0x1A0) = *(vu0_q *)((u8 *)D_L02_001E5E40 + 0x1A0);
    C0(s32, 0x1B0) = 0x21;
    C0(s32, 0x1B4) = 0x32;
    C0(s32, 0x1B8) = 0x32;
    C0(s32, 0x1BC) = 5;
    C0(f32, 0x268) = D_L02_001E00E0;
    C0(f32, 0x26C) = D_L02_001E00E4;
    C0(f32, 0x19C) = D_L02_001E00E8;
    C0(f32, 0x1AC) = D_L02_001E00EC;
    C0(s32, 0x1C0) = 0x8000;
    C0(s32, 0x1C4) = surface->w0 >= 0 ? 0x303E4000 : 0x30364000;
    C0(s32, 0x1C8) = 0x412;
    C0(s32, 0x1CC) = 0;
    func_0038CE20((u8 *)D_L02_001E00C0 + 0x210, &work.vE0, -1.0f);
    func_0038CE20((u8 *)D_L02_001E00C0 + 0x220, &work.v90, -1.0f);
    func_0038CE20((u8 *)D_L02_001E00C0 + 0x230, &work.vB0, -1.0f);
    C0(f32, 0x22C) = n1 * D_L02_001E00D4;
    C0(f32, 0x21C) = -n0 * D_L02_001E00D4;
    C0(f32, 0x228) = 1.0f;
    C0(s32, 0x240) = surface->b34;
    C0(s32, 0x244) = surface->b35;
    C0(s32, 0x248) = surface->b36;
    C0(s32, 0x250) = 0x8000;
    C0(s32, 0x254) = surface->w4 >= 0 ? 0x313E4000 : 0x31364000;
    C0(s32, 0x258) = 0x412;
    C0(s32, 0x25C) = 0;
    switch (k) {
    case 0:
    case 7:
        C0(s32, 0x270) = 0x32;
        C0(s32, 0x274) = 0x31;
        C0(s32, 0x278) = 8;
        break;
    case 1:
    case 2:
        C0(s32, 0x270) = 0x34;
        C0(s32, 0x274) = 0x38;
        C0(s32, 0x278) = 2;
        break;
    case 3:
    case 4:
        C0(s32, 0x270) = 0x31;
        C0(s32, 0x274) = 0x32;
        C0(s32, 0x278) = 4;
        break;
    case 5:
    case 6:
        C0(s32, 0x270) = 0x38;
        C0(s32, 0x274) = 0x34;
        C0(s32, 0x278) = 1;
        break;
    }
    if (D_L02_001D5477) {
        s32 x = C0(s32, 0x274);
        s32 y = C0(s32, 0x270);
        C0(s32, 0x270) = x;
        C0(s32, 0x274) = y;
    }
    C0(s32, 0x280) = 1;
    C0(s32, 0x284) = 0x10000000;
    C0(s32, 0x288) = 0xE;
    C0(s32, 0x28C) = 0;
    C0(long, 0x290) = a;
    C0(s32, 0x298) = 6;
    C0(long, 0x2A0) = b;
    C0(s32, 0x2A8) = 7;
    func_003A9440(0x47, 0x5360B);
    if (D_L02_001D5477) {
        func_0038CE20(D_L02_001E12B0, D_L02_001E12B0, -1.0f);
    }
}
/* localdecomp:end func_L02_00310838 */
