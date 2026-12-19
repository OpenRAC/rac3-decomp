#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u8 *func_00162610(u8 *record);

/* localdecomp:start func_00167AF0 */
s32 func_00167AF0(DmeBlock *buf, u32 *out) {
    u8 *data;
    if (buf && buf->size >= 25) {
        data = func_00162610((u8 *)buf);
        __builtin_memcpy((u8 *)out, data + buf->size - 4, 4);
    } else {
        *out = 0;
    }
    return 0;
}
/* localdecomp:end func_00167AF0 */
