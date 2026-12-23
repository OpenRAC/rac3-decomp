#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x7C];
    u16 x7C;
} Obj_003B2B90;

extern void func_L19_003B2968(u8 *a0, s32 a1);
extern s32 func_00382468(s32);
extern s32 func_003A5348(s32, s32, s32);

/* localdecomp:start func_L19_003B1A80 */
typedef int u128_t_3B1A80 __attribute__((mode(TI)));
extern void func_L19_003B1A70();
extern void func_003C2C98(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_0040EE50(void *, void *);
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_L01_0040E408(void *, void *, f32);
extern void func_L01_0043A430(void *, s32, void *);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_003C2F58(u8 *a0, s32 a1, u8 *a2);
extern void func_L19_004044B0(void *, void *, void *);
extern s32 func_0038CB00(void *);
extern s32 func_0038CAD0(void *);
extern void func_L01_00404808(void *, void *);
extern void func_L19_003B2EA8(u8 *);
extern void func_L01_00451DF8(void *, void *, s32, s32, f32);
extern void func_003C7C38(void *);

/* Late update of a soldier: keeps the child moby on it, leans three joints according to its
   velocity (or releases them when still), ticks timers and queues its glow drawing. */
void func_L19_003B1A80(u8 *obj) {
    vu0_v4 local_velocity;
    vu0_v4 inverse_rotation[3];
    vu0_v4 up;
    vu0_v4 lean_axis;
    vu0_v4 rotation;
    vu0_v4 pivot;
    vu0_v4 offset;
    u8 *pvars = *(u8 **)(obj + 0x68);
    u8 *velocity;
    f32 speed;

    *(vu0_v4 *)(*(u8 **)(pvars + 0x39C) + 0x10) = *(vu0_v4 *)(obj + 0x10);
    if (obj[0x95] == 5) {
        *(f32 *)(*(u8 **)(pvars + 0x39C) + 0x18) -= 1.29999995f;
        func_L19_003B1A70(obj);
        if (pvars[0x3D1] != 0)
            func_003C2C98(obj, pvars + 0x3D0);
        if (pvars[0x411] != 0)
            func_003C2C98(obj, pvars + 0x410);
        if (pvars[0x451] != 0)
            func_003C2C98(obj, pvars + 0x450);
    } else {
        velocity = pvars + 0x110;
        if (*(s16 *)(pvars + 0x3AE) == 0)
            func_0038CE20(velocity, velocity, 0.899999976f);
        func_L01_0040EE50(inverse_rotation, obj + 0xC0);
        func_0038D000(&local_velocity, velocity, inverse_rotation);
        speed = func_0038CEA8(&local_velocity);
        if (0.001f < fabs_asm(speed)) {
            func_L01_0040E408(&local_velocity, &local_velocity, speed);
            if (pvars[0x3D1] == 0)
                func_L01_0043A430(obj, 0, pvars + 0x3D0);
            if (pvars[0x411] == 0)
                func_L01_0043A430(obj, 0xB, pvars + 0x410);
            if (pvars[0x451] == 0)
                func_L01_0043A430(obj, 4, pvars + 0x450);
            speed = speed * -2.32710552f;
            *(u128_t_3B1A80 *)&up = 0;
            up.z = 1.0f;
            func_0038CE90(&lean_axis, &local_velocity, &up);
            func_0038CE20(&rotation, &lean_axis, func_0038D0B0(speed));
            rotation.w = func_0038D098(speed);
            func_003C2F58(obj, 1, (u8 *)&pivot);
            func_0038CE20(&offset, &pivot, -1.0f);
            func_L19_004044B0(&offset, &offset, &rotation);
            vec_add_ab(&offset, &offset, &pivot);
            speed = speed * -0.449999988f;
            *(vu0_v4 *)(pvars + 0x3E0) = rotation;
            *(vu0_v4 *)(pvars + 0x400) = offset;
            func_0038CE20(&rotation, &lean_axis, func_0038D0B0(speed));
            rotation.w = func_0038D098(speed);
            *(vu0_v4 *)(pvars + 0x420) = rotation;
            *(vu0_v4 *)(pvars + 0x460) = rotation;
        } else {
            if (pvars[0x3D1] != 0)
                func_003C2C98(obj, pvars + 0x3D0);
            if (pvars[0x411] != 0)
                func_003C2C98(obj, pvars + 0x410);
            if (pvars[0x451] != 0)
                func_003C2C98(obj, pvars + 0x450);
        }
    }
    func_0038CB00(pvars + 0x3B0);
    func_0038CAD0(pvars + 0x38C);
    if (obj[0x95] != 5 && ((obj[0x34] ^ 1) & 1))
        func_L01_00404808(func_L19_003B2EA8, obj);
    if (((obj[0x34] ^ 1) & 1))
        func_L01_00451DF8(obj, pvars + 0x2C0, 5, 1, 2.5f);
    if (obj[0x95] != 4) {
        *(s32 *)(*(u8 **)(pvars + 0x39C) + 0x98) = *(s32 *)(*(u8 **)(*(u8 **)(pvars + 0x39C) + 0x24) + 0x10);
        func_003C7C38(*(u8 **)(pvars + 0x39C));
    }
    if (*(u16 *)(obj + 0x96) < 0xFFFF)
        *(u16 *)(obj + 0x96) = *(u16 *)(obj + 0x96) + 1;
}
/* localdecomp:end func_L19_003B1A80 */

/* localdecomp:start func_L19_003B1E08 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B1E08;
extern u8 D_L19_001E2100[];
extern s32 D_L19_001DF758;
extern s32 D_L19_0021C260[];
extern s32 func_L19_003B1730(u8 *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern s32 func_003A52A0(s32, s32, u8 *);
extern void func_L19_003AFB40(u8 *obj, s32 mode);
extern void func_L01_00456230(void *, s32);
extern void func_L03_004330B8(s32, s32);
extern s32 func_L19_003B2C48(u8 *self, f32 a, f32 b, f32 c);
extern s32 func_00382468(s32);
extern s32 func_L19_003B2D00(u8 *obj);
extern void func_003C2880(void *);
extern void func_L01_004443E8(u8 *, s32, s32);
extern s32 func_L01_00452860(void *, void *, s32);
extern void func_L01_00456BD0(void *, s32);
extern void func_003C2F58(u8 *a0, s32 a1, u8 *a2);
extern void func_L01_00456C98(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame damage and targeting for a soldier: takes hits, reacts to lost health with sounds,
   voice and parts breaking off, handles death, and finds a target. Returns 1 when the rest of
   the update must be skipped. */
s32 func_L19_003B1E08(u8 *obj) {
    u8 *pvars = *(u8 **)(obj + 0x68);
    V4_3B1E08 joint_pos;
    f32 old_health;
    s32 hit_kind;
    s32 roster_kind;
    s32 group;

    if (obj[0x20] == 0 && func_L19_003B1730(obj) != 0)
        return 1;
    if (obj[0x95] == 5)
        *(f32 *)(pvars + 0x40) = 0.5f;
    else if (obj[0x42] == 6)
        *(f32 *)(pvars + 0x40) = 0.75f;
    else
        *(f32 *)(pvars + 0x40) = 2.0f;
    old_health = *(f32 *)(pvars + 0x30);
    if (obj[0x31] != 0 && func_L01_0040E548(D_L19_001E2100, obj + 0x10) < 576.0f) {
        func_L01_004472C0(obj);
        obj[0x6F] = 0x16;
    }
    hit_kind = func_L01_00452FB0(obj, pvars + 0x160, 0, 0, 0);
    if (old_health != *(f32 *)(pvars + 0x30)) {
        if (0.0f < *(f32 *)(pvars + 0x30)) {
            if (*(s16 *)(pvars + 0x3B2) == 0) {
                func_003A52A0(5, 0, obj);
                *(s16 *)(pvars + 0x3B2) = (*(s16 *)(pvars + 0x3B0) * 5 + 2) / 6;
            }
            if ((u32)hit_kind >= 2)
                func_L19_003AFB40(obj, 0);
        }
        func_L01_00456230(obj, 1);
        group = obj[0x21];
        if (group < D_L19_001DF758 && D_L19_0021C260[group] != 0)
            func_L03_004330B8(group, 1);
        func_L19_003B2C48(obj, old_health, *(f32 *)(pvars + 0x30), *(s16 *)(pvars + 0x34));
        if (*(f32 *)(pvars + 0x30) <= 0.0f && obj[0x95] != 5 && func_00382468(100) <= *(s16 *)(pvars + 0x3A4))
            func_L19_003B2D00(obj);
    }
    if (pvars[0x60] != 0 || pvars[0x5E] != 0 || pvars[0x3E] == 2) {
        func_003C2880(*(void **)(pvars + 0x39C));
        func_L01_004443E8(obj, 0, 3);
        func_003C2880(obj);
        return 1;
    }
    func_L01_00452860(obj, pvars + 0x30, 0);
    if (pvars[0x5F] != 0) {
        roster_kind = 5;
        hit_kind = 3;
    } else {
        roster_kind = 3;
        hit_kind = 1;
    }
    if (((*(unsigned long *)(obj + 0x30) & 0x104100000000L) != 0x4100000000L || *(s32 *)(obj + 0x98) != 0)
        && 0.0f < *(f32 *)(pvars + 0x30))
        func_L01_00456BD0(obj, roster_kind);
    func_003C2F58(obj, 4, (u8 *)&joint_pos);
    if (obj[0x95] == 0)
        func_L01_00456C98(obj, *(s32 *)(pvars + 0x350), &joint_pos, 0, 0, 0, hit_kind, 0, 0, 0, *(f32 *)(pvars + 0x354), 10.0f, 1.0f);
    else
        func_L01_00456C98(obj, *(s32 *)(pvars + 0x358), &joint_pos, 0, 0, 0, hit_kind, 0, 0, 0, *(f32 *)(pvars + 0x35C), 10.0f, 1.0f);
    return 0;
}
/* localdecomp:end func_L19_003B1E08 */

typedef struct { f32 x, y, z, w; } V_3B2190 __attribute__((aligned(16)));
typedef struct { u8 pad[0x12]; s16 h12; u8 pad2[0x1C]; } E_3B2190;
typedef struct { u8 pad[0x20]; E_3B2190 e[1]; } T_3B2190;
typedef struct { u8 pad[0x30]; V_3B2190 v; u8 pad2[0x40]; } P_3B2190;

/* localdecomp:start func_L19_003B2190 */
extern T_3B2190 *D_L19_001DF34C;
extern P_3B2190 *D_L19_001DF800;
extern void func_L01_004450F0(void *, s32, s32);

/* Chooses the soldier's next movement state from its pvars (follow a path, patrol a route, or
   walk to a point) and switches to it. */
void func_L19_003B2190(u8 *obj) {
    u8 *pvars = *(u8 **)(obj + 0x68);
    s32 state = 0x13;
    s32 route;
    s32 point;

    if (*(s32 *)(pvars + 0x360) != -1) {
        state = 0xE;
        if (*(s16 *)(pvars + 0x3AC) != 0)
            state = 0xF;
    } else {
        route = *(s32 *)(pvars + 0x36C);
        if (route != -1 && D_L19_001DF34C->e[route].h12 != 0) {
            state = 0x12;
        } else {
            point = *(s32 *)(pvars + 0x368);
            if (point != -1) {
                state = 0x11;
                *(V_3B2190 *)(pvars + 0x340) = D_L19_001DF800[point].v;
            } else if (*(s32 *)(pvars + 0x374) != 0) {
                *(V_3B2190 *)(pvars + 0x340) = *(V_3B2190 *)(obj + 0x10);
                state = 0x11;
            }
        }
    }
    if (*(s32 *)(pvars + 0x37C) != -1) {
        if (*(long *)(pvars + 0x360) == -1) {
            if (*(long *)(pvars + 0x368) == -1)
                state = 0x11;
        }
    }
    func_L01_004450F0(obj, state, 2);
    *(s32 *)(pvars + 0x398) = state;
}
/* localdecomp:end func_L19_003B2190 */

/* localdecomp:start func_L19_003B2290 */
typedef struct { f32 x, y, z, w; } V_3B2290 __attribute__((aligned(16)));
extern u8 *D_L19_001E8E58[];
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_0038CF68(void *, void *, f32);

/* Casts a line 3 units level toward the target from dz above the moby. Returns 1 if it is clear
   or hits only the target or a class 0x1AB8 moby. */
s32 func_L19_003B2290(u8 *obj, f32 dz) {
    V_3B2290 from;
    V_3B2290 to;
    u8 *pvars = *(u8 **)(obj + 0x68);
    u8 *hit;
    s32 open;

    from = *(V_3B2290 *)(obj + 0x10);
    from.z = from.z + dz;
    vec_sub_ba(&to, pvars + 0x220, &from);
    to.z = 0.0f;
    func_0038CF68(&to, &to, 3.0f);
    vec_add_ab(&to, &to, &from);
    if (func_003D3CB0(&from, &to, 0x10, obj, 0) == 0)
        return 1;
    hit = D_L19_001E8E58[0];
    open = 0;
    if (hit != 0 && (*(s16 *)(hit + 0xAA) == 0x1AB8 || hit == *(u8 **)(pvars + 0x230)))
        open = 1;
    return open;
}
/* localdecomp:end func_L19_003B2290 */

/* localdecomp:start func_L19_003B2370 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B2370;
typedef struct { u8 pad[0x18]; u8 *x18; } H_3B2370;
extern H_3B2370 D_L19_001E8E40;
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003A52A0(s32, s32, u8 *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_003C2880(void *);

/* Returns the vector sum a + b. */
static __inline__ V4_3B2370 vadd_3B2370(void *a, void *b) {
    V4_3B2370 r;
    vec_add_ab(&r, a, b);
    return r;
}

/* Looks 3 units ahead for a class 0x1CB7 moby (probably a crate) and smashes it into debris.
   Always returns 1. */
s32 func_L19_003B2370(u8 *obj) {
    V4_3B2370 from;
    V4_3B2370 to;
    V4_3B2370 velocity;
    V4_3B2370 lift;
    V4_3B2370 h;
    u8 *forward = obj + 0xC0;
    V4_3B2370 *from_ptr = &from;

    from = *(V4_3B2370 *)(obj + 0x10);
    from.z = from.z + *(f32 *)(*(u8 **)(obj + 0x68) + 0x74);
    to = *(V4_3B2370 *)forward;
    to.z = 0.0f;
    func_0038CF68(&to, &to, 3.0f);
    vec_add_ab(&to, &to, &from);
    if (func_003D3CB0(from_ptr, &to, 0x10, obj, 0) != 0 && D_L19_001E8E40.x18 != 0
        && *(s16 *)(D_L19_001E8E40.x18 + 0xAA) == 0x1CB7) {
        func_0038CE20(&velocity, forward, 0.05f);
        func_0038CE20(&lift, obj + 0xE0, 0.02f);
        h = vadd_3B2370(&velocity, &lift);
        velocity = h;
        h = *(V4_3B2370 *)(D_L19_001E8E40.x18 + 0x10);
        h.z = h.z + 0.5f;
        func_003A52A0(0, 0, D_L19_001E8E40.x18);
        func_L01_00451FE0(D_L19_001E8E40.x18, 0xFF, &velocity, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        func_003C2880(D_L19_001E8E40.x18);
    }
    return 1;
}
/* localdecomp:end func_L19_003B2370 */

/* localdecomp:start func_L19_003B2538 */
extern f32 func_L01_004395E0(void *);
extern void func_L01_00443B88(f32 *, f32, f32);
extern s32 func_L19_003B2880(u8 *obj);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern u8 *func_L19_003D2788(void *, void *, void *, f32, s32);

/* Fires a projectile at the target, with occasional scatter, when the animation reaches frame 4
   and frame 12 in turn. Returns 0 only if a shot was due but the line of fire is blocked. */
s32 func_L19_003B2538(u8 *obj) {
    vu0_v4 muzzle;
    vu0_v4 velocity;
    vu0_v4 offset;
    vu0_v4 aim;
    vu0_v4 jitter;
    vu0_v4 joint_matrix[4];
    u8 *pvars;
    u8 *shot;
    s32 frame;
    s32 joint;

    pvars = *(u8 **)(obj + 0x68);
    frame = (s32)func_L01_004395E0(obj);
    if (*(s16 *)(pvars + 0x382) == 4) {
        if (frame < 4 || frame >= 12)
            return 1;
        *(s16 *)(pvars + 0x382) = 12;
        joint = 3;
    } else {
        if (frame < 12)
            return 1;
        *(s16 *)(pvars + 0x382) = 4;
        joint = 2;
    }
    aim = *(vu0_v4 *)(pvars + 0x220);
    shot = *(u8 **)(pvars + 0x230);
    if (shot != 0 && aim.z + 5.0f < *(f32 *)(obj + 0x18))
        aim = *(vu0_v4 *)(shot + 0x10);
    if (func_00382468(4) == 0) {
        func_L01_00443B88(&jitter.x, 0.8f, 1.2f);
        if (func_00382468(2))
            jitter.x = -jitter.x;
        if (func_00382468(2))
            jitter.y = -jitter.y;
        vec_add_ab(&aim, &aim, &jitter);
    }
    if (func_L19_003B2880(obj) == 0)
        return 0;
    func_003C2EC0(obj, joint, joint_matrix);
    func_0038CE20(&offset, &joint_matrix[0], 0.1f);
    vec_add_ba(&muzzle, &joint_matrix[3], &offset);
    vec_sub_ba(&velocity, &aim, &muzzle);
    func_0038CF68(&jitter, &velocity, 0.3f);
    vec_add_ab(&muzzle, &jitter, &muzzle);
    func_0038CF68(&velocity, &velocity, 0.3f);
    shot = func_L19_003D2788(obj, &muzzle, &velocity, *(u8 *)(pvars + 0x44), 0);
    if (shot != 0)
        *(u8 **)(shot + 0xB8) = obj;
    return 1;
}
/* localdecomp:end func_L19_003B2538 */

typedef struct { f32 x, y, z, w; } V_3B2748 __attribute__((aligned(16)));

/* localdecomp:start func_L19_003B2748 */
extern s32 func_L01_003303B8(V_3B2748 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003C2F58(u8 *a0, s32 a1, u8 *a2);
extern s32 func_003A52A0(s32, s32, u8 *);
extern void func_L05_00356018(u8 *);
extern void func_003C2880(void *);
extern void func_L01_004443E8(u8 *, s32, s32);

/* Destroys the soldier: explosion at joint 4, sound, gives up the firing turn, removes the
   child, throws off the remaining parts and counts it as killed. */
void func_L19_003B2748(u8 *obj) {
    u8 *pvars = *(u8 **)(obj + 0x68);
    V_3B2748 center;

    func_003C2F58(obj, 4, (u8 *)&center);
    func_L01_003303B8(&center, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 0.0f, 0.0f, 0.0f,
        0, 0, 0, 0, 0, 0, 0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    func_003A52A0(0xB, 0, obj);
    func_L05_00356018(obj);
    func_003C2880(*(void **)(pvars + 0x39C));
    func_L19_003B2AC8(obj);
    func_L01_004443E8(obj, 0, 3);
}
/* localdecomp:end func_L19_003B2748 */

typedef struct { f32 x, y, z, w; } V_3B2880 __attribute__((aligned(16)));

/* localdecomp:start func_L19_003B2880 */
extern u8 *D_L19_001E8E58[];
extern void func_003C2F58(u8 *a0, s32 a1, u8 *a2);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);

/* Returns 0 if the line from either of joints 2 and 3 to the target hits a class 0x1AB8 moby
   other than the target, 1 otherwise. */
s32 func_L19_003B2880(u8 *obj) {
    u8 *pvars = *(u8 **)(obj + 0x68);
    V_3B2880 muzzle;
    V_3B2880 other_muzzle;
    u8 *hit;
    u8 *other_hit;

    func_003C2F58(obj, 3, (u8 *)&muzzle);
    func_003C2F58(obj, 2, (u8 *)&other_muzzle);
    if (func_003D3CB0(&muzzle, pvars + 0x220, 0, obj, 0) != 0) {
        hit = D_L19_001E8E58[0];
        if (hit != 0 && *(s16 *)(hit + 0xAA) == 0x1AB8 && hit != *(u8 **)(pvars + 0x230))
            return 0;
    }
    if (func_003D3CB0(&other_muzzle, pvars + 0x220, 0, obj, 0) != 0) {
        other_hit = D_L19_001E8E58[0];
        if (other_hit != 0 && *(s16 *)(other_hit + 0xAA) == 0x1AB8 && other_hit != *(u8 **)(pvars + 0x230))
            return 0;
    }
    return 1;
}
/* localdecomp:end func_L19_003B2880 */

/* localdecomp:start func_L19_003B2968 */
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern u8 *func_L01_003F79D8(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern f32 D_L19_001E2098[];
extern void func_L01_002FFF00(void);

/* If part idx is still shown in the moby's part mask (+0x7C), hides it and throws it off as a
   debris moby with a random velocity. */
void func_L19_003B2968(u8 *obj, s32 part) {
    f32 velocity[3];
    f32 yaw;
    f32 speed;
    u8 *piece;
    s32 bit = 1 << part;

    if (*(u16 *)(obj + 0x7C) & bit) {
        *(u16 *)(obj + 0x7C) &= ~bit;
        yaw = func_0038DAB8(func_L01_00443A18(90.0f, 120.0f) * 0.017453292f, D_L19_001E2098[0]);
        speed = func_003824E0(2.0f, 4.0f) * 0.020000001f;
        velocity[0] = func_0038D098(yaw) * speed;
        velocity[1] = func_0038D0B0(yaw) * speed;
        velocity[2] = 0.0f;
        velocity[2] = func_003824E0(5.0f, 8.0f) * 0.020000001f;
        piece = func_L01_003F79D8(obj, 1, *(s16 *)(obj + 0xAA), part, obj + 0x10, obj + 0xF0, velocity, 0xFF, 90.0f, 15.0f, 0xB4, 0, 0x80);
        if (piece != 0)
            *(void (**)(void))(piece + 0x64) = func_L01_002FFF00;
    }
}
/* localdecomp:end func_L19_003B2968 */

/* localdecomp:start func_L19_003B2AC8 */
/* Throws off every part still attached. If part 1 is on, part 8 is turned on first so that it is
   thrown too. */
void func_L19_003B2AC8(u8 *moby)
{
    s32 i;
    u16 parts;

    parts = *(u16 *)(moby + 0x7C);
    if (parts & 2) {
        *(u16 *)(moby + 0x7C) = parts | 0x100;
    }
    for (i = 0; i < 16; i++) {
        func_L19_003B2968(moby, i);
    }
}
/* localdecomp:end func_L19_003B2AC8 */

/* localdecomp:start func_L19_003B2B28 */
/* Throws off every attached part except parts 0, 8, 9 and 10. */
void func_L19_003B2B28(void *moby)
{
    s32 i;
    s32 bit = 1;

    for (i = 0; i < 16; i++) {
        if ((bit & 0x701) == 0) {
            func_L19_003B2968(moby, i);
        }
        bit <<= 1;
    }
}
/* localdecomp:end func_L19_003B2B28 */

/* localdecomp:start func_L19_003B2B90 */
/* Throws off one randomly chosen part among the first count attached ones and plays a level
   sound; part 3 takes part 2 with it, and losing part 1 turns part 8 on. */
void func_L19_003B2B90(u8 *self, s32 count) {
    Obj_003B2B90 *moby = (Obj_003B2B90 *)self;
    s32 part;
    s32 remaining;
    s32 bit;
    s32 pick;

    pick = func_00382468(count);
    part = 0;
    remaining = pick + 1;
    bit = 1;
    if (remaining != 0) {
        while (remaining != 0) {
            s32 t;
            bit <<= 1;
            t = remaining - 1;
            if (moby->x7C & bit) {
                remaining = t;
            }
            part++;
            if (part == 2) {
                bit <<= 1;
                part = 3;
            }
        }
    }
    func_L19_003B2968(self, part);
    func_003A5348(7, 0, 0);
    if (part == 3) {
        func_L19_003B2968(self, 2);
    }
    if (part == 1) {
        moby->x7C |= 0x100;
    }
}
/* localdecomp:end func_L19_003B2B90 */

/* localdecomp:start func_L19_003B2C48 */
extern void func_L19_003B2B90(u8 *, s32);

/* Breaks off one random part for each of six health thresholds, spaced 13.3% of full health
   apart, that the drop from old to new health crosses. Returns 0 in animation state 5, else 1. */
s32 func_L19_003B2C48(u8 *moby, f32 old_health, f32 new_health, f32 max_health)
{
    s32 i;
    f32 step;
    f32 threshold;

    if (moby[0x95] == 5) {
        return 0;
    }
    step = max_health * 0.13333300f;
    threshold = max_health - step;
    i = 6;
    do {
        if (threshold <= old_health) {
            if (new_health < threshold) {
                func_L19_003B2B90(moby, i);
            }
        }
        i--;
        threshold -= step;
    } while (i != 0);
    return 1;
}
/* localdecomp:end func_L19_003B2C48 */

/* localdecomp:start func_L19_003B2D00 */
extern void func_L01_004450F0(void *, s32, s32);

/* Lets a soldier survive a killing blow in a wrecked form: throws off most parts with an
   explosion, restores a tenth of its health and switches to state 0x1E. Returns 1. */
s32 func_L19_003B2D00(u8 *obj) {
    u8 *pvars = *(u8 **)(obj + 0x68);
    V_3B2748 center;

    func_L19_003B2B28(obj);
    func_L05_00356018(obj);
    *(u16 *)(obj + 0x7C) = 0x701;
    func_003C2F58(obj, 4, (u8 *)&center);
    func_L01_003303B8(&center, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 0.0f, 0.0f, 0.0f,
        0, 0, 0, 0, 0, 0, 0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    func_003A52A0(0xB, 0, obj);
    *(s32 *)(pvars + 0xA8) &= ~0x10;
    *(s32 *)(obj + 0x98) = *(s32 *)(*(u8 **)(obj + 0x24) + 0x10);
    *(u16 *)(obj + 0x34) |= 0x1000;
    *(f32 *)(pvars + 0x30) = (f32)*(s16 *)(pvars + 0x34) * 0.1f;
    func_L01_004450F0(obj, 0x1E, 5);
    *(s32 *)(pvars + 0xA8) |= 1;
    obj[0xBF] = 15;
    *(f32 *)(pvars + 0x70) = 1.5f;
    return 1;
}
/* localdecomp:end func_L19_003B2D00 */

/* localdecomp:start func_L19_003B2EA8 */
extern void func_003C2F58(u8 *a0, s32 a1, u8 *a2);
extern void func_003D9508(void *p, s32 a, u32 color, s32 b, f32 f0, f32 f1, f32 f2);

/* Draw callback: two billboard glows at the moby's joint 1. */
void func_L19_003B2EA8(u8 *moby) {
    u8 joint_pos[0x10];
    func_003C2F58(moby, 1, joint_pos);
    func_003D9508(joint_pos, 0x2E, 0x8080FFFF, 1, 0.45f, 0.0f, 0.0f);
    func_003D9508(joint_pos, 0xC, 0x8020F020, 1, 0.45f, 0.0f, 0.0f);
}
/* localdecomp:end func_L19_003B2EA8 */
