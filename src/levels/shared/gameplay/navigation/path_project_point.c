#include "common.h"

/* localdecomp:start func_L06_0045AFF8 */
#include "vu0.h"
typedef struct { s32 n; s32 pad[3]; vu0_v4 p[1]; } Path_0045AFF8;
extern s32 func_L06_004591F8(void *, void *, u8);
extern f32 func_0038CE68(void *, void *);
extern void func_L01_00476920(void *, void *, void *, void *, f32);

/* Finds the place on the path nearest to pos: takes the nearest path point, then projects onto
   the segment before or after it. Writes the place to out and returns the index of the point
   that starts that segment (the last index if pos is past the end). */
s32 func_L06_0045AFF8(void *out, s32 *path, void *pos) {
    vu0_v4 direction;
    vu0_v4 tmp;
    Path_0045AFF8 *points;
    s32 i;
    s32 count;
    f32 pos_along;

    points = (Path_0045AFF8 *)path;
    tmp = *(vu0_v4 *)pos;
    i = func_L06_004591F8(&tmp, points, 1);
    count = points->n;
    if (i == count - 1) {
        vec_sub_ba(&direction, &points->p[i], &points->p[i - 1]);
        pos_along = func_0038CE68(pos, &direction);
        if (func_0038CE68(&points->p[i], &direction) < pos_along) {
            *(vu0_v4 *)out = points->p[i];
            return i;
        }
        func_L01_00476920(out, pos, &points->p[i - 1], &points->p[i], 0.0f);
        return count - 2;
    }
    if (i == 0) {
        vec_sub_ba(&direction, &points->p[1], &points->p[0]);
        pos_along = func_0038CE68(pos, &direction);
        if (pos_along < func_0038CE68(&points->p[0], &direction)) {
            *(vu0_v4 *)out = points->p[0];
            return 0;
        }
        func_L01_00476920(out, pos, &points->p[0], &points->p[1], 0.0f);
        return 0;
    }
    vec_sub_ba(&direction, &points->p[i + 1], &points->p[i - 1]);
    pos_along = func_0038CE68(pos, &direction);
    if (func_0038CE68(&points->p[i], &direction) < pos_along) {
        func_L01_00476920(out, pos, &points->p[i], &points->p[i + 1], 0.0f);
        return i;
    }
    func_L01_00476920(out, pos, &points->p[i - 1], &points->p[i], 0.0f);
    return i - 1;
}
/* localdecomp:end func_L06_0045AFF8 */

/* localdecomp:start func_L06_0045B1F8 */
#include "vu0.h"

extern s32 func_L06_0045AFF8(void *out, s32 *path, void *pos);
extern f32 func_0038CEA8(void *v);

/* Locates pos on the path: writes the segment index to *idx and the distance from that segment's
   start point to *dist (0 at the last point). */
void func_L06_0045B1F8(s32 *path, void *pos, s32 *segment, f32 *offset) {
    vu0_v4 nearest;
    vu0_v4 delta;
    s32 index;

    index = func_L06_0045AFF8(&nearest, path, pos);
    *segment = index;
    if (index == *path - 1) {
        *offset = 0.0f;
        return;
    }
    vec_sub_ab(&delta, &nearest, (u8 *)path + index * 16 + 0x10);
    *offset = func_0038CEA8(&delta);
}
/* localdecomp:end func_L06_0045B1F8 */
