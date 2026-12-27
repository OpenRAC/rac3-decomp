#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/menu_1c3_update.h"
#include "structs/pad.h"
#include "structs/ui_types.h"

extern struct Pad *hero_pad[] __attribute__((section(".sdata")));

/* declared by functions of L01_0049BE80.c, which this file was cut from */
extern void menu_1c3_stop();
extern void menu_1c3_update();

/* localdecomp:start func_L01_0049C950 */
extern s32 list_widget_get(s32);
extern void list_widget_update(s32 a, s32 b);
extern void menu_1c3_follow_selection(void);
extern void menu_1c3_handle_input(void *p);

/* Update callback of the menu titled with text 0x1C3: passes the pad's newly pressed buttons to
   the list, follows the selection and handles confirm and back. */
void menu_1c3_update(void *screen) {
    list_widget_update(list_widget_get(0), hero_pad[0]->menu_pressed);
    menu_1c3_follow_selection();
    menu_1c3_handle_input(screen);
}
/* localdecomp:end func_L01_0049C950 */

/* localdecomp:start func_L01_0049C9A0 */
extern s32 gui_slot_release();
extern s32 menu_1c3_unlocked_row_count;
extern void menu_1c3_image_loader_stop(void);
extern s32 disc_read_update(s32);
/* Exit callback of the menu titled with text 0x1C3: frees its GUI slots and image loader, then
   waits for any pending disc read. */
void menu_1c3_stop(void) {
    gui_slot_release(0x10);
    gui_slot_release(0x11);
    if (menu_1c3_unlocked_row_count != 0) {
        gui_slot_release(0x14);
    }
    menu_1c3_image_loader_stop();
    disc_read_update(1);
}
/* localdecomp:end func_L01_0049C9A0 */

/* localdecomp:start func_L01_0049C9E8 */
extern void pause_menu_screen_draw_empty();

/* Pre-draw callback of the menu screen: calls the shared pause menu hook ``pause_menu_screen_draw_empty``,
   which is empty. */
void menu_1c3_pre_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_0049C9E8 */

/* localdecomp:start func_L01_0049CA08 */
extern void pause_menu_screen_post_draw();

/* Post-draw callback of the menu screen: calls the shared pause menu hook `pause_menu_screen_post_draw`. */
void menu_1c3_post_draw(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_0049CA08 */
