#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012DD30 */
typedef struct {
    u8 p0[0xC];
    s32 xC;
    s32 x10;
    s32 x14;
} G_125878;
typedef struct {
    s32 next;
    u8 p4[0x4];
    s32 x8;
    s32 xC;
    u8 p10[0x8];
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    s32 x28;
} N_125878;
extern G_125878 D_0019F398_0012DD30;

s32 func_0012DD30(void) {
    N_125878 *n;
    s32 i; s32 v; s32 c; s32 u; s32 t;
    n = (N_125878 *)D_0019F398_0012DD30.x14;
    if (n == 0) {
        return 0x80008005;
    }
    i = *(volatile s32 *)&D_0019F398_0012DD30.x10;
    u = (s32)n << 4;
    v = *(volatile s32 *)&n->next;
    t = i + 1;
    do {
        *(volatile s32 *)&n->x28 = 0;
        D_0019F398_0012DD30.x10 = t;
        n->xC = 0;
        D_0019F398_0012DD30.x14 = v;
        c = D_0019F398_0012DD30.xC;
        *(unsigned long *)&n->x18 = 0;
        D_0019F398_0012DD30.xC = c + 1;
        n->x8 = (((*(volatile s32 *)&D_0019F398_0012DD30.xC) << 1) & 0x3FE) | 1;
        return u | *(volatile s32 *)&n->x8;
    } while (0);
}
/* localdecomp:end func_0012DD30 */
