#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00151E00 */
s32 func_00151E00(const u32 *key) {
    u32 i;

    if (key) {
        for (i = 0; i < 16; i++) {
            if (*key++) {
                return 0;
            }
        }
    }
    return 1;
}
/* localdecomp:end func_00151E00 */
