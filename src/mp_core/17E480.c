#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* Terminate each request field before dispatch. The library checks
 * the lobby state and connection before recording the reply callback. */
extern s16 D_001A30D8_0017E480;
extern void *D_001A30DC;
extern s32 func_0017DFA8(s32, s32, s32, void *);
typedef void (*LobbyCallback)(void *, void *);
extern void *D_001EB380[124];
extern LobbyCallback D_001EB570[124];


/* localdecomp:start func_0017E480 */
s32 func_0017E480(u8 *request) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    return func_0017DFA8(4, 0xA, 0x50, request) ? -5 : 0;
}
/* localdecomp:end func_0017E480 */

/* localdecomp:start func_0017E4E0 */
s32 func_0017E4E0(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x45] = 0;
    request[0x65] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[4] = callback;
    D_001EB380[4] = context;
    return func_0017DFA8(1, 0x7, 0x66, request) ? -5 : 0;
}
/* localdecomp:end func_0017E4E0 */

/* localdecomp:start func_0017E568 */
s32 func_0017E568(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[5] = callback;
    D_001EB380[5] = context;
    return func_0017DFA8(1, 0x15, 0x26, request) ? -5 : 0;
}
/* localdecomp:end func_0017E568 */
LINKER_REMNANT("asm/mp_core/remnants", func_0017E5E8);

/* localdecomp:start func_0017E600 */
s32 func_0017E600(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x125] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[9] = callback;
    D_001EB380[9] = context;
    return func_0017DFA8(1, 0x11, 0x126, request) ? -5 : 0;
}
/* localdecomp:end func_0017E600 */
LINKER_REMNANT("asm/mp_core/remnants", func_0017E680);

/* localdecomp:start func_0017E698 */
s32 func_0017E698(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x77] = 0;
    request[0x97] = 0;
    request[0xB7] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[15] = callback;
    D_001EB380[15] = context;
    return func_0017DFA8(1, 0xF4, 0xD4, request) ? -5 : 0;
}
/* localdecomp:end func_0017E698 */


/* localdecomp:start func_0017E720 */
s32 func_0017E720(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x6B] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[51] = callback;
    D_001EB380[51] = context;
    return func_0017DFA8(1, 0x98, 0x6C, request) ? -5 : 0;
}
/* localdecomp:end func_0017E720 */

/* localdecomp:start func_0017E7A0 */
s32 func_0017E7A0(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x6F] = 0;
    request[0x8F] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[17] = callback;
    D_001EB380[17] = context;
    return func_0017DFA8(4, 0x14, 0xA4, request) ? -5 : 0;
}
/* localdecomp:end func_0017E7A0 */
