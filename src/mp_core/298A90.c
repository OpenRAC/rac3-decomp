#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern s32 func_00298A90();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00298A90 */
extern u8 *D_00241640[];
extern s32 func_00298A18(void);

s32 func_00298A90(void) {
    u8 *p = D_00241640[0];
    s32 r = 1;
    if (p != 0) {
        s32 b = p[409];
        r = (b >> func_00298A18()) & 1;
    }
    return r;
}
/* localdecomp:end func_00298A90 */
