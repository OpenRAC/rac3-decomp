#include "common.h"
#include "names/levels/level_14.h"
#include "vu0.h"

/* localdecomp:start func_L14_003F9A10 */
/* Scales a 4x4 matrix by a factor into dst. */
void matrix4_scale(void *dst, void *src, f32 scale) {
    mat_scale(dst, src, scale);
}
/* localdecomp:end func_L14_003F9A10 */
