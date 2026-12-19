#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern PeerSlot *func_00175108(void *);

/* localdecomp:start func_001757C0 */
s32 func_001757C0(void *id, void *first, void *second, void *third) {
    PeerCallbackArgs args;
    PeerSlot *entry;
    PeerCallback callback;

    if (first == 0) {
        return -1;
    }
    if (second == 0) {
        return -1;
    }
    if (third == 0) {
        return -1;
    }

    entry = func_00175108(id);
    if (entry == 0) {
        return -1;
    }

    args.result = 0;
    callback = entry->query;
    if (callback != 0) {
        if (entry->status != 0) {
            if (entry->enabled != 0) {
                args.context = entry->queryContext;
                args.first = first;
                args.second = second;
                args.third = third;
                callback(&args);
            }
        }
    }
    return args.result;
}
/* localdecomp:end func_001757C0 */
