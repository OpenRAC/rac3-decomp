#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 octets[4];
} DmeAddress;

extern s32 func_00150550(void);
extern s32 func_00150590(void);
extern s32 func_00151578(s32 *channel, ReceiveHandler receive);
extern s32 func_0014C848(s8 kind, u32 address, s32 port, s32 id, s32 size, void *payload);
extern s32 func_0014CB98(s8 kind, DmeConnection *connection, s32 target, s32 group, s32 id, s32 size, void *payload);

/* localdecomp:start func_0014AB38 */
s32 func_0014AB38(s32 *channel, ReceiveHandler receive) {
    s32 status;

    if (func_00150550()) {
        return 43;
    }
    status = func_00151578(channel, receive);
    if (func_00150590()) {
        return 43;
    }
    return status;
}
/* localdecomp:end func_0014AB38 */

/* localdecomp:start func_0014AB98 */
s32 func_0014AB98(s8 kind, DmeAddress *address, s32 port, s32 id, s32 size, void *payload) {
    union { DmeAddress bytes; u32 addr; } ip;
    s32 status;

    if (func_00150550()) {
        return 43;
    }
    ip.bytes = *address;
    status = func_0014C848(kind, ip.addr, port, id, size, payload);
    if (func_00150590()) {
        return 43;
    }
    return status;
}
/* localdecomp:end func_0014AB98 */

/* localdecomp:start func_0014AC48 */
s32 func_0014AC48(s8 kind, void *connection, s32 target, s32 group, s32 id, s32 size, void *payload) {
    s32 status;

    if (func_00150550()) {
        return 43;
    }
    status = func_0014CB98(kind, connection, target, group, id, size, payload);
    if (func_00150590()) {
        return 43;
    }
    return status;
}
/* localdecomp:end func_0014AC48 */

LINKER_REMNANT("asm/mp_core/remnants", func_0014AD00);
