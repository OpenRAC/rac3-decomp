#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_2.h"
#include "structs/moby.h"

/* localdecomp:start func_L33_0034F910 */
void vidcomic_remove_if_off_screen(void *);
void vidcomic_glob_burst_update(void *);
void vidcomic_glob_fly_update(void *);
void vidcomic_glob_bounce_update(void *);

/* Update for the glob projectile (class 0x174B): state 0 bursting, 1 flying, 2 bouncing. Removes
   it once it leaves the screen. */
void vidcomic_glob_update(struct Moby *moby) {
    u8 state;

    state = moby->state;
    switch (state) {                              /* irregular */
    case 0:
        vidcomic_glob_burst_update(moby);
        break;
    case 1:
        vidcomic_glob_fly_update(moby);
        break;
    case 2:
        vidcomic_glob_bounce_update(moby);
        break;
    }
    vidcomic_remove_if_off_screen(moby);
}
/* localdecomp:end func_L33_0034F910 */

/* localdecomp:start func_L33_0034F998 */
extern float vidcomic_glob_view_margin;
extern int vidcomic_point_in_view(void *, float);
extern void moby_remove(void *);

/* Removes the moby when it is outside the vid-comic camera's view by more than the margin
   `vidcomic_glob_view_margin`. */
void vidcomic_remove_if_off_screen(void *moby)
{
    if (vidcomic_point_in_view((char *)moby + 0x10, vidcomic_glob_view_margin) == 0) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L33_0034F998 */

/* localdecomp:start func_L33_0034F9D8 */
/* Stores a glob's splitting settings in its pvars: the speed, gravity, count range, class,
   radius, size and sideways spread of the smaller globs it breaks into. */
void vidcomic_glob_set_split(struct Moby *moby, f32 speed_scale, f32 gravity, s32 min_count, s32 max_count, s32 split_class, f32 radius, f32 size, f32 spread) {
    struct VidcomicGlobVars *pvars = moby->pvar;

    pvars->speed_scale = speed_scale;
    pvars->gravity = gravity;
    pvars->max_count = max_count;
    pvars->min_count = min_count;
    pvars->split_class = split_class;
    pvars->radius = radius;
    pvars->size = size;
    pvars->spread = spread;
}
/* localdecomp:end func_L33_0034F9D8 */
