#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad00[0x408];
    u32 value;
} Field_171D18;

/* localdecomp:start func_00171D18 */
s32 func_00171D18(Field_171D18 *record, u32 value) {
    if (!record) {
        return 23;
    }
    record->value = value;
    return 0;
}
/* localdecomp:end func_00171D18 */
