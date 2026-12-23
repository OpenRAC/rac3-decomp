#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004C31D8 */
extern s32 SSL_state();

/* ssl3_check_renegotiation: Start a pending handshake on ssl when both buffers are empty. Return
 * 1 if started or zero. */
s32 ssl3_check_renegotiation(u8 *ssl) {
    s32 ret = 0;

    if (*(s32 *)(*(u8 **)(ssl + 0x54) + 0x114) != 0) {
        u8 *state = *(u8 **)(ssl + 0x54);
        if (*(s32 *)(state + 0x8C) == 0 && *(s32 *)(state + 0xA4) == 0 && !(SSL_state() & 0x3000)) {
            *(s32 *)(ssl + 0x30) = 0x3004;
            ret = 1;
            *(s32 *)(*(u8 **)(ssl + 0x54) + 0x114) = 0;
            *(s32 *)(*(u8 **)(ssl + 0x54) + 0x11C) += 1;
            *(s32 *)(*(u8 **)(ssl + 0x54) + 0x118) += 1;
        }
    }
    return ret;
}
/* localdecomp:end func_L39_004C31D8 */
