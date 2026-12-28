#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `refractor_spinner_update` in
 * src/levels/shared/render/suck_vortex_refract_draw.c: 60 Hz steps (0.045, 0.01, 0.006, pi/10 for
 * PAL's x1.2 values).
 */
/* localdecomp:start func_L01_00366120 */
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);

/* Spins the gadget's moving part: ramps the speed up to 1 while active and otherwise settles it
   at 0.1, advances the angle and writes the rotation quaternion about axis `index` into the joint
   modifier. */
void refractor_spinner_update_us(f32 *a, f32 *b, f32 *c, s32 index, s32 active) {
    if (active) {
        *a += 0.045f;
        if (*a > 1.0f) *a = 1.0f;
    } else {
        if (*a < 0.1f) {
            *a += 0.01f;
            if (*a > 0.1f) *a = 0.1f;
        } else {
            *a -= 0.006f;
            if (*a < 0.1f) *a = 0.1f;
        }
    }
    *b = angle_add_us(*b, *a * DEG_TO_RAD(18.0f));
    c[index + 4] = fast_sin_us(*b * 0.5f);
    c[7] = fast_cos_us(*b * 0.5f);
}
/* localdecomp:end func_L01_00366120 */
