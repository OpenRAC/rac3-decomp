#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

#include "cpu.h"

/* localdecomp:start func_0017C360 */
u32 func_0017C360(void) {
    u32 count = CpuGetCount();
    CpuSyncP();
    return count;
}
/* localdecomp:end func_0017C360 */
