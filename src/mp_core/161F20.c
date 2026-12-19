#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00162628(DmeWriteCursor *cursor);

/* localdecomp:start func_00161F20 */
void func_00161F20(DmeWriteCursor *cursor) {
    if (cursor && cursor->data && cursor->field && cursor->size) {
        cursor->minimum = 0;
        cursor->offset = 0;
        cursor->used = 0;
        func_00162628(cursor);
    }
}
/* localdecomp:end func_00161F20 */
