#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003C6B50 */
#include "vu0.h"
/* Turns the frame's movement from point into a rotation that is accumulated in the private data,
   probably to roll its wheels or legs, then drives three joint layers. */
void laser_bot_animate_motion_us(struct Moby *obj, void *point) {
    extern f32 vec3_dot_us(f32 *, f32 *);
    extern f32 angle_wrap_us(f32);
    extern void quat_from_axis_rotation_us(void *, s32, f32);
    extern void quat_multiply_us(void *, void *, void *);
    extern void joint_layer_drive(void *, void *, s32, f32, f32);
    vu0_v4 delta;
    vu0_v4 rotation;
    u8 *state = obj->pvar;
    vec_sub_ba(&delta, &obj->position, point);
    {
        f32 angle = vec3_dot_us((f32 *)&delta, (f32 *)(&obj->matrix[0]));
        angle = angle_wrap_us(angle / 0.3f);
        quat_from_axis_rotation_us(&rotation, 1, angle);
    }
    quat_multiply_us(state + 0x3D0, state + 0x3D0, &rotation);
    joint_layer_drive(obj, state + 0x240, 6, 0.01f, 0.3f);
    joint_layer_drive(obj, state + 0x2C0, 3, 0.03f, 0.3f);
    joint_layer_drive(obj, state + 0x340, 4, 0.03f, 0.3f);
}
/* localdecomp:end func_L07_003C6B50 */
