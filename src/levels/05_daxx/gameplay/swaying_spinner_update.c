#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "pvars/daxx.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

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
void swaying_spinner_update(struct Moby *moby) {
    vu0_v4 old_pos;
    vu0_v4 old_angles;
    vu0_v4 movement;
    struct SwayingSpinnerVars *pvars;
    f32 speed_change;
    f32 max_change;

    old_pos = moby->position;
    old_angles = moby->rotation;
    pvars = moby->pvar;
    if (moby->state == 0) {
        pvars->unk_6C |= 1;
        pvars->wobble = moby->position;
        front_moby_wobble_init(moby, &pvars->wobble, 0, 0, &swaying_spinner_wobble_amplitude, &swaying_spinner_wobble_rate, &swaying_spinner_sway_stiffness, &swaying_spinner_sway_damping,
                      &swaying_spinner_sway_push_gain, &swaying_spinner_sway_limits, &swaying_spinner_sway_kick_scale);
        joint_layer_hook(moby, 0, &pvars->layer);
        moby_set_state(moby, 1, -1);
        if (pvars->moby_group == -1 && pvars->tie_group == -1) {
            return;
        }
        moby->update_dist = 0xFF;
        moby_build_attachment_transforms(moby, pvars->links, 0x40, pvars->moby_group, *(s32 *)&pvars->tie_group, ((SwayingSpinnerUpdatePvars *)(pvars))->shrub_group, 7, 0);
        pvars->unk_158A = 1;
    }
    moby_sway_update(moby, &pvars->wobble, 0);
    matrix_to_angles(moby->matrix, &moby->rotation);
    speed_change = swaying_spinner_spin_speed * 0.017453292f * 0.020000001f - pvars->angle2;
    max_change = swaying_spinner_spin_accel * 0.017453292f * 0.00040000002f;
    if (speed_change > max_change) {
        speed_change = max_change;
    } else if (speed_change < -max_change) {
        speed_change = -max_change;
    }
    pvars->angle2 += speed_change;
    pvars->angle = angle_add(pvars->angle, pvars->angle2);
    quat_from_axis_rotation(&pvars->layer.transform, 1, pvars->angle);
    if (pvars->moby_group != -1 || pvars->tie_group != -1) {
        moby_attachments_place(moby, pvars->links);
    }
    vec_sub_ab(&movement, &moby->position, &old_pos);
    moby_record_motion(pvars->unk_30, &movement, &old_angles, &moby->rotation);
}
/* localdecomp:end func_L05_00355700 */
