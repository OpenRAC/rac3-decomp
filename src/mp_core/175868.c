#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern PeerSlot *func_00175108(void *);

/* localdecomp:start func_00175868 */
s32 func_00175868(void *id, void *data, s32 size) {
    PeerSlot *entry;
    PeerDataEvent request;

    if (!size) {
        return -1;
    }
    entry = func_00175108(id);
    if (!entry) {
        return -1;
    }
    request.result = 0;
    if (entry->callback && entry->status && entry->enabled) {
        request.context = entry->context;
        request.data = data;
        request.size = size;
        entry->callback(&request);
    }
    return request.result;
}
/* localdecomp:end func_00175868 */
