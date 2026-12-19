#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00287D50 */
extern u8 D_002403FC_00287D50;
extern s32 D_002403F8_00287D50;
void func_00287D50(void) {
    if ((D_002403FC_00287D50 ^ 1) & 1) {
        D_002403F8_00287D50 = 4;
    }
}
/* localdecomp:end func_00287D50 */
