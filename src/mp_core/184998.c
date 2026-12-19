#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

#include "cpu.h"

/* localdecomp:start func_00184998 */
void func_00184998(void *source, u32 address, s32 size) {
    CpuSync();
    CpuSyncP();
    while (*(volatile u32 *)0x1000D400 & 0x100) {
    }
    *(volatile u32 *)0x1000D410 = (u32)source;
    *(volatile u32 *)0x1000D480 = address;
    *(volatile u32 *)0x1000D420 = size >> 4;
    *(volatile u32 *)0x1000D400 = 0x101;
}
/* localdecomp:end func_00184998 */
