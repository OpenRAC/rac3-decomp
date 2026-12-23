#include "common.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L06_00350E28. */
/* localdecomp:start func_L06_00350130 */
extern s32 megabot_cannon_joint_first_us;
__asm__(".extern D_L06_001DD318, 4");
extern f32 func_003887A0(void *);
extern void func_003886E8(void *, void *, f32);
extern f32 func_00388A28(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

void megabot_cannon_aim_us(u8 *a0, u8 *a1, void *a2, s32 a3) {
    extern void matrix_invert_rotation(void *, void *);
    extern void megabot_cannon_muzzle(u8 *, u8 *, s32, void *, void *, void *);
    extern void megabot_cannon_clamp_angles(s32, s32, s32, f32 *);
    extern f32 func_00389380(f32, f32);
    extern void func_00388BD0(void *, void *);
    extern void func_00388EB8(void *, void *, void *);
    extern void func_003BF360(void *, void *);
    vu0_v4 rot;
    vu0_v4 pos;
    vu0_v4 d;
    vu0_v4 m30[3];
    vu0_v4 m60[3];
    vu0_v4 m90[3];
    vu0_v4 xC0[4];
    vu0_v4 off;
    u8 *p;

    matrix_invert_rotation(m90, *(u8 **)(a1 + 0x260) + 0xC0);
    qzero(&rot);
    megabot_cannon_muzzle(a0, a1, a3, xC0, &pos, &d);
    vec_sub_ab(&d, a2, &pos);
    if (a3 == 0) {
        func_003886E8(&off, *(u8 **)(a1 + 0x260) + 0xD0, -0.75f);
        vec_add_ab(&d, &off, &d);
    } else {
        func_003886E8(&off, *(u8 **)(a1 + 0x260) + 0xD0, 0.75f);
        vec_add_ab(&d, &off, &d);
    }
    rot.y = -func_00388A28(func_003887A0(&d), d.z);
    rot.y = func_00389380(rot.y, -0.22f);
    rot.z = func_00388A28(d.x, d.y);
    func_00388BD0(m30, &rot);
    func_00388EB8(m60, m90, m30);
    p = a1 + (a3 * 0x80 + 0x3A0);
    func_003BF360(m60, p + 0x60);
    megabot_cannon_clamp_angles((s32)a0, (s32)a1, a3, (f32 *)(p + 0x60));
    joint_layer_drive(*(void **)(a1 + 0x260), p, (&megabot_cannon_joint_first_us)[a3], 0.03f, 0.3f);
}
/* localdecomp:end func_L06_00350130 */
