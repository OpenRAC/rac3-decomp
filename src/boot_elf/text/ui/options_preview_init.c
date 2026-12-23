#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_00160c40.h"
#include "names/variants/boot_elf/text/ui/options_preview_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void *image_loader_get(s32);
extern void *image_loader_get();
extern void options_load_images();
extern void options_update_preview(void);
extern void options_handle_buttons(s32, s32);
extern void options_release_images(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B5EF0 */

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6F30 - 0x4958];
    u8 f6F30[1];
} DiscTocPreviewImages;
extern DiscTocPreviewImages disc_toc[];
extern void *options_preview_buffer_first;
extern void *options_preview_buffer_second;
extern void *menu_buffer(s32);
/* Takes menu buffers 0 and 2 and hands them, with disc data from `disc_toc`, to the first
   preview player. */
void options_load_images(void) {
    options_preview_buffer_first = menu_buffer(0);
    options_preview_buffer_second = menu_buffer(2);
    image_loader_configure(image_loader_get(0), (s32)options_preview_buffer_first, (s32)options_preview_buffer_second, disc_toc->f4954, (s32)disc_toc->f6F30);
}
/* localdecomp:end func_003B5EF0 */

/* localdecomp:start func_003B5F48 */
extern void *image_loader_get(s32);
 
/* Calls the fourth method of the first preview player, probably to shut it down. */
void options_release_images(void) {
    void *player = image_loader_get(0);
    ((void (*)(void *))(*(void ***)((u8 *)player + 0x4))[3])(player);
}
/* localdecomp:end func_003B5F48 */

/* localdecomp:start func_003B5F78 */
extern u8 options_list_rows_003B5F78[];
extern u8 options_popup_text[];
extern s32 options_selected_row_003B5F78;
extern s32 options_screen_state;
extern void level_sound_play();
extern s32 text_get();
extern void libc_sprintf();
extern s32 popup_open();
extern void popup_set_buttons();
extern s32 gui_screen_queue_next();
extern void *main_menu_screen();
extern s32 options_screen(void);
extern void gui_screen_stop(void *p);
__asm__(".extern D_001D89B8_003B5F78, 4");
__asm__(".extern D_001D89E4_003B5F78, 4");
/* Handles button presses on the options list: Cross runs the selected row's action, R1 opens the
   popup that lets the player move the picture, and Triangle goes back to the previous screen. */
void options_handle_buttons(s32 screen, s32 pressed) {
    s32 row_offset;
    s32 title;
    u8 *rows;
    if (pressed & 0x40) {
        level_sound_play(4, 0, 0);
        rows = options_list_rows_003B5F78;
        row_offset = options_selected_row_003B5F78 * 16;
        if (((s32 *)(options_list_rows_003B5F78 + row_offset))[2] != 0) {
            ((void (*)(s32, u8 *))((s32 *)(rows + row_offset))[2])(row_offset, rows);
        }
    } else if (pressed & 8) {
        libc_sprintf(options_popup_text, text_get(0xB3B));
 title = text_get(0x8DE);
 popup_open(1, title, text_get(0x8DF), options_popup_text, 0);
        popup_set_buttons(0x40, 0x10);
        options_screen_state = 5;
    }
    if (pressed & 0x10) {
        level_sound_play(4, 0, 0);
        gui_screen_queue_next(main_menu_screen());
        gui_screen_stop((void *)options_screen());
    }
}
/* localdecomp:end func_003B5F78 */

/* localdecomp:start func_003B6090 */
typedef struct { s32 a, b, c, d; } OptionRow;
extern OptionRow options_list_rows[];
extern s32 options_selected_row;
extern s32 options_preview_row;
extern s32 options_preview_delay;
extern s32 *list_widget_get(s32);
extern s32 list_widget_selected_row(s32 *);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_element_set_visible_by_id(s32 arg0, s32 arg1);
/* Tracks the selected option row and, 30 frames after it changes (at once the first time), shows
   that row's preview. */
void options_update_preview(void) {
    s32 selected = list_widget_selected_row(list_widget_get(0));
    options_selected_row = selected;
    if (selected < 0) return;
    if (options_preview_row != selected) {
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
/* localdecomp:end func_003B6090 */
