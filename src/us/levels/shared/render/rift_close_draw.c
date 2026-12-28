#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/render_types.h"
/* localdecomp:start func_L01_00375C70 */
#include "vu0.h"
extern f32 angle_add_us(f32, f32);
extern void rift_ring_draw(void *, s32, f32, f32, f32, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void fx_beam(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern void fx_billboard_us(void *, s32, s32, s32, f32, f32, f32);
/* Draws the closing rift: the rings narrow to nothing and the beams shorten by 0.125 units a
   frame, with the glows still on top; there is no lens. */
void rift_close_draw_us(struct Moby *obj)
{
    vu0_v4 at, center;
    RiftCloseDrawState *s = obj->pvar;
    s32 i;
    s->a -= 0.04f;
    if (s->a <= 0.0f) {
        s->a = 0.0f;
    }
    s->b -= 0.025f;
    if (s->b <= 0.0f) {
        s->b = 0.0f;
    }
    s->angle = angle_add_us(s->angle, DEG_TO_RAD(150.0f) * NTSC_FRAME_TIME);
    s->angle2 = angle_add_us(s->angle, DEG_TO_RAD(250.0f) * NTSC_FRAME_TIME);
    rift_ring_draw(&obj->position, 54, s->a, 0.5f, s->angle, 0.5f);
    rift_ring_draw(&obj->position, 54, s->b, 0.5f, s->angle2, 0.5f);
    rift_ring_draw(&obj->position, 54, s->radius, 0.5f, -s->angle, 0.8f);
    rift_ring_draw(&obj->position, 54, s->radius, 0.5f, s->angle, 0.8f);
    s->radius -= 0.125f;
    if (s->radius < 0.0f) {
        s->radius = 0.0f;
    }
    for (i = 0; i < 24; i++) {
        vec_rotate_axis_us(&s->result[i], &s->result[i], &s->direction[i], s->angles[i]);
        vec_set_length_us(&s->result[i], &s->result[i], s->radius);
        vec_add_ab(&at, &s->result[i], &obj->position);
        center = obj->position;
        fx_beam(&at, &center, 18, 1, 0x2020FF, 0x2020FF, 0x1FFF2020, 0x1FFF2020, 0.08f, 3.0f, s->phase);
    }
    s->phase -= rand_range_us(0.025f, 0.035f);
    if (s->phase <= -8.0f) {
        s->phase += 8.0f;
    }
    fx_billboard_us(&obj->position, 57, 0x4FFFFFFF, 1, 0.25f, 0.0f, rand_angle_us());
    fx_billboard_us(&obj->position, 11, 0x3FFF2040, 3, 0.3f, 0.01f, rand_angle_us());
    fx_billboard_us(&obj->position, 57, 0x4FFFFFFF, 1, 0.27f, 0.0f, rand_angle_us());
    fx_billboard_us(&obj->position, 11, 0x3FFF2040, 1, 0.35f, 0.01f, rand_angle_us());
}
/* localdecomp:end func_L01_00375C70 */
