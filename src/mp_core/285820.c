#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00285820 */
extern s16 D_002449E8;
extern s32 D_002412DC;
__asm__(".extern D_002412DC, 16");
extern s32 func_0029A6A0(s32 a0);

s32 func_00285820(void) {
    if (D_002449E8 == 0) {
        s32 v = D_002412DC;
        D_002449E8 = (v != 0x1A0A && v != -1 && v != 0x27 && !func_0029A6A0(0x106A)) ? -1 : 1;
    }
    return D_002449E8 == 1;
}
/* localdecomp:end func_00285820 */
