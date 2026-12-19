#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00295BD8 */
extern s32 D_0024028C[];
extern s32 D_00240288;
s32 func_00295BD8(void) {
    if (D_0024028C[0] != 0 && D_00240288 >= 2) return 1;
    return 0;
}
/* localdecomp:end func_00295BD8 */
