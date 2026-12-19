#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00127348 */
#include "cpu.h"

extern void func_00126290(s32);

s32 func_00127348(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_00126290(arg3);
    CpuSync();
    CpuEnableInt();
    return 0;
}
/* localdecomp:end func_00127348 */
