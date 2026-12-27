#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L06_0045AFF8 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 pad[3];
    /* 0x10 */ vu0_v4 p[1];
} PathPointList;
extern s32 path_nearest_point(void *, void *, u8);
extern f32 vec3_dot(void *, void *);
extern void segment_l01_closest_point(void *, void *, void *, void *, f32);

/* Finds the place on the path nearest to pos: takes the nearest path point, then projects onto
   the segment before or after it. Writes the place to out and returns the index of the point
   that starts that segment (the last index if pos is past the end). */
s32 path_project_point(void *out, s32 *path, void *pos) {
    vu0_v4 direction;
    vu0_v4 tmp;
    PathPointList *points;
    s32 i;
    s32 count;
    f32 pos_along;

    points = (PathPointList *)path;
    tmp = *(vu0_v4 *)pos;
    i = path_nearest_point(&tmp, points, 1);
    count = points->count;
    if (i == count - 1) {
        vec_sub_ba(&direction, &points->p[i], &points->p[i - 1]);
        pos_along = vec3_dot(pos, &direction);
        if (vec3_dot(&points->p[i], &direction) < pos_along) {
            *(vu0_v4 *)out = points->p[i];
            return i;
        }
        segment_l01_closest_point(out, pos, &points->p[i - 1], &points->p[i], 0.0f);
        return count - 2;
    }
    if (i == 0) {
        vec_sub_ba(&direction, &points->p[1], &points->p[0]);
        pos_along = vec3_dot(pos, &direction);
        if (pos_along < vec3_dot(&points->p[0], &direction)) {
            *(vu0_v4 *)out = points->p[0];
            return 0;
        }
        segment_l01_closest_point(out, pos, &points->p[0], &points->p[1], 0.0f);
        return 0;
    }
    vec_sub_ba(&direction, &points->p[i + 1], &points->p[i - 1]);
    pos_along = vec3_dot(pos, &direction);
    if (vec3_dot(&points->p[i], &direction) < pos_along) {
        segment_l01_closest_point(out, pos, &points->p[i], &points->p[i + 1], 0.0f);
        return i;
    }
    segment_l01_closest_point(out, pos, &points->p[i - 1], &points->p[i], 0.0f);
    return i - 1;
}
/* localdecomp:end func_L06_0045AFF8 */

/* localdecomp:start func_L06_0045B1F8 */
#include "vu0.h"

extern s32 path_project_point(void *out, s32 *path, void *pos);
extern f32 vec_length(void *v);

/* Locates pos on the path: writes the segment index to *idx and the distance from that segment's
   start point to *dist (0 at the last point). */
void path_locate(s32 *path, void *pos, s32 *segment, f32 *offset) {
    vu0_v4 nearest;
    vu0_v4 delta;
    s32 index;

    index = path_project_point(&nearest, path, pos);
    *segment = index;
    if (index == *path - 1) {
        *offset = 0.0f;
        return;
    }
    vec_sub_ab(&delta, &nearest, (u8 *)path + index * 16 + 0x10);
    *offset = vec_length(&delta);
}
/* localdecomp:end func_L06_0045B1F8 */
