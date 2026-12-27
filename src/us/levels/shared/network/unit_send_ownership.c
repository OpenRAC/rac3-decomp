#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_00669C50 */

extern struct MpNetworkState mp_network_state_us;
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header_us(s32, void *, s32, s32, void *);

/* Fetches a free entry from `net_msg_alloc` and, if there is one, fills its first word with the
 * result of `net_msg_header_us`(6, object, ...) using two fields of the global `mp_network_state_us`. */
void unit_send_ownership_us(void *object) {
    struct MsgRecord *entry = net_msg_alloc();
    if (entry != 0) {
        entry->msg = net_msg_header_us(6, object, mp_network_state_us.time,
                                          mp_network_state_us.client, entry);
    }
}
/* localdecomp:end func_L39_00669C50 */
