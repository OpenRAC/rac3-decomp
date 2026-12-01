#include "common.h"

typedef struct N_65FDA0 { u32 w0; s32 w4; s32 w8; u8 p0[0x49]; u8 b55; u8 p1x; struct N_65FDA0 *next; } N_65FDA0;
typedef struct N_65FE10 { u8 pad[0x58]; struct N_65FE10 *next; } N_65FE10;
typedef void (*Fn_6600D8)(void *, void *);
typedef struct {
    u32 pad0 : 4;
    u32 cap : 6;
    u32 pad1 : 22;
} S_6601C8;

/* localdecomp:start func_L39_00665C18 */
void func_L39_00665C18(u8 *a0, s32 a1) {
    s32 off = a1 * 0x50;
    if (*(u32 *)(*(u8 **)(a0 + 0x2534) + 0x1A0) & *(u32 *)(a0 + off + 0x460)) {
        a0[off + 0x458] = 1;
    } else {
        a0[off + 0x458] = 0;
    }
}
/* localdecomp:end func_L39_00665C18 */

/* localdecomp:start func_L39_00665C50 */
#include "vu0.h"

extern void func_L39_00638458(void *);

void func_L39_00665C50(u8 *self)
{
    func_L39_00638458(self);
    self[0x4D21] = 0;
    qzero(self + 0x4D50);
    self[0x4D23] = 0;
}
/* localdecomp:end func_L39_00665C50 */

/* localdecomp:start func_L39_00665C80 */
s32 func_L39_00665C80(u8 *a0) {
    if ((a0[9567] != 255 && a0[9565] == 23) || (u32)(*(s32 *)(a0 + 19852) - 23) < 3) return 1;
    return 0;
}
/* localdecomp:end func_L39_00665C80 */

/* localdecomp:start func_L39_00665CC0 */
s32 func_L39_00665CC0(u8 *a, s32 k) {
    if ((a[9567] != 255 && a[9565] == 57) || k == *(s32 *)(a + 19852)) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00665CC0 */

/* localdecomp:start func_L39_00665CF8 */
extern u8 D_L39_004997E0[];
extern void func_L39_00629098(u8 *);
extern void func_L39_00629FE0(u8 *, s32);
extern void func_L39_00637EC8(void *, void *, void *, s32, s32, s32, s32);

void func_L39_00665CF8(u8 *o, s32 cmd) {
    u32 buf[2];
    s32 x1, x2, x3, x4, x5, x6, x7;
    u8 c = o[0x4D24];

    {
        u8 *p = o + 0x19E4;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x1 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x1 = buf[1];
        }
    }
    if (c != x1) {
        return;
    }
    {
        u8 *p = o + 0x19E6;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x2 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x2 = buf[1];
        }
    }
    if ((x2 ^ 0x14) == 0 && cmd == 0x76) {
        return;
    }
    {
        u8 *p = o + 0x19E4;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x3 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x3 = buf[1];
        }
    }
    if ((x3 ^ 0x90) == 0 && *(s32 *)(o + 0x2F0) >= 0x7E) {
        goto act;
    }
    {
        u8 *p = o + 0x19E4;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x4 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x4 = buf[1];
        }
    }
    if ((x4 ^ 0x7E) == 0 && *(s32 *)(o + 0x2F0) >= 0xB) {
        goto act;
    }
    {
        u8 *p = o + 0x19E4;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x5 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x5 = buf[1];
        }
    }
    if ((x5 ^ 0x7A) == 0 && *(s32 *)(o + 0x2F0) >= 0xB) {
        goto act;
    }
    {
        u8 *p = o + 0x19E4;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x6 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x6 = buf[1];
        }
    }
    if ((x6 ^ 0x76) != 0) {
        return;
    }
act:
    {
        u8 *p = o + 0x19E4;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x7 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x7 = buf[1];
        }
    }
    if ((x7 ^ 0x7E) == 0) {
        func_L39_00629098(o);
    }
    if (cmd == 0x2B) {
        func_L39_00629FE0(o, 1);
    }
    func_L39_00637EC8(o, o + 0x4D30, o + 0x4D60, cmd, 0, 0, 0);
}
/* localdecomp:end func_L39_00665CF8 */


/* localdecomp:start func_L39_00666160 */
typedef int u128_666160 __attribute__((mode(TI)));
extern s32 D_L39_001A58D0[][8];
extern s32 D_L39_001A5930[][8];
extern s32 D_L39_001A5990[][8];
extern s32 D_L39_001A5DF8[];
extern s32 D_L39_00352940[];
extern void func_L39_00628428(u8 *);
extern void func_L39_00667700(void *, u8 *, s32);
extern void func_L39_006673E8(void *, u8 *, s32);
extern void func_L39_0063A030(u8 *, s32, s32);

static inline s32 dec_666160(u8 *p) {
    u32 buf[2];
    s32 i;
    u8 *b;
    s32 m, k, n;
    if (*p == 0) {
        return 0;
    }
    n = *p;
    m = n + 1;
    k = ((s32)p - n) & 7;
    b = (u8 *)buf;
    for (i = 0; i < 40; i += 5) {
        *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    buf[0] ^= (u32)p;
    buf[1] ^= buf[0];
    return buf[1];
}

static inline s32 chk_666160(u8 *o, u32 st) {
    u8 r;

    if (*(u8 **)(o + 0x2530) != 0) {
        r = 0;
        if ((*(u8 **)(o + 0x2530))[0x27B] != 0 && (dec_666160(o + 0x19E4) ^ st) == 0) {
            r |= 1;
        }
    } else {
        r = 0;
    }
    return r;
}

void func_L39_00666160(u8 *o) {
    s32 t3;
    u8 *q = *(u8 **)(*(u8 **)(o + 0x2558) + 4);
    u8 *g;
    u8 *s;
    f32 v[8];
    s32 i;
    s32 mode;
    s32 c34;
    s32 *a, *b2, *c;
    f32 *pa, *pb;

    if (q == 0) {
        return;
    }
    i = 0;
    c = (s32 *)(q + 0x70);
    b2 = (s32 *)(q + 0x64);
    a = (s32 *)(q + 0x58);
    do {
        D_L39_001A58D0[i][*(s32 *)(o + 0x2544)] = *a++;
        D_L39_001A5930[i][*(s32 *)(o + 0x2544)] = *b2++;
        D_L39_001A5990[i][*(s32 *)(o + 0x2544)] = *c++;
        i++;
    } while (i < 3);
    if (D_L39_00352940[1] > 0 && D_L39_00352940[1] + 30000 < D_L39_001A5DF8[0]
        && *(s32 *)(*(u8 **)(*(u8 **)(o + 0x2558) + 4) + 0x4C) < D_L39_001A5DF8[0] - 7200) {
        if (!(*(s32 *)(o + 0x4D84) & 1)) {
            *(s32 *)(o + 0x4D84) |= 1;
        }
        return;
    }
    *(s32 *)(o + 0x4D84) &= ~1;
    g = *(u8 **)(o + 0x2558);
    s = g + 0x1D0;
    if (*(s32 *)(g + 0x1AC) & 2) {
        c34 = *(s32 *)(g + 0xC34);
        t3 = s[3];
        if (c34 >= t3 || c34 + 100 < t3) {
        *(u32 *)(g + 0x1AC) &= ~2;
        o[0x1A15] = s[1];
        pa = (f32 *)(g + 0x1D4);
        pb = (f32 *)(g + 0x1E0);
        v[0] = pa[0];
        v[1] = pa[1];
        v[2] = pa[2];
        v[3] = 1.0f;
        v[4] = pb[0];
        v[5] = pb[1];
        v[6] = pb[2];
        *(s32 *)&v[7] = 0;
        if (s[0x1E]) {
            func_L39_00628428(o);
        }
        mode = *(s32 *)(o + 0x254C);
        if (mode == 5 || mode == 3) {
            func_L39_00667700(*(void **)(o + 0x2528), o, 1);
        } else if (mode == 6 || mode == 4) {
            func_L39_006673E8(*(void **)(o + 0x2528), o, 1);
        }
        if (*(s16 *)(s + 0x1C) == 0x31 && (u8)chk_666160(o, 0x31)) {
            func_L39_00637EC8(o, v, v + 4, *(s16 *)(s + 0x1C), 0, s[2], 0);
            o[0x1A0A] = 1;
        } else {
            func_L39_00637EC8(o, v, v + 4, *(s16 *)(s + 0x1C), 0, s[2], 0);
        }
        if (s[0x1E]) {
            func_L39_0063A030(o, 0x1A, 0);
        }
        }
    }
    if (*(s32 *)(*(u8 **)(o + 0x2558) + 0x16C) >= 0
        && *(s32 *)(*(u8 **)(o + 0x2558) + 0x16C) <= D_L39_001A5DF8[0]) {
        *(u128_666160 *)(*(u8 **)(o + 0x2558) + 0x190) = *(u128_666160 *)(*(u8 **)(o + 0x2558) + 0x180);
        *(s32 *)(*(u8 **)(o + 0x2558) + 0x160) = *(s32 *)(*(u8 **)(o + 0x2558) + 0x164);
        *(u128_666160 *)(*(u8 **)(o + 0x2558) + 0x190) = *(u128_666160 *)(*(u8 **)(o + 0x2558) + 0x180);
        *(u128_666160 *)(*(u8 **)(o + 0x2558) + 0x180) = *(u128_666160 *)(*(u8 **)(o + 0x2558) + 0x170);
        *(s32 *)(*(u8 **)(o + 0x2558) + 0x164) = *(s32 *)(*(u8 **)(o + 0x2558) + 0x16C) - 0xF5;
        *(s32 *)(*(u8 **)(o + 0x2558) + 0x16C) = -1;
    }
    (*(void (**)(u8 *))(*(u8 **)(o + 0x14) + 0xC))(o);
}
/* localdecomp:end func_L39_00666160 */
