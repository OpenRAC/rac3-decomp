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

/* localdecomp:start func_0017E310 */
s32 func_0017E310(u8 *request) {
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    request[0x10] = 0;
    return func_0017DFA8(1, 0x49, 0x18, request) ? -5 : 0;
}
/* localdecomp:end func_0017E310 */


/* localdecomp:start func_0017E370 */
s32 func_0017E370(u8 *request, LobbyCallback callback, void *context) {
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    request[0x14] = 0;
    D_001EB570[1] = callback;
    D_001EB380[1] = context;
    return func_0017DFA8(1, 0x3, 0x1C, request) ? -5 : 0;
}
/* localdecomp:end func_0017E370 */


/* localdecomp:start func_0017E3E8 */
s32 func_0017E3E8(s8 *request, LobbyCallback callback, void *context) {
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    if (!request || !request[0x15]) {
        return -19;
    }
    request[0x25] = 0;
    request[0x14] = 0;
    D_001EB570[2] = callback;
    D_001EB380[2] = context;
    return func_0017DFA8(1, 0x5, 0x26, request) ? -5 : 0;
}
/* localdecomp:end func_0017E3E8 */
