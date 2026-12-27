#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L01_0043A800 */
extern void moby_pose_chain(void *, s32, void *, void *);
extern void vec_scale(void *, void *, f32);

/* Poses the joint chain for class point `point` and writes that joint's position, scaled by the
   moby's scale, to `out`. The moby's rotation and position are not applied. */
void moby_joint_point_local(struct Moby *moby, s32 point, void *out) {
    f32 matrix[16];
    s32 point_id;
    f32 scale = moby->scale * 0.0009765625f;
    point_id = point;
    moby_pose_chain(moby, 1, &point_id, matrix);
    vec_scale(out, &matrix[12], scale);
}
/* localdecomp:end func_L01_0043A800 */

/* localdecomp:start func_L01_0043A860 */
extern void get_moby_joint_matrices_batch(struct Moby *);
extern void vec_rotate_by_matrix(void *, void *, void *);

/* Gets `count` joint points from `get_moby_joint_matrices_batch` and turns each into world space (moby scale,
   rotation, position). */
void moby_joint_points_world(struct Moby *moby, s32 count, s32 points_in, u8 *points) {
    f32 scale = moby->scale * 0.0009765625f;
    get_moby_joint_matrices_batch(moby);
    if (count > 0) {
        do {
            count--;
            vec_scale(points, points, scale);
            vec_rotate_by_matrix(points, points, moby->matrix);
            vec_add_ab(points, points, &moby->position);
            points += 16;
        } while (count != 0);
    }
}
/* localdecomp:end func_L01_0043A860 */
