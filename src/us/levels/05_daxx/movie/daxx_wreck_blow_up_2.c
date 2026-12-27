#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/movie_types.h"
extern s32 rand_below_us(s32);
extern void particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
void func_L05_003DC5B8_003DA590(void *q, s32 a, s32 b, f32 c);
void func_L05_003DC798_003DA590(struct Moby *p, f32 c);
s32 func_L01_00447490_003DA590(struct Moby *p, s32 a, s32 b);
void moby_set_state(struct Moby *p, s32 a, s32 b);
void moby_remove_us(struct Moby *p);

/* localdecomp:start func_L05_003DA590 */
extern s32 daxx_wreck_smoke_frames;
__asm__(".extern D_L05_001DF200, 4");
extern s32 daxx_wreck_smoke_point_frames;
__asm__(".extern D_L05_001DF1D0, 4");
extern f32 daxx_wreck_smoke_offsets;
extern void moby_set_state(struct Moby *p, s32 a, s32 b);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_jitter_us(void *, f32);

/* Per-frame update of an emitter moby: counts up a timer, switches to state 1 when it passes a
 * limit, and until then spawns up to three smoke puffs with particle_spawn_smoke_puff at offsets
 * around the moby. */
void daxx_wreck_smoke_emitter_update(struct Moby *p) {
    f32 t;
    s32 i;
    s32 r;
    f32 *e;
    vu0_v4 vel;
    vu0_v4 pos;
    vu0_v4 tmp;

    if (p->state != 0) {
        return;
    }
    (*(u16 *)&p->state_time)++;
    if (daxx_wreck_smoke_frames < p->state_time) {
        moby_set_state(p, 1, -1);
        return;
    }
    t = p->scale / ((DaxxWreckMobyClass *)p->pclass)->unk_24;
    for (i = 0; i < 3; i++) {
        if (p->state_time < (&daxx_wreck_smoke_point_frames)[i]) {
            r = rand_below_us(30);
            e = &(&daxx_wreck_smoke_offsets)[i * 4];
            pos = p->position;
            vec_set_length_us(&tmp, p->matrix, t * e[0]);
            vec_add_ba(&pos, &pos, &tmp);
            vec_set_length_us(&tmp, &p->matrix[1], t * e[1]);
            vec_add_ab(&pos, &pos, &tmp);
            pos.z += t * e[2];
            qzero(&vel);
            vec_set_length_us(&vel, p->matrix, -0.016666668f);
            vec_jitter_us(&vel, 0.016666668f);
            vel.z += 0.050000004f;
            particle_spawn_smoke_puff(&pos, &vel, 0x80808080, 0x202020, 0x32, r + 0x1E, r + 0x64, 1);
        }
    }
}
/* localdecomp:end func_L05_003DA590 */
