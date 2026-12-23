#include "common.h"

/* localdecomp:start func_L04_003BFB80 */
typedef int Q_3BFB80 __attribute__((mode(TI)));
typedef union { u8 b[0x200]; u16 h[0x100]; s32 i[0x80]; f32 f[0x80]; void *p[0x80]; Q_3BFB80 q[0x20]; } O_3BFB80;
typedef union { f32 f[4]; Q_3BFB80 q; } V_3BFB80;
extern s32 D_00142C28[];
extern u8 D_001426E0[];
extern u8 D_001D5470[8];
__asm__(".extern D_001D5470, 16");
extern u8 D_L04_001E9340[];
extern s32 D_L04_001D6694;
__asm__(".extern D_L04_001D6694, 4");
extern s32 D_L04_001DFB30[2];
__asm__(".extern D_L04_001DFB30, 16");
extern u8 *D_L04_001DFD98[2];
__asm__(".extern D_L04_001DFD98, 16");
extern u8 D_001A4C60[];
extern Q_3BFB80 D_001A4CC0[];
extern u8 D_L04_001E2840[];
extern void func_003C2880(void *);
extern s32 func_L04_0046FFA0(void *, s32, f32);
extern void func_L01_0047F3B0(void *);
extern s32 func_00392B20(void *, s32);
extern s32 func_00392C78(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004BA800(void);
extern void func_L01_0043B510(void *);
extern void func_L01_0041A5B0(s32, s32);
extern void func_L01_0044FC48(s32, s32);
extern void func_L01_0044CCC8(s32);
extern void func_0039EF28(void);
extern void func_L01_00456230(void *, s32);
extern void *func_L01_0043B548(s32, s32);
extern void func_L01_004A3610(void *, void *);
extern s32 func_0038CAD0(s32 *);
extern f32 func_003824E0(f32, f32);
extern void func_003C3A10(void *, s32, s32, s32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038CED8(void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);

/* Update of a character who watches the hero. Walking up to him queues a popup; after the
   cutscene he sets a progress flag, shows a help message, hands over item 0x1F (probably) and
   saves. Meanwhile he fidgets, and his upper body and head turn towards the hero when he is near
   and in front, or towards random points. */
void func_L04_003BFB80(O_3BFB80 *moby) {
    V_3BFB80 look_target, eyes, to_target;
    O_3BFB80 *pvars = moby->p[0x68/4];
    s32 look;
    f32 gain;
    f32 damping;
    f32 yaw, pitch, look_yaw;
    switch (moby->b[0x20]) {
    case 0:
        if (D_00142C28[0] & 0x200) {
            func_003C2880(moby);
            return;
        }
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_L04_0046FFA0(moby, 10, 2.5f)) {
            func_L01_0047F3B0(moby);
            if (func_00392B20(D_L04_001E9340, 0x89)) {
                D_001426E0[17] = 1;
                D_001426E0[10] = 1;
                func_00392C78(D_L04_001E9340);
                func_L01_004450F0(moby, 2, -1);
            }
        }
        break;
    case 2:
        if (D_L04_001D6694 == 2) {
            moby->b[0x31] = 0;
            moby->h[0x34/2] |= 1;
        }
        D_L04_001DFB30[2] = 1;
        if (!func_L01_004BA800()) {
            func_L01_0043B510(pvars->p[0x124/4]);
            func_L01_0041A5B0(0xC9B, 0x5E);
            func_L01_0044FC48(0x1F, 0);
            func_L01_0044CCC8(0x1F);
            func_0039EF28();
            func_L01_00456230(D_L04_001DFD98[1] + (pvars->i[0x128/4] << 8), 1);
            ((s32 (*)(s32))((O_3BFB80 *)func_L01_0043B548(0x19E1, 0x6C))->p[0x68/4])(10);
            func_L01_004A3610(D_001A4C60, D_001A4C60 + 0x10);
            D_L04_001DFB30[2] = 0;
            moby->b[0x31] = 1;
            moby->h[0x34/2] &= 0xFFFE;
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    }
    if (moby->b[0x20] != 0) {
        if (moby->b[0x43] == 5 && func_0038CAD0(&pvars->i[0x11C/4])) {
            pvars->i[0x11C/4] = (func_003824E0(1200.0f, 2400.0f) * 5.0f + 2.0f) / 6.0f;
            if (moby->b[0x43] != 5) func_003C3A10(moby, 5, 0, 8);
        } else if ((moby->b[0x60] & 2) && moby->b[0x43] != 5) {
            func_003C3A10(moby, 5, 0, 8);
        }
    }
    gain = 0.02f;
    damping = 0.3f;
    look = 0;
    if (moby->b[0x43] == 0) {
        look = 1;
        if (func_0038CF38(&moby->q[1], D_001A4C60) < 8.0f &&
            func_0038DBA0(moby->f[0xF8/4], func_0038D160(((O_3BFB80 *)(D_001A4C60 - 0x80))->f[0xE0/4] - moby->f[0x10/4], ((O_3BFB80 *)(D_001A4C60 - 0x80))->f[0xE4/4] - moby->f[0x14/4])) < 1.5707964f) {
            if (func_0038CEA8(D_001A4C60 + 0x90) > 0.01f) pvars->i[0x114/4] = 100;
            else func_0038CAD0(&pvars->i[0x114/4]);
        } else if (pvars->i[0x114/4]) {
            pvars->i[0x114/4] = 0;
            pvars->q[0x100/16] = D_001A4CC0[0];
        }
        if (func_0038CAD0(&pvars->i[0x118/4])) {
            pvars->i[0x118/4] = (func_003824E0(180.0f, 300.0f) * 5.0f + 2.0f) / 6.0f;
            yaw = func_0038DAB8(moby->f[0xF8/4], func_003824E0(-90.0f, 90.0f) * 0.017453292f);
            pitch = func_003824E0(0.0f, 30.0f);
            func_00382760(&pvars->q[0x100/16], 6.0f, yaw, pitch * 0.017453292f);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                    : "=m"(pvars->q[0x100/16]) : "m"(pvars->q[0x100/16]), "m"(moby->q[1]) : "vf1", "vf2");
        }
        if (pvars->i[0x114/4]) {
            gain = 0.04f;
            damping = 0.3f;
            look_target.q = D_001A4CC0[0];
        } else look_target.q = pvars->q[0x100/16];
    }
    if (look) {
        eyes.q = moby->q[1];
        eyes.f[2] += 2.0f;
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(to_target) : "m"(look_target), "m"(eyes) : "vf1", "vf2");
        look_yaw = func_0038DB00(func_0038D160(to_target.f[0], to_target.f[1]), moby->f[0xF8/4]);
        pitch = -func_0038D160(func_0038CED8(&to_target), to_target.f[2]);
        if (look_yaw > 1.5707964f) look_yaw = 1.5707964f;
        else if (look_yaw < -1.5707964f) look_yaw = -1.5707964f;
        if (pitch > 0.5235988f) pitch = 0.5235988f;
        else if (pitch < -0.5235988f) pitch = -0.5235988f;
        pvars->f[0x64/4] = pitch;
        pvars->f[0x68/4] = look_yaw * 0.6f;
        pvars->f[0xE8/4] = look_yaw * 0.4f;
    }
    if (moby->b[0x31] && func_L01_0040E548(D_L04_001E2840, &moby->q[1]) < 576.0f) {
        func_L01_004472C0(moby);
        moby->b[0x6F] = 22;
    }
    if (D_001D5470[1]) pvars->f[0x70/4] = 2.75f;
    func_L01_0044E850(moby, pvars, 0, gain * 1.44f, damping * 1.44f);
    func_L01_0044E850(moby, (u8 *)pvars + 0x80, 1, gain * 1.44f, damping * 1.44f);
}
/* localdecomp:end func_L04_003BFB80 */
