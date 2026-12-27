#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `particle_delayed_gravity_update`. Constants changed from PAL to NTSC-U: 0.02
 * -> 0.0166667.
 */
#include "vu0.h"
extern s32 timer_tick_short_us(s16 *);

/* localdecomp:start func_L01_00467A08 */
extern u8 *D_L01_002211E0_00467A08[];
extern f32 D_L01_001D7F34_00467A08;
__asm__(".extern D_L01_001D7F34_00467A08, 4");

/* Update of particle type 0x32: moves and rolls it, starts applying gravity once its timer has
   run out, grows it when it uses the first texture of its list, and frees it below the floor
   height. */
void particle_delayed_gravity_update_us(Particle *particle)
{
    DelayedGravityData *data = &particle->data.delayed_gravity;
    if (timer_tick_short_us(&particle->timer)) {
        data->velocity.z -= data->gravity;
    }
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    particle->spin += data->spin;
    if (particle->texture == D_L01_002211E0_00467A08[0][0]) {
        particle->size += D_L01_001D7F34_00467A08 * 0.0166666675f * 210000.0f;
    }
    if (particle->position.z < data->floor_z) {
        particle_free_us(particle);
    }
}
/* localdecomp:end func_L01_00467A08 */
