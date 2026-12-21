#include "common.h"

/* localdecomp:start func_L39_004C24A8 */
typedef struct {
    u8 pad0[0xB8];
    s32 remaining;
} Ssl3PendingView_004C24A8;

typedef struct {
    u8 pad0[0x38];
    s32 read_state;
    u8 pad3C[0x18];
    Ssl3PendingView_004C24A8 *ssl3;
} Ssl3PendingView2_004C24A8;

/* ssl3_pending: Return buffered plaintext bytes for ssl or zero while reading a record body. */
s32 func_L39_004C24A8(Ssl3PendingView2_004C24A8 *ssl) {
    if (ssl->read_state != 0xF1) {
        return ssl->ssl3->remaining;
    }
    return 0;
}
/* localdecomp:end func_L39_004C24A8 */
