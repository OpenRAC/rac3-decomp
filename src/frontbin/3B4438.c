#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern void **func_003B4438();

extern u8 D_001D88F8[];
/* localdecomp:start func_003B4438 */
/* Constructs an image loader: state 1 (idle), its vtable and no buffers. Returns it. */
void **func_003B4438(void **loader) {
    loader[0] = (void *)1;
    loader[1] = D_001D88F8;
    loader[2] = 0;
    loader[3] = 0;
    loader[4] = 0;
    loader[5] = 0;
    loader[6] = 0;
    loader[7] = 0;
    return loader;
}
/* localdecomp:end func_003B4438 */
