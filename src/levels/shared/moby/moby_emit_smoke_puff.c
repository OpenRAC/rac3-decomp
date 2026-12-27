#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L05_003DDB90 */
extern void moby_point_position(void *, s32, void *);
extern void vec_scale(void *, void *, f32);
extern void vec_random_direction_length(void *, f32, f32);
extern s32 rand_below(s32);
extern void particle_spawn_drift(void *, void *, s32, s32, s32, s32, s32, s32, f32);

/* Emits a puff of drifting smoke-like particles from the moby: from class point 0 while
   animation 1 plays, otherwise from its bounding sphere center. */
void moby_emit_smoke_puff(struct Moby *moby) {
    vu0_v4 position;
    vu0_v4 velocity;
    vu0_v4 jitter;
    s32 i;

    if (moby->prev_seq == 1) {
        moby_point_position(moby, 0, &position);
    } else {
        vec_scale(&position, moby, 0.0009765625f);
    }
    vec_random_direction_length(&velocity, 0.020000001f, 0.040000003f);
    particle_spawn_drift(&position, &velocity, 0x50808080, 0x1E, rand_below(0xFF) & 0xFF, 0, 0x40, 0, 0.5f);
    for (i = 0; i < 3; i++) {
        vec_random_direction_length(&jitter, 0.0f, 0.0066600004f);
        vec_add_ab(&velocity, &velocity, &jitter);
        particle_spawn_drift(&position, &velocity, 0x40807070, 0x1E, rand_below(0xFF) & 0xFF, 0, 0x40, 0, 0.3f);
    }
}
/* localdecomp:end func_L05_003DDB90 */
