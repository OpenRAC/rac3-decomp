#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_00280D80(void);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00280D80 */
extern s32 D_00244188[];
extern s32 D_00241CE4;
void func_00280D80(void) { D_00241CE4 = D_00244188[0] - 1; }
/* localdecomp:end func_00280D80 */
