#include "common.h"
#include "vu0.h"

typedef struct List_003AE1B0 {
    u8 pad0[0x44];
    s16 count;
    u8 pad46[0x1A0 - 0x46];
    u32 *entries[1];
} List_003AE1B0;

/* localdecomp:start func_L11_003AE1B0 */
extern s32 D_L11_001D6694;
extern u8 D_001D5471;
extern List_003AE1B0 D_L11_001E5AC0;
extern u8 D_L11_001E02A0;
extern u8 D_L11_001E02A1;
extern f32 D_L11_001E02C0;
extern f32 D_L11_001E02C4;
extern f32 D_L11_001E02C8;
extern void func_L01_0043A430(u32 *, s32, u8 *);

/* In a cutscene with D_001D5471 set (probably the big-head cheat), scales joint 0 of the scene's
   mobys of the same class as this one to 2.75. */
void func_L11_003AE1B0(u8 *moby) {
    u32 *actor;
    s32 i;

    if (D_L11_001D6694 == 2) {
        if (D_001D5471 != 0) {
            for (i = 0; i < D_L11_001E5AC0.count; i++) {
                actor = D_L11_001E5AC0.entries[i];
                if (*(s16 *)((u8 *)actor + 0xAA) == *(s16 *)(moby + 0xAA)) {
                    if (D_L11_001E02A1 == 0) {
                        func_L01_0043A430(actor, 0, &D_L11_001E02A0);
                        D_L11_001E02C0 = 2.75f;
                        D_L11_001E02C4 = 2.75f;
                        D_L11_001E02C8 = 2.75f;
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L11_003AE1B0 */

/* localdecomp:start func_L11_003AE290 */
typedef int q_3AE290 __attribute__((mode(TI)));
extern s32 D_L11_001D6694;
extern u8 D_001D5470;

extern u8 D_001D5545;
typedef struct {
    u8 pad0[0x80];
    u8 f80[0x60];
    vu0_v4 fE0;
    u8 pad0F0[0x20];
    u8 f110[0x250];
    s32 f360;
} P_3AE290;
extern P_3AE290 D_001A4BE0;
extern vu0_v4 D_L11_001E84E0;
extern u8 *D_L11_001DEE1C;
extern u8 D_L11_001E1780[];
extern s32 func_L01_004BA800(void);
extern void func_L11_003AE1B0(u8 *);
extern void func_003C5180(void *, void *, s32);
extern void func_L01_004515D8(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C2880(void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_00456230(void *, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_0038CAD0(void *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038CED8(void *);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);
extern void func_L01_004472C0(void *);

/* Update of a standing character that watches Ratchet: it snaps to the ground, then turns two
   joints towards him while he is close and in front, or towards a random nearby point otherwise,
   and plays its second sequence every so often. When Ratchet is within 100 units and the hero
   word at +0x360 is set, it triggers the moby named at pvar +0x120. Hidden during cutscenes. */
void func_L11_003AE290(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 target;
    vu0_v4 eye;
    vu0_v4 to_target;
    vu0_v4 u0;
    vu0_v4 probe_top;
    vu0_v4 probe_bottom;
    vu0_v4 gravity_dir;
    vu0_v4 aligned_dir;
    vu0_v4 u1[2];
    s32 track_target;
    f32 gain, damping, glance_distance, glance_pitch;

    if (D_L11_001D6694 == 2) {
        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) |= 1;
        return;
    }
    if (func_L01_004BA800() == 0) {
        moby[0x31] = 1;
        *(u16 *)(moby + 0x34) &= 0xFFFE;
    }
    func_L11_003AE1B0(moby);
    switch (moby[0x20]) {
    case 0: {
        q_3AE290 qa, qb, qp;
        func_003C5180(moby + 0x10, &target, 0);
        func_L01_004515D8(moby + 0xC0, &target, &eye);
        func_0038CF68(&probe_top, moby + 0xE0, 0.5f);
        func_0038CF68(&probe_bottom, moby + 0xE0, -4.0f);
        __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(*(vu0_v4 *)(moby + 0x10)));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(probe_top));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qp));
        __asm__("sqc2 %1, %0" : "=m"(probe_top) : "j"(qa));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(probe_bottom));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qb) : "j"(qb), "j"(qp));
        __asm__("sqc2 %1, %0" : "=m"(probe_bottom) : "j"(qb));
        if (func_003D3CB0(&probe_top, &probe_bottom, 2, (s32)moby, 0) != 0) {
            *(vu0_v4 *)(moby + 0x10) = D_L11_001E84E0;
            func_003C5180(moby + 0x10, &gravity_dir, 0);
            func_L01_004515D8(moby + 0xC0, &gravity_dir, &aligned_dir);
        }
        func_L01_004450F0(moby, 1, -1);
        if (D_001D5545 != 0) {
            func_003C2880(moby);
            return;
        }
        break;
    }
    case 1:
        if (func_L01_0040E548(moby + 0x10, D_001A4BE0.f80) < 100.0f) {
            if (D_001A4BE0.f360 != 0) {
                func_L01_00456230(D_L11_001DEE1C + (*(s32 *)(vars + 0x120) << 8), 1);
                func_L01_004450F0(moby, 2, -1);
            }
        }
        break;
    }
    if (moby[0x20] != 0) {
        if (moby[0x43] == 0 && func_0038CAD0(vars + 0x11C) != 0) {
            *(s32 *)(vars + 0x11C) = (s32)((func_003824E0(1200.0f, 2400.0f) * 5.0f + 2.0f) / 6.0f);
            if (moby[0x43] != 2) {
                func_003C3A10(moby, 2, 0, 8);
            }
        } else if (moby[0x60] & 2) {
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
        }
    }
    gain = 0.02f;
    damping = 0.3f;
    track_target = 0;
    if (moby[0x43] == 0) {
        f32 angle;
        track_target = 1;
        if (func_0038CF38(moby + 0x10, D_001A4BE0.f80) < 8.0f) {
            angle = func_0038D160(D_001A4BE0.fE0.x - *(f32 *)(moby + 0x10), D_001A4BE0.fE0.y - *(f32 *)(moby + 0x14));
            angle = func_0038DBA0(*(f32 *)(moby + 0xF8), angle);
            if (angle < 1.5707964f) {
                if (0.01f < func_0038CEA8(D_001A4BE0.f110)) {
                    *(s32 *)(vars + 0x114) = 100;
                } else {
                    func_0038CAD0(vars + 0x114);
                }
            } else {
                goto z;
            }
        } else {
z:
            if (*(s32 *)(vars + 0x114) != 0) {
                *(s32 *)(vars + 0x114) = 0;
                *(q_3AE290 *)(vars + 0x100) = *(q_3AE290 *)&D_001A4BE0.fE0;
            }
        }
        if (func_0038CAD0(vars + 0x118) != 0) {
            glance_distance = 6.0f;
            *(s32 *)(vars + 0x118) = (s32)((func_003824E0(180.0f, 300.0f) * 5.0f + 2.0f) / glance_distance);
            angle = func_0038DAB8(*(f32 *)(moby + 0xF8), func_003824E0(-90.0f, 90.0f) * 0.017453292f);
            glance_pitch = func_003824E0(0.0f, 30.0f) * 0.017453292f;
            func_00382760(vars + 0x100, glance_distance, angle, glance_pitch);
            {
                q_3AE290 qa, qb, qr;
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(vars + 0x100)));
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(moby + 0x10)));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
                __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(vars + 0x100)) : "j"(qr));
            }
        }
        if (*(s32 *)(vars + 0x114) != 0) {
            gain = 0.04f;
            damping = 0.3f;
            *(q_3AE290 *)&target = *(q_3AE290 *)&D_001A4BE0.fE0;
        } else {
            target = *(vu0_v4 *)(vars + 0x100);
        }
    }
    if (track_target != 0) {
        f32 angle, tilt;
        eye = *(vu0_v4 *)(moby + 0x10);
        eye.z += 2.0f;
        vec_sub_ab(&to_target, &target, &eye);
        angle = func_0038DB00(func_0038D160(to_target.x, to_target.y), *(f32 *)(moby + 0xF8));
        tilt = -func_0038D160(func_0038CED8(&to_target), to_target.z);
        if (1.5707964f < angle) {
            angle = 1.5707964f;
        } else if (angle < -1.5707964f) {
            angle = -1.5707964f;
        }
        if (0.5235988f < tilt) {
            tilt = 0.5235988f;
        } else if (tilt < -0.5235988f) {
            tilt = -0.5235988f;
        }
        *(f32 *)(vars + 0x64) = tilt;
        *(f32 *)(vars + 0x68) = angle * 0.6f;
        *(f32 *)(vars + 0xE8) = angle * 0.4f;
    }
    if ((&D_001D5470)[1] != 0) {
        *(f32 *)(vars + 0x70) = 2.75f;
    }
    func_L01_0044E850(moby, vars, 0, gain * 1.44f, damping * 1.44f);
    func_L01_0044E850(moby, vars + 0x80, 1, gain * 1.44f, damping * 1.44f);
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L11_001E1780, moby + 0x10) < 1024.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 30;
        }
    }
}
/* localdecomp:end func_L11_003AE290 */

/* localdecomp:start func_L11_003AE938 */
typedef int q_3AE938 __attribute__((mode(TI)));
__asm__(".extern D_L11_001DE138, 4");
__asm__(".extern D_L11_001DE13C, 4");
__asm__(".extern D_L11_001DE140, 4");
__asm__(".extern D_L11_001DE144, 4");
__asm__(".extern D_L11_001DE148, 4");
__asm__(".extern D_L11_001DE14C, 4");
__asm__(".extern D_L11_001DE150, 4");
extern s32 D_L11_001DE138;
extern s32 D_L11_001DE13C;
extern f32 D_L11_001DE140;
extern f32 D_L11_001DE144;
extern f32 D_L11_001DE148;
extern f32 D_L11_001DE14C;
extern f32 D_L11_001DE150;
extern void func_0038CE20(void *, void *, f32);
extern void func_003D9740(void *, s32, s32, f32, s32, s32);

/* Draw callback of the force field: draws a textured dome around the moby, its axes scaled and
   its alpha taken from pvar +0xC, and scrolls the texture. */
void func_L11_003AE938(u8 *moby)
{
    q_3AE938 matrix[4];
    q_3AE938 position;
    u8 *vars;
    f32 scroll;

    position = *(q_3AE938 *)(moby + 0x10);
    matrix[0] = *(q_3AE938 *)(moby + 0xC0);
    matrix[1] = *(q_3AE938 *)(moby + 0xD0);
    matrix[2] = *(q_3AE938 *)(moby + 0xE0);
    matrix[3] = position;
    vars = *(u8 **)(moby + 0x68);
    func_0038CE20(&matrix[0], &matrix[0], D_L11_001DE140);
    func_0038CE20(&matrix[1], &matrix[1], D_L11_001DE144);
    func_0038CE20(&matrix[2], &matrix[2], D_L11_001DE148);
    scroll = D_L11_001DE14C + D_L11_001DE150 * 1.2f;
    D_L11_001DE14C = scroll;
    if (1.0f < scroll) {
        D_L11_001DE14C = scroll - 1.0f;
    }
    func_003D9740(matrix, D_L11_001DE138, (*(s32 *)(vars + 0xC) << 24) | 0x20AF20, D_L11_001DE14C, D_L11_001DE13C, 1);
}
/* localdecomp:end func_L11_003AE938 */

/* localdecomp:start func_L11_003AEA18 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3AEA18;
extern s32 D_001D545C;
extern u8 D_001BBC40[];
extern u8 D_001A30B0[];
extern u8 D_001426E0[];
extern u8 *D_L11_001DEE1C;
extern void func_003C5180(void *, void *, s32);
extern void func_L01_004515D8(void *, void *, void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern s32 func_L01_00456250(void *);
extern void func_0039EF28(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C2880(void *);
extern void func_L01_004048D0(void (*)(u8 *), void *);
extern void func_L11_003AE938(u8 *);

/* Update of a force field dome: keeps its loop sound playing until the moby named at pvar +4 is
   triggered, then plays the switch-off sound, refreshes the objectives the first time, fades out
   and deletes itself. It deletes itself at once if its progress flag is already set. */
void func_L11_003AEA18(u8 *moby)
{
    s32 *vars = *(s32 **)(moby + 0x68);
    V4_3AEA18 axes[4];
    s32 slot;
    u8 *sound_slot;

    if (moby[0x20] == 0) {
        *(u16 *)(moby + 0x34) |= 0x141;
        func_003C5180(moby + 0x10, axes, 0);
        func_L01_004515D8(moby + 0xC0, &axes[0], &axes[1]);
        moby[0x20] = 1;
        if (D_001BBC40[moby[0xB0] + D_001D545C * 16] & 0x80) {
            goto kill;
        }
        if (vars[2] == -1) {
            goto spawn;
        }
        sound_slot = D_001A30B0 + (vars[2] << 7);
        if (*(u8 **)(sound_slot + 0xDC) != moby || sound_slot[0xD0] == 0) {
spawn:
            vars[2] = func_003A52A0(0, 4, moby);
        }
        vars[3] = 0xFF;
    }
    if (moby[0x20] == 1) {
        if (func_L01_00456250(D_L11_001DEE1C + (vars[1] << 8)) != 0) {
            slot = vars[2];
            if (slot != -1) {
                sound_slot = D_001A30B0 + (slot << 7);
                if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                    func_003A4F28(slot);
                }
            }
            vars[2] = -1;
            func_003A52A0(1, 0, moby);
            if (D_001426E0[0x21] == 0) {
                D_001426E0[0x21] = 1;
                func_0039EF28(moby);
            }
            func_L01_004450F0(moby, 2, -1);
        }
    }
    if (moby[0x20] == 2) {
        vars[3] -= 2;
        if (vars[3] < 0) {
kill:
            func_003C2880(moby);
            return;
        }
    }
    func_L01_004048D0(func_L11_003AE938, moby);
}
/* localdecomp:end func_L11_003AEA18 */

/* localdecomp:start func_L11_003AEBE8 */
typedef struct { u8 pad0[0x20]; } M2_3AEBE8;
typedef struct {
    vu0_v4 f0;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1C[0x2C - 0x1C];
    s32 f2C;
    u8 pad30[0x40 - 0x30];
    s32 f40;
} V_3AEBE8;
extern vu0_v4 D_L11_001E84E0;
extern s32 D_L11_001E1020[12] __attribute__((section(".sdata")));
__asm__(".extern D_L11_001DE160, 4");
extern s32 D_L11_001DE160;
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00451290(void *, void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
extern s32 func_L01_004C85C8(void *, s32, s32, f32, f32, f32);
extern void func_L11_003AF6B8(u8 *);

/* Spawns the Obani Trooper's shot (class 0x1C55) at pos, moved onto any surface found within 3
   units along the up axis, with the given velocity and owner. Takes one of the 12 arc buffers
   and returns the shot, or 0 if no moby slot is free. */
u8 *func_L11_003AEBE8(vu0_v4 *pos, s32 owner, vu0_v4 *velocity)
{
    vu0_v4 velocity_copy[2];
    vu0_v4 up;
    vu0_v4 probe_top;
    vu0_v4 probe_bottom;
    u8 *shot;
    V_3AEBE8 *vars;
    s32 i;

    velocity_copy[0] = *velocity;
    shot = func_003C24B0(0x1C55, 0x80);
    if (shot != 0) {
        *(s32 *)(shot + 0xB8) = owner;
        shot[0x30] = 0xFF;
        *(s16 *)(shot + 0x32) = 0xFF;
        shot[0x31] = 1;
        shot[0x20] = 0;
        vars = *(V_3AEBE8 **)(shot + 0x68);
        *(vu0_v4 *)(shot + 0x10) = *pos;
        func_L01_00451290(shot, &up, 1);
        func_0038CF68(&probe_top, &up, 3.0f);
        func_0038CF68(&probe_bottom, &up, -3.0f);
        vec_add_ba(&probe_top, &probe_top, shot + 0x10);
        vec_add_ab(&probe_bottom, &probe_bottom, shot + 0x10);
        if (func_003D3CB0(&probe_top, &probe_bottom, 2, *(s32 *)(shot + 0xB8), 0) != 0) {
            *(vu0_v4 *)(shot + 0x10) = D_L11_001E84E0;
            func_0038CF68(&probe_top, &up, 0.75f);
            vec_add_ab(shot + 0x10, shot + 0x10, &probe_top);
        }
        vars->f14 = (D_L11_001DE160 * 5 + 2) / 6;
        vars->f0 = velocity_copy[0];
        vars->f10 = func_L01_004C85C8(shot, 0, 6, 1.0f, 1.0f, 1.0f);
        shot[0x20] = 0;
        vars->f18 = 0;
        func_L11_003AF6B8(shot);
        vars->f2C = 4;
        for (i = 0; i < 12; i++) {
            if (D_L11_001E1020[i] == 0) {
                D_L11_001E1020[i] = 1;
                vars->f40 = i;
                break;
            }
        }
    }
    return shot;
}
/* localdecomp:end func_L11_003AEBE8 */

/* localdecomp:start func_L11_003AEDE8 */
typedef struct {
    vu0_v4 f0;
    s32 curve_record;
    s32 frames_left;
    f32 half_width;
    s32 arc_frames_left;
    u8 pad20[0x2C - 0x20];
    s32 f2C;
    u8 pad30[0x40 - 0x30];
    s32 arc_slot;
    s32 sound_slot;
} V_3AEDE8;
extern s32 D_L11_001E1020[12] __attribute__((section(".sdata")));
extern u8 D_001A30B0[];
extern void func_L01_004C8688(s32, void *, s32);
extern s32 func_0038CAD0(void *);
extern void func_L01_004C8668(s32);
extern void func_003A4F28(s32);
extern void func_003C2880(void *);
extern s32 func_L01_004AAC98(s32, s32, void *, s32);
extern void func_L01_00451290(void *, void *, s32);
extern s32 func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern u8 *func_00382348(s32);
extern s32 func_L03_00433C70(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern void func_L11_003AF6B8(u8 *);
extern void func_L11_003AFD48(u8 *);
extern void func_L11_003AFF60(u8 *);
extern void func_L11_003AF058(u8 *);
extern void func_L01_00404808(void *, void *);

/* Update of the Obani Trooper's shot: moves it, keeps its sound playing and damages whatever
   crosses the line between its two ends, which spread apart up to 1.5 units each side. Rebuilds
   the electric arc when the last one runs out, and deletes the shot when its life ends. */
void func_L11_003AEDE8(u8 *moby)
{
    V_3AEDE8 *vars = *(V_3AEDE8 **)(moby + 0x68);
    vu0_v4 up;
    vu0_v4 side;
    vu0_v4 left_end;
    vu0_v4 right_end;
    s32 slot;
    u8 *sound_slot;
    u8 *record;
    f32 damage;
    f32 half_width;

    func_L01_004C8688(vars->curve_record, vars, 0);
    vec_add_ab(moby + 0x10, moby + 0x10, vars);
    if (func_0038CAD0(&vars->frames_left) != 0) {
        func_L01_004C8668(vars->curve_record);
        D_L11_001E1020[vars->arc_slot] = 0;
        slot = vars->sound_slot;
        if (slot != -1) {
            sound_slot = D_001A30B0 + (slot << 7);
            if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                func_003A4F28(slot);
            }
        }
        vars->sound_slot = -1;
        func_003C2880(moby);
        return;
    }
    if (vars->sound_slot == -1) {
        goto spawn;
    }
    sound_slot = D_001A30B0 + (vars->sound_slot << 7);
    if (*(u8 **)(sound_slot + 0xDC) != moby || sound_slot[0xD0] == 0) {
spawn:
        vars->sound_slot = func_L01_004AAC98(7, 4, moby, 0x1BF6);
    }
    damage = 1.0f;
    func_L01_00451290(moby, &up, 1);
    func_0038CE90(&side, &up, vars);
    func_0038CF68(&left_end, &side, vars->half_width);
    vec_add_ba(&left_end, &left_end, moby + 0x10);
    func_0038CF68(&right_end, &side, -vars->half_width);
    vec_add_ab(&right_end, &right_end, moby + 0x10);
    record = func_00382348(*(s32 *)(moby + 0xB8));
    if (record != 0) {
        damage = (f32)record[0x14];
    }
    func_L03_00433C70(moby, &left_end, &right_end, 1, 0, 1, 0, damage, 0.0f);
    if (vars->arc_frames_left == 0) {
        vars->f2C = 4;
        func_L11_003AF6B8(moby);
    }
    func_L11_003AFD48(moby);
    func_L01_00404808(func_L11_003AFF60, moby);
    func_L01_00404808(func_L11_003AF058, moby);
    half_width = vars->half_width + 0.040000003f;
    vars->half_width = half_width;
    if (1.5f < half_width) {
        vars->half_width = 1.5f;
    }
}
/* localdecomp:end func_L11_003AEDE8 */

/* localdecomp:start func_L11_003AF058 */
extern u8 D_L11_001D66B0;
extern u8 *D_L11_0021E6C8[];
extern void func_L01_00451290(void *, void *, s32);
extern s32 func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_00382580(void *, f32, f32);
extern void func_L01_004735F0(void *, void *, s32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern s32 func_00382468(s32);
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Draw callback of the trooper's shot: at each end of the arc spawns a short spark ray and, at
   random, glow particles. */
void func_L11_003AF058(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 up;
    vu0_v4 side;
    vu0_v4 left_end;
    vu0_v4 right_end;
    vu0_v4 point;
    vu0_v4 spark_start;
    vu0_v4 spark_tail;
    f32 size;
    u8 *particle;

    func_L01_00451290(moby, &up, 1);
    func_0038CE90(&side, &up, vars);
    func_0038CF68(&left_end, &side, *(f32 *)(vars + 0x18));
    vec_add_ab(&left_end, &left_end, moby + 0x10);
    func_0038CF68(&right_end, &side, -*(f32 *)(vars + 0x18));
    vec_add_ab(&right_end, &right_end, moby + 0x10);
    point = left_end;
    func_00382580(&spark_start, 0.025f, 0.15f);
    vec_add_ba(&spark_start, &spark_start, &point);
    vec_sub_ab(&spark_tail, &point, &spark_start);
    func_0038CF68(&spark_tail, &spark_tail, 0.015000001f);
    func_L01_004735F0(&spark_start, &spark_tail, 6, 1.0f);
    size = (func_L01_00443A18(0.0f, 0.15f) + 0.75f) * 210000.0f;
    if (func_00382468(2) != 0) {
        particle = func_L01_0046A610(&point, &D_L11_001D66B0, 6, 6, 0x904020, (s32)func_L01_00443A18(1.0f, -1.0f), size * 3.0f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) {
            particle[2] = D_L11_0021E6C8[0][1];
        }
    }
    point.x += func_L01_00443A18(0.0f, 0.04f);
    point.y += func_L01_00443A18(0.0f, 0.04f);
    point.z += func_L01_00443A18(0.0f, 0.04f);
    if (func_00382468(2) != 0) {
        particle = func_L01_0046A610(&point, &D_L11_001D66B0, 6, 0x6F, 0x804020, (s32)func_L01_00443A18(1.0f, -1.0f), size * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) {
            particle[3] = func_00382468(2) != 0 ? 0x48 : 0x44;
            particle[2] = D_L11_0021E6C8[0][0];
        }
        particle = func_L01_0046A610(&point, &D_L11_001D66B0, 6, 0x6F, 0x802080, (s32)func_L01_00443A18(1.0f, -1.0f), size * 1.25f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) {
            particle[3] = func_00382468(2) != 0 ? 0x48 : 0x44;
            particle[2] = D_L11_0021E6C8[0][0];
        }
    }
    point = right_end;
    func_00382580(&spark_start, 0.025f, 0.15f);
    vec_add_ba(&spark_start, &spark_start, &point);
    vec_sub_ab(&spark_tail, &point, &spark_start);
    func_0038CF68(&spark_tail, &spark_tail, 0.015000001f);
    func_L01_004735F0(&spark_start, &spark_tail, 6, 1.0f);
    size = (func_L01_00443A18(0.0f, 0.15f) + 0.75f) * 210000.0f;
    if (func_00382468(2) != 0) {
        particle = func_L01_0046A610(&point, &D_L11_001D66B0, 6, 6, 0x904020, (s32)func_L01_00443A18(1.0f, -1.0f), size * 3.0f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) {
            particle[2] = D_L11_0021E6C8[0][1];
        }
    }
    point.x += func_L01_00443A18(0.0f, 0.04f);
    point.y += func_L01_00443A18(0.0f, 0.04f);
    point.z += func_L01_00443A18(0.0f, 0.04f);
    if (func_00382468(2) != 0) {
        particle = func_L01_0046A610(&point, &D_L11_001D66B0, 6, 0x6F, 0x804020, (s32)func_L01_00443A18(1.0f, -1.0f), size * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) {
            particle[3] = func_00382468(2) != 0 ? 0x48 : 0x44;
            particle[2] = D_L11_0021E6C8[0][0];
        }
        particle = func_L01_0046A610(&point, &D_L11_001D66B0, 6, 0x6F, 0x802080, (s32)func_L01_00443A18(1.0f, -1.0f), size * 1.25f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) {
            particle[3] = func_00382468(2) != 0 ? 0x48 : 0x44;
            particle[2] = D_L11_0021E6C8[0][0];
        }
    }
}
/* localdecomp:end func_L11_003AF058 */

/* localdecomp:start func_L11_003AF6B8 */
typedef struct Obj_3AF6B8 {
    vu0_v4 pos;
    u8 pad10[0x18 - 0x10];
    f32 f18;
    s32 f1C;
    s32 f20;
    u8 f24[0x30 - 0x24];
    f32 f30;
    f32 f34;
    f32 f38;
    u8 pad3C[0x40 - 0x3C];
    s32 f40;
} Obj_3AF6B8;

__asm__(".extern D_L11_001DE1E0, 4");
__asm__(".extern D_L11_001DE1E4, 4");
__asm__(".extern D_L11_001DE1B8, 4");
__asm__(".extern D_L11_001DE1BC, 4");
__asm__(".extern D_L11_001DE1D0, 4");
extern s32 D_L11_001DE1E0;
extern s32 D_L11_001DE1E4;
extern f32 D_L11_001DE1B8;
extern f32 D_L11_001DE1BC;
extern f32 D_L11_001DE1D0;
extern vu0_v4 D_L11_002A2820[][32];
extern vu0_v4 D_L11_002A4020[][32];
extern vu0_v4 D_L11_002A5820[][4][4];
extern vu0_v4 D_L11_002A6420[][4][4];
extern u8 D_L11_001E1700[];
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_00443B88(void *, f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_00382538();
extern void func_0038D328(void *, void *);
extern void func_L01_00451290(void *, void *, s32);
extern s32 func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C48A8(void *, void *);
extern void func_0038D028(void *, void *, void *);
extern s32 func_00382468(s32);

static __inline__ void vcopy_3AF6B8(vu0_v4 *d, vu0_v4 *s)
{
    *(vu0_q *)d = *(vu0_q *)s;
}

/* Builds a new electric arc for the shot: 32 jittered points and their drift velocities,
   smoothed with their neighbors, and four short side branches off random points, then sets how
   many frames the arc lasts and the angles of its frame. */
void func_L11_003AF6B8(u8 *moby)
{
    vu0_v4 points[32];
    vu0_v4 drifts[32];
    vu0_v4 tmp;
    vu0_v4 jitter;
    vu0_v4 basis[4];
    vu0_v4 point;
    Obj_3AF6B8 *vars;
    s32 arc_life;
    s32 min_life;
    s32 max_life;
    f32 length;
    f32 offset;
    s32 i;
    s32 p;
    s32 q;
    s32 j;
    s32 jj;
    s32 root;
    s32 kk;
    vu0_q row;

    min_life = (D_L11_001DE1E0 * 5 + 2) / 6;
    max_life = (D_L11_001DE1E4 * 5 + 2) / 6;
    *(f32 *)(moby + 0x1C) = 1.0f;
    vars = *(Obj_3AF6B8 **)(moby + 0x68);
    arc_life = func_00382498(min_life, max_life);
    vars->f1C = arc_life;
    vars->f20 = arc_life;
    length = func_003824E0(vars->f18 * 1.9f, vars->f18 * 2.1f);
    for (i = 0; i < 32; i++) {
        offset = (f32)i / 31.0f;
        offset = (0.5f - offset) * length;
        if (i < 3 || i > 28) {
            qzero(&points[i]);
            qzero(&drifts[i]);
        } else {
            func_L01_00443B88(&points[i], 0.0f, D_L11_001DE1B8);
            func_L01_00443B88(&drifts[i], 0.0f, D_L11_001DE1BC * 0.0200000014f);
        }
        points[i].w = 1.0f;
        points[i].y += offset;
    }
    for (p = 0; p < 32; p++) {
        if (p == 0 || p == 31) {
            vcopy_3AF6B8(&D_L11_002A2820[vars->f40][p], &points[p]);
            vcopy_3AF6B8(&D_L11_002A4020[vars->f40][p], &drifts[p]);
        } else {
            vec_add_ab(&tmp, &points[p - 1], &points[p]);
            vec_add_ba(&tmp, &tmp, &points[p + 1]);
            func_0038CE20(&D_L11_002A2820[vars->f40][p], &tmp, 0.333f);
            vec_add_ba(&tmp, &drifts[p - 1], &drifts[p]);
            vec_add_ba(&tmp, &tmp, &drifts[p + 1]);
            func_0038CE20(&D_L11_002A4020[vars->f40][p], &tmp, 0.333f);
        }
    }
    for (q = 0; q < 4; q++) {
        func_L01_00443B88(&tmp, D_L11_001DE1B8, D_L11_001DE1B8);
        root = (s32)func_003824E0((f32)q * 6.0f, (f32)(q + 1) * 6.0f) + 4;
        vars->f24[q] = root;
        vcopy_3AF6B8(&D_L11_002A5820[vars->f40][0][q], &D_L11_002A2820[vars->f40][root]);
        vcopy_3AF6B8(&D_L11_002A6420[vars->f40][0][q], &D_L11_002A4020[vars->f40][root]);
        for (j = 1; j < 4; j++) {
            func_L01_00443B88(&jitter, 0.1f, 0.1f);
            func_L01_00443B88(&D_L11_002A6420[vars->f40][j][q], 0.0f, D_L11_001DE1BC * 0.0200000014f);
            vec_add_ba(&D_L11_002A5820[vars->f40][j][q], &D_L11_002A5820[vars->f40][j - 1][q], &tmp);
            vec_add_ba(&D_L11_002A5820[vars->f40][j][q], &D_L11_002A5820[vars->f40][j][q], &jitter);
        }
    }
    if (func_0038CF38(moby + 0x10, D_L11_001E1700) >= 4.0f) {
        vars->f38 = *(f32 *)(moby + 0xF8);
        vars->f34 = *(f32 *)(moby + 0xF4);
        vars->f34 += func_L01_00443A18(0.0f, 30.0f) * 0.017453292f;
        vars->f30 = func_00382538();
        func_0038D328(basis, &vars->f30);
        row = *(vu0_q *)&vars->pos;
        *(vu0_q *)&basis[0] = row;
        func_L01_00451290(moby, &tmp, 1);
        row = *(vu0_q *)&tmp;
        *(vu0_q *)&basis[2] = row;
        func_0038CE90(&basis[1], &basis[0], &basis[2]);
        func_0038CF68(&basis[0], &basis[0], 1.0f);
        func_0038CF68(&basis[1], &basis[1], 1.0f);
        func_0038CF68(&basis[2], &basis[2], 1.0f);
        row = *(vu0_q *)(moby + 0x10);
        *(vu0_q *)&basis[3] = row;
        func_003C48A8(basis, &vars->f30);
        /* The points transformed in these two loops are not used afterwards. */
        for (kk = 0; kk < 32; kk += 8) {
            func_0038D028(&jitter, &D_L11_002A2820[vars->f40][kk], basis);
            vcopy_3AF6B8(&point, &D_L11_002A4020[vars->f40][kk]);
            point.w = D_L11_001DE1D0;
            func_00382468(2);
        }
        for (jj = 0; jj < 2; jj++) {
            func_0038D028(&point, &D_L11_002A5820[vars->f40][3][jj], basis);
            vcopy_3AF6B8(&jitter, &D_L11_002A6420[vars->f40][3][jj]);
            jitter.w = D_L11_001DE1D0;
            func_00382468(2);
        }
    }
}
/* localdecomp:end func_L11_003AF6B8 */

/* localdecomp:start func_L11_003AFD48 */
typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    s32 f20;
    u8 f24[4];
    s32 f28;
    u8 pad2C[0x40 - 0x2C];
    s32 f40;
} V_3AFD48;
extern vu0_v4 D_L11_002A2820[][32];
extern vu0_v4 D_L11_002A4020[][32];
extern vu0_v4 D_L11_002A5820[][4][4];
extern vu0_v4 D_L11_002A6420[][4][4];
extern s32 D_L11_001DE188;
extern s32 D_L11_001DE18C;
extern s32 D_L11_001DE190;
extern s32 D_L11_001DE1E8;
extern s32 D_L11_001DE1EC;
__asm__(".extern D_L11_001DE188, 4");
__asm__(".extern D_L11_001DE18C, 4");
__asm__(".extern D_L11_001DE190, 4");
__asm__(".extern D_L11_001DE1E8, 4");
__asm__(".extern D_L11_001DE1EC, 4");
extern s32 func_0038DBD8(s32, s32, f32);

/* Animates the arc: while it has frames left, drifts the inner points and the branches and keeps
   each branch attached to its root. Sets the arc's color from the time left, fading through
   three colors to nothing. */
void func_L11_003AFD48(u8 *moby)
{
    V_3AFD48 *vars = *(V_3AFD48 **)(moby + 0x68);
    s32 i, j, k;

    if (vars->f1C != 0) {
        vars->f1C--;
        for (i = 4; i < 27; i++) {
            vec_add_ab(&D_L11_002A2820[vars->f40][i], &D_L11_002A2820[vars->f40][i], &D_L11_002A4020[vars->f40][i]);
        }
        for (j = 0; j < 4.0f; j++) {
            for (k = 1; k < 4; k++) {
                vec_add_ab(&D_L11_002A5820[vars->f40][k][j], &D_L11_002A5820[vars->f40][k][j], &D_L11_002A6420[vars->f40][k][j]);
            }
        }
        for (i = 0; i < 4; i++) {
            *(vu0_q *)&D_L11_002A5820[vars->f40][0][i] = *(vu0_q *)&D_L11_002A2820[vars->f40][vars->f24[i]];
        }
    }
    if (vars->f1C > D_L11_001DE1E8) {
        vars->f28 = func_0038DBD8(D_L11_001DE18C, D_L11_001DE188, (f32)(vars->f1C - D_L11_001DE1E8) / (f32)(vars->f20 - D_L11_001DE1E8));
    } else if (vars->f1C > D_L11_001DE1EC) {
        vars->f28 = func_0038DBD8(D_L11_001DE190, D_L11_001DE18C, (f32)(vars->f1C - D_L11_001DE1EC) / (f32)(D_L11_001DE1E8 - D_L11_001DE1EC));
    } else {
        vars->f28 = 0;
    }
}
/* localdecomp:end func_L11_003AFD48 */

/* localdecomp:start func_L11_003AFF60 */
/* MATCH with -g appended to the file's flags (check.py --flags=-g) and with -fno-sched-interblock;
 * 218 diff with the file's current flags. The only cause: the two innermost loops (j and u) are
 * scheduling regions of 79 and 81 insns/notes without line notes, under haifa's limit of 100, so
 * sched1 moves the int-to-float conversion and the counter increment into the loop head. With line
 * notes (-g) the regions are 116 and over, and no interblock motion happens, as in retail. */
#include "vu0.h"
typedef struct { f32 x, y; } UV_3AFF60;
typedef struct {
    vu0_v4 v[4];
    s32 c[4];
    UV_3AFF60 uv[4];
    long g0;
    long g1;
    long g2;
    long g3;
} Quad_3AFF60;
typedef struct {
    u8 pad0[0x24];
    u8 f24[4];
    s32 f28;
    u8 pad2C[4];
    f32 f30[4];
    s32 f40;
} V_3AFF60;
__asm__(".extern D_L11_001DE174_003AFF60, 4");
__asm__(".extern D_L11_001DE178_003AFF60, 4");
__asm__(".extern D_L11_001DE17C_003AFF60, 4");
__asm__(".extern D_L11_001DE180_003AFF60, 4");
__asm__(".extern D_L11_001DE184, 4");
__asm__(".extern D_L11_001DE198, 4");
extern s32 D_L11_001DE174_003AFF60;
extern s32 D_L11_001DE178_003AFF60;
extern s32 D_L11_001DE17C_003AFF60;
extern s32 D_L11_001DE180_003AFF60;
extern s32 D_L11_001DE184;
extern UV_3AFF60 D_L11_001DE198[] __attribute__((section(".sdata")));
extern void func_0038D5B0(void *, void *);
extern void func_0038D000(void *, void *, void *);
extern long func_00389598(s32);
extern void func_003D2DA0(void *, void *, s32);

static __inline__ void vcopy_3AFF60(vu0_v4 *d, vu0_v4 *s)
{
    *(vu0_q *)d = *(vu0_q *)s;
}

/* Draw callback of the arc: draws the main line and its four branches as narrow textured ribbons
   turned towards the camera. */
void func_L11_003AFF60(u8 *moby)
{
    V_3AFF60 *vars = *(V_3AFF60 **)(moby + 0x68);
    Quad_3AFF60 quads[3];
    vu0_v4 matrix[4];
    vu0_v4 inverse[4];
    vu0_v4 camera_local;
    vu0_v4 prev_width;
    vu0_v4 width;
    vu0_v4 to_camera;
    vu0_v4 along;
    UV_3AFF60 *uvs;
    u8 *roots;
    long texture;
    long blend;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 root;
    s32 corner;
    s32 u;
    s32 lo = 0;

    func_0038D328(matrix, vars->f30);
    func_0038D5B0(inverse, matrix);
    matrix[3] = *(vu0_v4 *)(moby + 0x10);
    vec_sub_ba(&camera_local, D_L11_001E1700, moby + 0x10);
    func_0038D000(&camera_local, &camera_local, inverse);
    texture = func_00389598(D_L11_001DE174_003AFF60);
    uvs = quads[0].uv;
    blend = (long)D_L11_001DE178_003AFF60 | ((long)D_L11_001DE17C_003AFF60 << 2) |
         ((long)D_L11_001DE180_003AFF60 << 4) | ((long)D_L11_001DE184 << 6) | 0x8000000000L;
    quads[0].g2 = quads[1].g2 = quads[2].g2 = 0xFF9000000260L;
    quads[0].g1 = quads[1].g1 = quads[2].g1 = texture;
    quads[0].g0 = quads[1].g0 = quads[2].g0 = 0;
    quads[0].g3 = quads[1].g3 = quads[2].g3 = blend;
    for (corner = 0; corner < 4; corner++) {
        quads[0].uv[corner].y = quads[1].uv[corner].y = quads[2].uv[corner].y = D_L11_001DE198[corner].y;
        quads[0].c[corner] = quads[1].c[corner] = quads[2].c[corner] = vars->f28;
    }
    qzero(&width);
    roots = vars->f24;
    for (i = 0; i < 0x1F; i++) {
        prev_width = width;
        if (i < 0x1E) {
            vec_sub_ab(&along, &D_L11_002A2820[vars->f40][i], &D_L11_002A2820[vars->f40][i + 2]);
            vec_sub_ba(&to_camera, &D_L11_002A2820[vars->f40][i + 1], &camera_local);
            func_0038CE90(&width, &to_camera, &along);
            func_0038CF68(&width, &width, 0.1f);
        } else {
            qzero(&width);
        }
        for (j = 0; j < 4; j++) {
            if (j < 2) {
                vcopy_3AFF60(&quads[0].v[j], &D_L11_002A2820[vars->f40][i]);
                if (j & 1) {
                    vec_add_ab(&quads[0].v[j], &quads[0].v[j], &prev_width);
                } else {
                    vec_sub_ab(&quads[0].v[j], &quads[0].v[j], &prev_width);
                }
            } else {
                vcopy_3AFF60(&quads[0].v[j], &D_L11_002A2820[vars->f40][i + 1]);
                if (j & 1) {
                    vec_add_ab(&quads[0].v[j], &quads[0].v[j], &width);
                } else {
                    vec_sub_ab(&quads[0].v[j], &quads[0].v[j], &width);
                }
            }
            uvs[j].x = D_L11_001DE198[j].x + (f32)(i % 4) * 0.25f;
        }
        func_003D2DA0(&quads[0], matrix, 0);
    }
    for (n = 0; n < 4; n++) {
        qzero(&width);
        root = roots[n];
        if (root < 0x1F && root >= lo) {
            for (k = 0; k < 3; k++) {
                prev_width = width;
                if (k < 2) {
                    vec_sub_ba(&along, &D_L11_002A5820[vars->f40][k][n], &D_L11_002A5820[vars->f40][k + 2][n]);
                    vec_sub_ba(&to_camera, &D_L11_002A5820[vars->f40][k + 1][n], &camera_local);
                    func_0038CE90(&width, &to_camera, &along);
                    func_0038CF68(&width, &width, 0.1f);
                } else {
                    qzero(&width);
                }
                if (k == 0) {
                    prev_width = width;
                }
                for (u = 0; u < 4; u++) {
                    if (u < 2) {
                        vcopy_3AFF60(&quads[0].v[u], &D_L11_002A5820[vars->f40][k][n]);
                        if (u & 1) {
                            vec_add_ab(&quads[0].v[u], &quads[0].v[u], &prev_width);
                        } else {
                            vec_sub_ab(&quads[0].v[u], &quads[0].v[u], &prev_width);
                        }
                    } else {
                        vcopy_3AFF60(&quads[0].v[u], &D_L11_002A5820[vars->f40][k + 1][n]);
                        if (u & 1) {
                            vec_add_ab(&quads[0].v[u], &quads[0].v[u], &width);
                        } else {
                            vec_sub_ab(&quads[0].v[u], &quads[0].v[u], &width);
                        }
                    }
                    uvs[u].x = D_L11_001DE198[u].x + (f32)(k % 4) * 0.25f;
                }
                func_003D2DA0(&quads[0], matrix, 0);
            }
        }
    }
}
/* localdecomp:end func_L11_003AFF60 */
