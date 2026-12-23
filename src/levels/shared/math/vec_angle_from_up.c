#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "vu0.h"

/* declared by functions of L01_00450F00.c, which this file was cut from */
extern void vec_rotate_by_matrix(void *, void *, void *);

/* localdecomp:start func_L01_00450F60 */
#include "vu0.h"
extern s32 level_custom_gravity;
extern void gravity_direction(void *, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_length_xy(f32 *);
extern f32 fast_atan2(f32, f32);

/* Returns the angle between a vector and up (0 is straight up). On ordinary levels up is +z; on
   levels with their own gravity it is taken from the matrix passed, or from the level's up at
   the moby when that is 0. */
f32 vec_angle_from_up(u8 *moby, u8 *vec, s32 matrix) {
    f32 local[4];
    f32 up[4];
    f32 cos_up;

    if (level_custom_gravity == 0) {
        return fast_atan2(*(f32 *)(vec + 8), vec_length_xy((f32 *)vec));
    } else if (matrix != 0) {
        vec_rotate_by_matrix(local, vec, (void *)matrix);
        return fast_atan2(local[2], vec_length_xy(local));
    } else {
        gravity_direction(moby + 0x10, up, 1);
        vec_set_length(local, vec, 1.0f);
        cos_up = vec3_dot(local, up);
        return fast_atan2(cos_up, sqrt_asm(1.0f - cos_up));
    }
}
/* localdecomp:end func_L01_00450F60 */
