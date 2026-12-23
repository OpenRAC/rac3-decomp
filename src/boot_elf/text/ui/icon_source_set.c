#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/icon_source_set.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 *icon_source_get();
extern void *image_loader_get(s32);
extern void *image_loader_get();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B4610 */
/* Calls the method at +0x1C of the object's vtable with `a` and 0. */
void func_003B4610(void *object, s32 a) {
    void *vtable = *(void **)((u8 *)object + 0x4);
    ((void (*)(void *, s32, s32))*(void **)((u8 *)vtable + 0x1C))(object, a, 0);
}
/* localdecomp:end func_003B4610 */

/* localdecomp:start func_003B4638 */
extern s32 hud_get_texture(s32, s32);
/* Looks up entry (key, n) with `hud_get_texture`, stores it at +8 and returns whether it was found. */
s32 icon_source_set(u8 *object, s32 key, s32 n) {
    s32 entry = hud_get_texture(key, n);
    *(s32 *)(object + 8) = entry;
    return entry != 0;
}
/* localdecomp:end func_003B4638 */

/* localdecomp:start func_003B4670 */
/* Returns the word at +8 of the object, the entry stored by `icon_source_set`. */
s32 icon_source_texture(void *object) {
    return *(s32 *)((u8 *)object + 0x8);
}
/* localdecomp:end func_003B4670 */

extern s32 icon_source_object_built;
extern s32 icon_source_object;
extern u8 *icon_source_object_vtable[];
extern s32 icon_source_object_entry[];
extern u8 icon_source_vtable[];
/* localdecomp:start func_003B4678 */
extern s32 icon_source_object_built;
extern s32 icon_source_object;
extern u8 *icon_source_object_vtable_003B4678;
__asm__(".extern D_001DA10C_003B4678, 16");
extern s32 icon_source_object_entry_003B4678;
__asm__(".extern D_001DA110_003B4678, 16");
extern u8 icon_source_vtable_003B4678[] __attribute__((section(".sdata")));
__asm__(".extern D_001D8918_003B4678, 16");
/* Returns a static three-word object (type 1, a vtable and 0), constructing it on first use. */
s32 *icon_source_get(void) {
    if (!icon_source_object_built) {
        icon_source_object_vtable_003B4678 = icon_source_vtable_003B4678;
        icon_source_object = 1;
        icon_source_object_built = 1;
        icon_source_object_entry_003B4678 = 0;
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
