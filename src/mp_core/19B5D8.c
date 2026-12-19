#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0019B5F8(void);
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

extern s32 D_001A703C;

LINKER_REMNANT("asm/mp_core/remnants", func_0019B5D8);

/* localdecomp:start func_0019B5E8 */
void func_0019B5E8(s32 status) {
    D_001A703C = status;
}
/* localdecomp:end func_0019B5E8 */

/* localdecomp:start func_0019B5F8 */
s32 func_0019B5F8(void) {
    return D_001A703C;
}
/* localdecomp:end func_0019B5F8 */
