#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    s32 uid;
    void *connection;
    u8 pad08[0x120 - 8];
    s32 state;
    u8 pad124[8];
    s32 count;
    u8 pad130[0x169 - 0x130];
    u8 changed;
    u8 pad16A[0x638 - 0x16A];
    s16 mapOption;
    u8 pad63A[6];
    s32 requestedBy[8];
    u8 pad660[0x20];
    s32 updatePending;
    u8 pad684[0x7D5 - 0x684];
    u8 saved[8];
    char name[8][16];
    u8 ready;
} StartupSession;

extern StartupSession D_001A5CD0;
extern u8 D_00240580[] __attribute__((section(".sdata")));
extern struct VoiceCodec *D_00241754;
extern struct VoiceCodec *func_0019CBA8(void);
extern s32 func_00198820(s32 *);
extern s32 func_0019B7B8(void);
extern s32 func_0019BFF0(void);
extern s32 func_00198690(void);
extern s32 func_001987F0(void);

/* localdecomp:start func_00198478 */
s32 func_00198478(void)
{
    s32 i;

    D_00241754 = func_0019CBA8();
    func_00198820((s32 *)D_00240580);
    if (func_0019B7B8()) {
        return 1;
    }
    func_0019BFF0();
    D_001A5CD0.uid = 1;
    D_001A5CD0.connection = 0;
    D_001A5CD0.count = 0;
    D_001A5CD0.mapOption = 0;
    D_001A5CD0.changed = 0;
    for (i = 0; i < 8; i++) {
        D_001A5CD0.requestedBy[i] = -1;
        D_001A5CD0.saved[i] = 0;
        D_001A5CD0.name[i][0] = 0;
    }
    D_001A5CD0.updatePending = 0;
    D_001A5CD0.ready = 0;
    if (func_00198690()) {
        return 1;
    }
    D_001A5CD0.state = 4;
    if (func_001987F0()) {
        return 1;
    }
    D_001A5CD0.state = 5;
    return 0;
}
/* localdecomp:end func_00198478 */
