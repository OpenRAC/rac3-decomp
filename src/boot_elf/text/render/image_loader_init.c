#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void **image_loader_init();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B47F0 */
/* the copy of func_003B4438 */
extern u8 image_loader_vtable_003B47F0[] __asm__("D_001D88F8");
/* Constructor of a file loader object: type 1, its vtable and six zeroed words. Returns the
   object. */
void **image_loader_init(void **loader) {
    loader[0] = (void *)1;
    loader[1] = image_loader_vtable_003B47F0;
    loader[2] = 0;
    loader[3] = 0;
    loader[4] = 0;
    loader[5] = 0;
    loader[6] = 0;
    loader[7] = 0;
    return loader;
}
/* localdecomp:end func_003B47F0 */

extern u8 image_loader_vtable[];
