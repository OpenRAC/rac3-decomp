#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_options_stop.h"
#include "structs/ui_types.h"


/* localdecomp:start func_L01_00491A30 */
extern s32 pause_options_selected_row[2];
extern s32 gui_context_index(void);
extern s32 list_widget_get(s32);
extern s32 list_widget_selected_row(s32);
extern void gui_slot_release(s32);
extern void pause_options_image_loader_stop(void);
extern void disc_read_update(s32);
extern void popup_reset(void);

/* Stop callback of the pause options menu: remembers the selected row for this context, releases
   GUI slots and the image loader, waits for disc work and resets the popup. */
void pause_options_stop(void) {
    s32 context;

    context = gui_context_index();
    pause_options_selected_row[context] = list_widget_selected_row(list_widget_get(gui_context_index()));
    gui_slot_release(16);
    gui_slot_release(17);
    gui_slot_release(20);
    pause_options_image_loader_stop();
    disc_read_update(1);
    popup_reset();
}
/* localdecomp:end func_L01_00491A30 */

/* localdecomp:start func_L01_00491AB0 */
extern void pause_menu_screen_draw_empty();

/* Pre-draw callback of the pause options menu; only calls the shared pause-menu one, which is
   empty. */
void pause_options_pre_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_00491AB0 */

/* localdecomp:start func_L01_00491AD0 */
extern void pause_menu_screen_post_draw();

/* Post-draw callback of the pause options menu; only calls the shared pause-menu one. */
void pause_options_post_draw(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_00491AD0 */
