#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_help_follow_selection.h"

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x5628 - 0x4958];
    u8 fX[1];
} CameraHelpDiscToc;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
} CameraHelpEntry;
typedef struct {
    s32 id;
    s32 pad[3];
} Ent_497BC8;
typedef struct { s32 a; s32 b; s32 c; s32 d; } ModelViewerEntry;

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
extern void *camera_help_image_buffer_b;
extern void *camera_help_image_buffer_a;
extern void *image_loader_get(s32);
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
extern char *hero_pad_l01;
extern int menu_106_get_screen(void *);
extern void gui_screen_set_next(int);
extern void gui_screen_set_stopped(void *);

/* If triangle, select or start was pressed, switches to screen `menu_106_get_screen` and closes the
   given one. */
void camera_help_handle_input(void *screen)
{
    if (*(unsigned int *)(hero_pad_l01 + 0x1C4) & 0x910) {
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
extern s32 camera_help_shown_row;
extern CameraHelpEntry *camera_help_entries;
extern s32 camera_help_picture_delay;

/* When the selected row changes, updates the name and description texts and, 30 frames later,
   the entry's picture. */
void camera_help_follow_selection(void) {
    s32 row = list_widget_selected_row(list_widget_get(0));

    camera_help_selected_row = row;
    if (row != camera_help_shown_row) {
        gui_element_set_text(0x4B000C, text_get(camera_help_entries[row].x0));
        gui_element_set_text(0x4B0005, text_get(camera_help_entries[camera_help_selected_row].x0));
        gui_element_set_text(0x4B0006, text_get(camera_help_entries[camera_help_selected_row].x4));
        camera_help_picture_delay = 30;
    }
    camera_help_shown_row = camera_help_selected_row;
    if (camera_help_picture_delay != 0) {
        if (--camera_help_picture_delay == 0) {
            if (camera_help_entries[camera_help_selected_row].x8 < 0) {
                gui_element_set_sprite(0x4B0009, 0);
                gui_element_set_visible(0x4B0009, 1);
            } else {
                gui_element_set_visible(0x4B0009, 1);
                gui_element_set_sprite(0x4B0009, camera_help_entries[camera_help_selected_row].x8 + 1);
            }
        }
    }
}
/* localdecomp:end func_L01_0049A600 */
