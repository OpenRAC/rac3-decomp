#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L32_003C4128 */
extern f32 vec_length(void *);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(f32 *, void *, f32);

/* Splits a vector into the part along an axis (projected) and the part at right angles to it
   (remainder). With a zero-length axis the whole vector goes to projected and the remainder is
   zero. */
void vec_split_on_axis(void *vector, void *axis, void *projected, void *remainder) {
    f32 dot;

    if (vec_length(axis) <= 0.0f) {
        *(vu0_q *)projected = *(vu0_q *)vector;
        qzero(remainder);
    } else {
        dot = vec3_dot(axis, vector);
        vec_scale((f32 *)projected, axis, dot / vec3_dot(axis, axis));
        __asm__ __volatile__(
            "lqc2 $vf1, %1\n"
            "lqc2 $vf2, %2\n"
            "vsub.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "=m"(*(vu0_v4 *)remainder)
            : "m"(*(vu0_v4 *)vector), "m"(*(vu0_v4 *)projected)
            : "vf1", "vf2");
    }
}
/* localdecomp:end func_L32_003C4128 */
