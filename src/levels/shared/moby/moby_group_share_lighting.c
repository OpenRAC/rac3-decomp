#include "common.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L04_004CA0B0 */
typedef struct { u8 p0[0x38]; long d38; } LitMoby;
typedef struct {
    u8 p0[0x44];
    s16 h44;
    u8 p46[0x1A0 - 0x46];
    LitMoby *arr[8];
} LightingSceneView;

extern LightingSceneView marcadia_playing_scene[];
extern void environment_apply_nearest_point(LitMoby *);

/* Applies environment lighting to the first moby of a group and copies its lights word to the
   others. */
void moby_group_share_lighting(void) {
    LightingSceneView *group = marcadia_playing_scene;
    LitMoby *first = group->arr[0];
    s32 i;
    environment_apply_nearest_point(first);
    for (i = 1; i < marcadia_playing_scene[0].h44; i++) {
        group->arr[i]->d38 = first->d38;
    }
}
/* localdecomp:end func_L04_004CA0B0 */
