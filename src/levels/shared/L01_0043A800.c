#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0043A800 */
extern void func_003CA4A0(void *, s32, void *, void *);
extern void func_0038CE20(void *, void *, f32);

/* Poses the joint chain for class point `point` and writes that joint's position, scaled by the
   moby's scale, to `out`. The moby's rotation and position are not applied. */
void func_L01_0043A800(u8 *moby, s32 point, void *out) {
    f32 matrix[16];
    s32 point_id;
    f32 scale = *(f32 *)(moby + 44) * 0.0009765625f;
    point_id = point;
    func_003CA4A0(moby, 1, &point_id, matrix);
    func_0038CE20(out, &matrix[12], scale);
}
/* localdecomp:end func_L01_0043A800 */

/* localdecomp:start func_L01_0043A860 */
extern void func_L01_0043FDD0(u8 *);
extern void func_0038D000(void *, void *, void *);

/* Gets `count` joint points from func_L01_0043FDD0 and turns each into world space (moby scale,
   rotation, position). */
void func_L01_0043A860(u8 *moby, s32 count, s32 points_in, u8 *points) {
    f32 scale = *(f32 *)(moby + 44) * 0.0009765625f;
    func_L01_0043FDD0(moby);
    if (count > 0) {
        do {
            count--;
            func_0038CE20(points, points, scale);
            func_0038D000(points, points, moby + 192);
            vec_add_ab(points, points, moby + 16);
            points += 16;
        } while (count != 0);
    }
}
/* localdecomp:end func_L01_0043A860 */
