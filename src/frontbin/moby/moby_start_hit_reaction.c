#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern f32 func_003C50E8(s32 a, s32 b, s32 c);
/* --- end of declarations from other files --- */

typedef int Q_3BFEF0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3BFEF0;
typedef struct { f32 m[4][4]; s32 c[4]; f32 uv[8]; long gs[4]; } P_3BFEF0;
extern V_3BFEF0 D_00222400;
extern f32 D_001D9180[2];
extern void func_0038D028();
extern void func_003D2DA0();
typedef struct {
    u8 p0[7]; u8 f7; u8 p8[9]; u8 f11; u8 f12; u8 p13; u8 f14; u8 p15; u8 f16; u8 f17; u8 p18[4];
    f32 f1C; f32 f20; f32 f24; f32 f28; f32 f2C; f32 f30; f32 f34; u16 f38; u8 p3A[0x12];
    f32 f4C; f32 f50; f32 f54; u8 p58[8]; f32 f60; f32 f64; u8 p68[4]; s8 f6C; s8 f6D; s8 f6E; s8 f6F;
    u8 p70[2]; s8 f72; s8 f73; u8 p74[2]; u8 f76; u8 p77; u8 f78; u8 f79; u8 f7A; u8 p7B[5];
    f32 f80; f32 f84; f32 f88; u8 p8C[4]; f32 f90; f32 f94;
} E_3C0188;
typedef struct { u8 p0[0x1C]; f32 *f1C; } T_3C0188;
typedef struct {
    u8 p0[0x34]; u16 f34; u8 p36[0xE]; f32 f44; u8 p48[4]; f32 f4C; u8 p50[0x18]; T_3C0188 *f68; u8 p6C[0x2C]; s32 f98;
} O_3C0188;
extern s32 D_001D5BEC_003C56E0;
extern void func_003C4E80(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern void func_003C6368(void *, f32 *, f32 *, f32, f32, f32);
extern f32 func_0038CED8(f32 *);
extern s32 func_003C6068();
extern void func_003C62C8();
extern f32 func_0038D160(f32, f32);
extern void func_0038CFB8(void);
typedef struct { f32 x, y, z, w; } V4_3C0188;
typedef int Q_3C0188 __attribute__((mode(TI)));
/* localdecomp:start func_003C56E0 */
/* the copy of func_003C5A98 */
extern void func_003C3A10(void *, s32, s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern void func_003C4A40(void *, void *);
extern void func_0038CF68_a003C56E0(s32, s32, f32) __asm__("func_0038CF68");
extern f32 func_0038CEA8_a003C56E0(s32) __asm__("func_0038CEA8");
extern void func_0038CE20_a003C56E0(f32 *, void *, f32) __asm__("func_0038CE20");



/* Starts a moby's reaction to a hit of the given kind: picks an animation sequence (the one
   given, a random one of that kind, or the record's default), blends to it, and sets the
   knock-back velocity and facing from direction. Returns 1 if a reaction was started. Same code
   as func_003C5A98. */
s32 func_003C56E0(O_3C0188 *moby, E_3C0188 *reaction, f32 *direction, s32 kind, s32 sequence) {
    u8 cc[2];
    f32 down[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    f32 reversed[4] __attribute__((aligned(16)));
    f32 speed;
    f32 up_speed;
    f32 c;
    f32 d;
    f32 ee;
    f32 f;
    f32 g;
    s32 chosen_sequence;
    s32 started;
    f32 *t;

    t = moby->f68->f1C;
    if (sequence != -1) {
        chosen_sequence = sequence;
    }
    c = reaction->f24;
    d = reaction->f28;
    speed = reaction->f1C;
    up_speed = reaction->f20;
    g = reaction->f2C;
    if (t != 0) {
        reaction->f30 = *t;
        reaction->f34 = *t;
    }
    reaction->f14 = 0;
    started = 1;
    switch (kind) {
    case 1:
    default:
        started = 0;
        reaction->f7 = 0xFF;
        break;
    case 2:
        reaction->f7 = 0xFF;
        if (sequence != -1) {
            func_003C62C8(moby, sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->f78);
            func_003C3A10(moby, sequence, reaction->f78, 2);
            moby->f44 = moby->f4C;
        } else if (func_003C6068((void *)moby, 0, &chosen_sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->f78)) {
            func_003C3A10(moby, chosen_sequence, reaction->f78, 2);
            moby->f44 = moby->f4C;
        } else if (!func_003C6068((void *)moby, 1, &chosen_sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->f78)) {
            if (reaction->f11 != 0xFF) {
                speed *= 0.5f;
                up_speed *= 0.5f;
                ee = reaction->f6C;
                f = reaction->f6D;
                func_003C3A10(moby, reaction->f11, reaction->f78, 2);
                moby->f44 = moby->f4C;
            } else {
                started = 0;
            }
        }
        break;
    case 3:
        reaction->f7 = 0xFF;
        if (sequence != -1) {
            func_003C62C8(moby, sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->f79);
            func_003C3A10(moby, sequence, reaction->f79, 2);
            moby->f44 = moby->f4C;
        } else if (func_003C6068((void *)moby, 1, &chosen_sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->f79)) {
            func_003C3A10(moby, chosen_sequence, reaction->f79, 2);
            moby->f44 = moby->f4C;
        } else if (func_003C6068((void *)moby, 0, &chosen_sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->f79)) {
            func_003C3A10(moby, chosen_sequence, reaction->f79, 2);
            moby->f44 = moby->f4C;
        } else if (reaction->f12 != 0xFF) {
            speed *= 0.75f;
            up_speed *= 0.75f;
            ee = reaction->f6E;
            f = reaction->f6F;
            func_003C3A10(moby, reaction->f12, reaction->f79, 2);
            moby->f44 = moby->f4C;
        } else {
            started = 0;
        }
        break;
    case 6:
        reaction->f7 = 0xFF;
        if (sequence != -1) {
            func_003C62C8(moby, sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[0]);
            func_003C3A10(moby, chosen_sequence, 0, 2);
            moby->f44 = moby->f4C;
        } else if (func_003C6068((void *)moby, 5, &chosen_sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[0])) {
            func_003C3A10(moby, chosen_sequence, 0, 2);
            moby->f44 = moby->f4C;
        } else {
            started = 0;
        }
        break;
    case 4:
        reaction->f7 = 0xFF;
        reaction->f38 |= 1;
        moby->f98 = 0;
        moby->f34 &= 0xEFFF;
        if (sequence != -1) {
            func_003C62C8(moby, sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->f7A);
            func_003C3A10(moby, chosen_sequence, reaction->f7A, 2);
            moby->f44 = moby->f4C;
        } else if (func_003C6068((void *)moby, 3, &chosen_sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->f7A)) {
            func_003C3A10(moby, chosen_sequence, reaction->f7A, 2);
            moby->f44 = moby->f4C;
        } else if (reaction->f16 != 0xFF) {
            ee = reaction->f72;
            f = reaction->f73;
            func_003C3A10(moby, reaction->f16, reaction->f7A, 2);
            moby->f44 = moby->f4C;
        } else {
            started = 0;
        }
        break;
    case 5:
        reaction->f7 = 0xFF;
        reaction->f38 |= 2;
        moby->f98 = 0;
        moby->f34 &= 0xEFFF;
        if (sequence != -1) {
            func_003C62C8(moby, sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[1]);
            func_003C3A10(moby, chosen_sequence, 0, 2);
            moby->f44 = moby->f4C;
        } else if (func_003C6068((void *)moby, 4, &chosen_sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[1])) {
            func_003C3A10(moby, chosen_sequence, 0, 2);
            moby->f44 = moby->f4C;
        } else if (reaction->f17 != 0xFF) {
            speed *= 1.5f;
            up_speed *= 1.5f;
            ee = reaction->f72;
            f = reaction->f73;
            func_003C3A10(moby, reaction->f17, 0, 2);
            moby->f44 = moby->f4C;
        } else {
            started = 0;
        }
        reaction->f90 = 0.125663713f;
        reaction->f94 = 0.50265485f;
        break;
    }
    func_003C4A40(moby, reaction);
    if (started) {
        if (kind != 1) {
            if (D_001D5BEC_003C56E0 != 0) {
                f32 s = func_003C50E8((s32)moby, (s32)direction, 0);
                if (s < 1.0f) s = 1.0f;
                func_003C5180_003C56E0((u8 *)moby + 0x10, down, 0);
                func_0038CF68_a003C56E0((s32)reversed, (s32)direction, -1.0f);
                func_003C4E80(reversed, &reaction->f64);
                {
                    f32 t = func_0038CE68(down, direction);
                    func_0038CF68_a003C56E0((s32)offset, (s32)down, t);
                }
                {
                    Q_3C0188 x, y;
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(V4_3C0188 *)direction));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(V4_3C0188 *)offset));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(V4_3C0188 *)direction) : "j"(x));
                }
                if (func_0038CEA8_a003C56E0((s32)direction) < 1.0f) {
                    func_0038CF68_a003C56E0((s32)direction, (s32)direction, 1.0f);
                }
                func_0038CE20_a003C56E0(&reaction->f80, direction, speed);
                func_0038CF68_a003C56E0((s32)offset, (s32)down, -up_speed * s);
                {
                    Q_3C0188 x, y;
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(V4_3C0188 *)&reaction->f80));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(V4_3C0188 *)offset));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(V4_3C0188 *)&reaction->f80) : "j"(x));
                }
            } else {
                func_003C6368(moby, direction, direction, 5.0f, 0.7853982f, 4.0f);
                if (func_0038CED8(direction) < 1.0f) {
                    ((void (*)(f32 *, f32 *, f32))func_0038CFB8)(direction, direction, 1.0f);
                }
                if (direction[2] < 1.0f) {
                    direction[2] = 1.0f;
                }
                reaction->f80 = direction[0] * speed;
                reaction->f84 = direction[1] * speed;
                reaction->f88 = direction[2] * up_speed;
                reaction->f64 = func_0038DAB8(func_0038D160(direction[0], direction[1]), 3.1415901f);
            }
            if (reaction->f76 != 0 && kind < 4) {
                reaction->f4C = 0.0f;
                reaction->f50 = 0.0f;
                reaction->f54 = -1.0f;
                reaction->f60 = -1.0f;
            } else {
                reaction->f54 = ee;
                reaction->f60 = f;
                reaction->f4C = c;
                reaction->f50 = d;
                reaction->f2C = g;
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003C56E0 */
