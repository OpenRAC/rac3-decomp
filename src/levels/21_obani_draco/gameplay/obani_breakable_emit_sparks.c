#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "pvars/obani_draco.h"
#include "structs/moby.h"


/* localdecomp:start func_L21_003A3BA0 */
#include "vu0.h"
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);

/* Emits two sprays of particles from a random point on a small ring in front of the moby, then
   uses up one of the remaining bursts and sets a random delay until the next. */
void obani_breakable_emit_sparks(struct Moby *moby)
{
    vu0_v4 offset;
    vu0_v4 velocity;
    vu0_v4 axis;
    f32 inverse_scale;
    f32 scale;
    f32 angle;
    struct ObaniBreakableEmitSparksVars *pvars;
    s32 i;

    inverse_scale = 1.0f / moby->pclass->scale;
    pvars = moby->pvar;
    scale = inverse_scale * moby->scale;
    angle = rand_angle();
    qzero(&offset);
    offset.x = fast_cos(angle) * 1.1f;
    offset.y = fast_sin(angle) * 1.1f + 1.1f;
    vec_scale(&offset, &offset, inverse_scale);
    for (i = 0; i < 2; i++) {
        vec_scale(&velocity, &moby->matrix[2], rand_range(0.0f, 2.0f));
        vec_scale(&axis, moby->matrix, rand_range(-1.0f, 1.0f));
        vec_add_ab(&velocity, &axis, &velocity);
        vec_scale(&axis, &moby->matrix[1], rand_range(-1.0f, 1.0f));
        vec_add_ab(&velocity, &axis, &velocity);
        vec_set_length(&velocity, &velocity, rand_range(1.5f, 3.0f) * 0.020000001f);
        ((void (*)(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32))moby_particle_spray)(moby, &offset, 0.0f, &velocity, rand_int(3, 6), i & 1, 0.040000003f, scale, 15.0f, 1.0f, 0);
    }
    pvars->timer2 -= 1;
    pvars->timer = (rand_int(0x5A, 0xB4) * 5 + 2) / 6;
}
/* localdecomp:end func_L21_003A3BA0 */
