#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern DmeRuntime *D_001A1B38;
extern ClientApi *D_001A1DE0;
extern u32 func_0014BD78(void);
extern void func_0014C390(DmeConnection *connection, s32 client, u32 address, s32 port);

LINKER_REMNANT("asm/mp_core/remnants", func_001505B8);

/* localdecomp:start func_001505C8 */
s32 func_001505C8(s32 code) {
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
/* localdecomp:end func_001505C8 */

LINKER_REMNANT("asm/mp_core/remnants", func_00150648);

/* localdecomp:start func_00150650 */
s32 func_00150650(void *ptr, s32 index, s32 client, void *payload) {
    DmeConnection *connection = ptr;
    PeerHello *hello = payload;
    u32 address;

    if (!connection) {
        return -1;
    }
    __builtin_memcpy(&address, hello->address.bytes, sizeof(address));
    if (address != func_0014BD78() || hello->index != connection->index) {
        if (D_001A1DE0) {
            if (!connection->transport) {
                D_001A1DE0->setKey(-1, hello->index, hello->key);
            } else {
                D_001A1DE0->setKey((u32)connection->handle & 0x7FFFFFFF, hello->index, hello->key);
            }
        }
    }
    func_0014C390(connection, hello->index, address,
                  D_001A1B38->peerPort ? D_001A1B38->peerPort : D_001A1B38->port);
    return sizeof(*hello);
}
/* localdecomp:end func_00150650 */
