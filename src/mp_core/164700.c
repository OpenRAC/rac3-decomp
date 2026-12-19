#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00164700(DmeService *, s32 *, s32 *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00164700 */
void func_00164700(DmeService *list, s32 *outType, s32 *outIndex) {
    s32 index;
    s32 type;

    *outType = 0;
    *outIndex = -2;
    type = 0;
    index = list->count;
    while (index-- > 0) {
        type = list->entries[index].type;
        if ((u32)type - 5U < 3U)
            break;
    }
    if (index >= 0) {
        *outType = type;
        *outIndex = index;
    }
}
/* localdecomp:end func_00164700 */
