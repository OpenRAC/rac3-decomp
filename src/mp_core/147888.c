#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00147888 */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
void func_00147888(s32 x) {
    s32 r;
    r = func_0012CD60();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile s32 *)0x1000B400 = x;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & 0xFFFEFFFF;
    if (r != 0) {
        func_0012CDB0();
    }
}
/* localdecomp:end func_00147888 */
