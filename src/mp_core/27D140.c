#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0027D140 */
__asm__(".extern D_00244314, 16");
extern s32 D_00244314;
extern s32 D_00247380[];

extern void func_00280130(void *, s32, s32);
extern s32 func_0027C658(void);

void func_0027D140(void)
{
    if (D_00244314 == 0) {
        func_00280130(D_00247380, -1, 0x80);
    } else if (D_00244314 == 2) {
        func_0027C658();
    }
}
/* localdecomp:end func_0027D140 */
