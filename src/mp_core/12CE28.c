#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_0012CE28);

/* localdecomp:start func_0012CE30 */
s32 func_0012CE30(u32 *dst, const u32 *src, u32 bytes) {
    u32 i;

    for (i = 0; i < bytes / sizeof(*dst); i++) {
        *dst++ = *src++;
    }
    return 0;
}
/* localdecomp:end func_0012CE30 */
