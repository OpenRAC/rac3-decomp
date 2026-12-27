#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_list_menu_stop.h"
#include "structs/ui_types.h"


/* localdecomp:start func_L01_00492C80 */
extern s32 gui_slot_release(s32);
extern void pause_list_menu_images_free(void);
extern void disc_read_update(s32);

/* Stop callback of the `pause_list_menu_rows` list menu: releases GUI slots 16, 17 and 20 and the image
   loader's buffers, and waits for disc work. */
void pause_list_menu_stop(void) {
    gui_slot_release(16);
    gui_slot_release(17);
    gui_slot_release(20);
    pause_list_menu_images_free();
    disc_read_update(1);
}
/* localdecomp:end func_L01_00492C80 */

/* localdecomp:start func_L01_00492CC0 */
extern void pause_menu_screen_draw_empty();

/* Pre-draw callback of the `pause_list_menu_rows` list menu; only calls the shared pause-menu one, which
   is empty. */
void pause_list_menu_pre_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_00492CC0 */

/* localdecomp:start func_L01_00492CE0 */
extern void pause_menu_screen_post_draw();

/* Post-draw callback of the `pause_list_menu_rows` list menu; only calls the shared pause-menu one. */
void pause_list_menu_post_draw(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_00492CE0 */
