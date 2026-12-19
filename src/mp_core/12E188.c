#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012E188 */
u64 func_0012E188(u32 sec, u32 usec) {
    return (u64)sec * 147456000 + (u64)usec * 147456000 / 1000000;
}
/* localdecomp:end func_0012E188 */
LINKER_REMNANT("asm/mp_core/remnants", func_0012E1F8);
