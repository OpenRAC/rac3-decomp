#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0015B8B0 */
s32 func_0015B8B0(const u32 *bits) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (*bits++) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_0015B8B0 */
TEXT_PADDING(2);
