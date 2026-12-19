#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00175B60(void *peer, u8 *data, s32 capacity);
extern void func_001777C0(void *peer, u8 *data, s32 size);

/* localdecomp:start func_00175E60 */
void func_00175E60(void *peer) {
    u8 data[0x7E00];
    s32 size = func_00175B60(peer, data, sizeof(data));

    if (size > 0) {
        func_001777C0(peer, data, size);
    }
}
/* localdecomp:end func_00175E60 */
