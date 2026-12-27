#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/collision/coll_segment_clip_positive.h"

/* localdecomp:start func_L01_0044A850 */
#include "vu0.h"

extern void vec_scale(void *, void *, f32);

/* For each axis on which b is negative, pulls b back along the line from a to where that
   coordinate is 0.1. */
void coll_segment_clip_positive(vu0_v4 *from, vu0_v4 *to)
{
    vu0_v4 start = *from;
    vu0_v4 delta;
    vu0_v4 *pv = &start;
    int i;

    for (i = 0; i < 3; i++) {
        if ((&to->x)[i] < 0.0f) {
            vec_sub_ba(&delta, to, pv);
            vec_scale(&delta, &delta, fabs_asm(((&pv->x)[i] - 0.1f) / (&delta.x)[i]));
            vec_add_ab(to, pv, &delta);
        }
    }
}
/* localdecomp:end func_L01_0044A850 */
