#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_projectile_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"


/* localdecomp:start func_L30_003B91E0 */
#include "vu0.h"
extern s32 vidcomic_projectile_life;
extern f32 vidcomic_projectile_radius_start;
extern f32 vidcomic_projectile_radius_end;
extern s32 timer_tick(void *);
extern void moby_remove(struct Moby *);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern f32 lerp(f32, f32, f32);
extern void vidcomic_ball_damage(struct Moby *, f32, f32, s32, s32, s32, vu0_q *, s32);

/* Update of a vid-comic projectile: moves it by the velocity in its pvars and damages what it
   touches, with a radius that goes from one tuning value to another over its life; removes it
   when its timer ends. */
void vidcomic_projectile_update(struct Moby *moby) {
    struct VidcomicProjectileVars *pvars = moby->pvar;

    if (timer_tick(&pvars->unk_10) != 0) {
        moby_remove(moby);
        return;
    }
    vec_add_ba(&moby->position, &moby->position, pvars);
    vidcomic_ball_damage(moby, 1.0f,
        lerp(vidcomic_projectile_radius_start, vidcomic_projectile_radius_end,
            cycle_phase_curve(1, 0, 0, (f32)pvars->unk_10, (f32)vidcomic_projectile_life, 1.0f)),
        (s32)pvars, 0, -1, &moby->position, 0);
}
/* localdecomp:end func_L30_003B91E0 */
