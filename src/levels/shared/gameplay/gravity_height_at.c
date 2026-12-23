#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6740.h"

/* localdecomp:start func_L01_00451580 */
extern s32 gravity_cylinder_mode[];
extern u8 level_gravity_point[];
extern u8 level_gravity_axis_point[];
extern f32 vec_distance(void *, void *);
/* Returns the point's height under the level's own gravity: its distance from the point at
   `level_gravity_point`, or, when `gravity_cylinder_mode` is set, 100 less its distance from `level_gravity_axis_point`. */
f32 gravity_height_at(void *point) {
    if (gravity_cylinder_mode[0] != 0) {
        return 100.0f - vec_distance(point, level_gravity_axis_point);
    }
    return vec_distance(point, level_gravity_point);
}
/* localdecomp:end func_L01_00451580 */

/* localdecomp:start func_L01_004515D8 */
extern void vec_scale(f32 *, void *, f32);

extern void matrix_align_up(s32, f32 *, s32);
/* Negates the vector b (usually a down direction) and passes it with a and c to `matrix_align_up`,
   probably to stand a matrix upright against it. */
void matrix_align_to_down(s32 matrix, s32 down, s32 out_matrix) {
    f32 up[4];
    ((void (*)(f32 *, f32))vec_scale)(up, -1.0f);
    matrix_align_up(matrix, up, out_matrix);
}
/* localdecomp:end func_L01_004515D8 */
