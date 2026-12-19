#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00197460(void *);
/* --- end of declarations from other files --- */

typedef struct {
    u32 uid;
    void *connection;
    u32 client;
    u8 pad0C[0x168 - 0xC];
    u8 host;
    u8 changed;
    u8 pad16A[2];
    s32 hostClient;
} HostSession;

typedef struct {
    s32 oldHost;
    s32 newHost;
} HostChange;

extern HostSession D_001A5CD0;

/* localdecomp:start func_00197460 */
void func_00197460(void *event)
{
    HostChange *change = event;

    D_001A5CD0.hostClient = change->newHost;
    D_001A5CD0.host = 0;
    if (D_001A5CD0.client == change->newHost) {
        D_001A5CD0.host = 1;
    }
    D_001A5CD0.changed = 1;
}
/* localdecomp:end func_00197460 */

/* localdecomp:start func_00197498 */
s32 func_00197498(s32 type)
{
    u32 id = D_001A5CD0.uid;

    D_001A5CD0.uid = id + 1;

    return (D_001A5CD0.client << 28) | ((u32)type << 24) | id;
}
/* localdecomp:end func_00197498 */

LINKER_REMNANT("asm/mp_core/remnants", func_001974C8);
