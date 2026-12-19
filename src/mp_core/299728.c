#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00299728 */
extern s32 func_0028C328(s32, s32, s32, s32, u8 *);
extern void func_00299C80(void);
extern s8 D_002444F0_00299728;
__asm__(".extern D_002444F0_00299728, 16");
extern s32 D_00243BDC;
void func_00299728(void) {
    s32 temp_3;

    temp_3 = D_00243BDC;
    switch (temp_3) {                               /* irregular */
    case 0:
        func_00288A88();
        D_002444F0_00299728 = 1;
        /* fallthrough */
    case 1:
        func_0028C328(4, 1, 1, 0, 0);
        D_00243BDC = (s32) (D_00243BDC + 1);
        return;
    case 2:
        func_00299C80();
        break;
    }
}
/* localdecomp:end func_00299728 */
