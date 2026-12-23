#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/variants/levels/shared/effects/fx_glow_random_roll.h"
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
} FxGlowRollFrame;

typedef struct {
    u8 pad0[0x140];
    vu0_v4 p;
    f32 z;
} FxGlowCameraView;

extern FxGlowCameraView game_camera;
extern void fx_quad_setup(void *, s32, s32, s32);
extern s32 rand_int(s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 rand_angle(void);
extern void matrix_from_angles(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void fx_quad_draw(void *, void *, s32);

/* Draws a glow at pos, turned towards the camera with a random roll, as three stacked quads: a
   dim one in half the color, one half as large in the color, and a small white one. big doubles
   the size. */
void fx_glow_random_roll(f32 *pos, s32 colour, s32 big) {
    FxGlowRollFrame frame;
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
    fx_quad_setup(&frame, 0x2C, 1, 0x80);
    rgba = (rand_int(0x30, 0x40) << 24) | ((colour >> 17) << 16) | ((colour >> 9) & 0xFF00) | ((colour >> 1) & 0xFF);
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
    frame.r[2] = fast_atan2(game_camera.p.x - pos[0], game_camera.p.y - pos[1]);
    frame.r[1] = -fast_atan2(vec_distance_xy(pos, &game_camera.p), game_camera.p.z - pos[2]);
    frame.r[0] = rand_angle();
    matrix_from_angles(frame.mat, frame.r);
    vec_sub_ab(&frame.d, &game_camera.p, pos);
    vec_set_length(&frame.d, &frame.d, 0.25f);
    frame.pp.x = pos[0] + frame.d.x;
    frame.pp.y = pos[1] + frame.d.y;
    frame.pp.z = pos[2] + frame.d.z;
    frame.pp.w = 1.0f;
    scale = rand_range(0.3f, 0.4f);
    if (big != 0) {
        scale += scale;
    }
    vec_scale(&frame.v[0], &frame.v[0], scale);
    vec_scale(&frame.v[1], &frame.v[1], scale);
    vec_scale(&frame.v[2], &frame.v[2], scale);
    vec_scale(&frame.v[3], &frame.v[3], scale);
    fx_quad_draw(&frame, frame.mat, 0);
    vec_scale(&frame.v[0], &frame.v[0], 0.5f);
    vec_scale(&frame.v[1], &frame.v[1], 0.5f);
    vec_scale(&frame.v[2], &frame.v[2], 0.5f);
    vec_scale(&frame.v[3], &frame.v[3], 0.5f);
    rgba = colour + (rand_int(0x40, 0x7F) << 24);
    frame.c[3] = rgba;
    frame.c[2] = rgba;
    frame.c[1] = rgba;
    frame.c[0] = rgba;
    fx_quad_draw(&frame, frame.mat, 0);
    vec_scale(&frame.v[0], &frame.v[0], 0.5f);
    vec_scale(&frame.v[1], &frame.v[1], 0.5f);
    vec_scale(&frame.v[2], &frame.v[2], 0.5f);
    vec_scale(&frame.v[3], &frame.v[3], 0.5f);
    rgba = (rand_int(0x40, 0x7F) << 24) + 0x7F7F7F;
    frame.c[3] = rgba;
    frame.c[2] = rgba;
    frame.c[1] = rgba;
    frame.c[0] = rgba;
    fx_quad_draw(&frame, frame.mat, 0);
}
/* localdecomp:end func_L01_00409B08 */

/* localdecomp:start func_L01_00409E70 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00409E70;
typedef struct { V_00409E70 v[4]; u32 c[4]; f32 uv[8]; long t70, t78, t80, t88; } FxArcRibbon;
extern V_00409E70 camera_position;
extern s32 func_0013D3E0(void);
extern void vec3_cross(void *, void *, void *);
extern void vec4_transform(void *, void *, void *);

/* Draws an arc as two camera-facing ribbons (a core and a wider, fainter halo) from start
   through count points, narrowing each piece, with texture u advancing by du per piece. */
void fx_arc_glow(V_00409E70 *start, V_00409E70 *pts, u32 color, s32 count, f32 u0, f32 du) {
    V_00409E70 start_copy;
    V_00409E70 *prev = &start_copy;
    FxArcRibbon core;
    FxArcRibbon halo;
    V_00409E70 basis[4];
    V_00409E70 core_edge;
    V_00409E70 halo_edge;
    s32 i;
    f32 lo, hi;
    f32 ua, ub;

    *prev = *start;
    fx_quad_setup(&core, 0x17, 1, 0x80);
    fx_quad_setup(&halo, 0x17, 1, 0x80);
    *(vu0_q *)&core_edge = 0;
    *(vu0_q *)&halo_edge = 0;
    core.c[0] = core.c[1] = color | 0x7F000000;
    halo.c[0] = halo.c[1] = color | 0x3F000000;
    core_edge.w = 1.0f;
    halo_edge.w = 1.0f;
    core_edge.z = rand_range(0.2f, 0.45f);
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
    vec_set_length(&basis[0], &basis[0], 1.0f);
    vec_sub_ba(&basis[1], &camera_position, prev);
    vec3_cross(&basis[2], &basis[1], &basis[0]);
    vec_set_length(&basis[2], &basis[2], 1.0f);
    vec3_cross(&basis[1], &basis[0], &basis[2]);
    basis[3] = *prev;
    core.v[0] = core_edge;
    halo.v[0] = halo_edge;
    vec_scale(&core.v[1], &core.v[0], -1.0f);
    vec_scale(&halo.v[1], &halo.v[0], -1.0f);
    vec4_transform(&core.v[0], &core.v[0], basis);
    vec4_transform(&core.v[1], &core.v[1], basis);
    vec4_transform(&halo.v[0], &halo.v[0], basis);
    vec4_transform(&halo.v[1], &halo.v[1], basis);
    for (i = 0; i < count - 1; i++) {
        vec_sub_ba(&basis[0], &pts[i + 1], &pts[i]);
        vec_set_length(&basis[0], &basis[0], 1.0f);
        vec_sub_ab(&basis[1], &camera_position, &pts[i]);
        vec3_cross(&basis[2], &basis[1], &basis[0]);
        vec_set_length(&basis[2], &basis[2], 1.0f);
        vec3_cross(&basis[1], &basis[0], &basis[2]);
        core_edge.z *= 0.75f;
        halo_edge.z = core_edge.z * 1.5f;
        basis[3] = pts[i];
        core.v[2] = core_edge;
        halo.v[2] = halo_edge;
        vec_scale(&core.v[3], &core.v[2], -1.0f);
        vec_scale(&halo.v[3], &halo.v[2], -1.0f);
        vec4_transform(&core.v[2], &core.v[2], basis);
        vec4_transform(&core.v[3], &core.v[3], basis);
        vec4_transform(&halo.v[2], &halo.v[2], basis);
        vec4_transform(&halo.v[3], &halo.v[3], basis);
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
        fx_quad_draw(&core, 0, 0);
        fx_quad_draw(&halo, 0, 0);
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
    vec_scale(&core.v[3], &core.v[2], -1.0f);
    vec_scale(&halo.v[3], &halo.v[2], -1.0f);
    vec4_transform(&core.v[2], &core.v[2], basis);
    vec4_transform(&core.v[3], &core.v[3], basis);
    vec4_transform(&halo.v[2], &halo.v[2], basis);
    vec4_transform(&halo.v[3], &halo.v[3], basis);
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
    fx_quad_draw(&core, 0, 0);
    fx_quad_draw(&halo, 0, 0);
}
/* localdecomp:end func_L01_00409E70 */

/* localdecomp:start func_L01_0040A4A0 */
#include "vu0.h"
typedef struct {
    vu0_v4 pos[4];
    s32 color[4];
    f32 uv[4][2];
    u8 data[32]; /* +0x70..+0x8F: `fx_quad_setup` stores 64-bit words at +0x70/+0x78/+0x80/+0x88 */
} FxMobyQuadPacket;
typedef struct {
    vu0_v4 m[4];
    FxMobyQuadPacket pkt;
} FxMobyQuadFrame;
extern V_00409E70 camera_position;
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(void *, void *, s32);
/* Draws a quad along the moby's first axis, turned towards the camera, at each of count points
   given in the moby's frame. */
void fx_moby_quad(u8 *moby, vu0_v4 *offsets, f32 width, f32 length, f32 scroll, s32 count, s32 near_colour, s32 far_colour, s32 tex) {
    FxMobyQuadFrame f;
    f32 lo, hi;
    s32 i, j;
    vu0_v4 *v;
    vec_scale(&f.m[0], moby + 0xC0, -1.0f);
    vec_sub_ba(&f.m[1], &camera_position, moby + 0x10);
    vec3_cross(&f.m[2], &f.m[1], &f.m[0]);
    vec_set_length(&f.m[2], &f.m[2], width);
    vec_set_length(&f.m[0], &f.m[0], length);
    f.m[0].w = 0.0f;
    f.m[1].w = 0.0f;
    f.m[2].w = 0.0f;
    fx_quad_setup(&f.pkt, tex, 1, 128);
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
        vec_rotate_by_matrix(&f.m[3], &offsets[j], moby + 0xC0);
        vec_add_ab(&f.m[3], &f.m[3], moby + 0x10);
        f.m[3].w = 1.0f;
        fx_quad_draw(&f.pkt, &f.m[0], 0);
    }
}
/* localdecomp:end func_L01_0040A4A0 */
