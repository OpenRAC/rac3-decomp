#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016E588(u32 size);
/* --- end of declarations from other files --- */

extern void *D_001A2AB4;
extern u32 D_001A2AB8;
extern s32 func_00152150(void *, unsigned long);
extern s32 func_001521C0(void *);

/* localdecomp:start func_0016E588 */
s32 func_0016E588(u32 size) {
    if (!size) {
        return 2;
    }
    if (D_001A2AB8 < size) {
        void **buffer = &D_001A2AB4;
        if (*buffer) {
            func_001521C0(buffer);
        }
        if (func_00152150(buffer, (unsigned long)size)) {
            return 8;
        }
        D_001A2AB8 = size;
    }
    return 0;
}
/* localdecomp:end func_0016E588 */
