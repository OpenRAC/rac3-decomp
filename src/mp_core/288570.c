#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00288570 */
extern s32 D_002403FC[];
extern s32 D_002403F8[];

void func_00288570(void) {
    if (!(D_002403FC[0] & 0x40)) D_002403F8[0] = 4;
}
/* localdecomp:end func_00288570 */

/* localdecomp:start func_00288598 */
extern void (*D_00242374)(void);
extern s32 D_002403FC[];
extern s32 D_002403F8[];
void func_00288598(void) {
    if (D_00242374 != 0) {
        D_00242374();
        D_00242374 = 0;
    }
    if (!(D_002403FC[0] & 0x40)) D_002403F8[0] = 4;
}
/* localdecomp:end func_00288598 */
