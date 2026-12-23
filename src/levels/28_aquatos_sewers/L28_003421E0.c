#include "common.h"

/* declared by functions of L28_003420C0.c, which this file was cut from */
extern s32 D_L28_001DCF18;

/* localdecomp:start func_L28_003421E0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003421E0;
__asm__(".extern D_L28_001DCF18, 4");
__asm__(".extern D_L28_001D6694, 16");
__asm__(".extern D_L28_001DE840, 16");
__asm__(".extern D_L28_001DEA34, 16");
__asm__(".extern D_L28_001DED80, 16");
__asm__(".extern D_001D52FC, 16");
__asm__(".extern D_001D5470, 16");
extern s32 D_L28_001D6694;
extern s32 D_L28_001DE840;
typedef struct { s16 f34; s16 f36; s32 f38; } S_003421E0;
extern S_003421E0 D_L28_001DEA34;
extern u8 *D_L28_001DED80;
extern u8 *D_001D52FC;
typedef struct { u8 f0; u8 f1; } S2_003421E0;
extern S2_003421E0 D_001D5470;
extern u8 D_00142715[];
extern u8 D_00142716[];
extern s16 D_001426A2[];
extern u8 D_00142660[];
extern u8 D_001426E0[];
extern u32 D_00142BA0[];
extern u8 D_001A4C60[];
extern u8 D_001A4CC0[];
extern u8 D_L28_001E8040[];
extern u8 D_L28_001E1540[];
extern s32 func_0038CAD0(void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CED8(void *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_L01_0040E548(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern s32 func_00392B20(void *, s32);
extern s32 func_00392C78(void *);
extern s32 func_L01_0041A4F0(void);
extern s32 func_00382380(void *, s32, s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L10_0042A4D0(void *);
extern void func_L01_004472C0(void *);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);
extern s32 func_L01_004561B8(void *);
extern void func_L01_00459C50(s32);
extern void func_L28_00428400(s32, ...);
extern s32 func_L04_0046FFA0(u8 *, s32, f32);
extern void func_L01_0047F3B0(void *);
extern void func_003E54E0(s32);
extern void func_L01_004A3610(u8 *, u8 *);
extern s32 func_L01_004AAC98(s32, s32, void *, s32);
extern s32 func_L01_004BA800(void);
extern void func_L01_004F50C8(void *, void *, s32, s32);
/* Update of the character who buys sewer crystals: greets the hero, tells him how many are left,
   and buys all he carries for 2000 bolts each (10 times that with the flag at D_00142660+0x32)
   on a Triangle press. Also handles its idle animation and where its head looks. */
void func_L28_003421E0(u8 *moby) {
    u8 *pvars;
    u8 *bolt_data;
    s32 price_scale;
    s32 price;
    u8 *hero_base;
    s32 sold;
    s32 track_look;
    s16 crystals;
    f32 spring_gain;
    f32 spring_damping;
    f32 yaw;
    f32 pitch;
    f32 spring_scale;
    V_003421E0 look_point;
    V_003421E0 head_pos;
    V_003421E0 to_look;

    pvars = *(u8 **)(moby + 0x68);
    if (D_L28_001D6694 == 6) {
        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) |= 1;
        *(f32 *)(moby + 0xF4) = -3.1415927f;
    } else {
        moby[0x31] = 1;
        *(u16 *)(moby + 0x34) &= ~1;
        *(f32 *)(moby + 0xF4) = 0.0f;
    }
    if (D_L28_001DE840 == 5) {
        func_L28_003420C0();
    }
    /* States: 0 set up, 1 wait for the first visit, 2 popup and hero placement, 6 nothing to
       sell, 7 offer to buy, 8 sale made. */
    switch (moby[0x20]) {
    case 0:
        func_L28_003420C0();
        func_L10_0042A4D0(moby);
        if (D_00142715[0] != 0) {
            if (D_001426A2[0] <= 0) {
                func_L01_004450F0(moby, 6, -1);
            } else {
                func_L01_004450F0(moby, 7, -1);
            }
        } else {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 1:
        if (func_00382380(D_001A4C60, *(s32 *)(pvars + 0x128), 0) == 0) break;
        if (func_L04_0046FFA0(moby, 10, 1000.0f) == 0) break;
        func_L01_0047F3B0(moby);
        if (func_00392B20(D_L28_001E8040, 0xCA) == 0) break;
        D_00142715[0] = 1;
        func_00392C78(D_L28_001E8040);
        func_L01_004450F0(moby, 2, -1);
        break;
    case 2:
        if (D_L28_001D6694 == 2) {
            moby[0x31] = 0;
            *(u16 *)(moby + 0x34) |= 1;
        }
        D_L28_001DEA34.f38 = 1;
        if (func_L01_004BA800() != 0) break;
        func_L01_004F50C8(D_L28_001DED80 + *(s32 *)(pvars + 0x130) * 0x80 + 0x30,
                          D_L28_001DED80 + *(s32 *)(pvars + 0x130) * 0x80 + 0x70, 0, 1);
        D_L28_001DEA34.f38 = 0;
        moby[0x31] = 1;
        *(u16 *)(moby + 0x34) &= ~1;
        if (D_001426A2[0] <= 0) {
            func_L01_004450F0(moby, 6, -1);
        } else {
            func_L01_004450F0(moby, 7, -1);
        }
        break;
    case 6:
        if (D_001426A2[0] > 0) {
            func_L01_004450F0(moby, 7, -1);
            break;
        }
        if (func_00382380(D_001A4C60, *(s32 *)(pvars + 0x12C), 0) == 0) break;
        if (func_L04_0046FFA0(moby, 10, 1000.0f) == 0) break;
        if (D_L28_001DCF18 == 0) {
            func_L28_00428400(0xC56, 0, -1);
            D_00142716[0] = 1;
        } else {
            func_L28_00428400(0xC56, D_L28_001DCF18, -1);
        }
        func_L01_0047F3B0(moby);
        break;
    case 7:
        bolt_data = D_00142660;
        if (*(s16 *)(bolt_data + 0x42) <= 0) {
            func_L01_004450F0(moby, 6, -1);
            break;
        }
        price_scale = 1;
        if (bolt_data[0x32] != 0) {
            price_scale = 10;
        }
        if (func_00382380(D_001A4C60, *(s32 *)(pvars + 0x12C), 0) == 0) break;
        if (func_L04_0046FFA0(moby, 10, 1000.0f) == 0) break;
        if (func_L01_0041A4F0() != 0) {
            crystals = *(s16 *)(bolt_data + 0x42);
            if (crystals < 2) { price = 2000; price *= price_scale; func_L28_00428400(0x1949, crystals, crystals * price, -1); } else { price = 2000; price *= price_scale; func_L28_00428400(0xBF3, crystals, crystals * price, -1); }
        } else {
            crystals = *(s16 *)(bolt_data + 0x42);
            if (crystals >= 2) { price = 2000; price *= price_scale; func_L28_00428400(0xBF3, crystals, crystals * price, -1); } else { price = 2000; price *= price_scale; func_L28_00428400(0x1949, crystals, crystals * price, -1); }
        }
        func_L01_0047F3B0(moby);
        if ((*(s32 *)(D_001D52FC + 0x1A4) & 0x10) == 0) break;
        if (func_L28_003420C0() <= 0) {
            func_L01_00459C50(0x18);
        }
        price = 2000; price *= price_scale;
        *(s32 *)D_00142660 += *(s16 *)(D_00142660 + 0x42) * price;
        func_L01_004AAC98(0, 0, moby, func_00382498(0xD, 0x11));
        sold = *(u8 *)(D_00142660 + 0x42);
        *(s16 *)(D_00142660 + 0x42) = 0;
        D_001426E0[0x7E] += sold;
        func_003E54E0(0x96);
        func_L01_004450F0(moby, 8, -1);
        if ((D_00142BA0[0xCC / 4] & 0x1000) == 0 && func_00392B20(D_L28_001E8040, 0xCC) != 0) {
            func_00392C78(D_L28_001E8040);
            func_L01_004450F0(moby, 2, -1);
        }
        if (D_L28_001DCF18 != 0) break;
        if (D_00142BA0[0xC8 / 4] & 0x800) break;
        if (func_00392B20(D_L28_001E8040, 0xCB) == 0) break;
        func_00392C78(D_L28_001E8040);
        func_L01_004450F0(moby, 2, -1);
        break;
    case 8:
        if (func_L01_004561B8(moby) != 0) {
            func_L01_004A3610(D_001A4C60, D_001A4C60 + 0x10);
        }
        if (++*(u16 *)(moby + 0x96) > 0x7FF8) {
            *(u16 *)(moby + 0x96) = 0x7FF8;
        }
        if (*(u16 *)(moby + 0x96) >= 0x22 && *(u16 *)(moby + 0x96) <= 0x4A && *(u16 *)(moby + 0x96) % 3 == 0) {
            func_L01_004AAC98(0, 0, moby, func_00382498(0xD, 0x11));
        }
        if (func_L04_0046FFA0(moby, 10, 2.5f) != 0) {
            func_L28_00428400(0xC56, D_L28_001DCF18, -1);
        } else {
            func_L01_004450F0(moby, 6, -1);
        }
        break;
    }

    if (moby[0x20] != 0) {
        if (moby[0x43] == 0 && func_0038CAD0(pvars + 0x11C) != 0) {
            *(s32 *)(pvars + 0x11C) = (func_003824E0(1200.0f, 2400.0f) * 5.0f + 2.0f) / 6.0f;
            if (moby[0x43] != 1) {
                func_003C3A10(moby, 1, 0, 8);
            }
        } else if ((moby[0x60] & 2) && moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, 8);
        }
    }

    /* Head tracking: watch the hero while he is close and in front, otherwise glance at random
       points. */
    spring_gain = 0.02f;
    spring_damping = 0.3f;
    track_look = 0;
    if (moby[0x43] == 0) {
        track_look = 1;
        if (func_0038CF38(moby + 0x10, D_001A4C60) < 8.0f
            && (hero_base = D_001A4C60 - 0x80, func_0038DBA0(*(f32 *)(moby + 0xF8),
                             func_0038D160(*(f32 *)(hero_base + 0xE0) - *(f32 *)(moby + 0x10),
                                           *(f32 *)(hero_base + 0xE4) - *(f32 *)(moby + 0x14)))) < 1.5707964f) {
            if (0.01f < func_0038CEA8(D_001A4C60 + 0x90)) {
                *(s32 *)(pvars + 0x114) = 100;
            } else {
                func_0038CAD0(pvars + 0x114);
            }
        } else if (*(s32 *)(pvars + 0x114) != 0) {
            *(s32 *)(pvars + 0x114) = 0;
            *(V_003421E0 *)(pvars + 0x100) = *(V_003421E0 *)D_001A4CC0;
        }
        if (func_0038CAD0(pvars + 0x118) != 0) {
            f32 r = 6.0f;
            f32 deg_to_rad = 0.017453292f;
            f32 glance_yaw;
            f32 glance_pitch;
            *(s32 *)(pvars + 0x118) = (func_003824E0(180.0f, 300.0f) * 5.0f + 2.0f) / r;
            glance_yaw = func_0038DAB8(*(f32 *)(moby + 0xF8), func_003824E0(-90.0f, 90.0f) * deg_to_rad);
            glance_pitch = func_003824E0(0.0f, 30.0f) * deg_to_rad;
            func_00382760(pvars + 0x100, r, glance_yaw, glance_pitch);
            vec_add_ab(pvars + 0x100, pvars + 0x100, moby + 0x10);
        }
        if (*(s32 *)(pvars + 0x114) != 0) {
            spring_gain = 0.04f;
            spring_damping = 0.3f;
            look_point = *(V_003421E0 *)D_001A4CC0;
        } else {
            look_point = *(V_003421E0 *)(pvars + 0x100);
        }
    }
    if (track_look) {
        head_pos = *(V_003421E0 *)(moby + 0x10);
        head_pos.z += 2.0f;
        vec_sub_ab(&to_look, &look_point, &head_pos);
        yaw = func_0038DB00(func_0038D160(to_look.x, to_look.y), *(f32 *)(moby + 0xF8));
        pitch = -func_0038D160(func_0038CED8(&to_look), to_look.z);
        if (yaw > 1.5707964f) {
            yaw = 1.5707964f;
        } else if (yaw < -1.5707964f) {
            yaw = -1.5707964f;
        }
        if (pitch > 0.5235988f) {
            pitch = 0.5235988f;
        } else if (pitch < -0.5235988f) {
            pitch = -0.5235988f;
        }
        *(f32 *)(pvars + 0x64) = pitch;
        *(f32 *)(pvars + 0x68) = yaw * 0.6f;
        *(f32 *)(pvars + 0xE8) = yaw * 0.4f;
    }
    if (D_001D5470.f1 != 0) {
        *(f32 *)(pvars + 0x70) = 2.75f;
    }
    spring_scale = 1.44f;
    func_L01_0044E850(moby, pvars, 0, spring_gain * spring_scale, spring_damping * spring_scale);
    func_L01_0044E850(moby, pvars + 0x80, 1, spring_gain * spring_scale, spring_damping * spring_scale);
    if (moby[0x31] != 0 && func_L01_0040E548(D_L28_001E1540, moby + 0x10) < 1024.0f) {
        func_L01_004472C0(moby);
        moby[0x6F] = 30;
    }
}
/* localdecomp:end func_L28_003421E0 */
