#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00165E40(Field_165E40 *, u32);
extern s32 func_00165E40();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00165E40 */
s32 func_00165E40(Field_165E40 *record, u32 value) {
    if (!record) {
        return 2;
    }
    record->value = value;
    return 0;
}
/* localdecomp:end func_00165E40 */
