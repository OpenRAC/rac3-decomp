#include "common.h"

/* declared by functions of L39_00639350.c, which this file was cut from */
extern s32 func_0038CB00(s16 *timer);
extern u8 D_L39_004997E0[];

/* localdecomp:start func_L39_0063BDE0 */
typedef struct { u8 pad[0xAA]; s16 t; } S639;
/* Returns 1 if the moby is of class 0x18AB (probably the wrench). */
s32 func_L39_0063BDE0(s32 unused, S639 *moby) {
    if (moby == 0) return 0;
    return moby->t == 0x18AB;
}
/* localdecomp:end func_L39_0063BDE0 */

/* localdecomp:start func_L39_0063BE00 */
#include "vu0.h"
typedef union Buf_0063BE00 {
    u8 b[8];
    u32 w[2];
} Buf_0063BE00;

extern u8 D_L39_004997E0[];
extern s32 func_L01_004606E8(s32, s32, s32, s32);
extern s32 func_L39_006212E8(void *);
extern f32 func_L39_00633C78(void *, void *, s32);
extern f32 func_0038DBA0(f32, f32);

/* Reads the protected state word whose one-byte handle is given (0 for an empty handle). */
static __inline__ s32 get_state_0063BE00(u8 *handle) {
    Buf_0063BE00 buf;
    u8 *dst;
    s32 m;
    s32 k;
    s32 n;
    s32 i;
    long t;

    t = *handle;
    if (t == 0) {
        return 0;
    }
    n = *handle;
    m = n + 1;
    k = ((s32)handle - n) & 7;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)handle;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Returns 1 if the hero is strafing, is not in state 0x10 and faces at least min_angle away from
   the camera's yaw. */
s32 func_L39_0063BE00(u8 *hero, f32 min_angle) {
    f32 angle;

    if (*(s16 *)(hero + 0x3E4) != 0 ||
        (*(s32 *)(hero + 0x1310) == 1 && func_L01_004606E8(0x28, 2, 0, *(s32 *)(hero + 0x2534)) != 0 &&
        func_L39_006212E8(hero) != 0xA)) {
        if ((get_state_0063BE00(hero + 0x19E4) ^ 0x10) != 0) {
            if (hero[0x1A06] != 0) {
                angle = fabs_asm(func_L39_00633C78(hero, hero + 0x23C0, 0));
            } else {
                angle = func_0038DBA0(*(f32 *)(hero + 0xB8), *(f32 *)(hero + 0x23B8));
            }
            if (angle < min_angle) {
                return 0;
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0063BE00 */

/* localdecomp:start func_L39_0063BF40 */
extern s32 func_0038CB00(s16 *timer);
typedef struct {
    char pad0[452];
    int a;
    int b;
} Pad006396F8;

typedef struct {
    char pad0[996];
    unsigned short strafe_count;
    char pad3E6[9524 - 998];
    Pad006396F8 *pad;
} Obj006396F8;

extern int func_L39_00639D90(Obj006396F8 *);

/* Keeps the count of held strafe buttons (+0x3E4): L2 and R2 presses raise it and releases lower
   it. With the strafe control option active it only counts down. */
void func_L39_0063BF40(Obj006396F8 *hero)
{
    if (func_L39_00639D90(hero)) {
        ((void (*)(unsigned short *))func_0038CB00)(&hero->strafe_count);
        return;
    }
    if (hero->pad->a & 3) {
        if (hero->pad->a & 2)
            hero->strafe_count++;
        if (hero->pad->a & 1)
            hero->strafe_count++;
    }
    if (hero->pad->b & 3) {
        if (hero->pad->b & 2)
            ((void (*)(unsigned short *))func_0038CB00)(&hero->strafe_count);
        if (hero->pad->b & 1)
            ((void (*)(unsigned short *))func_0038CB00)(&hero->strafe_count);
    }
}
/* localdecomp:end func_L39_0063BF40 */

/* localdecomp:start func_L39_0063C000 */
/* The multiplayer copy of func_L01_00510478: the player is an argument, a 0.01 floor on the
 * height left, a z lift before the first collision probe. */
#include "vu0.h"
typedef struct { f32 f[4]; } __attribute__((aligned(16))) Vec4_0063C000;
extern f32 D_L39_0025F760[];

/* The multiplayer copy of hero_ticks_to_land (func_L01_00510478): returns the frames until the
   hero lands from his position, vertical speed and gravity, or max_ticks if none is found. A
   negative ground_z means the ground is found first with a line cast; this copy takes the hero
   as an argument, returns 0 within 0.01 of the ground and lifts the start of the first cast. */
f32 func_L39_0063C000(u8 *hero, f32 max_ticks, f32 gravity, f32 ground_z)
{
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_0044A850(void *, void *);
    extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
    extern f32 func_L39_00632678(u8 *, void *);
    extern s32 func_L01_004461B8(f32, f32, f32, f32 *, f32 *);
    Vec4_0063C000 end, direction, curve, start;
    f32 root0, root1, root2, root3, root4, root5;

    switch (hero[0x1A06]) {
    case 0:
        if (ground_z < 0.0f) {
            func_0038CE20(&end, hero + 0x120, max_ticks);
            end.f[2] -= (max_ticks * max_ticks + max_ticks) * 0.5f * gravity;
            vec_add_ba(&end, &end, hero + 0xA0);
            direction = *(Vec4_0063C000 *)(hero + 0xA0);
            func_L01_0044A850(&direction, &end);
            direction = *(Vec4_0063C000 *)(hero + 0xA0);
            direction.f[2] += *(f32 *)(hero + 0x1F4) * 2.9f;
            if (func_003D3CB0(&direction, &end, 0x22, 0, 0)) {
                ground_z = D_L39_0025F760[2];
            }
        }
        if (ground_z > 0.0f) {
            f32 half;
            f32 c = *(f32 *)(hero + 0xA8) - ground_z;
            if (c < 0.01f) {
                return 0.0f;
            }
            half = gravity * -0.5f;
            if (func_L01_004461B8(half, *(f32 *)(hero + 0x128) - half, c, &root0, &root1) > 0 && root0 > 0.0f) {
                return root0;
            }
        }
        break;
    case 1:
        direction = *(Vec4_0063C000 *)(hero + 0x230);
        func_0038CF68(&direction, &direction, gravity);
        func_0038CE20(&direction, &direction, -1.0f);
        func_0038CE20(&end, hero + 0x120, max_ticks);
        func_0038CE20(&curve, &direction, (max_ticks * max_ticks + max_ticks) * 0.5f * gravity);
        vec_add_ba(&end, &curve, &end);
        vec_add_ab(&end, hero + 0xA0, &end);
        start = *(Vec4_0063C000 *)(hero + 0xA0);
        func_L01_0044A850(&start, &end);
        if (func_003D3CB0(hero + 0xA0, &end, 0x22, 0, 0)) {
            f32 half, b, c;
            half = gravity * -0.5f;
            b = func_L39_00632678(hero, hero + 0x120) - half;
            c = func_L39_00632678(hero, hero + 0xA0);
            c -= func_L39_00632678(hero, D_L39_0025F760);
            if (func_L01_004461B8(half, b, c, &root2, &root3) > 0 && root2 > 0.0f) {
                return root2;
            }
        }
        break;
    case 2:
        curve.f[2] = 100.0f;
        curve.f[1] = 100.0f;
        curve.f[0] = 100.0f;
        vec_sub_ab(&direction, hero + 0xA0, &curve);
        func_0038CF68(&direction, &direction, gravity);
        func_0038CE20(&direction, &direction, -1.0f);
        func_0038CE20(&end, hero + 0x120, max_ticks);
        func_0038CE20(&curve, &direction, (max_ticks * max_ticks + max_ticks) * 0.5f * gravity);
        vec_add_ba(&end, &curve, &end);
        vec_add_ab(&end, hero + 0xA0, &end);
        start = *(Vec4_0063C000 *)(hero + 0xA0);
        func_L01_0044A850(&start, &end);
        if (func_003D3CB0(hero + 0xA0, &end, 0x22, 0, 0)) {
            f32 half, b, c;
            half = gravity * -0.5f;
            b = func_L39_00632678(hero, hero + 0x120) - half;
            c = func_L39_00632678(hero, hero + 0xA0);
            c -= func_L39_00632678(hero, D_L39_0025F760);
            if (func_L01_004461B8(half, b, c, &root4, &root5) > 0 && root4 > 0.0f) {
                return root4;
            }
        }
        break;
    }
    return max_ticks;
}
/* localdecomp:end func_L39_0063C000 */

/* localdecomp:start func_L39_0063C468 */
typedef union Buf_0063C468 {
    u8 b[8];
    u32 w[2];
} Buf_0063C468;

extern u8 D_L39_004997E0[];
extern void func_L39_00621D30(u8 *);
extern void func_L39_00634E48(u8 *, f32, f32);
extern void func_L39_00634E28(u8 *, f32, f32);
extern s32 func_L39_005B43C8(s32, s32);
extern s32 func_0038CAD0(void *);
extern f32 func_L39_005B4410(f32, f32);
extern f32 func_L39_005B4468(f32, f32);
extern f32 func_003C4088(f32, f32, f32);

/* Reads the protected word of the handle (0 for an empty handle). */
static __inline__ u32 Dec_0063C468(u8 *handle) {
    Buf_0063C468 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Idle look-around: once the hero has idled a while in state 0, turns his head and chest at
   random intervals to a random direction, with narrower limits in animations 1 and 2. */
void func_L39_0063C468(u8 *hero) {
    s32 flag;
    s32 t;
    u8 *p;
    u8 sequence;
    f32 blend;

    if (*(s32 *)(hero + 0x324) < 0x11) {
        return;
    }
    if (hero[0x1A07] != 0 || *(s32 *)(hero + 0x1078) != 0) {
        func_L39_00621D30(hero);
        func_L39_00634E48(hero, 0.0432f, 0.2880000174045563f);
        func_L39_00634E28(hero, 0.0432f, 0.2880000174045563f);
        *(s32 *)(hero + 0x10A0) = func_L39_005B43C8(0x4B, 0x64);
        *(s16 *)(hero + 0x334) = func_L39_005B43C8(0x4B, 0x64);
        return;
    }
    flag = 1;
    t = -1;
    if (*(s32 *)(hero + 0x474) == 2) {
        t = *(s32 *)(hero + 0x478);
    }
    if (t == 1) {
        flag = 0;
    }
    if (Dec_0063C468(hero + 0x19E4) != 0) {
        return;
    }
    p = *(u8 **)(hero + 0x2524);
    sequence = p[0x43];
    if (sequence >= 3) {
        return;
    }
    if (*(s32 *)(hero + 0x2454) != 0) {
        return;
    }
    if ((u32)(sequence - 1) < 2) {
        *(s32 *)(hero + 0x10A0) = func_L39_005B43C8(0x21, 0x3A);
    }
    if (func_0038CAD0(hero + 0x10A0)) {
        *(f32 *)(hero + 0x1094) = -func_L39_005B4410(-0.15707964f, 0.43633232f);
        if (*(f32 *)(hero + 0x208) < 1.5f) {
            *(f32 *)(hero + 0x1098) = func_L39_005B4468(0.87266463f, 1.2217305f);
        } else {
            *(f32 *)(hero + 0x1098) = func_L39_005B4468(0.34906584f, 0.99483764f);
        }
        blend = func_L39_005B4410(0.0f, 1.0f);
        *(f32 *)(hero + 0x10A4) = func_003C4088(0.015f, 0.007f, blend);
        *(f32 *)(hero + 0x10A8) = func_003C4088(0.29f, 0.3f, blend);
        *(s32 *)(hero + 0x10A0) = func_L39_005B43C8(0x4B, 0xA7) + (s32)(blend * 67.0f);
    }
    if ((u32)((*(u8 **)(hero + 0x2524))[0x43] - 1) < 2) {
        if (0.34906584f < *(f32 *)(hero + 0x1098)) {
            *(f32 *)(hero + 0x1098) = 0.34906584f;
        } else if (*(f32 *)(hero + 0x1098) < -0.34906584f) {
            *(f32 *)(hero + 0x1098) = -0.34906584f;
        }
        if (0.2617994f < *(f32 *)(hero + 0x1094)) {
            *(f32 *)(hero + 0x1094) = 0.2617994f;
        }
        if (*(f32 *)(hero + 0x1094) < 0.0f) {
            *(f32 *)(hero + 0x1094) = 0.0f;
        }
    }
    func_L39_00634E48(hero, *(f32 *)(hero + 0x10A4), *(f32 *)(hero + 0x10A8));
    *(f32 *)(hero + 0x9D8) = *(f32 *)(hero + 0x1098);
    *(f32 *)(hero + 0x9D4) = *(f32 *)(hero + 0x1094);
    if (flag) {
        func_L39_00634E28(hero, 0.011520001105964184f, 0.4320000410079956f);
        *(f32 *)(hero + 0x878) = *(f32 *)(hero + 0x9D8) * 0.52f;
        *(f32 *)(hero + 0x874) = *(f32 *)(hero + 0x9D4) * 0.55f;
    }
}
/* localdecomp:end func_L39_0063C468 */

/* localdecomp:start func_L39_0063C840 */
typedef union Buf_0063C840 {
    u8 b[8];
    u16 h[4];
    u32 w[2];
} Buf_0063C840;

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0063C840;

extern u8 *D_L39_00292C20[];
__asm__(".extern D_L39_0024112C, 16");
extern s32 D_L39_0024112C;
extern u8 *func_00382348(void *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_L39_00632180(void *, void *, s32, f32, f32, f32);
extern void func_L01_00511158(void *, void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L39_00634E38(u8 *, f32, f32);

/* Reads the protected state word whose one-byte handle is given (0 for an empty handle). */
static __inline__ u32 DecU_0063C840(u8 *handle) {
    Buf_0063C840 buf;
    u32 a;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.w[1];
}

/* Reads the protected 16-bit value whose one-byte handle is given (0 for an empty handle). */
static __inline__ s16 Dec16_0063C840(u8 *handle) {
    Buf_0063C840 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Returns whether the protected 16-bit value of the handle is greater than limit. */
static __inline__ s32 Gt16_0063C840(u8 *handle, s16 limit) {
    return Dec16_0063C840(handle) > limit;
}

/* Head and aim tracking: every eighth frame picks a nearby moby of interest (by priority, then
   distance and angle, not on the hero's own team, in sight) and turns the hero's head and waist
   towards it, or towards the locked target at +0x1078, within limits. */
void func_L39_0063C840(u8 *hero) {
    s32 has_lock;
    u8 *moby;
    u8 *record;
    u8 *best;
    s32 i;
    u8 *p;
    u8 *q;
    f32 best_priority;
    f32 best_score;
    f32 dist;
    f32 yaw;
    f32 angle;
    f32 score;
    f32 priority;
    f32 pitch;

    has_lock = 0;
    if (*(s32 *)(hero + 0x1078) != 0) {
        has_lock = *(s32 *)(hero + 0x3E0) == 0;
    }
    if ((DecU_0063C840(hero + 0x19E6) ^ 1) != 0 && (DecU_0063C840(hero + 0x19E6) ^ 4) != 0 &&
        (DecU_0063C840(hero + 0x19E6) ^ 2) != 0 && (DecU_0063C840(hero + 0x19E6) ^ 7) != 0 &&
        DecU_0063C840(hero + 0x19E6) != 0) {
        *(u8 **)(hero + 0x2454) = 0;
    } else {
        V4_0063C840 target_pos;
        V4_0063C840 eye;

    if (!has_lock) {
        if (((D_L39_0024112C + 4) & 7) == *(s32 *)(hero + 0x2544)) {
            best_score = 100000000.0f;
            best_priority = 0.0f;
            best = 0;
            for (i = 0; (moby = D_L39_00292C20[i]) != 0; i++) {
                record = func_00382348(moby);
                if (record == 0) {
                    continue;
                }
                if (record[8] == *(s32 *)(hero + 0x2548)) {
                    continue;
                }
                dist = func_0038CF38(hero + 0xA0, moby + 0x10);
                if ((f32)record[0x28] < dist) {
                    continue;
                }
                angle = func_0038DBA0(func_0038D160(*(f32 *)(moby + 0x10) - *(f32 *)(hero + 0xA0),
                                                *(f32 *)(moby + 0x14) - *(f32 *)(hero + 0xA4)),
                                  *(f32 *)(hero + 0xB8));
                if (1.919862151145935f < angle) {
                    continue;
                }
                if (1.0471975803375244f < fabs_asm(func_0038D160(func_0038CF38(moby + 0x10, hero + 0xA0),
                                                                 *(f32 *)(hero + 0xA8) - *(f32 *)(moby + 0x18)))) {
                    continue;
                }
                score = angle * dist + dist;
                if (moby == *(u8 **)(hero + 0x2454)) {
                    score -= 1.5f;
                    if (score < 0.0f) {
                        score = 0.0f;
                    }
                }
                priority = (f32)record[0x29];
                if (priority > best_priority || score < best_score) {
                    if (best_priority < priority) {
                        best_priority = priority;
                    }
                    best_score = score;
                    best = moby;
                }
            }
            *(u8 **)(hero + 0x2454) = best;
        }
        if (*(u8 **)(hero + 0x2454) != 0) {
            func_L39_00632180(hero, &target_pos, 1, 0.0f, 0.0f, 1.2000000476837158f);
            eye = *(V4_0063C840 *)(*(u8 **)(hero + 0x2454) + 0x10);
            func_L01_00511158(hero, &eye, &eye, 0.5f);
            if (func_003D3CB0(&target_pos, &eye, 2, 0, 0)) {
                *(u8 **)(hero + 0x2454) = 0;
            }
        }
    }
    if (*(u8 **)(hero + 0x2454) != 0 || has_lock) {
    p = has_lock ? *(u8 **)(hero + 0x1078) : *(u8 **)(hero + 0x2454);
    target_pos = *(V4_0063C840 *)(p + 0x10);
    q = func_00382348(p);
    if (q != 0) {
        if (has_lock) {
            target_pos.z += *(f32 *)(q + 0x10);
        } else {
            target_pos.z += (f32)q[0x2A] * 0.125f;
        }
    }
    if (has_lock) {
        func_L39_00632180(hero, &eye, 1, 0.5f, 0.0f, 0.550000011920929f);
    } else {
        func_L39_00632180(hero, &eye, 1, 0.30000001192092896f, 0.0f, 0.8500000238418579f);
    }
    yaw = func_0038DB00(func_0038D160(target_pos.x - eye.x, target_pos.y - eye.y), *(f32 *)(hero + 0xB8));
    pitch = func_0038D160(func_0038CF38(&target_pos, &eye), eye.z - target_pos.z);
    if (1.029744267463684f < yaw) {
        yaw = 1.029744267463684f;
    } else if (yaw < -1.029744267463684f) {
        yaw = -1.029744267463684f;
    }
    if (0.6108652353286743f < pitch) {
        pitch = 0.6108652353286743f;
    }
    if (pitch < -0.4363323152065277f) {
        pitch = -0.4363323152065277f;
    }
    if (Gt16_0063C840(hero + 0x311, -3)) {
        if (0.296705961227417f < yaw) {
            yaw = 0.296705961227417f;
        } else if (yaw < -0.296705961227417f) {
            yaw = -0.296705961227417f;
        }
        pitch = 0.0f;
    }
    if (has_lock) {
        func_L39_00634E38(hero, 0.05328000336885452f, 0.4320000410079956f);
        *(f32 *)(hero + 0x928) = yaw;
        func_L39_00634E28(hero, 0.05328000336885452f, 0.4320000410079956f);
        *(f32 *)(hero + 0x874) = pitch;
    } else {
        func_L39_00634E48(hero, 0.030240001156926155f, 0.3888000249862671f);
        *(f32 *)(hero + 0x9D4) = pitch;
        *(f32 *)(hero + 0x9D8) = yaw * 0.699999988079071f;
        func_L39_00634E38(hero, 0.020160000771284103f, 0.4320000410079956f);
        *(f32 *)(hero + 0x928) = *(f32 *)(hero + 0x9D8) * 0.550000011920929f;
    }
    }
    }
    *(s32 *)(hero + 0x1078) = 0;
}
/* localdecomp:end func_L39_0063C840 */

/* localdecomp:start func_L39_0063D0F0 */
/* Returns its second argument. */
s32 func_L39_0063D0F0(s32 unused, s32 value) {
    return value;
}
/* localdecomp:end func_L39_0063D0F0 */

/* localdecomp:start func_L39_0063D0F8 */
typedef union Buf_0063D0F8 {
    u8 b[8];
    u32 w[2];
} Buf_0063D0F8;

typedef struct E_0063D0F8 {
    s32 w0;
    u8 pad4[0x18];
} E_0063D0F8;

extern u8 D_L39_004997E0[];
extern E_0063D0F8 D_L39_004840A0[];
extern s32 func_0038CB00(s16 *timer);
extern s32 func_L39_005C2FD0(void *);
extern s32 func_L39_005C3078(void *);
void func_L39_006770F8(u8);

/* Reads the protected state word whose one-byte handle is given (0 for an empty handle). */
static __inline__ s32 get_state_0063D0F8(u8 *handle) {
    Buf_0063D0F8 buf;
    u8 *dst;
    s32 m;
    s32 k;
    s32 n;
    s32 i;
    long t;

    t = *handle;
    if (t == 0) {
        return 0;
    }
    n = *handle;
    m = n + 1;
    k = ((s32)handle - n) & 7;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)handle;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Watches for a quick tap of triangle: on release within 17 frames of the press, requests a
   weapon swap (+0x24AA) and marks the player's flag (func_L39_006770F8). Skipped in state 0x37
   and while a menu or +0x251C is active. */
void func_L39_0063D0F8(u8 *hero) {
    func_0038CB00((s16 *)(hero + 0x24A6));
    func_0038CB00((s16 *)(hero + 0x24A8));
    if ((get_state_0063D0F8(hero + 0x19E4) ^ 0x37) == 0) {
        return;
    }
    if (*(s32 *)(hero + 0x251C) != 0 || hero[0x1A0C] != 0 || D_L39_004840A0[*(s32 *)(hero + 0x2544)].w0 != 0) {
        return;
    }
    if (func_L39_005C2FD0(*(void **)(hero + 0x2534)) & 0x10) {
        *(s16 *)(hero + 0x24A6) = 0x11;
    }
    if (*(s16 *)(hero + 0x24A6) != 0) {
        if (func_L39_005C3078(*(void **)(hero + 0x2534)) & 0x10) {
            hero[0x24AA] = 1;
            func_L39_006770F8(hero[0x24C9]);
            if (*(s16 *)(hero + 0x24A8) == 0) {
                *(s16 *)(hero + 0x24A8) = 0x11;
            }
        }
    }
}
/* localdecomp:end func_L39_0063D0F8 */

/* localdecomp:start func_L39_0063D240 */
void func_L39_006770F8(u8);

/* If +0x251C is set (for a local hero, or with force), clears it, requests a weapon swap and
   marks the player's flag. */
void func_L39_0063D240(void *hero, s32 force) {
    if ((((*(u8 *)((u8 *)hero + 0x1A14)) != 0) || (force != 0)) && ((*(s32 *)((u8 *)hero + 0x251C)) != 0)) {
        *(s32 *)((u8 *)hero + 0x251C) = 0;
        *(s8 *)((u8 *)hero + 0x24AA) = 1;
        func_L39_006770F8((*(u8 *)((u8 *)hero + 0x24C9)));
        if ((*(s16 *)((u8 *)hero + 0x24A8)) == 0) {
            *(s16 *)((u8 *)hero + 0x24A8) = 0x11;
        }
    }
}
/* localdecomp:end func_L39_0063D240 */

/* localdecomp:start func_L39_0063D2A8 */
typedef union Buf_0063D2A8 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_0063D2A8;

extern u8 D_L39_00480760[];
extern u8 D_L39_00480761[];
extern u8 D_L39_00483A00[];
extern u8 D_L39_00483A01[];
extern u32 D_L39_0024B9C8;

typedef struct G_0063D2A8 {
    u8 pad0[0x1A32];
    u8 a1A32[8];
    u8 pad1A3A[0x1A52 - 0x1A3A];
    u8 a1A52[16];
} G_0063D2A8;

/* reads a 16-bit value stored obfuscated in table 0x480760 */
static __inline__ s32 GetA_0063D2A8(u8 *handle) {
    Buf_0063D2A8 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = D_L39_00480760[((k + i) & 7) * 193 + m];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.w[1];
}

/* stores a value obfuscated in table 0x480760 */
static __inline__ void SetA_0063D2A8(u8 *handle, s32 value) {
    u8 *hk = handle;
    Buf_0063D2A8 buf;
    u32 key;
    s32 t;
    s32 k;
    s32 m;
    s32 i;
    u8 *src;

    if (*handle == 0) {
        *handle = ++D_L39_00480760[0];
    } else {
        t = *handle;
        *handle = D_L39_00480761[0];
        D_L39_00480761[0] = t;
    }
    key = ((u32 *)D_L39_00480760)[((u32)hk * D_L39_0024B9C8) % 386];
    k = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((value & 0xFFFF) | (value << 16)) ^ key;
    m = *handle + 1;
    src = buf.b;
    for (i = 0; i < 24; i += 3) {
        D_L39_00480760[((k + i) & 7) * 193 + m] = *src++;
    }
}

/* reads a byte stored obfuscated in table 0x483A00 */
static __inline__ s16 GetCb_0063D2A8(u8 *handle) {
    Buf_0063D2A8 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 ix = ((k + i) & 7) * 209 + m;
        *dst++ = D_L39_00483A00[ix];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.b[4];
}

/* reads a halfword stored obfuscated in table 0x483A00 */
static __inline__ s16 GetCh_0063D2A8(u8 *handle) {
    u8 *q = handle;
    Buf_0063D2A8 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = D_L39_00483A00[((k + i) & 7) * 209 + m];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* stores a byte obfuscated in table 0x483A00 */
static __inline__ void SetCb_0063D2A8(u8 *handle, u8 value) {
    u8 *hk = handle;
    Buf_0063D2A8 buf;
    u32 key;
    s32 t;
    s32 k;
    s32 m;
    s32 i;
    u8 *src;

    if (*handle == 0) {
        *handle = ++D_L39_00483A00[0];
    } else {
        t = *handle;
        *handle = D_L39_00483A01[0];
        D_L39_00483A01[0] = t;
    }
    key = ((u32 *)D_L39_00483A00)[((u32)hk * D_L39_0024B9C8) % 418];
    k = ((u32)handle - *handle) & 7;
    buf.b[4] = value;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    m = *handle + 1;
    src = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 ix = ((k + i) & 7) * 209 + m;
        D_L39_00483A00[ix] = *src++;
    }
}

/* Copies one protected byte to another. */
static __inline__ void CopyCb_0063D2A8(u8 *dst_handle, u8 *src_handle) {
    u8 *q = src_handle;

    SetCb_0063D2A8(dst_handle, GetCb_0063D2A8(q));
}

/* Carries out a requested weapon swap: with the wrench (item 10) in hand it brings back the last
   weapon, otherwise it equips the previous one from the recent-weapons list (+0x1A32) and
   reorders the list, dropping an entry whose value at +0x1A52 (probably ammo) is 0. */
void func_L39_0063D2A8(u8 *hero) {
    G_0063D2A8 *g = (G_0063D2A8 *)hero;
    s32 recent;
    s32 i;
    s32 pending;

    if (hero[0x24AA] == 0) {
        return;
    }
    hero[0x24AA] = 0;
    *(s16 *)(hero + 0x24A6) = 0;
    *(s16 *)(hero + 0x24A8) = 0;
    *(s16 *)(hero + 0x31E) = 0;
    if (*(s32 *)(hero + 0x478) == 10) {
        if (hero[0x1A14] == 0) {
            return;
        }
        SetA_0063D2A8(hero + 0x1A19, *(s32 *)(hero + 0x18D0));
        pending = GetA_0063D2A8(hero + 0x1A1F);
        if (GetA_0063D2A8(hero + 0x1A19) == pending) {
            SetA_0063D2A8(hero + 0x1A1F, 0);
        }
        return;
    }
    if (GetCb_0063D2A8(&g->a1A32[1]) == 0) {
        if (*(s32 *)(hero + 0x478) != 11) {
            return;
        }
        if (GetCb_0063D2A8(&g->a1A32[0]) == 0) {
            return;
        }
    }
    if (hero[0x1A14] != 0) {
        if (hero[0x1A13] != 0) {
            SetA_0063D2A8(hero + 0x1A25, GetCb_0063D2A8(&g->a1A32[1]));
        } else if (*(s32 *)(hero + 0x478) == 11) {
            SetA_0063D2A8(hero + 0x1A19, GetCb_0063D2A8(&g->a1A32[0]));
            return;
        } else {
            SetA_0063D2A8(hero + 0x1A19, GetCb_0063D2A8(&g->a1A32[1]));
        }
    }
    recent = GetCb_0063D2A8(&g->a1A32[0]);
    if (GetCh_0063D2A8(&g->a1A52[recent]) == 0 && recent != 9) {
        for (i = 0; i < 7; i++) {
            CopyCb_0063D2A8(&g->a1A32[i], &g->a1A32[i + 1]);
        }
        return;
    }
    CopyCb_0063D2A8(&g->a1A32[0], &g->a1A32[1]);
    if (GetCb_0063D2A8(&g->a1A32[2]) != 0) {
        CopyCb_0063D2A8(&g->a1A32[1], &g->a1A32[2]);
        SetCb_0063D2A8(&g->a1A32[2], recent);
    } else {
        SetCb_0063D2A8(&g->a1A32[1], recent);
    }
}
/* localdecomp:end func_L39_0063D2A8 */

/* localdecomp:start func_L39_0063E3D0 */
typedef union Buf_0063E3D0 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_0063E3D0;

typedef struct Ent_0063E3D0 {
    u8 pad0[8];
    u8 b8;
    u8 pad9[0x80 - 9];
} Ent_0063E3D0;

typedef struct G_0063E3D0 {
    u8 pad0[0x1A19];
    u8 b1A19;
    u8 pad1A1A[0x1A32 - 0x1A1A];
    u8 a1A32[8];
} G_0063E3D0;

extern u8 D_L39_00480760[];
extern u8 D_L39_00480761[];
extern u8 D_L39_00483A00[];
extern u8 D_L39_00483A01[];
extern u32 D_L39_0024B9C8;
extern Ent_0063E3D0 D_L39_0049C890[];

/* Gives a handle of the 0x480760 pool an entry before it is rewritten: a new one if empty,
   otherwise it swaps with the spare. */
static __inline__ void PrepA_0063E3D0(u8 *handle) {
    s32 old;
    if (*handle == 0) {
        *handle = ++D_L39_00480760[0];
    } else {
        old = *handle;
        *handle = D_L39_00480761[0];
        D_L39_00480761[0] = old;
    }
}

/* Gives a handle of the 0x483A00 pool an entry before it is rewritten: a new one if empty,
   otherwise it swaps with the spare. */
static __inline__ void PrepC_0063E3D0(u8 *handle) {
    s32 old;
    if (*handle == 0) {
        *handle = ++D_L39_00483A00[0];
    } else {
        old = *handle;
        *handle = D_L39_00483A01[0];
        D_L39_00483A01[0] = old;
    }
}

/* Stores a 16-bit value in the protected word of the handle (pool D_L39_00480760). */
static __inline__ void Set16A_0063E3D0(u8 *handle, s32 value) {
    Buf_0063E3D0 buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *src;

    PrepA_0063E3D0(handle);
    key = ((u32 *)D_L39_00480760)[((u32)handle * D_L39_0024B9C8) % 386];
    k = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((value & 0xFFFF) | (value << 16)) ^ key;
    m = *handle + 1;
    src = buf.b;
    for (i = 0; i < 24; i += 3) {
        D_L39_00480760[((k + i) & 7) * 193 + m] = *src++;
    }
}

/* Reads the protected byte of the handle (pool D_L39_00483A00), 0 for an empty handle. */
static __inline__ u8 DecBC_0063E3D0(u8 *handle) {
    Buf_0063E3D0 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 ix = ((k + i) & 7) * 209 + m;
        *dst++ = D_L39_00483A00[ix];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.b[4];
}

/* Stores a byte in the protected value of the handle (pool D_L39_00483A00). */
static __inline__ void SetBC_0063E3D0(u8 *handle, u8 value) {
    u8 *hk = handle;
    Buf_0063E3D0 buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *src;

    PrepC_0063E3D0(handle);
    key = ((u32 *)D_L39_00483A00)[((u32)hk * D_L39_0024B9C8) % 418];
    k = ((u32)handle - *handle) & 7;
    buf.b[4] = value;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    m = *handle + 1;
    src = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 ix = ((k + i) & 7) * 209 + m;
        D_L39_00483A00[ix] = *src++;
    }
}

/* Copies one protected byte to another. */
static __inline__ void CopyBC_0063E3D0(u8 *dst_handle, u8 *src_handle) {
    u8 *q = src_handle;

    SetBC_0063E3D0(dst_handle, DecBC_0063E3D0(q));
}

/* Requests an item as the hero's next weapon and, if its table row is marked (or it is item 12),
   moves it to the front of the recent-weapons list. */
void func_L39_0063E3D0(void *hero_ptr, s32 item) {
    G_0063E3D0 *hero = hero_ptr;
    s32 i;
    s32 j;
    u8 id;

    Set16A_0063E3D0(&hero->b1A19, item);
    if ((D_L39_0049C890 + item)->b8 == 0 && item != 12) {
        return;
    }
    id = item;
    for (i = 0; i < 8; i++) {
        if (DecBC_0063E3D0(&hero->a1A32[i]) == id) {
            break;
        }
    }
    if (i == 0) {
        return;
    }
    if (i < 8) {
        for (j = i; j < 7; j++) {
            CopyBC_0063E3D0(&hero->a1A32[j], &hero->a1A32[j + 1]);
        }
    }
    for (i = 7; i > 0; i--) {
        CopyBC_0063E3D0(&hero->a1A32[i], &hero->a1A32[i - 1]);
    }
    SetBC_0063E3D0(&hero->a1A32[0], id);
}
/* localdecomp:end func_L39_0063E3D0 */
