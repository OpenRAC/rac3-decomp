#include "common.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "structs/vector.h"

/* localdecomp:start func_L04_004BB4F8 */

extern u8 camera_transform_marcadia[];
extern f32 segment_closest_point_xy(Vec4f *, s32, s32, u8 *);
extern f32 vec_distance_squared(Vec4f *, u8 *);

/* Returns whether the camera is farther than r from the segment a0-a1. */
s32 line_sound_out_of_range(s32 start, s32 end, f32 radius) {
    Vec4f nearest;
    segment_closest_point_xy(&nearest, start, end, camera_transform_marcadia);
    return radius * radius < vec_distance_squared(&nearest, camera_transform_marcadia);
}
/* localdecomp:end func_L04_004BB4F8 */
