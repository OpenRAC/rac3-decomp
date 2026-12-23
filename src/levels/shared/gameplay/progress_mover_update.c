#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_0033B0B8 */
extern void func_L04_0033B308(u8 *m, u8 *s);
extern s32 func_L01_0043B568(s32, s32, s32);
extern void func_0038D308(void *, void *);
extern void func_0038D328(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_0044F450(void *, void *);
extern u8 D_001BBC40[][16];
extern s32 D_001D545C;
extern u8 *D_L04_001DFD9C;

/* Update of a moby moved by another moby: state 0 sets it up, state 1 reads a 0 to 1 progress
   from the controlling moby's class table (1 once the progress flag is set) and places the moby
   that far along its stored offset and rotation from the start pose. */
void func_L04_0033B0B8(u8 *moby) {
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
        func_L04_0033B308(moby, pvars);
        break;
    case 1:
        controller = D_L04_001DFD9C + (*(s32 *)pvars << 8);
        if (controller != 0) {
            controller_table = (f32 (**)(u8 *))func_L01_0043B568(*(s16 *)(controller + 0xAA), 6, 4);
            if (moby[0xB0] != 0xFF && (D_001BBC40[D_001D545C][moby[0xB0]] & 0x80)) {
                progress = 1.0f;
            } else {
                progress = controller_table[0](controller);
            }
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)(pvars + 0x30);
            if (0.0f < progress) {
                func_0038D328(axes, pvars + 0x40);
                func_0038CE20(&step, &axes[0], progress * *(f32 *)(pvars + 0x10));
                vec_add_ab(moby + 0x10, &step, moby + 0x10);
                func_0038CE20(&step, &axes[1], progress * *(f32 *)(pvars + 0x14));
                vec_add_ab(moby + 0x10, &step, moby + 0x10);
                func_0038CE20(&step, &axes[2], progress * *(f32 *)(pvars + 0x18));
                vec_add_ab(moby + 0x10, &step, moby + 0x10);
                *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(pvars + 0x40), func_0038DB48(progress * *(f32 *)(pvars + 0x1C) * 0.017453292f));
                *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(pvars + 0x44), func_0038DB48(progress * *(f32 *)(pvars + 0x20) * 0.017453292f));
                *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(pvars + 0x48), func_0038DB48(progress * *(f32 *)(pvars + 0x24) * 0.017453292f));
            } else {
                *(vu0_q *)(moby + 0xF0) = *(vu0_q *)(pvars + 0x40);
            }
            func_0038D308(moby + 0xC0, moby + 0xF0);
            new_progress = progress;
        }
        if (1.00000011e-06f < (new_progress - *(f32 *)(pvars + 0xC)) * (new_progress - *(f32 *)(pvars + 0xC))) {
            func_L01_0044F450(moby, pvars + 0x50);
        }
        *(f32 *)(pvars + 0xC) = new_progress;
        break;
    }
}
/* localdecomp:end func_L04_0033B0B8 */

/* localdecomp:start func_L04_0033B308 */
extern void func_0038D308(void *, void *);
extern void func_L01_0044ED88(void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_0038D328(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_0044F450(void *, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern u8 D_001BBC40[][16];
extern s32 D_001D545C;

/* Sets up a progress-driven mover: stores its start position and angles, creates its attachments
   and, when its progress flag is already set, applies the full offset and rotation. Then puts
   the moby in state 1. */
void func_L04_0033B308(u8 *moby, u8 *pvars) {
    vu0_v4 axes[4];
    vu0_v4 step;
    u8 *start_angles;
    u8 *angles;

    start_angles = pvars + 0x40;
    angles = moby + 0xF0;
    *(s32 *)(pvars + 0xC) = 0;
    *(vu0_q *)(pvars + 0x30) = *(vu0_q *)(moby + 0x10);
    *(vu0_q *)(pvars + 0x40) = *(vu0_q *)(moby + 0xF0);
    func_0038D308(moby + 0xC0, angles);
    func_L01_0044ED88(moby, pvars + 0x50, 8, *(s32 *)(pvars + 4), *(s32 *)(pvars + 8), -1, 7, 0);
    if (moby[0xB0] != 0xFF && (D_001BBC40[D_001D545C][moby[0xB0]] & 0x80)) {
        func_0038D328(axes, start_angles);
        func_0038CE20(&step, &axes[0], *(f32 *)(pvars + 0x10));
        vec_add_ab(moby + 0x10, &step, moby + 0x10);
        func_0038CE20(&step, &axes[1], *(f32 *)(pvars + 0x14));
        vec_add_ab(moby + 0x10, &step, moby + 0x10);
        func_0038CE20(&step, &axes[2], *(f32 *)(pvars + 0x18));
        vec_add_ab(moby + 0x10, &step, moby + 0x10);
        *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(pvars + 0x40), func_0038DB48(*(f32 *)(pvars + 0x1C) * 0.017453292f));
        *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(pvars + 0x44), func_0038DB48(*(f32 *)(pvars + 0x20) * 0.017453292f));
        *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(pvars + 0x48), func_0038DB48(*(f32 *)(pvars + 0x24) * 0.017453292f));
        func_0038D308(moby + 0xC0, angles);
        func_L01_0044F450(moby, pvars + 0x50);
        *(f32 *)(pvars + 0xC) = 1.0f;
    }
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L04_0033B308 */
