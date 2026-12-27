#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005CD310 */
#include "vu0.h"

extern Particle *part_alloc_us(s32);
extern s32 mp_rand_us();
extern void matrix_transpose_rotation_us(void *, void *);
extern void vec4_transform_us(void *, void *, void *);
extern u8 *D_L39_00296A40[];

/* Spawns a type 74 particle with color and lifetime taken from a descriptor. With an owner moby
   it also records its position in the owner's local frame. */
Particle *particle_spawn_jet_mp_us(u8 *a0, vu0_v4 *a1, f32 *a2, JetPuffConfig *a3, s32 flag) {
    Particle *particle = part_alloc_us(0x4A);
    JetPuffData *data;
    vu0_v4 v;
    vu0_v4 m[4];

    if (particle != 0) {
        particle->draw_range = 0xA0;
        particle->blend = flag ? 0x48 : 0x44;
        particle->shape = 0;
        particle->texture = D_L39_00296A40[0][0];
        particle->spin = mp_rand_us();
        particle->size = 0;
        particle->position = *a1;
        data = &particle->data.jet_puff;
        particle->data.jet_puff.velocity[0] = a2[0];
        data->velocity[1] = a2[1];
        data->velocity[2] = a2[2];
        if (a0 != 0) {
            vec_sub_ab(&v, a1, a0 + 0x10);
            qzero(&m[0]);
            qzero(&m[1]);
            qzero(&m[2]);
            qzero(&m[3]);
            matrix_transpose_rotation_us(m, a0 + 0xC0);
            vec4_transform_us(&v, &v, m);
            data->local_position[0] = v.x;
            data->local_position[1] = v.y;
            data->local_position[2] = v.z;
        }
        data->owner = a0;
        data->config = a3;
        particle->timer = *(u16 *)&a3->total_life;
        particle->color = a3->start_color;
    }
    return particle;
}
/* localdecomp:end func_L39_005CD310 */
