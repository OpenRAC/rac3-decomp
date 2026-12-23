#include "common.h"

/* localdecomp:start func_L39_0064AA70 */
#include "vu0.h"

typedef int u128_0064AA70 __attribute__((mode(TI)));

typedef union Buf_0064AA70 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} Buf_0064AA70;

typedef struct VT_0064AA70 {
    u8 pad0[0x30];
    void (*fn30)(void *);
} VT_0064AA70;

typedef struct Anim_0064AA70 {
    u8 pad0[0x41];
    u8 b41;
    u8 b42;
    u8 b43;
} Anim_0064AA70;

typedef struct Glob_0064AA70 {
    u8 pad0[0xA4];
    u8 bA4[4];
} Glob_0064AA70;

extern Glob_0064AA70 D_001A5810;
extern u8 D_L39_004997E0[];
extern u8 D_L39_00483A00[];
extern s32 D_L39_00246018;

extern s32 func_L39_006384C0(void *, f32, f32, f32);
extern s32 func_L39_00638DF0(void *);
extern void func_L39_00632D78(void *, s32, f32);
extern void func_L39_00633308(void *, s32, f32, f32, f32);
extern void func_L39_0062B4A8(void *, s32, s32, s32, f32);
extern void func_L39_0062B740(void *, f32, f32, f32, f32);
extern void func_L39_00633620(void *, f32, f32);
extern void func_L39_0062D0C8(void *, f32);
extern void func_L39_00632A20(void *, void *, void *, f32);
extern void func_L39_006314E0(void *, s32);
extern void func_L39_00633748(void *);

/* Decodes the protected 32-bit value whose one-byte handle is at handle: gathers eight bytes
   from the table and removes the XOR mask made from the handle's address. An empty handle gives
   0. */
static inline u32 Dec_0064AA70(u8 *handle) {
    Buf_0064AA70 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Returns whether the protected value at handle equals value. */
static inline s32 DecEq_0064AA70(u8 *handle, s32 value) {
    return Dec_0064AA70(handle) == value;
}

/* Returns whether the hero is in state 1 or 0x1D, or either flag at +0x24FE and +0x2500 is set. */
static inline s32 Busy_0064AA70(u8 *hero) {
    return DecEq_0064AA70(hero + 0x19E4, 1) || DecEq_0064AA70(hero + 0x19E4, 0x1D) ||
           hero[0x24FE] != 0 || hero[0x2500] != 0;
}

/* Decodes the protected float whose one-byte handle is at handle; an empty handle gives 0. */
static inline f32 DecF_0064AA70(u8 *handle) {
    Buf_0064AA70 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0.0f;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return buf.f[1];
}

/* Returns whether the protected float at handle equals value. */
static inline s32 DecFEq_0064AA70(u8 *handle, f32 value) {
    return DecF_0064AA70(handle) == value;
}

/* Decodes the protected 16-bit value whose one-byte handle is at handle (from the second,
   smaller table); an empty handle gives 0. */
static inline u16 Dec2_0064AA70(u8 *handle) {
    Buf_0064AA70 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = D_L39_00483A00[((k + i) & 7) * 209 + m];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* State handler for the standing and crouching states: faces the hero along the camera or stick,
   plays the turn-on-the-spot or idle animation, brakes to a stop (or accelerates in state 3) and
   moves the hero. */
void func_L39_0064AA70(u8 *hero) {
    f32 turn_rate;
    f32 deceleration;
    s32 sequence;
    s32 blend_frames;
    u8 busy;

    if (DecEq_0064AA70(hero + 0x19E7, 0x76) && DecEq_0064AA70(hero + 0x19E4, 0x90)) {
        (*(VT_0064AA70 **)(hero + 0x14))->fn30(hero);
        return;
    }
    func_L39_006384C0(hero, 3.7f, 0.0f, 0.35f);
    if (D_001A5810.bA4[*(s32 *)(hero + 0x2544)] != 0 ||
        ((busy = Busy_0064AA70(hero)) != 0 && (hero[0x1A0A] != 0 || hero[0x1A14] == 0))) {
        *(u128_0064AA70 *)(hero + 0xFC0) = *(u128_0064AA70 *)(hero + 0x11A0);
        *(f32 *)(hero + 0xFD0) = *(f32 *)(hero + 0x11E0);
    } else if (*(s16 *)(hero + 0x3E4) != 0) {
        *(u128_0064AA70 *)(hero + 0xFC0) = *(u128_0064AA70 *)(hero + 0x23C0);
        *(f32 *)(hero + 0xFD0) = *(f32 *)(hero + 0x23B8);
    } else {
        func_L39_00632D78(hero, 0, 1.0f);
    }
    if (DecEq_0064AA70(hero + 0x19E4, 3)) {
        if (func_L39_00638DF0(hero) != 0) {
            return;
        }
    }
    if (hero[0x24FE] == 0 && *(s16 *)(hero + 0x320) == 0) {
        if (DecEq_0064AA70(hero + 0x19E4, 4) || DecEq_0064AA70(hero + 0x19E4, 1) ||
            DecEq_0064AA70(hero + 0x19E4, 0x1D) || hero[0x24FD] != 0) {
            if (DecEq_0064AA70(hero + 0x19E4, 4)) {
                func_L39_00633308(hero, 0, 0.00288000028f, 0.100800008f, 0.139626354f);
            } else {
                func_L39_00633308(hero, 0, 0.0532800034f, 0.187199995f, 0.244346097f);
            }
            turn_rate = *(f32 *)(hero + 0xFD4);
            if (0.00698131742f < fabs_asm(turn_rate)) {
                sequence = turn_rate < 0.0f;
                if (DecEq_0064AA70(hero + 0x19E4, 4) || hero[0x24FD] != 0) {
                    sequence += 14;
                } else {
                    sequence = 3;
                }
                if ((*(Anim_0064AA70 **)(hero + 0x2524))->b43 != sequence &&
                    ((*(Anim_0064AA70 **)(hero + 0x2524))->b43 != 40 || 21.0f <= *(f32 *)(hero + 0x628))) {
                    blend_frames = 7;
                    if (DecFEq_0064AA70(hero + 0x2476, 1.0f)) {
                        blend_frames = 10;
                    }
                    if (DecEq_0064AA70(hero + 0x19EA, 0x22) || DecEq_0064AA70(hero + 0x19E7, 0x22)) {
                        blend_frames = 12;
                    }
                    if (DecEq_0064AA70(hero + 0x19EA, 0x85) || DecEq_0064AA70(hero + 0x19E7, 0x85)) {
                        blend_frames = 12;
                    }
                    if (DecEq_0064AA70(hero + 0x19E7, 0x13)) {
                        blend_frames = 11;
                    }
                    if (DecEq_0064AA70(hero + 0x19EA, 6) || DecEq_0064AA70(hero + 0x19EA, 0x2C)) {
                        blend_frames = 15;
                    }
                    if (DecEq_0064AA70(hero + 0x19EB, 4) && hero[0x14AC] >= 5) {
                        blend_frames = 11;
                    }
                    if (sequence == 3) {
                        func_L39_0062B4A8(hero, 3, D_L39_00246018, 0, blend_frames);
                    } else {
                        func_L39_0062B4A8(hero, sequence, 0, 0, blend_frames);
                    }
                    *(f32 *)(hero + 0x610) = fabs_asm(*(f32 *)(hero + 0xFD4)) * 5.0f / 6.0f / 0.0663225204f;
                    if (*(f32 *)(hero + 0x610) < 0.55f) {
                        *(f32 *)(hero + 0x610) = 0.55f;
                    }
                    if (2.5f < *(f32 *)(hero + 0x610)) {
                        *(f32 *)(hero + 0x610) = 2.5f;
                    }
                }
            } else if (turn_rate == 0.0f && hero[0x1A07] == 0) {
                if (DecEq_0064AA70(hero + 0x19E4, 4) || hero[0x24FD] != 0) {
                    sequence = 13;
                } else {
                    sequence = 0;
                }
                if ((*(Anim_0064AA70 **)(hero + 0x2524))->b43 != sequence) {
                    func_L39_0062B4A8(hero, sequence, 0, 0, 6.0f);
                }
            }
        }
    }
    *(s32 *)(hero + 0xFB0) = 0;
    if (DecEq_0064AA70(hero + 0x19E4, 3)) {
        f32 t = *(f32 *)(hero + 0x1AC) + 1.0f;
        Anim_0064AA70 *an;
        if (1.0f < t) {
            t = 1.0f;
        }
        deceleration = t * 0.0108000003f;
        *(f32 *)(hero + 0x2484) = deceleration;
        an = *(Anim_0064AA70 **)(hero + 0x2524);
        if (an->b42 == an->b43) {
            f32 q = *(f32 *)(hero + 0x1A4) / deceleration;
            if (4.0f < q && (f32)an->b41 < 5.5f) {
                func_L39_0062B740(hero, 13.0f, q, 0.5f, -1.0f);
                if (1.1f < *(f32 *)(hero + 0x610)) {
                    *(f32 *)(hero + 0x610) = 1.1f;
                }
            } else if (6.5f < (f32)(*(Anim_0064AA70 **)(hero + 0x2524))->b41) {
                *(f32 *)(hero + 0x610) = 1.0f;
            }
        }
    } else if (DecEq_0064AA70(hero + 0x19E4, 4) || hero[0x24FD] != 0) {
        deceleration = 0.0108000003f;
    } else {
        deceleration = 0.00708000083f;
    }
    func_L39_00633620(hero, 0.0f, deceleration);
    qzero(hero + 0x120);
    func_L39_0062D0C8(hero, deceleration);
    if (hero[0x377] != 0 && (Dec2_0064AA70(hero + 0x1A40) >> 14) & 1) {
        if (0.2f < *(f32 *)(hero + 0x2AC)) {
            func_L39_00632A20(hero, hero + 0x120, hero + 0x150, 0.00879999995f);
            return;
        }
        func_L39_00632A20(hero, hero + 0x120, hero + 0x120, 0.0216000006f);
        if (*(s32 *)(hero + 0x2CC) != 0) {
            *(u128_0064AA70 *)(hero + 0xA0) = *(u128_0064AA70 *)(hero + 0x260);
            *(f32 *)(hero + 0x2AC) = 0.0f;
            *(s16 *)(hero + 0x2DE) = 0;
        }
        return;
    }
    func_L39_006314E0(hero, 0);
    if (*(s16 *)(hero + 0x2DE) != 0) {
        func_L39_00632A20(hero, hero + 0x120, hero + 0x160, 0.0100000007f);
        func_L39_00633748(hero);
    } else {
        func_L39_00632A20(hero, hero + 0x120, hero + 0x120, 0.0216000006f);
    }
}
/* localdecomp:end func_L39_0064AA70 */

/* localdecomp:start func_L39_0064BC28 */
#include "vu0.h"

typedef struct Q_0064BC28 {
    f32 x, y, z, w;
} Q_0064BC28 __attribute__((aligned(16)));

typedef struct Self_0064BC28 {
    u8 pad0[0x20 - 0x0];
    /* 0x20 */ Q_0064BC28 q20;
    u8 pad30[0xA8 - 0x30];
    /* 0xA8 */ f32 fA8;
    u8 padAC[0xB8 - 0xAC];
    /* 0xB8 */ f32 fB8;
    u8 padBC[0x120 - 0xBC];
    /* 0x120 */ f32 f120;
    u8 pad124[0x160 - 0x124];
    /* 0x160 */ f32 f160;
    u8 pad164[0x1A4 - 0x164];
    /* 0x1A4 */ f32 f1A4;
    u8 pad1A8[0x2C0 - 0x1A8];
    /* 0x2C0 */ f32 f2C0;
    u8 pad2C4[0x2C8 - 0x2C4];
    /* 0x2C8 */ s32 w2C8;
    u8 pad2CC[0x2DE - 0x2CC];
    /* 0x2DE */ s16 h2DE;
    u8 pad2E0[0x324 - 0x2E0];
    /* 0x324 */ s32 w324;
    u8 pad328[0x33A - 0x328];
    /* 0x33A */ s16 h33A;
    u8 pad33C[0x3D0 - 0x33C];
    /* 0x3D0 */ Q_0064BC28 q3D0;
    u8 pad3E0[0x3E4 - 0x3E0];
    /* 0x3E4 */ s16 h3E4;
    /* 0x3E6 */ u8 b3E6;
    u8 pad3E7[0x3E8 - 0x3E7];
    /* 0x3E8 */ f32 f3E8;
    u8 pad3EC[0x474 - 0x3EC];
    /* 0x474 */ s32 w474;
    /* 0x478 */ s32 w478;
    u8 pad47C[0xFB0 - 0x47C];
    /* 0xFB0 */ f32 fFB0;
    u8 padFB4[0xFC0 - 0xFB4];
    /* 0xFC0 */ Q_0064BC28 qFC0;
    /* 0xFD0 */ f32 fFD0;
    u8 padFD4[0xFD8 - 0xFD4];
    /* 0xFD8 */ f32 fFD8;
    u8 padFDC[0x1310 - 0xFDC];
    /* 0x1310 */ s32 w1310;
    u8 pad1314[0x1410 - 0x1314];
    /* 0x1410 */ Q_0064BC28 q1410;
    u8 pad1420[0x1428 - 0x1420];
    /* 0x1428 */ f32 f1428;
    /* 0x142C */ u8 b142C;
    u8 pad142D[0x142F - 0x142D];
    /* 0x142F */ u8 b142F;
    /* 0x1430 */ s32 w1430;
    u8 pad1434[0x15A0 - 0x1434];
    /* 0x15A0 */ Q_0064BC28 q15A0;
    /* 0x15B0 */ f32 f15B0;
    u8 pad15B4[0x19E4 - 0x15B4];
    /* 0x19E4 */ u8 b19E4;
    /* 0x19E5 */ u8 b19E5;
    u8 pad19E6[0x1A05 - 0x19E6];
    /* 0x1A05 */ u8 b1A05;
    /* 0x1A06 */ u8 b1A06;
    u8 pad1A07[0x2468 - 0x1A07];
    /* 0x2468 */ f32 f2468;
    u8 pad246C[0x248C - 0x246C];
    /* 0x248C */ f32 f248C;
    u8 pad2490[0x2534 - 0x2490];
    /* 0x2534 */ s32 p2534;
} Self_0064BC28;

typedef union Buf_0064BC28 {
    u8 b[16];
    u32 w[4];
} Buf_0064BC28;

extern u8 D_L39_004997E0[];

extern void func_L39_00647C48(u8 *state, s32 period, s32 threshold);
extern void func_L39_00647E10(u8 *state, s32 period, s32 threshold);
extern s32 func_L01_004606E8(s32, s32, s32, s32);
extern s32 func_L39_006212E8(void *);
extern f32 func_L01_00460818(s32, s32);
extern f32 func_0038DBA0(f32, f32);
extern void func_L39_00633160(void *);
extern void func_L31_004F3CA0_0064BC28(void *, f32, f32);
extern f32 func_L39_00632818(void *, void *);
extern void func_L39_00637D38(u8 *g);
extern void func_L39_00633308(void *, s32, f32, f32, f32);
extern void func_L39_00633428(void *);
extern void func_L39_00633CF8(void *);
extern void func_L30_004F4800_0064BC28(void *);
extern void func_L39_00633670(u8 *self, f32 angle);
extern void func_L39_00633728(void *, void *);
extern void func_L39_006314E0(void *, s32);
extern void func_L39_00633748(void *);

/* reads a protected 32-bit value stored as an index byte at q */
static __inline__ u32 get_state_0064BC28(u8 *q) {
    u32 dec;

    if (*q == 0) {
        dec = 0;
    } else {
        Buf_0064BC28 buf;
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
    return dec;
}

/* State handler for walking: makes water effects, detects a sharp turn-around, turns and
   accelerates the hero according to the stick and camera mode, and moves him. */
void func_L39_0064BC28(Self_0064BC28 *hero) {
    s32 wet;
    f32 water_depth;
    f32 accel_scale;
    f32 accel;
    f32 decel;
    f32 turn;

    wet = 0;
    water_depth = hero->f2C0 - hero->fA8;
    if (hero->w2C8 != 0 && water_depth < 0.25f) {
        wet = 1;
    }
    if (water_depth < 0.5f || wet != 0) {
        if (0.020000001f < hero->f1A4) {
            func_L39_00647C48((u8 *)hero, 0, 2);
        }
        if (0.010000001f < hero->f1A4) {
            func_L39_00647E10((u8 *)hero, 2, 4);
        }
    }
    if (!((hero->h3E4 != 0 ||
         (hero->w1310 == 1 && func_L01_004606E8(0x28, 2, 0, hero->p2534) != 0 &&
          func_L39_006212E8(hero) != 10)) &&
        (get_state_0064BC28(&hero->b19E4) ^ 0x10) != 0)) {
        f32 x;

        if (hero->f1A4 < 0.034f) {
            hero->b142C = 1;
            if (2.0943952f < fabs_asm(hero->fFD8) && hero->f2468 == 1.0f) {
                hero->b142F = 1;
            }
        }
        x = func_L01_00460818(1, hero->p2534);
        if (1.9198622f < func_0038DBA0(x, func_L01_00460818(7, hero->p2534)) &&
            1.2217305f < fabs_asm(hero->fFD8) && hero->f2468 == 1.0f) {
            hero->b142F = 1;
            hero->b142C = 1;
        }
        if (fabs_asm(hero->fFD8) < 0.08726646f) {
            hero->b142C = 0;
        }
    }
    if (hero->w324 < 2 && 1.5707964f < fabs_asm(hero->fFD8) && hero->b3E6 != 0) {
        hero->b142F = 1;
        hero->b142C = 1;
    }
    if (hero->b142F != 0 && fabs_asm(hero->fFD8) < 0.06981317f) {
        hero->b142F = 0;
    }
    if (hero->f2468 < 0.2f) {
        if (hero->w1430 != 0) {
            hero->b142F = 1;
        }
        hero->qFC0 = hero->q1410;
        hero->fFD0 = hero->f1428;
        hero->fFB0 = 0.0f;
    } else {
        s32 v;

        func_L39_00633160(hero);
        v = -1;
        if (hero->w474 == 2) {
            v = hero->w478;
        }
        if (v == 10 && (hero->f248C == 1.0f || hero->w1430 != 0) && hero->b1A05 == 0) {
            hero->q1410 = hero->qFC0;
            hero->f1428 = hero->fFD0;
            hero->w1430 = 1;
        } else {
            hero->q1410 = hero->q20;
            hero->f1428 = hero->fB8;
        }
    }
    if (0.0f < hero->f15B0) {
        func_L31_004F3CA0_0064BC28(hero, 0.7f, 0.0f);
        {
            Q_0064BC28 tmp;

            tmp = hero->q15A0;
            hero->fFB0 = hero->fFB0 + func_L39_00632818(hero, &tmp);
        }
        if (hero->fFB0 < 0.014f) {
            hero->fFB0 = 0.014f;
        }
        qzero(&hero->q15A0);
    }
    accel_scale = 1.0f;
    if (((hero->h3E4 != 0 ||
         (hero->w1310 == 1 && func_L01_004606E8(0x28, 2, 0, hero->p2534) != 0 &&
          func_L39_006212E8(hero) != 10)) &&
        (get_state_0064BC28(&hero->b19E4) ^ 0x10) != 0)) {
        func_L39_00637D38((u8 *)hero);
    } else {
        hero->f3E8 = hero->fB8;
        hero->q3D0 = hero->q20;
        if ((get_state_0064BC28(&hero->b19E5) ^ 1) == 0 && hero->b142F == 0 && hero->b1A05 == 0) {
            func_L39_00633308(hero, 0, 0.053280003f, 0.1872f, 0.2443461f);
        } else {
            f32 a = fabs_asm(hero->fFD8);

            if (hero->f2468 < 0.9f || (hero->b1A05 != 0 && hero->b142F == 0)) {
                if (0.7853982f < a) {
                    accel_scale = 0.0f;
                }
            }
            func_L39_00633428(hero);
        }
    }
    func_L39_00633CF8(hero);
    func_L30_004F4800_0064BC28(hero);
    if (hero->b142F != 0) {
        f32 lim = 0.14500001f - fabs_asm(hero->fFD8) * 0.11000001f / 3.1415927f;

        if (lim < 0.0f) {
            lim = 0.0f;
        }
        if (lim < hero->fFB0) {
            hero->fFB0 = lim;
        }
    }
    accel = accel_scale * 0.014800001f;
    decel = 0.012f;
    if (hero->b142F != 0) {
        f32 k = 2.6179938f - hero->fFD8;

        if (1.0f < k) {
            k = 1.0f;
        }
        if (k < 0.2f) {
            k = 0.2f;
        }
        hero->fFB0 = hero->fFB0 * k;
        decel = 0.0068000006f;
    }
    turn = fabs_asm(hero->fFD8);
    if (hero->f2468 < 0.75f && 0.61086524f < turn) {
        f32 k = 1.0f - turn * 0.4f;

        if (k < 0.0f) {
            k = 0.0f;
        }
        hero->fFB0 = hero->fFB0 * k;
    }
    func_L39_00633620((u8 *)hero, accel, decel);
    if (hero->b142C != 0 || ((hero->h3E4 != 0 ||
         (hero->w1310 == 1 && func_L01_004606E8(0x28, 2, 0, hero->p2534) != 0 &&
          func_L39_006212E8(hero) != 10)) &&
        (get_state_0064BC28(&hero->b19E4) ^ 0x10) != 0)) {
        if (hero->b1A06 == 0) {
            func_L39_00633670((u8 *)hero, ((hero->h3E4 != 0 ||
         (hero->w1310 == 1 && func_L01_004606E8(0x28, 2, 0, hero->p2534) != 0 &&
          func_L39_006212E8(hero) != 10)) &&
        (get_state_0064BC28(&hero->b19E4) ^ 0x10) != 0) ? hero->f3E8 : hero->fFD0);
        } else if (((hero->h3E4 != 0 ||
         (hero->w1310 == 1 && func_L01_004606E8(0x28, 2, 0, hero->p2534) != 0 &&
          func_L39_006212E8(hero) != 10)) &&
        (get_state_0064BC28(&hero->b19E4) ^ 0x10) != 0)) {
            func_L39_00633728(hero, &hero->q3D0);
        } else {
            func_L39_00633728(hero, &hero->qFC0);
        }
    } else {
        func_L39_00633670((u8 *)hero, 99999.0f);
    }
    func_L39_006314E0(hero, 0);
    if (hero->h33A != 0) {
        func_L39_006384C0(hero, 5.0f, 0.2f, 0.35f);
    }
    if (hero->h2DE != 0) {
        func_L39_00632A20(hero, &hero->f120, &hero->f160, 0.010000001f);
        func_L39_00633748(hero);
    } else {
        func_L39_00632A20(hero, &hero->f120, &hero->f120, 0.0216f);
    }
}
/* localdecomp:end func_L39_0064BC28 */
