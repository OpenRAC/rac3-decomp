#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void dme_install_stream_api(void);
/* --- end of declarations from other files --- */

/* localdecomp:start dme_install_stream_api */
/* StreamApi (structs/mp_dme.h) with every slot named and one more at 0x40; the entries are
   unprototyped so each function keeps the prototype of its own file. */
typedef struct {
    s32 (*initialize)();
    s32 (*shutdown)();
    s32 (*poll)();
    s32 (*open)();
    s32 (*disconnect)();
    s32 (*connect)();
    s32 (*isActive)();
    s32 (*openClient)();
    s32 (*closeClient)();
    s32 (*configurePeer)();
    s32 (*configure)();
    s32 (*deselectChannel)();
    s32 (*getStream)();
    s32 (*queryClient)();
    s32 (*stopStream)();
    s32 (*getStatus)();
    s32 (*setClientFlags)();
} StreamApiTable_175908;

extern StreamApiTable_175908 dme_stream_operations;
extern StreamApiTable_175908 *dme_stream_api;
extern s32 dme_acquire_stream_service();
extern s32 dme_release_stream_service();
extern s32 dme_poll_peer_streams();
extern s32 dme_open_peer_streams();
extern s32 dme_close_peer_streams();
extern s32 dme_connect_peer_recipient();
extern s32 dme_has_peer_streams();
extern s32 dme_open_stream_client();
extern s32 dme_close_stream_client();
extern s32 dme_apply_peer_config();
extern s32 dme_select_peer_channel();
extern s32 dme_deselect_peer_channel();
extern s32 dme_get_channel_count();
extern s32 dme_query_peer_status();
extern s32 dme_stop_peer_stream();
extern s32 dme_get_peer_enabled();
extern s32 dme_set_peer_enabled();

/* dme_install_stream_api: Publish the peer connection, polling, channel and client callbacks in
 * the DME stream API table at D_001A1B68. */
void dme_install_stream_api(void) {
    StreamApiTable_175908 *api = &dme_stream_operations;

    api->initialize = dme_acquire_stream_service;
    api->shutdown = dme_release_stream_service;
    api->poll = dme_poll_peer_streams;
    api->open = dme_open_peer_streams;
    api->disconnect = dme_close_peer_streams;
    api->connect = dme_connect_peer_recipient;
    api->isActive = dme_has_peer_streams;
    api->openClient = dme_open_stream_client;
    api->closeClient = dme_close_stream_client;
    api->configurePeer = dme_apply_peer_config;
    api->configure = dme_select_peer_channel;
    api->deselectChannel = dme_deselect_peer_channel;
    api->getStream = dme_get_channel_count;
    api->queryClient = dme_query_peer_status;
    api->stopStream = dme_stop_peer_stream;
    api->getStatus = dme_get_peer_enabled;
    api->setClientFlags = dme_set_peer_enabled;
    dme_stream_api = api;
}
/* localdecomp:end dme_install_stream_api */
