#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00298D30 */
extern s32 D_001A455C[];
extern s16 D_001FC368[];
extern s32 D_00240468;
extern void func_002846D8(s32, s32);
void func_00298D30(void) {
    D_00240468 = 1;
    D_001FC368[0] = 1;
    D_001A455C[0] = 1;
    func_002846D8(1, 1);
}
/* localdecomp:end func_00298D30 */
TEXT_PADDING(2);
