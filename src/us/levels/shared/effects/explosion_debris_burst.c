#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
extern vu0_v4 camera_transform_us;
extern f32 vec_length_us(void *);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern s32 rand_int_us(s32, s32);
extern s32 random_next_us(void);
extern void vec_set_length_us(void *, void *, f32);
extern void clamp_vector_length(void *, void *, f32);
extern void debris_piece_spawn_us(void *, void *, s32, s32, s32, s32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);

/* localdecomp:start func_L01_00311700 */
void explosion_debris_burst_us(u8 *obj, f32 *pos) {
    vu0_v4 d;
    vu0_v4 w;
    vu0_v4 v;
    f32 len;
    f32 a;
    f32 b;
    s32 i;
    s32 flag;

    vec_sub_ab(&d, &camera_transform_us, pos);
    len = vec_length_us(&d);
    v = (vu0_v4){0.0f, 0.0f, 0.0f, 0.0f};
    v.x = rand_range_us(-1.0f, 1.0f);
    v.y = rand_range_us(-1.0f, 1.0f);
    v.z = rand_range_us(-1.0f, 1.0f);
    w = v;
    d.z = d.z + len * 0.5f;
    vec_set_length_us(&w, &w, len / 5.0f * NTSC_FRAME_TIME);
    vec_set_length_us(&d, &d, (len + len) * NTSC_FRAME_TIME);
    vec_add_ab(&w, &w, &d);
    clamp_vector_length(&w, &w, 0.16666667f);
    debris_piece_spawn_us(pos, &w, rand_int_us(60, 90), 0, 0, 0);
    for (i = 8; i >= 0; i--) {
        a = rand_range_us(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(75.0f));
        b = rand_angle_us();
        dir_from_angles_us(&v, rand_range_us(8.0f, 12.0f) * NTSC_FRAME_TIME, b, a);
        v.z = v.z + 0.050000004f;
        if (random_next_us() % 3 == 0) {
            flag = 1;
        } else {
            flag = 0;
        }
        vec_rotate_by_matrix_us(&v, &v, obj + 0xC0);
        debris_piece_spawn_us(pos, &v, rand_int_us(60, 90), flag, 0, 0);
    }
}
/* localdecomp:end func_L01_00311700 */
