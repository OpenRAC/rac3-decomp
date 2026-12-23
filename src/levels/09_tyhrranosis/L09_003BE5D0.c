#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L09_003BE330.c, which this file was cut from */
extern s32 func_0038CB00(void *);
extern f32 func_003C3BE8(f32, f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C3FC0(void *, void *);

/* declared by functions of L09_003BE450.c, which this file was cut from */
extern s32 func_0038CB00(void *);

/* localdecomp:start func_L09_003BE5D0 */
__asm__(".extern D_L09_001E009C, 16");
extern u8 *D_L09_001E009C;
extern f32 D_001A4CB0[];
extern u8 *D_001A71A0[];
extern s32 func_L01_0044E1B8(void *, f32);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern void func_00382760(void *, f32, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L09_003E7BC0(void *, void *, void *, void *, s32, s32, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_0038CB00(void *);

/* Drives the weapon's shooting animation and fires a homing shot from a barrel when it reaches
   frame 2. With no_target set the shot gets no target; no_turn and strong_homing are passed to
   the shot, and strong_homing also skips the wait between shots. */
void func_L09_003BE5D0(u8 *boss, s32 no_turn, s32 homing, s32 strong_homing, s32 no_target) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    u8 *weapon = D_L09_001E009C + *(s32 *)(pvars + 0xCD0) * 0x100;
    f32 muzzle[4] __attribute__((aligned(16)));
    f32 barrel_tip[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));

    if ((u32)(weapon[0x43] - 3) < 2) {
        if (func_L01_0044E1B8(weapon, 2.0f) != 0) {
            func_003C2F58(weapon, weapon[0x43] == 3 ? 7 : 11, muzzle);
            func_003C2F58(weapon, weapon[0x43] == 3 ? 8 : 12, barrel_tip);
            if (no_target != 0 && boss[0x20] == 7) {
                velocity[0] = func_0038D098(2.9670596f) * 0.56000006f;
                velocity[1] = func_0038D0B0(2.9670596f) * 0.56000006f;
                velocity[2] = 0.0f;
            } else if (no_target != 0 && boss[0x20] == 20) {
                f32 *o = velocity;
                f32 ang;
                f32 *t;
                ang = func_0038D160(barrel_tip[0] - muzzle[0], barrel_tip[1] - muzzle[1]);
                t = D_001A4CB0;
                func_00382760(o, 0.56000006f, ang, func_0038D160(func_0038CF38(barrel_tip, t), t[2] - barrel_tip[2]));
            } else if (no_turn != 0 || no_target != 0) {
                vec_sub_ab(velocity, barrel_tip, muzzle);
                func_0038CF68(velocity, velocity, 0.56000006f);
            } else {
                f32 *o = velocity;
                f32 ang;
                f32 *t;
                ang = func_0038D160(barrel_tip[0] - muzzle[0], barrel_tip[1] - muzzle[1]);
                t = D_001A4CB0;
                func_00382760(o, 0.56000006f, ang, func_0038D160(func_0038CF38(barrel_tip, t), t[2] - barrel_tip[2]));
            }
            func_003A52A0(1, 0, weapon);
            func_L09_003E7BC0(boss, barrel_tip, velocity, no_target != 0 ? 0 : D_001A71A0[0], pvars[0x45], no_turn, homing, strong_homing);
        } else if (weapon[0x60] & 2) {
            func_003C3A10(weapon, 0, 0, 4);
        }
    } else if (func_0038CB00(pvars + 0xD36) != 0 || strong_homing != 0) {
        *(s16 *)(pvars + 0xD36) = 37;
        pvars[0xD2D]++;
        func_003C3A10(weapon, (pvars[0xD2D] & 1) ? 3 : 4, 0, 8);
    }
}
/* localdecomp:end func_L09_003BE5D0 */
