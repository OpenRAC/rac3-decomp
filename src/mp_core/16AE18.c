#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016AE18();
/* --- end of declarations from other files --- */

extern AddressState D_001D7E08;
extern AddressOps *D_001A1B6C;
extern s32 func_0016A6F8(void);
extern void func_0016A738(void);
extern s32 func_0016E578(s32);

/* localdecomp:start func_0016AE18 */
s32 func_0016AE18(s32 *out, u32 data, s32 size) {
    s32 result;

    result = func_0016A6F8();
    if (result != 0) {
        return result;
    }

    *out = 0;
    if (D_001D7E08.active != 0) {
        result = func_0016E578(D_001A1B6C->invoke(D_001D7E08.handle, out, data, size));
    } else {
        result = 5;
    }

    func_0016A738();
    return result;
}
/* localdecomp:end func_0016AE18 */
