#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_002885E0 */
extern s32 D_002403F8_002885E0;
__asm__(".extern D_002403F8_002885E0, 16");
extern s32 D_001A43E8[];
void func_002885E0(void) {
    if (D_001A43E8[0] != 2) {
        D_002403F8_002885E0 = 4;
    }
}
/* localdecomp:end func_002885E0 */
