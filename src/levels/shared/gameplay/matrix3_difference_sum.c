#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00644820 */
/* Returns the sum of the element differences a - b over the 3x3 parts of two matrices (rows 4
   floats apart). The differences are signed, so they can cancel; a0 is not used. */
f32 matrix3_difference_sum(void *a0, f32 *a, f32 *b) {
    f32 sum = 0.0f;
    s32 i, j;

    for (i = 0; i < 3; i++) {
        f32 *pa = a + i * 4;
        f32 *pb = b + i * 4;
        for (j = 0; j < 3; j++) {
            sum += pa[j] - pb[j];
        }
    }
    return sum;
}
/* localdecomp:end func_L39_00644820 */
