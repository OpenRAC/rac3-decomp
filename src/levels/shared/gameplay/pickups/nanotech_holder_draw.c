#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "vu0.h"


/* localdecomp:start func_L01_00303228 */
typedef struct {
    vu0_v4 m[4];
    s32 unk_40, unk_44, unk_48, unk_4C;
    f32 uv[4][2];
    long unk_70, tex0, unk_80, unk_88;
    vu0_v4 view_axis, b1, b2;
    vu0_v4 point, d, e;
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
extern vu0_v4 camera_position;
extern vu0_v4 nanotech_crate_corners[];
extern vu0_v4 nanotech_crate_1f5_corners[];
extern long fx_tex0(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern void offset_down_gravity(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);
extern s32 nanotech_holder_is_riding(struct Moby *);
extern void vec4_transform(void *, void *, void *);
extern void set_vector_length_xy(void *, void *, f32);
extern f32 fast_fmod(f32, f32);
extern void fx_quad_draw(void *, s32, s32);

/* Draw callback of a nanotech holder: draws its rolling billboard glow and, while it rides a
   crate, four quads over the crate whose texture coordinates follow the direction to the camera,
   like a reflection. */
void nanotech_holder_draw(struct Moby *moby)
{
    NanotechHolderQuad s;
    vu0_q q;
    struct NanotechHolderVars *pvars;
    struct LaserRecord *crate;
    struct LaserRecord *box;
    vu0_v4 *corners;
    vu0_v4 *view_axis;
    s32 i;
    s32 j;
    f32 roll;
    f32 u;
    f32 v;

    pvars = moby->pvar;
    if (pvars != 0) {
        s.tex0 = fx_tex0(nanotech_glow_texture);
        s.unk_88 = nanotech_glow_blend_a | ((long)nanotech_glow_blend_b << 2) | ((long)nanotech_glow_blend_c << 4) | ((long)nanotech_glow_blend_d << 6)
                | ((long)nanotech_glow_blend_fix << 32);
        s.unk_80 = 0xFF9000000260L;
        s.unk_70 = 0;
        packet_set_gs_register(0x47, 0x53001);
        if (moby->state == 1) {
            crate = (struct LaserRecord *)moby->parent;
            moby->position = crate->position;
            pvars->position = crate->position;
            offset_down_gravity(&moby->position, &pvars->position, &pvars->position, -0.5f);
        }
        view_axis = &s.view_axis;
        s.point.x = moby->position.x;
        s.point.y = moby->position.y;
        s.point.z = moby->position.z;
        offset_down_gravity(&moby->position, &s.point, &s.point, -0.5f - pvars->unk_00);
        {
            vu0_q qa, qr, qc, qd, qs;
            __asm__("lqc2 %0, %1" : "=j"(q) : "m"(nanotech_glow_offset));
            s.point.w = 1.0f;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&s.point));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(q));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&s.point) : "j"(qr));
            __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(*(vu0_v4 *)&s.point));
            __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(*(vu0_v4 *)&camera_position));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(qs) : "j"(qd), "j"(qc));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&s.e) : "j"(qs));
        }
        vec_set_length(view_axis, &s.e, 1.0f);
        vec3_cross(&s.b1, view_axis, &moby->parent->matrix[2]);
        vec_set_length(&s.b1, &s.b1, 1.0f);
        vec3_cross(&s.b2, &s.b1, view_axis);
        if (pvars->unk_57 != 0) {
            s.unk_40 = s.unk_44 = s.unk_48 = s.unk_4C = nanotech_glow_quad_alt_color;
        } else {
            s.unk_40 = s.unk_44 = s.unk_48 = s.unk_4C = nanotech_glow_quad_color;
        }
        roll = angle_add(nanotech_glow_roll, rand_range(-0.15f, -0.3f) * DEG_TO_RAD(1.0f));
        nanotech_glow_roll = roll;
        fx_billboard(&pvars->position, 0x59, pvars->unk_57 != 0 ? 0x4F7F207F : 0x4FFF2020, 1, 0.4f, 0.0f, roll);
        if (nanotech_holder_is_riding(moby) != 0) {
            s.tex0 = fx_tex0(nanotech_crate_reflection_texture);
            s.unk_40 = s.unk_44 = s.unk_48 = s.unk_4C = 0x107F7F7F;
            s.unk_88 = 0x8000000044L;
            box = (struct LaserRecord *)moby->parent;
            s.view_axis = box->view_axis;
            s.b1 = box->unk_D0;
            s.b2 = box->unk_E0;
            s.point.z = moby->position.z;
            if (box->oclass == 0x1F5) {
                corners = nanotech_crate_1f5_corners;
            } else {
                corners = nanotech_crate_corners;
            }
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 4; j++) {
                    vec4_transform(&s.m[j], &corners[nanotech_crate_quad_corners[i * 4 + j]], &s.view_axis);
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
