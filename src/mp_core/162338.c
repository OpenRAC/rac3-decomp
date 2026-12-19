#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00162338 */
DmeBlock *func_00162338(DmeWriteCursor *cursor)
{
    DmeBlock *block = 0;
    DmeBlock *next;

    if (cursor != 0 && cursor->data != 0 && cursor->field != 0 && cursor->size != 0) {
        next = cursor->field;
        do {
            block = next;
            next = 0;
            if (block != 0) {
                next = block->next;
            }
        } while (next != 0);
    }
    return block;
}
/* localdecomp:end func_00162338 */
