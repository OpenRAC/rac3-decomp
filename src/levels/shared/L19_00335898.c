#include "common.h"

/* declared by functions of L19_003357A0.c, which this file was cut from */
typedef struct {
    u8 b[0x100];
} E_003357A0;
extern void func_L19_00335898(void *, E_003357A0 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* localdecomp:start func_L19_00335898 */
#include "vu0.h"

typedef struct {
    vu0_v4 v[4];
    s32 rgba[4];
    f32 uv[4][2];
    long w70;
    u8 pad78[0x18];
} Q_00335898;
typedef struct {
    vu0_v4 base;
    u8 pad10[8];
    s32 w18;
    s32 w1C;
    u8 pad20[4];
    s32 w24;
    u8 pad28[0x3C - 0x28];
    s32 w3C;
    u8 pad40[0x80 - 0x40];
    s32 w80;
    f32 f84;
    u8 pad88[0x9C - 0x88];
    s32 w9C;
    u8 padA0[0xAC - 0xA0];
    f32 fAC;
    f32 fB0;
    u8 padB4[0xCC - 0xB4];
    f32 fCC;
    f32 fD0;
} S_00335898;
extern vu0_v4 D_L19_001E2080;
extern vu0_v4 D_L19_00276E50;
extern void func_L19_00336088(u8 *, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern void func_003D2DA0(void *, s32, s32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003A9440(s32, unsigned long);

/* Draws a camera-facing ribbon along a list of points in two textured layers. In states 2 and 3
   a bright pulse spreads or travels along it, blending color and width between the two sets
   given. */
void func_L19_00335898(void *moby_arg, E_003357A0 *points, s32 point_count, s32 core_color, s32 core_pulse_color, s32 outer_color, s32 outer_pulse_color, f32 core_width, f32 core_pulse_width,
                       f32 outer_width, f32 outer_pulse_width, f32 stretch) {
    vu0_v4 to_camera;
    Q_00335898 outer_quad;
    Q_00335898 core_quad;
    vu0_v4 dir;
    vu0_v4 side;
    vu0_v4 pos;
    vu0_v4 d;
    u8 *moby = moby_arg;
    S_00335898 *pvars = *(S_00335898 **)(moby + 0x68);
    vu0_v4 *point = (vu0_v4 *)points;
    f32 pulse_dist;
    f32 cc;
    f32 l;
    f32 a;
    f32 pulse_a;
    f32 pulse_b;
    f32 scale;
    f32 len;
    f32 wwa0;
    f32 wwa1;
    f32 wwb0;
    f32 wwb1;
    s32 ca0;
    s32 ca1;
    s32 cb0;
    s32 cb1;
    s32 i;
    s32 j;

    pulse_dist = 0.0f;
    func_L19_00336088((u8 *)&core_quad, pvars->w9C, 1, core_color);
    core_quad.w70 = 0;
    for (j = 0; j < 4; j++) {
        core_quad.uv[j][0] += pvars->f84;
    }
    func_L19_00336088((u8 *)&outer_quad, pvars->w80, 1, outer_color);
    pos = *(vu0_v4 *)(moby + 0x10);
    pos.z += 1.1f;
    outer_quad.w70 = 0;
    if (moby[0x20] == 3) {
        cc = pvars->fCC;
        pulse_dist = (cc + cc + 1.0f) * (1.0f - (f32)pvars->w24 / (f32)pvars->w1C) - cc;
        if (1.0f - cc < pulse_dist && (pvars->w3C & 2)) {
            func_0038CF68(&d, &D_L19_00276E50, pvars->fD0);
            vec_add_ab(moby + 0x10, &pvars->base, &d);
        }
    }
    for (i = 0; i < point_count - 1; i++) {
        pulse_b = 0.0f;
        pulse_a = 0.0f;
        if (moby[0x20] == 3) {
            vec_sub_ab(&d, &pos, &point[i]);
            l = func_0038CEA8(&d) / 1.1f;
            a = fabs_asm(pulse_dist - l);
            if (a < pvars->fCC) {
                pulse_a = 1.0f - a / pvars->fCC;
            }
            vec_sub_ab(&d, &pos, &point[i + 1]);
            l = func_0038CEA8(&d) / 1.1f;
            a = fabs_asm(pulse_dist - l);
            if (a < pvars->fCC) {
                pulse_b = 1.0f - a / pvars->fCC;
            }
        } else if (moby[0x20] == 2) {
            vec_sub_ab(&d, &pos, &point[i]);
            l = func_0038CEA8(&d) / 1.1f;
            if (l < pvars->fCC) {
                pulse_a = (1.0f - l / pvars->fCC) * (1.0f - (f32)pvars->w24 / (f32)pvars->w18);
            }
            vec_sub_ab(&d, &pos, &point[i + 1]);
            l = func_0038CEA8(&d) / 1.1f;
            if (l < pvars->fCC) {
                pulse_b = 1.0f - l / pvars->fCC;
            }
        }
        scale = 1.0f;
        ca0 = func_0038DBD8(core_color, core_pulse_color, pulse_a);
        ca1 = func_0038DBD8(outer_color, outer_pulse_color, pulse_a);
        wwa0 = func_003C4088(core_width, core_pulse_width, pulse_a);
        wwa1 = func_003C4088(outer_width, outer_pulse_width, pulse_a);
        cb0 = func_0038DBD8(core_color, core_pulse_color, pulse_b);
        cb1 = func_0038DBD8(outer_color, outer_pulse_color, pulse_b);
        wwb0 = func_003C4088(core_width, core_pulse_width, pulse_b);
        wwb1 = func_003C4088(outer_width, outer_pulse_width, pulse_b);
        if (pvars->w3C & 4) {
            f32 dist;
            vec_sub_ba(&dir, &point[i], &pos);
            dist = func_0038CEA8(&dir);
            if (dist < pvars->fB0) {
                scale = pvars->fAC * (1.0f - dist / pvars->fB0) + 1.0f;
            }
        }
        vec_sub_ab(&to_camera, &point[i], &D_L19_001E2080);
        vec_sub_ab(&dir, &point[i + 1], &point[i]);
        len = func_0038CEA8(&dir);
        func_0038CE90(&side, &dir, &to_camera);
        core_quad.rgba[0] = core_quad.rgba[1] = core_quad.rgba[2] = core_quad.rgba[3] = ca0;
        func_0038CF68(&side, &side, scale * wwa0 * len);
        vec_add_ba(&core_quad.v[0], &point[i], &side);
        vec_sub_ba(&core_quad.v[1], &point[i], &side);
        core_quad.rgba[0] = core_quad.rgba[1] = core_quad.rgba[2] = core_quad.rgba[3] = cb0;
        func_0038CF68(&side, &side, scale * wwb0 * len);
        vec_add_ba(&core_quad.v[2], &point[i + 1], &side);
        vec_sub_ab(&core_quad.v[3], &point[i + 1], &side);
        func_003D2DA0(&core_quad, 0, 0);
        outer_quad.rgba[0] = outer_quad.rgba[1] = outer_quad.rgba[2] = outer_quad.rgba[3] = ca1;
        func_0038CF68(&side, &side, scale * wwa1 * len);
        vec_add_ba(&outer_quad.v[0], &point[i], &side);
        vec_sub_ba(&outer_quad.v[1], &point[i], &side);
        outer_quad.rgba[0] = outer_quad.rgba[1] = outer_quad.rgba[2] = outer_quad.rgba[3] = cb1;
        func_0038CF68(&side, &side, scale * wwb1 * len);
        vec_add_ba(&outer_quad.v[2], &point[i + 1], &side);
        vec_sub_ab(&outer_quad.v[3], &point[i + 1], &side);
        func_0038CE20(&dir, &dir, stretch);
        vec_sub_ab(&outer_quad.v[0], &outer_quad.v[0], &dir);
        vec_sub_ab(&outer_quad.v[1], &outer_quad.v[1], &dir);
        vec_add_ba(&outer_quad.v[2], &outer_quad.v[2], &dir);
        vec_add_ab(&outer_quad.v[3], &outer_quad.v[3], &dir);
        func_003D2DA0(&outer_quad, 0, 0);
    }
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L19_00335898 */
