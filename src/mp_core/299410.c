#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_00299410(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00299410 */
extern s32 D_002446C0;
extern s32 D_002446C4;
extern void func_00299510();
extern void func_00299610();
extern s32 func_00125F70();
extern void func_00126E38();
void func_00299410(void) {
    if (D_002446C0 == 0 && D_002446C4 == 0) {
        volatile u32 *r = (volatile u32 *)0x1000E010;
        if ((*r & 0x20000) == 0) {
            *(u32 *)0x1000E010 = 0x20000;
        }
        D_002446C0 = func_00125F70(1, func_00299510, 0);
        D_002446C4 = func_00125F70(0xF, func_00299610, 0);
        func_00126E38(1);
    }
}
/* localdecomp:end func_00299410 */
