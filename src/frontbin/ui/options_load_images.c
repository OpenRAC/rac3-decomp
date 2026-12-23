#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/options_load_images.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 text_get();
typedef struct { s32 type; s8 pad4[8]; s32 fC; s32 f10; s32 f14; s32 f18; } ImageLoader;
extern s32 gui_screen_queue_next();
extern void *main_menu_screen();
extern void gui_screen_stop(void *p);
extern s32 options_screen(void);
extern s32 level_sound_play();
extern s32 options_preview_row;
extern void options_load_images();
extern s32 gui_element_set_visible_by_id(s32, s32);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 popup_open();
extern void popup_set_buttons();
extern void options_update_preview(void);
extern void options_handle_buttons(s32, s32);
extern s32 *list_widget_get(s32);
extern void options_release_images(void);
extern void *image_loader_get(s32 arg0);
extern s32 image_loader_configure(ImageLoader *a, s32 b, s32 c, s32 d, s32 e);
extern void *main_menu_screen();
extern void *menu_buffer(s32 i);
extern s32 options_screen(void);

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6F30 - 0x4958];
    u8 f6F30[1];
} DiscTocPreviewImages;
extern DiscTocPreviewImages disc_toc[];
extern void *options_preview_buffer_first;
extern void *options_preview_buffer_second;
/* localdecomp:start func_003B5B38 */
extern void *menu_buffer(s32);
/* Gives image loader 0 its buffers and the options screen's table of preview images. */
void options_load_images(void) {
    options_preview_buffer_first = menu_buffer(0);
    options_preview_buffer_second = menu_buffer(2);
    image_loader_configure(image_loader_get(0), (s32)options_preview_buffer_first, (s32)options_preview_buffer_second, disc_toc->f4954, (s32)disc_toc->f6F30);
}
/* localdecomp:end func_003B5B38 */

/* localdecomp:start func_003B5B90 */
extern void *image_loader_get(s32);
 
/* Calls the virtual method at vtable +0xC on image loader 0, probably to release it. */
void options_release_images(void) {
    void *loader = image_loader_get(0);
    ((void (*)(void *))(*(void ***)((u8 *)loader + 0x4))[3])(loader);
}
/* localdecomp:end func_003B5B90 */

/* localdecomp:start func_003B5BC0 */
extern u8 options_list_rows_003B5BC0[];
extern u8 options_message_buffer[];
extern s32 options_selected_row_003B5BC0;
extern s32 options_screen_state;
extern s32 level_sound_play();
extern s32 text_get();
extern s32 libc_sprintf();
extern s32 popup_open();
extern void popup_set_buttons();
extern s32 gui_screen_queue_next();
extern void *main_menu_screen();
extern s32 options_screen(void);
extern void gui_screen_stop(void *p);
__asm__(".extern D_001D89B8_003B5BC0, 4");
__asm__(".extern D_001D89E4_003B5BC0, 4");
/* Handles the options screen's buttons: cross runs the highlighted option's action, R1 starts
   moving the picture and triangle returns to the main menu. */
void options_handle_buttons(s32 screen, s32 pressed) {
    s32 entry_offset;
    s32 left_text;
    u8 *entries;
    if (pressed & 0x40) {
        level_sound_play(4, 0, 0);
        entries = options_list_rows_003B5BC0;
        entry_offset = options_selected_row_003B5BC0 * 16;
        if (((s32 *)(options_list_rows_003B5BC0 + entry_offset))[2] != 0) {
            ((void (*)(s32, u8 *))((s32 *)(entries + entry_offset))[2])(entry_offset, entries);
        }
    } else if (pressed & 8) {
        libc_sprintf(options_message_buffer, text_get(0xB3B));
 left_text = text_get(0x8DE);
 popup_open(1, left_text, text_get(0x8DF), options_message_buffer, 0);
        popup_set_buttons(0x40, 0x10);
        options_screen_state = 5;
    }
    if (pressed & 0x10) {
        level_sound_play(4, 0, 0);
        gui_screen_queue_next(main_menu_screen());
        gui_screen_stop((void *)options_screen());
    }
}
/* localdecomp:end func_003B5BC0 */

/* localdecomp:start func_003B5CD8 */
typedef struct { s32 a, b, c, d; } OptionRow;
extern OptionRow options_list_rows[];
extern s32 options_selected_row;
extern s32 options_preview_row;
extern s32 options_preview_delay;
extern s32 *list_widget_get(s32);
extern s32 list_widget_selected_row(s32 *);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_element_set_visible_by_id(s32 arg0, s32 arg1);
/* Tracks the highlighted option and, 30 frames after it changes, shows that option's preview
   image (at once the first time). */
void options_update_preview(void) {
    s32 row = list_widget_selected_row(list_widget_get(0));
    options_selected_row = row;
    if (row < 0) return;
    if (options_preview_row != row) {
        if (options_preview_row >= 0) options_preview_delay = 30;
        else options_preview_delay = 1;
    }
    if (options_preview_delay != 0) {
        if (--options_preview_delay == 0) {
            gui_sprite_set_sprite_by_id(0x1C0003, options_list_rows[options_selected_row].d);
            gui_element_set_visible_by_id(0x1C0003, 1);
        }
    }
    options_preview_row = options_selected_row;
}
/* localdecomp:end func_003B5CD8 */
