#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

typedef struct {
    s16 max_life;
    s16 min_life;
    f32 rate;
    f32 accumulator;
    int texture;
} ParticleEmitter;

/* localdecomp:start func_L30_0034C8A8 */
extern int rand_int(int, int);
extern void particle_spawn_custom(void *, ParticleEmitter *, int, int);

/* Adds the emitter's rate to its accumulator and spawns one particle, owned by the given object,
   for each whole unit, with a random life between its limits. */
void particle_emitter_update(ParticleEmitter *emitter, void *owner) {
    if (emitter == 0) {
        return;
    }
    emitter->accumulator += emitter->rate;
    while (emitter->accumulator > 1.0f) {
        emitter->accumulator -= 1.0f;
        particle_spawn_custom(owner, emitter, rand_int(emitter->min_life, emitter->max_life), emitter->texture);
    }
}
/* localdecomp:end func_L30_0034C8A8 */
