#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013E7F8 */
typedef struct {
    s32 x00;
    s32 x04;
    u8 pad08[0x28 - 0x08];
    void (*cbA[4])(void *);
    void (*cbB[4])(void *);
    u8 a[4][0x1C];
    u8 b[4][0x1C];
    s32 x128;
    s32 x12C;
    s32 x130;
    s32 x134;
    s32 x138;
    s32 x13C;
} E_131178;
typedef struct {
    u8 pad0[0x5A0];
    E_131178 e[2];
    u8 pad820[0x830 - 0x820];
    s32 x830;
} S_131178;
/* func_0013E7F8: run the two callbacks of each entry of buffer n, then hand it on. */

extern void func_00140308();
extern s32 func_00147778();
extern char D_001B64E8[];
extern void func_00140218();

void func_0013E7F8(S_131178 *p, s32 n) {
    s32 i;

    if (p->e[n].x138 != 0) {
        for (i = 0; i < p->e[n].x12C; i++) {
            p->e[n].cbA[i](p->e[n].a[i]);
            p->e[n].cbB[i](p->e[n].b[i]);
        }
    }
    if (p->e[n].x130 != 0 && p->e[n].x13C != 0) {
        func_00147778(p, D_001B64E8);
    }
    if (p->e[n].x130 != 0) {
        func_00140308(p->e[n].x128, p->e[n].x04);
    } else if (p->e[n].x13C != 0) {
        func_00140308(p->e[n].x128, p->x830);
    } else {
        func_00140218(p->e[n].x128, p->x830, p->e[n].x04);
    }
}
/* localdecomp:end func_0013E7F8 */

/* localdecomp:start func_0013EA18 */
typedef struct {
    u8 pad0[0x13C];
    int f13C;
    int f140;
    u8 pad144[0x184 - 0x144];
    int f184;
    u8 pad188[0x820 - 0x188];
    int f820;
    int f824;
    u8 pad828[0x848 - 0x828];
    int f848;
    int f84C;
    u8 pad850[0x868 - 0x850];
    int f868;
    u8 pad86C[0x878 - 0x86C];
    int f878;
} S_131398;
extern char D_001B6500[];
int func_0013EC58_0013EA18(void *s, int n);
void func_00140118_0013EA18(void *s);
int func_00143448(int x);
void func_00147610(void);
void func_001476B0(void *s);
void func_0013E7F8_0013EA18(void *s, int first);
extern s32 func_00147778();

static inline int sync_131398(S_131398 *s)
{
    int ok;
    u32 bp;
    long top;
    u32 t;
    int k;

    ok = 1;
    func_00140118_0013EA18(s);
    func_00140118_0013EA18(s);
    while (*(volatile u32 *)0x1000B020 != 0 && !(*(volatile u32 *)0x10002010 & 0x4000)) {
        if (*(volatile u32 *)0x1000B420 == 0 && !(*(volatile u32 *)0x1000B400 & 0x100)) {
            func_00143448(s->f868);
        }
        if (s->f878) {
            func_00147610();
            return 0;
        }
    }
    bp = *(volatile u32 *)0x10002020;
    top = *(volatile long *)0x10002030;
    s->f848 = top;
    if (top < 0) {
        t = bp & 0x1F;
        if (t) {
            k = 0x20 - t;
        } else {
            k = 0;
        }
    } else {
        k = 0x20;
    }
    s->f84C = k;
    if (*(volatile u32 *)0x10002010 & 0x4000) {
        func_001476B0(s);
        ok = 0;
    }
    return ok;
}

int func_0013EA18(S_131398 *s)
{
    int n;
    int r;

    s->f820 = 0;
    s->f824 = 0;
    n = s->f13C * s->f140;
    if (s->f184 != 3) {
        n >>= 1;
    }
    do {
        r = func_0013EC58_0013EA18(s, n);
    } while (r == 1 || r == 3);
    if (!sync_131398(s)) {
        if (s->f878) {
            return 4;
        }
        r = 2;
    }
    while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
    }
    if (r == 0) {
        func_0013E7F8_0013EA18(s, s->f820 == 0);
    }
    if ((u32)(r - 1) < 2) {
        func_00147778(s, D_001B6500);
    }
    return r == 0;
}
/* localdecomp:end func_0013EA18 */

/* localdecomp:start func_0013EC58 */
/* libmpeg: decode loop over the pictures of a buffer (IPU/DMA polling); 2.9-ee-991111 */
typedef struct {
    u8 pad0[0x12C];
    s32 x12C;           /* 0x12C */
    u8 pad130[0x6DC - 0x130];
    s32 x6DC;           /* 0x6DC: first of an array of 0x140-byte entries */
    u8 pad6E0[0x820 - 0x6E0];
    s32 x820;           /* 0x820 */
    u8 pad824[0x848 - 0x824];
    s32 x848;           /* 0x848 */
    s32 x84C;           /* 0x84C */
    u8 pad850[0x868 - 0x850];
    s32 x868;           /* 0x868 */
    u8 pad86C[0x878 - 0x86C];
    s32 x878;           /* 0x878 */
} S_1315D8;

extern s32 func_001412D8();
extern void func_00140118();
extern void func_00143448_0013EC58();
extern void func_00147610();
extern void func_001476B0();
extern s32 func_0013FFF0_0013E7F8();
extern s32 func_0013FAA8();
extern s32 func_0013F550();
extern s32 func_00140158();
extern s32 func_0013E120();
extern void func_0013E7F8_0013EC58();
extern s32 func_00147778();
extern char D_001B6520[];

s32 func_0013EC58(S_1315D8 *p, s32 n) {
    s32 buf[8];
    s32 buf20[4];
    s32 buf30[4];
    s32 i, k;
    s32 a48, a4C, a50;
    s32 r;

    i = 0;
    k = 0;
    r = func_001412D8(p, n, &i, &k, buf);
    if (r != 0) {
        return r;
    }
    p->x12C = 0;
    for (;;) {
        s32 ok;
        if (!(i < n)) {
            return 0;
        }
        *(s32 *)((u8 *)p + p->x820 * 0x140 + 0x6DC) = 0;
        ok = 1;
        func_00140118(p);
        while (*(volatile s32 *)0x1000B020 != 0 && !(*(volatile s32 *)0x10002010 & 0x4000)) {
            if (*(volatile s32 *)0x1000B420 == 0 && !(*(volatile s32 *)0x1000B400 & 0x100)) {
                func_00143448_0013EC58(p->x868);
            }
            if (p->x878 != 0) {
                func_00147610();
                r = 0;
                goto done;
            }
        }
        {
            s32 bp = *(volatile s32 *)0x10002020;
            long top = *(volatile long *)0x10002030;
            s32 v;
            p->x848 = top;
            if (top < 0) {
                s32 b = bp & 0x1F;
                if (b != 0) {
                    v = 0x20 - b;
                } else {
                    v = 0;
                }
            } else {
                v = 0x20;
            }
            p->x84C = v;
        }
        if (*(volatile s32 *)0x10002010 & 0x4000) {
            func_001476B0(p);
            ok = 0;
        }
        r = ok;
    done:
        if (r == 0) {
            return p->x878 == 0 ? 2 : 4;
        }
        if (k == 0) {
            if (func_0013FFF0_0013E7F8(p, 0x17) == 0 || p->x12C != 0) {
                p->x12C = 0;
                return 3;
            }
            k = func_0013FAA8(p);
            if (p->x12C != 0) {
                p->x12C = 0;
                return 1;
            }
        }
        if (!(i < n)) {
            func_00147778(p, D_001B6520);
            return 2;
        }
        if (k == 1) {
            if (func_0013F550(p, &a48, &a4C, &a50, buf, buf20, buf30) == 0) {
                p->x12C = 0;
                return 1;
            }
        } else {
            if (func_00140158(p, buf, &a4C, buf20, &a48) == 0) {
                p->x12C = 0;
                return 2;
            }
        }
        if (func_0013E120(p, i, k, a48, a4C, buf, buf20, buf30) == 0) {
            p->x12C = 0;
            return 2;
        }
        if (i != 0) {
            func_0013E7F8_0013EC58(p, p->x820 ^ 1);
        }
        i++;
        p->x820 ^= 1;
        k--;
    }
}
/* localdecomp:end func_0013EC58 */
