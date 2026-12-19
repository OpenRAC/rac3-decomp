#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0019B5C8(void);
extern void func_0019B5B8(s32);
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0019B5B8 */
extern s32 D_001A7034[];

void func_0019B5B8(s32 value) {
    D_001A7034[0] = value;
}
/* localdecomp:end func_0019B5B8 */

/* localdecomp:start func_0019B5C8 */

s32 func_0019B5C8(void) {
    return D_001A7034[0];
}
/* localdecomp:end func_0019B5C8 */
