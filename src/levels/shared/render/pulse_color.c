#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_0043F5D0 */
extern f32 fast_sin(void *a0, void *a1);
extern void colour_lerp(void *a0, void *a1, f32 a2);
/* Blends two colors by a sine of the phase passed in the float register and returns the result,
   for pulsing tints. */
void PulseColor(void *color_a, void *color_b) {
    colour_lerp(color_a, color_b, fast_sin(color_a, color_b) * 0.5f + 0.5f);
}
/* localdecomp:end func_L03_0043F5D0 */
