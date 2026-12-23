#include "common.h"
#include "names/us/mp_core.h"

/* Lobby request type 9, which NTSC-U has and PAL does not (no PAL function pairs with it in
 * config/us/map.tsv), written as its neighbours in src/mp_core/medius/send.c are: it terminates the
 * fields at +0x14, +0x25, +0x4B and +0x6B, keeps the reply callback in slot 6 and sends it. */
extern s16 medius_initialized_us;
extern void *medius_connection_us;
extern s32 func_U_0017DFA8(s32, s32, s32, void *);
typedef void (*LobbyCallback)(void *, void *);
extern void *mp_lobby_reply_contexts[124];
extern LobbyCallback mp_lobby_reply_callbacks[124];

/* localdecomp:start func_U_0017E5F0 */
s32 mp_send_lobby_request_9(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x4B] = 0;
    request[0x6B] = 0;
    if (medius_initialized_us != 1) {
        return -15;
    }
    if (!medius_connection_us) {
        return -16;
    }
    mp_lobby_reply_callbacks[6] = callback;
    mp_lobby_reply_contexts[6] = context;
    return func_U_0017DFA8(1, 9, 0x6C, request) ? -5 : 0;
}
/* localdecomp:end func_U_0017E5F0 */
