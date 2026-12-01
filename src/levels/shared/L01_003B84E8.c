#include "common.h"

typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} V_3B9B00;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    V_3B9B00 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} M_3B9B00;
typedef struct { u8 b[256]; } C_3B9B00;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} V_3B9D08;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    V_3B9D08 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} M_3B9D08;
typedef struct { u8 b[256]; } C_3B9D08;
typedef struct {
    u8 pad0[28];
    f32 f28;
    u8 pad1[104];
    f32 f136;
    u8 pad2[28];
    s32 i168;
    u8 pad3[4];
    u8 v176[16];
} V_003B9F08;
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 b33;
    u8 pad1[15];
    u8 b49;
    u8 pad2[2];
    u16 h52;
    u8 pad3[50];
    V_003B9F08 *vars;
    u8 pad4[62];
    s16 oclass;
    u8 pad5[84];
} M_003B9F08;
typedef struct {
    u8 pad0[28];
    f32 f28;
    u8 pad1[104];
    f32 f136;
    u8 pad2[28];
    s32 i168;
    u8 pad3[4];
    u8 v176[16];
} V_003BA0F8;
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 b33;
    u8 pad1[15];
    u8 b49;
    u8 pad2[2];
    u16 h52;
    u8 pad3[50];
    V_003BA0F8 *vars;
    u8 pad4[62];
    s16 oclass;
    u8 pad5[84];
} M_003BA0F8;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} V_3BA2E8;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    V_3BA2E8 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} M_3BA2E8;
typedef struct { u8 b[256]; } C_3BA2E8;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} V_3BA4F0;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    V_3BA4F0 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} M_3BA4F0;
typedef struct { u8 b[256]; } C_3BA4F0;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} V_3BA6D0;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    V_3BA6D0 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} M_3BA6D0;
typedef struct { u8 b[256]; } C_3BA6D0;
typedef struct {
    u8 pad0[28];
    f32 phase;
    u8 pad20[136 - 32];
    f32 size;
    u8 pad8C[168 - 140];
    s32 range;
    u8 padAC[4];
    u8 trail0[32];
    u8 trail1[32];
} Vars_003BA8B0;
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 group;
    u8 pad22[49 - 34];
    u8 visible;
    u8 pad32[2];
    u16 flags;
    u8 pad36[104 - 54];
    Vars_003BA8B0 *vars;
    u8 pad6C[170 - 108];
    s16 oclass;
    u8 padAC[84];
} Moby_003BA8B0;
typedef struct {
    u8 pad[0x1C];
    f32 f1C;
    u8 pad2[0x88 - 0x20];
    f32 f88;
    u8 pad3[0xA8 - 0x8C];
    int xA8;
    u8 pad4[0xB0 - 0xAC];
    u8 xB0[4];
} S_3BAAD8v;
typedef struct {
    u8 pad[0x20];
    u8 b20;
    u8 b21;
    u8 pad2[0x31 - 0x22];
    u8 b31;
    u8 pad3[0x34 - 0x32];
    u16 h34;
    u8 pad4[0x68 - 0x36];
    S_3BAAD8v *v;
    u8 pad5[0xAA - 0x6C];
    s16 hAA;
} S_3BAAD8m;

typedef struct {
    u8 pad[0x24];
    f32 f24;
} P_003B8B50;
typedef struct {
    u8 pad[0xC];
    s32 iC;
    u8 pad2[0xAC - 0x10];
    s16 hAC;
} V_003B8B50;
typedef struct {
    u8 pad[0x20];
    u8 b20;
    u8 b21;
    u8 pad2[0x24 - 0x22];
    P_003B8B50 *p24;
    u8 pad3[0x2C - 0x28];
    f32 f2C;
    u8 pad4[0x34 - 0x30];
    u16 h34;
    u8 pad5[0x68 - 0x36];
    V_003B8B50 *v;
    u8 pad6[0xAA - 0x6C];
    s16 hAA;
} M_003B8B50;

typedef struct {
    u8 pad0[0x84];
    s16 h84;
    u8 pad86[0x9C - 0x86];
    s32 i9C;
} V_003BB258;
typedef struct {
    u8 pad0[0x68];
    V_003BB258 *vars;
    u8 pad6C[0x78 - 0x6C];
    s32 i78;
    u8 pad7C[0xAA - 0x7C];
    s16 hAA;
} M_003BB258;

/* localdecomp:start func_L01_003B84E8 */
void func_L01_003B84E8(void) {

}
/* localdecomp:end func_L01_003B84E8 */

/* localdecomp:start func_L01_003B84F0 */
#include "vu0.h"
extern f32 D_L01_001DE7CC_003B84F0;
__asm__(".extern D_L01_001DE7CC_003B84F0, 4");
extern s32 D_L01_001DE7D4_003B84F0;
__asm__(".extern D_L01_001DE7D4_003B84F0, 4");
extern f32 D_L01_001DE7D8_003B84F0;
__asm__(".extern D_L01_001DE7D8_003B84F0, 4");
extern f32 D_L01_001DE7DC_003B84F0;
__asm__(".extern D_L01_001DE7DC_003B84F0, 4");
extern f32 D_L01_001DE7E0_003B84F0;
__asm__(".extern D_L01_001DE7E0_003B84F0, 4");
extern f32 D_L01_001DE7E8_003B84F0;
__asm__(".extern D_L01_001DE7E8_003B84F0, 4");
extern f32 D_L01_001DE7EC_003B84F0;
__asm__(".extern D_L01_001DE7EC_003B84F0, 4");
extern u8 D_L01_00221098_003B84F0[];
__asm__(".extern D_L01_00221098_003B84F0, 16");
extern void func_00382580(void *, f32, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_003D8E60_003B84F0(void *, void *, f32, s32, f32, s32, f32, s32, s32, s32, s32);
extern u8 *func_L01_00475C60_003B84F0(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_L01_003303B8_003B84F0(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void func_L01_003B84F0(void *p, s32 n, s32 a, s32 cnt, s32 q, f32 x) {
    u8 loc[0x10];
    u8 *r;
    s32 k;
    f32 f20, f21, s;
    s32 j;
    u8 *tb;

    func_00382580(loc, D_L01_001DE7CC_003B84F0 * 0.5f * 0.020000001f, D_L01_001DE7CC_003B84F0 * 0.020000001f);
    func_L01_003D8E60_003B84F0(p, loc, -1e+05f, D_L01_001DE7D4_003B84F0, x * 3.5f, 7, -5.0f, 5, n, a, 0);
    if (cnt > 0) {
        if (func_00382468(cnt) == 0) {
            func_L01_003303B8_003B84F0(p, x, 0, 2, 2, 2, 1, 2, 1, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
    }
    if (n > 0) {
        tb = D_L01_00221098_003B84F0;
        do {
            func_00382580(loc, D_L01_001DE7D8_003B84F0 * 0.5f * 0.020000001f, D_L01_001DE7D8_003B84F0 * 0.020000001f);
            j = (q * 5 + 2) / 6;
            k = func_00382498(-2, 2);
            s = D_L01_001DE7E0_003B84F0 * x * 210000.0f;
            r = func_L01_00475C60_003B84F0(p, loc, j, k, 0x7F407FFF, 0x407FFF, s, s,
                func_003824E0(D_L01_001DE7E8_003B84F0 * 0.6f, D_L01_001DE7E8_003B84F0), 0);
            if (r != 0) {
                r[9] = 0xF2;
                r[2] = (*(u8 **)(tb + 0x184))[3];
            }
            if (func_00382468(5) == 0) {
                func_0038CE20(loc, loc, D_L01_001DE7DC_003B84F0);
                *(f32 *)(loc + 8) = fabs_asm(*(f32 *)(loc + 8));
                k = func_00382498(-2, 2);
                f20 = D_L01_001DE7E0_003B84F0 * x * 0.4f * 210000.0f;
                f21 = D_L01_001DE7E0_003B84F0 * x * 0.04f * 210000.0f;
                r = func_L01_00475C60_003B84F0(p, loc, j, k, 0x7F0048FF, 0x48FF, f20, f21,
                    func_003824E0(D_L01_001DE7EC_003B84F0 * 0.6f, D_L01_001DE7EC_003B84F0), 0);
                if (r != 0) {
                    r[9] = 0xF2;
                    r[2] = (*(u8 **)(tb + 0x184))[3];
                }
            }
            n--;
        } while (n != 0);
    }
}
/* localdecomp:end func_L01_003B84F0 */

/* localdecomp:start func_L01_003B8878 */
extern void func_00382580(void *, f32, f32);
extern s32 func_0038DC20(f32 *, f32);
extern void func_L01_003B84F0(void *, s32, s32, s32, s32, f32);
extern s32 D_L01_001DE7E4;
__asm__(".extern D_L01_001DE7E4, 4");

void func_L01_003B8878(void *m, f32 sx, f32 sy, f32 sz, f32 scale, s32 n, s32 a, s32 cnt) {
    u8 *obj = m;
    vu0_v4 v0, v1, v2;
    f32 fx, fy, fz;
    s32 i;

    a = (a == 0x1FF) ? 0xFF : a;
    fx = sx * scale;
    fy = sy * scale;
    fz = sz * scale;
    *(vu0_q *)&v0 = *(vu0_q *)(obj + 0x10);
    v0.w = scale + scale;
    if (func_0038DC20((f32 *)&v0, a > 128 ? (f32)a : 128.0f) >= 0) {
        func_00382580(&v1, fy * 0.8f, fy * 1.2f);
        v1.z += fx;
        vec_add_ab(&v1, &v1, obj + 0x10);
        for (i = 1; i >= 0; i--) {
            func_00382580(&v2, fz * 0.15f, fz);
            vec_add_ab(&v2, &v1, &v2);
            func_L01_003B84F0(&v2, n, a, cnt, D_L01_001DE7E4, scale * 0.04f);
        }
    }
}
/* localdecomp:end func_L01_003B8878 */

/* localdecomp:start func_L01_003B89F8 */
extern s16 *D_L01_0021DE20[];
extern int D_L01_001E0058;
extern int D_L01_001E001C;

void func_L01_003B89F8(void *a0, s32 a1) {
    M_3B9B00 *o = (M_3B9B00 *)a0;
    s16 *p;
    M_3B9B00 *m;

    for (p = D_L01_0021DE20[o->b21];
         o->b21 != 255 && o->b21 <= D_L01_001E0058 && p != 0 &&
         (p[-1] >= 0 || p == D_L01_0021DE20[o->b21]); p++) {
        m = (M_3B9B00 *)(D_L01_001E001C + ((*p & 0x7FFF) << 8));
        if (m == 0) {
            return;
        }
        if (a1 == 0) {
            if ((*(u8 *)&m->h34 ^ 1) & 1) {
                m->b31 = 0;
                m->h34 |= 1;
            }
        } else if (m->h34 & 1) {
            m->h34 &= 0xFFFE;
            m->b31 = 1;
        }
    }
}
/* localdecomp:end func_L01_003B89F8 */

/* localdecomp:start func_L01_003B8AD8 */
extern s32 D_001D545C;
extern s32 D_L01_001E6DB0[];
extern s32 func_L01_004BA800(void);
extern void func_L01_003B89F8(void *a0, s32 a1);

void func_L01_003B8AD8(void *a0, s32 a1, s32 a2) {
    if (D_001D545C == a1) {
        if (func_L01_004BA800() != 0) {
            if (D_L01_001E6DB0[0] == a2) {
                func_L01_003B89F8(a0, 0);
            }
        } else {
            func_L01_003B89F8(a0, 1);
        }
    }
}
/* localdecomp:end func_L01_003B8AD8 */

/* localdecomp:start func_L01_003B8B50 */
extern f32 D_001A4C68[];
extern s32 D_L01_001F3F40[];
extern u8 D_L01_001E29C0[];
extern s16 *D_L01_0021DE20[];
extern int D_L01_001E001C;
extern int D_L01_001E0058;
extern s32 func_L01_00445F40(void *, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_003C7C38(void *);
extern void func_L01_003B8E60(void *, s32);
extern s32 func_L01_00456500(void *, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_003B9BB8(void *);
extern void func_L01_003BB2E0(void *);
extern void func_L01_00404808(void (*)(void *), void *);

void func_L01_003B8B50(M_003B8B50 *o) {
    V_003B8B50 *v = o->v;

    if (o->h34 & 2) {
        return;
    }
    if (o->hAA != 0x1D3E && *(u8 *)0x1D5476 != 0) {
        func_L01_00445F40(o, 0x1D3E);
        o->f2C = o->p24->f24 * 1.5f;
        func_003C3A10(o, 5, 0, 0);
        func_003C7C38(o);
    }
    if (D_001D545C == 9) {
        if (D_L01_001F3F40[0] != 2) {
            return;
        }
    } else if (D_L01_001F3F40[0] != 0) {
        return;
    }
    func_L01_003B8AD8(o, 9, 1);
    func_L01_003B8AD8(o, 0x16, 0);
    switch (o->b20) {
    case 0:
        func_L01_003B8E60(o, o->b21);
        v->hAC = 0;
        break;
    case 1:
        if (v->iC != -1 && func_L01_00456500(D_L01_001E29C0, v->iC) != 0) {
            s16 *q;
            u8 *e;

            q = D_L01_0021DE20[o->b21];
            while (o->b21 != 0xFF && o->b21 <= D_L01_001E0058 && q != 0 &&
                   ((q != 0 && q[-1] >= 0) || q == D_L01_0021DE20[o->b21])) {
                e = (u8 *)(D_L01_001E001C + ((*q & 0x7FFF) << 8));
                if (e == 0)
                    break;
                e[0x31] = 0;
                *(u16 *)(e + 0x34) |= 1;
                q++;
            }
            func_L01_004450F0(o, 2, -1);
        }
        func_L01_003B9BB8(o);
        if (D_001D545C != 13 || !(89.0f < D_001A4C68[0]))
            func_L01_00404808(func_L01_003BB2E0, o);
        break;
    case 2:
        if (func_L01_00456500(D_L01_001E29C0, v->iC) == 0) {
            s16 *q;
            u8 *e;

            q = D_L01_0021DE20[o->b21];
            while (o->b21 != 0xFF && o->b21 <= D_L01_001E0058 && q != 0 &&
                   ((q != 0 && q[-1] >= 0) || q == D_L01_0021DE20[o->b21])) {
                e = (u8 *)(D_L01_001E001C + ((*q & 0x7FFF) << 8));
                if (e == 0)
                    break;
                e[0x31] = 1;
                *(u16 *)(e + 0x34) &= 0xFFFE;
                q++;
            }
            func_L01_004450F0(o, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L01_003B8B50 */

/* localdecomp:start func_L01_003B8E60 */
/* rac2's twin is InitRailGroupMembers (OpenRAC/rac2-decomp, L02_0038BD00-g8.c): the copy loops walk
   scaled/walker, the destination and the source with pointers as there (its qcopy is a plain copy here). */
typedef int u128_3B8E60 __attribute__((mode(TI)));
typedef union {
    u128_3B8E60 q;
    f32 f[4];
} R_3B8E60;
extern u8 *D_L01_0021F6C0[];
extern u8 D_001D5470_003B8E60[8];
__asm__(".extern D_001D5470_003B8E60, 16");
__asm__(".extern D_L01_001DE780, 4");
extern s32 D_L01_001DE780;
extern s32 D_L01_001DE780_003B8E60[2];
__asm__(".extern D_L01_001DE780_003B8E60, 16");
__asm__(".extern D_L01_001DE788, 4");
extern f32 D_L01_001DE788;
extern f32 D_L01_001DE788_003B8E60[2];
__asm__(".extern D_L01_001DE788_003B8E60, 16");
extern u128_3B8E60 D_L01_001DE7F0[];
extern u128_3B8E60 D_L01_001DE820[];
extern u128_3B8E60 D_L01_001DE840[];
extern u128_3B8E60 D_L01_001DE860[];
extern u128_3B8E60 D_L01_001DE8A0[];
extern u128_3B8E60 D_L01_001DE8C0[];
extern f32 func_0038CF00(void *, void *);
extern f32 func_00382538(void);
extern f32 func_L01_00443A18(f32, f32);

void func_L01_003B8E60(void *self, s32 idx) {
    s16 *fp;
    u8 *t;
    u8 *m;
    u8 *w;
    u8 *r;
    f32 len;
    f32 inv;
    f32 fn;
    f32 fc;
    f32 d;
    f32 sp1;
    f32 q;
    f32 k55;
    f32 km55;
    f32 km16;
    f32 km015;
    f32 k10;
    f32 k20;
    f32 km50;
    s32 n;
    s32 cnt;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s16 tmp;
    R_3B8E60 V[10];
    R_3B8E60 *scaled;

    fp = D_L01_0021DE20[idx];
    if (fp == 0) {
        return;
    }
    *(u8 *)((u8 *)self + 0x30) = 0xff;
    w = *(u8 **)((u8 *)self + 0x68);
    t = D_L01_0021F6C0[*(s32 *)w];
    len = func_0038CF00(t + 0x10, t + 0x20);
    fn = *(s32 *)t;
    inv = 1.0f / len;
    len = func_0038CF00(t + 0x10, t + *(s32 *)t * 16);
    *(s16 *)(w + 0x80) = len < 5.0f;
    *(f32 *)(w + 0x14) = *(f32 *)(w + 8) * 0.020000001f * inv;
    *(u8 **)(w + 0x70) = t;
    fp = D_L01_0021DE20[idx];
    i = 0;
    cnt = 1;
    while (!(fp[i] & 0x8000)) {
        if (i > 0) {
            j = func_00382468(i);
            tmp = fp[j];
            fp[j] = fp[i];
            fp[i] = tmp;
        }
        i++;
        cnt++;
    }
    d = (f32)*(s32 *)t * 0.400000006f / (f32)cnt;
    sp1 = *(f32 *)(w + 0x14) * 0.25f / d;
    fp = D_L01_0021DE20[idx];
    n = cnt - 1;
    k20 = 2.0f;
    k10 = 1.0f;
    km16 = -1.60000002f;
    km015 = -0.150000006f;
    km50 = -5.0f;
    k55 = 5.5f;
    km55 = -5.5f;
    do {
        m = (u8 *)(D_L01_001E001C + ((*(u16 *)fp & 0x7fff) << 8));
        w = *(u8 **)(m + 0x68);
        if (m != self) {
            *(u16 *)(m + 0x34) |= 2;
        }
        if (*(s16 *)(m + 0xaa) != 0x1d3e && D_001D5470_003B8E60[6] != 0) {
            func_L01_00445F40(m, 0x1d3e);
            *(f32 *)(m + 0x2c) = *(f32 *)(*(u8 **)(m + 0x24) + 0x24) * 1.5f;
            func_003C3A10(m, 5, 0, 0);
            func_003C7C38(m);
        }
        *(f32 *)(w + 0x10) = (f32)n / (f32)cnt * fn;
        *(f32 *)(w + 0x8c) = d;
        *(f32 *)(w + 0x94) = sp1 * func_003824E0(0.75f, 1.25f);
        *(f32 *)(w + 0x90) = func_00382538();
        qzero(w + 0x20);
        *(s16 *)(w + 0x82) = 1;
        *(f32 *)(w + 0x28) = *(f32 *)(w + 4) * func_L01_00443A18(0.5f, 1.0f);
        *(s16 *)(w + 0x86) = (func_00382498(D_L01_001DE780, D_L01_001DE780_003B8E60[1]) * 5 + 2) / 6;
        *(f32 *)(w + 0x78) = func_00382538();
        *(f32 *)(w + 0x7c) = func_L01_00443A18(D_L01_001DE788, D_L01_001DE788_003B8E60[1]) * 0.0174532924f * 0.020000001f;
        *(f32 *)(w + 0x88) = *(f32 *)(m + 0x2c) / *(f32 *)(*(u8 **)(m + 0x24) + 0x24);
        *(s32 *)(w + 0x18) = -1;
        *(s32 *)(w + 0x1c) = 0;
        *(s32 *)(w + 0x98) = 0;
        if (*(s16 *)(m + 0xaa) == 0x9b0) {
            V[0].q = 0;
            V[1].q = 0;
            V[2].q = 0;
            V[0].f[1] = 0.75f;
            V[1].f[0] = V[0].f[0] = -2.0999999f;
            V[1].f[1] = -0.75f;
            V[1].f[2] = V[0].f[2] = 0.860000014f;
            V[2].f[0] = -3.0f;
            V[2].f[2] = -0.670000017f;
            func_0038CE20(&V[0], &V[0], *(f32 *)(w + 0x88));
            *(u128_3B8E60 *)(w + 0x30) = V[0].q;
            func_0038CE20(&V[1], &V[1], *(f32 *)(w + 0x88));
            *(u128_3B8E60 *)(w + 0x40) = V[1].q;
            func_0038CE20(&V[2], &V[2], *(f32 *)(w + 0x88));
            {
                u128_3B8E60 T0 = D_L01_001DE7F0[0];
                u128_3B8E60 T1 = D_L01_001DE7F0[1];
                u128_3B8E60 TV = V[2].q;
                u128_3B8E60 T2 = D_L01_001DE7F0[2];
                *(u128_3B8E60 *)(w + 0x50) = TV;
                V[3].q = T0;
                V[4].q = T1;
                V[5].q = T2;
            }
            for (k = 0; k < 3; k++) {
                func_0038CE20(w + 0xb0 + k * 16, &V[3 + k], *(f32 *)(w + 0x88));
            }
        }
        if (*(s16 *)(m + 0xaa) == 0x1c87) {
            V[0].q = 0;
            V[1].q = 0;
            V[0].f[0] = -3.70000005f;
            V[0].f[1] = -1.70000005f;
            V[0].f[2] = 4.0f;
            V[1].f[0] = -3.70000005f;
            V[1].f[1] = 1.70000005f;
            V[1].f[2] = 4.0f;
            func_0038CE20(&V[0], &V[0], *(f32 *)(w + 0x88));
            *(u128_3B8E60 *)(w + 0x30) = V[0].q;
            func_0038CE20(&V[1], &V[1], *(f32 *)(w + 0x88));
            {
                u128_3B8E60 T0 = D_L01_001DE820[0];
                u128_3B8E60 T1 = D_L01_001DE820[1];
                *(u128_3B8E60 *)(w + 0x40) = V[1].q;
                V[2].q = T0;
                V[3].q = T1;
            }
            for (k = 0; k < 2; k++) {
                func_0038CE20(w + 0xb0 + k * 16, &V[2 + k], *(f32 *)(w + 0x88));
            }
        }
        if (*(s16 *)(m + 0xaa) == 0x1a78) {
            V[0].q = 0;
            V[1].q = 0;
            V[0].f[0] = -3.75f;
            V[0].f[1] = 2.5999999f;
            V[0].f[2] = k20;
            V[0].f[3] = k10;
            V[1].f[0] = -3.75f;
            V[1].f[1] = -2.5999999f;
            V[1].f[2] = k20;
            V[1].f[3] = k10;
            func_0038CE20(&V[0], &V[0], *(f32 *)(w + 0x88));
            *(u128_3B8E60 *)(w + 0x30) = V[0].q;
            func_0038CE20(&V[1], &V[1], *(f32 *)(w + 0x88));
            {
                u128_3B8E60 T0 = D_L01_001DE840[0];
                u128_3B8E60 T1 = D_L01_001DE840[1];
                *(u128_3B8E60 *)(w + 0x40) = V[1].q;
                V[2].q = T0;
                V[3].q = T1;
            }
            for (k = 0; k < 2; k++) {
                func_0038CE20(w + 0xb0 + k * 16, &V[2 + k], *(f32 *)(w + 0x88));
            }
        }
        if (*(s16 *)(m + 0xaa) == 0x1c46) {
            V[0].q = 0;
            V[0].f[0] = km16;
            V[0].f[2] = km015;
            V[0].f[3] = k10;
            func_0038CE20(&V[0], &V[0], *(f32 *)(w + 0x88));
            *(u128_3B8E60 *)(w + 0x30) = V[0].q;
            V[1].q = 0;
            V[1].f[0] = km16;
            V[1].f[2] = km015;
            V[1].f[3] = k10;
            func_0038CE20(w + 0xb0, &V[1], *(f32 *)(w + 0x88));
        }
        if (*(s16 *)(m + 0xaa) == 0xb13) {
            V[0].q = 0;
            V[1].q = 0;
            V[0].f[0] = -3.67799997f;
            V[0].f[1] = 0.808000028f;
            V[0].f[2] = 0.100000001f;
            V[0].f[3] = k10;
            V[1].f[0] = -3.67799997f;
            V[1].f[1] = -0.808000028f;
            V[1].f[2] = 0.100000001f;
            V[1].f[3] = k10;
            func_0038CE20(&V[0], &V[0], *(f32 *)(w + 0x88));
            *(u128_3B8E60 *)(w + 0x30) = V[0].q;
            func_0038CE20(&V[1], &V[1], *(f32 *)(w + 0x88));
            *(u128_3B8E60 *)(w + 0x40) = V[1].q;
        }
        if (*(s16 *)(m + 0xaa) == 0x1d94) {
            V[0].q = 0;
            V[1].q = 0;
            V[2].q = 0;
            V[3].q = 0;
            V[0].f[0] = km50;
            V[0].f[1] = k55;
            V[0].f[2] = 4.5f;
            V[0].f[3] = k10;
            V[1].f[0] = km50;
            V[1].f[1] = km55;
            V[1].f[2] = 4.5f;
            V[1].f[3] = k10;
            V[2].f[0] = km50;
            V[2].f[1] = k55;
            V[2].f[2] = k20;
            V[2].f[3] = k10;
            V[3].f[0] = km50;
            V[3].f[1] = km55;
            V[3].f[2] = k20;
            V[3].f[3] = k10;
            func_0038CE20(&V[0], &V[0], *(f32 *)(w + 0x88));
            *(u128_3B8E60 *)(w + 0x30) = V[0].q;
            func_0038CE20(&V[1], &V[1], *(f32 *)(w + 0x88));
            *(u128_3B8E60 *)(w + 0x40) = V[1].q;
            func_0038CE20(&V[2], &V[2], *(f32 *)(w + 0x88));
            *(u128_3B8E60 *)(w + 0x50) = V[2].q;
            func_0038CE20(&V[3], &V[3], *(f32 *)(w + 0x88));
            {
                u128_3B8E60 T0 = D_L01_001DE860[0];
                u128_3B8E60 T1 = D_L01_001DE860[1];
                u128_3B8E60 T2 = D_L01_001DE860[2];
                u128_3B8E60 TV = V[3].q;
                u128_3B8E60 T3 = D_L01_001DE860[3];
                *(u128_3B8E60 *)(w + 0x60) = TV;
                V[6].q = T0;
                V[7].q = T1;
                V[8].q = T2;
                V[9].q = T3;
            }
            for (k = 0; k < 4; k++) {
                func_0038CE20(w + 0xb0 + k * 16, &V[6 + k], *(f32 *)(w + 0x88));
            }
        }
        if (*(s16 *)(m + 0xaa) == 0x127d) {
            V[0].q = 0;
            V[1].q = 0;
            V[0].f[0] = -0.165000007f;
            V[0].f[1] = 0.699999988f;
            V[0].f[2] = -0.160999998f;
            V[0].f[3] = k10;
            V[1].f[0] = -0.165000007f;
            V[1].f[1] = -0.699999988f;
            V[1].f[2] = -0.160999998f;
            V[1].f[3] = k10;
            func_0038CE20(&V[0], &V[0], *(f32 *)(w + 0x88));
            *(u128_3B8E60 *)(w + 0x30) = V[0].q;
            func_0038CE20(&V[1], &V[1], *(f32 *)(w + 0x88));
            *(u128_3B8E60 *)(w + 0x40) = V[1].q;
            {
                R_3B8E60 *walker;
                u8 *dst;
                u128_3B8E60 *s;
                scaled = &V[2];
                walker = scaled;
                dst = w + 0xb0;
                s = (u128_3B8E60 *)(w + 0x30);
                for (l = 0; l < 2; l++) {
                    V[2 + l].q = *s;
                    func_0038CE20(dst, walker, *(f32 *)(w + 0x88));
                    dst += 16;
                    walker++;
                    s++;
                }
            }
        }
        if (*(s16 *)(m + 0xaa) == 0x1c4d) {
            V[0].q = 0;
            V[1].q = 0;
            V[0].f[0] = -1.89999998f;
            V[0].f[1] = 0.839999974f;
            V[0].f[2] = -0.200000003f;
            V[0].f[3] = k10;
            V[1].f[0] = -1.89999998f;
            V[1].f[1] = -0.839999974f;
            V[1].f[2] = -0.200000003f;
            V[1].f[3] = k10;
            func_0038CE20(&V[0], &V[0], *(f32 *)(w + 0x88));
            *(u128_3B8E60 *)(w + 0x30) = V[0].q;
            func_0038CE20(&V[1], &V[1], *(f32 *)(w + 0x88));
            {
                u128_3B8E60 T0 = D_L01_001DE8A0[0];
                u128_3B8E60 T1 = D_L01_001DE8A0[1];
                *(u128_3B8E60 *)(w + 0x40) = V[1].q;
                V[2].q = T0;
                V[3].q = T1;
            }
            for (k = 0; k < 2; k++) {
                func_0038CE20(w + 0xb0 + k * 16, &V[2 + k], *(f32 *)(w + 0x88));
            }
        }
        if (*(s16 *)(m + 0xaa) == 0x1290) {
            V[0].q = 0;
            V[1].q = 0;
            V[2].q = 0;
            V[0].f[0] = -0.823000014f;
            V[0].f[1] = 0.698000014f;
            V[0].f[2] = -0.218999997f;
            V[0].f[3] = k10;
            V[1].f[0] = -0.823000014f;
            V[1].f[1] = -0.698000014f;
            V[1].f[2] = -0.218999997f;
            V[1].f[3] = k10;
            V[2].f[0] = -1.37600005f;
            V[2].f[2] = 0.208000004f;
            V[2].f[3] = k10;
            func_0038CE20(&V[0], &V[0], *(f32 *)(w + 0x88));
            *(u128_3B8E60 *)(w + 0x30) = V[0].q;
            func_0038CE20(&V[1], &V[1], *(f32 *)(w + 0x88));
            *(u128_3B8E60 *)(w + 0x40) = V[1].q;
            func_0038CE20(&V[2], &V[2], *(f32 *)(w + 0x88));
            *(u128_3B8E60 *)(w + 0x50) = V[2].q;
            {
                R_3B8E60 *walker;
                u8 *dst;
                u128_3B8E60 *s;
                scaled = &V[3];
                walker = scaled;
                dst = w + 0xb0;
                s = (u128_3B8E60 *)(w + 0x30);
                for (l = 0; l < 3; l++) {
                    V[3 + l].q = *s;
                    func_0038CE20(dst, walker, *(f32 *)(w + 0x88));
                    dst += 16;
                    walker++;
                    s++;
                }
            }
        }
        if (*(s16 *)(m + 0xaa) == 0x1340) {
            V[0].q = 0;
            V[1].q = 0;
            V[0].f[0] = -0.215000004f;
            V[0].f[1] = 2.13199997f;
            V[0].f[2] = -0.319000006f;
            V[0].f[3] = k10;
            V[1].f[0] = -0.215000004f;
            V[1].f[1] = -2.13199997f;
            V[1].f[2] = -0.319000006f;
            V[1].f[3] = k10;
            func_0038CE20(&V[0], &V[0], *(f32 *)(w + 0x88));
            *(u128_3B8E60 *)(w + 0x30) = V[0].q;
            func_0038CE20(&V[1], &V[1], *(f32 *)(w + 0x88));
            {
                u128_3B8E60 T0 = D_L01_001DE8C0[0];
                u128_3B8E60 T1 = D_L01_001DE8C0[1];
                *(u128_3B8E60 *)(w + 0x40) = V[1].q;
                V[2].q = T0;
                V[3].q = T1;
            }
            for (k = 0; k < 2; k++) {
                func_0038CE20(w + 0xb0 + k * 16, &V[2 + k], *(f32 *)(w + 0x88));
            }
        }
        *(u8 *)(m + 0x20) = 1;
        if (D_001D545C != 0x10 && D_001D545C != 1 && D_001D545C != 5 && D_001D545C != 0xe) {
            *(s16 *)(m + 0x32) = 0xbe;
        }
        n--;
    } while (*fp++ >= 0);
}
/* localdecomp:end func_L01_003B8E60 */

/* localdecomp:start func_L01_003B9BB8 */
extern s16 *D_L01_0021DE20_003B9BB8[];
extern int D_L01_001E0058_003B9BB8;
extern int D_L01_001E001C_003B9BB8;
extern f32 D_L01_001DE8E0;
__asm__(".extern D_L01_001DE8E0, 4");
extern s32 D_001D545C;
extern u8 D_001D5476;
__asm__(".extern D_001D5476, 16");
typedef struct { u8 p0[0x20]; f32 f20; u8 p24[4]; s32 f28; s32 f2C; } S_2A40_3B9BB8;
extern S_2A40_3B9BB8 D_L01_001E2A40_003B9BB8;
extern s32 func_L01_00445F40(void *, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_003C7C38(void *);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_L01_00477998(void *, s32, void *, void *, s32, f32);
extern void *func_L01_00447490(void *, s32, s32);
extern void func_L01_00459C50(s32);
extern void func_L01_00450DE8(void *, void *, f32, f32, f32);
extern void func_L01_0044AF78(void *, void *, void *, f32, f32, f32, s32, s32, s32, f32, f32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00452310(void *, s32, void *, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_L01_00459590(void *, s32, f32);
extern void func_L01_003B84F0(void *, s32, s32, s32, s32, f32);
extern s32 func_0038CB00(void *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_003B8878(void *, f32, f32, f32, f32, s32, s32, s32);
extern void func_003C4138(void *, f32, f32);
extern void func_L01_003BA358(void *);
extern void func_L01_003BB258(M_003BB258 *);

typedef int Q_003B9BB8 __attribute__((mode(TI)));

void func_L01_003B9BB8(void *arg0)
{
    u8 *obj = (u8 *)arg0;
    u8 *v = *(u8 **)(obj + 0x68);
    f32 ang = D_L01_001DE8E0 * 0.017453292f * 0.020000001f;
    s32 *p70 = *(s32 **)(v + 0x70);
    f32 wrap = (f32)*p70;
    f32 step = *(f32 *)(v + 0x14);
    s16 h80 = *(s16 *)(v + 0x80);
    u8 *m;
    u8 *w;
    s16 *p;
    f32 x;
    f32 f22;
    f32 f20;
    f32 *qp;
    u8 *c0;
    f32 q[4] __attribute__((aligned(16)));
    f32 r[4] __attribute__((aligned(16)));
    f32 t[4] __attribute__((aligned(16)));
    s32 i;

    m = 0;
    w = 0;
    for (p = D_L01_0021DE20_003B9BB8[obj[0x21]];
         obj[0x21] != 0xFF && obj[0x21] <= D_L01_001E0058_003B9BB8 && p != 0 &&
         (p[-1] >= 0 || p == D_L01_0021DE20_003B9BB8[obj[0x21]]);
         p++) {
        m = (u8 *)(D_L01_001E001C_003B9BB8 + ((*(u16 *)p & 0x7FFF) << 8));
        if (m == 0) {
            return;
        }
        w = *(u8 **)(m + 0x68);
        f22 = *(f32 *)(m + 0xF8);
        if (*(s16 *)(m + 0xAA) != 0x1D3E && D_001D5476 != 0) {
            func_L01_00445F40(m, 0x1D3E);
            ((M_003B8B50 *)m)->f2C = ((M_003B8B50 *)m)->p24->f24 * 1.5f;
            func_003C3A10(m, 5, 0, 0);
            func_003C7C38(m);
        }
        x = *(f32 *)(w + 0x10) + *(f32 *)(w + 0x8C) * func_0038D0B0(*(f32 *)(w + 0x90));
        if (wrap <= x) {
            x -= wrap;
        } else if (x < 0.0f) {
            x += wrap;
        }
        func_L01_00477998(p70, h80, m + 0x10, m + 0xF0, 0, x);
        *(f32 *)(w + 0x78) = func_0038DAB8(*(f32 *)(w + 0x78), *(f32 *)(w + 0x7C));
        *(f32 *)(m + 0x18) = *(f32 *)(m + 0x18) + func_0038D0B0(*(f32 *)(w + 0x78));
        *(f32 *)(w + 0x10) = *(f32 *)(w + 0x10) + step;
        if (wrap <= *(f32 *)(w + 0x10)) {
            *(f32 *)(w + 0x10) = *(f32 *)(w + 0x10) - wrap;
        }
        *(f32 *)(w + 0x90) = func_0038DAB8(*(f32 *)(w + 0x90), *(f32 *)(w + 0x94));
        if (func_L01_00447490(m, 0x8010000, 0) != 0) {
            if (m[0x31] != 0) {
                if (D_001D545C == 0x10 && *(s16 *)(m + 0xAA) == 0x1C4E) {
                    func_L01_00459C50(0x12);
                    *(s16 *)(w + 0xAE) = 5;
                    if (*(s16 *)(w + 0xAC) == 0) {
                        *(s16 *)(w + 0xAC) = 0xFA;
                    }
                } else {
                    m[0x31] = 0;
                    *(u16 *)(m + 0x34) = *(u16 *)(m + 0x34) | 1;
                    *(s32 *)(m + 0x98) = 0;
                    *(Q_003B9BB8 *)(q) = 0;
                    q[2] = 0.060000002f;
                    func_L01_00450DE8(m, r, 0.0f, 0.0f, 0.0f);
                    func_L01_0044AF78(m, q, r, 0.0f, 0.0f, 5.0f, 0x23, 8, 0x10, 2.5f, 0.0f, -1, 1, 3.0f, 15.0f, 10, -1, 0, 0x1010001);
                    if (*(s16 *)(m + 0xAA) == 0x1C46 || *(s16 *)(m + 0xAA) == 0x1C87) {
                        func_003A52A0(0, 0, m);
                    }
                    if (*(s16 *)(m + 0xAA) == 0xB13) {
                        func_003A52A0(1, 0, m);
                    }
                    func_0038CF68(t, m + 0xC0, *(f32 *)(w + 8) * 0.020000001f * 0.6f);
                    func_L01_00452310(m, 0xFF, t, 1, 0x23, 1.3f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
                }
            }
        }
        m[0xA8] = 0xFF;
        if (*(s16 *)(w + 0xAC) != 0 && *(s16 *)(m + 0xAA) == 0x1C4E) {
            for (i = 0; i < *(s16 *)(w + 0xAE); i++) {
                func_003C2F58(m, i, q);
                qp = q;
                *(Q_003B9BB8 *)r = *(Q_003B9BB8 *)qp;
                r[3] = 5.0f;
                if (func_L01_00459590(r, 0, 255.0f) >= 0) {
                    func_L01_003B84F0(qp, 2, 0xFF, 0x5A, 0x32, 0.75f);
                }
            }
            if (func_0038CB00(w + 0xAC) != 0) {
                m[0x31] = 0;
                *(u16 *)(m + 0x34) = *(u16 *)(m + 0x34) | 1;
                *(s32 *)(m + 0x98) = 0;
                f20 = *(f32 *)(m + 0x2C) / *(f32 *)(*(u8 **)(m + 0x24) + 0x24);
                func_L01_003303B8(m + 0x10, 0, 0x19, 0, 0x14, 3, 0xA, 2, f20 * 0.15f, 0.0f, 0.0f, 2.0f,
                                  0, 1, 1, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                D_L01_001E2A40_003B9BB8.f2C = 0;
                D_L01_001E2A40_003B9BB8.f28 = 0x25;
                D_L01_001E2A40_003B9BB8.f20 = 1.0f;
                c0 = m + 0xC0;
                for (i = 14; i >= 0; i--) {
                    func_L01_003B8878(m, 0.0f, 0.35f, 0.05f, f20, 3, 0xFF, 0);
                }
                func_0038CF68(t, c0, *(f32 *)(w + 8) * 0.020000001f * 0.6f);
                func_L01_00452310(m, 0x3FF, t, 1, 0x23, 1.3f, 6.0f, 12.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
            }
        }
        if (m[0x31] != 0 && ((*(u8 *)(m + 0x34) ^ 1) & 1) != 0) {
            x = -func_0038DB00(*(f32 *)(m + 0xF8), f22) * 50.0f;
            if (0.7853982f < x) {
                x = 0.7853982f;
            }
            if (x < -0.7853982f) {
                x = -0.7853982f;
            }
            func_003C4138(m + 0xF0, x, ang);
            if (*(s16 *)(w + 0x82) != 0) {
                func_L01_003BA358(m);
            }
            func_L01_003BB258((M_003BB258 *)m);
        }
        func_003C7C38(m);
    }
}
/* localdecomp:end func_L01_003B9BB8 */

/* localdecomp:start func_L01_003BA358 */
extern u8 D_L01_001E29C0_003BA358[];
extern s32 D_001D545C_003BA358;
__asm__(".extern D_001D545C_003BA358, 16");
extern f32 func_0038CF00(void *, void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_0038CB00(void *);
extern u8 *func_L01_00470150(void *, void *, s32, s32, s32, f32, f32, s32, s32, s32, f32, s32, s32);

void func_L01_003BA358(void *arg0)
{
    u8 *m = (u8 *)arg0;
    u8 *w = *(u8 **)(m + 0x68);

    if (*(s16 *)(m + 0xAA) == 0xD2C) {
        if (func_0038CB00(w + 0x84) != 0) {
            *(s16 *)(w + 0x84) = 0x1D;
            *(s32 *)(w + 0x9C) = *(s32 *)(w + 0x9C) == 0;
        }
        *(s32 *)(m + 0x78) = func_0038DBD8(*(s32 *)(m + 0x78), 0x50000046, 0.18f);
    }
    if (D_001D545C_003BA358 == 13 && 89.0f < D_001A4C68[0]) {
        return;
    }
    switch (*(s16 *)(m + 0xAA)) {
    case 0x9B0:
        {
        f32 dist = func_0038CF00(D_L01_001E29C0_003BA358, m + 0x10);
        if (dist < (f32)*(s32 *)(w + 0xA0)) {
            func_L01_00470150(w + 0x30, m, 0x40804040, -1, 0, *(f32 *)(w + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(w + 0x40, m, 0x40804040, -1, 0, *(f32 *)(w + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(w + 0x50, m, 0x40804040, -1, 0, *(f32 *)(w + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
        }
        if (dist < (f32)*(s32 *)(w + 0xA4)) {
            func_L01_00470150(w + 0x30, m, 0x20804040, -1, 1, *(f32 *)(w + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(w + 0x40, m, 0x20804040, -1, 1, *(f32 *)(w + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(w + 0x50, m, 0x20804040, -1, 1, *(f32 *)(w + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x1C87:
        {
        f32 dist = func_0038CF00(D_L01_001E29C0_003BA358, m + 0x10);
        if (dist < (f32)*(s32 *)(w + 0xA0)) {
            func_L01_00470150(w + 0x30, m, 0x405696FF, -1, 0, *(f32 *)(w + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(w + 0x40, m, 0x405696FF, -1, 0, *(f32 *)(w + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
        }
        if (dist < (f32)*(s32 *)(w + 0xA4)) {
            func_L01_00470150(w + 0x30, m, 0x205696FF, -1, 1, *(f32 *)(w + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(w + 0x40, m, 0x205696FF, -1, 1, *(f32 *)(w + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x1A78:
        {
        f32 dist = func_0038CF00(D_L01_001E29C0_003BA358, m + 0x10);
        if (dist < (f32)*(s32 *)(w + 0xA0)) {
            func_L01_00470150(w + 0x30, m, 0x4096FF56, -1, 0, *(f32 *)(w + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(w + 0x40, m, 0x4096FF56, -1, 0, *(f32 *)(w + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
        }
        if (dist < (f32)*(s32 *)(w + 0xA4)) {
            func_L01_00470150(w + 0x30, m, 0x2096FF56, -1, 1, *(f32 *)(w + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(w + 0x40, m, 0x2096FF56, -1, 1, *(f32 *)(w + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x1C46:
        {
        f32 dist = func_0038CF00(D_L01_001E29C0_003BA358, m + 0x10);
        if (dist < (f32)*(s32 *)(w + 0xA0)) {
            func_L01_00470150(w + 0x30, m, 0x40804040, -1, 0, *(f32 *)(w + 0x88) * 756000.0f * 0.45f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(w + 0x40, m, 0x40804040, -1, 0, *(f32 *)(w + 0x88) * 756000.0f * 0.45f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
        }
        if (dist < (f32)*(s32 *)(w + 0xA4)) {
            func_L01_00470150(w + 0x30, m, 0x20804040, -1, 1, *(f32 *)(w + 0x88) * 777000.0f * 0.25f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(w + 0x40, m, 0x20804040, -1, 1, *(f32 *)(w + 0x88) * 777000.0f * 0.25f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0xB13:
        {
        f32 dist = func_0038CF00(D_L01_001E29C0_003BA358, m + 0x10);
        if (dist < (f32)*(s32 *)(w + 0xA0)) {
            func_L01_00470150(w + 0x30, m, 0x40804040, -1, 0, *(f32 *)(w + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(w + 0x40, m, 0x40804040, -1, 0, *(f32 *)(w + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
        }
        if (dist < (f32)*(s32 *)(w + 0xA4)) {
            func_L01_00470150(w + 0x30, m, 0x20804040, -1, 1, *(f32 *)(w + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(w + 0x40, m, 0x20804040, -1, 1, *(f32 *)(w + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x1D94:
        {
        f32 dist = func_0038CF00(D_L01_001E29C0_003BA358, m + 0x10);
        if (dist < (f32)*(s32 *)(w + 0xA0)) {
            func_L01_00470150(w + 0x30, m, 0x40202080, -1, 0, *(f32 *)(w + 0x88) * 1133999.875f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(w + 0x40, m, 0x40202080, -1, 0, *(f32 *)(w + 0x88) * 1133999.875f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(w + 0x50, m, 0x40202080, -1, 0, *(f32 *)(w + 0x88) * 1133999.875f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(w + 0x60, m, 0x40202080, -1, 0, *(f32 *)(w + 0x88) * 1133999.875f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
        }
        if (dist < (f32)*(s32 *)(w + 0xA4)) {
            func_L01_00470150(w + 0x30, m, 0x205696FF, -1, 1, *(f32 *)(w + 0x88) * 1165500.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(w + 0x40, m, 0x205696FF, -1, 1, *(f32 *)(w + 0x88) * 1165500.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(w + 0x50, m, 0x205696FF, -1, 1, *(f32 *)(w + 0x88) * 1165500.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(w + 0x60, m, 0x205696FF, -1, 1, *(f32 *)(w + 0x88) * 1165500.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x127D:
        {
        f32 dist = func_0038CF00(D_L01_001E29C0_003BA358, m + 0x10);
        if (dist < (f32)*(s32 *)(w + 0xA0)) {
            func_L01_00470150(w + 0x30, m, 0x40202080, -1, 0, *(f32 *)(w + 0x88) * 210000.0f * 1.4f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(w + 0x40, m, 0x40202080, -1, 0, *(f32 *)(w + 0x88) * 210000.0f * 1.4f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
        }
        if (dist < (f32)*(s32 *)(w + 0xA4)) {
            func_L01_00470150(w + 0x30, m, 0x205696FF, -1, 1, *(f32 *)(w + 0x88) * 210000.0f * 1.1f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(w + 0x40, m, 0x205696FF, -1, 1, *(f32 *)(w + 0x88) * 210000.0f * 1.1f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x1290:
        {
        f32 dist = func_0038CF00(D_L01_001E29C0_003BA358, m + 0x10);
        if (dist < (f32)*(s32 *)(w + 0xA0)) {
            func_L01_00470150(w + 0x30, m, 0x40804020, -1, 0, *(f32 *)(w + 0x88) * 210000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(w + 0x40, m, 0x40804020, -1, 0, *(f32 *)(w + 0x88) * 210000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            func_L01_00470150(w + 0x50, m, 0x40804020, -1, 0, *(f32 *)(w + 0x88) * 210000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
        }
        if (dist < (f32)*(s32 *)(w + 0xA4)) {
            func_L01_00470150(w + 0x30, m, 0x20905010, -1, 1, *(f32 *)(w + 0x88) * 210000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(w + 0x40, m, 0x20905010, -1, 1, *(f32 *)(w + 0x88) * 210000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            func_L01_00470150(w + 0x50, m, 0x20905010, -1, 1, *(f32 *)(w + 0x88) * 210000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    }
}
/* localdecomp:end func_L01_003BA358 */

/* localdecomp:start func_L01_003BB258 */
extern s32 func_0038CB00(void *p);
extern s32 func_0038DBD8(s32 a, s32 b, f32 f);

void func_L01_003BB258(M_003BB258 *a0) {
    V_003BB258 *v = a0->vars;

    if (a0->hAA != 0x9B0) {
        return;
    }
    if (func_0038CB00(&v->h84) != 0) {
        v->h84 = 0x2A;
        v->i9C = (v->i9C == 0);
    }
    a0->i78 = func_0038DBD8(a0->i78, v->i9C != 0 ? 0x50787878 : 0x50141414, 0.18f);
}
/* localdecomp:end func_L01_003BB258 */

/* localdecomp:start func_L01_003BB2E0 */
extern void func_L01_003BC320(S_3BAAD8m *o);
extern void func_L01_003BC0F8(Moby_003BA8B0 *self);
extern void func_L01_003BBF18(M_3BA6D0 *a0);
extern void func_L01_003BBD38(M_3BA4F0 *a0);
extern void func_L01_003BBB30(M_3BA2E8 *a0);
extern void func_L01_003BB348(M_3B9B00 *a0);
extern void func_L01_003BB550(M_3B9D08 *a0);
extern void func_L01_003BB750(M_003B9F08 *o);
extern void func_L01_003BB940(M_003BA0F8 *o);

void func_L01_003BB2E0(void *a0)
{
    ((void (*)(void *a))func_L01_003BB348)(a0);
    ((void (*)(void *a))func_L01_003BB750)(a0);
    ((void (*)(void *a))func_L01_003BB940)(a0);
    ((void (*)(void *a))func_L01_003BBB30)(a0);
    ((void (*)(void *a))func_L01_003BBD38)(a0);
    ((void (*)(void *a))func_L01_003BBF18)(a0);
    ((void (*)(void *a))func_L01_003BC0F8)(a0);
    ((void (*)(void *a))func_L01_003BC320)(a0);
    ((void (*)(void *a))func_L01_003BB550)(a0);
}
/* localdecomp:end func_L01_003BB2E0 */

/* localdecomp:start func_L01_003BB348 */



extern s16 *D_L01_0021DE20[];
extern int D_L01_001E0058;
extern int D_L01_001E001C;
extern void func_0038CE50(f32 *, M_3B9B00 *, f32);
extern int func_L01_0040AF60(void);
extern int func_0038DC20(f32 *, f32);
extern void func_L01_0040A4A0(M_3B9B00 *, void *, int, int, int, int, f32, f32, f32);

void func_L01_003BB348(M_3B9B00 *a0) {
    s16 *p;
    M_3B9B00 *m;
    V_3B9B00 *v;
    f32 buf[4];
    int flag;

    if (a0->b21 == 255) {
        return;
    }
    flag = func_L01_0040AF60();
    for (p = D_L01_0021DE20[a0->b21];
         a0->b21 != 255 && a0->b21 <= D_L01_001E0058 && p != 0 &&
         (p[-1] >= 0 || p == D_L01_0021DE20[a0->b21]); p++) {
        m = (M_3B9B00 *)(D_L01_001E001C + ((*p & 0x7FFF) << 8));
        if (m == 0) {
            return;
        }
        v = m->vars;
        if (m->b31 == 0) {
            continue;
        }
        func_0038CE50(buf, m, 0.0009765625f);
        buf[3] *= 1.1f;
        if (func_0038DC20(buf, (f32)v->iA8) == -1) {
            continue;
        }
        if (m->h34 & 1) {
            continue;
        }
        if (m->hAA != 2480) {
            continue;
        }
        if (m->b20 != 1) {
            continue;
        }
        if (flag) {
            v->f1C -= 0.1f;
            if (v->f1C <= -8.0f) {
                v->f1C += 8.0f;
            }
        }
        func_L01_0040A4A0(m, v->bB0, 3, 0x60804040, 0x204090, 23, v->f88 * 0.8f, v->f88 * 5.0f, v->f1C);
    }
}
/* localdecomp:end func_L01_003BB348 */

/* localdecomp:start func_L01_003BB550 */
extern void func_0038CE50(f32 *, M_3B9B00 *, f32);
extern void func_L01_0040A4A0(M_3B9B00 *, void *, int, int, int, int, f32, f32, f32);



extern s16 *D_L01_0021DE20[];
extern int D_L01_001E0058;
extern int D_L01_001E001C;
extern int func_L01_0040AF60(void);
extern int func_0038DC20(f32 *, f32);

void func_L01_003BB550(M_3B9D08 *a0) {
    s16 *p;
    M_3B9D08 *m;
    V_3B9D08 *v;
    f32 buf[4];
    int flag;

    if (a0->b21 == 255) {
        return;
    }
    flag = func_L01_0040AF60();
    for (p = D_L01_0021DE20[a0->b21];
         a0->b21 != 255 && a0->b21 <= D_L01_001E0058 && p != 0 &&
         (p[-1] >= 0 || p == D_L01_0021DE20[a0->b21]); p++) {
        m = (M_3B9D08 *)(D_L01_001E001C + ((*p & 0x7FFF) << 8));
        if (m == 0) {
            return;
        }
        v = m->vars;
        if (m->b31 == 0) {
            continue;
        }
        ((void (*)(f32 *, M_3B9D08 *, f32))func_0038CE50)(buf, m, 0.0009765625f);
        buf[3] *= 1.1f;
        if (func_0038DC20(buf, (f32)v->iA8) == -1) {
            continue;
        }
        if (m->h34 & 1) {
            continue;
        }
        if (m->hAA != 7572) {
            continue;
        }
        if (m->b20 != 1) {
            continue;
        }
        if (flag) {
            v->f1C -= 0.1f;
            if (v->f1C <= -8.0f) {
                v->f1C += 8.0f;
            }
        }
        ((void (*)(M_3B9D08 *, void *, int, int, int, int, f32, f32, f32))func_L01_0040A4A0)(m, v->bB0, 4, 0x605696FF, 192, 23, v->f88 * 2.4f, v->f88 * 10.0f, v->f1C);
    }
}
/* localdecomp:end func_L01_003BB550 */

/* localdecomp:start func_L01_003BB750 */
extern void func_L01_0040A4A0(M_3B9B00 *, void *, int, int, int, int, f32, f32, f32);
extern void func_0038CE50(f32 *, M_3B9B00 *, f32);
extern int D_L01_001E001C;


extern s16 *D_L01_0021DE20[];
extern s32 D_L01_001E0058;
extern s32 func_L01_0040AF60(void);
extern s32 func_0038DC20(f32 *, f32);

void func_L01_003BB750(M_003B9F08 *o) {
    f32 vec[4];
    s32 flag;
    s16 *list;
    M_003B9F08 *m;
    V_003B9F08 *v;

    if (o->b33 == 255) {
        return;
    }
    flag = func_L01_0040AF60();
    list = D_L01_0021DE20[o->b33];
    while (o->b33 != 255 && o->b33 <= D_L01_001E0058 && list != 0 && (list[-1] >= 0 || list == D_L01_0021DE20[o->b33])) {
        m = &(*(M_003B9F08 * *)&D_L01_001E001C)[*list & 0x7FFF];
        if (m == 0) {
            return;
        }
        v = m->vars;
        if (m->b49 != 0) {
            ((void (*)(f32 *, M_003B9F08 *, f32))((void (*)(f32 *, M_3B9D08 *, f32))func_0038CE50))(vec, m, 0.0009765625f);
            vec[3] *= 1.1f;
            if (func_0038DC20(vec, (f32)v->i168) != -1 && !(m->h52 & 1) && m->oclass == 7303 && m->state == 1) {
                if (flag != 0) {
                    v->f28 -= 0.1f;
                    if (v->f28 <= -8.0f) {
                        v->f28 += 8.0f;
                    }
                }
                ((void (*)(M_003B9F08 *, void *, s32, s32, s32, s32, f32, f32, f32))((void (*)(M_3B9D08 *, void *, int, int, int, int, f32, f32, f32))func_L01_0040A4A0))(m, v->v176, 2, 0x605696FF, 192, 23, v->f136, v->f136 * 7.0f, v->f28);
            }
        }
        list++;
    }
}
/* localdecomp:end func_L01_003BB750 */

/* localdecomp:start func_L01_003BB940 */
extern void func_L01_0040A4A0(M_3B9B00 *, void *, int, int, int, int, f32, f32, f32);
extern void func_0038CE50(f32 *, M_3B9B00 *, f32);
extern int D_L01_001E001C;


extern s16 *D_L01_0021DE20[];
extern s32 D_L01_001E0058;
extern s32 func_L01_0040AF60(void);
extern s32 func_0038DC20(f32 *, f32);

void func_L01_003BB940(M_003BA0F8 *o) {
    f32 vec[4];
    s32 flag;
    s16 *list;
    M_003BA0F8 *m;
    V_003BA0F8 *v;

    if (o->b33 == 255) {
        return;
    }
    flag = func_L01_0040AF60();
    list = D_L01_0021DE20[o->b33];
    while (o->b33 != 255 && o->b33 <= D_L01_001E0058 && list != 0 && (list[-1] >= 0 || list == D_L01_0021DE20[o->b33])) {
        m = &(*(M_003BA0F8 * *)&(*(M_003B9F08 * *)&D_L01_001E001C))[*list & 0x7FFF];
        if (m == 0) {
            return;
        }
        v = m->vars;
        if (m->b49 != 0) {
            ((void (*)(f32 *, M_003BA0F8 *, f32))((void (*)(f32 *, M_003B9F08 *, f32))((void (*)(f32 *, M_3B9D08 *, f32))func_0038CE50)))(vec, m, 0.0009765625f);
            vec[3] *= 1.1f;
            if (func_0038DC20(vec, (f32)v->i168) != -1 && !(m->h52 & 1) && m->oclass == 6776 && m->state == 1) {
                if (flag != 0) {
                    v->f28 -= 0.1f;
                    if (v->f28 <= -8.0f) {
                        v->f28 += 8.0f;
                    }
                }
                ((void (*)(M_003BA0F8 *, void *, s32, s32, s32, s32, f32, f32, f32))((void (*)(M_003B9F08 *, void *, s32, s32, s32, s32, f32, f32, f32))((void (*)(M_3B9D08 *, void *, int, int, int, int, f32, f32, f32))func_L01_0040A4A0)))(m, v->v176, 2, 0x6096FF56, 0xC000, 23, v->f136, v->f136 * 7.0f, v->f28);
            }
        }
        list++;
    }
}
/* localdecomp:end func_L01_003BB940 */

/* localdecomp:start func_L01_003BBB30 */
extern void func_L01_0040A4A0(M_3B9B00 *, void *, int, int, int, int, f32, f32, f32);
extern void func_0038CE50(f32 *, M_3B9B00 *, f32);
extern int D_L01_001E001C;



extern s16 *D_L01_0021DE20[];
extern int D_L01_001E0058;
extern int func_L01_0040AF60(void);
extern int func_0038DC20(f32 *, f32);

void func_L01_003BBB30(M_3BA2E8 *a0) {
    s16 *p;
    M_3BA2E8 *m;
    V_3BA2E8 *v;
    f32 buf[4];
    int flag;

    if (a0->b21 == 255) {
        return;
    }
    flag = func_L01_0040AF60();
    for (p = D_L01_0021DE20[a0->b21];
         a0->b21 != 255 && a0->b21 <= D_L01_001E0058 && p != 0 &&
         (p[-1] >= 0 || p == D_L01_0021DE20[a0->b21]); p++) {
        m = (M_3BA2E8 *)((*(int *)&(*(M_003BA0F8 * *)&(*(M_003B9F08 * *)&D_L01_001E001C))) + ((*p & 0x7FFF) << 8));
        if (m == 0) {
            return;
        }
        v = m->vars;
        if (m->b31 == 0) {
            continue;
        }
        ((void (*)(f32 *, M_3BA2E8 *, f32))((void (*)(f32 *, M_003BA0F8 *, f32))((void (*)(f32 *, M_003B9F08 *, f32))((void (*)(f32 *, M_3B9D08 *, f32))func_0038CE50))))(buf, m, 0.0009765625f);
        buf[3] *= 1.1f;
        if (func_0038DC20(buf, (f32)v->iA8) == -1) {
            continue;
        }
        if (m->h34 & 1) {
            continue;
        }
        if (m->hAA != 7238) {
            continue;
        }
        if (m->b20 != 1) {
            continue;
        }
        if (flag) {
            v->f1C -= 0.1f;
            if (v->f1C <= -8.0f) {
                v->f1C += 8.0f;
            }
        }
        ((void (*)(M_3BA2E8 *, void *, int, int, int, int, f32, f32, f32))func_L01_0040A4A0)(m, v->bB0, 2, 0x60804040, 0x204090, 23, v->f88 * 0.3f, v->f88 * 7.0f * 0.3f, v->f1C);
    }
}
/* localdecomp:end func_L01_003BBB30 */

/* localdecomp:start func_L01_003BBD38 */
extern void func_L01_0040A4A0(M_3B9B00 *, void *, int, int, int, int, f32, f32, f32);
extern void func_0038CE50(f32 *, M_3B9B00 *, f32);



extern s16 *D_L01_0021DE20[];
extern int D_L01_001E0058;
extern int D_L01_001E001C;
extern int func_0038DC20(f32 *, f32);

void func_L01_003BBD38(M_3BA4F0 *a0) {
    s16 *p;
    M_3BA4F0 *m;
    V_3BA4F0 *v;
    f32 buf[4];

    if (a0->b21 == 255) {
        return;
    }
    for (p = D_L01_0021DE20[a0->b21];
         a0->b21 != 255 && a0->b21 <= D_L01_001E0058 && p != 0 &&
         (p[-1] >= 0 || p == D_L01_0021DE20[a0->b21]); p++) {
        m = (M_3BA4F0 *)(D_L01_001E001C + ((*p & 0x7FFF) << 8));
        if (m == 0) {
            return;
        }
        v = m->vars;
        if (m->b31 == 0) {
            continue;
        }
        ((void (*)(f32 *, M_3BA4F0 *, f32))func_0038CE50)(buf, m, 0.0009765625f);
        buf[3] *= 1.1f;
        if (func_0038DC20(buf, (f32)v->iA8) == -1) {
            continue;
        }
        if (m->h34 & 1) {
            continue;
        }
        if (m->hAA != 4733) {
            continue;
        }
        if (m->b20 != 1) {
            continue;
        }
        v->f1C -= 0.1f;
        if (v->f1C <= -8.0f) {
            v->f1C += 8.0f;
        }
        ((void (*)(M_3BA4F0 *, void *, int, int, int, int, f32, f32, f32))func_L01_0040A4A0)(m, v->bB0, 2, 0x605696FF, 192, 23, v->f88 * 0.4f, v->f88 * 4.0f, v->f1C);
    }
}
/* localdecomp:end func_L01_003BBD38 */

/* localdecomp:start func_L01_003BBF18 */
extern void func_L01_0040A4A0(M_3B9B00 *, void *, int, int, int, int, f32, f32, f32);
extern void func_0038CE50(f32 *, M_3B9B00 *, f32);



extern s16 *D_L01_0021DE20[];
extern int D_L01_001E0058;
extern int D_L01_001E001C;
extern int func_0038DC20(f32 *, f32);

void func_L01_003BBF18(M_3BA6D0 *a0) {
    s16 *p;
    M_3BA6D0 *m;
    V_3BA6D0 *v;
    f32 buf[4];

    if (a0->b21 == 255) {
        return;
    }
    for (p = D_L01_0021DE20[a0->b21];
         a0->b21 != 255 && a0->b21 <= D_L01_001E0058 && p != 0 &&
         (p[-1] >= 0 || p == D_L01_0021DE20[a0->b21]); p++) {
        m = (M_3BA6D0 *)(D_L01_001E001C + ((*p & 0x7FFF) << 8));
        if (m == 0) {
            return;
        }
        v = m->vars;
        if (m->b31 == 0) {
            continue;
        }
        ((void (*)(f32 *, M_3BA6D0 *, f32))func_0038CE50)(buf, m, 0.0009765625f);
        buf[3] *= 1.1f;
        if (func_0038DC20(buf, (f32)v->iA8) == -1) {
            continue;
        }
        if (m->h34 & 1) {
            continue;
        }
        if (m->hAA != 7245) {
            continue;
        }
        if (m->b20 != 1) {
            continue;
        }
        v->f1C -= 0.1f;
        if (v->f1C <= -8.0f) {
            v->f1C += 8.0f;
        }
        ((void (*)(M_3BA6D0 *, void *, int, int, int, int, f32, f32, f32))func_L01_0040A4A0)(m, v->bB0, 2, 0x605696FF, 192, 23, v->f88 * 0.4f, v->f88 * 3.0f, v->f1C);
    }
}
/* localdecomp:end func_L01_003BBF18 */

/* localdecomp:start func_L01_003BC0F8 */
extern void func_L01_0040A4A0(M_3B9B00 *, void *, int, int, int, int, f32, f32, f32);
extern void func_0038CE50(f32 *, M_3B9B00 *, f32);
extern int D_L01_001E001C;
extern s16 *D_L01_0021DE20[];


extern s32 D_L01_001E0058 __attribute__((section(".sdata")));

extern s32 func_0038DC20(f32 *, f32);

void func_L01_003BC0F8(Moby_003BA8B0 *self) {
    f32 sphere[4];
    u16 *p;
    Moby_003BA8B0 *m;
    Vars_003BA8B0 *v;
    f32 a;
    f32 b;

    if (self->group != 255) {
        p = ((u16 * *)&D_L01_0021DE20)[self->group];
        while (self->group != 255 && self->group <= D_L01_001E0058 && p != 0 &&
               (((s16 *)p)[-1] >= 0 || p == ((u16 * *)&D_L01_0021DE20)[self->group])) {
            m = &(*(Moby_003BA8B0 * *)&D_L01_001E001C)[*p & 0x7FFF];
            if (m == 0) break;
            v = m->vars;
            if (m->visible != 0) {
                ((void (*)(f32 *, Moby_003BA8B0 *, f32))func_0038CE50)(sphere, m, 0.0009765625f);
                sphere[3] *= 1.1f;
                if (func_0038DC20(sphere, (f32)v->range) != -1 && !(m->flags & 1) &&
                    m->oclass == 4752 && m->state == 1) {
                    v->phase -= 0.1f;
                    if (v->phase <= -8.0f) {
                        v->phase += 8.0f;
                    }
                    a = v->size * 0.4f;
                    b = v->size * 3.0f;
                    ((void (*)(Moby_003BA8B0 *, void *, s32, u32, u32, s32, f32, f32, f32))func_L01_0040A4A0)(m, v->trail0, 2, 0x60804020, 0xC00000, 23, a, b, v->phase);
                    ((void (*)(Moby_003BA8B0 *, void *, s32, u32, u32, s32, f32, f32, f32))func_L01_0040A4A0)(m, v->trail1, 1, 0x60804020, 0xC00000, 23, a * 1.5f, b * 1.5f, v->phase);
                }
            }
            p++;
        }
    }
}
/* localdecomp:end func_L01_003BC0F8 */

/* localdecomp:start func_L01_003BC320 */
extern int D_L01_001E001C;
extern s16 *D_L01_0021DE20[];
extern void func_L01_0040A4A0(M_3B9B00 *, void *, int, int, int, int, f32, f32, f32);
extern void func_0038CE50(f32 *, M_3B9B00 *, f32);

extern int func_L01_0040AF60(void);
extern int func_0038DC20(f32 *, f32);
extern int D_L01_001E0058;

void func_L01_003BC320(S_3BAAD8m *o) {
    u16 *p;
    int k;
    S_3BAAD8m *m;
    S_3BAAD8v *v;
    f32 buf[4];

    if (o->b21 == 255) {
        return;
    }
    k = func_L01_0040AF60();
    p = ((u16 * *)&D_L01_0021DE20)[o->b21];
    while (o->b21 != 255 && o->b21 <= D_L01_001E0058 && p != 0
           && (((s16 *)p)[-1] >= 0 || p == ((u16 * *)&D_L01_0021DE20)[o->b21])) {
        m = (S_3BAAD8m *)((*(u8 * *)&D_L01_001E001C) + (*p & 0x7FFF) * 256);
        if (m == 0) {
            return;
        }
        v = m->v;
        if (m->b31 != 0) {
            ((void (*)(f32 *, S_3BAAD8m *, f32))func_0038CE50)(buf, m, 0.0009765625f);
            buf[3] *= 1.1f;
            if (func_0038DC20(buf, v->xA8) != -1 && !(m->h34 & 1) && m->hAA == 4928 && m->b20 == 1) {
                if (k != 0) {
                    v->f1C -= 0.1f;
                    if (v->f1C <= -8.0f) {
                        v->f1C += 8.0f;
                    }
                }
                ((void (*)(S_3BAAD8m *, void *, int, int, int, int, f32, f32, f32))func_L01_0040A4A0)(m, v->xB0, 2, 0x605696FF, 192, 23, v->f88, v->f88 * 7.0f, v->f1C);
            }
        }
        p++;
    }
}
/* localdecomp:end func_L01_003BC320 */
