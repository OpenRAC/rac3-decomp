#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/progress_ease_in.h"

typedef struct {
    s16 max_life;
    s16 min_life;
    f32 rate;
    f32 accumulator;
    int texture;
} Unk34A688;

LINKER_REMNANT("asm/levels", func_L03_0034B128);

/* localdecomp:start func_L03_0034B148 */
/* Returns how far n has counted down from total as a 0..1 fraction, eased by k (at most 2):
   linear for k = 0. */
f32 progress_ease_in(s32 n, s32 total, f32 k) {
    f32 t;
    if (total <= 0) {
        return 0.0f;
    }
    t = 1.0f - (f32)n / (f32)total;
    if (1.0f < t) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    if (2.0f < k) {
        k = 2.0f;
    }
    return t * (1.0f - k * 0.5f * (1.0f - t));
}
/* localdecomp:end func_L03_0034B148 */

LINKER_REMNANT("asm/levels", func_L03_0034B1F8);

/* localdecomp:start func_L03_0034B218 */
typedef struct {
    s16 max_life;
    s16 min_life;
    f32 rate;
    s32 accumulator;
    s32 texture;
    s32 unk_10;
    s32 update;
} ParticleEmitter;

/* Fills a particle emitter record: particle life range, spawn rate, texture index and update
   function, with the accumulator zeroed. Does nothing for a null record. */
void particle_emitter_init(ParticleEmitter *emitter, s32 max_life, s32 min_life, f32 rate, s32 texture, s32 update) {
    if (emitter != 0) {
        emitter->update = update;
        emitter->max_life = max_life;
        emitter->min_life = min_life;
        emitter->rate = rate;
        emitter->texture = texture;
        emitter->unk_10 = 0x48;
        emitter->accumulator = 0;
    }
}
/* localdecomp:end func_L03_0034B218 */

/* localdecomp:start func_L03_0034B248 */

extern int rand_int(int, int);
extern void particle_spawn_custom(void *, Unk34A688 *, int, int);

/* Adds the emitter's rate to its accumulator and spawns one particle, with a random life in its
   range, for each whole unit. */
void particle_l03_emitter_update(Unk34A688 *emitter, void *owner) {
    if (emitter == 0) {
        return;
    }
    emitter->accumulator += emitter->rate;
    while (emitter->accumulator > 1.0f) {
        emitter->accumulator -= 1.0f;
        particle_spawn_custom(owner, emitter, rand_int(emitter->min_life, emitter->max_life), emitter->texture);
    }
}
/* localdecomp:end func_L03_0034B248 */
