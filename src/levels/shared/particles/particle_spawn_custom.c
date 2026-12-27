#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L03_00461E88 */
extern Particle *particle_alloc(s32);
extern s32 rand_int(s32, s32);
extern void particle_update_custom(Particle *);
extern u8 *custom_particle_textures_l03[];

/* Spawns a type 0x75 particle, which runs its own routine with the given data, calls that
   routine once with a first-frame flag set and returns the particle, or 0. */
Particle *particle_spawn_custom(void *routine, u8 *data, s32 life, s32 texture) {
    Particle *particle = particle_alloc(0x75);
    CustomData *q;
    s16 *s;
    s32 i;
    s32 j;
    if (particle == 0) {
        return 0;
    }
    particle->color = 0;
    particle->draw_range = 0x44;
    particle->shape = 0;
    q = &particle->data.custom;
    particle->size = 0;
    particle->spin = 0;
    particle->texture = custom_particle_textures_l03[0][texture];
    q->context = routine;
    particle->timer = life;
    q->routine = data;
    particle->blend = data[0x10];
    q->total_life = life;
    for (i = 3; i >= 0; i--) {
        (particle->data.custom.variables)[i] = 0;
    }
    s = q->seeds;
    for (j = 0; j < 2; j++) {
        s[j] = rand_int(0, 0x7FFF);
        if (rand_int(0, 1) != 0) {
            s[j] *= -1;
        }
    }
    q->flags = 1;
    particle_update_custom(particle);
    q->flags &= 0xFFFE;
    return particle;
}
/* localdecomp:end func_L03_00461E88 */
