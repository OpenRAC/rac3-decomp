#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00191A40(void);
/* --- end of declarations from other files --- */

#include "cpu.h"
extern u64 D_001A37A8;

/* localdecomp:start func_00191A40 */
s32 func_00191A40(void) {
    volatile u32 *mode = (volatile u32 *)0x10000010;

    D_001A37A8++;
    *mode = *mode;
    CpuSync();
    CpuEnableInt();
    return 0;
}
/* localdecomp:end func_00191A40 */
TEXT_FILL(1);
