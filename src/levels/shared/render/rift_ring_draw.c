#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d7c50.h"
#include "names/variants/levels/shared/render/rift_ring_draw.h"

/* localdecomp:start func_L01_00376178 */
#include "vu0.h"
typedef struct {
    vu0_v4 v[4]; u32 color[4]; f32 uv[4][2];
    u8 pad70[0x18]; unsigned long tag;
} RiftRingPacket;
typedef struct {
    RiftRingPacket draw;
    vu0_v4 basis[3]; vu0_v4 pos; vu0_v4 delta; vu0_v4 matrix[3];
} RiftRingWork;
typedef int u128_00376178 __attribute__((mode(TI)));
extern vu0_v4 camera_transform;
extern vu0_v4 hero_gravity_down;
extern vu0_v4 billboard_quad_corners[];
extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec_set_length_00376178(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_quad_draw(void *, s32, s32);
extern void world_to_screen_uv(void *, f32 *, f32 *);

/* Draws one of the rift's rings: a camera-facing quad of the given texture, rolled by angle and
   moved offset units toward the camera, then a second pass that fills it with a copy of the
   frame. stretch scales each corner's distance from the center when picking that copy's
   coordinates. */
void rift_ring_draw(void *position, s32 texture, f32 size, f32 offset, f32 angle, f32 stretch) {
    RiftRingWork work;
    s32 i;
    fx_quad_setup(&work.draw, texture, 1, 0x80);
    work.draw.tag = 0x800000004A;
    work.draw.color[3] = 0x80808080;
    work.draw.color[2] = 0x80808080;
    work.draw.color[1] = 0x80808080;
    work.draw.color[0] = 0x80808080;
    *(u128_00376178 *)&work.pos = *(u128_00376178 *)position;
    work.draw.uv[0][0] = 0; work.draw.uv[0][1] = 0;
    work.draw.uv[1][0] = 0; work.draw.uv[1][1] = 1;
    work.draw.uv[2][0] = 1; work.draw.uv[2][1] = 0;
    work.draw.uv[3][0] = 1; work.draw.uv[3][1] = 1;
    vec_sub_ab(&work.basis[0], &camera_transform, &work.pos);
    vec_set_length_00376178(&work.basis[0], &work.basis[0], 1.0f);
    vec3_cross(&work.basis[1], &work.basis[0], &hero_gravity_down);
    vec_set_length_00376178(&work.basis[1], &work.basis[1], 1.0f);
    vec3_cross(&work.basis[2], &work.basis[1], &work.basis[0]);
    if (angle != 0.0f) {
        *(u128_00376178 *)&work.delta = 0;
        work.delta.x = angle;
        mat3_from_euler_vu0(work.matrix, &work.delta);
        matrix_multiply(work.basis, work.basis, work.matrix);
    }
    vec_scale(&work.delta, work.basis, offset);
    vec_add_ab(&work.pos, &work.pos, &work.delta);
    for (i = 0; i < 4; i++) {
        vec_scale(&work.draw.v[i], &billboard_quad_corners[i], size);
        vec4_transform(&work.draw.v[i], &work.draw.v[i], work.basis);
    }
    packet_set_gs_register(0x47, 0x31001);
    fx_quad_draw(&work.draw, 0, 0);
    {
        s32 k;
        s32 j;
        *(u128_00376178 *)&work.matrix[0] = *(u128_00376178 *)&work.draw.v[0];
        for (k = 1; k < 4; k++) vec_add_ba(&work.matrix[0], &work.matrix[0], &work.draw.v[k]);
        vec_scale(&work.matrix[0], &work.matrix[0], 0.25f);
        for (j = 0; j < 4; j++) {
            vec_sub_ab(&work.matrix[1], &work.draw.v[j], &work.matrix[0]);
            vec_scale(&work.matrix[1], &work.matrix[1], stretch);
            vec_add_ab(&work.matrix[1], &work.matrix[0], &work.matrix[1]);
            world_to_screen_uv(&work.matrix[1], &work.draw.uv[j][0], &work.draw.uv[j][1]);
        }
    }
    fx_quad_setup(&work.draw, -1, 1, 0x80);
    work.draw.tag = 0x2000000054;
    packet_set_gs_register(0x47, 0x53001);
    fx_quad_draw(&work.draw, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L01_00376178 */

/* localdecomp:start func_L01_00376490 */
/* `rift_open_draw` (wave 14 retry r83, from r53's 8-diff first draft): the ribbon loop is the matched sibling
 * `nitro_blast_implosion_draw`'s form, i = 0; do { ... i++; } while (i < 33); with i declared in the loop's own block and the
 * 24-entry loop counting with n. gcse's PRE then hoists i + 1 above the if (i != 0) block as retail does, and the
 * reaching registers (and so reload's stack slots) come in retail's order. */
typedef struct {
    vu0_v4 v[4]; u32 color[4]; f32 uv[4][2];
    unsigned long x70; u8 pad78[0x10]; unsigned long tag;
} RiftLensPacket;
typedef struct {
    u8 pad0[0x40]; f32 phase, radius; u8 pad48[0x20];
    f32 scale; u8 pad6C[4];
    f32 a, b, angle, angle2, t; u8 pad84[4]; f32 spin; u8 pad8C[0x14];
    vu0_v4 direction[24], result[24]; f32 angles[24];
} RiftPvars;
/* Draws the open rift: a distorting lens built from 32 ribbon segments, four rings, 24 beams
   reaching out from the center, and several glows. It also advances the animation values in the
   rift's pvars. */
void rift_open_draw(u8 *obj) {
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 angle_add(f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern void fx_beam(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);
    vu0_v4 v0, dir, side, up, base, start, prev, cur, tmp;
    RiftLensPacket packet;
    RiftPvars *vars = *(RiftPvars **)(obj + 0x68);
    f32 openness = vars->t;
    f32 lens_pull, segment_angle, sine, cosine, ray_length, ray_limit;
    s32 j, k, n;

    if (1.0f < openness) {
        vars->t = 1.0f;
    } else if (openness < 0.0f) {
        vars->t = 0.0f;
    }
    lens_pull = (1.0f - fast_cos(openness * 3.1415927f)) * 0.5f * 0.6f;
    vec_sub_ab(&dir, obj + 0x10, &camera_transform);
    vec_set_length(&dir, &dir, vars->t + 0.5f);
    vec_set_length(&up, &hero_gravity_down, 1.0f);
    vec3_cross(&up, &dir, &up);
    vec_set_length(&up, &up, vars->t + 1.0f);
    vec3_cross(&side, &up, &dir);
    vec_set_length(&side, &side, vars->t + 0.5f);
    vec_set_length(&v0, &up, -0.05f);
    vec_add_ba(&base, obj + 0x10, &v0);
    vec_add_ba(&start, &base, &dir);
    vec_scale(&v0, &dir, -0.05f);
    vec_add_ab(&base, &base, &dir);
    segment_angle = vars->spin = angle_add(vars->spin, 0.0139626348f);
    {
        s32 i;

        i = 0;
        do {
            *(vu0_q *)&cur = *(vu0_q *)&base;
            sine = fast_cos(segment_angle);
            cosine = fast_sin(segment_angle);
            if (sine != 0.0f) {
                vec_scale(&tmp, &up, sine);
                vec_add_ab(&cur, &cur, &tmp);
            }
            if (cosine != 0.0f) {
                vec_scale(&tmp, &side, cosine);
                vec_add_ab(&cur, &cur, &tmp);
            }
            if (i != 0) {
                fx_quad_setup(&packet, 0x4D, 1, 0x80);
                packet.tag = 0x800000004A;
                *(vu0_q *)&packet.v[0] = *(vu0_q *)&prev;
                *(vu0_q *)&packet.v[1] = *(vu0_q *)&cur;
                packet.color[3] = 0x80808080;
                packet.color[2] = 0x80808080;
                packet.color[1] = 0x80808080;
                packet.color[0] = 0x80808080;
                packet.uv[0][0] = 0.0f; packet.uv[0][1] = 0.0f;
                packet.uv[1][0] = 1.0f; packet.uv[1][1] = 0.0f;
                packet.uv[2][0] = 0.0f; packet.uv[2][1] = 1.0f;
                packet.uv[3][0] = 1.0f; packet.uv[3][1] = 1.0f;
                *(vu0_q *)&packet.v[2] = *(vu0_q *)&start;
                *(vu0_q *)&packet.v[3] = *(vu0_q *)&start;
                packet_set_gs_register(0x47, 0x31001);
                fx_quad_draw(&packet, 0, 0);
                for (j = 0; j < 4; j++) {
                    world_to_screen_uv(&packet.v[j], &packet.uv[j][0], &packet.uv[j][1]);
                }
                tmp.x = (packet.uv[0][0] + packet.uv[1][0]) * 0.5f;
                tmp.y = (packet.uv[0][1] + packet.uv[1][1]) * 0.5f;
                for (k = 2; k < 4; k++) {
                    packet.uv[k][0] += (tmp.x - packet.uv[k][0]) * lens_pull;
                    packet.uv[k][1] += (tmp.y - packet.uv[k][1]) * lens_pull;
                }
                fx_quad_setup(&packet, -1, 1, 0x80);
                packet.x70 = 5;
                packet.tag = 0x8000000054;
                packet_set_gs_register(0x47, 0x53001);
                fx_quad_draw(&packet, 0, 0);
                packet_set_gs_register(0x47, 0x5360B);
            }
            *(vu0_q *)&prev = *(vu0_q *)&cur;
            segment_angle = angle_add(segment_angle, 0.19634955f);
            i++;
        } while (i < 33);
    }
    vars->a -= 0.04f;
    if (vars->a <= 0.1f) {
        vars->a = vars->scale * 2.25f;
    }
    vars->b -= 0.025f;
    if (vars->b <= 0.1f) {
        vars->b = vars->scale * 2.25f;
    }
    vars->angle = angle_add(vars->angle, 0.052359879f);
    vars->angle2 = angle_add(vars->angle, 0.087266468f);
    rift_ring_draw(obj + 0x10, 54, vars->a, 0.5f, vars->angle, 0.8f);
    rift_ring_draw(obj + 0x10, 54, vars->b, 0.5f, vars->angle2, 0.8f);
    rift_ring_draw(obj + 0x10, 54, vars->scale * 2.27f, 0.5f, -vars->angle, 0.8f);
    rift_ring_draw(obj + 0x10, 54, vars->scale * 2.27f, 0.5f, vars->angle, 0.8f);
    for (n = 0; n < 24; n++) {
        vec_rotate_axis(&vars->result[n], &vars->result[n], &vars->direction[n], vars->angles[n]);
        ray_length = vars->radius + 0.03f;
        ray_limit = vars->scale * 3.0f;
        vars->radius = ray_length;
        if (ray_limit < ray_length) {
            vars->radius = ray_limit;
        }
        vec_set_length(&vars->result[n], &vars->result[n], vars->radius);
        vec_add_ab(&cur, &vars->result[n], obj + 0x10);
        *(vu0_q *)&tmp = *(vu0_q *)(obj + 0x10);
        fx_beam(&cur, &tmp, 18, 1, 0x2020FF, 0x2020FF, 0x2FFF2020, 0x2FFF2020,
                          vars->scale * 0.08f, vars->scale * 3.0f, vars->phase);
    }
    vars->phase -= rand_range(0.025f, 0.035f);
    if (vars->phase <= -8.0f) {
        vars->phase += 8.0f;
    }
    fx_billboard(obj + 0x10, 57, 0x4FFFFFFF, 1, vars->scale * 0.25f * 1.3f, 0.0f, rand_angle());
    fx_billboard(obj + 0x10, 11, 0x3FFF2040, 3, vars->scale * 0.3f * 1.3f, 0.01f, rand_angle());
    fx_billboard(obj + 0x10, 57, 0x4FFFFFFF, 1, vars->scale * 0.27f * 1.3f, 0.0f, rand_angle());
    fx_billboard(obj + 0x10, 11, 0x3FFF2040, 1, vars->scale * 0.35f * 1.3f, 0.01f, rand_angle());
}
/* localdecomp:end func_L01_00376490 */

/* localdecomp:start func_L01_00376D08 */
#include "vu0.h"
typedef struct {
    u8 pad[0x40]; f32 phase, radius; u8 pad48[0x28];
    f32 a, b, angle, angle2; u8 pad80[0x20];
    vu0_v4 direction[24], result[24]; f32 angles[24];
} State_00376D08;
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad20[0x48]; State_00376D08 *state; } RiftMoby;
extern f32 angle_add(f32, f32);
extern void rift_ring_draw(void *, s32, f32, f32, f32, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void fx_beam(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);
/* Draws the closing rift: the rings narrow to nothing and the beams shorten by 0.125 units a
   frame, with the glows still on top; there is no lens. */
void rift_close_draw(RiftMoby *obj)
{
    vu0_v4 ray_end, center;
    State_00376D08 *vars = obj->state;
    s32 i;
    vars->a -= 0.04f;
    if (vars->a <= 0.0f) vars->a = 0.0f;
    vars->b -= 0.025f;
    if (vars->b <= 0.0f) vars->b = 0.0f;
    vars->angle = angle_add(vars->angle, 0.052359879f);
    vars->angle2 = angle_add(vars->angle, 0.087266468f);
    rift_ring_draw(&obj->pos, 54, vars->a, 0.5f, vars->angle, 0.5f);
    rift_ring_draw(&obj->pos, 54, vars->b, 0.5f, vars->angle2, 0.5f);
    rift_ring_draw(&obj->pos, 54, vars->radius, 0.5f, -vars->angle, 0.8f);
    rift_ring_draw(&obj->pos, 54, vars->radius, 0.5f, vars->angle, 0.8f);
    vars->radius -= 0.125f;
    if (vars->radius < 0.0f) vars->radius = 0.0f;
    for (i = 0; i < 24; i++) {
        vec_rotate_axis(&vars->result[i], &vars->result[i], &vars->direction[i], vars->angles[i]);
        vec_set_length(&vars->result[i], &vars->result[i], vars->radius);
        vec_add_ab(&ray_end, &vars->result[i], &obj->pos);
        *(vu0_q *)&center = *(vu0_q *)&obj->pos;
        fx_beam(&ray_end, &center, 18, 1, 0x2020FF, 0x2020FF, 0x1FFF2020, 0x1FFF2020, 0.08f, 3.0f, vars->phase);
    }
    vars->phase -= rand_range(0.025f, 0.035f);
    if (vars->phase <= -8.0f) vars->phase += 8.0f;
    fx_billboard(&obj->pos, 57, 0x4FFFFFFF, 1, 0.25f, 0.0f, rand_angle());
    fx_billboard(&obj->pos, 11, 0x3FFF2040, 3, 0.3f, 0.01f, rand_angle());
    fx_billboard(&obj->pos, 57, 0x4FFFFFFF, 1, 0.27f, 0.0f, rand_angle());
    fx_billboard(&obj->pos, 11, 0x3FFF2040, 1, 0.35f, 0.01f, rand_angle());
}
/* localdecomp:end func_L01_00376D08 */

/* localdecomp:start func_L01_003770A8 */
__asm__(".extern D_L01_001DDAD4, 4");
__asm__(".extern D_L01_001DDAE0, 4");
__asm__(".extern D_L01_001DDAEC, 4");
__asm__(".extern D_L01_001DDAE4, 4");
__asm__(".extern D_L01_001DDAF0, 4");
__asm__(".extern D_L01_001DDAE8, 4");
__asm__(".extern D_L01_001DDAF4, 4");
__asm__(".extern D_L01_001DDAF8, 4");

typedef struct {
    u8 pad0[0x10];
    f32 pos[4];       /* 0x10 */
    u8 pad20[0x68 - 0x20];
    u8 *state;        /* 0x68 */
} M_3770A8;

extern f32 rift_flight_spin_degrees;   /* spin of the first billboard, degrees a frame */
extern f32 rift_disc_a_roll;
extern f32 rift_disc_a_uv_angle;
extern f32 rift_disc_b_roll;
extern f32 rift_disc_b_uv_angle;
extern f32 rift_disc_c_roll;
extern f32 rift_disc_c_uv_angle;
extern f32 rift_flight_size;   /* the drawn size */
extern f32 angle_add(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);
extern void fx_masked_disc(void *, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* rift_flight_draw: the rift's in-flight draw within 96 u of the view */
void rift_flight_draw(M_3770A8 *obj) {
    f32 *position = obj->pos;
    f32 *pvars = (f32 *)obj->state;
    f32 glow_size;
    f32 glow_roll;

    pvars[12] = angle_add(pvars[12], rift_flight_spin_degrees * 0.017453292f);
    rift_disc_a_roll = angle_add(rift_disc_a_roll, rand_range(-0.5f, -1.0f) * 0.017453292f);
    rift_disc_a_uv_angle = angle_add(rift_disc_a_uv_angle, rand_range(-1.0f, -2.0f) * 0.017453292f);
    rift_disc_b_roll = angle_add(rift_disc_b_roll, rand_range(-1.0f, -1.5f) * 0.017453292f);
    rift_disc_b_uv_angle = angle_add(rift_disc_b_uv_angle, rand_range(-1.5f, -2.5f) * 0.017453292f);
    rift_disc_c_roll = angle_add(rift_disc_c_roll, rand_range(-0.5f, -1.5f) * 0.017453292f);
    rift_disc_c_uv_angle = angle_add(rift_disc_c_uv_angle, rand_range(-0.5f, -1.5f) * 0.017453292f);
    fx_billboard(position, 76, 0x6FFF4040, 1, rift_flight_size * 1.2f, 0.01f, rift_disc_b_uv_angle);
    fx_billboard(position, 76, 0x7FFF0032, 1, rift_flight_size * 0.7f, 0.01f, -rift_disc_a_uv_angle);
    fx_billboard(position, 76, 0x7F701010, 1, rift_flight_size * 0.2f, 0.01f, rift_disc_a_uv_angle);
    fx_billboard(position, 75, 0x7F204080, 1, rift_flight_size * 0.7f, 0.01f, rift_disc_b_uv_angle);
    fx_masked_disc(position, 71, 72, 0x4FFF0032, 0, rift_flight_size, 1.0f, 1.4f, rift_disc_a_roll, rift_disc_a_uv_angle, 0.0f);
    fx_masked_disc(position, 71, 72, 0x4F804020, 0, rift_flight_size, 1.0f, 1.4f, rift_disc_b_roll, rift_disc_b_uv_angle, 0.05f);
    fx_masked_disc(position, 71, 72, 0x4F20207F, 0, rift_flight_size, 1.0f, 1.4f, rift_disc_c_roll, rift_disc_c_uv_angle, 0.1f);
    glow_size = rift_flight_size * 1.4f;
    glow_roll = rand_angle();
    fx_billboard(position, 11, 0x3FFF2040, 1, glow_size, 0.01f, glow_roll);
}
/* localdecomp:end func_L01_003770A8 */
