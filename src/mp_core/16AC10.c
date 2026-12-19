#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016AC10();
extern s32 func_0016ACE0();
/* --- end of declarations from other files --- */

extern u32 D_001A2AAC;
extern AddressState D_001D7E08;
extern s32 func_0016A6F8(void);
extern void func_0016A738(void);
extern s32 func_0016C5D8(u32);
extern s32 func_0016BAC8(u32, s32);
extern s32 func_0016C068(void);
extern void *func_0016C668(u32);
extern s32 func_0016CA28(void *, s32, s32, const void *, u32, s32);

/* localdecomp:start func_0016AC10 */
s32 func_0016AC10(s32 arg) {
    u32 i;
    s32 result = 0;
    s32 status;

    status = func_0016A6F8();
    if (status != 0) {
        return status;
    }

    for (i = 0; i < D_001A2AAC && result == 0; i++) {
        if (func_0016C5D8(i))
            result = func_0016BAC8(i, arg);
    }

    if (D_001D7E08.active && arg && !result)
        result = func_0016C068();

    func_0016A738();
    return result;
}
/* localdecomp:end func_0016AC10 */

/* localdecomp:start func_0016ACE0 */
s32 func_0016ACE0(s32 handle, s32 destination, s32 flags, const void *data, u32 size) {
    s32 result;
    TransportConnection *connection;
    void *endpoint;
    TransportPeer *alternate;
    s32 type;

    result = func_0016A6F8();
    if (result != 0) {
        return result;
    }

    if (data == 0 || size > 0x200) {
        result = 2;
        goto done;
    }

    connection = func_0016C668(handle);
    result = 2;
    if (connection == 0)
        goto done;

    result = 0x17;
    if (connection->state != 8)
        goto done;

    endpoint = connection->session;
    alternate = connection->peers[1];
    if (connection->mode == 1 && alternate != 0 && alternate->active != 0 && !(flags & 0x50))
        endpoint = alternate;

    if (destination == 0xFFFE)
        type = 2;
    else if (destination == 0xFFFF)
        type = 11;
    else
        type = 3;

    result = func_0016CA28(endpoint, type, destination, data, size, (flags >> 7) & 1);

done:
    func_0016A738();
    return result;
}
/* localdecomp:end func_0016ACE0 */
