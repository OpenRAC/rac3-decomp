#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/options_load_images.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern s32 text_get();
typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ s8 pad4[8];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
} ImageLoader;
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
extern void *menu_buffer(s32 i);

extern DiscTocPreviewImages disc_toc[];
extern void *options_preview_buffer_first;
extern void *options_preview_buffer_second;
/* localdecomp:start func_003B5B38 */
extern void *menu_buffer(s32);
/* Gives image loader 0 its buffers and the options screen's table of preview images. */
void options_load_images(void) {
    options_preview_buffer_first = menu_buffer(0);
    options_preview_buffer_second = menu_buffer(2);
    image_loader_configure(image_loader_get(0), (s32)options_preview_buffer_first, (s32)options_preview_buffer_second, disc_toc->unk_4954, (s32)disc_toc->unk_6F30);
}
/* localdecomp:end func_003B5B38 */

/* localdecomp:start func_003B5B90 */
extern void *image_loader_get(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ void **unk_04;
} OptionsLoadImagesLoader;

 
/* Calls the virtual method at vtable +0xC on image loader 0, probably to release it. */
void options_release_images(void) {
    OptionsLoadImagesLoader *loader = image_loader_get(0);
    ((void (*)(void *))(loader->unk_04)[3])(loader);
}
/* localdecomp:end func_003B5B90 */

/* localdecomp:start func_003B5BC0 */
extern u8 options_list_rows_003B5BC0[];
extern u8 options_message_buffer[];
extern s32 options_selected_row_003B5BC0;
extern s32 options_screen_state;
/* The Asian versions keep the rows in small data; the first access starts at the action field. */
typedef struct {
    /* 0x00 */ void (*action)(void);
    /* 0x04 */ s32 unk_04[3];
} OptionsListRowAction;
extern OptionsListRowAction options_list_row_actions[];
extern s32 options_list_rows_near[2];
extern s32 libc_sprintf();
__asm__(".extern D_001D89B8_003B5BC0, 4");
__asm__(".extern D_001D89E4_003B5BC0, 4");
/* Handles the options screen's buttons: cross runs the highlighted option's action, R1 starts
   moving the picture and triangle returns to the main menu. */
void options_handle_buttons(s32 screen, s32 pressed) {
    s32 entry_offset;
    s32 left_text;
    u8 *entries;
    if (pressed & PAD_CONFIRM) {
        level_sound_play(4, 0, 0);
#ifdef VERSION_ASIA
        if (options_list_row_actions[options_selected_row_003B5BC0].action != 0) {
            entries = (u8 *)options_list_rows_near;
            ((void (*)(void))((s32 *)(entries + options_selected_row_003B5BC0 * 16))[2])();
        }
#else
        entries = options_list_rows_003B5BC0;
        entry_offset = options_selected_row_003B5BC0 * 16;
        if (((s32 *)(options_list_rows_003B5BC0 + entry_offset))[2] != 0) {
            ((void (*)(s32, u8 *))((s32 *)(entries + entry_offset))[2])(entry_offset, entries);
        }
#endif
    } else if (pressed & 8) {
        libc_sprintf(options_message_buffer, text_get(0xB3B));
 left_text = text_get(0x8DE);
 popup_open(1, left_text, text_get(0x8DF), options_message_buffer, 0);
        popup_set_buttons(PAD_CONFIRM, 0x10);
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
extern struct OptionsListRows options_list_rows[];
extern s32 options_list_row_images[];
extern s32 options_selected_row;
extern s32 options_preview_delay;
extern s32 list_widget_selected_row(s32 *);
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
            gui_sprite_set_sprite_by_id(0x1C0003, ASIA_OR(options_list_row_images[options_selected_row * 4],
                                                          options_list_rows[options_selected_row].image));
            gui_element_set_visible_by_id(0x1C0003, 1);
        }
    }
    options_preview_row = options_selected_row;
}
/* localdecomp:end func_003B5CD8 */
