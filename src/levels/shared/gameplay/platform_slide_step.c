#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_003434E8 */
extern f32 vec_distance(void *, void *);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern void platform_set_fraction(struct Moby *, f32);

/*
 * Eases the platform along its track: turns its current point into a fraction between the start
 * and end points, moves that towards 1 or 0 according to the pvars flag, clamps it and applies it.
 */
void platform_slide_step(struct Moby *moby) {
    struct VidcomicVars *pvars = moby->pvar;
    f32 fraction;
    f32 goal;
    s32 to_end;
    f32 a;

    a = vec_distance(&pvars->position, &pvars->position2);
    a = a / vec_distance(&pvars->position2, &pvars->end);
    to_end = pvars->saved_side;
    fraction = a;
    goal = 0.0f;
    if (to_end) {
        goal = 1.0f;
    }
    approach_eased(&fraction, &pvars->unk_164, goal, pvars->acceleration, pvars->decel, pvars->max_speed);
    if (fraction > 1.0f) {
        fraction = 1.0f;
    } else if (fraction < 0.0f) {
        fraction = 0.0f;
    }
    platform_set_fraction(moby, fraction);
}
/* localdecomp:end func_L30_003434E8 */

/* localdecomp:start func_L30_003435C0 */
extern u8 hero_position[];

extern void platform_slide_step(struct Moby *);

/*
 * Moves the platform towards whichever end of its track is nearer the hero. When the pvars byte is
 * set, the stored direction flag is restored afterwards.
 */
void platform_follow_hero(struct Moby *moby) {
    struct VidcomicVars *pvars = moby->pvar;
    int saved;
    f32 start_dist;
    if (pvars->unk_1B7) {
        saved = pvars->saved_side;
    }
    start_dist = vec_distance(hero_position, &pvars->position2);
    pvars->saved_side = vec_distance(hero_position, &pvars->end) < start_dist;
    platform_slide_step(moby);
    if (pvars->unk_1B7) {
        pvars->saved_side = saved;
    }
}
/* localdecomp:end func_L30_003435C0 */
