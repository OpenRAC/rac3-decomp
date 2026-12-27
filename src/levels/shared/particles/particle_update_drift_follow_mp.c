#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "vu0.h"

/* declared by functions of L39_005CDCF0.c, which this file was cut from */
extern s32 timer_tick_short(void *);
extern s32 colour_lerp(s32, s32, f32);
extern void particle_free(Particle *);

/* localdecomp:start func_L39_005CDFD8 */

/* Updates a type 60 particle: moves it by its velocity (relative to its target in follow mode
   1), frees it when it leaves the 2 to 1021 world box or its lifetime ends, and fades its alpha
   out once under 250 frames remain. */
void particle_update_drift_follow_mp(Particle *particle) {
    vu0_v4 velocity;
    vu0_v4 target_pos;
    DriftData *data = &particle->data.drift;
    s32 life;

    velocity.w = 0.0f;
    velocity.x = particle->data.drift.velocity[0];
    velocity.y = data->velocity[1];
    velocity.z = data->velocity[2];
    if (data->mode == 1) {
        struct Moby *target = data->target;

        qzero(&target_pos);
        if (target != 0) {
            target_pos = target->position;
        }
        particle->position.x = target_pos.x + data->offset[0];
        particle->position.y = target_pos.y + data->offset[1];
        particle->position.z = target_pos.z + data->offset[2];
        vec_add_ab(&particle->position, &particle->position, &velocity);
        data->offset[0] = particle->position.x - target_pos.x;
        data->offset[1] = particle->position.y - target_pos.y;
        data->offset[2] = particle->position.z - target_pos.z;
    } else {
        vec_add_ab(&particle->position, &particle->position, &velocity);
    }
    if (particle->position.x < 2.0f || 1021.0f < particle->position.x ||
        particle->position.y < 2.0f || 1021.0f < particle->position.y ||
        particle->position.z < 2.0f || 1021.0f < particle->position.z ||
        timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
        return;
    }
    life = particle->timer;
    if (life < 250) {
        particle->color = colour_lerp(particle->color & 0xFFFFFF, particle->color, (f32)(life - 1) / (f32)life);
    }
}
/* localdecomp:end func_L39_005CDFD8 */
