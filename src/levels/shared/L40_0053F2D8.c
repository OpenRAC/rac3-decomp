#include "common.h"

/* localdecomp:start func_L40_0053F2D8 */
extern s32 D_001A5CD8[];

/* net_msg_from_console: Tells whether a network message came from this console (its sender word +4 is the own client index).
 * @param arg0 the message.
 */
s32 func_L40_0053F2D8(void *msg) {
    return (*(s32 *)((u8 *)msg + 4)) == D_001A5CD8[0];
}
/* localdecomp:end func_L40_0053F2D8 */
