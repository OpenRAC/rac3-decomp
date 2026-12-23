#include "common.h"

/* Lobby request type 19, which NTSC-U has and PAL does not (no PAL function pairs with it in
 * config/us/map.tsv), written as its neighbours in src/mp_core/medius/send.c are: it sends the request
 * as it is and keeps the reply callback in slot 11. */
extern s16 D_U_001A3258;
extern void *D_U_001A325C;
extern s32 func_U_0017DFA8(s32, s32, s32, void *);
typedef void (*LobbyCallback)(void *, void *);
extern void *D_U_001EB500[124];
extern LobbyCallback D_U_001EB6F0[124];

/* localdecomp:start func_U_0017E708 */
s32 func_U_0017E708(u8 *request, LobbyCallback callback, void *context) {
    if (D_U_001A3258 != 1) {
        return -15;
    }
    if (!D_U_001A325C) {
        return -16;
    }
    D_U_001EB6F0[11] = callback;
    D_U_001EB500[11] = context;
    return func_U_0017DFA8(1, 0x13, 0x46, request) ? -5 : 0;
}
/* localdecomp:end func_U_0017E708 */
