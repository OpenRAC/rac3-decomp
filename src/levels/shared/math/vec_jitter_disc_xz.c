#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L30_0034C950);

/* localdecomp:start func_L30_0034C958 */
#include "vu0.h"

extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* Moves a point by a random offset within a disc of the given radius in the x-z plane. */
void vec_jitter_disc_xz(vu0_v4 *point, f32 radius)
{
    vu0_v4 offset;
    f32 distance;
    f32 angle;

    distance = rand_range(0.0f, radius);
    angle = angle_wrap_front(rand_range(0.0f, 6.2831855f));
    offset.x = fast_cos(angle) * distance;
    offset.z = fast_sin(angle) * distance;
    offset.y = 0.0f;
    vec_add_ab(point, point, &offset);
}
/* localdecomp:end func_L30_0034C958 */
