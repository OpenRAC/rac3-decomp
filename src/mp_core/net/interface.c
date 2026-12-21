#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 net_rpc_list_interfaces(void *, s32 *, void *, s32);
extern s32 net_rpc_interface_control(void *, void *, s32, s32, void *, u32);

/* localdecomp:start net_find_active_interface */
/* net_find_active_interface: List interfaces through client and packet and set interfaceId to
 * the first with flag 2. Ignore unused. Return zero, -1 on error or -2 if none qualify. */
s32 net_find_active_interface(void *client, void *packet, s32 *interfaceId, s32 unused) {
    s32 list[256];
    u32 flags;
    s32 count;
    s32 i;

    count = net_rpc_list_interfaces(client, packet, list, 256);
    if (count < 0) {
        return -1;
    }
    if (count == 0) {
        return -2;
    }
    for (i = 0; i < count; i++) {
        if (net_rpc_interface_control(client, packet, list[i], 8, &flags, 4) < 0) {
            return -1;
        }
        if (flags & 2) {
            break;
        }
    }
    if (i == count) {
        return -2;
    }
    *interfaceId = list[i];
    return 0;
}
/* localdecomp:end net_find_active_interface */

extern s32 net_rpc_interface_control(void *, void *, s32, s32, void *, u32);

/* localdecomp:start net_rpc_get_interface_address */
/* net_rpc_get_interface_address: Read the 16-byte address of interfaceId via client and packet
 * operation 9. Return the status. */
s32 net_rpc_get_interface_address(void *client, void *packet, s32 interfaceId, void *address) {
    return net_rpc_interface_control(client, packet, interfaceId, 9, address, 16);
}
/* localdecomp:end net_rpc_get_interface_address */

extern s32 net_find_active_interface(void *, void *, s32 *, s32);
extern s32 net_rpc_get_interface_ids(void *, s32 *, s32 *, s32);
extern s32 net_rpc_get_interface_address(void *, void *, s32, void *);
extern s32 net_rpc_get_interface_ids(void *, s32 *, s32 *, s32);
extern s32 net_rpc_get_interface_address(void *, void *, s32, void *);

/* localdecomp:start net_get_active_address */
/* net_get_active_address: Find an active interface or fall back to requesting count IDs into
 * ids. Read its address through client and packet. Return zero or the query error. */
s32 net_get_active_address(void *client, void *packet, s32 *ids, s32 count, void *address) {
    s32 result;

    result = net_find_active_interface(client, packet, ids, count);
    if (result < 0) {
        result = net_rpc_get_interface_ids(client, packet, ids, count);
        if (result < 0) {
            return result;
        }
    }
    result = net_rpc_get_interface_address(client, packet, *ids, address);
    if (result < 0) {
        return result;
    }
    return 0;
}
/* localdecomp:end net_get_active_address */

/* localdecomp:start net_get_default_address */
/* net_get_default_address: Fetch count IDs into ids and query the first address through client
 * and packet. Return zero or a query error. */
s32 net_get_default_address(void *client, void *packet, s32 *ids, s32 count, void *address) {
    s32 status;

    status = net_rpc_get_interface_ids(client, packet, ids, count);
    if (status < 0) {
        return status;
    }
    status = net_rpc_get_interface_address(client, packet, *ids, address);
    if (status < 0) {
        return status;
    }
    return 0;
}
/* localdecomp:end net_get_default_address */

LINKER_REMNANT("asm/mp_core/remnants", func_00149098);
