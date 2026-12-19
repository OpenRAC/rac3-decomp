#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00299688 */
__asm__(".extern D_00243BDC, 4");
extern s32 D_00243BDC;
extern void (*D_002446C8)();
extern s32 func_0028C3D0(s32, s32);
extern void func_00299C80(void);
void func_00299688(void) {
    s32 t = D_00243BDC;
    switch (t) {
    case 0:
        if (D_002446C8 != 0) {
            D_002446C8();
            D_002446C8 = 0;
        }
        func_0028C3D0(0, 0);
        t = D_00243BDC;
        t += 1;
        D_00243BDC = t;
        break;
    case 1:
        D_00243BDC = 2;
        break;
    case 2:
        func_00299C80();
        break;
    }
}
/* localdecomp:end func_00299688 */
