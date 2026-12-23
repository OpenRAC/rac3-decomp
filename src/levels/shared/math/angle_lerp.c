#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L05_00441508 */
extern float angle_sub(float, float);
extern float angle_add(float, float);
/* Interpolates from one angle to another the short way round, by fraction c. */
float angle_lerp(float from, float to, float fraction) {
    return angle_add(from, angle_sub(to, from) * fraction);
}
/* localdecomp:end func_L05_00441508 */
