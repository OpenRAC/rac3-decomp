#include "common.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L01_003C7000 (src/levels/shared/L01_003C64E0.c). Byte-exact only with
   -mvu0-use-vf0-vf2 and @ps2as added to that file's flags; needs the divs_nops row 'func_L01_003C7000 2 2'. */

/* localdecomp:start func_L01_003C7000 */
extern s32 D_L01_001F3F40[];
typedef struct { u8 p0[0x18]; u8 *p18; } G_EAA00;
extern G_EAA00 D_L01_001EAA00;
extern f32 D_L01_001DEC14;
extern f32 D_L01_001DEC18;
extern f32 D_L01_001DEC1C;
extern f32 D_L01_001DEC20;
extern f32 D_L01_001DEC24;
extern f32 D_L01_001DEC28;
extern f32 D_L01_001DEC2C;
extern f32 D_L01_001DEC30;
extern f32 D_L01_001DEC38;
extern f32 D_L01_001DEC3C;
extern f32 D_L01_001DEC40;
extern f32 D_L01_001DEC44;
extern f32 D_L01_001DEC48;
__asm__(".extern D_L01_001DEC14, 4");
__asm__(".extern D_L01_001DEC18, 4");
__asm__(".extern D_L01_001DEC1C, 4");
__asm__(".extern D_L01_001DEC20, 4");
__asm__(".extern D_L01_001DEC24, 4");
__asm__(".extern D_L01_001DEC28, 4");
__asm__(".extern D_L01_001DEC2C, 4");
__asm__(".extern D_L01_001DEC30, 4");
__asm__(".extern D_L01_001DEC38, 4");
__asm__(".extern D_L01_001DEC3C, 4");
__asm__(".extern D_L01_001DEC40, 4");
__asm__(".extern D_L01_001DEC44, 4");
__asm__(".extern D_L01_001DEC48, 4");
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003C3D30(void *, s32, void *, f32);
extern f32 func_0038D0C8(f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_L01_00448890(void *, f32, void *, s32, f32, f32, f32);
extern void func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern void func_0038D308(void *, void *);
extern void func_0038CC88(void *, void *, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C7C38(void *);

/* Lowers the ship's boarding ramp by one frame (probably a ramp): finds the fold angle at which
   each side of it would reach the ground, eases the ramp towards the smaller of the two, then
   slides out its second section. Returns 1 once the ramp has reached the wanted angle. Vars
   +0xE0 is compared with the current level chunk to choose between two pairs of ramp mobys. */
s32 func_L01_003C7000(u8 *ship, u8 *vars) {
    u8 *ramp;
    u8 *ramp_extension;
    f32 wanted_angle;
    f32 ramp_length;
    s32 restore_collision;
    vu0_v4 hinge_point;
    vu0_v4 tip_point;
    vu0_v4 side_offset;

    if (D_L01_001F3F40[0] == *(s32 *)(vars + 0xE0)) {
        ramp = *(u8 **)(vars + 0xD8);
        ramp_extension = *(u8 **)(vars + 0xDC);
    } else {
        ramp = *(u8 **)(vars + 0x4C);
        ramp_extension = *(u8 **)(vars + 0x50);
    }
    if (*(f32 *)(vars + 0x674) < D_L01_001DEC20 * 0.017453292f) {
        wanted_angle = D_L01_001DEC1C * 0.017453292f;
    } else {
        u8 *p54;
        f32 t;

        /* The moby at vars +0x54 has its collision off while the ground is probed. */
        restore_collision = 0;
        p54 = *(u8 **)(vars + 0x54);
        if (p54 != 0) {
            if (*(s32 *)(p54 + 0x98) != 0) {
                *(s32 *)(p54 + 0x98) = 0;
                restore_collision = 1;
            }
        }
        ramp_length = *(f32 *)(vars + 0x6A8) + D_L01_001DEC14;
        func_0038CF68(&side_offset, ramp + 0xC0, D_L01_001DEC18);
        func_0038CF68(&tip_point, ramp + 0xE0, ramp_length);
        vec_add_ba(&tip_point, &tip_point, ramp + 0x10);
        vec_add_ba(&tip_point, &tip_point, &side_offset);
        vec_add_ab(&hinge_point, ramp + 0x10, &side_offset);
        t = hinge_point.z - func_003C3D30(&tip_point, 0, ramp_extension, 10.0f);
        if (D_L01_001EAA00.p18 == ramp || ramp_length < t) {
            wanted_angle = D_L01_001DEC1C * 0.017453292f;
        } else {
            wanted_angle = func_0038DB48(func_0038D0C8(t / ramp_length) + 1.5707964f);
            if (D_L01_001F3F40[0] != *(s32 *)(vars + 0xE0)) {
                wanted_angle = func_0038DB00(wanted_angle, *(f32 *)(ship + 0xF4));
                if (wanted_angle < 0.0f) {
                    wanted_angle += 6.2831855f;
                }
            }
            if (D_L01_001DEC1C * 0.017453292f < wanted_angle) {
                wanted_angle = D_L01_001DEC1C * 0.017453292f;
            }
        }
        func_0038CF68(&tip_point, ramp + 0xE0, ramp_length);
        vec_add_ba(&tip_point, &tip_point, ramp + 0x10);
        vec_sub_ba(&tip_point, &tip_point, &side_offset);
        vec_sub_ab(&hinge_point, ramp + 0x10, &side_offset);
        t = hinge_point.z - func_003C3D30(&tip_point, 0, ramp_extension, 10.0f);
        {
            f32 g;

            if (D_L01_001EAA00.p18 == ramp || ramp_length < t) {
                g = D_L01_001DEC1C * 0.017453292f;
            } else {
                g = func_0038DB48(func_0038D0C8(t / ramp_length) + 1.5707964f);
                if (D_L01_001F3F40[0] != *(s32 *)(vars + 0xE0)) {
                    g = func_0038DB00(g, *(f32 *)(ship + 0xF4));
                    if (g < 0.0f) {
                        g += 6.2831855f;
                    }
                }
                if (D_L01_001DEC1C * 0.017453292f < g) {
                    g = D_L01_001DEC1C * 0.017453292f;
                }
            }
            if (g < wanted_angle) {
                wanted_angle = g;
            }
        }
        if (restore_collision != 0) {
            *(s32 *)(*(u8 **)(vars + 0x54) + 0x98) = *(s32 *)(*(u8 **)(*(u8 **)(vars + 0x54) + 0x24) + 0x10);
        }
    }
    if (wanted_angle < *(f32 *)(vars + 0x674)) {
        *(f32 *)(vars + 0x674) = wanted_angle;
        *(s32 *)(vars + 0x98) = 0;
    } else {
        f32 acc = D_L01_001DEC30 * 0.017453292f * 0.0200000014f;

        if (*(f32 *)(vars + 0x98) < acc) {
            *(f32 *)(vars + 0x98) = acc;
        }
        func_L01_00448890(vars + 0x674, wanted_angle, vars + 0x98, 0, D_L01_001DEC28 * 0.017453292f * 0.000400000019f,
                          D_L01_001DEC2C * 0.017453292f * 0.000400000019f, D_L01_001DEC24 * 0.017453292f * 0.0200000014f);
    }
    *(f32 *)(vars + 0x694) = *(f32 *)(vars + 0x674);
    if (*(s32 *)(vars + 0xB0) != 3) {
        if (D_L01_001DEC38 * 0.017453292f < *(f32 *)(vars + 0x674)) {
            func_003C41A0((f32 *)(vars + 0x6A8), vars + 0x9C, D_L01_001DEC3C,
                          D_L01_001DEC44 * 0.017453292f * 0.000400000019f,
                          D_L01_001DEC48 * 0.017453292f * 0.000400000019f,
                          D_L01_001DEC40 * 0.017453292f * 0.0200000014f);
        }
    }
    if (D_L01_001F3F40[0] == *(s32 *)(vars + 0xE0)) {
        *(f32 *)(ramp + 0xF0) = func_0038DB48(*(f32 *)(vars + 0x674));
        func_0038D308(ramp + 0xC0, ramp + 0xF0);
        *(vu0_q *)(ramp_extension + 0xF0) = *(vu0_q *)(ramp + 0xF0);
        func_0038CC88(ramp_extension + 0xC0, ramp + 0xC0, 0x30);
        func_0038CE20(ramp_extension + 0x10, ramp + 0xE0, *(f32 *)(vars + 0x6A8));
        vec_add_ab(ramp_extension + 0x10, ramp_extension + 0x10, ramp + 0x10);
        if (D_L01_001F3F40[0] == *(s32 *)(vars + 0xE0)) {
            func_003C7C38(ramp);
            func_003C7C38(ramp_extension);
        }
    }
    return *(f32 *)(vars + 0x674) == wanted_angle;
}
/* localdecomp:end func_L01_003C7000 */
