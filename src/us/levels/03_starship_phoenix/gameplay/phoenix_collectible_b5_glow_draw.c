#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `phoenix_collectible_b4_sparkle_burst`. Constants changed from PAL to NTSC-U:
 * 0.02 -> 0.0166667; 0.00288 -> 0.002; 50 -> 60.
 */
#include "vu0.h"
#include "structs/vector.h"

/* localdecomp:start func_L03_003C21A8 */
extern u8 D_L03_001E24C0_003C21A8[];
extern void vec_set_length_us(void *, void *, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern f32 rand_range_signed_us(f32, f32);
extern struct Particle *particle_spawn_sparkle(f32 *, f32, s32, f32, f32, s32, s32, s32, f32 *, s32);

/* Throws count pairs of yellow sparkles from a point, each pair flying within 60 degrees of the
   horizontal direction towards the camera with some upward speed, the two spinning opposite ways.
   Each round also moves the caller's point randomly by up to 0.15 on every axis. */
void phoenix_collectible_b4_sparkle_burst_us(f32 *pos, s32 count) {
    f32 velocity[4], origin[4];
    Vec4f direction;
    Vec4f axis;
    f32 offset[4];
    f32 size, zero, angle, k;
    s32 sign;
    s32 i;
    struct Particle *p;
    vec_sub_ab(&direction, D_L03_001E24C0_003C21A8, pos);
    vec_set_length_us(offset, &direction, 0.3f);
    direction.z = 0;
    axis.x = 0;
    axis.y = 0;
    axis.z = 1.0f;
    axis.w = 1.0f;
    i = 0;
    if (count > 0) {
    k = NTSC_FRAME_TIME;
    zero = direction.z;
    for (; i < count; i++) {
        size = rand_range_us(0.5f, 2.0f);
        sign = rand_below_us(2);
        if (!sign) sign--;
        angle = rand_range_us(-DEG_TO_RAD(60.0f), DEG_TO_RAD(60.0f));
        vec_rotate_axis_us(velocity, &direction, &axis, angle);
        vec_set_length_us(velocity, velocity, rand_range_us(0.05f, 3.0f) * k);
        velocity[2] = rand_range_us(1.0f, 5.0f) * k;
        vec_add_ab(origin, pos, offset);
        pos[0] += rand_range_signed_us(zero, 0.15f);
        pos[1] += rand_range_signed_us(zero, 0.15f);
        pos[2] += rand_range_signed_us(zero, 0.15f);
        p = particle_spawn_sparkle(origin, size * 0.1f, 0x3C, size, 0.00200000009f, 0xDD10FFFF, 0, sign, velocity, 0);
        if (p) p->draw_range = 0x74;
        p = particle_spawn_sparkle(origin, size * 0.07f, 0x3C, size * 0.7f, 0.00200000009f, 0xDD10FFFF, 1, -sign, velocity, 0);
        if (p) p->draw_range = 0x74;
    }
    }
}
/* localdecomp:end func_L03_003C21A8 */
