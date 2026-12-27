#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L33_0036B0A8 */
#include "vu0.h"

extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern struct Particle *particle_spawn_gas_cloud(f32, f32, void *, s32, s32, s32);

/* Spawns one gas cloud at a random spot within 0.6 units around pos, with random start size, end
   size and life. */
void infector_splash_gas_l33(f32 *center) {
    f32 point[4] __attribute__((aligned(16)));
    s32 i;

    for (i = 0; i < 1; i++) {
        f32 angle = rand_angle();
        f32 radius = rand_range(0.0f, 0.6f);
        f32 size = rand_range(0.0f, 1.2f);
        f32 end_size = rand_range(1.0f, 4.0f);
        s32 life = rand_int(0x46, 0x82);
        struct Particle *particle;

        point[0] = fast_cos(angle) * radius;
        point[1] = fast_sin(angle) * radius;
        point[2] = 0.0f;
        vec_add_ba(point, point, center);
        particle = particle_spawn_gas_cloud(size, end_size, point, 0x5005B182, 0x5B182, life);
        if (particle != 0) {
            particle->blend = 0x44;
        }
    }
}
/* localdecomp:end func_L33_0036B0A8 */
