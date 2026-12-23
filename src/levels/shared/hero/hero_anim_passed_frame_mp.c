#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct { u8 pad[288]; u8 sub[4020 - 288]; f32 f; } S630;

typedef struct { u8 pad0[0xFB0]; f32 f0FB0; u8 pad1[0x2468 - 0xFB4]; f32 f2468; } S_00633160;

typedef struct {
    u8 pad0[0x474];
    s32 mode;
    s32 kind;
    u8 pad1[0x142F - 0x47C];
    u8 alternate;
    u8 pad2[0x1A07 - 0x1430];
    u8 special;
    u8 pad3[0x2468 - 0x1A08];
    f32 speed;
} View_00633428;

/* declared by functions of L39_00632888.c, which this file was cut from */
extern void func_0038D328(Vec4 *, Vec4 *);
extern void func_0038D028(Vec4 *out, void *a, void *b);

/* localdecomp:start func_L39_00632C48 */
/* Returns 1 if the hero's animation frame has just passed the given frame: it is greater, by no
   more than the step at +0x62C. */
s32 func_L39_00632C48(void *hero, f32 frame) {
    f32 anim_frame;
    s32 passed;

    anim_frame = *(f32 *)((u8 *)hero + 0x628);
    passed = 0;
    if (frame < anim_frame) {
        passed = 1;
        if (!((anim_frame - frame) <= (*(f32 *)((u8 *)hero + 0x62C)))) {
            passed = 0;
        }
    }
    return passed;
}
/* localdecomp:end func_L39_00632C48 */

/* localdecomp:start func_L39_00632C80 */
extern float func_003C4138(float *, float, float);
/* Eases two smoothed values towards the negated stick axes at +0x110 and +0x114 by at most step
   a frame, limits them to -1..1 and copies them to out. */
void func_L39_00632C80(float *hero, float *out, float *smoothed, float step)
{
    float target[2];
    target[0] = -hero[0x110 / 4];
    target[1] = -hero[0x114 / 4];
    func_003C4138(smoothed + 2, target[0], step);
    if (smoothed[2] > 1.0f)
        smoothed[2] = 1.0f;
    if (smoothed[2] < -1.0f)
        smoothed[2] = -1.0f;
    out[0] = smoothed[2];
    func_003C4138(smoothed + 1, target[1], step);
    if (smoothed[1] > 1.0f)
        smoothed[1] = 1.0f;
    if (smoothed[1] < -1.0f)
        smoothed[1] = -1.0f;
    out[1] = smoothed[1];
}
/* localdecomp:end func_L39_00632C80 */

/* localdecomp:start func_L39_00632D78 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} V_00632D78 __attribute__((aligned(16)));

typedef union {
    V_00632D78 v;
    u8 b[8];
    u32 w[2];
} Buf_00632D78;

typedef struct {
    u8 pad0[0xB8];
    f32 yaw;
    u8 padBC[0x110 - 0xBC];
    f32 stick_x;
    f32 stick_y;
    u8 pad118[0x3E4 - 0x118];
    s16 h3E4;
    u8 b3E6;
    u8 b3E7;
    u8 pad3E8[0xFB0 - 0x3E8];
    f32 target_speed;
    u8 padFB4[0xFC0 - 0xFB4];
    u8 vFC0[0x10];
    f32 heading;
    u8 padFD4[0x1310 - 0xFD4];
    s32 s1310;
    u8 pad1314[0x19E4 - 0x1314];
    u8 b19E4;
    u8 pad19E5[0x1A06 - 0x19E5];
    u8 gravity_mode;
    u8 pad1A07[0x23B8 - 0x1A07];
    f32 camera_yaw;
    u8 pad23BC[0x23C0 - 0x23BC];
    u8 m23C0[0x2468 - 0x23C0];
    f32 stick_magnitude;
    u8 pad246C[0x2524 - 0x246C];
    u8 *p2524;
    u8 pad2528[0x2534 - 0x2528];
    void *p2534;
} S_00632D78;

extern u8 D_L39_004997E0[];
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, f32);
extern void func_L01_0040E408(void *, void *, f32);
extern s32 func_L01_004606E8(s32, s32, void *, void *);
extern s32 func_L39_006212E8(void *);
extern f32 func_L39_006326C8(void *);
extern void func_L39_00632558(void *, void *, void *, f32);

/* Turns the left stick into the hero's wanted movement: heading relative to the camera,
   direction vector, and a speed of the stick length times scale. In mode 1 a small off-axis
   input is zeroed. While strafing it also records which of four directions the stick points. */
void func_L39_00632D78(void *object, s32 mode, f32 scale) {
    S_00632D78 *hero = object;
    V_00632D78 stick;
    Buf_00632D78 buf;
    f32 length;
    f32 x;
    f32 y;
    f32 zero;

    stick.x = hero->stick_x;
    stick.y = -hero->stick_y;
    if (mode == 1) {
        if (fabs_asm(stick.y) > 0.7f && fabs_asm(stick.x) < 0.12f) {
            stick.x = 0.0f;
        }
        if (fabs_asm(stick.x) > 0.7f && fabs_asm(stick.y) < 0.12f) {
            stick.y = 0.0f;
        }
    }
    length = func_0038CED8(&stick);
    if (length > 1.0f) {
        func_L01_0040E408(&stick, &stick, length);
    }
    if (stick.x == 0.0f && stick.y == 0.0f) {
        hero->target_speed = 0.0f;
        if (hero->gravity_mode) {
            hero->heading = func_L39_006326C8(hero);
        } else {
            hero->heading = hero->yaw;
        }
        *(u128_t *)&buf.v = 0;
        buf.v.x = 1.0f;
        func_0038D000(hero->vFC0, &buf, hero->p2524 + 0xC0);
        return;
    }
    hero->heading = func_0038D160(-stick.y, -stick.x);
    if (hero->h3E4 != 0 ||
        (hero->s1310 == 1 && func_L01_004606E8(0x28, 2, 0, hero->p2534) != 0 &&
         func_L39_006212E8(hero) != 10)) {
        u8 *q = &hero->b19E4;
        u32 dec;
        s32 eq;
        if (*q == 0) {
            dec = 0;
        } else {
            u32 a;
            u32 b;
            s32 n;
            s32 k;
            s32 m;
            s32 i;
            u8 *d;

            n = *q;
            k = ((u32)q - n) & 7;
            m = n + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)q;
            b = buf.w[1] ^ a;
            buf.w[0] = a;
            buf.w[1] = b;
            dec = b;
        }
        eq = dec == 0x10;
        if (!eq) {
            s32 direction = 2;
            f32 stick_angle = func_0038D160(stick.x, stick.y);
            if (func_0038DBA0(stick_angle, 1.5707964f) < 0.78539819f) {
                direction = 3;
            } else if (func_0038DBA0(stick_angle, 0.0f) < 0.78539819f) {
                direction = 1;
            } else if (func_0038DBA0(stick_angle, 3.1415927f) < 0.78539819f) {
                direction = 0;
            }
            hero->b3E7 = direction;
            if (direction == 3 && 0.15f < hero->stick_magnitude) {
                hero->b3E6 = 1;
            } else {
                hero->b3E6 = 0;
            }
        }
    }
    zero = 0.0f;
    hero->heading = func_0038DAB8(hero->heading, hero->camera_yaw);
    {
        f32 stick_x = stick.x;
        f32 stick_y = stick.y;
        stick.y = -stick_x;
        stick.x = -stick_y;
        stick.w = zero;
        stick.z = zero;
    }
    func_0038D000(hero->vFC0, &stick, hero->m23C0);
    func_L39_00632558(hero, hero->vFC0, hero->vFC0, zero);
    ((void (*)(void *, void *, f32))func_0038CF68)(hero->vFC0, hero->vFC0, 1.0f);
    hero->target_speed = scale * func_0038CED8(&stick);
}
/* localdecomp:end func_L39_00632D78 */

/* localdecomp:start func_L39_00633160 */
extern void func_L39_00632D78(void *, s32, f32);


/* Runs the stick movement at scale 1 and, if that gives a speed, replaces it with the raw stick
   magnitude times 0.02 times the value at 0x246010. */
void func_L39_00633160(S_00633160 *hero) {
    func_L39_00632D78(hero, 0, 1.0f);
    if (0.0f < hero->f0FB0) {
        hero->f0FB0 = *(f32 *)0x246010 * 0.020000001f * hero->f2468;
    }
}
/* localdecomp:end func_L39_00633160 */

/* localdecomp:start func_L39_006331D0 */

extern void func_0038D328(Vec4 *, Vec4 *);
extern void func_0038D640(Vec4 *, Vec4 *, Vec4 *);
extern void func_003C48A8(Vec4 *, Vec4 *);

/* Rotates the hero's orientation angles at +0xB0 by the extra rotation (x, y, z). */
void func_L39_006331D0(u8 *hero, f32 x, f32 y, f32 z) {
    Vec4 angles;
    Vec4 extra[4];
    Vec4 current[4];

    angles.f[0] = x;
    angles.f[1] = y;
    angles.f[2] = z;
    func_0038D328(extra, &angles);
    func_0038D328(current, (Vec4 *)(hero + 176));
    func_0038D640(current, current, extra);
    func_003C48A8(current, (Vec4 *)(hero + 176));
}
/* localdecomp:end func_L39_006331D0 */

/* localdecomp:start func_L39_00633250 */
extern void func_L39_006331D0(u8 *m, f32 x, f32 y, f32 z);

extern void func_0038D028(Vec4 *out, void *a, void *b);
extern f32 func_0038D160(f32 x, f32 y);
extern f32 func_L01_00448728(f32 *out, void *a, void *b, f32 f0, f32 f1, f32 f2, f32 f3);

/* Springs the hero's yaw, within his own frame, towards the stick direction: gain, damping and
   cap set the spring, and spring_mode is its mode. */
void func_L39_00633250(u8 *hero, void *spring_mode, f32 gain, f32 damping, f32 cap) {
    Vec4 local_stick;
    f32 turn;
    f32 target_yaw;
    f32 zero = 0.0f;
    func_0038D028(&local_stick, hero + 4032, hero + 96);
    target_yaw = func_0038D160(local_stick.f[0], local_stick.f[1]);
    turn = zero;
    *(f32 *)(hero + 4056) = func_L01_00448728(&turn, hero + 4052, spring_mode, target_yaw, gain, damping, cap);
    ((void (*)(void *hero, f32 gain, f32 damping, f32 cap))func_L39_006331D0)(hero, zero, zero, turn);
}
/* localdecomp:end func_L39_00633250 */

/* localdecomp:start func_L39_00633308 */
extern void func_L39_00633250(u8 *self, void *arg, f32 a, f32 b, f32 c);

/* Turns the hero towards his wanted heading with an angle spring (gain, damping, cap). While
   +0x1310 is set and he is strafing or has pressed the button, without held item 10, the gain
   and cap are raised to minimum values. */
void func_L39_00633308(View_00633428 *view, s32 spring_mode, f32 gain, f32 damping, f32 cap) {
    u8 *hero = (u8 *)view;

    if (*(s32 *)(hero + 0x1310) != 0) {
        if (view->special != 0 || func_L01_004606E8(0x28, 2, 0, *(void **)(hero + 0x2534)) != 0) {
            if (func_L39_006212E8(view) != 10) {
                if (gain < 0.2880000174f) {
                    gain = 0.2880000174f;
                }
                if (cap < 1.0471977f) {
                    cap = 1.0471977f;
                }
            }
        }
    }
    if (hero[0x1A06] != 0) {
        ((void (*)(u8 *, f32, f32, f32, void *))func_L39_00633250)(hero, gain, damping, cap, (void *)spring_mode);
    } else {
        *(f32 *)(hero + 0xFD8) = ((f32 (*)(f32 *, f32, void *, f32, f32, f32, void *))func_L01_00448728)((f32 *)(hero + 0xB8), *(f32 *)(hero + 0xFD0), hero + 0xFD4, gain, damping, cap, (void *)spring_mode);
    }
}
/* localdecomp:end func_L39_00633308 */

/* localdecomp:start func_L39_00633428 */
extern void func_L39_00633308(View_00633428 *, s32, f32, f32, f32);

/* Picks turn spring values from the stick magnitude (with other values for the alternate flag
   and for two kinds of the current entry) and turns the hero with them. */
void func_L39_00633428(View_00633428 *hero)
{
    f32 stick = hero->speed;
    f32 gain;
    f32 damping;
    f32 cap;
    s32 kind;
    if (stick == 1.0f) {
        gain = 0.0316800028f;
    } else {
        gain = stick * 0.0288000014f;
        if (gain > 0.0316800028f)
            gain = 0.0316800028f;
        if (gain < 0.0144000007f)
            gain = 0.0144000007f;
    }
    if (hero->speed == 1.0f) {
        cap = 0.1117010787f;
    } else {
        cap = stick * 0.0767944902f;
        if (cap > 0.1117010787f)
            cap = 0.1117010787f;
        if (cap < 0.0383972451f)
            cap = 0.0383972451f;
    }
    damping = 0.3888000250f;
    if (hero->alternate) {
        gain = 0.0504000038f;
        cap = 0.2338741273f;
    }
    kind = -1;
    if (hero->mode == 2)
        kind = hero->kind;
    if (kind == 1 || kind == 9) {
        if (hero->special && !hero->alternate) {
            if (stick > 0.95f) {
                gain = 0.0244800020f;
                damping = 0.2592000067f;
                cap = 0.174532935f;
            } else {
                gain = stick * 0.0129600000f;
                damping = 0.2160000205f;
                cap = stick * 0.0942477882f;
            }
        }
    }
    func_L39_00633308(hero, 0, gain, damping, cap);
}
/* localdecomp:end func_L39_00633428 */

/* localdecomp:start func_L39_00633620 */
extern f32 func_003C4138(f32 *, f32, f32);
/* Moves the hero's current speed towards the target speed, by step accel when speeding up and
   decel when slowing down. */
void func_L39_00633620(u8 *hero, f32 accel, f32 decel) {
    f32 target = *(f32 *)(hero + 4016);
    if (*(f32 *)(hero + 4020) < target) {
        func_003C4138((f32 *)(hero + 4020), target, accel);
    } else {
        func_003C4138((f32 *)(hero + 4020), target, decel);
    }
}
/* localdecomp:end func_L39_00633620 */

/* localdecomp:start func_L39_00633670 */
extern void func_0038D028(Vec4 *out, void *a, void *b);

extern f32 func_0038D098(f32 x);
extern f32 func_0038D0B0(f32 x);
extern void func_00382760(Vec4 *out, f32 a, f32 b, f32 c);

/* Sets the hero's velocity from his current speed. With normal gravity it points along the given
   yaw (his own yaw if that is above pi) and the pitch at +0x2B4; otherwise along forward in his
   frame. */
void func_L39_00633670(u8 *hero, f32 angle) {
    Vec4 velocity;
    Vec4 forward;
    f32 speed;
    f32 yaw;
    f32 zero;
    yaw = *(f32 *)(hero + 184);
    if (angle <= 3.1415927f) {
        yaw = angle;
    }
    speed = *(f32 *)(hero + 4020);
    if (*(u8 *)(hero + 6662) != 0) {
        zero = 0.0f;
        forward.f[0] = func_0038D098(zero) * speed;
        forward.f[1] = func_0038D0B0(zero) * speed;
        forward.f[2] = zero;
        ((void (*)(Vec4 *out, Vec4 *a, void *b))func_0038D028)(&forward, &forward, hero + 32);
        velocity = forward;
    } else {
        func_00382760(&velocity, speed, yaw, *(f32 *)(hero + 692));
    }
    *(u128_t *)(hero + 288) = velocity.q;
}
/* localdecomp:end func_L39_00633670 */

/* localdecomp:start func_L39_00633728 */
extern void func_0038CF68(void *, f32);
/* Sets the length of the vector at +0x120 (the velocity) to the value at +0xFB4 (the current
   speed). */
void func_L39_00633728(S630 *hero) {
    func_0038CF68(hero->sub, hero->f);
}
/* localdecomp:end func_L39_00633728 */
