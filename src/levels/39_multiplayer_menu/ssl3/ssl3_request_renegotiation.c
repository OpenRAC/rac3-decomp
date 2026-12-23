#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004C3198 */
/* ssl3_request_renegotiation: Set the pending handshake flag on an active ssl connection. Return
 * zero if prohibited or 1 otherwise. */
s32 ssl3_request_renegotiation(u8 *ssl) {
    if (*(s32 *)(ssl + 0x20) == 0) {
        return 1;
    }
    ssl = *(u8 **)(ssl + 0x54);
    if ((s32)(*(long *)ssl & 1) == 0) {
        *(s32 *)(ssl + 0x114) = 1;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_004C3198 */
