#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_00355700 */
extern s32 D_L05_001DD590;
extern s32 D_L05_001DD5A0;
extern s32 D_L05_001DD5B0;
extern s32 D_L05_001DD5C0;
extern s32 D_L05_001DD5D0;
extern s32 D_L05_001DD5E0;
extern s32 D_L05_001DD5F0;
extern f32 D_L05_001DD580;
extern f32 D_L05_001DD584;
__asm__(".extern D_L05_001DD590, 4");
__asm__(".extern D_L05_001DD5A0, 4");
__asm__(".extern D_L05_001DD5B0, 4");
__asm__(".extern D_L05_001DD5C0, 4");
__asm__(".extern D_L05_001DD5D0, 4");
__asm__(".extern D_L05_001DD5E0, 4");
__asm__(".extern D_L05_001DD5F0, 4");
__asm__(".extern D_L05_001DD580, 4");
__asm__(".extern D_L05_001DD584, 4");
extern void func_003C6680(void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *);
extern void func_L01_0043A430(void *, s32, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_0044ED88(void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_003C6990(void *, void *, s32);
extern void func_003C48A8(void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038D750(void *, s32, f32);
extern void func_L01_0044F450(void *, void *);
extern void func_003C4DA8(void *, void *, void *, void *);

/* Update of a swaying moby with a spinning joint. It sets up the sway, the joint layer and any
   attached mobys, then each frame sways, eases the joint's spin towards its target speed, places
   the attachments and records its own movement in the moving-collision record at pvars+0x30. */
void func_L05_00355700(u8 *moby) {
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
        func_003C6680(moby, pvars + 0x70, 0, 0, &D_L05_001DD5E0, &D_L05_001DD5F0, &D_L05_001DD590, &D_L05_001DD5A0,
                      &D_L05_001DD5B0, &D_L05_001DD5D0, &D_L05_001DD5C0);
        func_L01_0043A430(moby, 0, pvars + 0x130);
        func_L01_004450F0(moby, 1, -1);
        if (*(s32 *)(pvars + 0x188) == -1 && *(long *)(pvars + 0x180) == -1) {
            return;
        }
        moby[0x30] = 0xFF;
        func_L01_0044ED88(moby, pvars + 0x190, 0x40, *(s32 *)(pvars + 0x188), *(s32 *)(pvars + 0x180), *(s32 *)(pvars + 0x184), 7, 0);
        pvars[0x158A] = 1;
    }
    func_003C6990(moby, pvars + 0x70, 0);
    func_003C48A8(moby + 0xC0, moby + 0xF0);
    speed_change = D_L05_001DD584 * 0.017453292f * 0.020000001f - *(f32 *)(pvars + 0x174);
    max_change = D_L05_001DD580 * 0.017453292f * 0.00040000002f;
    if (speed_change > max_change) {
        speed_change = max_change;
    } else if (speed_change < -max_change) {
        speed_change = -max_change;
    }
    *(f32 *)(pvars + 0x174) += speed_change;
    *(f32 *)(pvars + 0x170) = func_0038DAB8(*(f32 *)(pvars + 0x170), *(f32 *)(pvars + 0x174));
    func_0038D750(pvars + 0x140, 1, *(f32 *)(pvars + 0x170));
    if (*(s32 *)(pvars + 0x188) != -1 || *(long *)(pvars + 0x180) != -1) {
        func_L01_0044F450(moby, pvars + 0x190);
    }
    vec_sub_ab(&movement, moby + 0x10, &old_pos);
    func_003C4DA8(pvars + 0x30, &movement, &old_angles, moby + 0xF0);
}
/* localdecomp:end func_L05_00355700 */
