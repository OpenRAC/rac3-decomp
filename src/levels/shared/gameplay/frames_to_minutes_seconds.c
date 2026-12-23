#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_0032FAB8 */
/* Converts a frame count at 50 frames a second, rounded up to whole seconds, into minutes and
   seconds. */
void frames_to_minutes_seconds(s32 frames, s32 *minutes, s32 *seconds) {
    s32 total_seconds;
    s32 whole_minutes;

    total_seconds = (s32) (frames + 0x31) / 50;
    whole_minutes = total_seconds / 60;
    *seconds = total_seconds;
    *minutes = whole_minutes;
    *seconds -= whole_minutes * 0x3C;
}
/* localdecomp:end func_L03_0032FAB8 */

/* localdecomp:start func_L03_0032FAF0 */
extern f32 fast_cos(f32 a);
extern f32 fast_sin(f32 a);

/* Sets out to the point at the given angle and radius from in, in the horizontal plane; the
   height is copied and w is 0. */
void vec_offset_by_angle_xy(f32 *out, f32 *in, f32 angle, f32 radius) {
    out[0] = in[0] + radius * fast_cos(angle);
    out[1] = in[1] + radius * fast_sin(angle);
    out[2] = in[2];
    out[3] = 0.0f;
}
/* localdecomp:end func_L03_0032FAF0 */

/* localdecomp:start func_L03_0032FB70 */
/* Adds a full turn to a negative angle, so that -pi..pi becomes 0..2 pi. */
float angle_to_positive(float angle) {
    if (angle < 0.0f) return angle + 6.2831855f;
    return angle;
}
/* localdecomp:end func_L03_0032FB70 */
