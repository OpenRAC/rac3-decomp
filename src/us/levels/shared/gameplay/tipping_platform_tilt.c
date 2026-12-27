#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"

#include "vu0.h"
extern void tipping_platform_tilt_us(struct Moby *);

/* localdecomp:start func_L03_003AF650 */
extern struct Hero hero_us;
extern f32 vec3_dot_us(void *, void *);
extern f32 spring_step_scalar_us(f32 *x, f32 *y, f32 a, f32 b, f32 c);
extern void vec_rotate_axis_us(void *, void *, void *, f32);

/* Turns the hero around a moby: while the hero is attached to it, rotates the hero's position about
 * the moby by an angle derived from the heading with damping; otherwise just damps the moby's turn
 * value. */
void tipping_platform_tilt_us(struct Moby *a0) {
    struct TippingPlatformVars *m;
    vu0_v4 d;
    vu0_v4 e;
    f32 x;
    struct Hero *h;

    h = &hero_us;
    m = a0->pvar;
    if (h->ground_moby == a0 && h->ground_frames != 0) {
        vec_sub_ba(&d, &h->pos, &a0->position);
        x = vec3_dot_us(&d, a0->matrix) * 0.34906584f;
        if (m->unk_08 != 0 && x < 0.08726646f && -0.08726646f < x) {
            m->unk_08 = 0;
            m->velocity = (0.0f < x) ? 0.011635529f : -0.011635529f;
        }
        x = spring_step_scalar_us(&a0->rotation.y, &m->velocity, x, 1.0f, 0.96f);
        vec_sub_ba(&e, &hero_us.pos, &a0->position);
        vec_rotate_axis_us(&e, &e, &a0->matrix[1], x);
        vec_add_ba(&hero_us.pos, &e, &a0->position);
    } else {
        spring_step_scalar_us(&a0->rotation.y, &m->velocity, 0.0f, 1.0f, 0.96f);
        m->unk_08 = 1;
    }
}
/* localdecomp:end func_L03_003AF650 */
