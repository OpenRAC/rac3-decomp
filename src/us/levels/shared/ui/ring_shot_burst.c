#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/particle.h"

/* localdecomp:start func_L03_003B7300 */
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern void vec_random_direction_length(f32 *, f32, f32);
extern struct Particle *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);

/* Spawns count pairs of sparkle particles at the given position, with random size, spin and
 * velocity, tinted by colour1 and colour2, and sets a flag byte on each effect. */
void ring_shot_burst_us(vu0_v4 *position, s32 count, s32 colour1, s32 colour2)
{
    vu0_v4 pos, velocity;
    s32 i;
    f32 size;
    s32 spin;
    struct Particle *effect;

    pos = *position;
    position = &pos;
    for (i = 0; i < count; i++) {
        size = rand_range_us(1.0f, 2.0f);
        spin = rand_below_us(2);
        if (spin == 0) {
            spin--;
        }
        vec_random_direction_length((f32 *)&velocity, 0.05f, 0.25f);
        effect = particle_spawn_sparkle(position, 20, size * 0.1f, size, colour1, 0, spin, &velocity, 0.002f, 0);
        if (effect != 0) {
            effect->draw_range = 0x74;
        }
        effect = particle_spawn_sparkle(position, 20, size * 0.07f, size * 0.7f, colour2, 1, -spin, &velocity, 0.002f, 0);
        if (effect != 0) {
            effect->draw_range = 0x74;
        }
    }
}
/* localdecomp:end func_L03_003B7300 */
