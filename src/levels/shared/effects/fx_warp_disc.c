#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} V40A3D0;
typedef struct {
    u8 pad0[48];
    V40A3D0 out;
    V40A3D0 pad40;
    V40A3D0 ang;
    V40A3D0 pad60;
    V40A3D0 tgt;
    V40A3D0 pad80;
    V40A3D0 scale;
} S40A3D0;
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    s32 n;
    f32 f4;
    u8 pad8[16];
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    u8 data[1];
} P_0040A478;

/* localdecomp:start func_L01_0040C3C0 */
#include "vu0.h"

typedef struct { vu0_v4 v[4]; } M_0040C3C0;
typedef struct { f32 a[3]; f32 b[3]; } V_0040C3C0;
typedef struct { s32 a, b; } C_0040C3C0;
typedef struct { f32 a[2]; f32 b[2]; } T_0040C3C0;
extern V_0040C3C0 D_L01_001E93D0_0040C3C0[];
extern C_0040C3C0 D_L01_001E9C10_0040C3C0[];
extern C_0040C3C0 D_L01_001E9A00_0040C3C0[];
extern T_0040C3C0 D_L01_001EA240_0040C3C0[];
extern T_0040C3C0 D_L01_001E9E20_0040C3C0[];
extern f32 D_L01_002C5308_0040C3C0[];
extern f32 D_L01_002C5200_0040C3C0[];
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_00389478(void *, f32 *, f32 *);
extern void func_0038CC88(void *, void *, s32);
extern void func_0038D028(void *, void *, void *);
extern f32 func_003C4088(f32, f32, f32);
extern void func_0038C750(void);
extern void func_003A9440(s32, unsigned long);
extern long func_00389598(s32);
extern void func_003D3A24(s32, void *, void *, void *, s32);

/* Draws a disc of the given number of slices placed by transform and turned by angle, in two
   passes: one with mask_texture and mask_colour, then one with warp_texture whose coordinates
   are the points' own screen positions, pulled by warp (probably a screen warp). */
void func_L01_0040C3C0(M_0040C3C0 *transform, s32 slices, f32 warp, f32 angle, s32 rim_colour, s32 center_colour, s32 mask_colour, s32 mask_texture, s32 warp_texture)
{
    M_0040C3C0 m;
    vu0_v4 pos;
    vu0_v4 rot;
    vu0_v4 mat[3];
    vu0_v4 off[3];
    vu0_v4 tmp;
    f32 scr[2];
    f32 mid[2];
    vu0_v4 dir;
    vu0_v4 p;
    s32 step;
    V_0040C3C0 *v;
    C_0040C3C0 *c0;
    C_0040C3C0 *c2;
    T_0040C3C0 *uv;
    T_0040C3C0 *st;
    s32 i;

    m = *transform;
    if (slices & 1) {
        slices &= ~1;
    }
    if (slices > 64) {
        slices = 64;
    }
    step = 64 / slices;
    if (64 % step != 0) {
        slices -= 64 % step;
        step = 64 / slices;
    }
    if (slices < 4) {
        return;
    }
    qzero(&rot);
    rot.x = angle;
    func_0038D308(mat, &rot);
    func_0038D5F0(off, &m, mat);
    tmp = m.v[3];
    vec_add_ab(&pos, &tmp, off);
    func_00389478(&pos, &scr[0], &scr[1]);
    dir.w = 1.0f;
    v = D_L01_001E93D0_0040C3C0;
    c0 = D_L01_001E9C10_0040C3C0;
    c2 = D_L01_001E9A00_0040C3C0;
    uv = D_L01_001EA240_0040C3C0;
    st = D_L01_001E9E20_0040C3C0;
    dir.x = 0.0f;
    for (i = 0; i <= slices; i++) {
        func_0038CC88(v->a, &pos, 12);
        dir.y = D_L01_002C5308_0040C3C0[i * step];
        dir.z = D_L01_002C5200_0040C3C0[i * step];
        func_0038D028(&p, &dir, off);
        func_0038CC88(v->b, &p, 12);
        c0->a = center_colour;
        c0->b = rim_colour;
        func_00389478(&p, &uv->b[0], &uv->b[1]);
        if (i == 0) {
            uv->a[0] = scr[0];
            uv->a[1] = scr[1];
        } else {
            mid[0] = (uv[-1].b[0] + uv->b[0]) * 0.5f;
            mid[1] = (uv[-1].b[1] + uv->b[1]) * 0.5f;
            uv->a[0] = func_003C4088(scr[0], mid[0], warp);
            uv->a[1] = func_003C4088(scr[1], mid[1], warp);
        }
        c2->a = mask_colour;
        c2->b = mask_colour;
        st->a[1] = 1.0f;
        st->b[0] = (f32)(i & 1);
        st->a[0] = 0.5f;
        st->b[1] = 0.0f;
        v++;
        c0++;
        c2++;
        uv++;
        st++;
    }
    func_0038C750();
    func_003A9440(0x47, 0x513F1);
    func_003A9440(6, func_00389598(mask_texture));
    func_003A9440(8, 4);
    func_003A9440(0x42, 0x800000004AUL);
    func_003D3A24(slices * 2 + 1, D_L01_001E93D0_0040C3C0[0].b, &D_L01_001E9A00_0040C3C0[0].b, D_L01_001E9E20_0040C3C0[0].b, 1);
    func_003A9440(6, func_00389598(warp_texture));
    func_003A9440(8, 5);
    func_003A9440(0x42, 0x8000000054UL);
    func_003D3A24(slices * 2 + 1, D_L01_001E93D0_0040C3C0[0].b, &D_L01_001E9C10_0040C3C0[0].b, D_L01_001EA240_0040C3C0[0].b, 1);
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L01_0040C3C0 */

/* localdecomp:start func_L01_0040C7A0 */
/* m2c3 */
s32 func_L01_00443B88(s32, f32, f32);               /* extern */

/* Picks random starting angles, angle speeds (params +8 to +0xC, degrees per second) and
   amplitudes (params +0x10 to +0x14) for the two control handles of a jagged curve. */
void func_L01_0040C7A0(s32 curve, void *params) {
    func_L01_00443B88(curve + 0x50, -3.1415927f, 3.1415927f);
    func_L01_00443B88(curve + 0x60, -3.1415927f, 3.1415927f);
    func_L01_00443B88(curve + 0x70, (*(f32 *)((u8 *)(params) + 8)) * 0.017453292f * 0.020000001f, (*(f32 *)((u8 *)(params) + 0xC)) * 0.017453292f * 0.020000001f);
    func_L01_00443B88(curve + 0x80, (*(f32 *)((u8 *)(params) + 8)) * 0.017453292f * 0.020000001f, (*(f32 *)((u8 *)(params) + 0xC)) * 0.017453292f * 0.020000001f);
    func_L01_00443B88(curve + 0x90, (*(f32 *)((u8 *)(params) + 0x10)), (*(f32 *)((u8 *)(params) + 0x14)));
    func_L01_00443B88(curve + 0xA0, (*(f32 *)((u8 *)(params) + 0x10)), (*(f32 *)((u8 *)(params) + 0x14)));
}
/* localdecomp:end func_L01_0040C7A0 */

/* localdecomp:start func_L01_0040C8A0 */


extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

/* Advances the two control handles of a jagged curve: steps their angles by their speeds and
   recomputes each offset from the sines and cosines times the amplitudes. */
void func_L01_0040C8A0(S40A3D0 *curve) {
    s32 i;

    for (i = 1; i >= 0; i--) {
        curve->ang.x = func_0038DAB8(curve->ang.x, curve->tgt.x);
        curve->ang.y = func_0038DAB8(curve->ang.y, curve->tgt.y);
        curve->ang.z = func_0038DAB8(curve->ang.z, curve->tgt.z);
        curve->out.x = func_0038D098(curve->ang.x) * curve->scale.x;
        curve->out.y = func_0038D0B0(curve->ang.y) * curve->scale.y;
        curve->out.z = -func_0038D0B0(curve->ang.z) * curve->scale.z;
        curve = (S40A3D0 *)((u8 *)curve + 16);
    }
}
/* localdecomp:end func_L01_0040C8A0 */

/* localdecomp:start func_L01_0040C948 */


extern void func_L01_0040CA60(void *, s32, void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_L01_0040CC30(void *, s32, s32 *, s32 *, void *, f32, f32, f32);

/* Draws a jagged, two-layer curve: generates the points with random jitter, picks a random
   brightness and widths from the params' ranges, and draws them as ribbons. */
void func_L01_0040C948(s32 *curve, P_0040A478 *params)
{
    s128 points[params->n];
    s32 core_colours[4];
    s32 halo_colours[4];
    f32 brightness;
    f32 width;
    f32 halo_scale;

    func_L01_0040CA60(points, params->n, curve, params->f18);
    brightness = func_003824E0(params->f2C, params->f30);
    width = func_003824E0(params->f1C, params->f20);
    halo_scale = func_003824E0(params->f24, params->f28);
    core_colours[0] = func_0038DBD8(0, curve[8], brightness);
    core_colours[1] = func_0038DBD8(0, curve[9], brightness);
    halo_colours[0] = func_0038DBD8(0, curve[10], brightness);
    halo_colours[1] = func_0038DBD8(0, curve[11], brightness);
    func_L01_0040CC30(points, params->n, core_colours, halo_colours, params->data, width, halo_scale, params->f4);
}
/* localdecomp:end func_L01_0040C948 */

/* localdecomp:start func_L01_0040CA60 */
typedef int u128_40CA60 __attribute__((mode(TI)));
typedef union {
    u128_40CA60 q;
    f32 f[4];
} Vec4_40CA60;
extern void func_L01_0040D220(Vec4_40CA60 *, Vec4_40CA60 *, Vec4_40CA60 *, Vec4_40CA60 *, Vec4_40CA60 *, f32);
extern void func_0038CF68(Vec4_40CA60 *, Vec4_40CA60 *, f32);

/* Fills n points along a cubic between the curve's ends, using the handle offsets (+0x30, +0x40)
   as neighbors; inner points are jittered by up to jitter on each axis, and the last one
   continues the final segment. */
void func_L01_0040CA60(void *points, s32 n, void *curve, f32 jitter) {
    Vec4_40CA60 *buf = points;
    Vec4_40CA60 *ctrl = curve;
    Vec4_40CA60 before, after, tmp;
    f32 inv;
    s32 i;
    before = ctrl[3];
    vec_add_ba(&before, &before, &ctrl[0]);
    after = ctrl[4];
    vec_add_ba(&after, &after, &ctrl[1]);
    inv = 1.0f / (f32)(n - 2);
    for (i = 0; i < n - 1; i++) {
        func_L01_0040D220(&buf[i], &ctrl[0], &ctrl[1], &before, &after, (f32)i * inv);
        if (i > 0 && i < n - 2) {
            tmp.f[3] = 0.0f;
            tmp.f[0] = func_003824E0(-1.0f, 1.0f);
            tmp.f[1] = func_003824E0(-1.0f, 1.0f);
            tmp.f[2] = func_003824E0(-1.0f, 1.0f);
            func_0038CF68(&tmp, &tmp, jitter);
            vec_add_ba(&buf[i], &buf[i], &tmp);
        }
    }
    vec_sub_ab(&tmp, &buf[n - 2], &buf[n - 3]);
    vec_add_ab(&buf[n - 1], &buf[n - 2], &tmp);
}
/* localdecomp:end func_L01_0040CA60 */

/* localdecomp:start func_L01_0040CC30 */
typedef struct {
    Vec4_40CA60 m[4];
    u32 col[4];
    f32 uv[8];
    long l70;
    long l78;
    long l80;
    long l88;
} Pkt_40CC30;

typedef struct {
    s32 c0;
    s32 c1;
} Col_40CC30;

typedef struct {
    s32 f0;
    s32 f4;
} Flg_40CC30;

extern vu0_v4 D_L01_001E29C0;
extern void func_L01_0040D198_0040CC30(u8 *p);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003D2DA0(void *, s32, s32);

/* Draws two camera-facing ribbons through the points: a core of the given width and a halo
   halo_scale times as wide, each blending between two colors. The flags can blank the first end
   and fade out the last piece. */
void func_L01_0040CC30(void *points_, s32 n, s32 *core_colours_, s32 *halo_colours_, void *flags_, f32 width, f32 halo_scale, f32 u_step) {
    Vec4_40CA60 *pts = points_;
    Col_40CC30 *core = (Col_40CC30 *)core_colours_;
    Col_40CC30 *halo = (Col_40CC30 *)halo_colours_;
    Flg_40CC30 *flag = flags_;
    Vec4_40CA60 basis[4];
    Pkt_40CC30 core_quad;
    Pkt_40CC30 halo_quad;
    Vec4_40CA60 E;
    Vec4_40CA60 F;
    f32 inv;
    f32 u;
    f32 v;
    f32 fr;
    f32 fn;
    s32 i;

    core_quad.l78 = func_00389598(0x2B);
    core_quad.l80 = 0x0000FF9000000260L;
    core_quad.l70 = 0;
    core_quad.l88 = 0x000000FF00000068L;
    inv = 1.0f / (f32)(n - 1);
    core_quad.col[0] = core_quad.col[1] = core->c0;
    core_quad.col[2] = core_quad.col[3] = func_0038DBD8(core->c0, core->c1, inv);
    func_L01_0040D198_0040CC30((u8 *)&core_quad);
    core_quad.uv[0] = 0.0f;
    core_quad.uv[1] = 0.0f;
    core_quad.uv[2] = 0.0f;
    core_quad.uv[3] = 1.0f;
    core_quad.uv[4] = 1.0f;
    core_quad.uv[5] = 0.0f;
    core_quad.uv[6] = 1.0f;
    core_quad.uv[7] = 1.0f;
    halo_quad.l78 = func_00389598(0x2B);
    halo_quad.col[0] = halo_quad.col[1] = halo->c0;
    halo_quad.l80 = 0x0000FF9000000260L;
    halo_quad.l88 = 0x000000FF00000068L;
    halo_quad.l70 = 0;
    halo_quad.col[2] = halo_quad.col[3] = func_0038DBD8(halo->c0, halo->c1, inv);
    func_L01_0040D198_0040CC30((u8 *)&halo_quad);
    halo_quad.uv[0] = 0.0f;
    halo_quad.uv[1] = 0.0f;
    halo_quad.uv[2] = 0.0f;
    halo_quad.uv[3] = 1.0f;
    halo_quad.uv[4] = u_step;
    halo_quad.uv[5] = 0.0f;
    halo_quad.uv[6] = u_step;
    halo_quad.uv[7] = 1.0f;
    if (flag->f0 != 0) {
        halo_quad.col[0] = halo_quad.col[1] = 0;
        core_quad.col[0] = core_quad.col[1] = 0;
    }
    E.q = 0;
    F.q = 0;
    E.f[3] = 1.0f;
    F.f[3] = 1.0f;
    E.f[2] = width;
    F.f[2] = width * halo_scale;
    vec_sub_ab(&basis[0], &pts[1], &pts[0]);
    func_0038CF68(&basis[0], &basis[0], 1.0f);
    vec_sub_ba(&basis[1], &D_L01_001E29C0, &pts[0]);
    func_0038CE90(&basis[2], &basis[1], &basis[0]);
    func_0038CF68(&basis[2], &basis[2], 1.0f);
    func_0038CE90(&basis[1], &basis[0], &basis[2]);
    basis[3].q = pts[0].q;
    core_quad.m[0].q = E.q;
    func_0038CE20(&core_quad.m[1], &core_quad.m[0], -1.0f);
    func_0038D028(&core_quad.m[0], &core_quad.m[0], basis);
    func_0038D028(&core_quad.m[1], &core_quad.m[1], basis);
    halo_quad.m[0].q = F.q;
    func_0038CE20(&halo_quad.m[1], &halo_quad.m[0], -1.0f);
    func_0038D028(&halo_quad.m[0], &halo_quad.m[0], basis);
    func_0038D028(&halo_quad.m[1], &halo_quad.m[1], basis);
    for (i = 1; i < n - 1; i++) {
        core_quad.m[2].q = E.q;
        func_0038CE20(&core_quad.m[3], &core_quad.m[2], -1.0f);
        halo_quad.m[2].q = F.q;
        func_0038CE20(&halo_quad.m[3], &halo_quad.m[2], -1.0f);
        fr = (f32)i / (f32)(n - 1);
        vec_sub_ab(&basis[0], &pts[i + 1], &pts[i]);
        func_0038CF68(&basis[0], &basis[0], 1.0f);
        vec_sub_ab(&basis[1], &D_L01_001E29C0, &pts[i]);
        func_0038CE90(&basis[2], &basis[1], &basis[0]);
        func_0038CF68(&basis[2], &basis[2], 1.0f);
        func_0038CE90(&basis[1], &basis[0], &basis[2]);
        basis[3].q = pts[i].q;
        func_0038D028(&core_quad.m[2], &core_quad.m[2], basis);
        func_0038D028(&core_quad.m[3], &core_quad.m[3], basis);
        func_0038D028(&halo_quad.m[2], &halo_quad.m[2], basis);
        func_0038D028(&halo_quad.m[3], &halo_quad.m[3], basis);
        core_quad.col[0] = core_quad.col[1] = func_0038DBD8(core->c0, core->c1, fr);
        fn = (f32)(i + 1) / (f32)(n - 1);
        core_quad.col[2] = core_quad.col[3] = func_0038DBD8(core->c0, core->c1, fn);
        halo_quad.col[0] = halo_quad.col[1] = func_0038DBD8(halo->c0, halo->c1, fr);
        halo_quad.col[2] = halo_quad.col[3] = func_0038DBD8(halo->c0, halo->c1, fn);
        if (flag->f4 != 0) {
            if (i == n - 2) {
                halo_quad.col[2] = halo_quad.col[3] = 0;
                core_quad.col[2] = core_quad.col[3] = 0;
            }
        }
        func_003D2DA0(&core_quad, 0, 0);
        func_003D2DA0(&halo_quad, 0, 0);
        u = u_step * (f32)i;
        v = u + u_step;
        if (u >= 1.0f) {
            u -= 1.0f;
            v -= 1.0f;
        }
        halo_quad.uv[0] = u;
        halo_quad.uv[2] = u;
        halo_quad.uv[4] = v;
        halo_quad.uv[6] = v;
        core_quad.m[0].q = core_quad.m[2].q;
        core_quad.m[1].q = core_quad.m[3].q;
        halo_quad.m[0].q = halo_quad.m[2].q;
        halo_quad.m[1].q = halo_quad.m[3].q;
    }
}
/* localdecomp:end func_L01_0040CC30 */

/* localdecomp:start func_L01_0040D198 */
/* Initializes a quad packet: a unit square in the y-z plane, its texture coordinates, and the
   register words at +0x70 and +0x80. */
void func_L01_0040D198(u8 *packet)
{
    *(unsigned long *)(packet + 128) = 0xFF9000000260;
    *(unsigned long *)(packet + 112) = 0;
    *(f32 *)(packet + 80) = 0.0f;
    *(f32 *)(packet + 84) = 0.0f;
    *(f32 *)(packet + 88) = 1.0f;
    *(f32 *)(packet + 92) = 0.0f;
    *(f32 *)(packet + 96) = 0.0f;
    *(f32 *)(packet + 100) = 1.0f;
    *(f32 *)(packet + 104) = 1.0f;
    *(f32 *)(packet + 108) = 1.0f;
    *(f32 *)(packet + 8) = -1.0f;
    *(f32 *)(packet + 24) = 1.0f;
    *(f32 *)(packet + 40) = -1.0f;
    *(f32 *)(packet + 56) = 1.0f;
    *(f32 *)(packet + 4) = -1.0f;
    *(f32 *)(packet + 36) = 1.0f;
    *(f32 *)(packet + 52) = 1.0f;
    *(f32 *)(packet + 0) = 0.0f;
    *(f32 *)(packet + 16) = 0.0f;
    *(f32 *)(packet + 32) = 0.0f;
    *(f32 *)(packet + 48) = 0.0f;
    *(f32 *)(packet + 12) = 1.0f;
    *(f32 *)(packet + 28) = 1.0f;
    *(f32 *)(packet + 20) = -1.0f;
    *(f32 *)(packet + 44) = 1.0f;
    *(f32 *)(packet + 60) = 1.0f;
}
/* localdecomp:end func_L01_0040D198 */

/* localdecomp:start func_L01_0040D220 */
#include "vu0.h"

/* Cubic interpolation from one point (t = 0) to another (t = 1), given the points before and
   after them; writes the xyz result to out_. */
void func_L01_0040D220(Vec4_40CA60 *out_, Vec4_40CA60 *from, Vec4_40CA60 *to, Vec4_40CA60 *before, Vec4_40CA60 *after, f32 t) {
    f32 *out = (f32 *)out_, *a = (f32 *)from, *b = (f32 *)to, *c = (f32 *)before, *d = (f32 *)after;
    f32 t2, t3, p, q, r, e;

    if (t == 0.0f) {
        *(vu0_q *)out = *(vu0_q *)a;
        return;
    }
    if (t == 1.0f) {
        *(vu0_q *)out = *(vu0_q *)b;
        return;
    }
    t2 = t * t;
    t3 = t2 * t;
    p = (d[0] - b[0]) - (c[0] - a[0]);
    q = (c[0] - a[0]) - p;
    r = b[0] - c[0];
    e = a[0];
    out[0] = p * t3 + q * t2 + r * t + e;
    p = (d[1] - b[1]) - (c[1] - a[1]);
    q = (c[1] - a[1]) - p;
    r = b[1] - c[1];
    e = a[1];
    out[1] = p * t3 + q * t2 + r * t + e;
    p = (d[2] - b[2]) - (c[2] - a[2]);
    q = (c[2] - a[2]) - p;
    r = b[2] - c[2];
    e = a[2];
    out[3] = 0.0f;
    out[2] = p * t3 + q * t2 + r * t + e;
}
/* localdecomp:end func_L01_0040D220 */
