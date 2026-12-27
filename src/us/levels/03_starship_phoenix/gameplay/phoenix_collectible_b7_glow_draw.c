#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/particle.h"

/* localdecomp:start func_L03_003C3FA8 */
extern vu0_v4 D_L03_001E24C0_003C3FA8;
extern void vec_set_length_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern void vec_rotate_axis_us(void *, f32, void *, void *);
extern f32 rand_range_signed_us(f32, f32);
extern struct Particle *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);

/* Spawns count pairs of sparkle particles around position, flying with randomized speed, spin and
 * size in a spread toward a fixed point. */
void phoenix_collectible_b6_sparkle_burst_us(vu0_v4 *position, s32 count) {
    vu0_v4 velocity;
    vu0_v4 point;
    vu0_v4 direction;
    vu0_v4 axis;
    vu0_v4 offset;
    f32 size;
    s32 spin;
    s32 remaining;
    struct Particle *particle;
    vec_sub_ab(&direction, &D_L03_001E24C0_003C3FA8, position);
    vec_set_length_us(&offset, &direction, 0.3f);
    direction.z = 0.0f;
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.w = axis.z = 1.0f;
    for (remaining = 0; remaining < count; remaining++) {
        size = rand_range_us(0.5f, 2.0f);
        spin = rand_below_us(2);
        if (spin == 0) spin--;
        vec_rotate_axis_us(&velocity, rand_range_us(-1.0471975750923157f, 1.0471975750923157f), &direction, &axis);
        vec_set_length_us(&velocity, &velocity, rand_range_us(0.05f, 3.0f) * 0.01666666753590107f);
        velocity.z = rand_range_us(1.0f, 5.0f) * 0.01666666753590107f;
        vec_add_ab(&point, position, &offset);
        position->x += rand_range_signed_us(0.0f, 0.15f);
        position->y += rand_range_signed_us(0.0f, 0.15f);
        position->z += rand_range_signed_us(0.0f, 0.15f);
        particle = particle_spawn_sparkle(&point, 60, size * 0.1f, size, 0xDD10FFFF, 0, spin, &velocity, 0.002f, 0);
        if (particle) particle->draw_range = 0x74;
        particle = particle_spawn_sparkle(&point, 60, size * 0.07f, size * 0.7f, 0xDD10FFFF, 1, -spin, &velocity, 0.002f, 0);
        if (particle) particle->draw_range = 0x74;
    }
}
/* localdecomp:end func_L03_003C3FA8 */
