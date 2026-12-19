#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern DmeBlock *func_00162300(DmeWriteCursor *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00162300 */
DmeBlock *func_00162300(DmeWriteCursor *cursor) {
    if (cursor && cursor->data && cursor->field && cursor->size) {
        return cursor->field;
    }
    return 0;
}
/* localdecomp:end func_00162300 */
