#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/segment_clip_vertical_cylinder.h"

/* localdecomp:start func_L05_0043F7E0 */
#include "vu0.h"


extern f32 segment_closest_point_xy(vu0_v4 *, vu0_v4 *, vu0_v4 *, vu0_v4 *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 fast_asin(f32);
extern f32 fast_cos(f32);

/* Clips a segment against a vertical cylinder of radius r around c (distances measured in x and
   y). Writes the entry and exit points and their fractions along the segment, and returns how
   many of them lie strictly inside the segment's range (0 on a miss). */
s32 segment_clip_vertical_cylinder(vu0_v4 *entry_point, vu0_v4 *exit_point, f32 *entry_fraction, f32 *exit_fraction, vu0_v4 *start, vu0_v4 *end, vu0_v4 center, f32 radius) {
    vu0_v4 segment;
    vu0_v4 flat_dir;
    vu0_v4 nearest;
    f32 nearest_fraction;
    f32 distance;
    f32 start_along;
    f32 length;
    f32 half_chord;
    f32 nearest_along;
    f32 along;
    s32 count;

    count = 0;
    nearest_fraction = segment_closest_point_xy(&nearest, start, end, &center);
    distance = vec_distance_xy(&nearest, &center);
    if (radius < distance) {
        *entry_point = nearest;
        *entry_fraction = nearest_fraction;
        *exit_point = nearest;
        *exit_fraction = nearest_fraction;
        return 0;
    }
    vec_sub_ab(&segment, end, start);
    flat_dir = segment;
    flat_dir.z = 0.0f;
    vec_set_length(&flat_dir, &flat_dir, 1.0f);
    start_along = start->x * flat_dir.x + start->y * flat_dir.y;
    length = (end->x * flat_dir.x + end->y * flat_dir.y) - start_along;
    if (nearest_fraction < 0.0001f || 0.999f < nearest_fraction) {
        vec_scale(&nearest, &segment, nearest_fraction);
        vec_add_ab(&nearest, &nearest, start);
        distance = vec_distance_xy(&nearest, &center);
    }
    nearest_along = nearest.x * flat_dir.x + nearest.y * flat_dir.y;
    half_chord = fast_cos(fast_asin(distance / radius)) * radius;
    along = (nearest_along - half_chord) - start_along;
    *entry_fraction = along;
    if (along < 0.0f) {
        *entry_point = *start;
    } else {
        if (length < along) {
            return 0;
        }
        vec_scale(entry_point, &flat_dir, along);
        count = 1;
        vec_add_ab(entry_point, entry_point, start);
    }
    *entry_fraction = *entry_fraction / length;
    entry_point->z = start->z + segment.z * *entry_fraction;
    along = (nearest_along + half_chord) - start_along;
    *exit_fraction = along;
    if (length < along) {
        *exit_point = *end;
    } else {
        if (along < 0.0f) {
            return 0;
        }
        vec_scale(exit_point, &flat_dir, along);
        count++;
        vec_add_ab(exit_point, exit_point, start);
    }
    *exit_fraction = *exit_fraction / length;
    exit_point->z = start->z + segment.z * *exit_fraction;
    return count;
}
/* localdecomp:end func_L05_0043F7E0 */
