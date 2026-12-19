#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00166DD8();
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad00[0x6C];
    u32 value;
} Field_166DD8;

/* localdecomp:start func_00166DD8 */
s32 func_00166DD8(Field_166DD8 *record, u32 value) {
    if (!record) {
        return 1;
    }
    record->value = value;
    return 0;
}
/* localdecomp:end func_00166DD8 */
