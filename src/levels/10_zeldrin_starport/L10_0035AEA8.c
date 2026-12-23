#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L10_0035AEA8 */
typedef struct L19Thing {
    u8 pad[0xAA];
    s16 moby_class;
} L19Thing;
typedef struct L19Group {
    u8 pad0[0x44];
    s16 count;
    u8 pad1[0x1A0 - 0x46];
    L19Thing *items[1];
} L19Group;
extern L19Group D_L10_001E5F00;
extern s32 D_L10_001D6694[] __attribute__((section(".sdata")));
extern u8 D_001D5471[] __attribute__((section(".sdata")));
extern u8 D_L10_001E0720[] __attribute__((section(".sdata")));
extern f32 D_L10_001E0740[] __attribute__((section(".sdata")));
extern void func_L01_0043A430(u8 *, u32, u8 *);

/* from rac2-decomp's func_L19_0042AF70 */
void func_L10_0035AEA8(L19Thing *moby)
{
    L19Thing *actor;
    s32 i;
    /* Cutscenes only: with the flag at D_001D5471 set, hooks a joint layer scaled by 2.3 onto
       joint point 1 of each listed actor of this moby's class (probably the big head cheat). */
    if (D_L10_001D6694[0] != 2)
        return;
    if (D_001D5471[0] == 0)
        return;
    for (i = 0; i < D_L10_001E5F00.count; i++) {
        actor = D_L10_001E5F00.items[i];
        if (actor->moby_class != moby->moby_class)
            continue;
        if (D_L10_001E0720[1] != 0)
            continue;
        func_L01_0043A430((u8 *)actor, 1, D_L10_001E0720);
        D_L10_001E0740[0] = 2.3f;
        D_L10_001E0740[1] = 2.3f;
        D_L10_001E0740[2] = 2.3f;
    }
}
/* localdecomp:end func_L10_0035AEA8 */

/* localdecomp:start func_L10_0035AF90 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_35AF90;
typedef struct M34_35AF90 { u8 p0[0x31]; u8 f31; u8 p32[2]; u16 f34; } M34_35AF90;
typedef struct T_35AF90 { s16 f0; s16 f2; s32 f4; } T_35AF90;
extern s32 D_L10_001D6694_0035AF90;
__asm__(".extern D_L10_001D6694_0035AF90, 16");
extern u8 D_001D5470;
__asm__(".extern D_001D5470, 16");
extern T_35AF90 D_L10_001DF034;
__asm__(".extern D_L10_001DF034, 16");
extern u8 D_00142C38[];
extern u8 D_001A4CC0[];
extern u8 D_L10_001E86C0[];
extern u8 *D_L10_001DF298[2];
__asm__(".extern D_L10_001DF298, 16");
extern u8 *D_L10_001DF380[] __attribute__((section(".sdata")));
extern void func_003C2F58(void *, s32, void *);
extern void func_L10_0042A4D0(u8 *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L04_0046FFA0(void *, s32, f32);
extern void func_L01_0047F3B0(void *);
extern s32 func_00392B20(void *, s32);
extern s32 func_00392C78(void *);
extern s32 func_L01_004BA800(void);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_003C2880(void *);
extern s32 func_0038CAD0(void *);
extern f32 func_003824E0(f32, f32);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038CED8(f32 *);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);

/* Update for a character who, when the hero comes within 2.5 units, queues the weapon menu
   screen and popup 0x9A, hides during the cutscene that follows, then teleports the hero to a
   cuboid and is removed. It is removed at once if bit 26 of the word at D_00142C38 is set. While
   present it sometimes plays a second animation and turns two of its joints towards random
   points. */
void func_L10_0035AF90(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_35AF90 joint_position;
    V4_35AF90 look_target;
    V4_35AF90 eye_position;
    V4_35AF90 to_target;
    s32 one;
    s32 looking;
    u8 *cuboid;
    u8 *moby_table;
    f32 response_scale, damping;
    f32 look_yaw;
    f32 gain;
    f32 look_pitch;

    /* States: 0 set up, 1 waiting for the hero, 2 waiting for the cutscene to end, 7 remove this
       moby and its partner (index at pvars+0x24C). */
    func_L10_0035AEA8((void *)moby);
    func_003C2F58(moby, 2, &joint_position);
    switch (moby[0x20]) {
    case 0:
        func_L10_0042A4D0(moby);
        if (*(u32 *)D_00142C38 & 0x4000000) {
            func_L01_004450F0(moby, 7, -1);
        } else {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 1:
        if (func_L04_0046FFA0(moby, 0xA, 2.5f) != 0) {
            func_L01_0047F3B0(moby);
            if (func_00392B20(D_L10_001E86C0, 0x9A) != 0) {
                func_00392C78(D_L10_001E86C0);
                func_L01_004450F0(moby, 2, -1);
            }
        }
        break;
    case 2:
        if (D_L10_001D6694_0035AF90 == 2) {
            moby[0x31] = 0;
            ((M34_35AF90 *)moby)->f34 |= 1;
            if (D_L10_001D6694_0035AF90 == 2) {
                moby_table = D_L10_001DF298[1];
                ((M34_35AF90 *)(moby_table + *(s32 *)(pvars + 0x24C) * 256))->f34 |= 1;
                (moby_table + *(s32 *)(pvars + 0x24C) * 256)[0x31] = 0;
            }
        }
        one = 1;
        D_L10_001DF034.f4 = one;
        if (func_L01_004BA800() == 0) {
            cuboid = D_L10_001DF380[0] + (*(s32 *)(pvars + 0x248) << 7);
            func_L01_004F50C8(cuboid + 0x30, cuboid + 0x70, 0, 1);
            D_L10_001DF034.f4 = 0;
            moby[0x31] = one;
            ((M34_35AF90 *)moby)->f34 &= 0xFFFE;
            func_L01_004450F0(moby, 7, -1);
        }
        break;
    case 7:
        func_003C2880(D_L10_001DF298[1] + (*(s32 *)(pvars + 0x24C) << 8));
        func_003C2880(moby);
        return;
    }
    if (moby[0x20] != 0 && moby[0x20] != 6) {
        if (moby[0x43] == 0 && func_0038CAD0(pvars + 0x23C) != 0) {
            *(s32 *)(pvars + 0x23C) = (func_003824E0(1200.0f, 2400.0f) * 5.0f + 2.0f) / 6.0f;
            if (moby[0x43] != 1) {
                func_003C3A10(moby, 1, 0, 8);
            }
        } else if (moby[0x43] == 1 && (moby[0x60] & 2)) {
            func_003C3A10(moby, 0, 0, 8);
        }
    }
    gain = 0.019999999f;
    looking = 0;
    if (moby[0x43] == 0 && moby[0x20] != 6) {
        looking = 1;
        if (*(s32 *)(pvars + 0x234) != 0) {
            *(s32 *)(pvars + 0x234) = 0;
            *(V4_35AF90 *)(pvars + 0x220) = *(V4_35AF90 *)D_001A4CC0;
        }
        if (func_0038CAD0(pvars + 0x238) != 0) {
            *(s32 *)(pvars + 0x238) = (func_003824E0(180.0f, 300.0f) * 5.0f + 2.0f) / 6.0f;
            look_yaw = func_0038DAB8(*(f32 *)(moby + 0xF8), func_003824E0(-90.0f, 90.0f) * 0.017453292f);
            look_pitch = func_003824E0(0.0f, 30.0f) * 0.017453292f;
            func_00382760(pvars + 0x220, 6.0f, look_yaw, look_pitch);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                    : "=m"(*(V4_35AF90 *)(pvars + 0x220))
                    : "m"(*(V4_35AF90 *)(pvars + 0x220)), "m"(*(V4_35AF90 *)(moby + 0x10))
                    : "vf1", "vf2");
        }
        if (*(s32 *)(pvars + 0x234) != 0) {
            gain = 0.039999999f;
            look_target = *(V4_35AF90 *)D_001A4CC0;
        } else {
            look_target = *(V4_35AF90 *)(pvars + 0x220);
        }
    }
    damping = 0.3f;
    if (looking != 0) {
        f32 yaw, pitch;
        eye_position = *(V4_35AF90 *)(moby + 0x10);
        eye_position.z += 2.0f;
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(to_target) : "m"(look_target), "m"(eye_position) : "vf1", "vf2");
        yaw = func_0038DB00(func_0038D160(to_target.x, to_target.y), *(f32 *)(moby + 0xF8));
        pitch = -func_0038D160(func_0038CED8((f32 *)&to_target), to_target.z);
        if (1.5707964f < yaw) {
            yaw = 1.5707964f;
        } else if (yaw < -1.5707964f) {
            yaw = -1.5707964f;
        }
        if (0.5235988f < pitch) {
            pitch = 0.5235988f;
        } else if (pitch < -0.5235988f) {
            pitch = -0.5235988f;
        }
        *(f32 *)(pvars + 0x184) = pitch;
        *(f32 *)(pvars + 0x188) = yaw * 0.6f;
        *(f32 *)(pvars + 0x208) = yaw * 0.4f;
    }
    if ((&D_001D5470)[1] != 0) {
        *(f32 *)(pvars + 0x190) = 2.75f;
    }
    response_scale = 1.44f;
    func_L01_0044E850(moby, pvars + 0x120, 1, gain * response_scale, damping * response_scale);
    func_L01_0044E850(moby, pvars + 0x1A0, 0, gain * response_scale, damping * response_scale);
}
/* localdecomp:end func_L10_0035AF90 */
