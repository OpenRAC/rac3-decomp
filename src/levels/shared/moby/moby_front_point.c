#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L19_00335408 */
extern f32 moby_front_point_distance;
__asm__(".extern D_L19_001DCD10, 4");
extern void vec_scale(void *, void *, f32);

/* Writes the point at a fixed distance (`moby_front_point_distance`) along the moby's forward row from its
   position. */
void moby_front_point(u8 *moby, void *out) {
    vec_scale(out, moby + 0xC0, moby_front_point_distance);
    vec_add_ba(out, out, moby + 0x10);
}
/* localdecomp:end func_L19_00335408 */
