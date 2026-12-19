#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_001966E8(void *, void *);
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad0[0x60C];
    u8 pending;
    u8 pad60D[3];
    s32 status;
} StatsSession;

typedef struct {
    u8 pad0[0x18];
    s32 status;
} StatsResponse;

extern StatsSession D_001A5CD0;

/* localdecomp:start func_001966E8 */
void func_001966E8(void *response, void *context)
{
    StatsResponse *reply = response;

    D_001A5CD0.pending = 0;
    D_001A5CD0.status = reply->status;
}
/* localdecomp:end func_001966E8 */
