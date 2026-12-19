#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_00299C80(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00299C80 */
__asm__(".extern D_00243BD8, 4");
extern s32 D_00243BD8;
void func_00299C80(void) {
    D_00243BD8 = 0;
}
/* localdecomp:end func_00299C80 */
