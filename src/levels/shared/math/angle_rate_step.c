#include "common.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L01_00448140);

/* localdecomp:start func_L01_00448148 */
/* One step of a damped spring rate: the rate is clamped to the size of the error, gains gain
   times error less damping times itself, is capped when cap is positive, and is clamped to the
   error again. */
void angle_rate_step(f32 *rate, f32 error, f32 gain, f32 damping, f32 cap) {
    f32 old_rate;
    f32 abs_error;
    f32 new_rate;

    do {
        old_rate = *rate;
    } while (0);
    abs_error = __builtin_fabsf(error);
    if (abs_error < old_rate) {
        *rate = abs_error;
    } else if (old_rate < -abs_error) {
        *rate = -abs_error;
    }
    *rate = *rate + (gain * error - damping * *rate);
    if (cap > 0.0f) {
        if (cap < *rate) {
            *rate = cap;
        } else if (*rate < -cap) {
            *rate = -cap;
        }
    }
    do {
        new_rate = *rate;
    } while (0);
    error = __builtin_fabsf(error);
    if (error < new_rate) {
        *rate = error;
    } else if (new_rate < -error) {
        *rate = -error;
    }
}
/* localdecomp:end func_L01_00448148 */
