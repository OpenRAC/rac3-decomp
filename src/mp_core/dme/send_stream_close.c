#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad[0xF5D0];
    s32 relayViaHost[256];
} StreamRoutes;
extern DmeConnection *dme_session_connection;
extern StreamRoutes *dme_session_api;
extern ObjectSlot *dme_stream_at(u32);
extern s32 dme_read_host_index(s32 *, DmeConnection *);
extern s32 dme_send_control(DmeConnection *, s32, s32, s32, void *);

/* localdecomp:start dme_send_stream_close */
/* dme_send_stream_close: Send the low byte of streamId to target in message 5. Route a broadcast
 * through the host for relayed stream types. */
void dme_send_stream_close(s32 target, s32 streamId) {
    DmeConnection *session;
    ObjectSlot *entry;
    s32 host;
    u8 payload[1];

    if ((u32)streamId < 0x1000) {
        session = dme_session_connection;
        if (session != 0) {
            entry = dme_stream_at(streamId);
            if (entry != 0 && dme_read_host_index(&host, session) == 0 && (u32)host < 256) {
                if (dme_session_api->relayViaHost[entry->type] != 0) {
                    if (session->index != host && target == -1)
                        target = host;
                }
                payload[0] = (u8)streamId;
                dme_send_control(session, target, 5, 1, payload);
            }
        }
    }
}
/* localdecomp:end dme_send_stream_close */
