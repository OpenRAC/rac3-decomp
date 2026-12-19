#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_0028DCD0(void *a0, long a1);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0028DCD0 */
typedef struct Rec_0028DCD0 {
    void *f0;
    u8 pad4[0xA - 4];
    s16 h0A;
} Rec_0028DCD0;
typedef struct Glob_0028DCD0 {
    u8 pad0[0x48];
    s16 h48;
    s16 h4A;
    s16 h4C;
} Glob_0028DCD0;
extern s32 D_002424D0;
extern u8 D_00225660[];
extern void func_0028CA80(s32 a0, s32 a1, s32 a2);

void func_0028DCD0(void *a0, long a1)
{
    Rec_0028DCD0 *n = (Rec_0028DCD0 *)(u32)a1;
    Glob_0028DCD0 *g;

    if (n == 0)
        return;
    n->f0 = a0;
    if (a0 != 0) {
        if (n->h0A == 1)
            n->h0A = 2;
    } else {
        if (D_002424D0 == 0) {
            g = (Glob_0028DCD0 *)D_00225660;
            func_0028CA80(g->h48, g->h4C, g->h4A);
        } else {
            n->h0A = 0;
        }
    }
}
/* localdecomp:end func_0028DCD0 */
