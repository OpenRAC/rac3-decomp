#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/render_types.h"

extern vu0_v4 camera_transform_us;
extern vu0_v4 hero_gravity_down_us;
extern void fx_quad_setup_us(void *, s32, s32, s32);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void random_point_near_us(s32, unsigned long);
extern void fx_quad_draw_us(void *, s32, s32);
extern void world_to_screen_uv_us(void *, f32 *, f32 *);

/* localdecomp:start func_L01_003753F8 */
/* Draws the open rift: a distorting lens built from 32 ribbon segments, four rings, 24 beams
   reaching out from the center, and several glows. It also advances the animation values in the
   rift's pvars. */
void rift_open_draw_us(struct Moby *obj) {
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern f32 angle_add_us(f32, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void rift_ring_draw(void *, s32, f32, f32, f32, f32);
    extern void vec_rotate_axis_us(void *, void *, void *, f32);
    extern void fx_beam(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern void fx_billboard_us(void *, s32, s32, s32, f32, f32, f32);
    vu0_v4 v0, dir, side, up, base, start, prev, cur, tmp;
    RiftLensPacket pk;
    RiftPvars *s = obj->pvar;
    f32 t = s->openness;
    f32 shrink, ang, sn, cs, grow, lim;
    s32 j, k, n;

    if (1.0f < t) {
        s->openness = 1.0f;
    } else if (t < 0.0f) {
        s->openness = 0.0f;
    }
    {
        f32 ease = (1.0f - fast_cos_us(t * 3.1415927f)) * 0.5f;
        shrink = ease * 0.6f;
    }
    vec_sub_ab(&dir, &obj->position, &camera_transform_us);
    vec_set_length_us(&dir, &dir, s->openness + 0.5f);
    vec_set_length_us(&up, &hero_gravity_down_us, 1.0f);
    vec3_cross_us(&up, &dir, &up);
    vec_set_length_us(&up, &up, s->openness + 1.0f);
    vec3_cross_us(&side, &up, &dir);
    vec_set_length_us(&side, &side, s->openness + 0.5f);
    vec_set_length_us(&v0, &up, -0.05f);
    vec_add_ba(&base, &obj->position, &v0);
    vec_add_ba(&start, &base, &dir);
    vec_scale_us(&v0, &dir, -0.05f);
    vec_add_ab(&base, &base, &dir);
    ang = s->spin = angle_add_us(s->spin, DEG_TO_RAD(40.0f) * NTSC_FRAME_TIME);
    {
        s32 i;

        i = 0;
        do {
            cur = base;
            sn = fast_cos_us(ang);
            cs = fast_sin_us(ang);
            if (sn != 0.0f) {
                vec_scale_us(&tmp, &up, sn);
                vec_add_ab(&cur, &cur, &tmp);
            }
            if (cs != 0.0f) {
                vec_scale_us(&tmp, &side, cs);
                vec_add_ab(&cur, &cur, &tmp);
            }
            if (i != 0) {
                fx_quad_setup_us(&pk, 0x4D, 1, 0x80);
                pk.tag = 0x800000004A;
                pk.v[0] = prev;
                pk.v[1] = cur;
                pk.color[3] = 0x80808080;
                pk.color[2] = 0x80808080;
                pk.color[1] = 0x80808080;
                pk.color[0] = 0x80808080;
                pk.uv[0][0] = 0.0f; pk.uv[0][1] = 0.0f;
                pk.uv[1][0] = 1.0f; pk.uv[1][1] = 0.0f;
                pk.uv[2][0] = 0.0f; pk.uv[2][1] = 1.0f;
                pk.uv[3][0] = 1.0f; pk.uv[3][1] = 1.0f;
                pk.v[2] = start;
                pk.v[3] = start;
                random_point_near_us(0x47, 0x31001);
                fx_quad_draw_us(&pk, 0, 0);
                for (j = 0; j < 4; j++) {
                    world_to_screen_uv_us(&pk.v[j], &pk.uv[j][0], &pk.uv[j][1]);
                }
                tmp.x = (pk.uv[0][0] + pk.uv[1][0]) * 0.5f;
                tmp.y = (pk.uv[0][1] + pk.uv[1][1]) * 0.5f;
                for (k = 2; k < 4; k++) {
                    pk.uv[k][0] += (tmp.x - pk.uv[k][0]) * shrink;
                    pk.uv[k][1] += (tmp.y - pk.uv[k][1]) * shrink;
                }
                fx_quad_setup_us(&pk, -1, 1, 0x80);
                pk.unk_70 = 5;
                pk.tag = 0x8000000054;
                random_point_near_us(0x47, 0x53001);
                fx_quad_draw_us(&pk, 0, 0);
                random_point_near_us(0x47, 0x5360B);
            }
            prev = cur;
            ang = angle_add_us(ang, 0.19634955f);
            i++;
        } while (i < 33);
    }
    s->a -= 0.04f;
    if (s->a <= 0.1f) {
        s->a = s->scale * 2.25f;
    }
    s->b -= 0.025f;
    if (s->b <= 0.1f) {
        s->b = s->scale * 2.25f;
    }
    s->angle = angle_add_us(s->angle, DEG_TO_RAD(150.0f) * NTSC_FRAME_TIME);
    s->angle2 = angle_add_us(s->angle, DEG_TO_RAD(250.0f) * NTSC_FRAME_TIME);
    rift_ring_draw(&obj->position, 54, s->a, 0.5f, s->angle, 0.8f);
    rift_ring_draw(&obj->position, 54, s->b, 0.5f, s->angle2, 0.8f);
    rift_ring_draw(&obj->position, 54, s->scale * 2.27f, 0.5f, -s->angle, 0.8f);
    rift_ring_draw(&obj->position, 54, s->scale * 2.27f, 0.5f, s->angle, 0.8f);
    for (n = 0; n < 24; n++) {
        vec_rotate_axis_us(&s->result[n], &s->result[n], &s->direction[n], s->angles[n]);
        grow = s->radius + 0.03f;
        lim = s->scale * 3.0f;
        s->radius = grow;
        if (lim < grow) {
            s->radius = lim;
        }
        vec_set_length_us(&s->result[n], &s->result[n], s->radius);
        vec_add_ab(&cur, &s->result[n], &obj->position);
        tmp = obj->position;
        fx_beam(&cur, &tmp, 18, 1, 0x2020FF, 0x2020FF, 0x2FFF2020, 0x2FFF2020,
                          s->scale * 0.08f, s->scale * 3.0f, s->phase);
    }
    s->phase -= rand_range_us(0.025f, 0.035f);
    if (s->phase <= -8.0f) {
        s->phase += 8.0f;
    }
    fx_billboard_us(&obj->position, 57, 0x4FFFFFFF, 1, s->scale * 0.25f * 1.3f, 0.0f, rand_angle_us());
    fx_billboard_us(&obj->position, 11, 0x3FFF2040, 3, s->scale * 0.3f * 1.3f, 0.01f, rand_angle_us());
    fx_billboard_us(&obj->position, 57, 0x4FFFFFFF, 1, s->scale * 0.27f * 1.3f, 0.0f, rand_angle_us());
    fx_billboard_us(&obj->position, 11, 0x3FFF2040, 1, s->scale * 0.35f * 1.3f, 0.01f, rand_angle_us());
}
/* localdecomp:end func_L01_003753F8 */
