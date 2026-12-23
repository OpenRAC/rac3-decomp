#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_00336008 */
#include "vu0.h"

typedef int Q_00336008 __attribute__((mode(TI)));
typedef struct {
    vu0_v4 head;
    vu0_v4 pts[1];
} CentroidPath;

extern Q_00336008 zero_vector[];
extern void vec_scale(void *, void *, f32);

/* Writes the average of the first n points of a path, or the vector in `zero_vector` when there
   is no path or no points. */
void path_centroid(vu0_v4 *center, CentroidPath *path, s32 point_count) {
    vu0_v4 *point;
    f32 divisor;
    s32 i;

    *(Q_00336008 *)center = zero_vector[0];
    if (path == 0 || point_count == 0) {
        return;
    }
    divisor = point_count;
    point = path->pts;
    for (i = 0; i < point_count; i++) {
        vec_add_ba(center, center, point);
        point++;
    }
    vec_scale(center, center, 1.0f / divisor);
}
/* localdecomp:end func_L19_00336008 */
