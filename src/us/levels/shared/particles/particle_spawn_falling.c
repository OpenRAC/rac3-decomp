#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_00465410 */
typedef unsigned int Q_00465410 __attribute__((mode(TI)));

extern u8 *D_L01_002211A4_00465410[];

/* Spawns a type-0x23 falling particle at a position with a velocity; mode picks what ends it and
   life is its frame count before it fades. Returns it, or 0 if the pool is full. */
Particle *particle_spawn_falling_us(Q_00465410 *a0, Q_00465410 *a1, s32 a2, s32 a3) {
    extern f32 rand_range_us(f32, f32);
    extern Particle *particle_alloc(s32);
    Particle *particle = particle_alloc(0x23);
    if (particle != 0) {
        FallingData *data;
        *(vu0_q *)&particle->position = *a0;
        particle->shape = 0;
        data = &particle->data.falling;
        particle->color = 0x80808080;
        particle->draw_range = 0x12;
        particle->blend = 0x44;
        particle->size = rand_range_us(10500.0f, 16800.0f);
        particle->texture = *D_L01_002211A4_00465410[0];
        *(vu0_q *)&data->velocity = *a1;
        data->frames_left = a3;
        data->mode = a2;
        data->floor_z = particle->position.z;
        if (a2 == 2) {
            data->floor_z = 0.0f;
        }
        data->gravity = rand_range_us(0.0029166667f, 0.005f);
    }
    return particle;
}

/* localdecomp:end func_L01_00465410 */
