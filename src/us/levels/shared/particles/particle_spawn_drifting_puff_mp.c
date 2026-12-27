#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005CC828 */
extern Particle *func_003CD108_005CC828(int);
extern int rand_below_mp_us(int);
extern float func_L39_005B25C8_005CC828(void);
extern float rand_range_mp_us(float, float);
extern float func_0038D098_005CC828(float);
extern float func_0038D0B0_005CC828(float);
extern int mp_rand_us(void);
extern unsigned char *drifting_puff_textures_mp_us[];

/* Spawns a particle (type 0x42) at the given position with the given or a random colour, size and
 * random drift direction, and returns it, or 0 if none could be allocated. */
Particle *particle_spawn_drifting_puff_mp_us(vu0_v4 *pos, int color, float size, float f)
{
    Particle *particle;
    DriftingPuffData *data;
    float ang;
    float mag;
    int c;

    particle = func_003CD108_005CC828(0x42);
    if (particle != 0) {
        particle->position = *pos;
        if (color == -1)
            c = ((rand_below_mp_us(6) + 0x14) << 24) | 0x808080;
        else
            c = color;
        particle->color = c;
        particle->draw_range = 0x21;
        particle->blend = 0x48;
        particle->shape = 1;
        if (rand_below_mp_us(0x100) & 1)
            particle->texture = (*drifting_puff_textures_mp_us)[0];
        else
            particle->texture = (*drifting_puff_textures_mp_us)[1];
        particle->spin = mp_rand_us();
        data = &particle->data.drifting_puff;
        particle->size = size * 210000.0f;
        particle->timer = 4;
        ang = func_L39_005B25C8_005CC828();
        mag = rand_range_mp_us(0.0015f, 0.0025f);
        data->velocity.x = func_0038D098_005CC828(ang) * mag;
        data->velocity.y = func_0038D0B0_005CC828(ang) * mag;
        data->growth = f;
        data->velocity.z = 0;
    }
    return particle;
}
/* localdecomp:end func_L39_005CC828 */
