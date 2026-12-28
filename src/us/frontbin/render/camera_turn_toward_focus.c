#include "common.h"
#include "names/us/frontbin.h"
#include "structs/render_types.h"

/*
 * NTSC-U version of `camera_turn_toward_focus` in src/frontbin/render/overlay_draw.c: (frontbin).
 */
/* localdecomp:start func_U_003DE260 */
#include "vu0.h"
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

/* Turns the camera to face the focus point at `overlay_camera_focus`: takes half the angle
   between its view axis and the direction to the point and rotates by it, either at once or eased
   through speed. */
void camera_turn_toward_focus(f32 *vel_x, s32 arg1)
{
    CameraBasis3x4 a;
    CameraBasis3x4 b;
    CameraBasis3x4 c;
    Block16 d;
    Block16 e;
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
        approach_eased_speed(vel_x, v, DEG_TO_RAD(2.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(2.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
        quaternion_from_axis_sine(&d, &d, -*vel_x);
    }
    front_mat3_from_quat(&d, &a);
    matrix_multiply(overlay_camera_matrix_us, &a, overlay_camera_matrix_us);
}
/* localdecomp:end func_U_003DE260 */
