#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006205B0 */
#include "vu0.h"
extern f32 video_frame_seconds;
extern void vec_scale(void *, void *, f32);

/* Writes the velocity that takes point `b` to point `a` in the time between `*start` and `*now`,
   in units per second. */
void vec_velocity_between(void *velocity, void *b, void *a, s32 *start, s32 *now) {
    f32 per_second;

    per_second = 1.0f / ((f32)(*now - *start) / (video_frame_seconds * 1000.0f));
    vec_sub_ab(velocity, a, b);
    vec_scale(velocity, velocity, per_second);
}
/* localdecomp:end func_L39_006205B0 */
