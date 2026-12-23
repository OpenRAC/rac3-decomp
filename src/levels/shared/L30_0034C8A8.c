#include "common.h"

typedef struct {
    s16 max_life;
    s16 min_life;
    f32 rate;
    f32 accumulator;
    int wC;
} S_0034C8A8;

/* localdecomp:start func_L30_0034C8A8 */
extern int func_00382498(int, int);
extern void func_L03_00461E88(void *, S_0034C8A8 *, int, int);

/* Adds the emitter's rate to its accumulator and spawns one particle, owned by the given object,
   for each whole unit, with a random life between its limits. */
void func_L30_0034C8A8(S_0034C8A8 *emitter, void *owner) {
    if (emitter == 0) {
        return;
    }
    emitter->accumulator += emitter->rate;
    while (emitter->accumulator > 1.0f) {
        emitter->accumulator -= 1.0f;
        func_L03_00461E88(owner, emitter, func_00382498(emitter->min_life, emitter->max_life), emitter->wC);
    }
}
/* localdecomp:end func_L30_0034C8A8 */
