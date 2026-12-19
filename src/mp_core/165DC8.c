#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00165DC8();
/* --- end of declarations from other files --- */

extern s32 func_001624E8(DmeWriteCursor *, u32);

/* localdecomp:start func_00165DC8 */
s32 func_00165DC8(void *context, DmeRemote *record, s32 index, u32 output) {
    if (context == 0) {
        return 2;
    }
    if (record == 0) {
        return 3;
    }
    if (record->state != 12) {
        return 3;
    }
    if (output == 0) {
        return 1;
    }
    if (index == 0) {
        return func_001624E8(&record->first, output);
    }
    if (index == 1) {
        return func_001624E8(&record->second, output);
    }
    return 1;
}
/* localdecomp:end func_00165DC8 */
