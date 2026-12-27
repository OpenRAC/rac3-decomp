#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/particles/particle_spawn_drifting_puff_mp.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005CEC38 */
extern Particle *part_alloc(int);
extern int rand_below_mp(int);
extern float rand_angle_mp(void);
extern float rand_range_mp(float, float);
extern float fast_cos(float);
extern float fast_sin(float);
extern int mp_rand(void);
extern unsigned char *drifting_puff_textures[];

/* Spawns a type 66 particle that lasts 4 frames with one of two textures and a small random
   horizontal velocity; a color of -1 picks gray with a random low alpha. Returns the particle,
   or 0 if none is free. */
Particle *particle_spawn_drifting_puff_mp(vu0_v4 *position, int color, float size, float f)
{
    Particle *particle;
    DriftingPuffData *data;
    float angle;
    float speed;
    int rgba;

    particle = part_alloc(0x42);
    if (particle != 0) {
        particle->position = *position;
        if (color == -1)
            rgba = ((rand_below_mp(6) + 0x14) << 24) | 0x808080;
        else
            rgba = color;
        particle->color = rgba;
        particle->draw_range = 0x21;
        particle->blend = 0x48;
        particle->shape = 1;
        if (rand_below_mp(0x100) & 1)
            particle->texture = (*drifting_puff_textures)[0];
        else
            particle->texture = (*drifting_puff_textures)[1];
        particle->spin = mp_rand();
        data = &particle->data.drifting_puff;
        particle->size = size * 210000.0f;
        particle->timer = 4;
        angle = rand_angle_mp();
        speed = rand_range_mp(0.0015f, 0.0025f);
        data->velocity.x = fast_cos(angle) * speed;
        data->velocity.y = fast_sin(angle) * speed;
        data->growth = f;
        data->velocity.z = 0;
    }
    return particle;
}
/* localdecomp:end func_L39_005CEC38 */
