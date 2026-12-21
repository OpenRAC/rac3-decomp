#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 net_get_active_address(void *, void *, s32 *, s32, void *);
extern s32 net_get_default_address(void *, void *, s32 *, s32, void *);

/* localdecomp:start net_select_interface_address */
/* net_select_interface_address: Use client and packet to resolve address and ids for count
 * slots. Bit 1 of flags prefers an active interface. Return the lookup status. */
s32 net_select_interface_address(void *client, void *packet, void *ids, s32 count, void *address, u32 flags) {
    if (flags & 2) {
        return net_get_active_address(client, packet, ids, count, address);
    }
    return net_get_default_address(client, packet, ids, count, address);
}
/* localdecomp:end net_select_interface_address */
