#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/icon_source_set.h"
#include "structs/boot_elf_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 *icon_source_get();
extern void *image_loader_get(s32);
/* --- end of declarations from other files --- */

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ void *unk_1C;
} IconSourceSetVtable;


/* localdecomp:start func_003B4610 */
/* Calls the method of the object's vtable with `a` and 0. */
void func_003B4610(struct IconSourceSetObject *object, s32 a) {
    IconSourceSetVtable *vtable = object->unk_04;
    ((void (*)(void *, s32, s32))vtable->unk_1C)(object, a, 0);
}
/* localdecomp:end func_003B4610 */

/* localdecomp:start func_003B4638 */
extern s32 hud_get_texture(s32, s32);
/* Looks up entry (key, n) with `hud_get_texture`, stores it at +8 and returns whether it was found. */
s32 icon_source_set(struct IconSourceSetObject *object, s32 key, s32 n) {
    s32 entry = hud_get_texture(key, n);
    object->texture = entry;
    return entry != 0;
}
/* localdecomp:end func_003B4638 */

/* localdecomp:start func_003B4670 */
/* Returns the word at +8 of the object, the entry stored by `icon_source_set`. */
s32 icon_source_texture(struct IconSourceSetObject *object) {
    return object->texture;
}
/* localdecomp:end func_003B4670 */

extern s32 icon_source_object_built;
extern s32 icon_source_object;
/* localdecomp:start func_003B4678 */
extern u8 *icon_source_object_vtable;
__asm__(".extern D_001DA10C_003B4678, 16");
extern s32 icon_source_object_entry;
__asm__(".extern D_001DA110_003B4678, 16");
extern u8 icon_source_vtable[] __attribute__((section(".sdata")));
__asm__(".extern D_001D8918_003B4678, 16");
/* Returns a static three-word object (type 1, a vtable and 0), constructing it on first use. */
s32 *icon_source_get(void) {
    if (!icon_source_object_built) {
        icon_source_object_vtable = icon_source_vtable;
        icon_source_object = 1;
        icon_source_object_built = 1;
        icon_source_object_entry = 0;
    }
    return &icon_source_object;
}
/* localdecomp:end func_003B4678 */

/* localdecomp:start func_003B46B0 */
extern void **image_loader_init();
extern s32 file_loaders_constructed;
extern u8 static_file_loaders[];
/* Returns file loader `index` of four static ones, constructing them all on first use. */
void *image_loader_get(s32 index) {
    s32 i; u8 *loader;
    if (file_loaders_constructed == 0) {
        loader = static_file_loaders;
        i = 3;
        do { image_loader_init(loader); i--; loader += 0x20; } while (i != -1);
        file_loaders_constructed = 1;
    }
    return (index << 5) + static_file_loaders;
}
/* localdecomp:end func_003B46B0 */
