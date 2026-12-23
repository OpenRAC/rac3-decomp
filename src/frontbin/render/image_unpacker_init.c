#include "common.h"
#include "names/frontbin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern void **image_unpacker_init(void **);

extern u8 image_unpacker_vtable[];
/* localdecomp:start func_003B4658 */
extern u8 image_unpacker_vtable[];

/* Constructs an image unpacker: state 1 (idle), its vtable and no buffers. Returns it. */
void **image_unpacker_init(void **unpacker) {
    unpacker[0] = (void *)1;
    unpacker[1] = image_unpacker_vtable;
    unpacker[2] = 0;
    unpacker[3] = 0;
    unpacker[4] = 0;
    return unpacker;
}
/* localdecomp:end func_003B4658 */
