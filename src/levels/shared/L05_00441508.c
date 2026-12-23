#include "common.h"

/* localdecomp:start func_L05_00441508 */
extern float func_0038DB00(float, float);
extern float func_0038DAB8(float, float);
/* Interpolates from one angle to another the short way round, by fraction c. */
float func_L05_00441508(float from, float to, float fraction) {
    return func_0038DAB8(from, func_0038DB00(to, from) * fraction);
}
/* localdecomp:end func_L05_00441508 */
