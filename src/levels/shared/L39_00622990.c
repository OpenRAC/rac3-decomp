#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 b0;
    u8 b1;
    u8 b2;
} S_00627EF8;

/* localdecomp:start func_L39_00622990 */
typedef int u128_t __attribute__((mode(TI)));

extern u8 D_L39_004997E0[];
extern void func_L01_003F3768(s32);
extern void func_L01_003F3740(s32);
extern s32 func_L39_0062CD88(void *);
extern void func_L39_00621308(void *);
extern void func_0038D328(void *, void *);
extern void func_0038D2A0(void *);
extern void func_0038D5B0(void *, void *);
extern void func_L39_00623FB8(void *);
extern void func_L39_006244E0(u8 *);
extern void func_L39_00624658(void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L39_0063B5E0(void *, s32);
extern void func_L39_00628038(void *, s32);

typedef union Buf_00622990 {
    u8 b[8];
    u32 w[2];
} Buf_00622990;

typedef struct {
    u8 pad0[0x2C];
    void (*f2C)(void *);
    u8 pad30[4];
    void (*f34)(void *, s32, s32, s32, s32);
} Vt_00622990;

typedef struct {
    u8 pad0[0x1FC0];
    f32 ring[32];
    u8 pad2040[0x300];
    s32 idx;
    s32 cnt;
} R_00622990;

typedef struct {
    u8 pad0[0x14];
    Vt_00622990 *vt;
} G_00622990;

/* Runs one hero's per-frame update: saves the old position, calls the class update, records yaw
   and position trails, rebuilds its matrices, updates collision size and ground, and for a local
   hero checks the movement line for a collision that puts him into state 0x76. */
void func_L39_00622990(u8 *hero) {
    u128_t old_point[1];
    Buf_00622990 raw;
    u8 *matrix;
    u8 *inverse_matrix;

    if (hero[0x1A14] != 0) {
        func_L01_003F3768(hero[0x24C9]);
    }
    *(u128_t *)(hero + 0x100) = *(u128_t *)(hero + 0xA0);
    hero[0x1A06] = func_L39_0062CD88(hero);
    *(s32 *)(hero + 0x200) = 0;
    ((G_00622990 *)hero)->vt->f2C(hero);
    if (hero[0x1A14] != 0) {
        old_point[0] = *(u128_t *)(hero + 0xE0);
    }
    ((R_00622990 *)hero)->ring[((R_00622990 *)hero)->idx] = *(f32 *)(hero + 0xB8);
    *(s32 *)(hero + 0x2340) = (*(s32 *)(hero + 0x2340) + 1) % 32;
    *(s32 *)(hero + 0x2344) += 1;
    if (*(s32 *)(hero + 0x2344) > 32) {
        *(s32 *)(hero + 0x2344) = 32;
    }
    func_L39_00621308(hero);
    matrix = hero + 0x20;
    inverse_matrix = hero + 0x60;
    func_0038D328(matrix, hero + 0xB0);
    func_0038D2A0(inverse_matrix);
    func_0038D5B0(inverse_matrix, matrix);
    func_L39_00623FB8(hero);
    func_L39_006244E0(hero);
    func_L39_00624658(hero);
    if (hero[0x1A14] != 0) {
        if (hero[0x216] != 0 && (({
            u8 *q = hero + 0x19E4;
            u32 matrix;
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
                matrix = raw.w[0] ^ (u32)q;
                raw.w[0] = matrix;
                raw.w[1] ^= matrix;
                r = raw.w[1];
            }
            r;
        }) ^ 0x31) != 0 && (({
            u8 *q = hero + 0x19E6;
            u32 matrix;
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
                matrix = raw.w[0] ^ (u32)q;
                raw.w[0] = matrix;
                raw.w[1] ^= matrix;
                r = raw.w[1];
            }
            r;
        }) ^ 0x14) != 0 &&
            func_003D3CB0(old_point, hero + 0xE0, 2, *(void **)(hero + 0x2524), 0) != 0) {
            func_L39_0063B5E0(hero, 0xF);
            ((G_00622990 *)hero)->vt->f34(hero, 0x76, 0, 0, 0);
            func_L39_00628038(hero, 1);
        }
        func_L01_003F3740(hero[0x24C9]);
    }
}
/* localdecomp:end func_L39_00622990 */

/* localdecomp:start func_L39_00622C28 */
#include "vu0.h"

typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_00622C28;

typedef struct {
    u8 pad0[0x34];
    void (*f34)(void *, s32, s32, s32, s32);
    u8 pad38[0x14];
    s32 (*f4C)(void *, s32);
} Vt_00622C28;

extern void func_0038CBA0(void *, s32);
extern u8 D_L39_004997E0[];
extern u8 D_L39_00483A00[];

/* Reads a protected byte: the byte at `slot` picks a slot in the scattered table D_L39_004997E0,
   whose bytes are gathered and unscrambled with a key made from the byte's address. A slot of 0
   reads as 0. */
static inline u8 Dec8_00622C28(u8 *slot) {
    Buf_00622C28 raw;
    u32 a;
    u32 b;
    s32 index;
    s32 phase;
    s32 column;
    s32 i;
    u8 *dst;

    if (*slot == 0) {
        return 0;
    }
    index = *slot;
    phase = ((u32)slot - index) & 7;
    column = index + 1;
    dst = raw.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = D_L39_004997E0[column + ((phase + i) & 7) * 255];
    }
    a = raw.w[0] ^ (u32)slot;
    b = raw.w[1] ^ a;
    raw.w[0] = a;
    raw.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return raw.b[4];
}

/* Reads a protected 16-bit value: the byte at `slot` picks a slot in the scattered table
   D_L39_004997E0, whose bytes are gathered and unscrambled with a key made from the byte's
   address. A slot of 0 reads as 0. */
static inline s16 Dec16_00622C28(u8 *slot) {
    Buf_00622C28 raw;
    u32 a;
    u32 b;
    s32 index;
    s32 phase;
    s32 column;
    s32 i;
    u8 *dst;

    if (*slot == 0) {
        return 0;
    }
    index = *slot;
    phase = ((u32)slot - index) & 7;
    column = index + 1;
    dst = raw.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = D_L39_004997E0[column + ((phase + i) & 7) * 255];
    }
    a = raw.w[0] ^ (u32)slot;
    b = raw.w[1] ^ a;
    raw.w[0] = a;
    raw.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return raw.h[2];
}

/* Reads a protected unsigned 16-bit value: the byte at `slot` picks a slot in the scattered
   table D_L39_00483A00, whose bytes are gathered and unscrambled with a key made from the byte's
   address. A slot of 0 reads as 0. */
static inline u16 Dec16b_00622C28(u8 *slot) {
    Buf_00622C28 raw;
    u32 a;
    u32 b;
    s32 index;
    s32 phase;
    s32 column;
    s32 i;
    u8 *dst;

    if (*slot == 0) {
        return 0;
    }
    index = *slot;
    phase = ((u32)slot - index) & 7;
    column = index + 1;
    dst = raw.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = D_L39_00483A00[((phase + i) & 7) * 209 + column];
    }
    a = raw.w[0] ^ (u32)slot;
    b = raw.w[1] ^ a;
    raw.w[0] = a;
    raw.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return raw.h[2];
}

/* Reads a protected 32-bit value: the byte at `slot` picks a slot in the scattered table
   D_L39_004997E0, whose bytes are gathered and unscrambled with a key made from the byte's
   address. A slot of 0 reads as 0. */
static inline u32 Dec32_00622C28(u8 *slot) {
    Buf_00622C28 raw;
    u32 a;
    s32 index;
    s32 phase;
    s32 column;
    s32 i;
    u8 *dst;

    if (*slot == 0) {
        return 0;
    }
    index = *slot;
    phase = ((u32)slot - index) & 7;
    column = index + 1;
    dst = raw.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = D_L39_004997E0[column + ((phase + i) & 7) * 255];
    }
    a = raw.w[0] ^ (u32)slot;
    raw.w[0] = a;
    raw.w[1] ^= a;
    return raw.w[1];
}

/* Clears the surface result block at +0x370 (keeping the surface type and one byte), then reacts
   to the surface type the hero is on: sets flags, and near a surface level of its own probably
   moves him into the matching water-like states 0x7A or 0x7E. */
void func_L39_00622C28(u8 *hero) {
    s32 surface;
    u8 saved;
    u32 state;

    surface = *(s16 *)(hero + 0x370);
    saved = hero[0x37B];
    func_0038CBA0(hero + 0x370, 16);
    hero[0x37B] = saved;
    *(s16 *)(hero + 0x370) = surface;
    hero[0x1A09] = 0;
    *(s16 *)(hero + 0x2D8) = 0;
    if (Dec8_00622C28(hero + 0x1A18) != 0) {
        return;
    }
    if (*(s32 *)(hero + 0x2D0) == 0) {
        state = Dec32_00622C28(hero + 0x19E4);
    }
    if (surface == -1) {
        return;
    }
    if (surface == 2 || surface == 10) {
        if (Dec16_00622C28(hero + 0x31A) == 0) {
            if (*(s16 *)(hero + 0x2DC) == 0 || *(f32 *)(hero + 0x2AC) < 2.5f) {
                hero[0x377] = 1;
                if ((Dec16b_00622C28(hero + 0x1A40) >> 14) & 1) {
                    *(s16 *)(hero + 0x2D8) = 1;
                }
            }
        }
    }
    if (surface == 14) {
        hero[0x374] = 1;
    }
    if (surface == 0) {
        hero[0x374] = 1;
    }
    if (surface == 13) {
        hero[0x37A] = 1;
    }
    if (hero[0x37A] != 0) {
        state = Dec32_00622C28(hero + 0x19E4);
        if ((state ^ 0x7E) != 0) {
            f32 f3 = *(f32 *)(hero + 0xA8);
            f32 f2 = *(f32 *)(hero + 0x2C0);
            if (fabs_asm(f2 - (f3 + 0.25f)) < 1.0f && f2 - f3 > 0.0f) {
                if (*(f32 *)(hero + 0x148) < 0.0f || ((state = Dec32_00622C28(hero + 0x19E4)) ^ 0x7D) == 0) {
                    if ((*(Vt_00622C28 **)(hero + 0x14))->f4C(hero, 0x7E) != 0) {
                        (*(Vt_00622C28 **)(hero + 0x14))->f34(hero, 0x7E, 1, 0, 1);
                    } else {
                        (*(Vt_00622C28 **)(hero + 0x14))->f34(hero, 0x76, 0, 0, 0);
                    }
                    return;
                }
            }
        }
    }
    if (surface == 11) {
        hero[0x379] = 1;
    }
    if (surface == 8) {
        hero[0x378] = 1;
    }
    if (surface == 12) {
        hero[0x378] = 1;
    }
    if (hero[0x379] != 0) {
        if (((state = Dec32_00622C28(hero + 0x19E4)) ^ 0x7A) != 0) {
            if (((state = Dec32_00622C28(hero + 0x19E4)) ^ 0x76) != 0) {
                f32 f3 = *(f32 *)(hero + 0xA8);
                f32 f2 = *(f32 *)(hero + 0x2C4);
                if (fabs_asm(f2 - (f3 + 0.25f)) < 1.0f && f2 - f3 > 0.0f) {
                    if (*(f32 *)(hero + 0x148) < 0.0f || ((state = Dec32_00622C28(hero + 0x19E4)) ^ 0x7D) == 0) {
                        (*(Vt_00622C28 **)(hero + 0x14))->f34(hero, 0x7A, 1, 0, 1);
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L39_00622C28 */
