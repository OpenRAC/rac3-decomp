#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00298A18 */
s32 func_00298A18(s32 a)
{
    s32 r = -1;

    switch (a) {
    case 3:
        r = 0;
        break;
    case 1:
        r = 1;
        break;
    case 2:
        r = 2;
        break;
    case 4:
        r = 3;
        break;
    case 5:
        r = 4;
        break;
    case 6:
        r = 5;
        break;
    case 9:
        r = 6;
        break;
    case 7:
        r = 7;
        break;
    case 10:
        r = 8;
        break;
    }
    return r;
}
/* localdecomp:end func_00298A18 */
