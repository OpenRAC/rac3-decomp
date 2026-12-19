#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_002842E8(void);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_002842E8 */
extern u32 *D_002446A8;
extern s32 D_00240408_002842E8;
extern s32 func_00139D20(s32);

void func_002842E8(void) {
    if (D_002446A8 != 0) {
        D_002446A8[0] = 0x30000009;
        D_002446A8[1] = (D_00240408_002842E8 + 0x30) & 0xFFFFFFF;
        D_002446A8[2] = 0;
        D_002446A8[3] = 0x50000009;
        D_002446A8 += 4;
    } else {
        func_00139D20(D_00240408_002842E8 + 0x30);
    }
}
/* localdecomp:end func_002842E8 */
