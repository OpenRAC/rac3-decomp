#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_002994A0(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_002994A0 */
#include "vu0.h"
extern s32 D_002446C0;
extern s32 D_002446C4;
extern void func_00125F90(s32, s32);
extern void func_00126DD0(s32);
void func_002994A0(void) {
    if (*(volatile u32 *)0x1000E010 & 0x20000) {
        *(volatile u32 *)0x1000E010 = 0x20000;
    }
    func_00125F90(1, D_002446C0);
    func_00125F90(15, D_002446C4);
    func_00126DD0(1);
    D_002446C0 = 0;
    D_002446C4 = 0;
}
/* localdecomp:end func_002994A0 */
