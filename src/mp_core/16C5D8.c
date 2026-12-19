#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016C5D8(u32);
/* --- end of declarations from other files --- */

extern void **D_001A2AB0;
extern u32 D_001A2AAC;
extern s32 func_0016C530(void *);

/* localdecomp:start func_0016C5D8 */
s32 func_0016C5D8(u32 index) {
    if (!D_001A2AB0) {
        return 0;
    }
    if (index >= D_001A2AAC) {
        return 0;
    }
    return func_0016C530(D_001A2AB0[index]);
}
/* localdecomp:end func_0016C5D8 */
