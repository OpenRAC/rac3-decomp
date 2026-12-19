#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016C6C8(void *);
/* --- end of declarations from other files --- */

extern s32 func_00151E40(s32, u8 *);
extern s32 func_0016CA28(void *, s32, s32, const void *, u32, s32);

/* localdecomp:start func_0016C6C8 */
s32 func_0016C6C8(void *handle) {
    u8 key[64];

    func_00151E40(0, key);
    return func_0016CA28(handle, 18, 0xFFFF, key, sizeof(key), 1);
}
/* localdecomp:end func_0016C6C8 */
