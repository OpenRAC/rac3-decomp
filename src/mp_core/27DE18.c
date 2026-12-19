#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0027DE18 */
extern u8 D_00241B04, D_00241B10, D_00241B20;
extern s32 D_00244010;
/* Stored through `lui $at` in retail, as in func_00385EF0: declared sized, then with a section
   attribute that keeps gcc's `.extern` size hint out of the assembly. */
extern s32 D_002441C8, D_002441D0, D_002441D4, D_002441CC, D_002441D8, D_002441E0;
extern s32 D_0024419C, D_002441A0, D_00244310, D_00244050, D_00244054, D_00244030;
__asm__(".extern D_00241B04, 1");
__asm__(".extern D_00241B10, 1");
__asm__(".extern D_00241B20, 1");
__asm__(".extern D_002441C8, 16");
__asm__(".extern D_002441D0, 16");
__asm__(".extern D_002441D4, 16");
__asm__(".extern D_002441CC, 16");
__asm__(".extern D_002441D8, 16");
__asm__(".extern D_002441E0, 16");
__asm__(".extern D_0024419C, 16");
__asm__(".extern D_002441A0, 16");
__asm__(".extern D_00244310, 16");
__asm__(".extern D_00244050, 16");
__asm__(".extern D_00244054, 16");
__asm__(".extern D_00244030, 16");
void func_0027DE18(void) {
    D_002441C8 = 0;
    D_002441D0 = 0;
    D_002441D4 = 0;
    D_002441CC = 0;
    D_002441D8 = 0;
    D_002441E0 = 0;
    D_0024419C = 0;
    D_002441A0 = 0;
    D_00241B04 = 0;
    D_00241B10 = 0;
    D_00241B20 = 0;
    D_00244310 = 0;
    D_00244050 = 0;
    D_00244054 = 0;
    D_00244030 = 0;
    D_00244010 = 0;
}
/* localdecomp:end func_0027DE18 */
