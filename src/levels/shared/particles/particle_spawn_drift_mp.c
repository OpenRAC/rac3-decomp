#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/particles/particle_spawn_drift_mp.h"
#include "structs/moby.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005CDE78 */
#include "vu0.h"
/* from `particle_type16_spawn_mp` (same record) */


extern u8 *sparkle_textures[];
extern Particle *part_alloc(s32);

/* Spawns a type 60 particle with a position, velocity, color, lifetime, roll and size. In follow
   mode 1 it also stores its offset from the target moby. Returns the particle, or 0 if none is
   free. */
Particle *particle_spawn_drift_mp(vu0_v4 *position, f32 *velocity, s32 color, s32 life, u8 roll, s32 follow_mode, s32 t2, s32 target, f32 size) {
    Particle *particle;
    DriftData *data;
    vu0_q target_pos;

    particle = part_alloc(0x3C);
    if (particle != 0) {
        particle->position = *position;
        data = &particle->data.drift;
        data->velocity[0] = velocity[0];
        data->velocity[1] = velocity[1];
        data->velocity[2] = velocity[2];
        data->target = (struct Moby *)target;
        data->mode = follow_mode;
        if (follow_mode == 1) {
            qzero(&target_pos);
            if (data->target != 0) {
                target_pos = *(vu0_q *)&data->target->position;
            }
            data->offset[0] = particle->position.x - ((vu0_v4 *) &target_pos)->x;
            data->offset[1] = particle->position.y - ((vu0_v4 *) &target_pos)->y;
            data->offset[2] = particle->position.z - ((vu0_v4 *) &target_pos)->z;
        }
        particle->color = color;
        particle->draw_range = ((t2 >> 5) << 4) + 1;
        particle->blend = 0x48;
        particle->size = size * 210000.0f;
        particle->spin = roll;
        particle->shape = 0;
        particle->texture = **sparkle_textures;
        particle->timer = life;
    }
    return particle;
}
/* localdecomp:end func_L39_005CDE78 */
