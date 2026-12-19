#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012D1B8 */
s32 func_0012D1B8(u8 *dst, u8 *src, u32 n) {
    u32 i = 0;
    u32 more;
    if (n != 0) {
        do {
            u8 c = *src;
            i++;
            src++;
            more = i < n;
            *dst = c;
            dst++;
        } while (more);
    }
    return 0;
}
/* localdecomp:end func_0012D1B8 */
