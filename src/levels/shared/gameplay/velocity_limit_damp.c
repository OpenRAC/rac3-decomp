#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_0034D808 */
#include "vu0.h"
extern f32 vec_length(void *v);                       /* length of a vector */
extern void vec_scale(void *d, void *s, f32 k);      /* scale a vector */
extern void vec_set_length(void *d, void *s, f32 len);    /* a vector of that length */

/* Slow a velocity faster than `max`: scale it by 1 - `damp`, then shorten it by `drop` (to zero
   when it is shorter). */
void velocity_limit_damp(void *vel, f32 max, f32 damp, f32 drop) {
    if (max < vec_length(vel)) {
        if (0.0f < damp) {
            vec_scale(vel, vel, 1.0f - damp);
        }
        if (0.0f < drop) {
            if (vec_length(vel) < drop) {
                qzero(vel);
            } else {
                vec_set_length(vel, vel, vec_length(vel) - drop);
            }
        }
    }
}
/* localdecomp:end func_L30_0034D808 */
