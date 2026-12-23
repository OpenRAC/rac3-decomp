#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004C4EC0 */
/* ssl_set_info_callback: Install callback on ssl for handshake progress reports. */
void ssl_set_info_callback(void *ssl, s32 callback) {
    *(s32 *)((u8 *)ssl + 0xC0) = callback;
}
/* localdecomp:end func_L39_004C4EC0 */

/* localdecomp:start func_L39_004C4EC8 */
/* ssl_set_message_callback: Install the message callback and its argument on ssl. */
void ssl_set_message_callback(void *ssl, s32 callback, s32 argument) {
    *(s32 *)((u8 *)ssl + 0xC4) = callback;
    *(s32 *)((u8 *)ssl + 0xC8) = argument;
}
/* localdecomp:end func_L39_004C4EC8 */

LINKER_REMNANT("asm/levels", func_L39_004C4ED8);

/* localdecomp:start func_L39_004C4EE0 */
typedef struct SslStateConnection { char pad[0x30]; s32 state; } SslStateConnection;
/* SSL_state: Return the current handshake state of ssl. */
s32 SSL_state(SslStateConnection *ssl) { return ssl->state; }
/* localdecomp:end func_L39_004C4EE0 */

/* localdecomp:start func_L39_004C4EE8 */
/* ssl_success_stub: Return 1 for an operation needing no setup. */
s32 ssl_success_stub(void) { return 1; }
/* localdecomp:end func_L39_004C4EE8 */
