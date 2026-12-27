#include "common.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L02_00307BB8 */
#include "vu0.h"
extern float rand_angle(void);
extern float rand_range(float, float);
extern float fast_cos(float);
extern float fast_sin(float);
extern int rand_int(int, int);
extern int rand_below(int);
extern struct Particle *particle_spawn_falling(void *, void *, int, int);
extern void vec_random_direction_length(float *, float, float);
extern struct Particle *particle_spawn_spinning_puff(void *, void *, void *, float, float);
extern float water_ambusher_splash_height;
extern char zero_vector;


/* Spawns a splash at a position: sixteen falling drops and sixteen ripples at the height
   `water_ambusher_splash_height` + 0.05. */
void water_ambusher_splash_spawn(void *unused, void *position)
{
    float vector[4] __attribute__((aligned(16)));
    float angle, radius;
    int life, kind;
    struct Particle *effect;
    int i;
    float *surface_height = &water_ambusher_splash_height;
    for (i = 15; i >= 0; --i) {
        angle = rand_angle();
        radius = rand_range(0.0f, 0.060000002384185791016f);
        vector[0] = fast_cos(angle) * radius;
        vector[1] = fast_sin(angle) * radius;
        vector[2] = rand_range(0.060000002384185791016f, 0.13000001013278961182f);
        life = rand_int(90, 120);
        kind = rand_below(2);
        particle_spawn_falling(position, vector, kind, life);
    }
    for (i = 0; i < 16; ++i) {
        vec_random_direction_length(vector, 1.0f, 1.0f);
        vec_add_ab(vector, vector, position);
        vector[2] = water_ambusher_splash_height + 0.05f;
        effect = particle_spawn_spinning_puff(vector, &zero_vector, surface_height, rand_range(0.7f, 1.0f), i == 0 ? 2.0f : -2.0f);
        if (effect != 0)
            effect->timer = (rand_range(30.0f, 60.0f) * 5.0f + 2.0f) / 6.0f;
    }
}
/* localdecomp:end func_L02_00307BB8 */
