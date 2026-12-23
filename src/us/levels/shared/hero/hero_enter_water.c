#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00504FE0 (src/levels/shared/L01_004FE668.c). */
#include "common.h"
typedef struct {
    u8 pad0[152];
    float f98;
    u8 pad1[400 - 156];
    u8 sub190[16];
    float f1A0;
    u8 pad2[5172 - 420];
    s16 h1434;
    u8 pad3;
    u8 b1437;
    u8 pad4[5808 - 5176];
    s32 mode;
    u8 pad5[9716 - 5812];
    u8 b25F4;
} HeroStrafeView;
extern s32 D_L01_001DFBC0_005010B8;
#include "vu0.h"
extern s32 D_L01_001DFBC0_005010B8;
extern HeroStrafeView hero_us;
extern HeroStrafeView hero_us;
extern HeroStrafeView hero_us;
extern HeroStrafeView hero_us;
extern HeroStrafeView hero_us;
extern HeroStrafeView hero_us;
extern HeroStrafeView hero_us;
#include "vu0.h"
extern int hero_play_sound(int, int);
extern void func_L01_004FC518_005010B8(s32, s32);
extern HeroStrafeView hero_us;
extern void func_L01_004FC518_005010B8(s32 a0, s32 a1);

/* localdecomp:start func_L01_005010B8 */
typedef struct {
    u8 pad0[0x88];
    f32 feet;              /* 0x88: pos.z, the height of his feet */
    u8 pad8C[0xF8 - 0x8C];
    f32 intended_vel_z;    /* 0xF8 */
    u8 padFC[0x118 - 0xFC];
    f32 vel_z;             /* 0x118 */
    u8 pad11C[0x23C - 0x11C];
    s32 drown_counter;     /* 0x23C */
    u8 pad240[0x350 - 0x240];
    f32 surface;           /* 0x350: the water's surface under him */
    u8 pad354[0x46E - 0x354];
    u8 past_apex;          /* 0x46E: the jump is on its way down */
    u8 pad46F[0x1476 - 0x46F];
    u8 water;              /* 0x1476: water under him */
    u8 pad1477[0x25C0 - 0x1477];
    s32 body_moby;         /* 0x25C0 */
    s32 state;             /* 0x25C4 */
    s32 substate;          /* 0x25C8 */
    s32 state_type;        /* 0x25CC */
    u8 pad25D0[0x2848 - 0x25D0];
    f32 depth;             /* 0x2848: the surface less the floor */
    u8 pad284C[0x2850 - 0x284C];
    s32 health;            /* 0x2850 */
} HeroWaterEntryView;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} V_504FE0;
extern s32 D_L01_001DFBC0_005010B8; /* the frame counter */
extern f32 coll_hit_point_us_l01[]; /* the last probe's hit point */
extern void func_L01_004EB918_005010B8(V_504FE0 *from, V_504FE0 *to, s32 a2, f32 length, f32 height);
extern s32 func_003CE740(void *, void *, s32, s32, s32);
extern s32 func_003D00C0(void);
extern s32 hero_play_sound(s32 a0, s32 a1);
extern s32 func_L01_004FC518_005010B8_005003D0(s32, s32);

/* from rac2-decomp's func_L00_002C8E10 */
/* hero_enter_water: puts a hero in water into surface idle (54), or surfaces one rising under
   it; every 16 frames, a hero over ground he can't stand on under the water sinks (51). */
s32 hero_enter_water_us(void) {
    s32 gets_in;
    f32 slack;
    V_504FE0 from;
    V_504FE0 to;
    f32 length;

    if ((*(HeroWaterEntryView *)&hero_us).state == 121 || (*(HeroWaterEntryView *)&hero_us).state == 108) {
        return 0;
    }
    gets_in = 0;
    if ((*(HeroWaterEntryView *)&hero_us).water != 0) {
        if ((*(HeroWaterEntryView *)&hero_us).state_type == 17) {
            /* under water: surfaces rising within 0.4 u of the top */
            if ((*(HeroWaterEntryView *)&hero_us).substate != 1 && (*(HeroWaterEntryView *)&hero_us).vel_z > 0.0f &&
                (*(HeroWaterEntryView *)&hero_us).surface - 0.4f < (*(HeroWaterEntryView *)&hero_us).feet) {
                gets_in = 1;
            }
        } else if ((*(HeroWaterEntryView *)&hero_us).state_type != 18 && (*(HeroWaterEntryView *)&hero_us).state_type != 3) {
            /* 0.2 u of slack, or this frame's fall and 0.07 u */
            slack = 0.2f;
            if (slack < __builtin_fabsf((*(HeroWaterEntryView *)&hero_us).intended_vel_z) + 0.07f) {
                slack = __builtin_fabsf((*(HeroWaterEntryView *)&hero_us).intended_vel_z) + 0.07f;
            }
            /* falling with his feet about 0.45 u under in water over 0.8 u deep */
            if (__builtin_fabsf((*(HeroWaterEntryView *)&hero_us).surface - ((*(HeroWaterEntryView *)&hero_us).feet + 0.45f)) < slack &&
                ((*(HeroWaterEntryView *)&hero_us).state_type != 4 || (*(HeroWaterEntryView *)&hero_us).past_apex != 0) &&
                (*(HeroWaterEntryView *)&hero_us).depth > 0.8f && (*(HeroWaterEntryView *)&hero_us).vel_z < 0.0f) {
                gets_in = 1;
            }
            /* or more than 0.8 u under */
            if ((*(HeroWaterEntryView *)&hero_us).feet < (*(HeroWaterEntryView *)&hero_us).surface - 0.8f &&
                ((*(HeroWaterEntryView *)&hero_us).state_type != 4 || (*(HeroWaterEntryView *)&hero_us).past_apex != 0)) {
                gets_in = 1;
            }
        }
    }
    /* a clamp whose result nothing reads (rac2's func_L00_002C8E10 has it too, with a call) */
    slack = 0.27f;
    if (slack < __builtin_fabsf((*(HeroWaterEntryView *)&hero_us).intended_vel_z) + 0.07f) {
        slack = __builtin_fabsf((*(HeroWaterEntryView *)&hero_us).intended_vel_z) + 0.07f;
    }
    /* a water jump back down, 0.7 u under */
    if ((*(HeroWaterEntryView *)&hero_us).state == 18 && (*(HeroWaterEntryView *)&hero_us).past_apex != 0 &&
        (*(HeroWaterEntryView *)&hero_us).feet < (*(HeroWaterEntryView *)&hero_us).surface - 0.7f) {
        gets_in = 1;
    }
    if ((*(HeroWaterEntryView *)&hero_us).state_type != 17 && (*(HeroWaterEntryView *)&hero_us).state_type != 18 &&
        (*(HeroWaterEntryView *)&hero_us).state_type != 7 && (*(HeroWaterEntryView *)&hero_us).state != 18 &&
        (D_L01_001DFBC0_005010B8 & 0xF) == 0) {
        length = 4.0f;
        if (D_L01_001DFBC0_005010B8 % 63 == 0) {
            length = 16.0f;
        }
        func_L01_004EB918_005010B8(&from, &to, 0, length, 1.3f);
        if (func_003CE740(&from, &to, 2, (*(HeroWaterEntryView *)&hero_us).body_moby, 0) != 0 && func_003D00C0() == 0) {
            from.z = coll_hit_point_us_l01[2] - 0.01f;
            if (func_003CE740(&from, &to, 2, (*(HeroWaterEntryView *)&hero_us).body_moby, 0) == 0) {
                if ((*(HeroWaterEntryView *)&hero_us).state_type == 20 || (*(HeroWaterEntryView *)&hero_us).health == 0) {
                    func_L01_004FC518_005010B8(108, 1);
                } else {
                    func_L01_004FC518_005010B8(51, 1);
                }
                return 1;
            }
        }
    }
    if (gets_in != 0) {
        if ((*(HeroWaterEntryView *)&hero_us).state_type == 20 || (*(HeroWaterEntryView *)&hero_us).health == 0) {
            if (((s32 (*)(s32, s32))func_L01_004FC518_005010B8_005003D0)(108, 3) != 0) {
                (*(HeroWaterEntryView *)&hero_us).drown_counter = 70;
            }
        } else {
            func_L01_004FC518_005010B8(54, 1);
        }
        hero_play_sound(3, 0);
    }
    return gets_in;
}
/* localdecomp:end func_L01_005010B8 */
