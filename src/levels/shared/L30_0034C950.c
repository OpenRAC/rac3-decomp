#include "common.h"

LINKER_REMNANT("asm/levels", func_L30_0034C950);

/* localdecomp:start func_L30_0034C958 */
#include "vu0.h"

extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

/* Moves a point by a random offset within a disc of the given radius in the x-z plane. */
void func_L30_0034C958(vu0_v4 *point, f32 radius)
{
    vu0_v4 offset;
    f32 distance;
    f32 angle;

    distance = func_003824E0(0.0f, radius);
    angle = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
    offset.x = func_0038D098(angle) * distance;
    offset.z = func_0038D0B0(angle) * distance;
    offset.y = 0.0f;
    vec_add_ab(point, point, &offset);
}
/* localdecomp:end func_L30_0034C958 */
