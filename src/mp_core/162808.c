#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00162808(DmeWriteCursor *, DmeBlock *, DmeBlock **);
/* --- end of declarations from other files --- */

extern DmeBlock *func_00162300(DmeWriteCursor *);

/* localdecomp:start func_00162808 */
s32 func_00162808(DmeWriteCursor *list, DmeBlock *target, DmeBlock **out) {
    DmeBlock *current;

    if (target == 0) {
        return 2;
    }
    if (out == 0) {
        return 2;
    }
    *out = 0;
    for (current = func_00162300(list); current && current->next; current = current ? current->next : 0) {
        if ((current ? current->next : 0) == target) {
            *out = current;
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_00162808 */
