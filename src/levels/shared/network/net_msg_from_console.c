#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_0053F2D8 */
extern s32 net_client_index[];

/* net_msg_from_console: Tells whether a network message came from this console (its sender word +4 is the own client index).
 * @param arg0 the message.
 */
s32 net_msg_from_console(void *msg) {
    return (*(s32 *)((u8 *)msg + 4)) == net_client_index[0];
}
/* localdecomp:end func_L40_0053F2D8 */
