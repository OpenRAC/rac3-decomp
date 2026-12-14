#include "common.h"

/* NTSC-U counterpart of func_L39_006DC3D0: PAL C without its two stores arg0[0x168] = 0 and p->f10 = 0. */
typedef struct {
    char text[0x40];
    char name[0x20];
    s32 type;
    s32 size;
    s32 min;
    s32 max;
    s32 a;
    s32 c;
    char pad[0x80 - 0x78];
} S_006DC228;
s32 func_L39_006D78A0(s32, S_006DC228 *, s32 *);
/* localdecomp:start func_L39_006D9878 */
s32 func_0011FFA8(char *, s32, const char *, ...);
s32 func_L39_006D7B28(s32, s32, s32);
typedef struct {
    char _p0[0x10];
    u8 f10;
    char _p11[0x1C - 0x11];
    u8 f1C;
} P_006DC3D0;
typedef struct {
    char _p0[0x1];
    u8 f1;
    char _p2[0x8 - 0x2];
    s32 f8;
    char _pC[0x70 - 0xC];
    P_006DC3D0 *f70;
} G_006DC3D0;
typedef struct {
    char _p0[0x1C];
    s32 f1C;
    u16 f20;
    char _p22[0x3C - 0x22];
    u8 f3C[2];
    char f3E[1];
} O_006DC3D0;
typedef struct {
    s32 f0;
    s32 count;
    O_006DC3D0 **items;
} E_006DC3D0;

__asm__(".extern D_L39_0024D860, 16");
extern void *D_L39_0024D860;
extern char D_L39_0024A000[];
extern char D_L39_0024A008[];
extern char D_L39_0024A040[];
s32 func_0012DCB0(void);
long func_00130760(s32, long);
void func_00195500(void);
s32 func_001200E0(void *, void *, ...);
void func_L39_006D9680(s32);
s32 func_L39_006D8470(void *);
void func_L39_006D96B0(void);

s32 func_L39_006D9878(s32 *a0, s32 *arg1) {
    u8 *arg0 = (u8 *)a0;
    G_006DC3D0 *g;
    P_006DC3D0 *p;
    E_006DC3D0 *e;
    O_006DC3D0 *o;
    u8 *c;
    S_006DC228 m;
    s32 v1;
    s32 v0;
    s32 v2;
    s32 *out;
    s32 r;
    s32 t;
    s32 j;
    s32 n;
    s32 best;

    g = (G_006DC3D0 *)D_L39_0024D860;
    r = 1;
    g->f1 = 1;
    p = g->f70;
    g->f8 = func_00130760(func_0012DCB0(), 0x24000);
    t = func_00130760(func_0012DCB0(), 0x24000);
    if (arg0[0x199] != 0 && p->f1C != 0 && arg0[0x15D] != 0) {
        do {
            func_00195500();
            if ((s32)func_00130760(func_0012DCB0(), 0x24000) - t > 15000) {
                r = 0;
                break;
            }
        } while (arg0[0x199] != 0 && p->f1C != 0 && arg0[0x15D] != 0);
    }
    /* FAKEMATCH: empty asm use of p: stands in for the refs PAL's two dropped stores gave p, so p keeps $s1 and arg0 $s2 */
    __asm__ volatile("" : : "r"(p));
    if (r != 0) {
        r = ((s32 (*)(void *))func_L39_006D9680)(arg0);
        if (r != 0) {
            r = func_L39_006D8470(arg0);
            if (r != 0) {
                t = func_00130760(func_0012DCB0(), 0x24000);
                while (arg0[0x199] != 0) {
                    func_00195500();
                    if ((s32)func_00130760(func_0012DCB0(), 0x24000) - t > 15000) {
                        r = 0;
                        break;
                    }
                }
            }
        }
    }
    if (r != 0) {
        n = 0;
        best = 1;
        e = 0;
        if (*(s32 *)(arg0 + 0x1AC) >= 0) {
            e = (E_006DC3D0 *)(arg0 + 0x1B4 + *(s32 *)(arg0 + 0x1AC) * 12);
        }
        if (e != 0) {
            if (e->count > 0) {
                r = 0;
                for (j = 0; j < e->count; j++) {
                    s32 *pb;

                    p = (P_006DC3D0 *)&v0;
                    pb = &v1;
                    o = e->items[j];
                    c = o->f3C;
                    if (c[0] == 'C') {
                        if (c[1] == 'Y' || c[1] == 'R') {
                            func_001200E0(o->f3E, D_L39_0024A000, (s32 *)p);
                        } else if (c[1] == 'C') {
                            func_001200E0(o->f3E, D_L39_0024A008, (s32 *)p, pb);
                        }
                    } else if (c[0] == 'H') {
                        func_001200E0(o->f3E, D_L39_0024A000, (s32 *)p);
                    }
                    best = v0 >= best ? v0 + 1 : best;
                    if (o->f20 < 0xAE) {
                        r = func_L39_006D7B28((s32)arg0, o->f1C, 0);
                        break;
                    }
                }
                if (r == 0) {
                    n = best;
                    r = 1;
                }
            } else {
                n = 1;
            }
        } else {
            n = 1;
        }
        if (n != 0) {
            m.type = 0xE0;
            m.name[0] = 0;
            m.size = 6;
            m.min = 0;
            m.max = 0;
            m.a = 0;
            func_0011FFA8(m.text, 0x40, D_L39_0024A040, n);
            out = &v2;
            if (arg1 != 0) {
                out = arg1;
            }
            m.c = 0x20;
            if (func_L39_006D78A0((s32)arg0, &m, out) != 0 || *(s32 *)(arg0 + 0xDC) == -0x3CE) {
                func_L39_006D7B28((s32)arg0, *out, 0);
            }
        }
    }
    ((void (*)(void *))func_L39_006D96B0)(arg0);
    g->f1 = 0;
    return r;
}
/* localdecomp:end func_L39_006D9878 */
