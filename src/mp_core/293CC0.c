#include "common.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_00293DB0(void);
extern void func_00293F40(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00293CC0 */
typedef struct { u8 p[0xC]; s32 fC; s32 f10; } T_3A42A0;
extern T_3A42A0 D_001A5810_00293CC0;
extern s32 D_001FE040[];
extern void func_00280220(void *, void *, s32);
void func_00293CC0(void) {
    s32 *s = D_001FE040;
    s32 *d = s - 8;
    s32 *a, *b, *q;
    s32 i, x, y, t;
    func_00280220(s, d, 0x20);
    x = D_001A5810_00293CC0.f10;
    d[1] = D_001A5810_00293CC0.fC;
    d[2] = x;
    d[5] = x * 25 / 32;
    s[-8] = x * 7 / 10;
    y = x * 6 / 10;
    d[3] = y;
    d[4] = y;
    a = s;
    b = d;
    q = b;
    for (i = 0; i < 6; i++) {
        t = (*a != *b);
        q[0x6C8] |= t << i;
        a++;
        b++;
    }
}
/* localdecomp:end func_00293CC0 */

/* localdecomp:start func_00293DB0 */
typedef struct { s32 a, b, c, d, e; } V_3A4390;
typedef struct { u8 p0[8]; s32 f8; } S_143950_3A4390;
extern S_143950_3A4390 D_001A5810_00293DB0;
extern u8 D_001FE070[];
extern u8 D_001FE020[];
extern void func_00193368(s32);
extern void func_00193C60(s32);
extern s32 func_00193CE8(s32);
extern s32 func_00193CA8(s32, s32, s32);
extern void func_00193BB0(s32, s32); /* returns s32; retail calls it as void (func_003A4688) */
extern void func_00193BE8(s32, V_3A4390 *);
extern void func_00293CC0(void);
extern void func_002944D8(void);
typedef int Q_3A4390 __attribute__((mode(TI)));
void func_00293DB0(void) {
    s32 i;
    u8 *p, *e;
    s32 *q;
    V_3A4390 v;
    for (i = 0; i < 4; i++) {
        qzero(D_001FE070 + i * 0x10);
    }
    p = D_001FE020;
    *(s32 *)(p + 0x48) = 0;
    *(s32 *)(p + 0x4C) = 0;
    e = p;
    for (i = 0x33; i >= 0; i--) {
        *(s32 *)(e + 0xC0) = 0;
        *(u8 *)(e + 0xD0) = 0;
        e += 0x80;
    }
    func_00193368(2);
    func_00193C60(D_001A5810_00293DB0.f8 == 0);
    func_00193CE8(1);
    func_00193CA8(1, 0x18, 0x2F);
    func_00193CA8(2, 0x18, 0x2F);
    func_00193CA8(4, 0x18, 0x2F);
    func_00193CA8(5, 0x18, 0x2F);
    func_00193CA8(6, 0x18, 0x2F);
    func_00293CC0();
    q = (s32 *)D_001FE020;
    func_00193BB0(0, q[0]);
    func_00193BB0(1, q[1]);
    func_00193BB0(2, q[2]);
    func_00193BB0(3, q[3]);
    func_00193BB0(4, q[4]);
    func_00193BB0(5, q[5]);
    func_00193BB0(6, q[2]);
    v.a = 6;
    v.b = 0x3B;
    v.c = 0x6666;
    v.d = 0x8000;
    v.e = 0x8000;
    func_00193BE8(0, &v);
    func_002944D8();
}
/* localdecomp:end func_00293DB0 */

/* localdecomp:start func_00293F40 */
extern s32 D_001F83AC[];
extern void func_00194C08(s32, s32);
void func_00293F40(void) {
    func_00194C08(2, D_001F83AC[0]);
}
/* localdecomp:end func_00293F40 */
