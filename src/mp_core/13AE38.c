#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013AE38 */
typedef struct { s32 x0; u8 pad4[0x1C]; s32 x20; u8 pad24[0xC]; u32 x30; } S_12D938;
extern void func_0013AA78(S_12D938 *);
void func_0013AE38(S_12D938 *p, s32 a) {
    s32 v = func_0013AAF0(a);
    func_0013AA78(p);
    if (p->x30 != 0xFFFFFFFF) {
        p->x30 = v;
    }
    p->x20 = 0;
    p->x0 = (p->x0 & ~0xC) | 0x105;
}
/* localdecomp:end func_0013AE38 */
