#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L05_00355700 */
extern s32 swaying_spinner_sway_stiffness;
extern s32 swaying_spinner_sway_damping;
extern s32 swaying_spinner_sway_push_gain;
extern s32 swaying_spinner_sway_kick_scale;
extern s32 swaying_spinner_sway_limits;
extern s32 swaying_spinner_wobble_amplitude;
extern s32 swaying_spinner_wobble_rate;
extern f32 swaying_spinner_spin_accel;
extern f32 swaying_spinner_spin_speed;
__asm__(".extern D_L05_001DD590, 4");
__asm__(".extern D_L05_001DD5A0, 4");
__asm__(".extern D_L05_001DD5B0, 4");
__asm__(".extern D_L05_001DD5C0, 4");
__asm__(".extern D_L05_001DD5D0, 4");
__asm__(".extern D_L05_001DD5E0, 4");
__asm__(".extern D_L05_001DD5F0, 4");
__asm__(".extern D_L05_001DD580, 4");
__asm__(".extern D_L05_001DD584, 4");
extern void front_moby_wobble_init(void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *);
extern void joint_layer_hook(void *, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);
extern void moby_sway_update(void *, void *, s32);
extern void matrix_to_angles(void *, void *);
extern f32 angle_add(f32, f32);
extern void quat_from_axis_rotation(void *, s32, f32);
extern void moby_attachments_place(void *, void *);
extern void moby_record_motion(void *, void *, void *, void *);

/* Update of a swaying moby with a spinning joint. It sets up the sway, the joint layer and any
   attached mobys, then each frame sways, eases the joint's spin towards its target speed, places
   the attachments and records its own movement in the moving-collision record at pvars+0x30. */
void swaying_spinner_update(u8 *moby) {
    vu0_v4 old_pos;
    vu0_v4 old_angles;
    vu0_v4 movement;
    u8 *pvars;
    f32 speed_change;
    f32 max_change;

    *(vu0_q *)&old_pos = *(vu0_q *)(moby + 0x10);
    *(vu0_q *)&old_angles = *(vu0_q *)(moby + 0xF0);
    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        *(s32 *)(pvars + 0x6C) |= 1;
        *(vu0_q *)(pvars + 0x70) = *(vu0_q *)(moby + 0x10);
        front_moby_wobble_init(moby, pvars + 0x70, 0, 0, &swaying_spinner_wobble_amplitude, &swaying_spinner_wobble_rate, &swaying_spinner_sway_stiffness, &swaying_spinner_sway_damping,
                      &swaying_spinner_sway_push_gain, &swaying_spinner_sway_limits, &swaying_spinner_sway_kick_scale);
        joint_layer_hook(moby, 0, pvars + 0x130);
        moby_set_state(moby, 1, -1);
        if (*(s32 *)(pvars + 0x188) == -1 && *(long *)(pvars + 0x180) == -1) {
            return;
        }
        moby[0x30] = 0xFF;
        moby_build_attachment_transforms(moby, pvars + 0x190, 0x40, *(s32 *)(pvars + 0x188), *(s32 *)(pvars + 0x180), *(s32 *)(pvars + 0x184), 7, 0);
        pvars[0x158A] = 1;
    }
    moby_sway_update(moby, pvars + 0x70, 0);
    matrix_to_angles(moby + 0xC0, moby + 0xF0);
    speed_change = swaying_spinner_spin_speed * 0.017453292f * 0.020000001f - *(f32 *)(pvars + 0x174);
    max_change = swaying_spinner_spin_accel * 0.017453292f * 0.00040000002f;
    if (speed_change > max_change) {
        speed_change = max_change;
    } else if (speed_change < -max_change) {
        speed_change = -max_change;
    }
    *(f32 *)(pvars + 0x174) += speed_change;
    *(f32 *)(pvars + 0x170) = angle_add(*(f32 *)(pvars + 0x170), *(f32 *)(pvars + 0x174));
    quat_from_axis_rotation(pvars + 0x140, 1, *(f32 *)(pvars + 0x170));
    if (*(s32 *)(pvars + 0x188) != -1 || *(long *)(pvars + 0x180) != -1) {
        moby_attachments_place(moby, pvars + 0x190);
    }
    vec_sub_ab(&movement, moby + 0x10, &old_pos);
    moby_record_motion(pvars + 0x30, &movement, &old_angles, moby + 0xF0);
}
/* localdecomp:end func_L05_00355700 */
