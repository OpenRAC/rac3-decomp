#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128 __attribute__((mode(TI)));

/* localdecomp:start func_L01_00303228 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_00303228;
typedef struct {
    V_00303228 m[4];
    s32 c40, c44, c48, c4C;
    f32 uv[4][2];
    long x70, x78, x80, x88;
    V_00303228 b0, b1, b2;
    V_00303228 c, d, e;
} NanotechHolderQuad;

extern s32 nanotech_glow_blend_a;
extern s32 nanotech_glow_blend_b;
extern s32 nanotech_glow_blend_c;
extern s32 nanotech_glow_blend_d;
extern s32 nanotech_glow_blend_fix;
extern s32 nanotech_glow_texture;
extern s32 nanotech_glow_quad_color;
extern s32 nanotech_glow_quad_alt_color;
extern s32 nanotech_crate_reflection_texture;
extern f32 nanotech_crate_reflection_length;
extern s16 nanotech_crate_quad_corners[16] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DC580, 4");
__asm__(".extern D_L01_001DC584, 4");
__asm__(".extern D_L01_001DC588, 4");
__asm__(".extern D_L01_001DC58C, 4");
__asm__(".extern D_L01_001DC590, 4");
__asm__(".extern D_L01_001DC594, 4");
__asm__(".extern D_L01_001DC598, 4");
__asm__(".extern D_L01_001DC59C, 4");
__asm__(".extern D_L01_001DC5AC, 4");
__asm__(".extern D_L01_001DC5B0, 4");
__asm__(".extern D_L01_001DC560, 8");
extern vu0_v4 nanotech_glow_offset __attribute__((section(".sdata")));
extern f32 nanotech_glow_roll;
extern V_00303228 camera_position;
extern V_00303228 nanotech_crate_corners[];
extern V_00303228 nanotech_crate_1f5_corners[];
extern long fx_tex0(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern void offset_down_gravity(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);
extern s32 nanotech_holder_is_riding(u8 *);
extern void vec4_transform(void *, void *, void *);
extern void set_vector_length_xy(void *, void *, f32);
extern f32 fast_fmod(f32, f32);
extern void fx_quad_draw(void *, s32, s32);

/* Draw callback of a nanotech holder: draws its rolling billboard glow and, while it rides a
   crate, four quads over the crate whose texture coordinates follow the direction to the camera,
   like a reflection. */
void nanotech_holder_draw(u8 *moby)
{
    NanotechHolderQuad s;
    vu0_q q;
    u8 *pvars;
    u8 *crate;
    u8 *box;
    V_00303228 *corners;
    V_00303228 *view_axis;
    s32 i;
    s32 j;
    f32 roll;
    f32 u;
    f32 v;

    pvars = *(u8 **)(moby + 0x68);
    if (pvars != 0) {
        s.x78 = fx_tex0(nanotech_glow_texture);
        s.x88 = (long)nanotech_glow_blend_a | ((long)nanotech_glow_blend_b << 2) | ((long)nanotech_glow_blend_c << 4) | ((long)nanotech_glow_blend_d << 6)
                | ((long)nanotech_glow_blend_fix << 32);
        s.x80 = 0xFF9000000260L;
        s.x70 = 0;
        packet_set_gs_register(0x47, 0x53001);
        if (moby[0x20] == 1) {
            crate = *(u8 **)(moby + 0xB8);
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)(crate + 0x10);
            *(vu0_q *)(pvars + 0x10) = *(vu0_q *)(crate + 0x10);
            offset_down_gravity(moby + 0x10, pvars + 0x10, pvars + 0x10, -0.5f);
        }
        view_axis = &s.b0;
        s.c.x = *(f32 *)(moby + 0x10);
        s.c.y = *(f32 *)(moby + 0x14);
        s.c.z = *(f32 *)(moby + 0x18);
        offset_down_gravity(moby + 0x10, &s.c, &s.c, -0.5f - *(f32 *)pvars);
        {
            vu0_q qa, qr, qc, qd, qs;
            __asm__("lqc2 %0, %1" : "=j"(q) : "m"(nanotech_glow_offset));
            s.c.w = 1.0f;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&s.c));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(q));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&s.c) : "j"(qr));
            __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(*(vu0_v4 *)&s.c));
            __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(*(vu0_v4 *)&camera_position));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(qs) : "j"(qd), "j"(qc));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&s.e) : "j"(qs));
        }
        vec_set_length(view_axis, &s.e, 1.0f);
        vec3_cross(&s.b1, view_axis, *(u8 **)(moby + 0xB8) + 0xE0);
        vec_set_length(&s.b1, &s.b1, 1.0f);
        vec3_cross(&s.b2, &s.b1, view_axis);
        if (pvars[0x57] != 0) {
            s.c40 = s.c44 = s.c48 = s.c4C = nanotech_glow_quad_alt_color;
        } else {
            s.c40 = s.c44 = s.c48 = s.c4C = nanotech_glow_quad_color;
        }
        roll = angle_add(nanotech_glow_roll, rand_range(-0.15f, -0.3f) * 0.017453292f);
        nanotech_glow_roll = roll;
        fx_billboard(pvars + 0x10, 0x59, pvars[0x57] != 0 ? 0x4F7F207F : 0x4FFF2020, 1, 0.4f, 0.0f, roll);
        if (nanotech_holder_is_riding(moby) != 0) {
            s.x78 = fx_tex0(nanotech_crate_reflection_texture);
            s.c40 = s.c44 = s.c48 = s.c4C = 0x107F7F7F;
            s.x88 = 0x8000000044L;
            box = *(u8 **)(moby + 0xB8);
            *(vu0_q *)&s.b0 = *(vu0_q *)(box + 0xC0);
            *(vu0_q *)&s.b1 = *(vu0_q *)(box + 0xD0);
            *(vu0_q *)&s.b2 = *(vu0_q *)(box + 0xE0);
            s.c.z = *(f32 *)(moby + 0x18);
            if (*(s16 *)(box + 0xAA) == 0x1F5) {
                corners = nanotech_crate_1f5_corners;
            } else {
                corners = nanotech_crate_corners;
            }
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 4; j++) {
                    vec4_transform(&s.m[j], &corners[nanotech_crate_quad_corners[i * 4 + j]], &s.b0);
                    vec_sub_ab(&s.d, &s.m[j], &camera_position);
                    s.d.y = s.d.z;
                    set_vector_length_xy(&s.d, &s.d, nanotech_crate_reflection_length);
                    u = s.d.x * 0.5f + 0.5f;
                    s.uv[j][0] = u;
                    s.uv[j][0] = fast_fmod(u, 8.0f);
                    v = s.d.y * 0.5f + 0.5f;
                    s.uv[j][1] = v;
                    s.uv[j][1] = fast_fmod(v, 8.0f);
                }
                fx_quad_draw(&s, 0, 0);
            }
        }
        packet_set_gs_register(0x47, 0x5360B);
    }
}
/* localdecomp:end func_L01_00303228 */
