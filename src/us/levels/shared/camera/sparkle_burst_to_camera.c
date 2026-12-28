#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/particle.h"
extern void sparkle_burst_to_camera_us(void *, s32);

/* localdecomp:start func_L03_00349958 */
extern vu0_v4 D_L03_001E24C0_00349958;
extern void vec_set_length_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern f32 rand_range_signed_us(f32, f32);
extern struct Particle *particle_spawn_sparkle(void *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind, s32 spin, void *velocity, f32 unk, s32 delay);

/* Throws count pairs of sparkle particles from a position, fanned out around the direction of the
   camera and tossed upward. */
void sparkle_burst_to_camera_us(void *arg0, s32 count) {
    f32 *position = arg0;
    vu0_v4 velocity, at, delta, axis, base;
    f32 size, angle, z, dt;
    s32 spin, i;
    struct Particle *p;
    vec_sub_ab(&delta, &D_L03_001E24C0_00349958, position);
    vec_set_length_us(&base, &delta, 0.3f);
    delta.z = 0.0f;
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    axis.w = 1.0f;
    i = 0;
    if (count > 0) {
        dt = NTSC_FRAME_TIME;
        z = delta.z;
        while (i < count) {
            size = rand_range_us(0.5f, 2.0f);
            spin = rand_below_us(2);
            if (spin == 0) spin--;
            angle = rand_range_us(-DEG_TO_RAD(60.0f), DEG_TO_RAD(60.0f));
            vec_rotate_axis_us(&velocity, &delta, &axis, angle);
            vec_set_length_us(&velocity, &velocity, rand_range_us(0.05f, 3.0f) * dt);
            velocity.z = rand_range_us(1.0f, 5.0f) * dt;
            vec_add_ab(&at, position, &base);
            position[0] += rand_range_signed_us(z, 0.15f);
            position[1] += rand_range_signed_us(z, 0.15f);
            position[2] += rand_range_signed_us(z, 0.15f);
            p = particle_spawn_sparkle(&at, 60, size * 0.1f, size, 0xDD10FF10, 0, spin, &velocity, 0.00200000009f, 0);
            if (p) p->draw_range = 0x74;
            p = particle_spawn_sparkle(&at, 60, size * 0.07f, size * 0.7f, 0xDD10FF10, 1, -spin, &velocity, 0.00200000009f, 0);
            if (p) p->draw_range = 0x74;
            i++;
        }
    }
}
/* localdecomp:end func_L03_00349958 */
