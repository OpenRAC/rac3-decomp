#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001298A0 */
typedef struct { u8 pad[0x14]; s32 x14; s32 x18; u8 pad2[8]; s32 x24; } S_122278;
typedef struct { u8 pad[0x1C]; u8 *x1C; s32 x20; } S_1222A8;
typedef struct {
    u8 pad0[0x10];
    u32 f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
} Req_1223F8;
typedef struct {
    u8 pad0[0x14];
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
} Pkt_1223F8;
s32 func_00129720(S_122278 *p);
s32 func_00129750(S_1222A8 *p, s32 i);
s32 func_00129258(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void func_0012E3E8_001298A0();
extern int func_00129860();

void func_001298A0(Req_1223F8 *s, void *q)
{
    Pkt_1223F8 *p;
    int t;

    if (s->f10 & 4) {
        p = (Pkt_1223F8 *)func_00129750(q, s->f10 >> 16);
    } else {
        p = (Pkt_1223F8 *)func_00129720(q);
    }
    t = s->f14;
    p->f1C = s->f1C;
    p->f14 = t;
    p->f20 = 0x8000000C;
    p->f24 = s->f20;
    p->f28 = s->f24;
    p->f2C = s->f28;
    if (func_00129258(0x80000008, (s32)p, 0x40, s->f20, s->f24, s->f28) == 0) {
        func_0012E3E8_001298A0(0x800, func_00129860, p);
    }
}
/* localdecomp:end func_001298A0 */
