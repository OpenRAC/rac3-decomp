#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00196E38(void *, void *);
/* --- end of declarations from other files --- */

typedef struct {
    s32 values[100];
} LadderStats;

typedef struct {
    u8 pad0[0x614];
    u8 pending;
    u8 pad615[3];
    LadderStats *destination;
    s32 status;
} LadderSession;

typedef struct {
    u8 pad0[0x18];
    s32 status;
    s32 field1C;
    LadderStats stats;
} LadderReply;

extern LadderSession D_001A5CD0;

/* localdecomp:start func_00196E38 */
void func_00196E38(void *response, void *context)
{
    LadderReply *reply = response;

    D_001A5CD0.pending = 0;
    *D_001A5CD0.destination = reply->stats;
    D_001A5CD0.status = reply->status;
}
/* localdecomp:end func_00196E38 */
