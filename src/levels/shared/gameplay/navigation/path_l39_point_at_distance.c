#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L39_005D62A8);

/* localdecomp:start func_L39_005D62B8 */
#include "vu0.h"
typedef struct {
    s32 count;
    u8 pad4[0xC];
    vu0_v4 pts[1];
} EvenSegmentPath;
extern void vec_set_length(void *, void *, f32);

/* Finds the point a distance `distance` along a path whose segments are taken to be
   `segment_len` long: stores the segment index, the distance into that segment and the point,
   clamped to the first or last point. */
void path_l39_point_at_distance(EvenSegmentPath *path, s32 *segment, f32 *segment_dist, vu0_v4 *out, f32 distance, f32 segment_len) {
    vu0_v4 tmp;
    vu0_v4 delta;
    s32 i;
    s32 last;

    i = (s32)(distance / segment_len);
    *segment = i;
    last = path->count - 1;
    if (i >= last) {
        *segment = last;
        *segment_dist = 0.0f;
        *out = *(path->pts + *segment);
        return;
    }
    if (i < 0) {
        *segment = 0;
        *segment_dist = 0.0f;
        *out = *(path->pts + *segment);
        return;
    }
    *segment_dist = distance - (f32)i * segment_len;
    vec_sub_ba(&delta, &path->pts[*segment + 1], &path->pts[*segment]);
    *out = tmp = delta;
    vec_set_length(out, out, *segment_dist);
    vec_add_ab(&delta, out, &path->pts[*segment]);
    *out = tmp = delta;
}
/* localdecomp:end func_L39_005D62B8 */

LINKER_REMNANT("asm/levels", func_L39_005D63C0);
