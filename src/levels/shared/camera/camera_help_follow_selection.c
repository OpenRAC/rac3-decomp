#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_help_follow_selection.h"
#include "structs/pad.h"
#include "structs/globals_camera.h"
#include "structs/ui_types.h"

typedef struct ImageLoader ImageLoader;
struct ImageLoader {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ Menu1c4SlideToPreviousImageLoaderVtable *vt;
};

/* declared by functions of L01_00499C80.c, which this file was cut from */
extern void camera_help_handle_input(void *a);
extern void camera_help_follow_selection(void);
extern void gui_screen_set_next(int);
extern s32 camera_help_shown_row;
extern void camera_help_image_loader_stop(void);
extern void *camera_help_image_buffer_a;
extern void *camera_help_image_buffer_b;
extern void *image_loader_get(s32);

/* localdecomp:start func_L01_0049A570 */
extern void buffer_pool_release(s32);
/* Releases the image loader and returns its two pooled buffers. */
void camera_help_image_loader_stop(void) {
    ImageLoader *loader = ((ImageLoader * (*)(s32))image_loader_get)(0);
    loader->vt->fn(loader);
    buffer_pool_release((*(s32 *)&camera_help_image_buffer_a));
    buffer_pool_release((*(s32 *)&camera_help_image_buffer_b));
}
/* localdecomp:end func_L01_0049A570 */

/* localdecomp:start func_L01_0049A5B0 */
__asm__(".extern D_L01_001D52FC, 16");
extern struct Pad *hero_pad_l01;
extern int menu_106_get_screen(void *);
extern void gui_screen_set_stopped(void *);

/* If triangle, select or start was pressed, switches to screen `menu_106_get_screen` and closes the
   given one. */
void camera_help_handle_input(void *screen)
{
    if (hero_pad_l01->menu_pressed & 0x910) {
        gui_screen_set_next(menu_106_get_screen(screen));
        gui_screen_set_stopped(screen);
    }
}
/* localdecomp:end func_L01_0049A5B0 */

/* localdecomp:start func_L01_0049A600 */
extern s32 *list_widget_get(s32);
extern s32 list_widget_selected_row(s32 *);
extern s32 text_get(s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 camera_help_selected_row;
extern struct CameraHelpEntries *camera_help_entries;
extern s32 camera_help_picture_delay;

/* When the selected row changes, updates the name and description texts and, 30 frames later,
   the entry's picture. */
void camera_help_follow_selection(void) {
    s32 row = list_widget_selected_row(list_widget_get(0));

    camera_help_selected_row = row;
    if (row != camera_help_shown_row) {
        gui_element_set_text(0x4B000C, text_get(camera_help_entries[row].unk_00));
        gui_element_set_text(0x4B0005, text_get(camera_help_entries[camera_help_selected_row].unk_00));
        gui_element_set_text(0x4B0006, text_get(camera_help_entries[camera_help_selected_row].unk_04));
        camera_help_picture_delay = 30;
    }
    camera_help_shown_row = camera_help_selected_row;
    if (camera_help_picture_delay != 0) {
        if (--camera_help_picture_delay == 0) {
            if (camera_help_entries[camera_help_selected_row].unk_08 < 0) {
                gui_element_set_sprite(0x4B0009, 0);
                gui_element_set_visible(0x4B0009, 1);
            } else {
                gui_element_set_visible(0x4B0009, 1);
                gui_element_set_sprite(0x4B0009, camera_help_entries[camera_help_selected_row].unk_08 + 1);
            }
        }
    }
}
/* localdecomp:end func_L01_0049A600 */
