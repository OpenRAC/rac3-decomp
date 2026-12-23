#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U counterpart of func_003E37B0 (frontbin). */
/* localdecomp:start func_U_003DE260 */
#include "vu0.h"
typedef struct { char pad[48]; } CameraBasis3x4;
typedef struct { char pad[16]; } __attribute__((aligned(16))) Block16_003E37B0;
extern f32 overlay_camera_focus_us;
__asm__(".extern D_U_001D9E90, 16");
extern f32 D_U_00222480_003DE260[];
extern s32 camera_tilt_base_angles_us;
__asm__(".extern D_U_001D9580, 4");
extern f32 overlay_camera_matrix_us[];
extern void vec_set_length(void *, void *, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec3_cross(void *, void *, void *);
extern f32 vec_length(void *);
extern void quaternion_from_axis_sine(void *, void *, f32);
extern void approach_eased_speed(void *, f32, f32, f32, f32);
extern void front_mat3_from_quat(void *, void *);

void camera_turn_toward_focus(f32 *arg0, s32 arg1)
{
    CameraBasis3x4 a;
    CameraBasis3x4 b;
    CameraBasis3x4 c;
    Block16_003E37B0 d;
    Block16_003E37B0 e;
    f32 v;
    vec_sub_ba(&e, D_U_00222480_003DE260, &overlay_camera_focus_us);
    vec_set_length(&e, &e, 1.0f);
    mat3_from_euler_vu0(&c, &camera_tilt_base_angles_us);
    matrix_multiply(&b, D_U_00222480_003DE260 + 8, &c);
    vec3_cross(&d, &b, &e);
    v = vec_length(&d) * 0.5f;
    if (arg1 != 0) {
        quaternion_from_axis_sine(&d, &d, -v);
    } else {
        approach_eased_speed(arg0, v, 0.0005817764322273433f, 0.0005817764322273433f, 0.05235988274216652f);
        quaternion_from_axis_sine(&d, &d, -*arg0);
    }
    front_mat3_from_quat(&d, &a);
    matrix_multiply(overlay_camera_matrix_us, &a, overlay_camera_matrix_us);
}
/* localdecomp:end func_U_003DE260 */
