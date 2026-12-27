#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005CF720 */
#include "vu0.h"

extern Particle *part_alloc(s32);
extern s32 mp_rand();
extern void matrix_transpose_rotation(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern u8 *D_L39_00296940[];

/* Spawns a type 74 particle with color and lifetime taken from a descriptor. With an owner moby
   it also records its position in the owner's local frame. */
Particle *particle_spawn_jet_mp(struct Moby *owner, vu0_v4 *position, f32 *velocity, JetPuffConfig *desc, s32 additive) {
    Particle *particle = part_alloc(0x4A);
    JetPuffData *data;
    vu0_v4 local_pos;
    vu0_v4 inverse[4];

    if (particle != 0) {
        particle->draw_range = 0xA0;
        particle->blend = additive ? 0x48 : 0x44;
        particle->shape = 0;
        particle->texture = D_L39_00296940[0][0];
        particle->spin = mp_rand();
        particle->size = 0;
        particle->position = *position;
        data = &particle->data.jet_puff;
        particle->data.jet_puff.velocity[0] = velocity[0];
        data->velocity[1] = velocity[1];
        data->velocity[2] = velocity[2];
        if (owner != 0) {
            vec_sub_ab(&local_pos, position, &owner->position);
            qzero(&inverse[0]);
            qzero(&inverse[1]);
            qzero(&inverse[2]);
            qzero(&inverse[3]);
            matrix_transpose_rotation(inverse, &owner->matrix[0].x);
            vec4_transform(&local_pos, &local_pos, inverse);
            data->local_position[0] = local_pos.x;
            data->local_position[1] = local_pos.y;
            data->local_position[2] = local_pos.z;
        }
        data->owner = owner;
        data->config = desc;
        particle->timer = *(u16 *)&desc->total_life;
        particle->color = desc->start_color;
    }
    return particle;
}
/* localdecomp:end func_L39_005CF720 */
