#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_001845C0(void);
/* --- end of declarations from other files --- */

#include "cpu.h"

/* localdecomp:start func_001845C0 */
void func_001845C0(void) {
    CpuSync();
    CpuSyncP();
    while (*(volatile u32 *)0x10008000 & 0x100) {
    }
}
/* localdecomp:end func_001845C0 */
