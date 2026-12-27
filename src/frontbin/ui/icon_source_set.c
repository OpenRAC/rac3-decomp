#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/icon_source_set.h"
#include "structs/boot_elf_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *image_loader_get(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern s32 *icon_source_get();

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ void *unk_1C;
} IconSourceSetVtableView;


/* localdecomp:start func_003B4258 */
/* Calls the source object's virtual method at vtable +0x1C with arg and 0. */
void func_003B4258(struct IconSourceSetObject *source, s32 arg) {
    IconSourceSetVtableView *vtable = source->unk_04;
    ((void (*)(void *, s32, s32))vtable->unk_1C)(source, arg, 0);
}
/* localdecomp:end func_003B4258 */

/* localdecomp:start func_003B4280 */
extern s32 hud_get_texture(s32, s32);
/* Looks up a frame of a HUD icon and keeps its texture index in the image source. Returns
   whether it was found. */
s32 icon_source_set(struct IconSourceSetObject *source, s32 icon_id, s32 frame) {
    s32 texture = hud_get_texture(icon_id, frame);
    source->texture = texture;
    return texture != 0;
}
/* localdecomp:end func_003B4280 */

/* localdecomp:start func_003B42B8 */
/* Returns the texture index held by an icon image source. */
s32 icon_source_texture(struct IconSourceSetObject *source) {
    return source->texture;
}
/* localdecomp:end func_003B42B8 */

extern s32 icon_source_constructed;
extern s32 icon_source_object;
/* localdecomp:start func_003B42C0 */
extern u8 *icon_source_object_vtable;
__asm__(".extern D_001DA10C_003B42C0, 16");
extern s32 icon_source_object_texture;
__asm__(".extern D_001DA110_003B42C0, 16");
extern u8 icon_source_vtable[] __attribute__((section(".sdata")));
__asm__(".extern D_001D8918_003B42C0, 16");
/* Returns the single icon image source, setting it up on first use. */
s32 *icon_source_get(void) {
    if (!icon_source_constructed) {
        icon_source_object_vtable = icon_source_vtable;
        icon_source_object = 1;
        icon_source_constructed = 1;
        icon_source_object_texture = 0;
    }
    return &icon_source_object;
}
/* localdecomp:end func_003B42C0 */

/* localdecomp:start func_003B42F8 */
extern void **image_loader_init();
extern s32 file_loaders_constructed;
extern u8 static_file_loaders[];
/* Returns image loader index (of four), constructing them all on first use. */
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
/* localdecomp:end func_003B42F8 */
