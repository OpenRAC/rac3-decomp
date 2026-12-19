#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0029ADA0 */
extern u8 *D_0024485C;
extern u8 *D_00244864;

s32 func_0029ADA0(u8 *obj)
{
    u8 *p;
    u8 c;

    if (obj != 0) {
        goto check;
    }
fail:
    return 0;
check:
    if (obj < D_0024485C) {
        goto fail;
    }
    if (obj > D_00244864) {
        goto fail;
    }
    p = *(u8 **)(obj + 0x24);
    if (p != 0) {
        c = p[0x46];
        if (c == 9) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_0029ADA0 */
