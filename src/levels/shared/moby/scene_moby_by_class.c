#include "common.h"
#include "names/levels/data_10.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_movie.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L10_00406780 */


extern CutscenePlayback cutscene_scene;

/* Returns the first moby in the scene's list whose class is id, or 0. */
struct Moby *scene_moby_by_class(s32 class_id) {
    s32 i;
    for (i = 0; i < cutscene_scene.actor_count; i++) {
        struct Moby *moby = ((struct Moby **)&cutscene_scene.actors[0])[i];
        if (moby != 0 && moby->oclass == class_id) {
            return moby;
        }
    }
    return 0;
}
/* localdecomp:end func_L10_00406780 */
