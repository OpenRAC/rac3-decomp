#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad0[0x85D];
    u8 ready;
    u8 pad85E[2];
    IncomingMessage message;
    u8 buffer[1024];
} MessageSession;

extern MessageSession D_001A5CD0;
extern void *func_0011D380(void *, const void *, u32);

/* localdecomp:start func_00197598 */
void func_00197598(IncomingMessage *message)
{
    s32 size = message->size > 0x400 ? 0x400 : message->size;

    IncomingMessage *saved = &D_001A5CD0.message;
    *saved = *message;
    func_0011D380(saved + 1, message->data, size);
    D_001A5CD0.message.data = saved + 1;
    D_001A5CD0.ready = 1;
    D_001A5CD0.buffer[0x3FF] = 0;
}
/* localdecomp:end func_00197598 */
