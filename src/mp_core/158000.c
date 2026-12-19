#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00157330(char *, u32 *, const char *);

/* localdecomp:start func_00158000 */
void func_00158000(const char *data, XmlParser *pending) {
    if (!pending->failed) {
        if (!func_00157330(pending->stack, &pending->used, data)) {
            pending->failed = 1;
        }
    }
}
/* localdecomp:end func_00158000 */
