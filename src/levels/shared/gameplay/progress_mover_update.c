#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "vu0.h"

/* localdecomp:start func_L04_0033B0B8 */
extern void progress_mover_init(u8 *m, u8 *s);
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
void progress_mover_update(u8 *moby) {
    vu0_v4 axes[4];
    vu0_v4 step;
    u8 *pvars;
    u8 *controller;
    f32 (**controller_table)(u8 *);
    f32 new_progress;
    f32 progress;

    new_progress = 0.0f;
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        progress_mover_init(moby, pvars);
        break;
    case 1:
        controller = moby_array + (*(s32 *)pvars << 8);
        if (controller != 0) {
            controller_table = (f32 (**)(u8 *))class_vtable_get(*(s16 *)(controller + 0xAA), 6, 4);
            if (moby[0xB0] != 0xFF && (progress_flags[level_current][moby[0xB0]] & 0x80)) {
                progress = 1.0f;
            } else {
                progress = controller_table[0](controller);
            }
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)(pvars + 0x30);
            if (0.0f < progress) {
                matrix_from_angles(axes, pvars + 0x40);
                vec_scale(&step, &axes[0], progress * *(f32 *)(pvars + 0x10));
                vec_add_ab(moby + 0x10, &step, moby + 0x10);
                vec_scale(&step, &axes[1], progress * *(f32 *)(pvars + 0x14));
                vec_add_ab(moby + 0x10, &step, moby + 0x10);
                vec_scale(&step, &axes[2], progress * *(f32 *)(pvars + 0x18));
                vec_add_ab(moby + 0x10, &step, moby + 0x10);
                *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(pvars + 0x40), angle_wrap_front(progress * *(f32 *)(pvars + 0x1C) * 0.017453292f));
                *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(pvars + 0x44), angle_wrap_front(progress * *(f32 *)(pvars + 0x20) * 0.017453292f));
                *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(pvars + 0x48), angle_wrap_front(progress * *(f32 *)(pvars + 0x24) * 0.017453292f));
            } else {
                *(vu0_q *)(moby + 0xF0) = *(vu0_q *)(pvars + 0x40);
            }
            mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
            new_progress = progress;
        }
        if (1.00000011e-06f < (new_progress - *(f32 *)(pvars + 0xC)) * (new_progress - *(f32 *)(pvars + 0xC))) {
            moby_attachments_place(moby, pvars + 0x50);
        }
        *(f32 *)(pvars + 0xC) = new_progress;
        break;
    }
}
/* localdecomp:end func_L04_0033B0B8 */

/* localdecomp:start func_L04_0033B308 */
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);
extern void matrix_from_angles(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 angle_wrap_front(f32);
extern f32 angle_add(f32, f32);
extern void moby_attachments_place(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern u8 progress_flags[][16];
extern s32 level_current;

/* Sets up a progress-driven mover: stores its start position and angles, creates its attachments
   and, when its progress flag is already set, applies the full offset and rotation. Then puts
   the moby in state 1. */
void progress_mover_init(u8 *moby, u8 *pvars) {
    vu0_v4 axes[4];
    vu0_v4 step;
    u8 *start_angles;
    u8 *angles;

    start_angles = pvars + 0x40;
    angles = moby + 0xF0;
    *(s32 *)(pvars + 0xC) = 0;
    *(vu0_q *)(pvars + 0x30) = *(vu0_q *)(moby + 0x10);
    *(vu0_q *)(pvars + 0x40) = *(vu0_q *)(moby + 0xF0);
    mat3_from_euler_vu0(moby + 0xC0, angles);
    moby_build_attachment_transforms(moby, pvars + 0x50, 8, *(s32 *)(pvars + 4), *(s32 *)(pvars + 8), -1, 7, 0);
    if (moby[0xB0] != 0xFF && (progress_flags[level_current][moby[0xB0]] & 0x80)) {
        matrix_from_angles(axes, start_angles);
        vec_scale(&step, &axes[0], *(f32 *)(pvars + 0x10));
        vec_add_ab(moby + 0x10, &step, moby + 0x10);
        vec_scale(&step, &axes[1], *(f32 *)(pvars + 0x14));
        vec_add_ab(moby + 0x10, &step, moby + 0x10);
        vec_scale(&step, &axes[2], *(f32 *)(pvars + 0x18));
        vec_add_ab(moby + 0x10, &step, moby + 0x10);
        *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(pvars + 0x40), angle_wrap_front(*(f32 *)(pvars + 0x1C) * 0.017453292f));
        *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(pvars + 0x44), angle_wrap_front(*(f32 *)(pvars + 0x20) * 0.017453292f));
        *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(pvars + 0x48), angle_wrap_front(*(f32 *)(pvars + 0x24) * 0.017453292f));
        mat3_from_euler_vu0(moby + 0xC0, angles);
        moby_attachments_place(moby, pvars + 0x50);
        *(f32 *)(pvars + 0xC) = 1.0f;
    }
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L04_0033B308 */
