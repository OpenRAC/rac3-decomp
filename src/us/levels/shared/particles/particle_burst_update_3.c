#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_0046E4D8 */
extern u8 *D_L01_002212B0[];
extern Particle *particle_alloc(s32);
extern float rand_range_us(float, float);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern float rand_angle_us(void);
extern float raycast_down_height_us(void *, float, s32, s32);

/* Allocates a particle (type 0x66) at the given position and velocity with the given lifetime, a
 * random size and speed, and a ground height from ground_height_below; returns it, or 0 when none
 * is free. */
Particle *particle_spawn_ash_flake_us(vu0_q *position, vu0_q *velocity, s32 lifetime) {
    Particle *particle = particle_alloc(0x66);
    AshFlakeData *data;
    vu0_v4 *pos;
    if (particle) {
        data = &particle->data.ash_flake;
        pos = &particle->position;
        particle->draw_range = 0x42;
        particle->blend = 0x44;
        particle->shape = 0;
        particle->texture = *D_L01_002212B0[0];
        particle->size = rand_range_us(0.03f, 0.175f) * 210000.0f;
        particle->spin = rand_below_us(255);
        particle->timer = lifetime;
        *(vu0_q *)&*pos = *position;
        *(vu0_q *)&data->velocity = *velocity;
        data->velocity.w = rand_range_us(4.6f, 8.6f) * 0.00027777778450399637f;
        data->double_size = particle->size * 2.0f;
        data->spin = rand_int_us(0, 3);
        data->fade_frames = lifetime / 2;
        data->sway_phase = rand_angle_us();
        data->ground_height = raycast_down_height_us(pos, 0.5f, 0, 0);
    }
    return particle;
}
/* localdecomp:end func_L01_0046E4D8 */
