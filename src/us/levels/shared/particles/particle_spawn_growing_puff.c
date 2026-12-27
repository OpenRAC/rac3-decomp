#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_004632D8 */
extern Particle *particle_alloc(s32);
extern s32 random_next_us(void);
extern u8 *D_L01_00221170[];

/* Allocates a type 0x16 particle with particle_alloc and fills it with two copied vectors, a random
 * byte, a growth rate of (f - start) / a4 over a4 frames, and fixed constants. */
void particle_spawn_growing_puff_us(vu0_v4 *a0, vu0_v4 *a1, s32 a2, s32 a3, s32 a4, f32 f)
{
    Particle *particle;
    GrowingPuffData *data;

    particle = particle_alloc(0x16);
    if (particle != 0) {
        particle->color = a2;
        particle->shape = 0;
        particle->size = f * 0.2f;
        particle->draw_range = 0x74;
        particle->blend = 0x44;
        particle->spin = random_next_us();
        data = &particle->data.growing_puff;
        particle->texture = **D_L01_00221170;
        particle->timer = a4;
        data->total_life = a4;
        data->size_step = (f - particle->size) / (f32)a4;
        data->start_color = a2;
        data->end_color = a3;
        data->velocity = *a1;
        particle->position = *a0;
        data->velocity.w = 0.00034444444f;
    }
}
/* localdecomp:end func_L01_004632D8 */
