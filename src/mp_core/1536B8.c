#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

#include "cpu.h"

/* localdecomp:start func_001536B8 */
u32 func_001536B8(void) {
    u32 count = CpuGetCount();
    CpuSyncP();
    return count;
}
/* localdecomp:end func_001536B8 */
