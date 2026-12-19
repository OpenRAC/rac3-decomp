#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00161B50(s32, s32 *);
/* --- end of declarations from other files --- */

extern s32 D_001A2A58;
extern s32 func_00149C80(s32, s32 *);

/* localdecomp:start func_00161B50 */
s32 func_00161B50(s32 index, s32 *out) {
    s32 value = 0;
    s32 result;

    if (D_001A2A58 == 0) {
        return 5;
    }
    if (index < 0) {
        return 2;
    }
    if (out == 0) {
        return 2;
    }

    *out = 0;
    result = func_00149C80(index, &value);
    if (result != 0) {
        return 1;
    }
    if (value != 0)
        *out = 1;
    return result;
}
/* localdecomp:end func_00161B50 */
