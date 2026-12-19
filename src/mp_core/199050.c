#include "structs/mp_net.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_001990D8(void);
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

typedef struct {
    s32 client;
    void *player;
    u8 pad08[0x1a0 - 8];
    s16 field1a0;
    s16 field1a2;
    s16 field1a4;
    s16 field1a6;
    u8 pad1a8[0xc70 - 0x1a8];
} NetworkPlayer;

extern NetworkPlayer D_0022F3D0[8];
extern s32 D_00241644;
extern s32 func_00197548(void);
extern void *func_0011D534(void *dst, s32 fill, u32 size);
extern MpNetworkState D_001A5CD0;
extern MpGameSettings D_002359E0;
extern MpGameSettings *D_00241640;

/* localdecomp:start func_00199050 */
void func_00199050(void) {
    s32 i;

    if (!func_00197548()) {
        D_00241640 = 0;
        D_001A5CD0.offline = 0;
    }
    func_0011D534(&D_002359E0, 0, sizeof(D_002359E0));
    for (i = 7; i >= 0; i--) {
        D_0022F3D0[i].player = 0;
    }
    D_00241644 = 0;
    D_001A5CD0.field488 = 0;
    D_001A5CD0.field480 = 0;
    D_001A5CD0.fieldbd = 0;
    D_001A5CD0.field63c = 0;
}
/* localdecomp:end func_00199050 */

extern s32 func_00197520(void);
extern s32 D_002412DC;
extern s32 D_001A5CE4[];

/* localdecomp:start func_001990D8 */
void func_001990D8(void) {
    s32 i;

    D_00241644 = 0;
    for (i = 0; i < 8; i++) {
        NetworkPlayer *player = &D_0022F3D0[i];

        if (!func_00197548() || player->client != func_00197520()) {
            func_0011D534(player, 0, sizeof(*player));
            player->client = -1;
            player->field1a0 = 0;
            player->field1a2 = 0;
            player->field1a6 = 0;
            player->player = 0;
        }
    }
    if (D_002412DC != 39) {
        D_001A5CE4[0] = D_002412DC;
    }
}
/* localdecomp:end func_001990D8 */
