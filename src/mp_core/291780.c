#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00291780 */
extern s32 func_00290470(s32 *, s32);
extern void func_00291838(void);
extern void func_00291F50(void);
__asm__(".extern D_00241490, 4");
__asm__(".extern D_00241498, 4");
__asm__(".extern D_0024149C, 4");
__asm__(".extern D_002414A4, 4");
extern s32 D_00241490, D_00241498, D_0024149C, D_002414A4;
extern s32 D_002414AC, D_00241494, D_002414A8, D_00241474;
extern s32 D_001FC454[];
void func_00291780(void) {
    s32 p, r1, r2, r3;
    D_00241490 = 0x3FA000;
    D_00241494 = 0x3FE000;
    D_002414AC = 0x400000;
    p = 0x379000;
    r1 = func_00290470(&p, 0x40000);
    p = 0x379000;
    D_0024149C = r1;
    r2 = func_00290470(&p, 0x40000);
    D_002414A4 = r2;
    r3 = func_00290470(&p, 0x40000);
    D_002414A8 = r3;
    D_00241498 = D_001FC454[0];
    func_00291838();
    func_00291F50();
    D_00241474 = D_00241474 | 1;
}
/* localdecomp:end func_00291780 */
