#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0017FCB0(void *);
extern void func_0017FCB0();
/* --- end of declarations from other files --- */

typedef struct {
    s32 field00;
    s32 field04;
    s32 field08;
    s32 field0C;
    s32 active;
    s32 field14;
    s32 pending;
} LobbyUpdateState;
typedef struct {
    u8 header[0x18];
    s32 field18;
    s32 field1C;
    s32 field20;
    s32 field24;
    s32 field28;
    s32 field2C;
} LobbyUpdate;
extern LobbyUpdateState D_00240000;
extern char D_001A30E8[17];
extern s32 D_001EB690;
extern s32 D_001EB4A0;
extern void *func_0011D534(void *, s32, u32);
extern s32 func_0017F2E0(char *, s32, char *);
extern s32 func_0017FBC8(void *, s32, s32);

/* localdecomp:start func_0017FCB0 */
void func_0017FCB0(void *connection) {
    LobbyUpdate message;
    LobbyUpdateState *state = &D_00240000;

    if (!state->active) {
        return;
    }

    func_0011D534(&message, 0, sizeof(message));
    func_0017F2E0(D_001A30E8, 0x8D, (char *)&message);
    message.field2C = state->active;
    message.field18 = state->field00;
    message.field1C = state->field04;
    message.field20 = state->field08;
    message.field24 = state->field0C;
    message.field28 = state->field14;
    state->pending = 1;
    func_0017FBC8(&message, D_001EB690, D_001EB4A0);
}
/* localdecomp:end func_0017FCB0 */
