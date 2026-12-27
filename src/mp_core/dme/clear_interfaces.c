#include "structs/mp_dme_transport.h"
#include "structs/globals_gameplay.h"
#include "structs/mp_dme.h"
#include "structs/mp_socket.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void dme_clear_interfaces(void);
/* --- end of declarations from other files --- */

extern void *dme_server_api;
extern struct StreamApi *dme_stream_api;
extern SocketApi *dme_socket_api;
extern SessionApi *dme_session_api;
extern void *dme_peer_api;
extern void *dme_transport_api;
extern ClientApi *dme_client_api;
extern void *dme_stream_type_22_api;
extern void *dme_stream_type_24_api;
extern void *dme_stream_type_23_api;
extern void *dme_image_api;

/* localdecomp:start dme_clear_interfaces */
/* Clear all service interface pointers after shutdown. */
void dme_clear_interfaces(void) {
    dme_server_api = 0;
    dme_stream_api = 0;
    dme_socket_api = 0;
    dme_session_api = 0;
    dme_peer_api = 0;
    dme_transport_api = 0;
    dme_client_api = 0;
    dme_stream_type_22_api = 0;
    dme_stream_type_24_api = 0;
    dme_stream_type_23_api = 0;
    dme_image_api = 0;
}
/* localdecomp:end dme_clear_interfaces */
TEXT_FILL(1);
