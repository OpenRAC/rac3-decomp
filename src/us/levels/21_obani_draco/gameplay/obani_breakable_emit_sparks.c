#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_draco.h"
#include "structs/moby.h"

/* localdecomp:start func_L21_003A2248 */
#include "vu0.h"
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);

/* Emits two sprays of particles from a random point on a small ring in front of the moby, then
   uses up one of the remaining bursts and sets a random delay until the next. */
void obani_breakable_emit_sparks_us(struct Moby *a0)
{
    vu0_v4 v;
    vu0_v4 a;
    vu0_v4 b;
    f32 inv;
    f32 s;
    f32 r;
    struct ObaniBreakableEmitSparksVars *q;
    s32 i;

    inv = 1.0f / a0->pclass->scale;
    q = a0->pvar;
    s = inv * a0->scale;
    r = rand_angle_us();
    qzero(&v);
    v.x = fast_cos_us(r) * 1.1f;
    v.y = fast_sin_us(r) * 1.1f + 1.1f;
    vec_scale_us(&v, &v, inv);
    for (i = 0; i < 2; i++) {
        vec_scale_us(&a, &a0->matrix[2], rand_range_us(0.0f, 2.0f));
        vec_scale_us(&b, a0->matrix, rand_range_us(-1.0f, 1.0f));
        vec_add_ab(&a, &b, &a);
        vec_scale_us(&b, &a0->matrix[1], rand_range_us(-1.0f, 1.0f));
        vec_add_ab(&a, &b, &a);
        vec_set_length_us(&a, &a, rand_range_us(1.5f, 3.0f) * 0.0166666675f);
        ((void (*)(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32))moby_particle_spray_us)(a0, &v, 0.0f, &a, rand_int_us(3, 6), i & 1, 0.0333333351f, s, 15.0f, 1.0f, 0);
    }
    q->timer2 -= 1;
    q->timer = rand_int_us(0x5A, 0xB4);
}
/* localdecomp:end func_L21_003A2248 */
