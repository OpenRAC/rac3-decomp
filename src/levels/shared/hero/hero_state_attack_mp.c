#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0064E3B0 */
#include "vu0.h"
typedef int Q_0064E3B0 __attribute__((mode(TI)));
typedef struct {
    s32 w0;
    s32 w4;
    u8 p8[0x18];
    s32 w20;
    u8 p24[8];
} HeroAttackRow;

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
} HeroAttackView;

extern HeroAttackRow hero_attack_table[];
extern s32 non_flat_gravity_mp;
extern f32 vec_distance_xy(void *, void *);
extern f32 vec_distance(void *, void *);
extern void approach_float(void *, f32, f32);
extern f32 hero_local_heading_mp(void *, void *, s32);
extern f32 angle_sub(f32, f32);
extern void hero_turn_towards_mp(void *, s32, f32, f32, f32);
extern void hero_auto_aim_mp(void *, f32, f32, f32);
extern void hero_approach_speed_mp(void *, f32, f32);
extern void hero_set_velocity_along_mp(void *, void *);
extern void hero_set_velocity_mp(void *, f32);
extern void hero_apply_gravity_mp(void *, void *, void *, f32);
extern void hero_stop_at_ledge_mp(void *, f32, f32, f32);

/* State handler for a melee attack step: lunges at the target with a speed that depends on the
   distance and the attack's row in the attack table, turns towards the target or stick, and
   moves the hero. */
void hero_state_attack_mp(HeroAttackView *ratchet)
{
    HeroAttackRow *attack;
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

    if (ratchet->w61C != 0 || ratchet->f628 < (f32)hero_attack_table[ratchet->h107C].w20) {
        ratchet->b469 = 2;
    }
    attack = &hero_attack_table[ratchet->h107C];
    ratchet->fFB0 = 0.0f;
    if (ratchet->w1064 != 0 && ratchet->w2F0 < 3) {
        distance = vec_distance_xy(ratchet->w1064 + 0x10, ratchet->vA0);
        if (non_flat_gravity_mp != 0) {
            distance = vec_distance(ratchet->w1064 + 0x10, ratchet->vA0);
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
                ratchet->f1074 = r;
            }
        }
    }
    switch (attack->w4) {
    case 0:
        if (ratchet->f628 < 18.0f) {
            ratchet->fFB0 = ratchet->f1074 * 0.088000007f;
        }
        break;
    case 1:
        if (ratchet->w61C != 0 || ratchet->f628 < 9.0f) {
            if (8.0f < ratchet->f628) {
                ratchet->fFB0 = ratchet->f1074 * 0.0600000024f;
            } else if (7.0f < ratchet->f628) {
                ratchet->fFB0 = ratchet->f1074 * 0.0900000036f;
            } else {
                ratchet->fFB0 = ratchet->f1074 * 0.114000008f;
            }
        }
        break;
    case 2:
        if (ratchet->w61C != 0 || ratchet->f628 < 12.0f) {
            ratchet->fFB0 = ratchet->f1074 * 0.0740000084f;
        }
        break;
    }
    approach_float(&ratchet->f610, 1.0f, 0.200000003f);
    if (ratchet->w1068 != 0 || ratchet->w1064 != 0) {
        if (ratchet->b1A06 != 0) {
            angle = hero_local_heading_mp(ratchet, &ratchet->q1040, 0);
        } else {
            angle = angle_sub(ratchet->f106C, ratchet->fB8);
        }
        angle_size = fabs_asm(angle);
        if (attack->w4 == 1 && 0.0f < angle) {
            ratchet->f610 = 1.0f / (angle_size + 1.0f);
        }
        ratchet->fFD0 = ratchet->f106C;
        ratchet->qFC0 = ratchet->q1040;
        hero_turn_towards_mp(ratchet, 0, 0.0720000044f, 0.288000017f, 0.3385939f);
    } else {
        turn = 1;
        if (attack->w4 == 1 && ratchet->w61C == 0 && 7.0f < ratchet->f628) {
            turn = 0;
        }
        if (turn) {
            hero_auto_aim_mp(ratchet, 5.0f, 0.785398185f, 0.785398185f);
        }
    }
    hero_approach_speed_mp(ratchet, 0.0148000009f, 0.0112000005f);
    if (ratchet->w1068 != 0) {
        if (ratchet->b1A06 != 0) {
            hero_set_velocity_along_mp(ratchet, &ratchet->q1040);
        } else {
            hero_set_velocity_mp(ratchet, ratchet->f106C);
        }
    } else {
        hero_set_velocity_mp(ratchet, 99999.0f);
    }
    if (ratchet->h2DE != 0) {
        hero_apply_gravity_mp(ratchet, ratchet->v120, ratchet->v160, 0.0100000007f);
    } else {
        hero_apply_gravity_mp(ratchet, ratchet->v120, ratchet->v120, 0.0216000006f);
    }
    hero_stop_at_ledge_mp(ratchet, 3.70000005f, 0.0f, 0.349999994f);
}
/* localdecomp:end func_L39_0064E3B0 */
