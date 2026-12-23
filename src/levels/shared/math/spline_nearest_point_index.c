#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L03_004640A0);

/* localdecomp:start func_L03_004640A8 */
typedef struct {
    f32 v[4];
} Vec4;

typedef struct {
    s32 count;
    s32 pad[3];
    Vec4 items[1];
} VecList;

extern f32 vec_distance(Vec4 *, void *);

/* Returns the index of a list point near the position. The comparison is |distance - target|
   against the best raw distance, so with target 0 it is the nearest point. */
s32 spline_nearest_point_index(void *position, VecList *list, f32 target_distance) {
    s32 i;
    s32 best;
    f32 best_value;
    f32 distance;

    best = 0;
    best_value = 1e11f;
    for (i = 0; i < list->count; i++) {
        distance = vec_distance(&list->items[i], position);
        if (__builtin_fabsf(distance - target_distance) < best_value) {
            best_value = distance;
            best = i;
        }
    }
    return best;
}
/* localdecomp:end func_L03_004640A8 */
