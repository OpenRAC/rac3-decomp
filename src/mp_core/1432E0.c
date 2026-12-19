#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001432E0();
/* --- end of declarations from other files --- */

/* localdecomp:start func_001432E0 */
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 pC[0x98 - 0xC];
    s32 x98;
    u8 p9C[0xC0 - 0x9C];
    s32 xC0;
    u8 pC4[0x128 - 0xC4];
    s32 x128;
    u8 p12C[0x858 - 0x12C];
    s32 x858;
    u8 p85C[0x878 - 0x85C];
    s32 x878;
} S_135C60;

typedef struct {
    u8 p0[8];
    s32 x8;
    u8 pC[0x40 - 0xC];
    S_135C60 *x40;
} A_135C60;

extern void func_00142960(S_135C60 *);

s32 func_001432E0(A_135C60 *a) {
    S_135C60 *p = a->x40;
    u32 v;

    p->x878 = 0;
    p->x0 = 0;
    p->x4 = 0;
    p->x8 = 0;
    a->x8 = 0;
    p->xC0 = 0;
    p->x98 = -1;
    func_00142960(p);
    p->x128 = 0;
    p->x858 = 0;
    v = *(u32 *)0x10002010;
    *(u32 *)0x10002010 = (v & 0xFF7FFFFF) | 0x800000;
    return 1;
}
/* localdecomp:end func_001432E0 */
