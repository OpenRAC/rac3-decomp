#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/menu_1c4_activate_row.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"


typedef struct ImageLoader ImageLoader;
struct ImageLoader {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ Menu1c4SlideToPreviousImageLoaderVtable *vt;
};


/* localdecomp:start func_L01_0049E000 */
extern s32 menu_1c4_selected_row;
extern struct Menu1c4Rows menu_1c4_rows[];
extern u8 popup_queue[];
extern s32 popup_queue_push(void *, s32);
extern void popup_queue_show_next(void *);
extern s32 menu_1c3_screen_get(void);
extern void gui_screen_set_next(s32);
extern void gui_screen_set_stopped(void *);

/* Activates the selected row of the menu titled with text 0x1C4, if it is unlocked: queues and
   starts its one entry (type 0) or list of entries (type 1); the row with label 0x1C2 opens the
   menu titled with text 0x1C3 instead. */
void menu_1c4_activate_row(void *screen) {
    s32 i;

    if (!menu_1c4_rows[menu_1c4_selected_row].flag) {
        return;
    }
    switch (menu_1c4_rows[menu_1c4_selected_row].state) {
    case 0:
        popup_queue_push(popup_queue, (s32)menu_1c4_rows[menu_1c4_selected_row].list);
        popup_queue_show_next(popup_queue);
        return;
    case 1:
        for (i = 0; ((s32 *)menu_1c4_rows[menu_1c4_selected_row].list)[i] != 0; i++) {
            popup_queue_push(popup_queue, ((s32 *)menu_1c4_rows[menu_1c4_selected_row].list)[i]);
        }
        popup_queue_show_next(popup_queue);
        return;
    case 2:
    case 3:
        return;
    case 4:
    default:
        if (!menu_1c4_rows[menu_1c4_selected_row].flag) {
            return;
        }
        if (menu_1c4_rows[menu_1c4_selected_row].label_id == 0x1C2) {
            gui_screen_set_next(menu_1c3_screen_get());
            gui_screen_set_stopped(screen);
        }
        return;
    }
}
/* localdecomp:end func_L01_0049E000 */

/* localdecomp:start func_L01_0049E190 */
extern MenuDiscTableView disc_toc[];
extern void *menu_1c4_image_buffer_a;
extern void *menu_1c4_image_buffer_b;
extern void *buffer_pool_take(s32);
extern void *image_loader_get(s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);
/* Takes two pooled buffers and gives them, with the level's disc table, to image loader 0. */
void menu_1c4_image_loader_start(void) {
    menu_1c4_image_buffer_a = buffer_pool_take(1);
    menu_1c4_image_buffer_b = buffer_pool_take(1);
    image_loader_configure(image_loader_get(0), (s32)menu_1c4_image_buffer_a, (s32)menu_1c4_image_buffer_b, disc_toc->unk_4954, (s32)disc_toc->fX);
}
/* localdecomp:end func_L01_0049E190 */

/* localdecomp:start func_L01_0049E1E8 */
extern void buffer_pool_release(s32);
/* Shuts down image loader 0 and returns its two buffers to the pool. */
void menu_1c4_image_loader_stop(void) {
    ImageLoader *loader = ((ImageLoader * (*)(s32))image_loader_get)(0);
    loader->vt->fn(loader);
#ifdef VERSION_ASIA
    loader = ((ImageLoader * (*)(s32))image_loader_get)(1);
    loader->vt->fn(loader);
    loader = ((ImageLoader * (*)(s32))image_loader_get)(2);
    loader->vt->fn(loader);
#endif
    buffer_pool_release((*(s32 *)&menu_1c4_image_buffer_a));
    buffer_pool_release((*(s32 *)&menu_1c4_image_buffer_b));
}
/* localdecomp:end func_L01_0049E1E8 */
