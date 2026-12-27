#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L02_00307918 */
#include "vu0.h"
extern float rand_angle_us(void);
extern float rand_range_us(float, float);
extern float fast_cos_us(float);
extern float fast_sin_us(float);
extern int rand_int_us(int, int);
extern int rand_below_us(int);
extern struct Particle *particle_spawn_falling_us(void *, void *, int, int);
extern void vec_random_direction_length(float *, float, float);
extern struct Particle *particle_spawn_spinning_puff(void *, void *, void *, float, float);
extern float water_ambusher_splash_height_us;
extern char D_L02_001D66B0_00307918;


/* Spawns a splash at a position: sixteen falling drops and sixteen ripples at the height
   `water_ambusher_splash_height` + 0.05. */
void water_ambusher_splash_spawn_us(void *unused, void *position)
{
    float vector[4] __attribute__((aligned(16)));
    float angle, radius;
    int life, kind;
    struct Particle *effect;
    int i;
    float *data = &water_ambusher_splash_height_us;
    for (i = 15; i >= 0; --i) {
        angle = rand_angle_us();
        radius = rand_range_us(0.0f, 0.050000004470348358154f);
        vector[0] = fast_cos_us(angle) * radius;
        vector[1] = fast_sin_us(angle) * radius;
        vector[2] = rand_range_us(0.050000004470348358154f, 0.10833334177732467651f);
        life = rand_int_us(90, 120);
        kind = rand_below_us(2);
        particle_spawn_falling_us(position, vector, kind, life);
    }
    for (i = 0; i < 16; ++i) {
        vec_random_direction_length(vector, 1.0f, 1.0f);
        vec_add_ab(vector, vector, position);
        vector[2] = water_ambusher_splash_height_us + 0.05f;
        effect = particle_spawn_spinning_puff(vector, &D_L02_001D66B0_00307918, data, rand_range_us(0.7f, 1.0f), i == 0 ? 2.0f : -2.0f);
        if (effect != 0)
            effect->timer = rand_range_us(30.0f, 60.0f);
    }
}
/* localdecomp:end func_L02_00307918 */
