#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L31_003AC0B0 */

extern struct Moby *moby_spawn(s32 a, s32 b);
extern void moby_follow_parent(struct Moby *m, s32 a);
extern void moby_set_class(struct Moby *m, s32 a);
extern void refresh_moby_spatial_bounds_from_basis(struct Moby *m);
extern f32 rand_range(f32 a, f32 b);
extern f32 angle_wrap_front(f32 a);
extern void moby_set_state(struct Moby *m, s32 a, s32 b);

/* Spawns a lump of debris (class 6948) with a velocity, damage, a delay before it can hit, an
   owner it ignores, gravity, a collision radius and a spin, with a random starting angle.
   Returns the moby, or 0. */
struct Moby *vidcomic_debris_spawn(vu0_q *position, vu0_q *velocity, s32 model_class, s32 damage, s32 arm_delay, s32 owner, f32 scale, f32 gravity, f32 radius, f32 spin) {
    struct Moby *moby;
    struct VidcomicDebrisVars *vars;

    moby = moby_spawn(6948, 80);
    if (moby != 0) {
        moby_follow_parent(moby, 0);
        if (model_class >= 0) {
            moby_set_class(moby, model_class);
        }
        *(vu0_q *)&moby->position = *position;
        refresh_moby_spatial_bounds_from_basis(moby);
        moby->mode_flags &= ~5;
        moby->rotation.y = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        vars = moby->pvar;
        moby->scale = scale * moby->pclass->scale;
        *(vu0_q *)&vars->unk_00 = *velocity;
        vars->damage_10 = damage;
        vars->gravity = gravity;
        vars->arm_delay = arm_delay;
        vars->owner = owner;
        vars->radius_24 = radius;
        vars->spin = spin;
        vars->fragment_class = -1;
        moby->collision = 0;
        moby_set_state(moby, 0, -1);
        return moby;
    }
    return 0;
}
/* localdecomp:end func_L31_003AC0B0 */

/* localdecomp:start func_L31_003AC210 */
/* Sets the debris moby's burst settings, used when it lands: how strongly fragments bounce,
   their damage, count range, class, radius, scale and sideways spread. */
void vidcomic_debris_set_burst(struct Moby *moby, s32 damage, s32 min_count, s32 max_count, s32 fragment_class, f32 bounce, f32 radius, f32 scale, f32 spread) {
    struct VidcomicDebrisVars *vars = moby->pvar;
    vars->bounce = bounce;
    vars->damage_30 = damage;
    vars->max_count = max_count;
    vars->min_count = min_count;
    vars->fragment_class = fragment_class;
    vars->radius_40 = radius;
    vars->scale = scale;
    vars->spread = spread;
}
/* localdecomp:end func_L31_003AC210 */
