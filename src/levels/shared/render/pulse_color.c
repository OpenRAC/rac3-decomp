#include "common.h"

/* localdecomp:start func_L03_0043F5D0 */
extern f32 func_0038D0B0(void *a0, void *a1);
extern void func_0038DBD8(void *a0, void *a1, f32 a2);
/* Blends two colors by a sine of the phase passed in the float register and returns the result,
   for pulsing tints. */
void func_L03_0043F5D0(void *color_a, void *color_b) {
    func_0038DBD8(color_a, color_b, func_0038D0B0(color_a, color_b) * 0.5f + 0.5f);
}
/* localdecomp:end func_L03_0043F5D0 */
