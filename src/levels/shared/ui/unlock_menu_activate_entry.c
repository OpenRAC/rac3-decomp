#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/unlock_menu_activate_entry.h"

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x7058 - 0x4958];
    u8 fX[1];
} S_func_00498868;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 title_text;
    s32 desc_text;
    s32 image;
    s32 data;
    s32 kind;
    u8 unlocked;
    u8 pad[3];
} UnlockEntry;
typedef struct { u8 pad0[0x1C4]; s32 w1C4; } MenuPadButtons;
extern MenuPadButtons *hero_pad[] __attribute__((section(".sdata")));

/* localdecomp:start func_L01_0049BE80 */
extern void pause_menu_set_exit_action();
extern s32 pause_menu_exit_screen(void);
extern s32 gui_screen_set_next();
extern void *unlock_menu_screen_get();
extern void gui_screen_set_stopped_0049BE80(void *p);

/* Leaves the menu with exit code 9: switches to the pause menu's exit screen and closes the
   unlockable-entries menu. */
void unlock_menu_leave(void) {
    pause_menu_set_exit_action(9);
    gui_screen_set_next(pause_menu_exit_screen());
    gui_screen_set_stopped_0049BE80(unlock_menu_screen_get());
}
/* localdecomp:end func_L01_0049BE80 */

/* localdecomp:start func_L01_0049BEC0 */
extern s32 unlock_menu_selected_entry;
extern UnlockEntry unlock_menu_entries[];
extern u8 popup_queue[];
extern s32 popup_queue_push(void *, s32);
extern void unlock_menu_leave(void);
extern s32 menu_1c4_screen_get(void);
extern s32 menu_1c3_screen_get(void);
extern void pause_menu_set_exit_action();
extern s32 pause_menu_exit_screen(void);
extern s32 gui_screen_set_next();
extern void *unlock_menu_screen_get();
extern void gui_screen_set_stopped_0049BEC0(void *p);

/* Activates the selected entry if it is unlocked, by its kind: queue one popup or a list of
   them, leave with exit code 9, or act on its title number (open another screen, or queue popup
   2 and leave with code 8). */
void unlock_menu_activate_entry(void *screen) {
    s32 popup_index;

    if (!unlock_menu_entries[unlock_menu_selected_entry].unlocked) {
        return;
    }
    switch (unlock_menu_entries[unlock_menu_selected_entry].kind) {
    case 0:
        popup_queue_push(popup_queue, unlock_menu_entries[unlock_menu_selected_entry].data);
        return;
    case 1:
        for (popup_index = 0; ((s32 *)unlock_menu_entries[unlock_menu_selected_entry].data)[popup_index] != 0; popup_index++) {
            popup_queue_push(popup_queue, ((s32 *)unlock_menu_entries[unlock_menu_selected_entry].data)[popup_index]);
        }
        return;
    case 2:
        return;
    case 3:
        unlock_menu_leave();
        return;
    case 4:
    default:
        if (!unlock_menu_entries[unlock_menu_selected_entry].unlocked) {
            return;
        }
        switch (unlock_menu_entries[unlock_menu_selected_entry].title_text) {
        case 0x1C4:
            gui_screen_set_next(menu_1c4_screen_get());
            gui_screen_set_stopped_0049BEC0(screen);
            break;
        case 0x1C3:
            gui_screen_set_next(menu_1c3_screen_get());
            gui_screen_set_stopped_0049BEC0(screen);
            break;
        case 0x1C0:
            popup_queue_push(popup_queue, 2);
            pause_menu_set_exit_action(8);
            gui_screen_set_next(pause_menu_exit_screen());
            gui_screen_set_stopped_0049BEC0(unlock_menu_screen_get());
            break;
        }
        return;
    }
}
/* localdecomp:end func_L01_0049BEC0 */

/* localdecomp:start func_L01_0049C0C8 */
extern S_func_00498868 disc_toc[];
extern void *unlock_menu_image_buffer_a;
extern void *unlock_menu_image_buffer_b;
extern void *buffer_pool_take(s32);
extern void *image_loader_get(s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);
/* Takes two pooled buffers and configures image loader 0 with them and the image table at
   `disc_toc` +0x7058. */
void unlock_menu_image_loader_start(void) {
    unlock_menu_image_buffer_a = buffer_pool_take(0);
    unlock_menu_image_buffer_b = buffer_pool_take(0);
    image_loader_configure(image_loader_get(0), (s32)unlock_menu_image_buffer_a, (s32)unlock_menu_image_buffer_b, disc_toc->f4954, (s32)disc_toc->fX);
}
/* localdecomp:end func_L01_0049C0C8 */

/* localdecomp:start func_L01_0049C120 */
extern void *unlock_menu_image_buffer_b;
extern void *unlock_menu_image_buffer_a;
extern void *image_loader_get(s32);
extern void buffer_pool_release(s32);
/* Releases the image loader and returns its two pooled buffers. */
void unlock_menu_image_loader_stop(void) {
    ImageLoader *loader = ((ImageLoader * (*)(s32))image_loader_get)(0);
    loader->vt->fn(loader);
    buffer_pool_release((*(s32 *)&unlock_menu_image_buffer_a));
    buffer_pool_release((*(s32 *)&unlock_menu_image_buffer_b));
}
/* localdecomp:end func_L01_0049C120 */

/* localdecomp:start func_L01_0049C160 */
extern s32 unlock_menu_selected_entry;
extern void unlock_menu_activate_entry(void *a0);
extern s32 pause_list_menu_get(void);
extern s32 gui_screen_set_next();
extern void gui_screen_set_stopped_0049C160(void *p);

/* Input of the unlockable-entries menu: cross activates the selected entry; triangle, select or
   start goes back to screen `pause_list_menu_get`. */
void unlock_menu_handle_input(void *screen) {
    if (unlock_menu_selected_entry >= 0 && (hero_pad[0]->w1C4 & 0x40)) {
        unlock_menu_activate_entry(screen);
    }
    if (hero_pad[0]->w1C4 & 0x910) {
        gui_screen_set_next(pause_list_menu_get());
        gui_screen_set_stopped_0049C160(screen);
    }
}
/* localdecomp:end func_L01_0049C160 */

/* localdecomp:start func_L01_0049C1D8 */
extern s32 *list_widget_get(s32);
extern s32 list_widget_selected_row(s32 *);
extern s32 text_get(s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 unlock_menu_selected_entry;
extern s32 unlock_menu_shown_entry;
extern s32 unlock_menu_picture_delay;
extern UnlockEntry unlock_menu_entries[];
extern char unlock_menu_locked_description[];

/* Follows the list selection: updates the title and description texts when it changes
   (placeholders for locked entries) and shows or hides the picture 30 frames later. */
void unlock_menu_follow_selection(void) {
    unlock_menu_selected_entry = list_widget_selected_row(list_widget_get(0));
    if (unlock_menu_selected_entry < 0) {
        return;
    }
    if (unlock_menu_shown_entry != unlock_menu_selected_entry) {
        if (unlock_menu_entries[unlock_menu_selected_entry].unlocked) {
            gui_element_set_text(0x4E0005, text_get(unlock_menu_entries[unlock_menu_selected_entry].title_text));
            gui_element_set_text(0x4E0006, text_get(unlock_menu_entries[unlock_menu_selected_entry].desc_text));
        } else {
            gui_element_set_text(0x4E0005, text_get(456));
            gui_element_set_text(0x4E0006, (s32)unlock_menu_locked_description);
        }
        unlock_menu_picture_delay = 30;
    }
    if (unlock_menu_picture_delay != 0) {
        if (--unlock_menu_picture_delay == 0) {
            if (unlock_menu_entries[unlock_menu_selected_entry].unlocked) {
                gui_element_set_sprite(0x4E0009, unlock_menu_entries[unlock_menu_selected_entry].image + 1);
                gui_element_set_visible(0x4E0009, 1);
            } else {
                gui_element_set_visible(0x4E0009, 0);
            }
        }
    }
    unlock_menu_shown_entry = unlock_menu_selected_entry;
}
/* localdecomp:end func_L01_0049C1D8 */
