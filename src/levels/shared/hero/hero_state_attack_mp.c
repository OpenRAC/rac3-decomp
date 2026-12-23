#include "common.h"

/* localdecomp:start func_L39_0064E3B0 */
#include "vu0.h"
typedef int Q_0064E3B0 __attribute__((mode(TI)));
typedef struct {
    s32 w0;
    s32 w4;
    u8 p8[0x18];
    s32 w20;
    u8 p24[8];
} T_0064E3B0;

typedef struct {
    u8 p0[0xA0];
    u8 vA0[0x18];
    f32 fB8;
    u8 pBC[0x120 - 0xBC];
    u8 v120[0x40];
    u8 v160[0x2DE - 0x160];
    s16 h2DE;
    u8 p2E0[0x10];
    s32 w2F0;
    u8 p2F4[0x469 - 0x2F4];
    u8 b469;
    u8 p46A[0x610 - 0x46A];
    f32 f610;
    u8 p614[8];
    s32 w61C;
    u8 p620[8];
    f32 f628;
    u8 p62C[0xFB0 - 0x62C];
    f32 fFB0;
    u8 pFB4[0xFC0 - 0xFB4];
    Q_0064E3B0 qFC0;
    f32 fFD0;
    u8 pFD4[0x1040 - 0xFD4];
    Q_0064E3B0 q1040;
    u8 p1050[0x1064 - 0x1050];
    u8 *w1064;
    s32 w1068;
    f32 f106C;
    u8 p1070[4];
    f32 f1074;
    u8 p1078[4];
    s16 h107C;
    u8 p107E[0x1A06 - 0x107E];
    u8 b1A06;
} S_0064E3B0;

extern T_0064E3B0 D_L39_0047A8A8[];
extern s32 D_L39_002429BC;
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038CF00(void *, void *);
extern void func_003C4138(void *, f32, f32);
extern f32 func_L39_00633C78(void *, void *, s32);
extern f32 func_0038DB00(f32, f32);
extern void func_L39_00633308(void *, s32, f32, f32, f32);
extern void func_L39_0062FCF0(void *, f32, f32, f32);
extern void func_L39_00633620(void *, f32, f32);
extern void func_L39_00633728(void *, void *);
extern void func_L39_00633670(void *, f32);
extern void func_L39_00632A20(void *, void *, void *, f32);
extern void func_L39_006384C0(void *, f32, f32, f32);

/* State handler for a melee attack step: lunges at the target with a speed that depends on the
   distance and the attack's row in the attack table, turns towards the target or stick, and
   moves the hero. */
void func_L39_0064E3B0(S_0064E3B0 *hero)
{
    T_0064E3B0 *attack;
    f32 distance;
    f32 e;
    f32 r;
    f32 reach;
    f32 range;
    f32 hi;
    f32 k;
    f32 angle;
    f32 angle_size;
    s32 turn;

    if (hero->w61C != 0 || hero->f628 < (f32)D_L39_0047A8A8[hero->h107C].w20) {
        hero->b469 = 2;
    }
    attack = &D_L39_0047A8A8[hero->h107C];
    hero->fFB0 = 0.0f;
    if (hero->w1064 != 0 && hero->w2F0 < 3) {
        distance = func_0038CF38(hero->w1064 + 0x10, hero->vA0);
        if (D_L39_002429BC != 0) {
            distance = func_0038CF00(hero->w1064 + 0x10, hero->vA0);
        }
        distance = distance - 0.5f;
        if (distance < 0.0f) {
            distance = 0.0f;
        }
        if (attack->w4 == 0) {
            reach = 0.75f;
            range = 0.800000012f;
            hi = 4.0f;
        } else if (attack->w4 == 1) {
            reach = 0.600000024f;
            range = 1.70000005f;
            hi = 4.0f;
        } else {
            reach = 1.29999995f;
            range = 1.70000005f;
            hi = 1.89999998f;
        }
        if (fabs_asm(e = distance - reach) < range + 3.0f) {
            r = e / 0.899999976f;
            if (hi < r) {
                r = hi;
            }
            if (1.0f < r) {
                hero->f1074 = r;
            }
        }
    }
    switch (attack->w4) {
    case 0:
        if (hero->f628 < 18.0f) {
            hero->fFB0 = hero->f1074 * 0.088000007f;
        }
        break;
    case 1:
        if (hero->w61C != 0 || hero->f628 < 9.0f) {
            if (8.0f < hero->f628) {
                hero->fFB0 = hero->f1074 * 0.0600000024f;
            } else if (7.0f < hero->f628) {
                hero->fFB0 = hero->f1074 * 0.0900000036f;
            } else {
                hero->fFB0 = hero->f1074 * 0.114000008f;
            }
        }
        break;
    case 2:
        if (hero->w61C != 0 || hero->f628 < 12.0f) {
            hero->fFB0 = hero->f1074 * 0.0740000084f;
        }
        break;
    }
    func_003C4138(&hero->f610, 1.0f, 0.200000003f);
    if (hero->w1068 != 0 || hero->w1064 != 0) {
        if (hero->b1A06 != 0) {
            angle = func_L39_00633C78(hero, &hero->q1040, 0);
        } else {
            angle = func_0038DB00(hero->f106C, hero->fB8);
        }
        angle_size = fabs_asm(angle);
        if (attack->w4 == 1 && 0.0f < angle) {
            hero->f610 = 1.0f / (angle_size + 1.0f);
        }
        hero->fFD0 = hero->f106C;
        hero->qFC0 = hero->q1040;
        func_L39_00633308(hero, 0, 0.0720000044f, 0.288000017f, 0.3385939f);
    } else {
        turn = 1;
        if (attack->w4 == 1 && hero->w61C == 0 && 7.0f < hero->f628) {
            turn = 0;
        }
        if (turn) {
            func_L39_0062FCF0(hero, 5.0f, 0.785398185f, 0.785398185f);
        }
    }
    func_L39_00633620(hero, 0.0148000009f, 0.0112000005f);
    if (hero->w1068 != 0) {
        if (hero->b1A06 != 0) {
            func_L39_00633728(hero, &hero->q1040);
        } else {
            func_L39_00633670(hero, hero->f106C);
        }
    } else {
        func_L39_00633670(hero, 99999.0f);
    }
    if (hero->h2DE != 0) {
        func_L39_00632A20(hero, hero->v120, hero->v160, 0.0100000007f);
    } else {
        func_L39_00632A20(hero, hero->v120, hero->v120, 0.0216000006f);
    }
    func_L39_006384C0(hero, 3.70000005f, 0.0f, 0.349999994f);
}
/* localdecomp:end func_L39_0064E3B0 */
