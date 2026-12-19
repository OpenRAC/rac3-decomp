#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u8 *func_00162610(u8 *record);

/* localdecomp:start func_00167BC8 */
s32 func_00167BC8(DmeBlock *packet, u8 **data, u32 *size) {
    if (data == 0) {
        return 1;
    }
    *data = 0;
    if (size == 0) {
        return 1;
    }
    *size = 0;
    if (packet != 0 && packet->size > 0x18) {
        *data = func_00162610((u8 *)packet) + 0x18;
        *size = packet->size - 0x1C;
    } else {
        *data = 0;
        *size = 0;
    }
    return 0;
}
/* localdecomp:end func_00167BC8 */
