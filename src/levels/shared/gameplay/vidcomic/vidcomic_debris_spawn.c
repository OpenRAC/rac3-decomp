#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L31_003AC0B0 */

extern u8 *moby_spawn(s32 a, s32 b);
extern void moby_follow_parent(u8 *m, s32 a);
extern void moby_set_class(u8 *m, s32 a);
extern void refresh_moby_spatial_bounds_from_basis(u8 *m);
extern f32 rand_range(f32 a, f32 b);
extern f32 angle_wrap_front(f32 a);
extern void moby_set_state(u8 *m, s32 a, s32 b);

/* Spawns a lump of debris (class 6948) with a velocity, damage, a delay before it can hit, an
   owner it ignores, gravity, a collision radius and a spin, with a random starting angle.
   Returns the moby, or 0. */
u8 *vidcomic_debris_spawn(u128_t *position, u128_t *velocity, s32 model_class, s32 damage, s32 arm_delay, s32 owner, f32 scale, f32 gravity, f32 radius, f32 spin) {
    u8 *moby;
    u8 *vars;

    moby = moby_spawn(6948, 80);
    if (moby != 0) {
        moby_follow_parent(moby, 0);
        if (model_class >= 0) {
            moby_set_class(moby, model_class);
        }
        *(u128_t *)(moby + 16) = *position;
        refresh_moby_spatial_bounds_from_basis(moby);
        *(u16 *)(moby + 52) &= ~5;
        *(f32 *)(moby + 244) = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        vars = *(u8 **)(moby + 104);
        *(f32 *)(moby + 44) = scale * *(f32 *)(*(u8 **)(moby + 36) + 36);
        *(u128_t *)vars = *velocity;
        *(s32 *)(vars + 16) = damage;
        *(f32 *)(vars + 24) = gravity;
        *(s32 *)(vars + 28) = arm_delay;
        *(s32 *)(vars + 32) = owner;
        *(f32 *)(vars + 36) = radius;
        *(f32 *)(vars + 40) = spin;
        *(s32 *)(vars + 60) = -1;
        *(s32 *)(moby + 152) = 0;
        moby_set_state(moby, 0, -1);
        return moby;
    }
    return 0;
}
/* localdecomp:end func_L31_003AC0B0 */

/* localdecomp:start func_L31_003AC210 */
/* Sets the debris moby's burst settings, used when it lands: how strongly fragments bounce,
   their damage, count range, class, radius, scale and sideways spread. */
void vidcomic_debris_set_burst(u8 *moby, s32 damage, s32 min_count, s32 max_count, s32 fragment_class, f32 bounce, f32 radius, f32 scale, f32 spread) {
    u8 *vars = *(u8 **)(moby + 104);
    *(f32 *)(vars + 44) = bounce;
    *(s32 *)(vars + 48) = damage;
    *(s32 *)(vars + 52) = max_count;
    *(s32 *)(vars + 56) = min_count;
    *(s32 *)(vars + 60) = fragment_class;
    *(f32 *)(vars + 64) = radius;
    *(f32 *)(vars + 68) = scale;
    *(f32 *)(vars + 72) = spread;
}
/* localdecomp:end func_L31_003AC210 */
