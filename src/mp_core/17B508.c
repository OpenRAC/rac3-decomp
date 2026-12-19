#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0017B508();
/* --- end of declarations from other files --- */

typedef struct {
    u16 first;
    u16 second;
    u16 result;
    u16 sequence;
} ReceiveStamp;
typedef struct {
    u8 pad00[0x40];
    ReceiveStamp entries[256];
} ReceiveHistory;

/* localdecomp:start func_0017B508 */
s32 func_0017B508(ReceiveHistory *history, const ReceiveStamp *stamp, s32 result) {
    ReceiveStamp *entry = &history->entries[stamp->sequence & 255];

    if (entry->sequence == stamp->sequence) {
        return entry->result;
    }
    *entry = *stamp;
    entry->result = result;
    return 0xFFFF;
}
/* localdecomp:end func_0017B508 */
TEXT_FILL(1);
