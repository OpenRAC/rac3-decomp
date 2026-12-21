#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern DmeRuntime *dme_runtime;
extern ClientApi *dme_client_api;
extern u32 dme_default_address(void);
extern void dme_peer_connected(DmeConnection *connection, s32 client, u32 address, s32 port);

LINKER_REMNANT("asm/mp_core/remnants", func_001505B8);

/* localdecomp:start dme_translate_service_error */
/* dme_translate_service_error: Map a service code to the corresponding DME result. Return 35
 * for unrecognized codes. */
s32 dme_translate_service_error(s32 code) {
    switch (code) {
    case 0: return 0;
    case 2:
    case 7: return 23;
    case 5: return 17;
    case 8: return 22;
    case 14: return 25;
    case 15: return 14;
    case 16: return 46;
    case 17: return 12;
    case 18: return 44;
    case 19: return 45;
    default: return 35;
    }
}
/* localdecomp:end dme_translate_service_error */

LINKER_REMNANT("asm/mp_core/remnants", func_00150648);

/* localdecomp:start dme_handle_hello */
/* dme_handle_hello: Read endpoint and client ID from the hello payload. Install a remote key
 * and register the peer on link. Return record size or -1 for no link. */
s32 dme_handle_hello(void *link, s32 unusedIndex, s32 unusedClient, void *payload) {
    DmeConnection *connection = link;
    PeerHello *hello = payload;
    u32 address;

    if (!connection) {
        return -1;
    }
    __builtin_memcpy(&address, hello->address.bytes, sizeof(address));
    if (address != dme_default_address() || hello->index != connection->index) {
        if (dme_client_api) {
            if (!connection->transport) {
                dme_client_api->setKey(-1, hello->index, hello->key);
            } else {
                dme_client_api->setKey((u32)connection->handle & 0x7FFFFFFF, hello->index, hello->key);
            }
        }
    }
    dme_peer_connected(connection, hello->index, address,
                  dme_runtime->peerPort ? dme_runtime->peerPort : dme_runtime->port);
    return sizeof(*hello);
}
/* localdecomp:end dme_handle_hello */
