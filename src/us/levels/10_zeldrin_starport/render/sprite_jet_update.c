#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "pvars/zeldrin_starport.h"
#include "structs/moby.h"

#include "vu0.h"

/* localdecomp:start func_L10_003C47C8 */
__asm__(".extern D_L10_001DE8DC_003C47C8, 4");
__asm__(".extern D_L10_001DE908_003C47C8, 4");
extern s32 D_L10_001DE8DC_003C47C8;
extern f32 D_L10_001DE908_003C47C8;
extern void rand_direction_us(void *, f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern void sprite_jet_emit_us(void *, void *, void *);
extern s32 timer_tick_us(void *);

/* Steps a moby: state 0 picks a random direction mixed with its own vector and starts a timer,
 * state 1 moves it with `sprite_jet_emit_us` until the timer runs out and then goes to state 2. Always
 * sets byte 0xA8 to 0xFF. */
void sprite_jet_update_us(struct Moby *m) {
    struct SpriteJetVars *v = m->pvar;
    vu0_v4 a;
    vu0_v4 b;
    s32 st;
    s32 t;
    f32 f;

    st = m->state;
    switch (st) {
    case 0:
        rand_direction_us(v, 1.0f, 1.0f);
        vec_scale_us(&a, &m->matrix[2], -1.0f);
        vec_add_ab(v, &a, v);
        vec_set_length_us(v, v, 1.0f);
        t = D_L10_001DE8DC_003C47C8;
        f = m->scale / D_L10_001DE908_003C47C8;
        v->reach = f;
        v->lifetime = t;
        moby_set_state(m, 1, -1);
        break;
    case 1:
        vec_scale_us(&b, &m->matrix[2], -v->reach);
        vec_add_ab(&a, &b, &m->position);
        sprite_jet_emit_us(m, &a, v);
        if (timer_tick_us(&v->lifetime) != 0) {
            moby_set_state(m, 2, -1);
        }
        break;
    case 2:
        break;
    }
    m->hit = 0xFF;
}
/* localdecomp:end func_L10_003C47C8 */
