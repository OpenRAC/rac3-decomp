#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016C068(void);
/* --- end of declarations from other files --- */

extern AddressState D_001D7E08;
extern AddressOps *D_001A1B6C;
extern s32 func_0016E578(s32);

/* localdecomp:start func_0016C068 */
s32 func_0016C068(void) {
    s32 pending;
    void *data;
    s32 size;
    s32 result;

    size = 0;
    pending = 0;
    if (!D_001D7E08.active) {
        return 5;
    }

    do {
        result = func_0016E578(D_001A1B6C->receiveEvent(D_001D7E08.handle, &pending, &data, &size));
        if (result != 0) {
            return result;
        }
        if (pending) {
            if (D_001D7E08.callback)
                D_001D7E08.callback(data, size);
        }
    } while (pending);

    return 0;
}
/* localdecomp:end func_0016C068 */
