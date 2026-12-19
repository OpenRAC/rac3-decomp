#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00284B00 */
extern s32 D_00247500[];
extern s32 D_00244418_00284B00[2];
__asm__(".extern D_00244418_00284B00, 16");
void func_00284B00(void) {
    s32 a = D_00247500[0];
    D_00244418_00284B00[0] = a;
    D_00244418_00284B00[1] = a + 0x64000;
}
/* localdecomp:end func_00284B00 */
