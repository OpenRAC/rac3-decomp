#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_emit_glare_burst.h"

/* localdecomp:start func_L03_003D0598 */
extern s32 damage_queue_get(u8 *, s32, s32);
extern void moby_break_with_effects(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
/* If `damage_queue_get` returns a record for the moby (probably a hit on it), breaks it apart
   with `moby_break_with_effects`, leaving class 7888. */
void breakable_wreck_1ed0_update(u8 *moby) {
    if (damage_queue_get(moby, -1, 0)) {
        moby_break_with_effects(moby, 31, 1, 7888, 1, 1, 1, 0, 0xC050C020, -1.0f, 2.5f);
    }
}
/* localdecomp:end func_L03_003D0598 */

/* localdecomp:start func_L03_003D0608 */
#include "vu0.h"
typedef int Q_3D0608 __attribute__((mode(TI)));
typedef union { f32 f[4]; Q_3D0608 q; } GlareVector;
extern void vec_jitter(void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void particle_spawn_glare(void *, void *, s32, f32);

static inline void copy_3D0608(GlareVector *d, GlareVector *s) { d->q = s->q; }

/* Throws count glares from a point offset along one axis of the moby's matrix (offsets scale
   with the moby), with the point jittered and each velocity along that axis plus a random
   sideways spread. The argument e is not used. */
void moby_emit_glare_burst(u8 *moby, s32 axis_row, s32 count, f32 forward_offset, f32 height_offset, f32 jitter, f32 spread, f32 e, f32 speed, f32 gravity) {
    GlareVector velocity;
    GlareVector pos;
    GlareVector offset;
    s16 r = axis_row;
    s32 i;

    for (i = 0; i < count; i++) {
        pos.q = ((Q_3D0608 *)moby)[1];
        vec_jitter(&pos, jitter);
        copy_3D0608(&offset, &((GlareVector *)moby)[r + 12]);
        vec_set_length(&offset, &offset, *(f32 *)(moby + 0x2C) / (*(f32 **)(moby + 0x24))[0x24/4] * forward_offset);
        pos.f[2] += *(f32 *)(moby + 0x2C) / (*(f32 **)(moby + 0x24))[0x24/4] * height_offset;
        vec_add_ab(&pos, &pos, &offset);
        copy_3D0608(&velocity, &((GlareVector *)moby)[r + 12]);
        vec_scale(&velocity, &velocity, rand_range(speed * 0.5f, speed) * 0.0200000014f);
        velocity.f[0] += rand_range(-spread, spread);
        velocity.f[1] += rand_range(-spread, spread);
        particle_spawn_glare(&pos, &velocity, 0x32, gravity * 0.000400000019f);
    }
}
/* localdecomp:end func_L03_003D0608 */

/* localdecomp:start func_L03_003D07E0 */
extern void moby_emit_glare_burst(u8 *, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 rand_int(s32, s32);

/* Every 50 to 400 frames, throws a burst of 3 glares from the moby; the countdown is the
   halfword at +0x96. */
void glare_burst_emitter_small_update(u8 *moby)
{
    if (*(u16 *)(moby + 150) == 0) {
        moby_emit_glare_burst(moby, 1, 3, -0.3f, 2.5f, 0.15f, 0.03f, 1.0f, -8.0f, 7.0f);
        *(u16 *)(moby + 150) = rand_int(50, 400);
    }
    *(u16 *)(moby + 150) -= 1;
}
/* localdecomp:end func_L03_003D07E0 */
