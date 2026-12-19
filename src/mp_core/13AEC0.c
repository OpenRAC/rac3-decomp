#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013AEC0 */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern int func_0012CD60();
u32 func_0013AEC0(volatile u32 *reg)
{
    u32 old;
    u32 enable;
    s32 di;
    u32 sync;

    di = func_0012CD60();
    enable = *(volatile u32 *)0x1000F520;
    if (!(enable & 0x10000)) {
        *(volatile u32 *)0x1000F590 = enable | 0x10000;
    }
    sync = *(volatile u32 *)0x1000E000;
    old = *reg;
    *reg = old & 0xFFFFFEFF;
    *(volatile u32 *)0x1000F590 = enable;
    if (di) {
        func_0012CDB0();
    }
    return old;
}
/* localdecomp:end func_0013AEC0 */
