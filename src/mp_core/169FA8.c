#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00126160(s32, ThreadStatus *);

/* localdecomp:start func_00169FA8 */
s32 func_00169FA8(s32 *outCount) {
    s32 i;
    s32 count = 0;
    ThreadStatus entry;

    if (!outCount) {
        return 2;
    }

    *outCount = 0;
    for (i = 0; i < 256; i++) {
        if (func_00126160(i, &entry) != -1) {
            if (entry.status)
                count++;
        }
    }
    *outCount = count;
    return 0;
}
/* localdecomp:end func_00169FA8 */
