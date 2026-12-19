#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00162628(DmeWriteCursor *);
extern s32 func_00162628(DmeWriteCursor *cursor);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00162628 */
s32 func_00162628(DmeWriteCursor *cursor) {
    DmeBlock *block = (DmeBlock *)(cursor->data + cursor->offset);

    block->size = 0;
    block->next = 0;
    cursor->field = block;
    cursor->offset += sizeof(*block);
    cursor->used += sizeof(*block);
    return 0;
}
/* localdecomp:end func_00162628 */
