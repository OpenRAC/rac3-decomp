#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00166520();
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad00[0x80];
    u32 value;
} Field_166520;

/* localdecomp:start func_00166520 */
void func_00166520(Field_166520 *record, u32 value) {
    if (record) {
        record->value = value;
    }
}
/* localdecomp:end func_00166520 */
