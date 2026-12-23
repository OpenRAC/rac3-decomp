#include "common.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003B6800 */
extern f32 func_0038CF38(void *a, void *b);
extern f32 func_0038D160(f32 x, f32 y);

/* Pitches two joint layers so the boss aims from joint pvars[0x31D]+2 at its home point. */
void func_L07_003B6800(u8 *moby) {
    u8 *pvars;
    f32 joint_position[3];
    f32 pitch;

    pvars = *(u8 **)(moby + 0x68);
    func_003C2F58(moby, (u8)(pvars[0x31D] + 2), joint_position);
    pitch = -func_0038D160(func_0038CF38(joint_position, pvars + 0x80), *(f32 *)(pvars + 0x88) - joint_position[2]);
    *(f32 *)(pvars + 0x294) = pitch;
    *(f32 *)(pvars + 0x214) = pitch * 1.4f;
}
/* localdecomp:end func_L07_003B6800 */

/* localdecomp:start func_L07_003B6870 */
extern void func_L01_0044E850(void *, void *, s32, f32, f32);

/* Updates the joint layers at pvars+0x1B0 and +0x230 (joints 0 and 1). */
void func_L07_003B6870(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    func_L01_0044E850(moby, pvars + 0x1B0, 0, 0.0432f, 0.43200004f);
    func_L01_0044E850(moby, pvars + 0x230, 1, 0.0432f, 0.43200004f);
}
/* localdecomp:end func_L07_003B6870 */

/* localdecomp:start func_L07_003B68F0 */
extern f32 func_0038D160(f32, f32);
extern void func_L01_00448890(char *a0, char *a1, int a2, float f12, float f13,
                              float f14, float f15);

/* Turns the boss towards either the tracked target or its home point, picked by bit 0 of
   pvars+0x323 while pvars+0x148 is positive and bit 1 otherwise. */
void func_L07_003B68F0(u8 *moby) {
    u8 *pvars;
    u8 *look_at;
    u8 *yaw;
    u8 face_mode;
    f32 target_yaw;

    pvars = *(u8 **)(moby + 0x68);
    face_mode = pvars[0x323];
    if (0.0f < *(f32 *)(pvars + 0x148)) {
        if (face_mode & 1) {
            look_at = *(u8 **)(pvars + 0x190) + 0x10;
        } else {
            look_at = pvars + 0x80;
        }
    } else {
        if (face_mode & 2) {
            look_at = *(u8 **)(pvars + 0x190) + 0x10;
        } else {
            look_at = pvars + 0x80;
        }
    }
    yaw = moby + 0xF8;
    target_yaw = func_0038D160(*(f32 *)look_at - *(f32 *)(moby + 0x10),
                      *(f32 *)(look_at + 4) - *(f32 *)(moby + 0x14));
    func_L01_00448890((char *)yaw, (char *)pvars + 0x154, 0, target_yaw,
                      *(f32 *)(pvars + 0xB4), *(f32 *)(pvars + 0xB8), *(f32 *)(pvars + 0xBC));
}
/* localdecomp:end func_L07_003B68F0 */

/* localdecomp:start func_L07_003B6998 */
extern f32 func_0038D160(f32, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_L03_0032FAF0(f32 *, f32 *, f32, f32);
extern void func_L07_003B64D0(u8 *, s32);

/* Picks a leap destination 20 units from the target, turned 80 to 160 degrees from the current
   side towards home and snapped to 45-degree steps, then starts the leap (state 19). */
void func_L07_003B6998(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 home_angle = func_0038D160(
        *(f32 *)(pvars + 0x80) - *(f32 *)(*(u8 **)(pvars + 0x190) + 0x10),
        *(f32 *)(pvars + 0x84) - *(f32 *)(*(u8 **)(pvars + 0x190) + 0x14));
    f32 self_angle = func_0038D160(
        *(f32 *)(moby + 0x10) - *(f32 *)(*(u8 **)(pvars + 0x190) + 0x10),
        *(f32 *)(moby + 0x14) - *(f32 *)(*(u8 **)(pvars + 0x190) + 0x14));
    f32 angle = func_003824E0(1.3962633609771729f, 2.7925267219543457f);

    if (0.0f < func_0038DB00(self_angle, home_angle)) {
        angle = func_0038DAB8(self_angle, angle);
    } else {
        angle = func_0038DB00(self_angle, angle);
    }
    func_L03_0032FAF0((f32 *)(pvars + 0x2F0), (f32 *)(*(u8 **)(pvars + 0x190) + 0x10),
                      (f32)(s32)(angle / 0.785398006439209f) * 0.785398006439209f,
                      20.0f);
    pvars[0x323] = 0;
    pvars[0x322] = 0xFF;
    func_L07_003B64D0(moby, 0x13);
}
/* localdecomp:end func_L07_003B6998 */

/* localdecomp:start func_L07_003B6AE8 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *D_L07_001DF500_003B6AE8;
extern void func_L07_003B64D0(u8 *, s32);

/* Leaps to the level point given by the index at pvars+0x30C (probably a cuboid), with state 22
   to follow. */
void func_L07_003B6AE8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    pvars[0x324] = 0;
    *(u128_t *)(pvars + 0x2F0) = *(u128_t *)(&D_L07_001DF500_003B6AE8[(*(s32 *)(pvars + 0x30C) << 7) + 0x30]);
    pvars[0x323] = 2;
    pvars[0x322] = 0x16;
    func_L07_003B64D0(moby, 0x13);
}
/* localdecomp:end func_L07_003B6AE8 */

#include "vu0.h"

/* localdecomp:start func_L07_003B6B38 */
extern void func_0038CF68(void *, void *, f32);
extern void func_L07_003B64D0(u8 *, s32);

/* Leaps to a point 20 units from the target on the side the boss is now, made solid again, with
   state 11 to follow. */
void func_L07_003B6B38(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    vec_sub_ab(pvars + 0x2F0, moby + 0x10, *(u8 **)(pvars + 0x190) + 0x10);
    *(s32 *)(pvars + 0x2F8) = 0;
    func_0038CF68(pvars + 0x2F0, pvars + 0x2F0, 20.0f);
    vec_add_ba(pvars + 0x2F0, *(u8 **)(pvars + 0x190) + 0x10, pvars + 0x2F0);
    pvars[0x324] = 1;
    *(u16 *)(moby + 0x34) |= 0x5000;
    pvars[0x322] = 0xB;
    pvars[0x323] = 1;
    func_L07_003B64D0(moby, 0x13);
    moby[0xBC] = 0;
}
/* localdecomp:end func_L07_003B6B38 */

/* localdecomp:start func_L07_003B6BD8 */
extern void func_L07_003B64D0(u8 *, s32);
extern s32 func_L07_003A2380(u8, s32, u8, s16);
extern s32 func_00382468(s32);
extern void func_L01_00456230(void *, s32);

/* Starts attack_set (0 or 1): switching sets restarts the counters, and the set's first state is
   used right after a switch or one time in four, its second state otherwise. */
void func_L07_003B6BD8(u8 *moby, s32 attack_set) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u32 difference = (u32)pvars[0x31F] ^ (u32)attack_set;
    s32 changed = difference != 0;

    if (changed) {
        f32 health = *(f32 *)(pvars + 0x30);

        pvars[0x31F] = attack_set;
        *(f32 *)(pvars + 0x310) = health;
        pvars[0x320] = 0;
    }
    if (attack_set == 0) {
        if (changed || func_00382468(4) == 0) {
            func_L07_003B64D0(moby, 6);
        } else {
            func_L07_003B64D0(moby, 7);
        }
    } else if (attack_set == 1) {
        if (*(s16 *)(pvars + 0x328) == 0) {
            func_L07_003A2380(4, (s32)moby, 0, 0x64);
            *(s16 *)(pvars + 0x328) = 0x1F4;
        }
        if (changed || func_00382468(4) == 0) {
            func_L07_003B64D0(moby, 0xB);
        } else {
            func_L07_003B64D0(moby, 0xC);
        }
    }
    func_L01_00456230(moby, 0);
}
/* localdecomp:end func_L07_003B6BD8 */

/* localdecomp:start func_L07_003B6CD8 */
extern u8 *D_L07_001DF41C_003B6CD8;
extern s32 func_L01_00456250(void *);
extern s32 func_L07_003A2380(u8, s32, u8, s16);

/* In the first stage, returns 1 when the boss should break off: after four attacks, when
   triggered, or (unless ignore_damage) after losing more than 10 percent health since the set
   began. */
s32 func_L07_003B6CD8(u8 *moby, u8 ignore_damage) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *helper;
    f32 health_lost;

    if (pvars[0x321] != 0) {
        return 0;
    }
    if (pvars[0x320] >= 4) {
        return 1;
    }
    if (func_L01_00456250(moby) != 0) {
        if (*(s16 *)(pvars + 0x32A) == 0) {
            helper = D_L07_001DF41C_003B6CD8 + (*(s32 *)(pvars + 0x300) << 8);
            if (helper[0xBC] == 0) {
                helper[0xBC] = 1;
            }
            func_L07_003A2380(0xC, (s32)helper, 0, 0x64);
            *(s16 *)(pvars + 0x32A) = 0x3E8;
        }
        return 1;
    }
    if (ignore_damage != 0) {
        return 0;
    }
    health_lost = *(f32 *)(pvars + 0x310) - *(f32 *)(pvars + 0x30);
    if ((f32)*(s16 *)(pvars + 0x34) * 0.1f < health_lost) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L07_003B6CD8 */

/* localdecomp:start func_L07_003B6DC8 */
extern f32 func_0038CF38(void *a, void *b);
extern f32 func_0038D160(f32 x, f32 y);
extern f32 func_0038DAB8(f32 a, f32 b);

/* Returns the yaw from the moby to point, offset by up to 10 degrees, more the closer it is
   (nothing is left of the offset much past 50 units). */
f32 func_L07_003B6DC8(u8 *moby, u8 *point) {
    f32 closeness;
    f32 offset;
    f32 yaw;

    closeness = func_0038CF38(moby + 0x10, point) / 50.0f;
    if (closeness > 1.0f) {
        closeness = 1.0f;
    } else if (closeness < 0.0f) {
        closeness = 0.0f;
    }
    offset = closeness * -0.139626339f + 0.17453292f;
    yaw = func_0038D160(*(f32 *)(point + 0) - *(f32 *)(moby + 0x10),
                      *(f32 *)(point + 4) - *(f32 *)(moby + 0x14));
    return func_0038DAB8(yaw, offset);
}
/* localdecomp:end func_L07_003B6DC8 */

/* localdecomp:start func_L07_003B6E98 */
typedef struct V4_3B6E98 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_3B6E98;
typedef struct Obj_3B6E98 {
    u8 pad0[0x68];
    u8 *vars;
    u8 pad6C[0xF8 - 0x6C];
    f32 fF8;
} Obj_3B6E98;
typedef struct Vars_3B6E98 {
    u8 pad0[0x44];
    u8 b44;
    u8 pad45[0x80 - 0x45];
    V4_3B6E98 q80;
    u8 pad90[0x31A - 0x90];
    s16 h31A;
    u8 pad31C;
    u8 b31D;
} Vars_3B6E98;
extern void func_003C2F58(void *, s32, void *);
extern f32 func_L07_003B6DC8(u8 *, u8 *);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_003C3BE8(f32, f32, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D160(f32, f32);
typedef int Quad_003B1958 __attribute__((mode(TI)));
extern u8 *func_L07_003B1958(void *, Quad_003B1958 *, f32, f32, u8);
extern void func_L07_00473C80(void *, s32, u32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Fires a beam shot from joint shot+2 towards a point below home (lower the further the moby has
   to turn to face it), lifts the pitch while the timer at pvars+0x31A runs, and flashes four
   effects at the joint. */
void func_L07_003B6E98(Obj_3B6E98 *obj, s32 shot) {
    V4_3B6E98 joint_position;
    V4_3B6E98 aim_point;
    Vars_3B6E98 *pvars = (Vars_3B6E98 *)obj->vars;
    s32 joint = (u8)(shot + 2);
    f32 one;
    f32 turn_ratio;
    f32 pitch;
    f32 height;
    f32 drop;

    func_003C2F58(obj, joint, &joint_position);
    one = 1.0f;
    turn_ratio = func_0038DBA0(func_L07_003B6DC8((u8 *)obj, (u8 *)&pvars->q80), obj->fF8) / 0.5235988f;
    if (turn_ratio > one) {
        turn_ratio = one;
    }
    height = -0.5f;
    drop = func_003C3BE8(height, -2.0f, turn_ratio);
    aim_point = pvars->q80;
    aim_point.z = aim_point.z + drop;
    pitch = func_0038D160(func_0038CF38(&joint_position, &aim_point), aim_point.z - joint_position.z);
    if (pvars->h31A != 0) {
        pitch = pitch * ((f32)pvars->h31A / 90.0f + one);
    }
    func_L07_003B1958(obj, (Quad_003B1958 *)&joint_position, obj->fF8, -pitch, pvars->b44);
    if ((u8)(pvars->b31D - 1) < 2) {
        height = 0.5f;
    }
    func_L07_00473C80(obj, joint, 0xBF804020, 0, 7, 0, 1, 0x35, 0, 735000.0f, 21000.0f, height);
    func_L07_00473C80(obj, joint, 0xBFA04020, 0, 7, 0, 1, 0x35, 0, 525000.0f, 21000.0f, height);
    func_L07_00473C80(obj, joint, 0xC0FFFFFF, 0, 7, 0, 1, 0x35, 0, 367500.0f, 21000.0f, height);
    func_L07_00473C80(obj, joint, 0xB0FFFFFF, 0, 7, 0, 1, 0x35, 0, 262500.0f, 21000.0f, height);
}
/* localdecomp:end func_L07_003B6E98 */

/* localdecomp:start func_L07_003B70F0 */
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_003B70F0;
/* For each set bit of mask, throws a projectile from joint bit+6 (the last three in the opposite
   direction); some are randomly flagged as variants. */
void func_L07_003B70F0(u8 *moby, u8 mask) {
    extern void func_003C2EC0(void *, s32, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern s32 func_00382468(s32);
    extern s32 func_L07_003D41D8(void *, void *, void *, s32, f32);
    V_003B70F0 matrix[4];
    V_003B70F0 start;
    V_003B70F0 direction;
    s32 i;
    u8 *pvars = *(u8 **)(moby + 0x68);
    for (i=0;i<6;i++) {
        if ((mask >> i) & 1) {
            u8 flags;
            func_003C2EC0(moby, i+6, matrix);
            start=matrix[3];
            func_0038CF68(&direction, &matrix[1], i>=3 ? -0.40000003576278687f : 0.40000003576278687f);
            flags=func_00382468(20)==0;
            if (pvars[0x321]==5) flags |= 2;
            if (pvars[0x321]==5 || pvars[0x321]==2) {
                if (func_00382468(3)==0) flags |= 4;
            }
            *(s32 *)(pvars+0x308)=func_L07_003D41D8(moby,&start,&direction,flags,(f32)pvars[0x45]);
        }
    }
}
/* localdecomp:end func_L07_003B70F0 */

/* localdecomp:start func_L07_003B7230 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003B7230;

typedef struct {
    V4_003B7230 v;
    void *owner;
    s32 f14;
    u8 f18;
    u8 f19;
    u16 f1A;
    f32 f1C;
    s32 f20;
    f32 f24;
    s32 f28;
} S_003B7230;

extern void func_0038CE20(void *, void *, f32);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_003D4D00(void *, s32, f32, void *, void *);

/* Melee hit: applies damage spheres at joints 1, 12 and 13, pushing along the moby's axis and
   upwards. */
void func_L07_003B7230(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    S_003B7230 damage;
    V4_003B7230 center;

    damage.owner = moby;
    damage.f1A = *(u16 *)(moby + 0xAA);
    damage.f24 = (f32)pvars[0x46];
    damage.f1C = (f32)pvars[0x46];
    damage.f14 = 1;
    damage.f20 = 1;
    damage.f19 = 2;
    damage.f28 = -1;
    damage.f18 = 0;
    func_0038CE20(&damage.v, moby + 0xC0, 6.0f);
    damage.v.z = 2.0f;
    damage.v.w = 5627.925f;
    func_003C2F58(moby, 1, &center);
    func_003D4D00(&center, 0, 2.0f, moby, &damage);
    func_003C2F58(moby, 0xC, &center);
    func_003D4D00(&center, 0, 2.5f, moby, &damage);
    func_003C2F58(moby, 0xD, &center);
    func_003D4D00(&center, 0, 2.5f, moby, &damage);
}
/* localdecomp:end func_L07_003B7230 */

/* localdecomp:start func_L07_003B7378 */
extern void func_L07_003B7408(void *, s32, f32, f32);

/* Emits the three thruster jets, at joints 14, 15 and 16. */
void func_L07_003B7378(void *moby) {
    f32 scale;
    f32 amount;

    func_L07_003B7408(moby, 14, 1.0f, 0.43633232f);
    scale = 0.4f;
    amount = 0.7853982f;
    func_L07_003B7408(moby, 15, scale, amount);
    func_L07_003B7408(moby, 16, scale, amount);
}
/* localdecomp:end func_L07_003B7378 */
