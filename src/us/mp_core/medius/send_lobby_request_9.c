#include "common.h"

/* Lobby request type 9, which NTSC-U has and PAL does not (no PAL function pairs with it in
 * config/us/map.tsv), written as its neighbours in src/mp_core/medius/send.c are: it terminates the
 * fields at +0x14, +0x25, +0x4B and +0x6B, keeps the reply callback in slot 6 and sends it. */
extern s16 D_U_001A3258;
extern void *D_U_001A325C;
extern s32 func_U_0017DFA8(s32, s32, s32, void *);
typedef void (*LobbyCallback)(void *, void *);
extern void *D_U_001EB500[124];
extern LobbyCallback D_U_001EB6F0[124];

/* localdecomp:start func_U_0017E5F0 */
s32 func_U_0017E5F0(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x4B] = 0;
    request[0x6B] = 0;
    if (D_U_001A3258 != 1) {
        return -15;
    }
    if (!D_U_001A325C) {
        return -16;
    }
    D_U_001EB6F0[6] = callback;
    D_U_001EB500[6] = context;
    return func_U_0017DFA8(1, 9, 0x6C, request) ? -5 : 0;
}
/* localdecomp:end func_U_0017E5F0 */
