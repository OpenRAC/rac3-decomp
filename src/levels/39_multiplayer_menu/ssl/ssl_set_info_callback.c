#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0xC0];
    /* 0xC0 */ s32 callback;
} SslSetInfoCallbackSsl;


/* localdecomp:start func_L39_004C4EC0 */
/* Install callback on ssl for handshake progress reports. */
void ssl_set_info_callback(SslSetInfoCallbackSsl *ssl, s32 callback) {
    ssl->callback = callback;
}
/* localdecomp:end func_L39_004C4EC0 */

/* localdecomp:start func_L39_004C4EC8 */
/* Install the message callback and its argument on ssl. */
void ssl_set_message_callback(struct SslSetMessageCallbackSsl *ssl, s32 callback, s32 argument) {
    ssl->callback = callback;
    ssl->unk_C8 = argument;
}
/* localdecomp:end func_L39_004C4EC8 */

LINKER_REMNANT("asm/levels", func_L39_004C4ED8);

/* localdecomp:start func_L39_004C4EE0 */
typedef struct SslStateConnection {
    /* 0x00 */ char pad[0x30];
    /* 0x30 */ s32 state;
} SslStateConnection;
/* Return the current handshake state of ssl. */
s32 SSL_state(SslStateConnection *ssl) { return ssl->state; }
/* localdecomp:end func_L39_004C4EE0 */

/* localdecomp:start func_L39_004C4EE8 */
/* Return 1 for an operation needing no setup. */
s32 ssl_success_stub(void) { return 1; }
/* localdecomp:end func_L39_004C4EE8 */
