#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern PeerSlot *dme_find_peer_slot(void *);
extern s32 peer_api_poll(void *);
extern s32 dme_map_peer_error(s32, s32);

/* localdecomp:start dme_poll_peer_streams */
/* dme_poll_peer_streams: Save status for connection and poll its peer service. Return 0 on
 * success, 23 without a slot or 42 on failure. */
s32 dme_poll_peer_streams(void *connection, s32 status) {
    PeerSlot *slot = dme_find_peer_slot(connection);

    if (!slot) {
        return 23;
    }
    slot->status = status;
    return dme_map_peer_error(peer_api_poll(slot->handle), 42);
}
/* localdecomp:end dme_poll_peer_streams */
