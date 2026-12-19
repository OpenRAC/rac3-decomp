#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00129658 */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 func_0012CD60();
extern s32 func_0012CDB0();
typedef struct {
    u8 pad0[0x10];
    u32 x10;
    void *x14;
    s32 x18;
    u8 pad1C[0x40 - 0x1C];
} E_001221B0;
typedef struct {
    s32 x0;
    E_001221B0 *x4;
    s32 x8;
} P_001221B0;
E_001221B0 *func_00129658(P_001221B0 *p) {
    E_001221B0 *e;
    s32 i;
    s32 n;
    s32 id;
    s32 t;
    func_0012CD60();
    n = p->x8;
    e = p->x4;
    for (i = 0; i < n; i++, e++) {
        if (e->x10 & 1) {
            continue;
        }
        e->x10 = (i << 16) | 5;
        if (++p->x0 == 1) {
            p->x0++;
            id = 1;
        } else {
            id = p->x0;
        }
        e->x14 = e;
        e->x18 = id;
        func_0012CDB0();
        return e;
    }
    func_0012CDB0();
    return 0;
}
/* localdecomp:end func_00129658 */

/* localdecomp:start func_00129700 */
typedef struct { u8 pad[0x10]; u32 x10; s32 x14; s32 x18; } S_00129658;
void func_00129700(S_00129658 *p) {
    p->x18 = 0;
    p->x10 &= ~1;
}
/* localdecomp:end func_00129700 */

/* localdecomp:start func_00129720 */
typedef struct { u8 pad[0x14]; s32 x14; s32 x18; u8 pad2[8]; s32 x24; } S_122278;
/* Ported from rac4-decomp/src/core/0012A020.c. */
s32 func_00129720(S_122278 *arg0) {
    s32 v = arg0->x24 % arg0->x18;
    s32 next = arg0->x14 + (v << 6);
    arg0->x24 = v + 1;
    return next;
}
/* localdecomp:end func_00129720 */

/* localdecomp:start func_00129750 */
typedef struct { u8 pad[0x1C]; u8 *x1C; s32 x20; } S_1222A8;
s32 func_00129750(S_1222A8 *p, s32 i) {
    if (i < 0 || i >= p->x20) {
        return func_00129720((S_122278 *)p);
    }
    return (s32)(p->x1C + (i << 6));
}
/* localdecomp:end func_00129750 */

/* localdecomp:start func_00129790 */

#include "cpu.h"
typedef struct {
    S_00129658 *x0;
    s32 x4;
    s32 x8;
    u8 padC[8];
    s32 x14;
    s32 x18;
    s32 (*x1C)(s32);
    s32 x20;
    s32 x24;
} Q_1222E8;
typedef struct {
    u8 pad[0x1C];
    Q_1222E8 *x1C;
    u32 x20;
    s32 x24;
    s32 x28;
} P_1222E8;
extern void func_00126290(s32);
void func_00129790(P_1222E8 *p) {
    Q_1222E8 *q;
    switch (p->x20) {
    case 0x8000000B:
    case 0x8000000C:
        break;
    case 0x8000000A:
        q = p->x1C;
        if (q->x1C != 0) {
            void *old = CpuSwapGp((void *)q->x18);
            q->x1C(q->x20);
            CpuSwapGp(old);
        }
        break;
    case 0x80000009:
        p->x1C->x24 = p->x24;
        p->x1C->x14 = p->x28;
        break;
    }
    q = p->x1C;
    if (q->x8 >= 0) {
        func_00126290(q->x8);
    }
    func_00129700(q->x0);
    q->x0 = 0;
}
/* localdecomp:end func_00129790 */

/* localdecomp:start func_00129860 */
#include "cpu.h"
typedef struct { u8 pad[0x24]; s32 x24; s32 x28; s32 x2C; } S_1223B8;
extern s32 func_00129258(s32, s32, s32, s32, s32, s32);
s32 func_00129860(s32 a, s32 b, s32 c, S_1223B8 *d) {
    s32 r;
    if (func_00129258(0x80000008, (s32)d, 0x40, d->x24, d->x28, d->x2C) != 0) {
        r = 0;
    } else {
        r = 0x800;
    }
    return r;
}
/* localdecomp:end func_00129860 */
