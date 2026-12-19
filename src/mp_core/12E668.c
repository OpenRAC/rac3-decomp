#include "structs/mp_callback.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern EventSlot D_001CA5C8[32];
extern EventSlot *D_0019F3B8;
extern u32 D_0019F3BC;

/* localdecomp:start func_0012E668 */
s32 func_0012E668(s32 handle) {
    EventSlot *slots;
    u32 count;

    if (handle < 0) {
        handle &= 0x7FFFFFFF;
        slots = D_001CA5C8;
        count = 32;
    } else {
        slots = D_0019F3B8;
        count = D_0019F3BC;
    }
    if ((u32)handle >= count) {
        return -105;
    }
    slots[handle].fn = 0;
    return 0;
}
/* localdecomp:end func_0012E668 */
