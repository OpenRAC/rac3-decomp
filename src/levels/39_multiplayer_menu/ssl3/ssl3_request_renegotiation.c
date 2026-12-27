#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_004C3198 */
/*
 * Set the pending handshake flag on an active ssl connection. Return zero if prohibited or 1
 * otherwise.
 */
s32 ssl3_request_renegotiation(struct Ssl3RequestRenegotiationSsl *ssl) {
    if (ssl->unk_20 == 0) {
        return 1;
    }
    ssl = ssl->ssl;
    if ((s32)(ssl->unk_00 & 1) == 0) {
        ssl->unk_114 = 1;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_004C3198 */
