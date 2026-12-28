#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/daxx.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L05_003546C8 */
extern s32 D_L05_001DD5D0_003546C8;
extern s32 D_L05_001DD5E0_003546C8;
extern s32 D_L05_001DD5F0_003546C8;
extern s32 D_L05_001DD600_003546C8;
extern s32 soldier_bot_aim_pivot_height_anims_11_13;
extern s32 soldier_bot_torso_rest_turn_step;
extern s32 D_L05_001DD630;
extern f32 D_L05_001DD5C0_003546C8;
extern f32 swaying_spinner_spin_speed_us;
__asm__(".extern D_L05_001DD5D0_003546C8, 4");
__asm__(".extern D_L05_001DD5E0_003546C8, 4");
__asm__(".extern D_L05_001DD5F0_003546C8, 4");
__asm__(".extern D_L05_001DD600_003546C8, 4");
__asm__(".extern D_L05_001DD610, 4");
__asm__(".extern D_L05_001DD620, 4");
__asm__(".extern D_L05_001DD630, 4");
__asm__(".extern D_L05_001DD5C0_003546C8, 4");
__asm__(".extern D_L05_001DD5C4, 4");
extern void front_moby_wobble_init_us(void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *);
extern void joint_layer_hook(void *, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);
extern void moby_sway_update_us(void *, void *, s32);
extern void matrix_to_angles_us(void *, void *);
extern f32 angle_add_us(f32, f32);
extern void quat_from_axis_rotation_us(void *, s32, f32);
extern void moby_attachments_place(void *, void *);
extern void moby_record_motion_us(void *, void *, void *, void *);


/* Per-step update of a rotating attached object: on first step sets up its model and attachments,
 * then eases its spin speed toward a target within a limit and rebuilds the axis rotation
 * quaternion. */
void swaying_spinner_update_us(struct Moby *o) {
    vu0_v4 pos;
    vu0_v4 rot;
    vu0_v4 d;
    struct SwayingSpinnerVars *v;
    f32 dv;
    f32 lim;

    pos = o->position;
    rot = o->rotation;
    v = o->pvar;
    if (o->state == 0) {
        v->unk_6C |= 1;
        v->wobble = o->position;
        front_moby_wobble_init_us(o, &v->wobble, 0, 0, &soldier_bot_torso_rest_turn_step, &D_L05_001DD630, &D_L05_001DD5D0_003546C8, &D_L05_001DD5E0_003546C8,
                      &D_L05_001DD5F0_003546C8, &soldier_bot_aim_pivot_height_anims_11_13, &D_L05_001DD600_003546C8);
        joint_layer_hook(o, 0, &v->layer);
        moby_set_state(o, 1, -1);
        if (v->moby_group == -1 && v->tie_group == -1) {
            return;
        }
        o->update_dist = 0xFF;
        moby_build_attachment_transforms(o, v->links, 0x40, v->moby_group, *(s32 *)&v->tie_group, ((SwayingSpinnerUpdatePvars *)(v))->shrub_group, 7, 0);
        v->unk_158A = 1;
    }
    moby_sway_update_us(o, &v->wobble, 0);
    matrix_to_angles_us(o->matrix, &o->rotation);
    dv = swaying_spinner_spin_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME - v->angle2;
    lim = D_L05_001DD5C0_003546C8 * DEG_TO_RAD(1.0f) * 0.00027777778f;
    if (dv > lim) {
        dv = lim;
    } else if (dv < -lim) {
        dv = -lim;
    }
    v->angle2 += dv;
    v->angle = angle_add_us(v->angle, v->angle2);
    quat_from_axis_rotation_us(&v->layer.transform, 1, v->angle);
    if (v->moby_group != -1 || v->tie_group != -1) {
        moby_attachments_place(o, v->links);
    }
    vec_sub_ab(&d, &o->position, &pos);
    moby_record_motion_us(v->unk_30, &d, &rot, &o->rotation);
}
/* localdecomp:end func_L05_003546C8 */
