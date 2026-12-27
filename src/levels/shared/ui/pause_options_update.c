#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_options_update.h"
#include "structs/pad.h"

/* localdecomp:start func_L01_00491938 */
extern s32 pause_options_popup_state;
extern u8 *hero_pad[];
extern u8 D_L01_001D672C[];
extern s32 list_widget_get(s32);
extern void list_widget_update(s32, s32);
extern s32 popup_update_input(void);
extern void request_level_change(s32, s32);
extern void boot_screen_step_set(s32);
extern void pause_options_update_help_picture(void);
extern void pause_options_handle_buttons(s32, s32);
extern void pause_options_refresh_toggle_labels(void);
extern s32 popup_answer_get(void);
extern s32 pause_menu_close_requested(void);
extern void pause_menu_clear_close_request(void);
extern s32 pause_menu_exit_screen(void);
extern void gui_screen_set_next(s32);
extern void gui_screen_set_stopped(s32);

/* Update callback of the pause options menu. State 0 runs the list; state 1 waits for the quit
   popup and, if confirmed, requests the level change out of the game. */
void pause_options_update(s32 screen) {
    s32 state = pause_options_popup_state;
    switch (state) {
    case 0: {
        s32 list;
        /* The same variable now holds the pressed buttons. */
        state = ((struct Pad *)hero_pad[0])->menu_pressed;
        list = list_widget_get(0);
        list_widget_update(list, state);
        pause_options_update_help_picture();
        pause_options_handle_buttons(screen, state);
        pause_options_refresh_toggle_labels();
        break;
    }
    case 1:
        if (popup_update_input() == 0) {
            pause_options_popup_state = 0;
            if (popup_answer_get() == state) {
                request_level_change(-1, 1);
                boot_screen_step_set(8);
            }
        }
        break;
    }
    if (pause_menu_close_requested() != 0) {
        pause_menu_clear_close_request();
        gui_screen_set_stopped(screen);
        if (D_L01_001D672C[0] == 0) {
            gui_screen_set_next(pause_menu_exit_screen());
        }
    }
}
/* localdecomp:end func_L01_00491938 */
