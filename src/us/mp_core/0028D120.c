#include "common.h"

/* NTSC-U version of func_0028D160 (src/mp_core/stream/music.c): 12 -> 15; 250 -> 300; 350 -> 420 */

/* localdecomp:start func_U_0028D120 */
typedef struct { u32 f0; s16 f4; s16 f6; s16 f8; s16 fA; s16 fC; u8 fE[2]; } S_0028D160;
typedef struct {
    u32 f0; s16 f4; s16 f6; s16 f8; s16 fA; s16 fC; s16 fE; s16 f10; s16 f12;
    s32 f14; s32 f18; s32 f1C; s32 f20; s32 f24;
} Ch_0028D160;
typedef struct {
    u8 p0[4]; s16 h4; u8 b6; u8 b7; s32 w8; u8 pC[4]; s32 w10; s32 w14;
    void (*w18)(s32, s32); s32 w1C; u8 p20[4]; s32 w24; s32 w28; s16 h2C; u8 p2E[2];
    s32 w30; s32 w34; s32 w38; s16 h3C; s16 h3E; u8 p40[4];
    Ch_0028D160 ch[4];
} M_0028D160;
extern M_0028D160 D_U_002257E0;
__asm__(".extern D_U_00241240_0028D160, 4");
__asm__(".extern D_U_00240598, 16");
__asm__(".extern D_U_00241241, 16");
__asm__(".extern D_U_00241240, 16");
extern u8 D_U_00240598;
extern u8 D_U_00241240;
extern u8 D_U_00241241;
extern u8 D_U_00241240_0028D160;
typedef union { u32 w[2]; u8 b[8]; } B_0028D160;
extern s32 D_U_00242680;
extern s32 D_U_00242684;
extern f32 D_U_00242648;
extern f32 D_U_0024264C;
extern u32 D_U_00244388;
__asm__(".extern D_U_00244388, 16");
extern void func_U_0028CB38(s32, s32, s32);
extern s32 func_U_0027BD10(s32, s32);
extern void func_U_0028CC30(s32, s32, s32);
extern s32 func_U_002800C8(void *);
extern s32 func_U_0028CD30(s32, s32, s32, s32);
extern void func_U_0028C878(s32, s32, s32, void *, s32);
extern void func_U_0028CA40(s32, s32, s32);
extern void func_U_0028DDE8(s32, long);
extern void func_U_00193FF8(s32, s32, s32, s32, s32, s32, void *, long);
extern void func_U_00193FD8(s32, s32, s32, s32, s32, s32);
extern void func_U_00194978(s32);
extern s32 func_U_00194B28(s32);
extern s32 func_U_0028D938(s32, s32, s32);
extern int func_U_002942F0(unsigned int, int);
extern void func_U_0028CF10(S_0028D160 *);
/* the hash helpers in the form of func_L39_006D9328's hide_006D9328: reveal reads a hidden word, hide stores one */
static __inline__ u32 reveal_0028D160(u8 *slot, s32 step) {
    B_0028D160 b;
    u8 *q = slot;
    u32 v, t;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*slot == 0) {
        return 0;
    }
    k = ((u32)q - *q) & 7;
    m = *q + 1;
    d = b.b;
    for (i = 0; i < step * 8; i += step) {
        s32 o = ((k + i) & 7) * 4;

        *d++ = (&D_U_00241240)[m + o];
    }
    b.w[0] ^= (u32)q;
    v = b.w[1] ^ b.w[0];
    t = v >> 16;
    b.w[1] = ~(t | (v ^ t));
    return b.w[1];
}

static __inline__ void hide_0028D160(u8 *slot, u32 v, s32 step) {
    B_0028D160 b;
    u8 *q = slot;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*slot == 0) {
        *slot = D_U_00241240_0028D160 = D_U_00241240 + 1;
    } else {
        s32 t = *slot;
        *slot = D_U_00241241;
        D_U_00241241 = t;
    }
    v = ~v;
    key = ((u32 *)&D_U_00241240)[((u32)slot * D_U_00244388) % 8];
    k = ((u32)q - *q) & 7;
    b.w[0] = (u32)q ^ key;
    b.w[1] = ((v & 0xFFFF) | (v << 16)) ^ key;
    m = *q + 1;
    d = b.b;
    for (i = 0; i < step * 8; i += step) {
        s32 o = ((k + i) & 7) * 4;

        (&D_U_00241240)[m + o] = *d++;
    }
}

void func_U_0028D120(void) {
    s16 s;
    if (D_U_002257E0.b7 == 0) {
        if (!(D_U_002257E0.ch[0].fC & 0x8000) && !(D_U_002257E0.ch[0].fA & 0x8000)) {
            if (D_U_002257E0.ch[0].f0 == 0 && (D_U_002257E0.ch[0].f8 & 1) && D_U_002257E0.h3C == -1) {
                func_U_0028CB38(D_U_002257E0.ch[0].f4, D_U_002257E0.ch[0].f8, D_U_002257E0.ch[0].f6);
            } else if ((D_U_002257E0.ch[0].f0 != 0 && D_U_002257E0.ch[0].f0 != -1 && D_U_002257E0.ch[0].fA == 8)
                       || ((D_U_002257E0.ch[0].f8 & 1) && D_U_002257E0.ch[0].f18 < 3000 && D_U_002257E0.ch[0].f14 < 2)) {
                s32 r = func_U_0027BD10(1, D_U_00242684 - 2);
                func_U_0028CC30((D_U_002257E0.ch[0].f4 - D_U_00242680 * 2 + r * 2) % (D_U_00242684 * 2) + D_U_00242680 * 2,
                                  D_U_002257E0.ch[0].f8, D_U_002257E0.ch[0].f6);
            }
        }
        if (func_U_002800C8(&D_U_002257E0.w38)) {
            if (D_U_002257E0.h3C != -1 && D_U_002257E0.h2C == 0) {
                if (D_U_002257E0.ch[0].f4 != D_U_002257E0.h3C) {
                  if (D_U_002257E0.h3E == -1) {
                    if (D_U_002257E0.ch[0].fA & 0x8000) {
                        D_U_002257E0.h2C = 3;
                        D_U_002257E0.ch[0].fA = 5;
                    } else {
                        D_U_002257E0.w34 = 15;
                        D_U_002257E0.ch[3].f18 = 15;
                        D_U_002257E0.h2C = 6;
                    }
                    D_U_002257E0.w38 = 0x12C;
                } else if (func_U_0028CD30(D_U_002257E0.h3C, D_U_002257E0.h3E, D_U_002257E0.ch[0].f8, D_U_002257E0.ch[0].f6)) {
                    D_U_002257E0.w38 = 0x1A4;
                  }
                } else {
                    D_U_002257E0.h3C = -1;
                }
            }
        }
        if (D_U_002257E0.w24 >= 0) {
            if (D_U_002257E0.ch[2].f0 == 0) {
                func_U_0028C878(D_U_002257E0.w24, 0, D_U_002257E0.w28, &D_U_002257E0.ch[2], 0x400);
                D_U_002257E0.w28 = 0;
                D_U_002257E0.w24 = -1;
            } else if (D_U_002257E0.ch[2].fA != 6 && D_U_002257E0.ch[2].fA != 7) {
                D_U_002257E0.ch[2].fA = 5;
            }
        }
        if (D_U_002257E0.ch[0].fA != 9 && D_U_002257E0.ch[0].f0 != -1 && !(D_U_002257E0.ch[0].fC & 0x8000)
            && !(D_U_002257E0.ch[0].fA & 0x8000)
            && (D_U_002257E0.h3E == -1 || (!(D_U_002257E0.ch[3].fC & 0x8000) && !(D_U_002257E0.ch[3].fA & 0x8000)))) {
            switch (D_U_002257E0.h2C) {
            case 6: {
                s32 old = D_U_002257E0.ch[0].f0;
                D_U_002257E0.ch[0].f0 = -1;
                func_U_00193FF8(old, 5, D_U_002257E0.ch[0].f6 * D_U_002257E0.ch[3].f18 / D_U_002257E0.w34, 0, 0, 0,
                            func_U_0028DDE8, (long)&D_U_002257E0.ch[0]);
                if (func_U_002800C8(&D_U_002257E0.ch[3].f18)) {
                    D_U_002257E0.h2C = 3;
                    D_U_002257E0.ch[0].fA = 5;
                }
                break;
            }
            case 2: {
                s32 n = D_U_002257E0.ch[0].f6 * (D_U_002257E0.w34 - (D_U_002257E0.w30 - D_U_002257E0.ch[3].f18)) / D_U_002257E0.w34;
                if (!(n > 0 && ((D_U_002257E0.ch[3].fA == 4 && D_U_002257E0.ch[3].f10 != 0) || D_U_002257E0.ch[3].f0 != 0)
                    && D_U_002257E0.ch[0].f0 != 0)) {
                    D_U_002257E0.h2C = 3;
                    D_U_002257E0.ch[0].fA = 5;
                } else if (D_U_002257E0.ch[0].fA != 9) {
                    s32 old = D_U_002257E0.ch[0].f0;
                    D_U_002257E0.ch[0].f0 = -1;
                    func_U_00193FF8(old, 5, n, 0, 0, 0, func_U_0028DDE8, (long)&D_U_002257E0.ch[0]);
                }
                break;
            }
            case 3:
                if (D_U_002257E0.ch[0].fA == 0) {
                    if (D_U_002257E0.ch[3].f10 != 0 || D_U_002257E0.ch[3].f0 == 0) {
                        func_U_0028CA40(D_U_002257E0.h3C, D_U_002257E0.ch[0].f8, D_U_002257E0.ch[0].f6);
                        D_U_002257E0.h3C = -1;
                        D_U_002257E0.h2C = 4;
                    }
                }
                break;
            case 4:
                if (D_U_002257E0.ch[0].fA == 3) {
                    if (D_U_002257E0.ch[3].f18 < D_U_002257E0.w34 || D_U_002257E0.ch[3].fA != 4
                        || (D_U_002257E0.ch[3].f10 == 0 && D_U_002257E0.ch[3].f0 == 0)) {
                        func_U_00194978(D_U_002257E0.ch[0].f0);
                        D_U_002257E0.ch[0].fA = 8;
                        D_U_002257E0.h2C = 5;
                    }
                }
                break;
            case 5:
                if (D_U_002257E0.ch[3].fA != 4 || D_U_002257E0.ch[3].f10 == 0) D_U_002257E0.h2C = 0;
                break;
            }
        }
        {
            hide_0028D160(&D_U_00240598, reveal_0028D160(&D_U_00240598, 5), 5);
        }
        {
            s32 v;
            Ch_0028D160 *c;
            c = &D_U_002257E0.ch[0];
            v = (s32)(D_U_00242648 * 1024.0f);
            if (c->fA == 4 && c->f0 != -1)
                func_U_00193FD8(c->f0, 1, v, 0, 0, 0);
            c = &D_U_002257E0.ch[1];
            v = (s32)(D_U_0024264C * 1024.0f);
            if (c->fA == 4 && c->f0 != -1 && c->f20 != -1)
                func_U_002942F0(c->f20, v);
        }
        func_U_0028CF10((S_0028D160 *)&D_U_002257E0.ch[0]);
        func_U_0028CF10((S_0028D160 *)&D_U_002257E0.ch[3]);
        func_U_0028CF10((S_0028D160 *)&D_U_002257E0.ch[1]);
        func_U_0028CF10((S_0028D160 *)&D_U_002257E0.ch[2]);
        if (D_U_002257E0.ch[2].fA == 2 && D_U_002257E0.ch[2].f24 < 0) {
            if ((u16)(D_U_002257E0.ch[1].fA - 6) >= 2) D_U_002257E0.ch[1].fA = 5;
            if ((u16)(D_U_002257E0.ch[2].fA - 6) >= 2) D_U_002257E0.ch[2].fA = 5;
        } else {
            D_U_002257E0.ch[2].f24--;
        }
        if (D_U_002257E0.b6) {
            if (func_U_00194B28(1)) return;
            D_U_002257E0.h4 = 0;
            D_U_002257E0.b6 = 0;
            if (D_U_002257E0.w18 == 0) return;
            {
                void (*fn)(s32, s32) = D_U_002257E0.w18;
                s32 a = D_U_002257E0.w1C;
                D_U_002257E0.w18 = 0;
                D_U_002257E0.w1C = 0;
                fn(a, 0);
            }
        } else {
            s = D_U_002257E0.h4;
            if (s == 2) {
                D_U_002257E0.h4 = 0;
                func_U_0028D938(D_U_002257E0.w14, D_U_002257E0.w8, D_U_002257E0.w10);
                if (D_U_002257E0.h4 == 0) D_U_002257E0.h4 = s;
            }
        }
    }
}
/* localdecomp:end func_U_0028D120 */
