#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00158FA0(XmlParser *, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00158FA0 */
s32 func_00158FA0(XmlParser *record, void *out) {
    if (!record) {
        return 5;
    }
    *(void **)out = record->buffer;
    return 0;
}
/* localdecomp:end func_00158FA0 */
TEXT_FILL(1);
