#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *func_0016C630(u32);
/* --- end of declarations from other files --- */

extern void **D_001A2AB0;
extern u32 D_001A2AAC;

/* localdecomp:start func_0016C630 */
void *func_0016C630(u32 slot) {
    if (!D_001A2AB0) {
        return 0;
    }
    if (slot >= D_001A2AAC) {
        return 0;
    }
    return D_001A2AB0[slot];
}
/* localdecomp:end func_0016C630 */
