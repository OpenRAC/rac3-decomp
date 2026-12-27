#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_three_row_panel_screen.h"
#include "structs/ui_types.h"

typedef struct ImageLoaderObject ImageLoaderObject;

/* localdecomp:start func_L01_00484A38 */
extern s32 gui_slot_release();

/* Stop callback of the three-row panel: releases GUI slots 0x10 and 0x11. */
void pause_three_row_panel_stop(void) {
    gui_slot_release(0x10);
    gui_slot_release(0x11);
}
/* localdecomp:end func_L01_00484A38 */

/* localdecomp:start func_L01_00484A60 */
extern void pause_menu_screen_draw_empty();

/* First draw callback of the three-row panel; only calls an empty function. */
void pause_three_row_panel_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_00484A60 */

/* localdecomp:start func_L01_00484A80 */
extern void pause_menu_screen_post_draw();

/* Second draw callback of the three-row panel: draws the open popup. */
void pause_three_row_panel_post_draw(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_00484A80 */

/* localdecomp:start func_L01_00484AA0 */
extern s32 pause_three_row_panel_screen(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 pause_three_row_panel_screen_record_ready;
extern s32 pause_three_row_panel_screen_record[2];
extern void pause_three_row_panel_start();
extern void pause_three_row_panel_stop();
extern void pause_three_row_panel_update();
extern void pause_three_row_panel_draw_00484AA0(void);
extern void pause_three_row_panel_post_draw_00484AA0();
/* Returns the three-row panel's screen record, setting up its callbacks on the first call. */
s32 pause_three_row_panel_screen(void) {
    if (pause_three_row_panel_screen_record_ready == 0) {
        gui_screen_init(pause_three_row_panel_screen_record, (s32)pause_three_row_panel_start, (s32)pause_three_row_panel_stop, (s32)pause_three_row_panel_update, (s32)pause_three_row_panel_draw_00484AA0, (s32)pause_three_row_panel_post_draw_00484AA0);
        pause_three_row_panel_screen_record_ready = 1;
    }
    return (s32)pause_three_row_panel_screen_record;
}
/* localdecomp:end func_L01_00484AA0 */
