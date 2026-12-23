#include "common.h"
#include "names/us/mp_core.h"

/* Lobby request type 19, which NTSC-U has and PAL does not (no PAL function pairs with it in
 * config/us/map.tsv), written as its neighbours in src/mp_core/medius/send.c are: it sends the request
 * as it is and keeps the reply callback in slot 11. */
extern s16 medius_initialized_us;
extern void *medius_connection_us;
extern s32 func_U_0017DFA8(s32, s32, s32, void *);
typedef void (*LobbyCallback)(void *, void *);
extern void *mp_lobby_reply_contexts[124];
extern LobbyCallback mp_lobby_reply_callbacks[124];

/* localdecomp:start func_U_0017E708 */
s32 mp_send_lobby_request_19(u8 *request, LobbyCallback callback, void *context) {
    if (medius_initialized_us != 1) {
        return -15;
    }
    if (!medius_connection_us) {
        return -16;
    }
    mp_lobby_reply_callbacks[11] = callback;
    mp_lobby_reply_contexts[11] = context;
    return func_U_0017DFA8(1, 0x13, 0x46, request) ? -5 : 0;
}
/* localdecomp:end func_U_0017E708 */
