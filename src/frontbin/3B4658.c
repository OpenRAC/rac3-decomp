#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern void **func_003B4658(void **);

extern u8 D_001D88D8[];
/* localdecomp:start func_003B4658 */
extern u8 D_001D88D8[];

/* Constructs an image unpacker: state 1 (idle), its vtable and no buffers. Returns it. */
void **func_003B4658(void **unpacker) {
    unpacker[0] = (void *)1;
    unpacker[1] = D_001D88D8;
    unpacker[2] = 0;
    unpacker[3] = 0;
    unpacker[4] = 0;
    return unpacker;
}
/* localdecomp:end func_003B4658 */
