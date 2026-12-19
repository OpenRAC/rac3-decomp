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


/* localdecomp:start func_0017FA40 */
s32 func_0017FA40(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[67] = callback;
    D_001EB380[67] = context;
    if (*(u32 *)(request + 0x1C) >= 100) {
        *(u32 *)(request + 0x1C) = 0;
    }
    return func_0017DFA8(1, 0xF1, 0x24, request) ? -5 : 0;
}
/* localdecomp:end func_0017FA40 */

LINKER_REMNANT("asm/mp_core/remnants", func_0017FAC0);

/* localdecomp:start func_0017FAC8 */
s32 func_0017FAC8(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[68] = callback;
    D_001EB380[68] = context;
    return func_0017DFA8(4, 0xB, 0x1AC, request) ? -5 : 0;
}
/* localdecomp:end func_0017FAC8 */
LINKER_REMNANT("asm/mp_core/remnants", func_0017FB40);

/* localdecomp:start func_0017FB48 */
s32 func_0017FB48(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[70] = callback;
    D_001EB380[70] = context;
    return func_0017DFA8(4, 0xD, 0x20, request) ? -5 : 0;
}
/* localdecomp:end func_0017FB48 */
LINKER_REMNANT("asm/mp_core/remnants", func_0017FBC0);
/* localdecomp:start func_0017FBC8 */
/* The four values 0017FCB0 sends back, copied as one block. */
typedef struct {
    s32 field00;
    s32 field04;
    s32 field08;
    s32 field0C;
} LobbyValues_0017FBC8;

/* The lobby update 0017FCB0 builds: the request header, terminated at 0x14,
 * then the values kept in D_00240000. */
typedef struct {
    u8 header[0x14];
    u8 end;
    u8 pad15[3];
    LobbyValues_0017FBC8 values;
    void *field28; /* a pointer here: its load need not wait for the s32 stores */
    s32 active;
} LobbyUpdate_0017FBC8;

typedef struct {
    LobbyValues_0017FBC8 values;
    s32 active;
    s32 field14;
    s32 pending;
} LobbyUpdateState_0017FBC8;

extern LobbyUpdateState_0017FBC8 D_00240000;
extern s16 D_001A30E0;
extern void *func_0011D534(void *, s32, u32);

s32 func_0017FBC8(void *request, s32 callback, s32 context) {
    LobbyUpdate_0017FBC8 *update = request;

    update->end = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[72] = (LobbyCallback)callback;
    D_001EB380[72] = (void *)context;
    D_001A30E0 = 0;
    func_0011D534(&D_00240000, 0, sizeof(D_00240000));
    D_00240000.active = update->active;
    D_00240000.field14 = (s32)update->field28;
    D_00240000.values.field00 = update->values.field00;
    D_00240000.values.field04 = update->values.field04;
    D_00240000.values.field08 = update->values.field08;
    D_00240000.values.field0C = update->values.field0C;
    D_00240000.pending = 0;
    return func_0017DFA8(4, 0x12, 0x30, update) ? -5 : 0;
}
/* localdecomp:end func_0017FBC8 */
LINKER_REMNANT("asm/mp_core/remnants", func_0017FCA8);
