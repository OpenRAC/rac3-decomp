#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_004C31D8 */
extern s32 SSL_state();

/* Start a pending handshake on ssl when both buffers are empty. Return 1 if started or zero. */
s32 ssl3_check_renegotiation(struct Ssl3CheckRenegotiationSsl *ssl) {
    s32 ret = 0;

    if (((struct Ssl3CheckRenegotiationRecord *)ssl->unk_54)->unk_114 != 0) {
        struct Ssl3CheckRenegotiationState *state = ssl->unk_54;
        if (state->unk_8C == 0 && state->unk_A4 == 0 && !(SSL_state() & 0x3000)) {
            ssl->unk_30 = 0x3004;
            ret = 1;
            ((struct Ssl3CheckRenegotiationRecord *)ssl->unk_54)->unk_114 = 0;
            ((struct Ssl3CheckRenegotiationRecord *)ssl->unk_54)->counter2 += 1;
            ((struct Ssl3CheckRenegotiationRecord *)ssl->unk_54)->counter += 1;
        }
    }
    return ret;
}
/* localdecomp:end func_L39_004C31D8 */
