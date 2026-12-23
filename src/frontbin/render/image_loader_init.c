#include "common.h"
#include "names/frontbin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern void **image_loader_init();

extern u8 image_loader_vtable[];
/* localdecomp:start func_003B4438 */
/* Constructs an image loader: state 1 (idle), its vtable and no buffers. Returns it. */
void **image_loader_init(void **loader) {
    loader[0] = (void *)1;
    loader[1] = image_loader_vtable;
    loader[2] = 0;
    loader[3] = 0;
    loader[4] = 0;
    loader[5] = 0;
    loader[6] = 0;
    loader[7] = 0;
    return loader;
}
/* localdecomp:end func_003B4438 */
