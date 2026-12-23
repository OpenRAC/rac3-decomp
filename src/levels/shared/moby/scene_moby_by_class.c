#include "common.h"
#include "names/levels/data_10.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L10_00406780 */
typedef struct {
    u8 pad0[170];
    s16 id;
} SceneListedMoby;

typedef struct {
    u8 pad0[68];
    s16 count;
    u8 pad46[416 - 70];
    SceneListedMoby *items[1];
} SceneMobyList;

extern SceneMobyList cutscene_scene;

/* Returns the first moby in the scene's list whose class is id, or 0. */
SceneListedMoby *scene_moby_by_class(s32 class_id) {
    s32 i;
    for (i = 0; i < cutscene_scene.count; i++) {
        SceneListedMoby *moby = cutscene_scene.items[i];
        if (moby != 0 && moby->id == class_id) {
            return moby;
        }
    }
    return 0;
}
/* localdecomp:end func_L10_00406780 */
