#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016E1E0(void *context, u8 *buffer, u32 remaining, u32 timeout);
/* --- end of declarations from other files --- */

extern s32 func_001532B0(DmeTime *);
extern s32 func_001532E0(DmeTime *, u32 *);
extern s32 func_0016E910(void *, u8 *, u32, u32 *);

/* localdecomp:start func_0016E1E0 */
s32 func_0016E1E0(void *context, u8 *buffer, u32 remaining, u32 timeout) {
    DmeTime timer;
    u32 count;
    u32 elapsed;
    s32 result;

    elapsed = 0;
    count = 0;
    func_001532B0(&timer);
    for (;;) {
        result = func_0016E910(context, buffer, remaining, &count);
        if (result != 0) {
            return result;
        }
        remaining -= count;
        buffer += count;
        func_001532E0(&timer, &elapsed);
        if (timeout < elapsed) {
            return 13;
        }
        if (remaining == 0)
            break;
    }
    return 0;
}
/* localdecomp:end func_0016E1E0 */
