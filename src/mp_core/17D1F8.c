#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* Terminate each request field before dispatch. The library checks
 * the lobby state and connection before recording the reply callback. */
extern s32 D_001A30D8;
extern s16 D_001A30D8_0017E480;
extern void *D_001A30DC;
extern s32 func_0017DFA8(s32, s32, s32, void *);
typedef void (*LobbyCallback)(void *, void *);
extern void *D_001EB380[124];
extern LobbyCallback D_001EB570[124];


/* localdecomp:start func_0017D1F8 */
s32 func_0017D1F8(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    request[0xF7] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[84] = callback;
    D_001EB380[84] = context;
    return func_0017DFA8(1, 0x66, 0xF8, request) ? -5 : 0;
}
/* localdecomp:end func_0017D1F8 */

/* localdecomp:start func_0017D278 */
s32 func_0017D278(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[85] = callback;
    D_001EB380[85] = context;
    return func_0017DFA8(1, 0x68, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end func_0017D278 */

/* localdecomp:start func_0017D2F8 */
s32 func_0017D2F8(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[87] = callback;
    D_001EB380[87] = context;
    return func_0017DFA8(1, 0x6C, 0x34, request) ? -5 : 0;
}
/* localdecomp:end func_0017D2F8 */

/* localdecomp:start func_0017D378 */
s32 func_0017D378(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    request[0xED] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[88] = callback;
    D_001EB380[88] = context;
    return func_0017DFA8(1, 0x6E, 0xEE, request) ? -5 : 0;
}
/* localdecomp:end func_0017D378 */

/* localdecomp:start func_0017D3F8 */
s32 func_0017D3F8(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    request[0xF3] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[89] = callback;
    D_001EB380[89] = context;
    return func_0017DFA8(1, 0x70, 0xF4, request) ? -5 : 0;
}
/* localdecomp:end func_0017D3F8 */

/* localdecomp:start func_0017D478 */
s32 func_0017D478(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[90] = callback;
    D_001EB380[90] = context;
    return func_0017DFA8(1, 0x72, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end func_0017D478 */

/* localdecomp:start func_0017D4F8 */
s32 func_0017D4F8(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    request[0xF3] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[86] = callback;
    D_001EB380[86] = context;
    return func_0017DFA8(1, 0x6A, 0xF4, request) ? -5 : 0;
}
/* localdecomp:end func_0017D4F8 */

/* localdecomp:start func_0017D578 */
s32 func_0017D578(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    request[0xF7] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[91] = callback;
    D_001EB380[91] = context;
    return func_0017DFA8(1, 0x74, 0xF8, request) ? -5 : 0;
}
/* localdecomp:end func_0017D578 */

/* localdecomp:start func_0017D5F8 */
s32 func_0017D5F8(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[92] = callback;
    D_001EB380[92] = context;
    return func_0017DFA8(1, 0x76, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end func_0017D5F8 */

/* localdecomp:start func_0017D678 */
s32 func_0017D678(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[97] = callback;
    D_001EB380[97] = context;
    return func_0017DFA8(1, 0x82, 0x3C, request) ? -5 : 0;
}
/* localdecomp:end func_0017D678 */

/* localdecomp:start func_0017D6F8 */
s32 func_0017D6F8(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[96] = callback;
    D_001EB380[96] = context;
    return func_0017DFA8(1, 0x7C, 0x30, request) ? -5 : 0;
}
/* localdecomp:end func_0017D6F8 */
LINKER_REMNANT("asm/mp_core/remnants", func_0017D778);

/* localdecomp:start func_0017D780 */
s32 func_0017D780(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[94] = callback;
    D_001EB380[94] = context;
    return func_0017DFA8(1, 0x7E, 0x30, request) ? -5 : 0;
}
/* localdecomp:end func_0017D780 */


/* localdecomp:start func_0017D800 */
s32 func_0017D800(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[95] = callback;
    D_001EB380[95] = context;
    return func_0017DFA8(1, 0x78, 0x38, request) ? -5 : 0;
}
/* localdecomp:end func_0017D800 */

/* localdecomp:start func_0017D880 */
s32 func_0017D880(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x12B] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[98] = callback;
    D_001EB380[98] = context;
    return func_0017DFA8(1, 0x84, 0x12C, request) ? -5 : 0;
}
/* localdecomp:end func_0017D880 */
LINKER_REMNANT("asm/mp_core/remnants", func_0017D900);

/* localdecomp:start func_0017D908 */
s32 func_0017D908(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[100] = callback;
    D_001EB380[100] = context;
    if (*(u32 *)(request + 0x18) >= 100) {
        *(u32 *)(request + 0x18) = 0;
    }
    return func_0017DFA8(1, 0xD2, 0x28, request) ? -5 : 0;
}
/* localdecomp:end func_0017D908 */

LINKER_REMNANT("asm/mp_core/remnants", func_0017D988);

/* localdecomp:start func_0017D990 */
s32 func_0017D990(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    if (D_001A30D8 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[102] = callback;
    D_001EB380[102] = context;
    if (*(u32 *)(request + 0x1C) >= 100) {
        *(u32 *)(request + 0x1C) = 0;
    }
    return func_0017DFA8(1, 0xDA, 0x24, request) ? -5 : 0;
}
/* localdecomp:end func_0017D990 */

LINKER_REMNANT("asm/mp_core/remnants", func_0017DA10);
