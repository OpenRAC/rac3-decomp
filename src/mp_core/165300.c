#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00165300(DmeService *owner, DmePeerRef *entry, u8 mode, s32 arg3, s32 arg4);
/* --- end of declarations from other files --- */

extern s32 func_00166530(DmeEndpointState *, DmeRemote *, u8, s32, s32);

/* localdecomp:start func_00165300 */
s32 func_00165300(DmeService *owner, DmePeerRef *entry, u8 mode, s32 arg3, s32 arg4) {
    if (entry->first && entry->primaryEnabled) {
        if (func_00166530(owner->context, entry->first, mode, arg3, arg4)) {
            return 7;
        }
    } else if (entry->second && entry->secondaryEnabled) {
        if (func_00166530(owner->context, entry->second, mode, arg3, arg4)) {
            return 7;
        }
    } else {
        return 6;
    }
    return 0;
}
/* localdecomp:end func_00165300 */
