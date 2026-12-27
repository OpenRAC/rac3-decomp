#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 *image_source_get();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B4738 */
extern s32 image_source_constructed;
extern s32 image_source_object;
extern u8 *image_source_object_vtable;
__asm__(".extern D_001DA124, 16");
extern u8 image_source_vtable_boot[] __attribute__((section(".sdata")));
__asm__(".extern D_001D88B8, 16");

/* Returns a static two-word object (type 1 and a vtable), constructing it on first use. */
s32 *image_source_get(void) {
    if (image_source_constructed == 0) {
        image_source_object_vtable = image_source_vtable_boot;
        image_source_object = 1;
        image_source_constructed = 1;
    }
    return &image_source_object;
}
/* localdecomp:end func_003B4738 */
