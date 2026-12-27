#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `droid_spawner_drip_particles`. Constants changed from PAL to NTSC-U: 0.02 ->
 * 0.0166667.
 */
extern f32 rand_range_mp_us(void);

/* localdecomp:start func_L40_00420198 */
#include "vu0.h"

__asm__(".extern D_L40_0024786C, 4");
__asm__(".extern D_L40_00247814, 4");
__asm__(".extern D_L40_00247860, 4");
__asm__(".extern D_L40_00247864, 4");
__asm__(".extern D_L40_00247868, 4");
__asm__(".extern D_L40_00247830, 8");
extern s32 droid_drips_per_frame_us;
extern s32 droid_drip_model_point_us;
extern f32 droid_drip_start_drop_us;
extern f32 droid_drip_jitter_min_us;
extern f32 droid_drip_jitter_range_us;
extern vu0_v4 droid_drip_jet_configs_us[] __attribute__((section(".sdata")));
extern void moby_point_position_us(void *, s32, void *);
extern void random_flat_direction(f32 *out);
extern s32 rand_below_mp_us(s32);
extern s32 particle_spawn_jet_mp_us(void *, void *, void *, void *, s32);

/* When the moby is drawn, spawns a configured number of falling particles at a joint position with
 * a small random offset and a downward random velocity, using `particle_spawn_jet_mp_us`. */
void droid_spawner_drip_particles_us(struct Moby *self) {
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 vel;
    vu0_v4 tmp;
    s32 i;

    if (self->in_view != 0) {
        for (i = 0; i < droid_drips_per_frame_us; i++) {
            *(vu0_q *)&tmp = 0;
            tmp.z = -(((f32 (*)(f32, f32))rand_range_mp_us)(1.5f, 2.5f) * 0.0166666675f);
            vel = tmp;
            moby_point_position_us(self, droid_drip_model_point_us, &pos);
            pos.z -= droid_drip_start_drop_us;
            ((void (*)(f32 *, f32, f32))random_flat_direction)(&off.x, droid_drip_jitter_min_us, droid_drip_jitter_min_us + droid_drip_jitter_range_us);
            vec_add_ab(&pos, &pos, &off);
            particle_spawn_jet_mp_us(self, &pos, &vel, &droid_drip_jet_configs_us[rand_below_mp_us(3)], 1);
        }
    }
}
/* localdecomp:end func_L40_00420198 */
