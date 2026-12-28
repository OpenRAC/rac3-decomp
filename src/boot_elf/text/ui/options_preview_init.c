#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_00160c40.h"
#include "names/variants/boot_elf/text/ui/options_preview_init.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *image_loader_get(s32);
extern void options_load_images();
extern void options_update_preview(void);
extern void options_handle_buttons(s32, s32);
extern void options_release_images(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B5EF0 */

extern DiscTocPreviewImages disc_toc[];
extern void *options_preview_buffer_first;
extern void *options_preview_buffer_second;
extern void *menu_buffer(s32);
/* Takes menu buffers 0 and 2 and hands them, with disc data from `disc_toc`, to the first
   preview player. */
void options_load_images(void) {
    options_preview_buffer_first = menu_buffer(0);
    options_preview_buffer_second = menu_buffer(2);
    image_loader_configure(image_loader_get(0), options_preview_buffer_first, options_preview_buffer_second, disc_toc->unk_4954, disc_toc->unk_6F30);
}
/* localdecomp:end func_003B5EF0 */

/* localdecomp:start func_003B5F48 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ void **unk_04;
} OptionsPreviewInitPlayer;

 
/* Calls the fourth method of the first preview player, probably to shut it down. */
void options_release_images(void) {
    OptionsPreviewInitPlayer *player = image_loader_get(0);
    ((void (*)(void *))(player->unk_04)[3])(player);
}
/* localdecomp:end func_003B5F48 */

/* localdecomp:start func_003B5F78 */
#ifdef VERSION_ASIA
extern s32 func_003A5748();
extern s32 func_003823D0();
extern s32 func_003B9AB8();
extern void popup_set_buttons();
extern s32 func_003E8780();
extern void *func_003B5388();
extern void func_003E73B0(void *p);
extern s32 func_003B5580(void);
extern u8 options_list_rows_003B5F78[];
extern u8 options_message_buffer[];
extern s32 options_selected_row_003B5F78;
extern s32 options_screen_state;
typedef struct {
     void (*action)(void);
     s32 unk_04[3];
} OptionsListRowAction;
extern OptionsListRowAction options_list_row_actions[];
extern s32 options_list_rows_near[2];
extern s32 libc_sprintf();
__asm__(".extern D_001D89B8_003B5F78, 4");
__asm__(".extern D_001D89E4_003B5F78, 4");
void options_handle_buttons(s32 screen, s32 pressed) {
    s32 entry_offset;
    s32 left_text;
    u8 *entries;
    if (pressed & PAD_CONFIRM) {
        func_003A5748(4, 0, 0);
        if (options_list_row_actions[options_selected_row_003B5F78].action != 0) {
            entries = (u8 *)options_list_rows_near;
            ((void (*)(void))((s32 *)(entries + options_selected_row_003B5F78 * 16))[2])();
        }
    } else if (pressed & 8) {
        libc_sprintf(options_message_buffer, func_003823D0(0xB3B));
 left_text = func_003823D0(0x8DE);
 func_003B9AB8(1, left_text, func_003823D0(0x8DF), options_message_buffer, 0);
        popup_set_buttons(PAD_CONFIRM, 0x10);
        options_screen_state = 5;
    }
    if (pressed & 0x10) {
        func_003A5748(4, 0, 0);
        func_003E8780(func_003B5388());
        func_003E73B0((void *)func_003B5580());
    }
}
#else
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
#endif
/* localdecomp:end func_003B5F78 */

/* localdecomp:start func_003B6090 */
#ifdef VERSION_ASIA
extern s32 *func_003B9F88(s32);
extern s32 options_preview_row;
extern s32 func_003E8200(s32, s32);
extern struct OptionsListRows options_list_rows[];
extern s32 options_list_row_images[];
extern s32 options_selected_row;
extern s32 options_preview_delay;
extern s32 func_003BA010(s32 *);
extern s32 func_003E7DD0(s32 arg0, s32 arg1);
void options_update_preview(void) {
    s32 row = func_003BA010(func_003B9F88(0));
    options_selected_row = row;
    if (row < 0) return;
    if (options_preview_row != row) {
        if (options_preview_row >= 0) options_preview_delay = 30;
        else options_preview_delay = 1;
    }
    if (options_preview_delay != 0) {
        if (--options_preview_delay == 0) {
            func_003E8200(0x1C0003, ASIA_OR(options_list_row_images[options_selected_row * 4],
                                                          options_list_rows[options_selected_row].image));
            func_003E7DD0(0x1C0003, 1);
        }
    }
    options_preview_row = options_selected_row;
}
#else
extern struct OptionsListRows options_list_rows[];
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
            gui_sprite_set_sprite_by_id(0x1C0003, options_list_rows[options_selected_row].image);
            gui_element_set_visible_by_id(0x1C0003, 1);
        }
    }
    options_preview_row = options_selected_row;
}
#endif
/* localdecomp:end func_003B6090 */
