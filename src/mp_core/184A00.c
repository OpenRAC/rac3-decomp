#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

#include "cpu.h"

/* localdecomp:start func_00184A00 */
void func_00184A00(void) {
    CpuSync();
    CpuSyncP();
    while (*(volatile u32 *)0x1000D400 & 0x100) {
    }
}
/* localdecomp:end func_00184A00 */
