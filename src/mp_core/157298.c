#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


/* localdecomp:start func_00157298 */
s32 func_00157298(DmeRequest *record, u32 value) {
    if (!record) {
        return 2;
    }
    record->context = value;
    return 0;
}
/* localdecomp:end func_00157298 */
