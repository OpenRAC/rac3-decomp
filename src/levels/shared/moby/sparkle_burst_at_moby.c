#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L04_003E3618 */
extern void vec_random_direction_length(f32, f32, f32 *);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_sparkle(u8 *pos, s32 id, s32 color, s32 mode, s32 b, f32 *v, s32 n, f32 sx, f32 sy, f32 z);

/* Spawns three sparkle particles at the moby's position with random velocities. */
void sparkle_burst_at_moby(struct Moby *moby) {
    f32 velocity[3];
    s32 i;
    s32 b;

    i = 2;
    do {
        vec_random_direction_length(0.0400000028f, 0.0800000057f, velocity);
        i--;
        b = rand_int(-120, 120);
        particle_spawn_sparkle(&moby->position, 17, 0xFF4265FE, 0, b, velocity, 0, 1.0f, 0.1f, 0.0f);
    } while (i >= 0);
}
/* localdecomp:end func_L04_003E3618 */
