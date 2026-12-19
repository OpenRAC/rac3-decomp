#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00143360 */
s32 func_00143360(u8 *p) {
    return *(s32 *)(*(u8 **)(p + 0x40));
}
/* localdecomp:end func_00143360 */

/* localdecomp:start func_00143370 */
s32 func_00143370(void *a) {
    u8 *p = *(u8 **)((u8 *)a + 0x40);
    return *(s32 *)(p + 4) == 0;
}
/* localdecomp:end func_00143370 */
