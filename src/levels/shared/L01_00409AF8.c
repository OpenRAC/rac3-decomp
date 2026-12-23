#include "common.h"
#include "vu0.h"

LINKER_REMNANT("asm/levels", func_L01_00409AF8);

/* localdecomp:start func_L01_00409B08 */
typedef struct {
    vu0_v4 v[4];
    u32 c[4];
    f32 w[8];
    u8 pad70[0x20];
    vu0_v4 mat[3];
    vu0_v4 pp;
    f32 r[4];
    vu0_v4 d;
} L409B08;

typedef struct {
    u8 pad0[0x140];
    vu0_v4 p;
    f32 z;
} G409B08;

extern G409B08 D_L01_001E2880_00409B08;
extern void func_003D93B0(void *, s32, s32, s32);
extern s32 func_00382498(s32, s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_00382538(void);
extern void func_0038D328(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_003D2DA0(void *, void *, s32);

/* Draws a glow at pos, turned towards the camera with a random roll, as three stacked quads: a
   dim one in half the color, one half as large in the color, and a small white one. big doubles
   the size. */
void func_L01_00409B08(f32 *pos, s32 colour, s32 big) {
    L409B08 frame;
    f32 scale;
    u32 rgba;

    frame.v[0].z = -2.0f;
    frame.v[1].z = 2.0f;
    frame.v[2].z = -2.0f;
    frame.v[3].z = 2.0f;
    frame.v[0].y = -2.0f;
    frame.v[2].y = 2.0f;
    frame.v[1].y = -2.0f;
    frame.v[3].y = 2.0f;
    frame.v[0].x = 0.0f;
    frame.v[1].x = 0.0f;
    frame.v[2].x = 0.0f;
    frame.v[3].x = 0.0f;
    frame.v[0].w = 1.0f;
    frame.v[1].w = 1.0f;
    frame.v[2].w = 1.0f;
    frame.v[3].w = 1.0f;
    func_003D93B0(&frame, 0x2C, 1, 0x80);
    rgba = (func_00382498(0x30, 0x40) << 24) | ((colour >> 17) << 16) | ((colour >> 9) & 0xFF00) | ((colour >> 1) & 0xFF);
    frame.c[3] = rgba;
    frame.c[2] = rgba;
    frame.c[1] = rgba;
    frame.c[0] = rgba;
    frame.w[0] = 0.0f;
    frame.w[1] = 0.0f;
    frame.w[2] = 0.0f;
    frame.w[3] = 1.0f;
    frame.w[4] = 1.0f;
    frame.w[5] = 0.0f;
    frame.w[6] = 1.0f;
    frame.w[7] = 1.0f;
    frame.r[3] = 0.0f;
    frame.r[2] = func_0038D160(D_L01_001E2880_00409B08.p.x - pos[0], D_L01_001E2880_00409B08.p.y - pos[1]);
    frame.r[1] = -func_0038D160(func_0038CF38(pos, &D_L01_001E2880_00409B08.p), D_L01_001E2880_00409B08.p.z - pos[2]);
    frame.r[0] = func_00382538();
    func_0038D328(frame.mat, frame.r);
    vec_sub_ab(&frame.d, &D_L01_001E2880_00409B08.p, pos);
    func_0038CF68(&frame.d, &frame.d, 0.25f);
    frame.pp.x = pos[0] + frame.d.x;
    frame.pp.y = pos[1] + frame.d.y;
    frame.pp.z = pos[2] + frame.d.z;
    frame.pp.w = 1.0f;
    scale = func_003824E0(0.3f, 0.4f);
    if (big != 0) {
        scale += scale;
    }
    func_0038CE20(&frame.v[0], &frame.v[0], scale);
    func_0038CE20(&frame.v[1], &frame.v[1], scale);
    func_0038CE20(&frame.v[2], &frame.v[2], scale);
    func_0038CE20(&frame.v[3], &frame.v[3], scale);
    func_003D2DA0(&frame, frame.mat, 0);
    func_0038CE20(&frame.v[0], &frame.v[0], 0.5f);
    func_0038CE20(&frame.v[1], &frame.v[1], 0.5f);
    func_0038CE20(&frame.v[2], &frame.v[2], 0.5f);
    func_0038CE20(&frame.v[3], &frame.v[3], 0.5f);
    rgba = colour + (func_00382498(0x40, 0x7F) << 24);
    frame.c[3] = rgba;
    frame.c[2] = rgba;
    frame.c[1] = rgba;
    frame.c[0] = rgba;
    func_003D2DA0(&frame, frame.mat, 0);
    func_0038CE20(&frame.v[0], &frame.v[0], 0.5f);
    func_0038CE20(&frame.v[1], &frame.v[1], 0.5f);
    func_0038CE20(&frame.v[2], &frame.v[2], 0.5f);
    func_0038CE20(&frame.v[3], &frame.v[3], 0.5f);
    rgba = (func_00382498(0x40, 0x7F) << 24) + 0x7F7F7F;
    frame.c[3] = rgba;
    frame.c[2] = rgba;
    frame.c[1] = rgba;
    frame.c[0] = rgba;
    func_003D2DA0(&frame, frame.mat, 0);
}
/* localdecomp:end func_L01_00409B08 */

/* localdecomp:start func_L01_00409E70 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00409E70;
typedef struct { V_00409E70 v[4]; u32 c[4]; f32 uv[8]; long t70, t78, t80, t88; } Q_00409E70;
extern V_00409E70 D_L01_001E29C0;
extern s32 func_0013D3E0(void);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D028(void *, void *, void *);

/* Draws an arc as two camera-facing ribbons (a core and a wider, fainter halo) from start
   through count points, narrowing each piece, with texture u advancing by du per piece. */
void func_L01_00409E70(V_00409E70 *start, V_00409E70 *pts, u32 color, s32 count, f32 u0, f32 du) {
    V_00409E70 start_copy;
    V_00409E70 *prev = &start_copy;
    Q_00409E70 core;
    Q_00409E70 halo;
    V_00409E70 basis[4];
    V_00409E70 core_edge;
    V_00409E70 halo_edge;
    s32 i;
    f32 lo, hi;
    f32 ua, ub;

    *prev = *start;
    func_003D93B0(&core, 0x17, 1, 0x80);
    func_003D93B0(&halo, 0x17, 1, 0x80);
    *(vu0_q *)&core_edge = 0;
    *(vu0_q *)&halo_edge = 0;
    core.c[0] = core.c[1] = color | 0x7F000000;
    halo.c[0] = halo.c[1] = color | 0x3F000000;
    core_edge.w = 1.0f;
    halo_edge.w = 1.0f;
    core_edge.z = func_003824E0(0.2f, 0.45f);
    halo_edge.z = core_edge.z * 1.5f;
    if ((func_0013D3E0() & 1) == 0) {
        lo = u0 + 0.0f;
        hi = du + u0;
        core.uv[0] = lo; core.uv[1] = 0.0f;
        core.uv[2] = lo; core.uv[3] = 1.0f;
        core.uv[4] = hi; core.uv[5] = 0.0f;
        core.uv[6] = hi; core.uv[7] = 1.0f;
        halo.uv[0] = lo; halo.uv[1] = 0.0f;
        halo.uv[2] = lo; halo.uv[3] = 1.0f;
        halo.uv[4] = hi; halo.uv[5] = 0.0f;
        halo.uv[6] = hi; halo.uv[7] = 1.0f;
    } else {
        lo = u0 + 0.0f;
        hi = du + u0;
        core.uv[0] = lo; core.uv[1] = 1.0f;
        core.uv[2] = lo; core.uv[3] = 0.0f;
        core.uv[4] = hi; core.uv[5] = 1.0f;
        core.uv[6] = hi; core.uv[7] = 0.0f;
        halo.uv[0] = lo; halo.uv[1] = 1.0f;
        halo.uv[2] = lo; halo.uv[3] = 0.0f;
        halo.uv[4] = hi; halo.uv[5] = 1.0f;
        halo.uv[6] = hi; halo.uv[7] = 0.0f;
    }
    vec_sub_ba(&basis[0], &pts[0], prev);
    func_0038CF68(&basis[0], &basis[0], 1.0f);
    vec_sub_ba(&basis[1], &D_L01_001E29C0, prev);
    func_0038CE90(&basis[2], &basis[1], &basis[0]);
    func_0038CF68(&basis[2], &basis[2], 1.0f);
    func_0038CE90(&basis[1], &basis[0], &basis[2]);
    basis[3] = *prev;
    core.v[0] = core_edge;
    halo.v[0] = halo_edge;
    func_0038CE20(&core.v[1], &core.v[0], -1.0f);
    func_0038CE20(&halo.v[1], &halo.v[0], -1.0f);
    func_0038D028(&core.v[0], &core.v[0], basis);
    func_0038D028(&core.v[1], &core.v[1], basis);
    func_0038D028(&halo.v[0], &halo.v[0], basis);
    func_0038D028(&halo.v[1], &halo.v[1], basis);
    for (i = 0; i < count - 1; i++) {
        vec_sub_ba(&basis[0], &pts[i + 1], &pts[i]);
        func_0038CF68(&basis[0], &basis[0], 1.0f);
        vec_sub_ab(&basis[1], &D_L01_001E29C0, &pts[i]);
        func_0038CE90(&basis[2], &basis[1], &basis[0]);
        func_0038CF68(&basis[2], &basis[2], 1.0f);
        func_0038CE90(&basis[1], &basis[0], &basis[2]);
        core_edge.z *= 0.75f;
        halo_edge.z = core_edge.z * 1.5f;
        basis[3] = pts[i];
        core.v[2] = core_edge;
        halo.v[2] = halo_edge;
        func_0038CE20(&core.v[3], &core.v[2], -1.0f);
        func_0038CE20(&halo.v[3], &halo.v[2], -1.0f);
        func_0038D028(&core.v[2], &core.v[2], basis);
        func_0038D028(&core.v[3], &core.v[3], basis);
        func_0038D028(&halo.v[2], &halo.v[2], basis);
        func_0038D028(&halo.v[3], &halo.v[3], basis);
        core.c[2] = core.c[3] = color | 0x7F000000;
        halo.c[2] = halo.c[3] = color | 0x3F000000;
        ua = du * (f32)(i + 1);
        ub = ua + du;
        if (ua >= 1.0f) {
            ua -= 1.0f;
            ub -= 1.0f;
        }
        ua += u0;
        ub += u0;
        core.uv[0] = ua;
        core.uv[2] = ua;
        core.uv[4] = ub;
        core.uv[6] = ub;
        halo.uv[0] = ua;
        halo.uv[2] = ua;
        halo.uv[4] = ub;
        halo.uv[6] = ub;
        func_003D2DA0(&core, 0, 0);
        func_003D2DA0(&halo, 0, 0);
        core.v[0] = core.v[2];
        core.v[1] = core.v[3];
        halo.v[0] = halo.v[2];
        halo.v[1] = halo.v[3];
    }
    basis[3] = pts[count - 1];
    core_edge.z *= 0.75f;
    halo_edge.z = core_edge.z * 1.5f;
    core.v[2] = core_edge;
    halo.v[2] = halo_edge;
    func_0038CE20(&core.v[3], &core.v[2], -1.0f);
    func_0038CE20(&halo.v[3], &halo.v[2], -1.0f);
    func_0038D028(&core.v[2], &core.v[2], basis);
    func_0038D028(&core.v[3], &core.v[3], basis);
    func_0038D028(&halo.v[2], &halo.v[2], basis);
    func_0038D028(&halo.v[3], &halo.v[3], basis);
    core.c[2] = core.c[3] = color;
    halo.c[2] = halo.c[3] = color;
    ub = du * (f32)(i + 1);
    ua = ub + du;
    if (ub >= 1.0f) {
        ub -= 1.0f;
        ua -= 1.0f;
    }
    ub += u0;
    ua += u0;
    core.uv[0] = ub;
    core.uv[2] = ub;
    core.uv[4] = ua;
    core.uv[6] = ua;
    halo.uv[0] = ub;
    halo.uv[2] = ub;
    halo.uv[4] = ua;
    halo.uv[6] = ua;
    func_003D2DA0(&core, 0, 0);
    func_003D2DA0(&halo, 0, 0);
}
/* localdecomp:end func_L01_00409E70 */

/* localdecomp:start func_L01_0040A4A0 */
#include "vu0.h"
typedef struct {
    vu0_v4 pos[4];
    s32 color[4];
    f32 uv[4][2];
    u8 data[32]; /* +0x70..+0x8F: func_003D93B0 stores 64-bit words at +0x70/+0x78/+0x80/+0x88 */
} Packet_0040A4A0;
typedef struct {
    vu0_v4 m[4];
    Packet_0040A4A0 pkt;
} Frame_0040A4A0;
extern V_00409E70 D_L01_001E29C0;
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_003D2DA0(void *, void *, s32);
/* Draws a quad along the moby's first axis, turned towards the camera, at each of count points
   given in the moby's frame. */
void func_L01_0040A4A0(u8 *moby, vu0_v4 *offsets, f32 width, f32 length, f32 scroll, s32 count, s32 near_colour, s32 far_colour, s32 tex) {
    Frame_0040A4A0 f;
    f32 lo, hi;
    s32 i, j;
    vu0_v4 *v;
    func_0038CE20(&f.m[0], moby + 0xC0, -1.0f);
    vec_sub_ba(&f.m[1], &D_L01_001E29C0, moby + 0x10);
    func_0038CE90(&f.m[2], &f.m[1], &f.m[0]);
    func_0038CF68(&f.m[2], &f.m[2], width);
    func_0038CF68(&f.m[0], &f.m[0], length);
    f.m[0].w = 0.0f;
    f.m[1].w = 0.0f;
    f.m[2].w = 0.0f;
    func_003D93B0(&f.pkt, tex, 1, 128);
    lo = scroll + 0.0f;
    hi = scroll + 1.0f;
    f.pkt.uv[0][0] = lo;
    f.pkt.uv[0][1] = 0.0f;
    f.pkt.uv[1][0] = lo;
    f.pkt.uv[1][1] = 1.0f;
    f.pkt.uv[2][0] = hi;
    f.pkt.uv[2][1] = 0.0f;
    f.pkt.uv[3][0] = hi;
    f.pkt.uv[3][1] = 1.0f;
    v = f.pkt.pos;
    for (i = 0; i < 4; i++) {
        qzero(&f.pkt.pos[i]);
        if (i < 2) {
            v[i].x = 0.0f;
        } else {
            v[i].x = 1.0f;
        }
        v[i].y = 0.0f;
        if (i & 1) {
            v[i].z = 1.0f;
        } else {
            v[i].z = -1.0f;
        }
        v[i].w = 1.0f;
        f.pkt.color[i] = (i < 2) ? near_colour : far_colour;
    }
    for (j = 0; j < count; j++) {
        func_0038D000(&f.m[3], &offsets[j], moby + 0xC0);
        vec_add_ab(&f.m[3], &f.m[3], moby + 0x10);
        f.m[3].w = 1.0f;
        func_003D2DA0(&f.pkt, &f.m[0], 0);
    }
}
/* localdecomp:end func_L01_0040A4A0 */
