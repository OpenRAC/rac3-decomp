#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"

typedef struct {
    f32 value;
    s32 pad;
} Item_408D28;

LINKER_REMNANT("asm/levels", func_L01_0040A8B8);

/* localdecomp:start func_L01_0040A8C0 */
#include "vu0.h"
typedef struct {
    vu0_v4 pos[4];
    s32 color[4];
    f32 uv[4][2];
    u8 data[32];
} BeamQuadPacket;
typedef struct {
    vu0_v4 p0;
    vu0_v4 p1;
    BeamQuadPacket pkt;
    vu0_v4 dir;
    vu0_v4 view;
    vu0_v4 side;
} BeamQuadFrame;
extern vu0_v4 camera_position;
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(void *, void *, s32);
/* Draws a camera-facing beam quad from one point to the other, width wide at the start and width
   * ratio at the end, with four corner colors and the texture scrolled by scroll. */
void fx_beam(vu0_v4 *from, vu0_v4 *to, s32 tex, s32 blend, f32 width, f32 ratio, f32 scroll, s32 c0, s32 c1, s32 c2, s32 c3) {
    BeamQuadFrame f;
    f32 end_width, one, zero, u0, u1;
    one = 1.0f;
    f.p0 = *from;
    f.p1 = *to;
    fx_quad_setup(&f.pkt, tex, blend, 128);
    vec_sub_ba(&f.dir, &f.p1, &f.p0);
    vec_sub_ab(&f.view, &camera_position, &f.p0);
    vec_set_length(&f.view, &f.view, one);
    vec3_cross(&f.side, &f.dir, &f.view);
    vec_set_length(&f.side, &f.side, width);
    vec_add_ba(&f.pkt.pos[0], &f.side, &f.p0);
    vec_set_length(&f.side, &f.side, -width);
    vec_add_ba(&f.pkt.pos[1], &f.side, &f.p0);
    vec3_cross(&f.side, &f.dir, &f.view);
    end_width = width * ratio;
    vec_set_length(&f.side, &f.side, end_width);
    vec_add_ba(&f.pkt.pos[2], &f.side, &f.p1);
    vec_set_length(&f.side, &f.side, -end_width);
    vec_add_ab(&f.pkt.pos[3], &f.side, &f.p1);
    zero = 0.0f;
    u0 = scroll + zero;
    u1 = scroll + one;
    f.pkt.pos[3].w = one;
    f.pkt.pos[2].w = one;
    f.pkt.pos[1].w = one;
    f.pkt.pos[0].w = one;
    f.pkt.uv[0][0] = u0;
    f.pkt.uv[0][1] = zero;
    f.pkt.uv[1][0] = u0;
    f.pkt.uv[1][1] = one;
    f.pkt.uv[2][0] = u1;
    f.pkt.uv[2][1] = zero;
    f.pkt.uv[3][0] = u1;
    f.pkt.uv[3][1] = one;
    f.pkt.color[0] = c0;
    f.pkt.color[1] = c1;
    f.pkt.color[2] = c2;
    f.pkt.color[3] = c3;
    fx_quad_draw(&f.pkt, 0, 0);
}
/* localdecomp:end func_L01_0040A8C0 */

/* localdecomp:start func_L01_0040AAC8 */
#include "vu0.h"
typedef struct {
    vu0_v4 off;      /* 0x00 */
    vu0_v4 q;        /* 0x10 */
    vu0_v4 r2;       /* 0x20 */
    vu0_v4 view;     /* 0x30 */
    vu0_v4 side;     /* 0x40 */
    vu0_v4 up;       /* 0x50 */
    vu0_v4 pos;      /* 0x60 */
    vu0_v4 roll;     /* 0x70 */
    vu0_v4 rollm[4]; /* 0x80: `mat4_from_quat_frontbin` writes a 3-row matrix here */
} MaskedDiscFrame;
extern vu0_v4 camera_position;
typedef struct { f32 x, y, z; } MaskedDiscVertex;
extern MaskedDiscVertex masked_disc_vertices[];
/* the colour table: retail passes and walks it through an la (adjacent lui/addiu), small data to the compiler (docs/build/globals.md) */
extern u32 masked_disc_vertex_colors[16] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DFA20, 64");
extern f32 masked_disc_uvs[];
extern f32 masked_disc_circle_z[];
extern f32 masked_disc_circle_y[];
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void quat_from_axis_rotation(void *, s32, f32);
extern void mat4_from_quat_frontbin(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void fx_strip_vu1_setup(void);
extern long fx_tex0(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_strip(s32, void *, void *, void *, s32);

/* Draws a 16-sided disc facing the camera: first the mask texture, then a second texture rotated
   by uv_angle, in the given color. radius sizes the disc, uv_scale scales the texture, push
   moves it towards the camera. */
void fx_masked_disc(vu0_v4 *pos, s32 mask_texture, s32 texture, s32 colour, s32 mix, f32 radius, f32 uv_scale, f32 unused, f32 roll,
                       f32 uv_angle, f32 push) {
    MaskedDiscFrame f;
    f32 one, half, sn, cs, tA, tB;
    s32 i, j;
    u32 *c;

    one = 1.0f;
    f.pos = *pos;
    vec_sub_ab(&f.view, &camera_position, &f.pos);
    vec_set_length(&f.view, &f.view, one);
    vec3_cross(&f.side, &f.view, (u8 *)&camera_position + 0x40);
    vec_set_length(&f.side, &f.side, one);
    vec3_cross(&f.up, &f.side, &f.view);
    if (roll != 0.0f) {
        quat_from_axis_rotation(&f.roll, 0, roll);
        mat4_from_quat_frontbin(&f.roll, &f.rollm[0]);
        matrix_multiply(&f.view, &f.view, &f.rollm[0]);
    }
    uv_scale = one / uv_scale;
    vec_scale(&f.off, &f.view, push);
    vec_add_ab(&f.pos, &f.pos, &f.off);
    half = 0.5f;
    vec_scale(&f.side, &f.side, radius);
    vec_scale(&f.up, &f.up, radius);
    qzero(&f.q);
    for (i = 0, c = masked_disc_vertex_colors; i < 16; i++) {
        j = (i * ((((i & 1) << 1) - 1) << 2)) & 0x3C;
        f.q.y = masked_disc_circle_y[j];
        f.q.z = masked_disc_circle_z[j];
        vec4_transform(&f.r2, &f.q, &f.view);
        masked_disc_vertices[i].x = f.r2.x;
        masked_disc_vertices[i].y = f.r2.y;
        masked_disc_vertices[i].z = f.r2.z;
        *c++ = 0x80808080;
        masked_disc_uvs[i * 2] = f.q.y * half * uv_scale + half;
        masked_disc_uvs[i * 2 + 1] = f.q.z * half * uv_scale + half;
    }
    packet_set_gs_register(8, 5);
    packet_set_gs_register(0x14, 0xFF9000000260UL);
    packet_set_gs_register(0x47, 0x513F1UL);
    fx_strip_vu1_setup();
    packet_set_gs_register(6, fx_tex0(mask_texture));
    packet_set_gs_register(0x42, 0x800000006AUL);
    fx_strip(16, masked_disc_vertices, masked_disc_vertex_colors, masked_disc_uvs, 1);
    sn = fast_cos(uv_angle);
    cs = fast_sin(uv_angle);
    for (i = 0; i < 16; i++) {
        j = (i * ((((i & 1) << 1) - 1) << 2)) & 0x3C;
        masked_disc_vertex_colors[i] = colour;
        tB = masked_disc_circle_y[j];
        tA = masked_disc_circle_z[j];
        f.q.z = tA;
        f.q.y = tB;
        masked_disc_uvs[i * 2] = (tB * sn - tA * cs) * 0.5f * uv_scale + 0.5f;
        masked_disc_uvs[i * 2 + 1] = (tA * sn + tB * cs) * 0.5f * uv_scale + 0.5f;
    }
    packet_set_gs_register(6, fx_tex0(texture));
    if (mix != 0) {
        packet_set_gs_register(0x42, 0x8000000054UL);
    } else {
        packet_set_gs_register(0x42, 0x8000000058UL);
    }
    fx_strip(16, masked_disc_vertices, masked_disc_vertex_colors, masked_disc_uvs, 1);
    packet_set_gs_register(0x47, 0x5360BUL);
}
/* localdecomp:end func_L01_0040AAC8 */

LINKER_REMNANT("asm/levels", func_L01_0040AF50);
