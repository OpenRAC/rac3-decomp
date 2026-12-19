#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001266F0 */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);

void func_001266F0(void)
{
    s32 di;

    di = func_0012CD60();
    *(volatile u32 *)0x1000F000 = 4;
    CpuSync();
    if (di) {
        func_0012CDB0();
    }
    while (!(*(volatile u32 *)0x1000F000 & 4)) {
    }
    di = func_0012CD60();
    *(volatile u32 *)0x1000F000 = 4;
    CpuSync();
    if (di) {
        func_0012CDB0();
    }
}
/* localdecomp:end func_001266F0 */
