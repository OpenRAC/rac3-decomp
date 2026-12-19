#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


/* localdecomp:start func_0017AC28 */
LobbyRequest *func_0017AC28(PeerRoom *list, s32 id) {
    s32 i;

    for (i = 0; i < list->count; i++) {
        if (list->entries[i].id == id) {
            return &list->entries[i];
        }
    }
    return 0;
}
/* localdecomp:end func_0017AC28 */
