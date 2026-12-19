#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00161930(s32, s32 *);
/* --- end of declarations from other files --- */

extern s32 D_001A2A58;
extern s32 func_00149C48(s32, u32 *);

/* localdecomp:start func_00161930 */
s32 func_00161930(s32 id, s32 *out) {
    u32 flags = 0;
    s32 value;

    if (!D_001A2A58) {
        return 5;
    }
    if (id < 0) {
        return 2;
    }

    *out = 0;
    value = func_00149C48(id, &flags);
    if (value < 0) {
        if ((u32)value + 510U < 3U) {
            return 13;
        }
        return 1;
    }
    if (flags & 4) {
        return 13;
    }

    *out = value;
    return 0;
}
/* localdecomp:end func_00161930 */
