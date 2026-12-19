#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *D_001A30DC;
extern s32 func_0017DFA8(s32, s32, s32, void *);
typedef void (*LobbyCallback)(void *, void *);
extern void *D_001EB380[124];
extern LobbyCallback D_001EB570[124];
extern s16 D_001A30D8_0017E480;
typedef void (*LobbyCallback_0017DE30)(void *, void *);
extern LobbyCallback_0017DE30 D_001EB570[124];
/* --- end of declarations from other files --- */

/* localdecomp:start func_0017F070 */
s32 func_0017F070(u8 *request) {
    request[0x10] = 0;
    request[0x57] = 0;
    request[0x77] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    return func_0017DFA8(1, 0x2, 0x7C, request) ? -5 : 0;
}
/* localdecomp:end func_0017F070 */

/* localdecomp:start func_0017F0D8 */
s32 func_0017F0D8(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[37] = callback;
    D_001EB380[37] = context;
    return func_0017DFA8(1, 0x4B, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end func_0017F0D8 */

/* localdecomp:start func_0017F158 */
s32 func_0017F158(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[37] = callback;
    D_001EB380[37] = context;
    return func_0017DFA8(1, 0x4C, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end func_0017F158 */

/* localdecomp:start func_0017F1D8 */
s32 func_0017F1D8(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[38] = callback;
    D_001EB380[38] = context;
    return func_0017DFA8(1, 0x4E, 0x34, request) ? -5 : 0;
}
/* localdecomp:end func_0017F1D8 */

/* localdecomp:start func_0017F258 */
s32 func_0017F258(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[39] = callback;
    D_001EB380[39] = context;
    return func_0017DFA8(1, 0x50, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end func_0017F258 */
LINKER_REMNANT("asm/mp_core/remnants", func_0017F2D8);
