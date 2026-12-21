#include "structs/mp_dme_item.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern PeerSlot *dme_find_peer_handle(void *);

/* localdecomp:start peer_deliver_image */
/* peer_deliver_image: Pass size and data to the image callback for handle if enabled. Return its
 * result, 0 when idle or -1 for zero size or a missing slot. */
s32 peer_deliver_image(void *handle, void *data, s32 size) {
    PeerSlot *entry;
    PeerDataEvent request;

    if (!size) {
        return -1;
    }
    entry = dme_find_peer_handle(handle);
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
/* localdecomp:end peer_deliver_image */

/* localdecomp:start dme_stream_startup */
extern void dme_install_stream_api(void);
/* dme_stream_startup: Install the peer stream API during network startup. context is unused. */
void dme_stream_startup(void *context)
{
    dme_install_stream_api();
}
/* localdecomp:end dme_stream_startup */
