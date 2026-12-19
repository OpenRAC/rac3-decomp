#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern s32 func_0029C560();
/* --- end of declarations from other files --- */

/* localdecomp:start func_0029C560 */
#include "vu0.h"
extern s32 D_002447C0[];
extern s32 D_00244800[];
s32 func_0029C560(s32 x) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (D_002447C0[i] == 0 || D_002447C0[i] == x) {
            D_002447C0[i] = x;
            D_00244800[i] = 0;
            return i;
        }
    }
    return -1;
}
/* localdecomp:end func_0029C560 */
