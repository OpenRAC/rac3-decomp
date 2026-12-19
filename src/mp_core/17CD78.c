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


/* localdecomp:start func_0017CD78 */
s32 func_0017CD78(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x4B] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[74] = callback;
    D_001EB380[74] = context;
    return func_0017DFA8(1, 0x54, 0x4C, request) ? -5 : 0;
}
/* localdecomp:end func_0017CD78 */

/* localdecomp:start func_0017CDF8 */
s32 func_0017CDF8(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[75] = callback;
    D_001EB380[75] = context;
    return func_0017DFA8(1, 0x56, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end func_0017CDF8 */

/* localdecomp:start func_0017CE78 */
s32 func_0017CE78(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x4B] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[77] = callback;
    D_001EB380[77] = context;
    return func_0017DFA8(1, 0x5A, 0x4C, request) ? -5 : 0;
}
/* localdecomp:end func_0017CE78 */

/* localdecomp:start func_0017CEF8 */
s32 func_0017CEF8(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[76] = callback;
    D_001EB380[76] = context;
    return func_0017DFA8(1, 0x58, 0x30, request) ? -5 : 0;
}
/* localdecomp:end func_0017CEF8 */

/* localdecomp:start func_0017CF78 */
s32 func_0017CF78(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x4B] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[78] = callback;
    D_001EB380[78] = context;
    return func_0017DFA8(1, 0x5C, 0x4C, request) ? -5 : 0;
}
/* localdecomp:end func_0017CF78 */

/* localdecomp:start func_0017CFF8 */
s32 func_0017CFF8(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[80] = callback;
    D_001EB380[80] = context;
    return func_0017DFA8(1, 0x60, 0x30, request) ? -5 : 0;
}
/* localdecomp:end func_0017CFF8 */

/* localdecomp:start func_0017D078 */
s32 func_0017D078(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    request[0xF3] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[81] = callback;
    D_001EB380[81] = context;
    return func_0017DFA8(1, 0x62, 0xF4, request) ? -5 : 0;
}
/* localdecomp:end func_0017D078 */

/* localdecomp:start func_0017D0F8 */
s32 func_0017D0F8(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[82] = callback;
    D_001EB380[82] = context;
    return func_0017DFA8(1, 0x64, 0x30, request) ? -5 : 0;
}
/* localdecomp:end func_0017D0F8 */

/* localdecomp:start func_0017D178 */
s32 func_0017D178(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[83] = callback;
    D_001EB380[83] = context;
    return func_0017DFA8(1, 0x7A, 0x30, request) ? -5 : 0;
}
/* localdecomp:end func_0017D178 */
