#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
/* localdecomp:start func_L03_003B4B38 */
#include "vu0.h"

extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern void vec_random_direction_length(void *, f32, f32);
extern struct Particle *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);

/* Spawns a burst of count pairs of sparkle particles in two colors, flying out from a point in
   random directions and spinning opposite ways. */
void ring_projectile_burst_us(vu0_v4 *position, s32 count, s32 color1, s32 color2) {
    vu0_v4 point;
    vu0_v4 velocity;
    vu0_v4 *pt = &point;
    f32 size;
    s32 spin;
    s32 i;
    struct Particle *particle;

    point = *position;
    for (i = 0; i < count; i++) {
        size = rand_range_us(1.0f, 2.0f);
        spin = rand_below_us(2);
        if (spin == 0) {
            spin--;
        }
        vec_random_direction_length(&velocity, 0.05f, 0.25f);
        particle = particle_spawn_sparkle(pt, 0x14, size * 0.1f, size, color1, 0, spin, &velocity, 0.00200000009f, 0);
        if (particle) {
            particle->draw_range = 0x74;
        }
        particle = particle_spawn_sparkle(pt, 0x14, size * 0.07f, size * 0.7f, color2, 1, -spin, &velocity, 0.00200000009f, 0);
        if (particle) {
            particle->draw_range = 0x74;
        }
    }
}
/* localdecomp:end func_L03_003B4B38 */
