#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001e2440.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/particle.h"


/* localdecomp:start func_L03_003C7C48 */
extern u8 camera_position[];
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern f32 rand_range_signed(f32, f32);
extern struct Particle *particle_spawn_sparkle(f32 *, f32, s32, f32, f32, s32, s32, s32, f32 *, s32);

/* Throws count pairs of yellow sparkles from a point, each pair flying within 60 degrees of the
   horizontal direction towards the camera with some upward speed, the two spinning opposite
   ways. Each round also moves the caller's point randomly by up to 0.15 on every axis. */
void phoenix_collectible_b8_sparkle_burst(f32 *center, s32 count) {
    f32 velocity[4], origin[4];
    Vec4f to_camera;
    Vec4f up_axis;
    f32 camera_offset[4];
    f32 size, zero, angle, speed_scale;
    s32 spin;
    s32 i;
    struct Particle *particle;
    vec_sub_ab(&to_camera, camera_position, center);
    vec_set_length(camera_offset, &to_camera, 0.3f);
    to_camera.z = 0;
    up_axis.x = 0;
    up_axis.y = 0;
    up_axis.z = 1.0f;
    up_axis.w = 1.0f;
    i = 0;
    if (count > 0) {
    speed_scale = 0.020000001f;
    zero = to_camera.z;
    for (; i < count; i++) {
        size = rand_range(0.5f, 2.0f);
        spin = rand_below(2);
        if (!spin) spin--;
        angle = rand_range(-1.0471976f, 1.0471976f);
        vec_rotate_axis(velocity, &to_camera, &up_axis, angle);
        vec_set_length(velocity, velocity, rand_range(0.05f, 3.0f) * speed_scale);
        velocity[2] = rand_range(1.0f, 5.0f) * speed_scale;
        vec_add_ab(origin, center, camera_offset);
        center[0] += rand_range_signed(zero, 0.15f);
        center[1] += rand_range_signed(zero, 0.15f);
        center[2] += rand_range_signed(zero, 0.15f);
        particle = particle_spawn_sparkle(origin, size * 0.1f, 0x32, size, 0.0028800003f, 0xDD10FFFF, 0, spin, velocity, 0);
        if (particle) particle->draw_range = 0x74;
        particle = particle_spawn_sparkle(origin, size * 0.07f, 0x32, size * 0.7f, 0.0028800003f, 0xDD10FFFF, 1, -spin, velocity, 0);
        if (particle) particle->draw_range = 0x74;
    }
    }
}
/* localdecomp:end func_L03_003C7C48 */
