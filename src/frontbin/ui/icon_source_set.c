#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/icon_source_set.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void *image_loader_get(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 *icon_source_get();

/* localdecomp:start func_003B4258 */
/* Calls the source object's virtual method at vtable +0x1C with arg and 0. */
void func_003B4258(void *source, s32 arg) {
    void *vtable = *(void **)((u8 *)source + 0x4);
    ((void (*)(void *, s32, s32))*(void **)((u8 *)vtable + 0x1C))(source, arg, 0);
}
/* localdecomp:end func_003B4258 */

/* localdecomp:start func_003B4280 */
extern s32 hud_get_texture(s32, s32);
/* Looks up a frame of a HUD icon and keeps its texture index in the image source. Returns
   whether it was found. */
s32 icon_source_set(u8 *source, s32 icon_id, s32 frame) {
    s32 texture = hud_get_texture(icon_id, frame);
    *(s32 *)(source + 8) = texture;
    return texture != 0;
}
/* localdecomp:end func_003B4280 */

/* localdecomp:start func_003B42B8 */
/* Returns the texture index held by an icon image source. */
s32 icon_source_texture(void *source) {
    return *(s32 *)((u8 *)source + 0x8);
}
/* localdecomp:end func_003B42B8 */

extern s32 icon_source_constructed;
extern s32 icon_source_object;
extern u8 *icon_source_object_vtable[];
extern s32 icon_source_object_texture[];
extern u8 icon_source_vtable[];
/* localdecomp:start func_003B42C0 */
extern s32 icon_source_constructed;
extern s32 icon_source_object;
extern u8 *icon_source_object_vtable_003B42C0;
__asm__(".extern D_001DA10C_003B42C0, 16");
extern s32 icon_source_object_texture_003B42C0;
__asm__(".extern D_001DA110_003B42C0, 16");
extern u8 icon_source_vtable_003B42C0[] __attribute__((section(".sdata")));
__asm__(".extern D_001D8918_003B42C0, 16");
/* Returns the single icon image source, setting it up on first use. */
s32 *icon_source_get(void) {
    if (!icon_source_constructed) {
        icon_source_object_vtable_003B42C0 = icon_source_vtable_003B42C0;
        icon_source_object = 1;
        icon_source_constructed = 1;
        icon_source_object_texture_003B42C0 = 0;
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
