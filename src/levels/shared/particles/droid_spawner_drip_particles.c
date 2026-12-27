#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/particle.h"

/* declared by functions of L40_00420998.c, which this file was cut from */
extern f32 rand_range_mp(void);

/* localdecomp:start func_L40_00420A38 */
#include "vu0.h"

__asm__(".extern D_L40_002476EC, 4");
__asm__(".extern D_L40_00247694, 4");
__asm__(".extern D_L40_002476E0, 4");
__asm__(".extern D_L40_002476E4, 4");
__asm__(".extern D_L40_002476E8, 4");
__asm__(".extern D_L40_002476B0, 8");
extern s32 droid_drips_per_frame;
extern s32 droid_drip_model_point;
extern f32 droid_drip_start_drop;
extern f32 droid_drip_jitter_min;
extern f32 droid_drip_jitter_range;
extern vu0_v4 droid_drip_jet_configs[] __attribute__((section(".sdata")));
extern void moby_point_position(void *, s32, void *);
extern void random_flat_direction(f32 *out);
extern s32 rand_below_mp(s32);
extern s32 particle_spawn_jet_mp(void *, void *, void *, void *, s32);

/*
 * While the spawner is active, emits `droid_drips_per_frame` falling particles per frame from its
 * model point `droid_drip_model_point`, jittered sideways by `random_flat_direction` and given a
 * small downward speed (1.5..2.5 x 0.02).
 * @param moby the spawner.
 */
void droid_spawner_drip_particles(struct Moby *moby) {
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 vel;
    vu0_v4 drift;
    s32 i;

    if (moby->in_view != 0) {
        for (i = 0; i < droid_drips_per_frame; i++) {
            *(vu0_q *)&drift = 0;
            drift.z = -(((f32 (*)(f32, f32))rand_range_mp)(1.5f, 2.5f) * 0.020000001f);
            vel = drift;
            moby_point_position(moby, droid_drip_model_point, &pos);
            pos.z -= droid_drip_start_drop;
            ((void (*)(f32 *, f32, f32))random_flat_direction)(&off.x, droid_drip_jitter_min, droid_drip_jitter_min + droid_drip_jitter_range);
            vec_add_ab(&pos, &pos, &off);
            particle_spawn_jet_mp(moby, &pos, &vel, &droid_drip_jet_configs[rand_below_mp(3)], 1);
        }
    }
}
/* localdecomp:end func_L40_00420A38 */
