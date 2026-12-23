#include "common.h"

/* localdecomp:start func_L19_00336008 */
#include "vu0.h"

typedef int Q_00336008 __attribute__((mode(TI)));
typedef struct {
    vu0_v4 head;
    vu0_v4 pts[1];
} S_00336008;

extern Q_00336008 D_L19_001D66F0[];
extern void func_0038CE20(void *, void *, f32);

/* Writes the average of the first n points of a path, or the vector in D_L19_001D66F0 when there
   is no path or no points. */
void func_L19_00336008(vu0_v4 *center, S_00336008 *path, s32 point_count) {
    vu0_v4 *point;
    f32 divisor;
    s32 i;

    *(Q_00336008 *)center = D_L19_001D66F0[0];
    if (path == 0 || point_count == 0) {
        return;
    }
    divisor = point_count;
    point = path->pts;
    for (i = 0; i < point_count; i++) {
        vec_add_ba(center, center, point);
        point++;
    }
    func_0038CE20(center, center, 1.0f / divisor);
}
/* localdecomp:end func_L19_00336008 */
