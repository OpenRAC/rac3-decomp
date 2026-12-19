#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_002997C0 */
extern s32 D_00243BDC;
extern void func_00288920();
extern void func_00299668();
extern s32 func_0028C328(s32, s32, s32, s32, u8 *);
extern void func_00299C80(void);
void func_002997C0(void) {
    switch (D_00243BDC) {
    case 0:
        func_00288920(func_00299668, 0, 0);
    case 1:
        func_0028C328(4, 1, 1, 0, 0);
        D_00243BDC++;
        break;
    case 2:
        func_00299C80();
        break;
    }
}
/* localdecomp:end func_002997C0 */
