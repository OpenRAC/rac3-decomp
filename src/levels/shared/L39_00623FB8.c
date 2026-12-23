#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 b0;
    u8 b1;
    u8 b2;
} S_00627EF8;

/* declared by functions of L39_00622990.c, which this file was cut from */
extern u8 D_L39_004997E0[];
extern void func_L39_00623FB8(void *);
extern void func_L39_006244E0(u8 *);

/* localdecomp:start func_L39_00623FB8 */
extern u8 D_L39_004997E0[];
extern f32 func_003C4138(f32 *, f32, f32);
extern f32 func_L01_004482A0_00623FB8(f32, f32, f32, f32, void *, void *);
extern f32 func_0038CF38(void *, void *);

typedef union Buf_00623FB8 {
    u8 b[8];
    u32 w[2];
} Buf_00623FB8;

/* Sets the targets of the hero's three collision sizes (probably) from the table at +0x2520,
   adjusted for special states, and eases the current values towards them. */
void func_L39_00623FB8(void *hero_arg) {
    u8 *hero = hero_arg;
    Buf_00623FB8 raw;
    f32 *sizes = *(f32 **)(hero + 0x2520);

    *(f32 *)(hero + 0x1E8) = sizes[5];
    *(f32 *)(hero + 0x1EC) = sizes[6];
    *(f32 *)(hero + 0x1F0) = sizes[4];
    if ((({
        u8 *q = hero + 0x19E6;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = raw.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            a = raw.w[0] ^ (u32)q;
            raw.w[0] = a;
            raw.w[1] ^= a;
            r = raw.w[1];
        }
        r;
    }) ^ 4) == 0) {
        if (*(s16 *)(hero + 0x14BC) < *(s32 *)(hero + 0x2F0) && hero[0x14AE] == 0) {
            *(f32 *)(hero + 0x1EC) = *(f32 *)(hero + 0x14C8);
        }
    } else if ((({
        u8 *q = hero + 0x19E4;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = raw.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            a = raw.w[0] ^ (u32)q;
            raw.w[0] = a;
            raw.w[1] ^= a;
            r = raw.w[1];
        }
        r;
    }) ^ 6) == 0) {
        *(f32 *)(hero + 0x1EC) = (*(f32 **)(hero + 0x2520))[7];
    } else if ((({
        u8 *q = hero + 0x19E4;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = raw.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            a = raw.w[0] ^ (u32)q;
            raw.w[0] = a;
            raw.w[1] ^= a;
            r = raw.w[1];
        }
        r;
    }) ^ 4) == 0 || hero[0x24FD] != 0) {
        *(f32 *)(hero + 0x1E8) = 0.8f - (*(f32 **)(hero + 0x2520))[4];
    } else if ((({
        u8 *q = hero + 0x19E4;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = raw.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            a = raw.w[0] ^ (u32)q;
            raw.w[0] = a;
            raw.w[1] ^= a;
            r = raw.w[1];
        }
        r;
    }) ^ 0x7E) == 0) {
        *(f32 *)(hero + 0x1F0) = 0.8f;
    }
    if (hero[0x216] == 0 || (({
        u8 *q = hero + 0x19E8;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = raw.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            a = raw.w[0] ^ (u32)q;
            raw.w[0] = a;
            raw.w[1] ^= a;
            r = raw.w[1];
        }
        r;
    }) ^ 0x12) == 0 || (({
        u8 *q = hero + 0x19EB;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = raw.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            a = raw.w[0] ^ (u32)q;
            raw.w[0] = a;
            raw.w[1] ^= a;
            r = raw.w[1];
        }
        r;
    }) ^ 0x12) == 0 ||
        *(f32 *)(hero + 0x1E4) < (*(f32 **)(hero + 0x2520))[6] - 0.17f || (({
        u8 *q = hero + 0x19E6;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = raw.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            a = raw.w[0] ^ (u32)q;
            raw.w[0] = a;
            raw.w[1] ^= a;
            r = raw.w[1];
        }
        r;
    }) ^ 0x11) == 0 ||
        hero[0x374] != 0 || func_0038CF38(hero + 0x1D0, hero + 0xA0) > *(f32 *)(hero + 0x1F4) * 0.5f) {
        func_003C4138((f32 *)(hero + 0x1E0), *(f32 *)(hero + 0x1E8), 0.024f);
        func_003C4138((f32 *)(hero + 0x1E4), *(f32 *)(hero + 0x1EC), 0.024f);
        func_L01_004482A0_00623FB8(*(f32 *)(hero + 0x1F0), 0.028800001f, 0.43200004f, 0.080000006f, hero + 0x1F4, hero + 0x1F8);
    }
}
/* localdecomp:end func_L39_00623FB8 */

/* localdecomp:start func_L39_006244E0 */
/* decode step as Dec16_00629098 in this file (same loop and (b >> 16) / ... step), inlined by hand, returning byte 4 */
typedef union Buf_006244E0 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} Buf_006244E0;

typedef struct { u8 pad0[0x18]; void *f18; u8 pad1C[0x24]; u8 v40[8]; f32 f48; } S_006244E0;

extern u8 D_L39_004997E0[];
extern s32 D_L39_0024112C;
extern S_006244E0 D_L39_0025F740;
extern void func_L39_0062A4C0(u8 *);
extern s32 func_L39_00634E58(u8 *, void *, f32, f32);
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern s32 func_L39_005B8928(void *);

/* When the protected byte at +0x1A18 is 0, runs func_L39_0062A4C0 and, every third frame
   (staggered per player), probes the ground below the hero: records its slope and whether it is
   on an object. */
void func_L39_006244E0(u8 *hero) {
    u8 *slot = hero + 0x1A18;
    u8 value;

    if (*slot == 0) {
        value = 0;
    } else {
        Buf_006244E0 raw;
        u32 a;
        u32 b;
        s32 n;
        s32 k;
        s32 m;
        s32 i;
        u8 *d;

        n = *slot;
        k = ((u32)slot - n) & 7;
        m = n + 1;
        d = raw.b;
        for (i = 0; i < 24; i += 3) {
            *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
        }
        a = raw.w[0] ^ (u32)slot;
        b = raw.w[1] ^ a;
        raw.w[0] = a;
        raw.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
        value = raw.b[4];
    }
    if (value == 0) {
        func_L39_0062A4C0(hero);
        if ((D_L39_0024112C + hero[0x24C9]) % 3 == 0) {
            hero[0x214] = 0;
            hero[0x215] = 0;
            *(f32 *)(hero + 0x208) = 4.0f;
            if (func_L39_00634E58(hero, hero + 0x208, 0.7f, 4.0f) != 0) {
                *(f32 *)(hero + 0x210) = func_0038D160(D_L39_0025F740.f48, func_0038CED8(D_L39_0025F740.v40));
                if (D_L39_0025F740.f18 != 0) {
                    hero[0x215] = 1;
                    if (func_L39_005B8928(D_L39_0025F740.f18) != 0) {
                        hero[0x214] = 1;
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006244E0 */
