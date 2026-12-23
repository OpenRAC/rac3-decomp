#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_0055AF88 */
extern f32 rand_range_mp(f32, f32);
extern s32 rand_below_mp(s32);
extern f32 rand_angle_mp(void);
extern f32 rand_range_signed_mp(f32, f32);
extern void dir_from_angles(f32 *, f32, f32, f32);
extern void particle_spawn_sparkle(f32 *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32);
/* Emits a burst of spark pairs at a point, each pair with a random direction, size and spin. The
   position passed in is jittered in place, so the bursts drift. */
void wrench_spark_burst_mp(f32 *position, s32 count) {
    f32 velocity[4];
    f32 save[4];
    f32 pitch;
    f32 yaw;
    f32 size;
    s32 spin;
    s32 i;

    if (count > 0) {
        i = count;
        do {
            size = rand_range_mp(0.1f, 2.0f);
            spin = rand_below_mp(2);
            if (spin == 0)
                spin = spin - 1;
            yaw = rand_angle_mp();
            pitch = rand_range_mp(0.34906584f, 1.53588974f);
            dir_from_angles(velocity, rand_range_mp(0.05f, 0.1f), yaw, pitch);
            *(u128_t *)save = *(u128_t *)position;
            position[0] = position[0] + rand_range_signed_mp(0.0f, 0.15f);
            position[1] = position[1] + rand_range_signed_mp(0.0f, 0.15f);
            position[2] = position[2] + rand_range_signed_mp(0.0f, 0.15f);
            particle_spawn_sparkle(position, 0x19, 0x7F207F7F, 0, spin, velocity, size * 0.1f, size, 0.003f, 0);
            particle_spawn_sparkle(position, 0x19, 0x7F7F7F7F, 1, -spin, velocity, size * 0.07f, size * 0.7f, 0.003f, 0);
        } while (--i != 0);
    }
}
/* localdecomp:end func_L39_0055AF88 */
