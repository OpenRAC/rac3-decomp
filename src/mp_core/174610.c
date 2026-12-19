#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern SessionApi *D_001A1B70;

/* localdecomp:start func_00174610 */
s32 func_00174610(u32 index, u32 a, u32 b, u32 c) {
    if (index >= 16) {
        return 23;
    }
    D_001A1B70->first[index] = a;
    D_001A1B70->second[index] = b;
    D_001A1B70->third[index] = c;
    return 0;
}
/* localdecomp:end func_00174610 */
