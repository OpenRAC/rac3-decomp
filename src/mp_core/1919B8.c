#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern long func_001919B8(void);
/* --- end of declarations from other files --- */

extern u64 D_001A37A8;
extern long func_00130760(long, long);

/* localdecomp:start func_001919B8 */
long func_001919B8(void) {
    return func_00130760((D_001A37A8 << 16) | (*(volatile u32 *)0x10000000 & 0xFFFF), 576);
}
/* localdecomp:end func_001919B8 */
