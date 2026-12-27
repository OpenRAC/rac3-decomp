#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "vu0.h"

/*
 * NTSC-U version of `particle_drift_update` in
 * src/levels/shared/particles/particle_spawn_ripple.c: life limit 300 for PAL's 250.
 */
/* localdecomp:start func_L01_00468F18 */
extern vu0_v4 hero_position_us;
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 timer_tick_short_us(s16 *);
extern void particle_free_us(Particle *);

/* Update of the drifting particle (type 0x3C): adds its velocity (on top of the hero's movement
   in mode 1), frees it outside the 2 to 1021 range or when its timer runs out, and fades its
   alpha during the last 300 frames. */
void particle_drift_update_us(Particle *particle)
{
    f32 v[4] __attribute__((aligned(16)));
    f32 g[4] __attribute__((aligned(16)));
    DriftData *data = &particle->data.drift;
    s32 life;

    v[3] = 0.0f;
    v[0] = particle->data.drift.velocity[0];
    v[1] = data->velocity[1];
    v[2] = data->velocity[2];
    if (data->mode == 1) {
        *(vu0_q *)g = *(vu0_q *)&hero_position_us;
        particle->position.x = g[0] + data->offset[0];
        particle->position.y = g[1] + data->offset[1];
        particle->position.z = g[2] + data->offset[2];
        vec_add_ab(&particle->position, &particle->position, v);
        data->offset[0] = particle->position.x - g[0];
        data->offset[1] = particle->position.y - g[1];
        data->offset[2] = particle->position.z - g[2];
    } else {
        vec_add_ab(&particle->position, &particle->position, v);
    }
    if (particle->position.x < 2.0f || 1021.0f < particle->position.x ||
        particle->position.y < 2.0f || 1021.0f < particle->position.y ||
        particle->position.z < 2.0f || 1021.0f < particle->position.z ||
        timer_tick_short_us(&particle->timer) != 0) {
        particle_free_us(particle);
        return;
    }
    life = particle->timer;
    if (life < 300) {
        particle->color = colour_lerp_us(particle->color & 0xFFFFFF, particle->color, (f32)(life - 1) / (f32)life);
    }
}
/* localdecomp:end func_L01_00468F18 */
