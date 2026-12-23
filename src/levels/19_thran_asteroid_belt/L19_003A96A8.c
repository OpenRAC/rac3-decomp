#include "common.h"

typedef struct {
    u8 pad0[68];
    s16 count;
    u8 pad46[346];
    u8 *entries[1];
} G_003A96A8;

/* localdecomp:start func_L19_003A96A8 */
extern s32 D_L19_001D66D4;
extern u8 D_001D5471;
extern G_003A96A8 D_L19_001E6440;
extern u8 D_L19_001E0BA0;
extern u8 D_L19_001E0BA1;
extern f32 D_L19_001E0BC0;
extern f32 D_L19_001E0BC4;
extern f32 D_L19_001E0BC8;
extern void func_L01_0043A430(u8 *m, s32 arg, u8 *e);

/* In phase 2 with the cheat byte D_001D5471 set (probably big heads), attaches a joint layer
   scaled 2.75 on joint 1 to a listed moby of the same class as this one, using one static layer
   record. */
void func_L19_003A96A8(u8 *moby) {
    u8 *other;
    s32 i;

    if (D_L19_001D66D4 == 2) {
        if (D_001D5471 != 0) {
            for (i = 0; i < D_L19_001E6440.count; i++) {
                other = D_L19_001E6440.entries[i];
                if (*(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA)) {
                    if (D_L19_001E0BA1 == 0) {
                        func_L01_0043A430(other, 1, &D_L19_001E0BA0);
                        D_L19_001E0BC0 = 2.75f;
                        D_L19_001E0BC4 = 2.75f;
                        D_L19_001E0BC8 = 2.75f;
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L19_003A96A8 */

/* localdecomp:start func_L19_003A9788 */
#include "vu0.h"
typedef int u128_t_3A9788 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A9788;
extern u8 D_001A4BE0[];
extern u8 D_001D5470;
extern u32 D_00142C54[];
typedef struct { s32 x0; s32 x4; } S_3A9788;
__asm__(".extern D_L19_001DF434, 16");
extern S_3A9788 D_L19_001DF434;
extern u8 *D_L19_001DF800;
extern u8 D_L19_001E8C00[];
extern void func_L19_003A96A8(u8 *);
extern void func_003C2880(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern s32 func_L04_0046FFA0(u8 *, s32, f32);
extern void func_L01_0047F3B0(void *);
extern s32 func_00392B20(void *, s32);
extern s32 func_00392C78(void *);
extern s32 func_L01_004BA800(void);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_L01_004A3610(void *, void *);
extern s32 func_0038CAD0(void *);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038CED8(void *);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);

/* hb is the hero base, passed in so that it stays one short-lived temp (retail rebuilds it as the position pointer
   minus 0x80) instead of folding into the position pointer's offsets. */
static __inline__ f32 aim_3A9788(u8 *obj, u8 *hb) {
    return func_0038DBA0(*(f32 *)(obj + 0xF8), func_0038D160(*(f32 *)(hb + 0xE0) - *(f32 *)(obj + 0x10),
                                                              *(f32 *)(hb + 0xE4) - *(f32 *)(obj + 0x14)));
}

/* Update for a character the hero can talk to: interacting opens the weapon screen, a cutscene
   wait ends with the hero and the character moved to set points, and while idle it turns its
   head to the hero or to random points. */
void func_L19_003A9788(u8 *obj) {
    u8 *pvars = *(u8 **)(obj + 0x68);
    s32 one = 1;
    s32 tracking;
    f32 spring_gain, spring_damping, spring_scale;
    f32 head_yaw, head_pitch;
    f32 random_yaw;
    f32 random_pitch;
    V4_3A9788 look_target;
    V4_3A9788 eye;
    V4_3A9788 to_target;

    func_L19_003A96A8(obj);
    switch (obj[0x20]) {
    case 0:
        if (D_00142C54[0] & 0x400000) {
            func_003C2880(obj);
            return;
        }
        if (D_00142C54[0] & 0x200000) {
            func_L01_004450F0(obj, 3, -1);
            if (obj[0x43] != 0)
                func_003C3A10(obj, 0, 0, 0);
            *(u128_t_3A9788 *)(obj + 0x10) = *(u128_t_3A9788 *)(D_L19_001DF800 + *(s32 *)(pvars + 0x128) * 0x80 + 0x30);
            *(u128_t_3A9788 *)(obj + 0xF0) = *(u128_t_3A9788 *)(D_L19_001DF800 + *(s32 *)(pvars + 0x128) * 0x80 + 0x70);
        } else {
            func_L01_004450F0(obj, 1, -1);
            if (obj[0x43] != 2)
                func_003C3A10(obj, 2, 0, 0);
        }
        break;
    case 1:
        if (func_L04_0046FFA0(obj, 0xA, 2.5f) != 0) {
            func_L01_0047F3B0(obj);
            if (!(D_00142C54[0] & 0x200000) && func_00392B20(D_L19_001E8C00, 0xB5) != 0) {
                func_00392C78(D_L19_001E8C00);
                func_L01_004450F0(obj, 2, -1);
            }
        }
        break;
    case 2:
        if (D_L19_001D66D4 == 2) {
            obj[0x31] = 0;
            *(u16 *)(obj + 0x34) |= 1;
        }
        D_L19_001DF434.x4 = one;
        if (func_L01_004BA800() == 0) {
            if (*(s32 *)(pvars + 0x124) >= 0)
                func_L01_004F50C8(D_L19_001DF800 + *(s32 *)(pvars + 0x124) * 0x80 + 0x30,
                                  D_L19_001DF800 + *(s32 *)(pvars + 0x124) * 0x80 + 0x70, 0, 1);
            func_L01_004A3610(D_001A4BE0 + 0x80, D_001A4BE0 + 0x90);
            if (obj[0x43] != 0)
                func_003C3A10(obj, 0, 0, 0);
            *(u128_t_3A9788 *)(obj + 0x10) = *(u128_t_3A9788 *)(D_L19_001DF800 + *(s32 *)(pvars + 0x128) * 0x80 + 0x30);
            *(u128_t_3A9788 *)(obj + 0xF0) = *(u128_t_3A9788 *)(D_L19_001DF800 + *(s32 *)(pvars + 0x128) * 0x80 + 0x70);
            D_L19_001DF434.x4 = 0;
            obj[0x31] = one;
            *(u16 *)(obj + 0x34) &= 0xFFFE;
            func_L01_004450F0(obj, 3, -1);
        }
        break;
    }
    if (obj[0x20] == 3) {
        if (obj[0x43] == 0 && func_0038CAD0(pvars + 0x11C) != 0) {
            *(s32 *)(pvars + 0x11C) = (s32)((func_003824E0(1200.0f, 2400.0f) * 5.0f + 2.0f) / 6.0f);
            if (obj[0x43] != 1)
                func_003C3A10(obj, 1, 0, 8);
        } else if ((obj[0x60] & 2) && obj[0x43] != 0) {
            func_003C3A10(obj, 0, 0, 8);
        }
    }
    spring_gain = 0.02f;
    spring_damping = 0.3f;
    tracking = 0;
    if (obj[0x43] == 0) {
        u8 *hero_pos = D_001A4BE0 + 0x80;
        tracking = 1;
        if (func_0038CF38(obj + 0x10, hero_pos) < 8.0f &&
            aim_3A9788(obj, hero_pos - 0x80) < 1.5707964f &&
            (D_00142C54[0] & 0x200000)) {
            if (0.01f < func_0038CEA8(D_001A4BE0 + 0x110))
                *(s32 *)(pvars + 0x114) = 0x64;
            else
                func_0038CAD0(pvars + 0x114);
        } else if (*(s32 *)(pvars + 0x114) != 0) {
            *(s32 *)(pvars + 0x114) = 0;
            *(u128_t_3A9788 *)(pvars + 0x100) = *(u128_t_3A9788 *)(D_001A4BE0 + 0xE0);
        }
        if (func_0038CAD0(pvars + 0x118) != 0) {
            *(s32 *)(pvars + 0x118) = (s32)((func_003824E0(180.0f, 300.0f) * 5.0f + 2.0f) / 6.0f);
            random_yaw = func_0038DAB8(*(f32 *)(obj + 0xF8), func_003824E0(-90.0f, 90.0f) * 0.017453292f);
            random_pitch = func_003824E0(0.0f, 30.0f) * 0.017453292f;
            func_00382760(pvars + 0x100, 6.0f, random_yaw, random_pitch);
            {
                vu0_q qa, qb, qr;
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(pvars + 0x100)));
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(obj + 0x10)));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
                __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(pvars + 0x100)) : "j"(qr));
            }
        }
        if (*(s32 *)(pvars + 0x114) != 0) {
            spring_gain = 0.04f;
            spring_damping = 0.3f;
            look_target = *(V4_3A9788 *)(D_001A4BE0 + 0xE0);
        } else {
            look_target = *(V4_3A9788 *)(pvars + 0x100);
        }
    }
    if (tracking) {
        eye = *(V4_3A9788 *)(obj + 0x10);
        eye.z = eye.z + 2.0f;
        vec_sub_ab(&to_target, &look_target, &eye);
        head_yaw = func_0038DB00(func_0038D160(to_target.x, to_target.y), *(f32 *)(obj + 0xF8));
        head_pitch = -func_0038D160(func_0038CED8(&to_target), to_target.z);
        if (1.5707964f < head_yaw)
            head_yaw = 1.5707964f;
        else if (head_yaw < -1.5707964f)
            head_yaw = -1.5707964f;
        if (0.5235988f < head_pitch)
            head_pitch = 0.5235988f;
        else if (head_pitch < -0.5235988f)
            head_pitch = -0.5235988f;
        *(f32 *)(pvars + 0xE4) = head_pitch;
        *(f32 *)(pvars + 0xE8) = head_yaw * 0.6f;
        *(f32 *)(pvars + 0x68) = head_yaw * 0.4f;
    }
    if ((&D_001D5470)[1] != 0)
        *(f32 *)(pvars + 0x70) = 2.75f;
    if (obj[0x20] != 3)
        *(f32 *)(pvars + 0xE4) = 0.2f;
    spring_scale = 1.44f;
    func_L01_0044E850(obj, pvars, 1, spring_gain * spring_scale, spring_damping * spring_scale);
    func_L01_0044E850(obj, pvars + 0x80, 0, spring_gain * spring_scale, spring_damping * spring_scale);
}
/* localdecomp:end func_L19_003A9788 */
