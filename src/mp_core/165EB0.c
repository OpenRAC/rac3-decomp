#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00165EB0();
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad00[0x5C];
    u32 value;
} Field_165EB0;

/* localdecomp:start func_00165EB0 */
s32 func_00165EB0(Field_165EB0 *record, u32 *value) {
    *value = 0;
    if (!record) {
        return 2;
    }
    *value = record->value;
    return 0;
}
/* localdecomp:end func_00165EB0 */
