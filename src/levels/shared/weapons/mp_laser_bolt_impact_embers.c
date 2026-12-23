#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00562858 */
#include "vu0.h"

extern f32 fast_atan2(f32, f32);
extern f32 rand_range_mp(f32, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Spawns 15 ember particles at origin, with random speeds spread around the heading towards the
   point at a1+0x23A0. */
void mp_laser_bolt_impact_embers(f32 *origin, u8 *a1) {
    f32 to_target[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 heading;
    f32 r;
    f32 p;
    f32 t;
    s32 life;
    s32 i;
    f32 particle_size;

    vec_sub_ab(to_target, a1 + 0x23A0, origin);
    heading = fast_atan2(to_target[0], to_target[1]);
    for (i = 0; i < 15; i++) {
        r = rand_range_mp(0.5f, 1.0f);
        life = rand_range_signed_mp(1.0f, 2.0f);
        particle_size = rand_range_mp(0.05f, 0.2f) * 210000.0f;
        p = rand_range_mp(0.0f, 1.3962634f);
        t = angle_add(heading, rand_range_signed_mp(0.0f, 1.3962634f));
        dir_from_angles(velocity, 0.1f * 0.2f * r, t, p);
        pos[0] = origin[0] + rand_range_signed_mp(0.0f, 0.1f);
        pos[1] = origin[1] + rand_range_signed_mp(0.0f, 0.1f);
        pos[2] = origin[2] + rand_range_signed_mp(0.0f, 0.1f);
        particle_spawn_ember(pos, velocity, 25, 127, 0x7F7F7F, life, rand_range_mp(0.05f, 0.2f) * 210000.0f, 500.0f, 1.0f, 0.0f, 0.0f);
    }
}
/* localdecomp:end func_L39_00562858 */
