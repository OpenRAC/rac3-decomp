#include "common.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L05_00355700 (src/levels/05_daxx/L05_00355700.c) */
#include "vu0.h"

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
extern void func_003C1130(void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *);
extern void joint_layer_hook(void *, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_003C1440(void *, void *, s32);
extern void func_003BF360(void *, void *);
extern f32 func_00389380(f32, f32);
extern void func_00389018(void *, s32, f32);
extern void moby_attachments_place(void *, void *);
extern void func_003BF838(void *, void *, void *, void *);

/* Per-step update of a rotating attached object: on first step sets up its model and attachments,
 * then eases its spin speed toward a target within a limit and rebuilds the axis rotation
 * quaternion. */
void swaying_spinner_update_us(u8 *o) {
    vu0_v4 pos;
    vu0_v4 rot;
    vu0_v4 d;
    u8 *v;
    f32 dv;
    f32 lim;

    *(vu0_q *)&pos = *(vu0_q *)(o + 0x10);
    *(vu0_q *)&rot = *(vu0_q *)(o + 0xF0);
    v = *(u8 **)(o + 0x68);
    if (o[0x20] == 0) {
        *(s32 *)(v + 0x6C) |= 1;
        *(vu0_q *)(v + 0x70) = *(vu0_q *)(o + 0x10);
        func_003C1130(o, v + 0x70, 0, 0, &soldier_bot_torso_rest_turn_step, &D_L05_001DD630, &D_L05_001DD5D0_003546C8, &D_L05_001DD5E0_003546C8,
                      &D_L05_001DD5F0_003546C8, &soldier_bot_aim_pivot_height_anims_11_13, &D_L05_001DD600_003546C8);
        joint_layer_hook(o, 0, v + 0x130);
        moby_set_state(o, 1, -1);
        if (*(s32 *)(v + 0x188) == -1 && *(long *)(v + 0x180) == -1) {
            return;
        }
        o[0x30] = 0xFF;
        moby_build_attachment_transforms(o, v + 0x190, 0x40, *(s32 *)(v + 0x188), *(s32 *)(v + 0x180), *(s32 *)(v + 0x184), 7, 0);
        v[0x158A] = 1;
    }
    func_003C1440(o, v + 0x70, 0);
    func_003BF360(o + 0xC0, o + 0xF0);
    dv = swaying_spinner_spin_speed_us * 0.017453292f * 0.016666668f - *(f32 *)(v + 0x174);
    lim = D_L05_001DD5C0_003546C8 * 0.017453292f * 0.00027777778f;
    if (dv > lim) {
        dv = lim;
    } else if (dv < -lim) {
        dv = -lim;
    }
    *(f32 *)(v + 0x174) += dv;
    *(f32 *)(v + 0x170) = func_00389380(*(f32 *)(v + 0x170), *(f32 *)(v + 0x174));
    func_00389018(v + 0x140, 1, *(f32 *)(v + 0x170));
    if (*(s32 *)(v + 0x188) != -1 || *(long *)(v + 0x180) != -1) {
        moby_attachments_place(o, v + 0x190);
    }
    vec_sub_ab(&d, o + 0x10, &pos);
    func_003BF838(v + 0x30, &d, &rot, o + 0xF0);
}
/* localdecomp:end func_L05_003546C8 */
