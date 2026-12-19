#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* Terminate each request field before dispatch. The library checks
 * the lobby state and connection before recording the reply callback. */
extern s32 D_001A30D8;
extern void *D_001A30DC;
extern s32 func_0017DFA8(s32, s32, s32, void *);
typedef void (*LobbyCallback)(void *, void *);
extern void *D_001EB380[124];
extern LobbyCallback D_001EB570[124];
extern s32 D_0023FFF0;
extern s32 D_0023FFF4;


/* localdecomp:start func_0017FD50 */
s32 func_0017FD50(u8 *request, LobbyCallback callback, void *context) {
    request[0x1D4] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[103] = callback;
    D_001EB380[103] = context;
    return func_0017DFA8(1, 0xA5, 0x1D8, request) ? -5 : 0;
}
/* localdecomp:end func_0017FD50 */
/* localdecomp:start func_0017FDC8 */
s32 func_0017FDC8(u8 *request, LobbyCallback callback, void *context) {
    request[0xC8] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_0023FFF0 = *(s32 *)(request + 0xAC);
    D_001EB570[104] = callback;
    D_001EB380[104] = context;
    D_0023FFF4 = *(s32 *)(request + 0xB0);
    return func_0017DFA8(1, 0xA7, 0xCC, request) ? -5 : 0;
}
/* localdecomp:end func_0017FDC8 */

/* localdecomp:start func_0017FE58 */
s32 func_0017FE58(u8 *request, LobbyCallback callback, void *context) {
    request[0xC0] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[105] = callback;
    D_001EB380[105] = context;
    return func_0017DFA8(1, 0xAA, 0xC4, request) ? -5 : 0;
}
/* localdecomp:end func_0017FE58 */

/* localdecomp:start func_0017FED0 */
s32 func_0017FED0(u8 *request, LobbyCallback callback, void *context) {
    request[0xC0] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[106] = callback;
    D_001EB380[106] = context;
    return func_0017DFA8(1, 0xAC, 0xC4, request) ? -5 : 0;
}
/* localdecomp:end func_0017FED0 */
LINKER_REMNANT("asm/mp_core/remnants", func_0017FF48);
