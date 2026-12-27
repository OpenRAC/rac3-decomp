#include "common.h"
#include "names/levels/shared.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L40_0053F2D8 */
extern s32 net_client_index[];

/*
 * Tells whether a network message came from this console (its sender word +4 is the own client
 * index).
 * @param arg0 the message.
 */
s32 net_msg_from_console(struct MsgRecord3 *msg) {
    return (msg->unk_04) == net_client_index[0];
}
/* localdecomp:end func_L40_0053F2D8 */
