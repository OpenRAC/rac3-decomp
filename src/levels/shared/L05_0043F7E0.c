#include "common.h"

/* localdecomp:start func_L05_0043F7E0 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_43F7E0;

extern f32 func_L01_004464C8_0043F7E0(V4_43F7E0 *, V4_43F7E0 *, V4_43F7E0 *, V4_43F7E0 *);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038D0C8(f32);
extern f32 func_0038D098(f32);

/* Clips a segment against a vertical cylinder of radius r around c (distances measured in x and
   y). Writes the entry and exit points and their fractions along the segment, and returns how
   many of them lie strictly inside the segment's range (0 on a miss). */
s32 func_L05_0043F7E0(V4_43F7E0 *entry_point, V4_43F7E0 *exit_point, f32 *entry_fraction, f32 *exit_fraction, V4_43F7E0 *start, V4_43F7E0 *end, V4_43F7E0 center, f32 radius) {
    V4_43F7E0 segment;
    V4_43F7E0 flat_dir;
    V4_43F7E0 nearest;
    f32 nearest_fraction;
    f32 distance;
    f32 start_along;
    f32 length;
    f32 half_chord;
    f32 nearest_along;
    f32 along;
    s32 count;

    count = 0;
    nearest_fraction = func_L01_004464C8_0043F7E0(&nearest, start, end, &center);
    distance = func_0038CF38(&nearest, &center);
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
    func_0038CF68(&flat_dir, &flat_dir, 1.0f);
    start_along = start->x * flat_dir.x + start->y * flat_dir.y;
    length = (end->x * flat_dir.x + end->y * flat_dir.y) - start_along;
    if (nearest_fraction < 0.0001f || 0.999f < nearest_fraction) {
        func_0038CE20(&nearest, &segment, nearest_fraction);
        vec_add_ab(&nearest, &nearest, start);
        distance = func_0038CF38(&nearest, &center);
    }
    nearest_along = nearest.x * flat_dir.x + nearest.y * flat_dir.y;
    half_chord = func_0038D098(func_0038D0C8(distance / radius)) * radius;
    along = (nearest_along - half_chord) - start_along;
    *entry_fraction = along;
    if (along < 0.0f) {
        *entry_point = *start;
    } else {
        if (length < along) {
            return 0;
        }
        func_0038CE20(entry_point, &flat_dir, along);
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
        func_0038CE20(exit_point, &flat_dir, along);
        count++;
        vec_add_ab(exit_point, exit_point, start);
    }
    *exit_fraction = *exit_fraction / length;
    exit_point->z = start->z + segment.z * *exit_fraction;
    return count;
}
/* localdecomp:end func_L05_0043F7E0 */
