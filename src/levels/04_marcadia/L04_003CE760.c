#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_003CE760 */
extern void func_003C3A10(u8 *, s32, s32, s32);

/* Blends the ranger's legs to a sequence, and the torso with them, unless the legs already play
   it. */
void func_L04_003CE760(u8 *moby, s32 sequence, s32 keyframe, s32 ticks) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby[67] != sequence) {
        func_003C3A10(moby, sequence, keyframe, ticks);
        func_003C3A10(*(u8 **)(pvars + 0x300), sequence, keyframe, ticks);
    }
}
/* localdecomp:end func_L04_003CE760 */

/* localdecomp:start func_L04_003CE7C8 */
typedef struct { u8 pad[0x50]; f32 f50; u8 pad2[0x9C]; } T_3CE7C8;
__asm__(".extern D_L04_001DFD9C, 4");
extern u8 *D_L04_001DFD9C;
extern s32 D_L04_001DF940;
extern u8 D_001425C0[];
extern T_3CE7C8 D_L04_002C5F40[];
extern u8 D_001A4C60[];
extern void func_L01_0044ABD0(void *, void *);
extern u8 *func_L01_00447490(void *, s32, s32);
extern s32 func_0038CB00(void *);
extern f32 func_L01_004474E8(void *, void *);
extern void func_L01_00455E18(void *, void *, void *);
extern f32 func_L01_004510F8(void *, void *, s32);
extern void func_L01_00451048(void *, void *, void *, s32, f32);
extern void func_0038CE20(f32 *, void *, f32);
extern s32 func_L04_003CEC40(void *, void *, void *, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* Takes a pending hit on an enemy: scales and applies the damage to its health, picks a reaction
   level (1 light to 3 heavy, 4 dead; 6 replaces 1 to 3 when force_heavy is set), and unless the
   reaction is suppressed applies the knockback and switches to the reaction state. Returns the
   level, or 0 for no reaction. */
s32 func_L04_003CE7C8(u8 *moby, u8 *react, s32 force_heavy) {
    s32 level = 0;
    u8 *pvars;
    u8 *damage_record;
    u8 *bangles;
    u8 *queued_hit;
    f32 damage;
    f32 raw_damage;
    f32 heavy_damage;
    s32 repeat_frames;
    f32 push[4];

    if (!(*(u16 *)(moby + 0x34) & 0x20)) {
        return 0;
    }
    pvars = *(u8 **)(moby + 0x68);
    damage_record = *(u8 **)pvars;
    bangles = *(u8 **)(pvars + 0x20);
    if (react == 0) {
        return 0;
    }
    if (damage_record == 0) {
        return 0;
    }
    func_L01_0044ABD0(moby, react);
    raw_damage = 0.0f;
    queued_hit = func_L01_00447490(moby, 1, 0);
    if (func_0038CB00(damage_record + 6) == 0) {
        queued_hit = 0;
    }
    if (queued_hit != 0) {
        raw_damage = *(f32 *)(queued_hit + 0x2C);
        if (*(f32 *)(react + 0xA8) != 0.0f && *(u8 **)(queued_hit + 0x20) != 0
            && *(s16 *)(moby + 0xAA) == *(s16 *)(*(u8 **)(queued_hit + 0x20) + 0xAA)) {
            *(f32 *)(queued_hit + 0x2C) = raw_damage * *(f32 *)(react + 0xA8);
        }
        if (force_heavy != 0) {
            *(f32 *)(queued_hit + 0x2C) = *(f32 *)(queued_hit + 0x2C) * *(f32 *)(react + 0xAC);
        }
    }
    damage = func_L01_004474E8(moby, queued_hit);
    moby[0xA8] = 0xFF;
    *(f32 *)damage_record = *(f32 *)damage_record - damage;
    if (bangles != 0) {
        func_L01_00455E18(moby, bangles, damage_record);
    }
    if (damage == 0.0f) {
        return 0;
    }
    *(s16 *)(react + 0x70) = -1;
    if (queued_hit != 0 && *(u8 **)(queued_hit + 0x20) != 0) {
        *(s16 *)(react + 0x70) = (*(u8 **)(queued_hit + 0x20) - D_L04_001DFD9C) >> 8;
    }
    {
        s32 ix = damage_record[0x17];
        f32 k = ((T_3CE7C8 *)(D_001425C0[ix] * 0xF0 + (u8 *)D_L04_002C5F40))->f50;
        repeat_frames = 300;
        heavy_damage = (f32)*(s16 *)(damage_record + 4) * *(f32 *)(react + 0x58);
        if (heavy_damage <= damage * k) {
            repeat_frames = 90;
        }
    }
    if (react[0x77] == 0 && (repeat_frames * 5 + 2) / 6 < abs_asm(D_L04_001DF940 - *(s32 *)(react + 0x44)) && damage < heavy_damage) {
        damage = heavy_damage;
    }
    if (*(f32 *)damage_record <= 0.0f) {
        level = 4;
    } else if ((f32)(s16)*(u16 *)(damage_record + 4) * *(f32 *)(react + 0x5C) <= damage) {
        level = 3;
    } else if ((f32)(s16)*(u16 *)(damage_record + 4) * *(f32 *)(react + 0x58) <= damage) {
        level = 2;
    } else if (damage != 0.0f && react[0x77] == 0 && queued_hit != 0 && *(u8 **)(queued_hit + 0x20) != 0
               && *(s16 *)(*(u8 **)(queued_hit + 0x20) + 0xAA) == 0x47) {
        level = 2;
    } else if (raw_damage != 0.0f) {
        level = 1;
    }
    if (force_heavy != 0 && (u32)(level - 1) <= 2) {
        level = 6;
    }
    if (level >= 2 && queued_hit != 0 && damage_record[0x17] == 9) {
        f32 f = func_L01_004510F8(moby, queued_hit + 0x10, 0);
        vec_sub_ab(queued_hit + 0x10, moby + 0x10, D_001A4C60);
        func_L01_00451048(moby, queued_hit + 0x10, queued_hit + 0x10, 0, f);
    }
    if (level == 0) {
        return 0;
    }
    if (*(u16 *)(react + 0x38) & 3) {
        return 0;
    }
    if (moby[0x95] == react[0x48] && level < 4) {
        if (react[0x75] != 0) {
            return 0;
        }
        if (react[0x1A] < 2) {
            return 0;
        }
    }
    if (queued_hit != 0 && (*(s32 *)(queued_hit + 0x30) & 1)) {
        *(vu0_q *)push = *(vu0_q *)(queued_hit + 0x10);
    } else {
        func_0038CE20(push, moby + 0xC0, -1.0f);
        push[2] = 1.0f;
        push[3] = 5627.925f;
    }
    if (func_L04_003CEC40(moby, react, push, level) != 0) {
        *(s32 *)(react + 0x44) = D_L04_001DF940;
        if (react[0x48] != 0xFF) {
            func_L01_004450F0(moby, react[0x10], react[0x48]);
        } else {
            func_L01_004450F0(moby, react[0x10], -1);
        }
        react[0x1A] = 0;
    }
    return level;
}
/* localdecomp:end func_L04_003CE7C8 */

/* localdecomp:start func_L04_003CEC40 */
__asm__(".extern D_L04_001D673C, 4");
extern s32 D_L04_001D673C;
extern void func_003C4A40(void *, void *);
extern f32 func_003C50E8(void *, void *, s32);
extern void func_003C5180(void *, void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C4E80(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CE20(f32 *, void *, f32);
extern s32 fe_func_003C6368(void *, f32 *, f32 *, f32, f32, f32);
extern f32 func_0038CED8(void *);
extern void func_0038CFB8(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);

/* Sets up the reaction to a hit of the given level: marks the enemy dead for levels 4 and 5,
   works out the knockback velocity from the hit's push (following the level's gravity where it
   is not straight down) and the reaction's timers. Returns 1 for any level but 1. */
s32 func_L04_003CEC40(void *moby_arg, void *react_arg, void *push, s32 level) {
    u8 *moby = moby_arg;
    u8 *react = react_arg;
    f32 *push_dir = push;
    vu0_v4 up;
    vu0_v4 vertical;
    vu0_v4 back;
    f32 scale;
    f32 minimum;
    f32 f;
    f32 minus_one = -1.0f;
    f32 s24 = *(f32 *)(react + 0x24);
    f32 s28 = *(f32 *)(react + 0x28);
    f32 s1c = *(f32 *)(react + 0x1C);
    f32 s20 = *(f32 *)(react + 0x20);
    f32 s2c = *(f32 *)(react + 0x2C);

    switch (level) {
    case 1:
    case 2:
    case 3:
    case 6:
    default:
        react[7] = 0xFF;
        break;
    case 4:
        react[7] = 0xFF;
        *(u16 *)(react + 0x38) |= 1;
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) &= 0xEFFF;
        break;
    case 5:
        react[7] = 0xFF;
        *(u16 *)(react + 0x38) |= 2;
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) &= 0xEFFF;
        break;
    }
    func_003C4A40(moby, react);
    if (level != 1) {
        if (D_L04_001D673C != 0) {
            minimum = 1.0f;
            scale = func_003C50E8(moby, push_dir, 0);
            if (scale < minimum)
                scale = minimum;
            func_003C5180(moby + 0x10, &up, 0);
            func_0038CF68(&back, push_dir, -1.0f);
            func_003C4E80(&back, react + 0x64);
            f = func_0038CE68(&up, push_dir);
            func_0038CF68(&vertical, &up, f);
            vec_sub_ab(push_dir, push_dir, &vertical);
            if (func_0038CEA8(push_dir) < minimum)
                func_0038CF68(push_dir, push_dir, minimum);
            func_0038CE20((f32 *)(react + 0x80), push_dir, s1c);
            func_0038CF68(&vertical, &up, -s20 * scale);
            vec_add_ab(react + 0x80, react + 0x80, &vertical);
        } else {
            scale = 1.0f;
            fe_func_003C6368(moby, push_dir, push_dir, 5.0f, 0.7853982f, 4.0f);
            if (func_0038CED8(push_dir) < scale)
                func_0038CFB8(push_dir, push_dir, scale);
            if (push_dir[2] < scale)
                push_dir[2] = scale;
            *(f32 *)(react + 0x80) = push_dir[0] * s1c;
            *(f32 *)(react + 0x84) = push_dir[1] * s1c;
            *(f32 *)(react + 0x88) = push_dir[2] * s20;
            *(f32 *)(react + 0x64) = func_0038DAB8(func_0038D160(push_dir[0], push_dir[1]), 3.14159f);
        }
        if (react[0x76] != 0 && level < 4) {
            *(f32 *)(react + 0x4C) = 0.0f;
            *(f32 *)(react + 0x50) = 0.0f;
            *(f32 *)(react + 0x54) = -1.0f;
            *(f32 *)(react + 0x60) = -1.0f;
        } else {
            *(f32 *)(react + 0x54) = minus_one;
            *(f32 *)(react + 0x60) = minus_one;
            *(f32 *)(react + 0x4C) = s24;
            *(f32 *)(react + 0x50) = s28;
            *(f32 *)(react + 0x2C) = s2c;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_003CEC40 */

/* localdecomp:start func_L04_003CEF60 */
extern u8 D_001A4BE0[];
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CED8(void *);
extern void func_003C4360(f32 *, f32, f32, f32, f32);
extern f32 func_003C3D30(void *, s32, void *, f32);

/* Flies the ranger one frame: steers its velocity (pvars +0x110) towards a point circling its
   home position with limited turn and speed, sets the climb rate by state and by the hero's
   height, moves it and records the ground height below (+0x100). */
void func_L04_003CEF60(u8 *moby, u8 *pvars) {
    vu0_v4 goal;
    vu0_v4 to_goal;
    vu0_v4 goal_dir;
    vu0_v4 side;
    f32 limit;
    f32 old_climb;
    f32 goal_distance;
    u8 *hero_data;

    goal.x = func_0038D098(*(f32 *)(pvars + 0x318)) * *(f32 *)(pvars + 0x31C);
    goal.y = func_0038D0B0(*(f32 *)(pvars + 0x318)) * *(f32 *)(pvars + 0x31C);
    goal.z = 0.0f;
    vec_add_ab(&goal, &goal, pvars + 0x2D0);
    old_climb = *(f32 *)(pvars + 0x118);
    vec_sub_ab(&to_goal, &goal, moby + 0x10);
    *(f32 *)(pvars + 0x118) = 0.0f;
    to_goal.z = 0.0f;
    func_0038CF68(&goal_dir, &to_goal, 1.0f);
    func_0038CE90(&side, &goal_dir, moby + 0xE0);
    func_0038CF68(&side, &side, 1.0f);
    limit = func_0038CE68(&side, pvars + 0x110);
    if (0.0016000001f < limit) {
        limit = 0.0016000001f;
    } else if (limit < -0.0016000001f) {
        limit = -0.0016000001f;
    }
    func_0038CF68(&side, &side, limit);
    vec_sub_ba(pvars + 0x110, pvars + 0x110, &side);
    goal_distance = func_0038CED8(&to_goal);
    limit = func_0038CED8(pvars + 0x110);
    func_003C4360(&limit, goal_distance, 0.0032000002f, 0.0016000001f, 0.14000001f);
    func_0038CF68(&goal_dir, &to_goal, 0.0032000002f);
    vec_add_ab(pvars + 0x110, pvars + 0x110, &goal_dir);
    if (limit < func_0038CED8(pvars + 0x110)) {
        func_0038CF68(pvars + 0x110, pvars + 0x110, limit);
    }
    if (moby[0x20] == 0x12) {
        *(f32 *)(pvars + 0x118) = old_climb + 0.040000003f;
        if (-0.10000001f < *(f32 *)(pvars + 0x118))
            *(f32 *)(pvars + 0x118) = -0.10000001f;
    } else {
        *(f32 *)(pvars + 0x118) = old_climb;
        hero_data = D_001A4BE0;
        if (*(s32 *)(hero_data + 0x25C4) == 0xB0 && fabs_asm(*(f32 *)(hero_data + 0x88) - *(f32 *)(moby + 0x18)) < 2.25f) {
            if (*(f32 *)(moby + 0x18) < *(f32 *)(hero_data + 0x88)) {
                *(f32 *)(pvars + 0x118) = old_climb - 0.020000001f;
                if (*(f32 *)(pvars + 0x118) < -0.26000002f)
                    *(f32 *)(pvars + 0x118) = -0.26000002f;
            } else {
                *(f32 *)(pvars + 0x118) = old_climb + 0.020000001f;
                if (-0.18f < *(f32 *)(pvars + 0x118))
                    *(f32 *)(pvars + 0x118) = -0.18f;
            }
        } else {
            *(f32 *)(pvars + 0x118) = *(f32 *)(pvars + 0x118) - 0.020000001f;
            if (*(f32 *)(pvars + 0x118) < -0.22000001f)
                *(f32 *)(pvars + 0x118) = -0.22000001f;
        }
    }
    vec_add_ba(moby + 0x10, moby + 0x10, pvars + 0x110);
    *(f32 *)(pvars + 0x100) = func_003C3D30(moby + 0x10, 0, 0, 0.5f);
}
/* localdecomp:end func_L04_003CEF60 */

/* localdecomp:start func_L04_003CF2B8 */
extern void func_0038CC88(void *, void *, s32);
extern f32 func_00382538(void);
extern void func_0038D328(void *, void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_003D9740(void *, s32, f32, s32, s32, s32);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_003824E0(f32, f32);

/* Draw callback for the jet flames under the ranger's points 1 and 2. In state 0x13 they shrink
   away over 6 frames; in state 0x11 a second flame grows and fades over 13. */
void func_L04_003CF2B8(u8 *moby) {
    vu0_v4 rotation;
    vu0_v4 drop;
    vu0_v4 nozzle;
    vu0_v4 outer[4];
    vu0_v4 middle[4];
    vu0_v4 inner[4];
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 t;
    f32 k0;
    f32 k1;
    s32 i;
    s32 color;

    func_0038CE20((f32 *)&drop, moby + 0xC0, -0.1f);
    drop.z = drop.z - 0.15f;
    qzero(&rotation);
    rotation.z = func_00382538();
    func_0038D328(outer, &rotation);
    func_0038CC88(middle, outer, 0x40);
    func_0038CC88(inner, outer, 0x40);
    if (moby[0x20] == 0x13) {
        if (*(s32 *)(pvars + 0x2F4) >= 6)
            return;
        t = (f32)*(s32 *)(pvars + 0x2F4) / 5.0f;
        k1 = 1.0f - t * 0.5f;
        k0 = 1.0f - t * 0.9f;
        func_0038CE20((f32 *)&outer[0], &outer[0], func_003824E0(0.9f, 1.1f) * 0.55f * k0);
        func_0038CE20((f32 *)&outer[1], &outer[1], func_003824E0(0.9f, 1.1f) * 0.55f * k0);
        func_0038CE20((f32 *)&outer[2], &outer[2], func_003824E0(0.8f, 1.2f) * 0.45f * k1);
        func_0038CE20((f32 *)&middle[0], &middle[0], func_003824E0(0.9f, 1.1f) * 0.3f * k0);
        func_0038CE20((f32 *)&middle[1], &middle[1], func_003824E0(0.9f, 1.1f) * 0.3f * k0);
        func_0038CE20((f32 *)&middle[2], &middle[2], func_003824E0(0.8f, 1.2f) * 0.9f * k1);
        func_0038CE20((f32 *)&inner[0], &inner[0], func_003824E0(0.9f, 1.1f) * 0.15f * k0);
        func_0038CE20((f32 *)&inner[1], &inner[1], func_003824E0(0.9f, 1.1f) * 0.15f * k0);
        func_0038CE20((f32 *)&inner[2], &inner[2], func_003824E0(0.8f, 1.2f) * k1);
    } else {
        func_0038CE20((f32 *)&outer[0], &outer[0], func_003824E0(0.9f, 1.1f) * 0.55f);
        func_0038CE20((f32 *)&outer[1], &outer[1], func_003824E0(0.9f, 1.1f) * 0.55f);
        func_0038CE20((f32 *)&outer[2], &outer[2], func_003824E0(0.8f, 1.2f) * 0.45f);
        func_0038CE20((f32 *)&middle[0], &middle[0], func_003824E0(0.9f, 1.1f) * 0.3f);
        func_0038CE20((f32 *)&middle[1], &middle[1], func_003824E0(0.9f, 1.1f) * 0.3f);
        func_0038CE20((f32 *)&middle[2], &middle[2], func_003824E0(0.8f, 1.2f) * 0.9f);
        func_0038CE20((f32 *)&inner[0], &inner[0], func_003824E0(0.9f, 1.1f) * 0.15f);
        func_0038CE20((f32 *)&inner[1], &inner[1], func_003824E0(0.9f, 1.1f) * 0.15f);
        func_0038CE20((f32 *)&inner[2], &inner[2], func_003824E0(0.8f, 1.2f));
    }
    for (i = 0; i < 2; i++) {
        func_003C2F58(moby, i + 1, &nozzle);
        vec_sub_ab(&outer[3], &nozzle, &outer[2]);
        vec_add_ab(&outer[3], &outer[3], &drop);
        func_003D9740(outer, 0x1E, 0.0f, 0x7F00307F, 5, 1);
        vec_sub_ab(&middle[3], &nozzle, &middle[2]);
        vec_add_ab(&middle[3], &middle[3], &drop);
        func_003D9740(middle, 0x1E, 0.0f, 0x7F00607F, 5, 1);
        vec_sub_ab(&inner[3], &nozzle, &inner[2]);
        vec_add_ab(&inner[3], &inner[3], &drop);
        func_003D9740(inner, 0x1E, 0.0f, 0x7F00307F, 6, 1);
    }
    if (moby[0x20] == 0x11) {
        if (*(s32 *)(pvars + 0x2F4) >= 13)
            return;
        t = (f32)*(s32 *)(pvars + 0x2F4) / 12.0f;
        k0 = t * -0.70000005f + 1.2f;
        k1 = t * 1.6f + 0.15f;
        func_0038CF68(&outer[0], &outer[0], k0 * func_003824E0(0.95f, 1.05f));
        func_0038CF68(&outer[1], &outer[1], k0 * func_003824E0(0.95f, 1.05f));
        func_0038CF68(&outer[2], &outer[2], k1 * func_003824E0(0.95f, 1.05f));
        if (t < 0.8f)
            color = 0x7F20307F;
        else
            color = func_0038DBD8(0x7F20307F, 0x7F000000, (t - 0.8f) * 5.0f);
        for (i = 0; i < 2; i++) {
            func_003C2F58(moby, i + 1, &nozzle);
            vec_sub_ab(&outer[3], &nozzle, &outer[2]);
            vec_add_ab(&outer[3], &outer[3], &drop);
            func_003D9740(outer, 0x1E, 0.0f, color, 4, 1);
        }
    }
}
/* localdecomp:end func_L04_003CF2B8 */
