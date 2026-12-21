#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 dme_peer_update();
/* --- end of declarations from other files --- */

extern s32 dme_endpoint_update(void *);
extern s32 dme_peer_drain_messages(DmeService *);
extern s32 dme_peer_finish_join(DmeService *);
extern s32 dme_peer_send_keep_alive(DmeService *);

/* localdecomp:start dme_peer_update */
/* dme_peer_update: Pump the service endpoint, deliver incoming messages, complete joins and
 * send keep-alives. Return the first error or zero. */
s32 dme_peer_update(DmeService *service) {
    s32 result;

    if (!service) {
        return 2;
    }
    if (dme_endpoint_update(service->context)) {
        return 7;
    }

    result = dme_peer_drain_messages(service);
    if (result) {
        return result;
    }

    result = dme_peer_finish_join(service);
    if (result) {
        return result;
    }

    return dme_peer_send_keep_alive(service);
}
/* localdecomp:end dme_peer_update */
