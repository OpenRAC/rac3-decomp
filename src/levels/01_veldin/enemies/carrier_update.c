#include "common.h"
#include "vu0.h"

typedef struct { u8 p0[0x18]; f32 f18; } T18;
typedef struct { u8 p0[0x98]; s32 f98; u8 p9C[0xE]; s16 hAA; } R;
typedef struct { u8 p0[0x18]; f32 f18; u8 p1C[4]; u8 b20; u8 p21[0x10]; u8 b31; u8 p32[0x3D]; u8 b6F; u8 p70[0x25]; u8 b95; u8 p96[0x12]; u8 bA8; } O;
typedef struct {
    u8 p0[0x3E]; u8 b3E; u8 p3F[0x20]; u8 b5F; u8 p60[6]; s16 h66; u8 p68[0x198 - 0x68]; s16 h198; u8 p19A[0x2C0 - 0x19A];
    s32 f2C0; f32 f2C4; s32 f2C8; f32 f2CC; u8 p2D0[0x10]; s32 f2E0; s32 f2E4; u8 p2E8[0x10];
    s32 f2F8; u8 p2FC[0x4C]; s32 f348; u8 p34C[8]; s32 f354;
} P;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 v10;
    u8 b20;
    u8 pad21[0x3];
    u8 *p24;
    u8 pad28[0x1B];
    u8 b43;
    u8 pad44[0x1C];
    u8 b60;
    u8 pad61[0x7];
    void *p68;
    u8 pad6C[0x29];
    u8 b95;
    u8 pad96[0x2];
    s32 s98;
    u8 pad9C[0x24];
    vu0_v4 vC0;
    f32 fD0;
    f32 fD4;
    u8 padD8[0x1C];
    f32 fF4;
    f32 fF8;
} AO;
typedef struct {
    u8 pad0[0x30];
    f32 f30;
    u8 pad34[0x32];
    s16 h66;
    u8 pad68[0x3C];
    f32 fA4;
    s32 fA8;
    u8 padAC[0x78];
    u8 b124;
    u8 pad125[0xF];
    s32 s134;
    u8 pad138[0x28];
    u8 b160;
    u8 pad161[0xBF];
    vu0_v4 v220;
    s32 s230;
    s16 h234;
    u8 pad236[0x6E];
    f32 f2A4;
    f32 f2A8;
    u8 pad2AC[0x18];
    f32 f2C4;
    u8 pad2C8[0x20];
    f32 f2E8;
    f32 f2EC;
    s32 s2F0;
    s16 h2F4;
    s16 h2F6;
    s32 s2F8;
    f32 f2FC;
    vu0_v4 v300;
    u8 pad310[0x8];
    f32 f318;
    u8 pad31C[0xC];
    f32 f328;
    u8 pad32C[0x4];
    s16 h330;
    s16 h332;
    s32 s334;
    s32 s338;
    f32 f33C;
    s32 s340;
    s32 s344;
    s32 s348;
    s32 s34C;
    u8 pad350[0x4];
    s32 s354;
    s32 s358;
} AP;

typedef struct { u8 p0[0x31]; u8 b31; u8 p32[0x36]; u8 *f68; u8 p6C[0x29]; u8 b95; u16 h96; } S_0C60_O;
typedef struct { u8 pad0[0x25C0]; s32 x25C0; } DH;
typedef struct { s32 n; s32 p4[3]; } Q16;

/* localdecomp:start func_L01_003AF290 */
extern s32 func_L01_003B0498(O *);
extern s32 func_L01_004561E0(void *);
extern s32 func_L01_004561B8(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00445130(void *, s32, s32);
extern s32 func_L01_00456500(void *, s32);
extern void func_L01_00456C98(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern s32 func_L01_0045BD10(void *, f32);
extern s32 func_L01_0045BDE8(void *, s32);
extern void func_L01_0045C150(void *, void *, s32, s32);
extern void func_L01_0045AA30(void *, void *);
extern void func_L01_00448890(void *, void *, f32, f32, f32, f32, s32);
extern void func_L01_00446BC8(void *, void *, s32, void *, f32);
extern f32 func_L01_0040E570(void *, void *);
extern s32 func_L01_00454370(void *, void *);
extern void func_L01_003B0E00(u8 *, void *);
extern void func_L01_003B0C60(S_0C60_O *);
extern void func_L01_003B1128(void *);
extern void func_L01_0040D338(void *o, s32 n, s32 *arr, f32 sc);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_003C3BE8(f32, f32, f32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_003C4360(void *, f32, f32, f32, f32);
extern s32 func_0038CAD0(void *);
extern s32 func_0038CB00(void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern void func_0038D890(void *, void *, void *, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern u8 D_001A30B0[];
extern u8 D_001A4C60[];
extern u8 D_001426E1[];
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern s32 D_001DE520_sda;
__asm__(".extern D_001DE520_sda, 4");
extern DH D_001A4BE0_3AF290;
extern Q16 *D_L01_0021F6C0_3AF290[];

/* Update for an armed carrier moby (probably a Tyhrranoid vehicle) with a pilot and riders:
   sub-state picks when to move along its paths or attack, and the state handles rising, driving,
   turning to the target, swinging a sustained shot, firing bursts and dying. */
void func_L01_003AF290(AO *moby) {
    AP *pvars = (AP *)moby->p68;
    vu0_v4 a, b, c, d, e;
    Q16 *path, *q11, *q12;
    u8 *end_point, *sound_slot;
    s32 swing_sign, engine_sound, t, beam_start_sound, beam_stop_sound, burst_start_sound, burst_stop_sound, death_sound, r, trigger_shape;
    u8 bb;
    f32 f20, f21, f, fa, swing_angle;

    if (func_L01_003B0498((O *)moby) != 0) return;
    engine_sound = pvars->s334;
    if (engine_sound == -1 || *(void **)((sound_slot = D_001A30B0 + (engine_sound << 7)) + 0xDC) != moby || sound_slot[0xD0] == 0)
        pvars->s334 = func_003A52A0(1, 4, moby);
    switch (moby->b95) {
    case 0:
        if (moby->b20 == 0xD) break;
        if (func_L01_004561E0(moby) != 0 || moby->b20 == 3) {
            if (moby->b20 != 0xB) func_L01_004450F0(moby, 2, -1);
        }
        trigger_shape = pvars->s2F0;
        if (trigger_shape != -1 && pvars->h2F4 == 0) {
            if (moby->b20 == 9) break;
            if (func_L01_00456500(D_001A4C60, trigger_shape) == 0) break;
            if (D_001D545C_sda == 1 && D_001426E1[0] == 0) break;
            pvars->fA8 &= ~0x400;
            func_L01_004450F0(moby, 9, -1);
            break;
        }
        if (pvars->h234 != 1 && pvars->s358 == 0) break;
        pvars->fA8 &= ~0x400;
        if (pvars->s348 != -1) func_L01_004450F0(moby, 1, 2);
        else func_L01_004450F0(moby, 1, 1);
        break;
    case 1:
        if (moby->b20 == 0xD) break;
        if (func_L01_004561E0(moby) != 0 || moby->b20 == 1) {
            func_L01_004450F0(moby, 4, -1);
            if (pvars->s340 != -1 && pvars->h2F4 == 0) func_L01_004450F0(moby, 0xC, -1);
        }
        if (pvars->s358 != 0 && pvars->h234 != 1)
            func_L01_00456C98(moby, -1, 0, 0, 0, 0, 1, 0, 0, 0, 100.0f, 10.0f, 1.0f);
        if (pvars->h234 == 1) {
            if (moby->b20 == 0xC) break;
            if (func_0038CF38(&moby->v10, &pvars->v220) < 10.0f) {
                func_L01_00445130(moby, 7, -1);
                break;
            }
            if (moby->b20 == 5) {
                func_L01_004450F0(moby, 6, -1);
                break;
            }
            if (moby->b20 == 8) func_L01_004450F0(moby, 1, 0);
            break;
        }
        if (moby->b20 == 4 || moby->b20 == 5 || moby->b20 == 8) func_L01_004450F0(moby, 1, 0);
        break;
    case 2:
        if (moby->b20 == 0xD) break;
        if (func_L01_004561E0(moby) != 0 || moby->b20 == 1) func_L01_00445130(moby, 6, -1);
        if (pvars->s348 != -1 && pvars->s354 == -1) {
            a.x = func_0038D098(func_0038D160(pvars->v220.x - moby->v10.x, pvars->v220.y - moby->v10.y));
            a.y = func_0038D0B0(func_0038D160(pvars->v220.x - moby->v10.x, pvars->v220.y - moby->v10.y));
            f20 = moby->fD0 * a.x + moby->fD4 * a.y;
            a.z = 0.0f;
            if (pvars->s34C != 0) f20 = -f20;
            f21 = a.z;
            path = D_L01_0021F6C0_3AF290[pvars->s348];
            end_point = (u8 *)(path + 1);
            if (!(f21 < f20)) end_point += (path->n - 1) * 16;
            b = *(vu0_v4 *)end_point;
            vec_sub_ba(&b, &b, &moby->v10);
            if (pvars->fA4 < func_0038CEA8(&b)) {
                fa = f20 / func_0038CEA8(&a);
                if (!(f21 < f20)) fa = -fa;
                func_003C4360(&pvars->f33C, fa, 0.040000003f, 0.040000003f, 0.6f);
                func_0038CF68(&b, &b, pvars->f33C);
                c = moby->v10;
                func_L01_0045AA30(moby, &b);
                vec_sub_ba(&c, &moby->v10, &c);
                vec_add_ab(&pvars->v300, &pvars->v300, &c);
            }
            func_L01_00448890(&moby->fF8, &pvars->b124, pvars->f328, 0.040000003f, 0.040000003f, 2.0000002f, 0);
            if (func_0038DBA0(moby->fF8, pvars->f328) < 0.034906585f) {
                if (func_0038CE68(&moby->vC0, &a) < 0.0f)
                    func_L01_00446BC8(moby, 0, 0x10000, &moby->v10, 500.0f);
            }
        }
        if (pvars->s358 != 0 && pvars->h234 != 1)
            func_L01_00456C98(moby, -1, 0, 0, 0, 0, 1, 0, 0, 0, 100.0f, 10.0f, 1.0f);
        if (pvars->h234 == 1) {
            if (moby->b20 != 0xC) {
                if (func_0038CF38(&moby->v10, &pvars->v220) < 10.0f) {
                    func_L01_00445130(moby, 7, -1);
                    break;
                }
                if (moby->b20 == 5) {
                    func_L01_004450F0(moby, 6, -1);
                    break;
                }
                if (moby->b20 != 8) break;
                func_L01_004450F0(moby, 1, 0);
                break;
            }
        }
        if (moby->b20 == 4 || moby->b20 == 5 || moby->b20 == 8) func_L01_004450F0(moby, 1, 0);
        break;
    }
    switch (moby->b20) {
    case 2:
        if (moby->b43 != 1) func_003C3A10(moby, 1, 0, 8);
        if (!(moby->b60 & 2)) break;
        func_L01_004450F0(moby, 3, -1);
        break;
    case 11:
        if (func_L01_004561B8(moby) != 0) {
            pvars->fA8 |= 0x400;
            if (moby->b43 != 1) func_003C3A10(moby, 1, 0, 8);
        }
        if (func_L01_0045BDE8(moby, pvars->s344) == 0) break;
        q11 = D_L01_0021F6C0_3AF290[pvars->s344];
        f20 = func_0038CF38(&moby->v10, q11 + 1);
        if (func_0038CF38(&moby->v10, q11 + q11->n) < f20) func_L01_0045C150(moby, q11, 0, q11->n - 1);
        else func_L01_0045C150(moby, q11, q11->n - 1, 0);
        break;
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            if (moby->b43 != 1) func_003C3A10(moby, 1, 0, 8);
            func_L01_0045BD78(moby, 0.0024f, 0.080000006f, 0.0012566372f, 0.03490659f);
        }
        func_L01_0045BD10(moby, func_0038D160(pvars->v220.x - moby->v10.x, pvars->v220.y - moby->v10.y));
        if (func_0038DBA0(moby->fF8, func_0038D160(pvars->v220.x - moby->v10.x, pvars->v220.y - moby->v10.y)) < 0.017453292f)
            func_L01_004450F0(moby, 5, -1);
        break;
    case 12:
        if (func_L01_004561B8(moby) != 0) {
            pvars->fA8 |= 0x400;
            if (moby->b43 != 1) func_003C3A10(moby, 1, 0, 8);
            if (pvars->s134 == 0) {
                q12 = D_L01_0021F6C0_3AF290[pvars->s340];
                f20 = func_0038CF38(&moby->v10, q12 + 1);
                if (func_0038CF38(&moby->v10, q12 + q12->n) < f20) func_L01_0045C150(moby, q12, 0, 0);
                else func_L01_0045C150(moby, q12, q12->n - 1, 0);
            }
        }
        if (func_L01_0045BDE8(moby, pvars->s340) != 0) {
            pvars->h2F4 = 1;
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    /* Sweeping attack: the aim point eases out and back while the shot fires every few frames. */
    case 6:
        r = func_L01_004561B8(moby);
        if (r != 0) {
            if (moby->b43 != 0) func_003C3A10(moby, 0, 0, 8);
            pvars->h330 = 10;
            pvars->h332 = 20;
            pvars->v300 = pvars->v220;
            pvars->f2E8 = -2.0f;
            pvars->f2EC = -0.2617994f;
            pvars->s2F8 = 330;
            pvars->f2FC = 0.003030303f;
            pvars->h2F6 = 1;
            beam_start_sound = pvars->s338;
            if (beam_start_sound == -1 || *(void **)((sound_slot = D_001A30B0 + (beam_start_sound << 7)) + 0xDC) != moby || sound_slot[0xD0] == 0)
                pvars->s338 = func_003A52A0(0, 4, moby);
        }
        d = (vu0_v4){0.0f, 0.0f, 1.0f, 0.0f};
        f21 = (f32)pvars->s2F8 * pvars->f2FC;
        func_003C2F58(moby, 0, &a);
        if (pvars->s358 == 0) {
            vec_sub_ab(&b, &pvars->v300, &a);
        } else {
            f = func_0038D160(moby->vC0.x, moby->vC0.y);
            b.x = func_0038D098(f) * pvars->f2C4;
            f = func_0038D160(moby->vC0.x, moby->vC0.y);
            b.y = func_0038D0B0(f) * pvars->f2C4;
            b.z = 0.0f;
            vec_add_ba(&pvars->v300, &b, &moby->v10);
        }
        if (pvars->f2C4 < func_0038CEA8(&b)) {
            func_0038CF68(&b, &b, pvars->f2C4);
            vec_add_ba(&b, &b, &moby->v10);
            b.z = pvars->v300.z;
            b.z = func_003C3D30(&b, 0, 0, 0.5f);
            vec_sub_ba(&b, &b, &moby->v10);
        }
        f = func_0038CEA8(&b);
        func_0038CF68(&b, &b, f + pvars->f2E8);
        vec_add_ba(&c, &moby->v10, &b);
        c.z = pvars->v300.z;
        c.z = func_003C3D30(&c, 0, 0, 0.5f);
        vec_sub_ab(&c, &c, &moby->v10);
        func_0038D890(&c, &c, &d, pvars->f2EC);
        e = c;
        vec_add_ba(&e, &e, &moby->v10);
        func_0038CF68(&c, &c, 0.70000005f);
        f = func_0038D160(func_0038CF38(&e, &a), a.z - e.z);
        f20 = func_0038DB00(f, moby->fF4);
        f = func_0038DB00(func_0038D160(e.x - a.x, e.y - a.y), moby->fF8);
        if (1.5707964f < f20) f20 = 1.5707964f;
        else if (f20 < 0.0f) f20 = 0.0f;
        if (1.5707964f < f) f = 1.5707964f;
        else if (f < -1.5707964f) f = -1.5707964f;
        pvars->f2A4 = f20;
        pvars->f2A8 = f;
        if (func_0038CAD0(&pvars->s2F8) != 0) {
            beam_stop_sound = pvars->s338;
            if (beam_stop_sound != -1 && *(void **)((sound_slot = D_001A30B0 + (beam_stop_sound << 7)) + 0xDC) == moby && sound_slot[0xD0] != 0)
                func_003A4F28(beam_stop_sound);
            pvars->s338 = -1;
            func_L01_004450F0(moby, 8, -1);
        } else {
            f = func_003C3BE8(8.0f, -2.0f, f21);
            swing_sign = pvars->h2F6;
            swing_angle = pvars->f2EC + (f32)swing_sign * 0.005f;
            pvars->f2E8 = f;
            pvars->f2EC = swing_angle;
            if (0.2617994f < fabs_asm(swing_angle)) pvars->h2F6 = -swing_sign;
        }
        if (func_0038CB00(&pvars->h332) == 0) break;
        func_L01_003B0E00((u8 *)moby, (void *)0);
        pvars->h332 = 5;
        break;
    /* Burst attack at the target: ten shots, then state 8. */
    case 7:
        if (func_L01_004561B8(moby) != 0) {
            if (moby->b43 != 0) func_003C3A10(moby, 0, 0, 8);
            pvars->h330 = 10;
            pvars->h332 = 5;
            burst_start_sound = pvars->s338;
            if (burst_start_sound == -1 || *(void **)((sound_slot = D_001A30B0 + (burst_start_sound << 7)) + 0xDC) != moby || sound_slot[0xD0] == 0)
                pvars->s338 = func_003A52A0(0, 4, moby);
        }
        if (func_L01_0040E570(&moby->v10, &pvars->v220) < 81.0f) {
            func_L01_0045BD78(moby, 0.0024f, 0.080000006f, 0.02792527f, 1.3962635f);
            if (pvars->s230 == D_001A4BE0_3AF290.x25C0) {
                func_0038CE20(&a, (u8 *)&D_001A4BE0_3AF290 + 0x110, 10.0f);
                vec_add_ab(&pvars->v220, (u8 *)&D_001A4BE0_3AF290 + 0x80, &a);
            }
        } else {
            func_L01_0045BD78(moby, 0.0024f, 0.080000006f, 0.0069813174f, 0.34906587f);
        }
        if (pvars->s348 == -1)
            func_L01_0045BD10(moby, func_0038D160(pvars->v220.x - moby->v10.x, pvars->v220.y - moby->v10.y));
        func_003C2F58(moby, 0, &a);
        f20 = func_0038DB00(func_0038D160(func_0038CF38(&pvars->v220, &a), a.z - pvars->v220.z), moby->fF4);
        f = func_0038DB00(func_0038D160(pvars->v220.x - a.x, pvars->v220.y - a.y), moby->fF8);
        pvars->f2A4 = f20;
        pvars->f2A8 = f;
        if (func_0038CB00(&pvars->h332) == 0) break;
        func_L01_003B0E00((u8 *)moby, (void *)1);
        pvars->h332 = 5;
        if (pvars->h330-- > 0) break;
        burst_stop_sound = pvars->s338;
        if (burst_stop_sound != -1 && *(void **)((sound_slot = D_001A30B0 + (burst_stop_sound << 7)) + 0xDC) == moby && sound_slot[0xD0] != 0)
            func_003A4F28(burst_stop_sound);
        pvars->s338 = -1;
        func_L01_004450F0(moby, 8, -1);
        break;
    /* Rise by 5 units over 60 frames, then restore collision. */
    case 9:
        if (func_L01_004561B8(moby) != 0) pvars->h332 = 60;
        if (func_0038CB00(&pvars->h332) != 0) {
            moby->s98 = *(s32 *)(moby->p24 + 0x10);
            pvars->h2F4 = 1;
            func_L01_004450F0(moby, 10, -1);
        } else {
            *(f32 *)((u8 *)moby + 0x18) = func_003C3BE8(pvars->f318 + 5.0f, pvars->f318, (f32)pvars->h332 / 60.0f);
        }
        break;
    case 13:
        if (func_L01_004561B8(moby) != 0) func_003A52A0(3, 0, moby);
        r = func_L01_00454370(moby, (u8 *)pvars + 0x160);
        death_sound = pvars->s338;
        if (death_sound != -1) {
            if (*(void **)((sound_slot = D_001A30B0 + (death_sound << 7)) + 0xDC) == moby && sound_slot[0xD0] != 0)
                func_003A4F28(death_sound);
            pvars->s338 = -1;
        }
        if ((r & 1) || pvars->f30 <= 0.0f) {
            func_L01_003B1128(moby);
            return;
        }
        if (r & 2) func_L01_004450F0(moby, 1, moby->b95);
        break;
    }
    if (moby->b95 != 0) func_L01_0040D338(moby, pvars->h66, &D_001DE520_sda, 1.0f);
    func_L01_003B0C60((S_0C60_O *)moby);
}
/* localdecomp:end func_L01_003AF290 */


/* localdecomp:start func_L01_003B0498 */
extern s32 D_L01_001D6694_0498;
__asm__(".extern D_L01_001D6694_0498, 16");
extern s16 D_L01_001A4DBC_0498[];
extern u8 D_L01_001E2A40[];
extern u8 *D_L01_001E001C_0498;
__asm__(".extern D_L01_001E001C_0498, 16");
extern T18 *D_L01_0021F6C0[];
extern s16 *D_L01_0021DE20[];
extern u32 D_00142BA0[];
extern u8 *D_001E001C_sda;
__asm__(".extern D_001E001C_sda, 4");
extern s32 D_001E0058_sda;
__asm__(".extern D_001E0058_sda, 4");
extern s32 func_L01_003B08A0(void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern s32 (**func_L01_0043B568(s32, s32, s32))(void *);
extern s32 func_L01_004BA800(void);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void func_L01_003B1128(void *);
extern void func_L01_0044FD88(void *, void *, s32, s32);
extern void func_L01_00456BD0(void *, s32);
extern void func_L01_00456C98(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame upkeep of the carrier: initializes it, holds it until the linked interface's flag is
   set, takes hits, follows its path's height, keeps the attached riders in place, joins the
   enemy roster and searches for a target. Returns 1 only if initialisation asks the update to
   stop. */
s32 func_L01_003B0498(O *moby) {
    P *pvars = *(P **)((u8 *)moby + 0x68);
    s32 active;
    if (moby->b20 == 0 && func_L01_003B08A0(moby) != 0) return 1;
    if (D_L01_001D6694_0498 == 2) D_L01_001A4DBC_0498[0] = 0x3C;
    if (moby->b31 != 0) {
        if (func_L01_0040E548(D_L01_001E2A40, (u8 *)moby + 0x10) < 576.0f) {
            func_L01_004472C0(moby);
            moby->b6F = 0x16;
        }
    }
    active = 1;
    if (pvars->f354 != -1) {
        s32 (**iface)(void *) = func_L01_0043B568(0xF6E, 0, 4);
        if (iface != 0) {
            u32 flag_bit = (*iface)(D_001E001C_sda + (pvars->f354 << 8));
            if ((D_00142BA0[flag_bit >> 2] & (1 << (flag_bit & 0x1F))) == 0) {
                active = 0;
            } else if (func_L01_004BA800() != 0) {
                active = 0;
            } else {
                pvars->f354 = -1;
                pvars->f2F8 = 0;
            }
        } else {
            active = 0;
        }
    }
    if (active) {
        if (func_L01_00452FB0(moby, (u8 *)pvars + 0x160, 0, 0, 0) != 0) {
            if (pvars->h66 < 5) pvars->h66 = pvars->h66 + 1;
        }
        if (pvars->b3E == 2) func_L01_003B1128(moby);
    } else {
        moby->bA8 = 0xFF;
        pvars->h198 = 0;
    }
    {
        s32 path_index = pvars->f348;
        if (path_index != -1) moby->f18 = D_L01_0021F6C0[path_index]->f18;
    }
    if (pvars->f2E0 != -1) {
        R *rider = (R *)(D_001E001C_sda + (pvars->f2E0 << 8));
        func_L01_0044FD88(moby, rider, 1, 0);
        rider->f98 = 0;
    }
    if (pvars->f2E4 != -1) {
        s32 rider_count = 0;
        s16 *member = D_L01_0021DE20[pvars->f2E4];
        while ((pvars->f2E4 & 0xFF) != 0xFF && pvars->f2E4 <= D_001E0058_sda && member != 0 && (member[-1] >= 0 || member == D_L01_0021DE20[pvars->f2E4])) {
            R *rider = (R *)(D_L01_001E001C_0498 + ((*(u16 *)member & 0x7FFF) << 8));
            if (rider == 0) break;
            if (rider->hAA == 0x16BD || rider->hAA == 0x16E4) {
                func_L01_0044FD88(moby, rider, rider_count + 2, 0);
                rider_count++;
                rider->f98 = 0;
            }
            member++;
        }
    }
    if (pvars->b5F != 0) func_L01_00456BD0(moby, 5);
    else func_L01_00456BD0(moby, 3);
    if (pvars->b5F != 0) {
        if (moby->b95 == 0) func_L01_00456C98(moby, pvars->f2C0, 0, 0, 0, 0, 3, 0, 0, 0, pvars->f2C4, 10.0f, 1.0f);
        else func_L01_00456C98(moby, pvars->f2C8, 0, 0, 0, 0, 3, 0, 0, 0, pvars->f2CC, 10.0f, 1.0f);
    } else {
        if (moby->b95 == 0) func_L01_00456C98(moby, pvars->f2C0, 0, 0, 0, 0, 1, 0, 0, 0, pvars->f2C4, 10.0f, 1.0f);
        else func_L01_00456C98(moby, pvars->f2C8, 0, 0, 0, 0, 1, 0, 0, 0, pvars->f2CC, 10.0f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L01_003B0498 */

/* localdecomp:start func_L01_003B08A0 */
typedef struct {
    u8 p0[0x10]; vu0_v4 pos; u8 p20[0x10]; u8 b30; u8 p31[0x37]; u8 *p68;
    u8 p6C[0x10]; s16 h7C; u8 p7E[0x1A]; s32 w98; s32 w9C; u8 pA0[0x50]; vu0_v4 rot;
} M_3B08A0;
typedef struct {
    u8 p0[0x30]; f32 f30; s16 h34; u8 p36[3]; u8 b39; u8 p3A[4]; u8 b3E; u8 b3F; f32 f40;
    u8 b44; u8 p45[0x13]; u8 b58; u8 p59; u8 b5A; u8 p5B[9]; u8 b64; u8 p65; s16 h66;
    u8 p68[8]; f32 f70; f32 f74; f32 f78; f32 f7C; f32 f80; u8 p84[0x18]; f32 f9C; f32 fA0;
    f32 fA4; s32 wA8; u8 pAC[0xC4]; u8 b170; u8 b171; u8 b172; u8 p173[9]; s32 w17C; s32 w180;
    u8 p184[0xC]; f32 f190; f32 f194; u8 p198[4]; f32 f19C; u8 p1A0[8]; u8 b1A8; u8 p1A9[0x2E];
    u8 b1D7; u8 b1D8; u8 b1D9; u8 b1DA; u8 b1DB; u8 p1DC[0xF4]; f32 f2D0; u8 p2D4[0x1C];
    s32 w2F0; s16 h2F4; u8 p2F6[0x1A]; vu0_v4 v310; vu0_v4 v320; u8 p330[0x14]; s32 w344;
    s32 w348; s32 w34C; s32 w350;
} P_3B08A0;
extern f32 func_00382538(void);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_004450F0(void *, s32, s32);
/* Initializes the carrier: walker, hit reaction and health settings; if it has a path it starts
   halfway between the path's first and last points, turned across it, and one with a trigger
   shape starts 5 units lower. Returns 0. */
s32 func_L01_003B08A0(void *arg) {
    M_3B08A0 *moby = arg;
    P_3B08A0 *pvars = (P_3B08A0 *)moby->p68;
    pvars->f2D0 = func_00382538();
    moby->b30 = 0x32;
    moby->h7C = 0x1F;
    pvars->b1A8 = 0xFF;
    pvars->w17C = 0;
    pvars->w180 = 0;
    pvars->f190 = 0.5f;
    pvars->b1D7 = 1;
    pvars->f194 = 0.5f;
    pvars->b171 = 2;
    pvars->b172 = 2;
    pvars->b1D8 = 2;
    pvars->b1DA = 0;
    pvars->f7C = 1.0f;
    pvars->fA4 = 1.0f;
    pvars->b170 = 0xD;
    pvars->f19C = 0.15f;
    pvars->b1D9 = 2;
    pvars->b1DB = 0xFF;
    pvars->f70 = 0.9f;
    pvars->f74 = 0.05f;
    pvars->f78 = 0.5f;
    pvars->f80 = 0.7853982f;
    pvars->fA0 = 0.34906584f;
    pvars->wA8 |= 4;
    pvars->f9C = 0.00392f;
    func_L01_0045BD78(moby, 0.0024f, 0.16000001f, 0.010053097f, 0.25132743f);
    pvars->b58 = 0x14;
    pvars->b5A = 0xE;
    if (pvars->h34 == 0) {
        pvars->h34 = 4;
        pvars->f30 = 4.0f;
    }
    if (pvars->b44 == 0) pvars->b44 = 1;
    pvars->f40 = 0.75f;
    pvars->b39 = 1;
    pvars->b3E = 3;
    pvars->b3F = 0;
    pvars->b64 = 0;
    pvars->h66 = 0;
    if (pvars->w2F0 != -1) {
        pvars->h2F4 = 0;
        moby->w98 = 0;
        moby->pos.z -= 5.0f;
    }
    if (pvars->w348 != -1) {
        vu0_v4 *path = (vu0_v4 *)D_L01_0021F6C0[pvars->w348];
        vu0_v4 up;
        vu0_v4 along;
        vu0_v4 across;
        moby->pos = path[1];
        *(vu0_q *)&up = 0;
        up.z = 1.0f;
        if (pvars->w34C == 0) vec_sub_ba(&along, &path[*(s32 *)path], &path[1]);
        else vec_sub_ab(&along, &path[1], &path[*(s32 *)path]);
        func_0038CE90(&across, &along, &up);
        moby->rot.z = func_0038D160(across.x, across.y);
        pvars->v320 = moby->rot;
        vec_sub_ab(&along, &path[1], &path[*(s32 *)path]);
        func_0038CF68(&along, &along, func_0038CEA8(&along) * 0.5f);
        vec_add_ba(&along, &path[*(s32 *)path], &along);
        moby->pos = along;
    }
    pvars->v310 = moby->pos;
    func_L01_004450F0(moby, 1, 0);
    if (pvars->w344 != -1) func_L01_004450F0(moby, 0xB, -1);
    if (pvars->w350 == 0) moby->w9C |= 0x80;
    return 0;
}
/* localdecomp:end func_L01_003B08A0 */

/* localdecomp:start func_L01_003B0BD8 */
extern void func_L01_00452310(void *m, s32 a, void *b, s32 c, s32 d, f32 x0, f32 x1, f32 x2,
                              f32 x3, f32 x4, u8 e, f32 x5, f32 x6, s32 f, s32 g);
extern void func_L01_004443E8(void *, s32, s32);
extern u8 D_L01_001D66B0[8];

/* Breaks the carrier into pieces and reports it as killed. */
void func_L01_003B0BD8(void *moby) {
    func_L01_00452310(moby, 0x1FFF, D_L01_001D66B0, 1, 25, 0.8f, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0);
    func_L01_004443E8(moby, 0, 3);
}
/* localdecomp:end func_L01_003B0BD8 */

/* localdecomp:start func_L01_003B0C60 */
extern f32 D_L01_001DE53C, D_L01_001DE540, D_L01_001DE544;
__asm__(".extern D_L01_001DE53C, 4");
__asm__(".extern D_L01_001DE540, 4");
__asm__(".extern D_L01_001DE544, 4");
extern s32 D_L01_001D6694_0C60;
__asm__(".extern D_L01_001D6694_0C60, 16");
extern void func_L01_0044E850(void *, void *, s32, f32, f32);
extern void func_L01_0044EBA0(void *, void *, void *, f32, f32, f32);
extern void func_L01_00404808(void *, void *);
extern void func_L01_003B0F18(void *);
/* Per-frame visuals of the carrier: drives its joint layer, counts frames, wobbles it and, while
   visible and active, queues its glow draw callback. */
void func_L01_003B0C60(S_0C60_O *moby) {
    u8 *pvars = moby->f68;
    func_L01_0044E850(moby, pvars + 0x240, 0, 0.0432f, 0.43200004f);
    if (moby->h96 <= 0xFFFE) moby->h96 = moby->h96 + 1;
    func_L01_0044EBA0(moby, pvars + 0x2D8, pvars + 0x2DC, D_L01_001DE544 * 0.017453292f, D_L01_001DE53C * 0.017453292f * 0.020000001f, D_L01_001DE540 * 0.017453292f * 0.020000001f);
    if (D_L01_001D6694_0C60 == 0) {
        if (moby->b31 != 0) {
            if (moby->b95 != 0) func_L01_00404808(func_L01_003B0F18, moby);
        }
    }
}
/* localdecomp:end func_L01_003B0C60 */

/* localdecomp:start func_L01_003B0D48 */
typedef struct { u8 p0[0x21]; u8 b21; } O_0D48;
typedef struct { u8 p0[0x68]; u8 *f68; u8 p6C[0x3E]; s16 hAA; } R_0D48;
extern s16 *D_L01_0021DE20[];
extern u8 *D_L01_001E001C_0D48;
__asm__(".extern D_L01_001E001C_0D48, 16");
extern s32 D_001E0058_sda;
__asm__(".extern D_001E0058_sda, 4");
/* Sets the word at pvars +0xD24 to 1 on every class 0x194C moby in the moby's group. */
void func_L01_003B0D48(O_0D48 *moby) {
    if (moby->b21 != 0xFF) {
        s16 *member = D_L01_0021DE20[moby->b21];
        while (moby->b21 != 0xFF && moby->b21 <= D_001E0058_sda && member != 0 && (member[-1] >= 0 || member == D_L01_0021DE20[moby->b21])) {
            R_0D48 *other = (R_0D48 *)(D_L01_001E001C_0D48 + ((*(u16 *)member & 0x7FFF) << 8));
            if (other == 0) break;
            if (other->hAA == 0x194C) *(s32 *)(other->f68 + 0xD24) = 1;
            member++;
        }
    }
}
/* localdecomp:end func_L01_003B0D48 */

/* localdecomp:start func_L01_003B0E00 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B0E00;
extern V4_3B0E00 D_L01_001E29C0;
extern void func_0043A778(void *, s32, void *);
extern void func_0040E620(void *dst, void *src, f32 s);
extern void func_003CCC20(void *, void *, void *, void *, f32);

/* Probably fires a shot from the carrier's gun: it starts at joint 11, nudged toward the camera,
   and heads along the line from joint 12 to joint 11 at 0.7 a frame. The second argument is
   passed through to the spawner. */
void func_L01_003B0E00(u8 *moby, void *a1) {
    V4_3B0E00 rear_joint;
    V4_3B0E00 front_joint;
    V4_3B0E00 muzzle_pos;
    V4_3B0E00 velocity;
    u8 *pvars = *(u8 **)(moby + 0x68);
    func_0043A778(moby, 12, &rear_joint);
    func_0043A778(moby, 11, &front_joint);
    vec_sub_ba(&muzzle_pos, &D_L01_001E29C0, &front_joint);
    func_0040E620(&muzzle_pos, &muzzle_pos, 0.5f);
    vec_add_ba(&muzzle_pos, &muzzle_pos, &front_joint);
    vec_sub_ab(&velocity, &front_joint, &rear_joint);
    func_0040E620(&velocity, &velocity, 0.70000005f);
    func_003CCC20(moby, &muzzle_pos, &velocity, a1, *(s32 *)(pvars + 0x354) == -1 ? (f32)pvars[0x44] : 0.0f);
}
/* localdecomp:end func_L01_003B0E00 */
