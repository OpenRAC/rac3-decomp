#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "vu0.h"

/*
 * NTSC-U version of `particle_sinking_drift_update` in
 * src/levels/shared/particles/particle_spawn_ripple.c: gravity -0.00013888889f (60 Hz) for
 * -0.0002f, data at NTSC-U addresses.
 */
/* localdecomp:start func_L01_0046A920 */

extern f32 D_L01_001E0320;
__asm__(".extern D_L01_001E0320, 16");
extern f32 D_L01_001E0328_0046A920;
extern void particle_free_us(Particle *);

/*
 * Update of particle type 0x49: moves it with its velocity, a small downward pull and a shared
 * drift, and frees it below a height (kept in the velocity's w) that itself changes by a shared
 * step each frame.
 */
void particle_sinking_drift_update_us(Particle *particle)
{
    vu0_v4 g;
    vu0_v4 *p = &particle->data.velocity_only.velocity;
    f32 w = p->w;

    if (particle->position.z < w) {
        particle_free_us(particle);
        return;
    }
    g = particle->data.velocity_only.velocity;
    g.w = 0.0f;
    vec_add_ba(&particle->position, &particle->position, &g);
    g.z = -0.00013888889f;
    g.x = 0.0f;
    g.y = 0.0f;
    vec_add_ba(&particle->position, &particle->position, &D_L01_001E0320);
    g.w = 0.0f;
    vec_add_ba(&particle->data.velocity_only.velocity, &g, &particle->data.velocity_only.velocity);
    p->w = w + D_L01_001E0328_0046A920;
}
/* localdecomp:end func_L01_0046A920 */
