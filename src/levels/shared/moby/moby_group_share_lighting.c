#include "common.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_moby.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L04_004CA0B0 */

extern CutscenePlayback marcadia_playing_scene[];
extern void environment_apply_nearest_point(struct Moby *);

/* Applies environment lighting to the first moby of a group and copies its lights word to the
   others. */
void moby_group_share_lighting(void) {
    CutscenePlayback *group = marcadia_playing_scene;
    struct Moby *first = group->actors[0];
    s32 i;
    environment_apply_nearest_point(first);
    for (i = 1; i < marcadia_playing_scene[0].actor_count; i++) {
        ((struct Moby **)&group->actors[0])[i]->light = first->light;
    }
}
/* localdecomp:end func_L04_004CA0B0 */
