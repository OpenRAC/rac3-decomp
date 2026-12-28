#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L04_0033B0B8 */
extern void progress_mover_init(struct Moby *m, struct ProgressMoverVars *s);
extern s32 class_vtable_get(s32, s32, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_from_angles(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 angle_wrap_front(f32);
extern f32 angle_add(f32, f32);
extern void moby_attachments_place(void *, void *);
extern u8 progress_flags[][16];
extern s32 level_current;
extern u8 *moby_array;

/* Update of a moby moved by another moby: state 0 sets it up, state 1 reads a 0 to 1 progress
   from the controlling moby's class table (1 once the progress flag is set) and places the moby
   that far along its stored offset and rotation from the start pose. */
void progress_mover_update(struct Moby *moby) {
    vu0_v4 axes[4];
    vu0_v4 step;
    struct ProgressMoverVars *pvars;
    struct Moby *controller;
    f32 (**controller_table)(u8 *);
    f32 new_progress;
    f32 progress;

    new_progress = 0.0f;
    pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        progress_mover_init(moby, pvars);
        break;
    case 1:
        controller = (struct Moby *)(moby_array + (pvars->moby_index << 8));
        if (controller != 0) {
            controller_table = (f32 (**)(u8 *))class_vtable_get(controller->oclass, 6, 4);
            if (moby->mission != 0xFF && (progress_flags[level_current][moby->mission] & 0x80)) {
                progress = 1.0f;
            } else {
                progress = controller_table[0](controller);
            }
            moby->position = pvars->position;
            if (0.0f < progress) {
                matrix_from_angles(axes, &pvars->start_angles);
                vec_scale(&step, &axes[0], progress * pvars->scale);
                vec_add_ab(&moby->position, &step, &moby->position);
                vec_scale(&step, &axes[1], progress * pvars->scale2);
                vec_add_ab(&moby->position, &step, &moby->position);
                vec_scale(&step, &axes[2], progress * pvars->scale3);
                vec_add_ab(&moby->position, &step, &moby->position);
                moby->rotation.x = angle_add(pvars->start_angles.x, angle_wrap_front(progress * pvars->unk_1C * DEG_TO_RAD(1.0f)));
                moby->rotation.y = angle_add(pvars->start_angles.y, angle_wrap_front(progress * pvars->unk_20 * DEG_TO_RAD(1.0f)));
                moby->rotation.z = angle_add(pvars->start_angles.z, angle_wrap_front(progress * pvars->unk_24 * DEG_TO_RAD(1.0f)));
            } else {
                moby->rotation = pvars->start_angles;
            }
            mat3_from_euler_vu0(moby->matrix, &moby->rotation);
            new_progress = progress;
        }
        if (1.00000011e-06f < (new_progress - pvars->new_progress) * (new_progress - pvars->new_progress)) {
            moby_attachments_place(moby, pvars->links);
        }
        pvars->new_progress = new_progress;
        break;
    }
}
/* localdecomp:end func_L04_0033B0B8 */

/* localdecomp:start func_L04_0033B308 */
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Sets up a progress-driven mover: stores its start position and angles, creates its attachments
   and, when its progress flag is already set, applies the full offset and rotation. Then puts
   the moby in state 1. */
void progress_mover_init(struct Moby *moby, struct ProgressMoverVars *pvars) {
    vu0_v4 axes[4];
    vu0_v4 step;
    u8 *start_angles;
    u8 *angles;

    start_angles = &pvars->start_angles;
    angles = &moby->rotation;
    *(s32 *)&pvars->new_progress = 0;
    pvars->position = moby->position;
    pvars->start_angles = moby->rotation;
    mat3_from_euler_vu0(moby->matrix, angles);
    moby_build_attachment_transforms(moby, pvars->links, 8, pvars->moby_group, pvars->tie_group, -1, 7, 0);
    if (moby->mission != 0xFF && (progress_flags[level_current][moby->mission] & 0x80)) {
        matrix_from_angles(axes, start_angles);
        vec_scale(&step, &axes[0], pvars->scale);
        vec_add_ab(&moby->position, &step, &moby->position);
        vec_scale(&step, &axes[1], pvars->scale2);
        vec_add_ab(&moby->position, &step, &moby->position);
        vec_scale(&step, &axes[2], pvars->scale3);
        vec_add_ab(&moby->position, &step, &moby->position);
        moby->rotation.x = angle_add(pvars->start_angles.x, angle_wrap_front(pvars->unk_1C * DEG_TO_RAD(1.0f)));
        moby->rotation.y = angle_add(pvars->start_angles.y, angle_wrap_front(pvars->unk_20 * DEG_TO_RAD(1.0f)));
        moby->rotation.z = angle_add(pvars->start_angles.z, angle_wrap_front(pvars->unk_24 * DEG_TO_RAD(1.0f)));
        mat3_from_euler_vu0(moby->matrix, angles);
        moby_attachments_place(moby, pvars->links);
        pvars->new_progress = 1.0f;
    }
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L04_0033B308 */
