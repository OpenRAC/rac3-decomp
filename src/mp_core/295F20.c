#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00295F20 */
extern void func_00294A58(s32, s32);
extern void func_0027EC18(s32);
extern s32 D_00244610;
s32 func_00295F20(void) {
    func_00294A58(0, 0);
    func_0027EC18(5);
    D_00244610 = 250;
    return 1;
}
/* localdecomp:end func_00295F20 */
