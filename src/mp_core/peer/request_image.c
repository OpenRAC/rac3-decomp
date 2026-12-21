#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern PeerSlot *dme_find_peer_handle(void *);

/* localdecomp:start peer_request_image */
/* peer_request_image: Pass three image planes to the query callback for handle when enabled.
 * Return its result, 0 when idle or -1 for a missing plane or slot. */
s32 peer_request_image(void *handle, void *luma, void *chromaU, void *chromaV) {
    PeerCallbackArgs args;
    PeerSlot *entry;
    PeerCallback callback;

    if (luma == 0) {
        return -1;
    }
    if (chromaU == 0) {
        return -1;
    }
    if (chromaV == 0) {
        return -1;
    }

    entry = dme_find_peer_handle(handle);
    if (entry == 0) {
        return -1;
    }

    args.result = 0;
    callback = entry->query;
    if (callback != 0) {
        if (entry->status != 0) {
            if (entry->enabled != 0) {
                args.context = entry->queryContext;
                args.first = luma;
                args.second = chromaU;
                args.third = chromaV;
                callback(&args);
            }
        }
    }
    return args.result;
}
/* localdecomp:end peer_request_image */
