#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_effects_records.h"
#include "common.h"


#include "vu0.h"
#include "vu0.h"
extern f32 flux_trail_angle_step_us __attribute__((section(".sdata")));
extern f32 flux_tube_ring_v_step __attribute__((section(".sdata")));
extern f32 flux_ribbon_glow_start_color_us __attribute__((section(".sdata")));
extern s32 timer_tick_short_us(void *);
#include "vu0.h"
extern f32 billboard_quad_corners_us[][4];
#include "vu0.h"
extern u8 camera_transform_us[];
#include "vu0.h"
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
#include "vu0.h"
#include "structs/render_types.h"
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(f32 *, f32 *, f32);


/* localdecomp:start func_L01_0034A280 */
typedef struct {
    f32 ang[6];
    u8 pad18[4];
    s16 core_frames;
    s16 life_frames;
    f32 core_per_frame;
    f32 life_per_frame;
    s16 core_fade_frames;
    s16 glow_fade_frames;
    f32 core_fade_per_frame;
    f32 glow_fade_per_frame;
    s16 flash_frames;
    s16 ray_frames;
    f32 ray_per_frame;
    f32 flash_per_frame;
    s32 warp_frames;
    f32 warp_per_frame;
} V_0034ACD8;

static __inline__ f32 lerp_0034ACD8(f32 a, f32 b, f32 t) {
    return a + (b - a) * t;
}

/*
 * Draw callback of the big blast: several layers of spinning quads along its axis and facing the
 * camera, fading out within 11 units of the camera; then, while their timers run, four rays
 * stretched toward the screen edges, a full white flash and a ring that warps a copy of the frame.
 */
void big_blast_draw_us(struct BigBlastRecord *a0) {
    extern f32 vec_length_us(void *);
    extern f32 vec3_dot_us(void *, void *);
    extern void quaternion_from_axis_angle_us(void *, void *, f32);
    extern void quat_rotate_vec_us(void *, void *, void *);
    extern void fx_quad_setup_us(void *, s32, s32, s32);
    extern void vec4_transform_us(void *, void *, void *);
    extern void fx_quad_draw_us(void *, s32, s32);
    extern f32 scalar_cubic(f32, f32, f32, f32, f32);
    extern void vec3_cross_us(void *, void *, void *);
    extern s32 timer_tick_short_us(void *);
    extern void world_to_screen_us(f32 *, void *);
    extern void vec_rotate_axis_us(void *, void *, void *, f32);
    extern void random_point_near_us(s32, unsigned long);
    extern void world_to_screen_uv_us(void *, f32 *, f32 *);
    extern unsigned long fx_tex0_us(s32);
    extern void gravity_direction_us(void *, f32 *, s32);
    BigBlastQuad q;
    vu0_v4 m[4];
    vu0_v4 d;
    vu0_v4 r;
    vu0_v4 basis[4];
    vu0_v4 cam;
    vu0_v4 t2;
    V_0034ACD8 *v;
    f32 len;
    f32 fade;
    f32 dot;
    f32 size;
    f32 t;
    f32 k;
    f32 c;
    s32 a;
    s32 i;

    vec_sub_ab(&d, &a0->position, camera_transform_us);
    v = a0->pvar;
    len = vec_length_us(&d);
    if (len != 0.0f) {
        vec_scale_us(&d, &d, 1.0f / len);
    }
    fade = 1.0f;
    if (len < 11.0f) {
        if (len <= 7.0f) {
            fade = 0.0f;
        } else {
            fade = (len - 7.0f) * 0.25f;
        }
    }
    dot = vec3_dot_us(&d, a0->matrix);
    t = v->core_frames * v->core_per_frame;
    size = lerp_0034ACD8(20.0f, 2.0f, t);
    {
        s32 col;

        if (v->core_frames < v->core_fade_frames) {
            c = v->core_frames * v->core_fade_per_frame;
            col = (s32)(c * 60.0f * dot * dot) << 24;
        } else {
            col = (s32)(dot * 60.0f * dot) << 24;
        }
        /* 1 */
        if (fabs_asm(v->ang[0]) > 1e-5f) {
            quaternion_from_axis_angle_us(&r, a0->matrix, v->ang[0]);
            quat_rotate_vec_us(&m[1], &a0->unk_D0, &r);
            quat_rotate_vec_us(&m[2], &a0->unk_E0, &r);
        } else {
            m[1] = a0->unk_D0;
            m[2] = a0->unk_E0;
        }
        m[3] = a0->position;
        vec_scale_us(&m[0], a0->matrix, size);
        vec_scale_us(&m[1], &m[1], size);
        vec_scale_us(&m[2], &m[2], size);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        fx_quad_setup_us(&q, 0x38, 1, 0x80);
        q.col[3] = col | 0x7F7F7F;
        q.col[2] = col | 0x7F7F7F;
        q.col[1] = col | 0x7F7F7F;
        q.col[0] = col | 0x7F7F7F;
        q.uv[0][0] = 0.0f;
        q.uv[0][1] = 0.0f;
        q.uv[1][0] = 0.0f;
        q.uv[1][1] = 1.0f;
        q.uv[2][0] = 1.0f;
        q.uv[2][1] = 0.0f;
        q.uv[3][0] = 1.0f;
        q.uv[3][1] = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                vec4_transform_us(&q.v[j], billboard_quad_corners_us[j], m);
            }
        }
        fx_quad_draw_us(&q, 0, 0);
        /* 2 */
        if (fabs_asm(v->ang[0]) > 1e-5f) {
            quaternion_from_axis_angle_us(&r, a0->matrix, -v->ang[0]);
            quat_rotate_vec_us(&m[1], &a0->unk_D0, &r);
            quat_rotate_vec_us(&m[2], &a0->unk_E0, &r);
        } else {
            m[1] = a0->unk_D0;
            m[2] = a0->unk_E0;
        }
        m[3] = a0->position;
        vec_scale_us(&m[0], a0->matrix, size);
        vec_scale_us(&m[1], &m[1], size);
        vec_scale_us(&m[2], &m[2], size);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                vec4_transform_us(&q.v[j], billboard_quad_corners_us[j], m);
            }
        }
        fx_quad_draw_us(&q, 0, 0);
        t = v->life_frames * v->life_per_frame;
        size = lerp_0034ACD8(4.0f, 1.0f, t);
        if (v->life_frames < v->glow_fade_frames) {
            c = scalar_cubic(1.0f, 0.0f, 1.0f, 2.0f, v->life_frames * v->glow_fade_per_frame);
        } else {
            c = 1.0f;
        }
        col = (s32)(c * 255.0f * fade);
        a = (s32)(col * 0.2f) << 24;
        col <<= 24;
        q.col[3] = a | 0xFFFFFF;
        q.col[2] = a | 0xFFFFFF;
        q.col[1] = a | 0xFFFFFF;
        q.col[0] = a | 0xFFFFFF;
        /* 3 */
        if (fabs_asm(v->ang[1]) > 1e-5f) {
            quaternion_from_axis_angle_us(&r, a0->matrix, v->ang[1]);
            quat_rotate_vec_us(&m[1], &a0->unk_D0, &r);
            quat_rotate_vec_us(&m[2], &a0->unk_E0, &r);
        } else {
            m[1] = a0->unk_D0;
            m[2] = a0->unk_E0;
        }
        k = size * 1.5f;
        vec_scale_us(&m[0], a0->matrix, k);
        vec_scale_us(&m[1], &m[1], k);
        vec_scale_us(&m[2], &m[2], k);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                vec4_transform_us(&q.v[j], billboard_quad_corners_us[j], m);
            }
        }
        fx_quad_draw_us(&q, 0, 0);
        a = (s32)(c * 255.0f * fade * 1.5f);
        if (a > 255) {
            a = 255;
        }
        fx_quad_setup_us(&q, 0x39, 1, 0x80);
        basis[3] = a0->position;
        q.col[3] = (a << 24) | 0xFFFFFF;
        q.col[2] = (a << 24) | 0xFFFFFF;
        q.col[1] = (a << 24) | 0xFFFFFF;
        q.col[0] = (a << 24) | 0xFFFFFF;
        q.uv[0][0] = 0.0f;
        q.uv[0][1] = 0.0f;
        q.uv[1][0] = 0.0f;
        q.uv[1][1] = 1.0f;
        q.uv[2][0] = 1.0f;
        q.uv[2][1] = 0.0f;
        q.uv[3][0] = 1.0f;
        q.uv[3][1] = 1.0f;
        /* 4 */
        if (fabs_asm(v->ang[2]) > 1e-5f) {
            quaternion_from_axis_angle_us(&r, a0->matrix, v->ang[2]);
            quat_rotate_vec_us(&m[1], &a0->unk_D0, &r);
            quat_rotate_vec_us(&m[2], &a0->unk_E0, &r);
        } else {
            m[1] = a0->unk_D0;
            m[2] = a0->unk_E0;
        }
        k = size * 1.25f;
        vec_scale_us(&m[0], a0->matrix, k);
        vec_scale_us(&m[1], &m[1], k);
        vec_scale_us(&m[2], &m[2], k);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                vec4_transform_us(&q.v[j], billboard_quad_corners_us[j], m);
            }
        }
        fx_quad_draw_us(&q, 0, 0);
        /* 5 */
        if (fabs_asm(v->ang[3]) > 1e-5f) {
            quaternion_from_axis_angle_us(&r, a0->matrix, v->ang[3]);
            quat_rotate_vec_us(&m[1], &a0->unk_D0, &r);
            quat_rotate_vec_us(&m[2], &a0->unk_E0, &r);
        } else {
            m[1] = a0->unk_D0;
            m[2] = a0->unk_E0;
        }
        m[3] = a0->position;
        vec_scale_us(&m[0], a0->matrix, size);
        vec_scale_us(&m[1], &m[1], size);
        vec_scale_us(&m[2], &m[2], size);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                vec4_transform_us(&q.v[j], billboard_quad_corners_us[j], m);
            }
        }
        fx_quad_draw_us(&q, 0, 0);
        q.col[3] = col | 0xFFFFFF;
        q.col[2] = col | 0xFFFFFF;
        q.col[1] = col | 0xFFFFFF;
        q.col[0] = col | 0xFFFFFF;
        vec_sub_ab(&r, camera_transform_us, &a0->position);
        vec_set_length_us(&r, &r, 0.25f);
        vec_add_ba(&m[3], &a0->position, &r);
        {
            vu0_v4 *b = basis;
            gravity_direction_us(&b[3], &cam.x, 1);
            vec_sub_ba(&b[0], camera_transform_us, &m[3]);
            vec_set_length_us(&b[0], &b[0], 1.0f);
            vec3_cross_us(&b[1], &b[0], &cam);
            vec_set_length_us(&b[1], &b[1], 1.0f);
            vec3_cross_us(&b[2], &b[1], &b[0]);
        }    /* 6 */
        if (fabs_asm(v->ang[4]) > 1e-5f) {
            quaternion_from_axis_angle_us(&t2, &basis[0], v->ang[4]);
            quat_rotate_vec_us(&m[1], &basis[1], &t2);
            quat_rotate_vec_us(&m[2], &basis[2], &t2);
        } else {
            m[1] = basis[1];
            m[2] = basis[2];
        }
        vec_scale_us(&m[0], &basis[0], size);
        vec_scale_us(&m[1], &m[1], size);
        vec_scale_us(&m[2], &m[2], size);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                vec4_transform_us(&q.v[j], billboard_quad_corners_us[j], m);
            }
        }
        fx_quad_draw_us(&q, 0, 0);

        /* 7 */
        if (fabs_asm(v->ang[5]) > 1e-5f) {
            quaternion_from_axis_angle_us(&t2, &basis[0], v->ang[5]);
            quat_rotate_vec_us(&m[1], &basis[1], &t2);
            quat_rotate_vec_us(&m[2], &basis[2], &t2);
        } else {
            m[1] = basis[1];
            m[2] = basis[2];
        }
        k = size * 0.75f;
        vec_scale_us(&m[0], &basis[0], k);
        vec_scale_us(&m[1], &m[1], k);
        vec_scale_us(&m[2], &m[2], k);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                vec4_transform_us(&q.v[j], billboard_quad_corners_us[j], m);
            }
        }
        fx_quad_draw_us(&q, 0, 0);

        a = (s32)((f32)((col >> 24) & 0xFF) * 0.2f) << 24;
        fx_quad_setup_us(&q, 0x38, 1, 0x80);
        q.col[3] = a | 0xFFFFFF;
        q.col[2] = a | 0xFFFFFF;
        q.col[1] = a | 0xFFFFFF;
        q.col[0] = a | 0xFFFFFF;
        /* 8 */
        if (fabs_asm(v->ang[1]) > 1e-5f) {
            quaternion_from_axis_angle_us(&t2, &basis[0], v->ang[1]);
            quat_rotate_vec_us(&m[1], &basis[1], &t2);
            quat_rotate_vec_us(&m[2], &basis[2], &t2);
        } else {
            m[1] = basis[1];
            m[2] = basis[2];
        }
        k = size * 1.5f;
        vec_scale_us(&m[0], &basis[0], k);
        vec_scale_us(&m[1], &m[1], k);
        vec_scale_us(&m[2], &m[2], k);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                vec4_transform_us(&q.v[j], billboard_quad_corners_us[j], m);
            }
        }
        fx_quad_draw_us(&q, 0, 0);
        if (timer_tick_short_us(&v->ray_frames) == 0) {
            world_to_screen_us(&t2.x, &a0->position);
            if (28492.0f <= t2.x && t2.x <= 37082.0f && 28492.0f <= t2.y && t2.y <= 37082.0f) {
                vu0_v4 ax;
                f32 w[4];
                vu0_v4 off;
                vu0_v4 sd;
                vu0_v4 o;
                vu0_v4 o2;
                f32 one;
                f32 W;
                f32 iW;
                f32 rx;
                f32 ry;
                f32 u;
                f32 mn;
                t2.x -= 28492.0f;
                t2.y -= 28492.0f;
                one = 1.0f;
                W = 8590.0f;
                iW = 1.0f / 8590.0f;
                c = v->ray_frames * v->ray_per_frame;
                col = (s32)(c * 64.0f) << 24;
                vec_rotate_axis_us(&ax, &cam, &d, DEG_TO_RAD(45.0f));
                fx_quad_setup_us(&q, 0xB, 1, 0x80);
                q.unk_70 = 5;
                q.uv[0][0] = 0.0f;
                q.uv[0][1] = 1.0f;
                q.uv[1][0] = 1.0f;
                q.uv[1][1] = 1.0f;
                q.uv[2][0] = 0.0f;
                q.uv[2][1] = 0.0f;
                q.uv[3][0] = 1.0f;
                q.uv[3][1] = 0.0f;
                q.col[1] = 0x104050;
                q.col[0] = 0x104050;
                q.col[3] = col | 0x104050;
                q.col[2] = col | 0x104050;
                mn = t2.x < t2.y ? t2.x : t2.y;
                u = mn * iW;
                if (u < 0.5f) {
                    w[3] = lerp_0034ACD8(0.0f, one, u * 2.0f);
                } else {
                    w[3] = lerp_0034ACD8(one, 6.0f, (u - 0.5f) * 2.0f);
                }
                ry = W - t2.y;
                mn = t2.x < ry ? t2.x : ry;
                u = mn * iW;
                if (u < 0.5f) {
                    w[2] = lerp_0034ACD8(0.0f, 1.0f, u * 2.0f);
                } else {
                    w[2] = lerp_0034ACD8(1.0f, 6.0f, (u - 0.5f) * 2.0f);
                }
                rx = W - t2.x;
                mn = rx < ry ? rx : ry;
                u = mn * iW;
                if (u < 0.5f) {
                    w[1] = lerp_0034ACD8(0.0f, 1.0f, u * 2.0f);
                } else {
                    w[1] = lerp_0034ACD8(1.0f, 6.0f, (u - 0.5f) * 2.0f);
                }
                mn = rx < t2.y ? rx : t2.y;
                u = mn * iW;
                if (u < 0.5f) {
                    w[0] = lerp_0034ACD8(0.0f, 1.0f, u * 2.0f);
                } else {
                    w[0] = lerp_0034ACD8(1.0f, 6.0f, (u - 0.5f) * 2.0f);
                }
                vec_set_length_us(&off, &d, 2.0f);
                for (i = 0; i < 4; i++) {
                    vec_set_length_us(&ax, &ax, w[i]);
                    vec3_cross_us(&sd, &d, &ax);
                    vec_set_length_us(&sd, &sd, 0.01f);
                    vec_add_ba(&o, camera_transform_us, &off);
                    vec_sub_ba(&o2, &o, &a0->position);
                    vec_add_ba(&q.v[0], &o, &sd);
                    vec_sub_ab(&q.v[1], &o, &sd);
                    vec_add_ab(&o, &a0->position, &ax);
                    vec_add_ba(&o, &o2, &o);
                    vec_scale_us(&sd, &sd, 5.0f);
                    vec_add_ab(&q.v[2], &o, &sd);
                    vec_sub_ab(&q.v[3], &o, &sd);
                    fx_quad_draw_us(&q, 0, 0);
                    if (i < 3) {
                        vec_rotate_axis_us(&ax, &ax, &d, DEG_TO_RAD(90.0f));
                    }
                }
            }
        }
        if (v->flash_frames != 0) {
          {
            vu0_v4 dd;
            vu0_v4 o;
            vu0_v4 sx;
            vu0_v4 sy;
            vu0_v4 o2;
            c = v->flash_frames * v->flash_per_frame;
            fx_quad_setup_us(&q, 0xB, 4, 0x80);
            q.col[3] = ((s32)(c * 255.0f) << 24) | 0x808080;
            q.col[2] = ((s32)(c * 255.0f) << 24) | 0x808080;
            q.col[1] = ((s32)(c * 255.0f) << 24) | 0x808080;
            q.col[0] = ((s32)(c * 255.0f) << 24) | 0x808080;
            q.uv[0][0] = 0.0f;
            q.uv[0][1] = 0.0f;
            q.uv[1][0] = 0.0f;
            q.uv[1][1] = 1.0f;
            q.uv[2][0] = 1.0f;
            q.uv[2][1] = 0.0f;
            q.uv[3][0] = 1.0f;
            q.uv[3][1] = 1.0f;
            vec_sub_ba(&t2, &a0->position, camera_transform_us);
            vec_set_length_us(&dd, &t2, 0.1f);
            vec_add_ba(&o, camera_transform_us, &dd);
            vec3_cross_us(&sx, &t2, &cam);
            vec_set_length_us(&sx, &sx, 0.075f);
            vec3_cross_us(&sy, &sx, &t2);
            vec_set_length_us(&sy, &sy, 0.075f);
            vec_add_ba(&o2, &o, &sy);
            vec_add_ab(&q.v[0], &o2, &sx);
            vec_sub_ab(&q.v[1], &o2, &sx);
            vec_sub_ab(&o2, &o, &sy);
            vec_add_ab(&q.v[2], &o2, &sx);
            vec_sub_ab(&q.v[3], &o2, &sx);
            fx_quad_draw_us(&q, 0, 0);
          }
        }
        if (v->warp_frames != 0 && v->warp_frames < 16) {
            vu0_v4 B;
            vu0_v4 C;
            vu0_v4 X;
            vu0_v4 Y;
            vu0_v4 Z;
            vu0_v4 P;
            vu0_v4 D;
            s32 j;
            s32 k;
            s32 cc;
            f32 s;
            f32 tt;
            tt = v->warp_frames * v->warp_per_frame;
            s = lerp_0034ACD8(0.5f, 0.0f, tt);
            vec_sub_ba(&t2, &a0->position, camera_transform_us);
            vec_set_length_us(&t2, &t2, 0.3f);
            vec_add_ba(&B, camera_transform_us, &t2);
            fx_quad_setup_us(&q, 0x36, 1, 0x80);
            q.gif = 0x800000004AUL;
            C = cam;
            cc = ((s32)(tt * 255.0f) << 24) | 0x808080;
            q.col[3] = cc;
            q.col[2] = cc;
            q.col[1] = cc;
            q.col[0] = cc;
            q.uv[0][0] = 0.0f;
            q.uv[0][1] = 0.0f;
            q.uv[1][0] = 0.0f;
            q.uv[1][1] = 1.0f;
            q.uv[2][0] = 1.0f;
            q.uv[2][1] = 0.0f;
            q.uv[3][0] = 1.0f;
            q.uv[3][1] = 1.0f;
            vec3_cross_us(&X, &t2, &C);
            vec_set_length_us(&X, &X, s);
            vec3_cross_us(&Y, &X, &t2);
            vec_set_length_us(&Y, &Y, s);
            vec_add_ba(&Z, &B, &Y);
            vec_add_ba(&q.v[0], &Z, &X);
            vec_sub_ab(&q.v[1], &Z, &X);
            vec_sub_ba(&Z, &B, &Y);
            vec_add_ab(&q.v[2], &Z, &X);
            vec_sub_ab(&q.v[3], &Z, &X);
            random_point_near_us(0x47, 0x31001);
            fx_quad_draw_us(&q, 0, 0);
            random_point_near_us(0x47, 0x33001);
            qzero(&P);
            for (k = 0; k < 4; k++) {
                vec_add_ba(&P, &P, &q.v[k]);
            }
            vec_scale_us(&P, &P, 0.25f);
            for (j = 0; j < 4; j++) {
                vec_sub_ba(&D, &q.v[j], &P);
                vec_scale_us(&D, &D, 0.8f);
                vec_add_ab(&D, &P, &D);
                world_to_screen_uv_us(&q.v[j], &q.uv[j][0], &q.uv[j][1]);
                if (q.uv[j][0] > 0.9f) {
                    q.uv[j][0] = 0.9f;
                } else if (q.uv[j][0] < 0.0f) {
                    q.uv[j][0] = 0.0f;
                }
                if (q.uv[j][1] > 0.9f) {
                    q.uv[j][1] = 0.9f;
                } else if (q.uv[j][1] < 0.0f) {
                    q.uv[j][1] = 0.0f;
                }
            }
            q.tex0 = fx_tex0_us(-7);
            q.unk_80 = 0xFF9000000260UL;
            q.gif = 0x8000000054UL;
            q.unk_70 = 0;
            fx_quad_draw_us(&q, 0, 0);
        }
    }
}
/* localdecomp:end func_L01_0034A280 */
