#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00195F98(s32 *);
/* --- end of declarations from other files --- */

typedef struct {
    s32 uid;
    void *connection;
    s32 client;
    u8 pad0C[0x120 - 0xC];
    s32 state;
    u8 pad124[8];
    s32 count;
    u8 pad130[0x148 - 0x130];
    s32 clients[8];
    u8 pad168[0x6AD - 0x168];
    u8 indices[8];
} JoinSession;

extern JoinSession D_001A5CD0;
extern s32 func_0014AF70(s32 *, void *);

/* localdecomp:start func_00195F98 */
void func_00195F98(s32 *status)
{
    if (!status || *status) {
        D_001A5CD0.state = 11;
        return;
    }
    if (func_0014AF70(&D_001A5CD0.client, D_001A5CD0.connection)) {
        D_001A5CD0.state = 11;
        return;
    }
    D_001A5CD0.state = 10;
    D_001A5CD0.clients[D_001A5CD0.count] = D_001A5CD0.client;
    D_001A5CD0.indices[D_001A5CD0.client] = D_001A5CD0.count;
    D_001A5CD0.count++;
}
/* localdecomp:end func_00195F98 */
