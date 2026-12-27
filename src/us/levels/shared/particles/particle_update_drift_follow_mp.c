#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/particle.h"
/* localdecomp:start func_L39_005CBBC8 */
#include "vu0.h"
extern s32 timer_tick_short_us(void *);
extern void particle_free_us(Particle *);
extern s32 colour_lerp_us(s32, s32, f32);

/* Updates a type 60 particle: moves it by its velocity (relative to its target in follow mode 1),
   frees it when it leaves the 2 to 1021 world box or its lifetime ends, and fades its alpha out
   once under 300 frames remain. */
void particle_update_drift_follow_mp_us(Particle *particle) {
    vu0_v4 v;
    vu0_v4 g;
    DriftData *data = &particle->data.drift;
    s32 life;

    v.w = 0.0f;
    v.x = particle->data.drift.velocity[0];
    v.y = data->velocity[1];
    v.z = data->velocity[2];
    if (data->mode == 1) {
        struct Moby *src = data->target;

        qzero(&g);
        if (src != 0) {
            g = *(vu0_v4 *)&src->position;
        }
        particle->position.x = g.x + data->offset[0];
        particle->position.y = g.y + data->offset[1];
        particle->position.z = g.z + data->offset[2];
        vec_add_ab(&particle->position, &particle->position, &v);
        data->offset[0] = particle->position.x - g.x;
        data->offset[1] = particle->position.y - g.y;
        data->offset[2] = particle->position.z - g.z;
    } else {
        vec_add_ab(&particle->position, &particle->position, &v);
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
/* localdecomp:end func_L39_005CBBC8 */
