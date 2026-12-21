#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern PeerSlot *dme_find_peer_slot(void *);
extern s32 dme_map_peer_error(s32, s32);
extern s32 peer_encode_stream_type(s32);
extern s32 peer_api_send_audio(PeerState *, s32, s32, s32);

/* localdecomp:start dme_stop_peer_stream */
/* dme_stop_peer_stream: Translate streamCode and stop that stream on connection. Return 0, 23
 * without a slot or 42 on failure. */
s32 dme_stop_peer_stream(DmeConnection *connection, s32 streamCode) {
    PeerSlot *slot;
    s32 streamKey;
    s32 result;

    slot = dme_find_peer_slot(connection);
    if (slot == 0) {
        return 0x17;
    }

    streamKey = peer_encode_stream_type(streamCode);
    result = peer_api_send_audio(slot->handle, streamKey, 0, 0);
    return dme_map_peer_error(result, 0x2A);
}
/* localdecomp:end dme_stop_peer_stream */
