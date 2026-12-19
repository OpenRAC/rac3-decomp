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

/* localdecomp:start func_0017E920 */
s32 func_0017E920(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x4B] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[19] = callback;
    D_001EB380[19] = context;
    return func_0017DFA8(1, 0x25, 0x4C, request) ? -5 : 0;
}
/* localdecomp:end func_0017E920 */
LINKER_REMNANT("asm/mp_core/remnants", func_0017E9A0);

/* localdecomp:start func_0017E9B8 */
s32 func_0017E9B8(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[14] = callback;
    D_001EB380[14] = context;
    return func_0017DFA8(1, 0x2F, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end func_0017E9B8 */


/* localdecomp:start func_0017EA38 */
s32 func_0017EA38(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[22] = callback;
    D_001EB380[22] = context;
    return func_0017DFA8(1, 0x31, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end func_0017EA38 */

/* localdecomp:start func_0017EAB8 */
s32 func_0017EAB8(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[23] = callback;
    D_001EB380[23] = context;
    return func_0017DFA8(1, 0x33, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end func_0017EAB8 */

/* localdecomp:start func_0017EB38 */
s32 func_0017EB38(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[24] = callback;
    D_001EB380[24] = context;
    return func_0017DFA8(1, 0x35, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end func_0017EB38 */

/* localdecomp:start func_0017EBB8 */
s32 func_0017EBB8(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x4F] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[26] = callback;
    D_001EB380[26] = context;
    return func_0017DFA8(1, 0x39, 0x50, request) ? -5 : 0;
}
/* localdecomp:end func_0017EBB8 */

/* localdecomp:start func_0017EC38 */
s32 func_0017EC38(u8 *request) {
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x6F] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    return func_0017DFA8(1, 0x3B, 0x70, request) ? -5 : 0;
}
/* localdecomp:end func_0017EC38 */
LINKER_REMNANT("asm/mp_core/remnants", func_0017ECA0);

/* localdecomp:start func_0017ECA8 */
s32 func_0017ECA8(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[29] = callback;
    D_001EB380[29] = context;
    return func_0017DFA8(1, 0x3F, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end func_0017ECA8 */


/* localdecomp:start func_0017ED28 */
s32 func_0017ED28(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[30] = callback;
    D_001EB380[30] = context;
    return func_0017DFA8(1, 0x41, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end func_0017ED28 */
LINKER_REMNANT("asm/mp_core/remnants", func_0017EDA8);

/* localdecomp:start func_0017EDB0 */
s32 func_0017EDB0(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[33] = callback;
    D_001EB380[33] = context;
    return func_0017DFA8(1, 0xC0, 0x26, request) ? -5 : 0;
}
/* localdecomp:end func_0017EDB0 */


/* localdecomp:start func_0017EE30 */
s32 func_0017EE30(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[34] = callback;
    D_001EB380[34] = context;
    return func_0017DFA8(1, 0xC2, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end func_0017EE30 */

/* localdecomp:start func_0017EEB0 */
s32 func_0017EEB0(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[35] = callback;
    D_001EB380[35] = context;
    return func_0017DFA8(1, 0xC4, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end func_0017EEB0 */

/* localdecomp:start func_0017EF30 */
s32 func_0017EF30(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[36] = callback;
    D_001EB380[36] = context;
    return func_0017DFA8(1, 0x47, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end func_0017EF30 */

/* localdecomp:start func_0017EFB0 */
s32 func_0017EFB0(u8 *request) {
    request[0x10] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    return func_0017DFA8(1, 0x1, 0x118, request) ? -5 : 0;
}
/* localdecomp:end func_0017EFB0 */
