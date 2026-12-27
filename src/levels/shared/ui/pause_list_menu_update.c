#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_list_menu_update.h"
#include "structs/pad.h"

/* localdecomp:start func_L01_00492B50 */
extern s32 pause_list_menu_popup_state;
extern u8 *hero_pad[];
extern u8 D_L01_001D672C[];
extern s32 list_widget_get(s32);
extern s32 list_widget_selected_row(s32);
extern void list_widget_update(s32, s32);
extern s32 popup_update_input(void);
extern s32 level_sound_play(s32, s32, s32);
extern void request_level_change(s32, s32);
extern s32 challenge_mode_active(void);
extern void pause_list_menu_help_update(void);
extern void pause_list_menu_buttons(s32, s32);
extern s32 popup_answer_get(void);
extern s32 pause_menu_close_requested(void);
extern void pause_menu_clear_close_request(void);
extern s32 pause_menu_exit_screen(void);
extern void gui_screen_set_next(s32);
extern void gui_screen_set_stopped(s32);

/* Update callback of the `pause_list_menu_rows` list menu: runs the list and its buttons, or waits for a
   popup in state 1. Outside challenge mode Down is ignored on row 3. */
void pause_list_menu_update(s32 screen) {
    s32 state = pause_list_menu_popup_state;
    switch (state) {
    case 0: {
        s32 list;
        state = ((struct Pad *)hero_pad[0])->menu_pressed;
        list = list_widget_get(0);
        if (list_widget_selected_row(list) == 3) {
            if (challenge_mode_active() == 0 && (state & 0x4000)) {
                level_sound_play(3, 0, 0);
                state &= ~0x4000;
            }
        }
        list = list_widget_get(0);
        list_widget_update(list, state);
        pause_list_menu_help_update();
        pause_list_menu_buttons(screen, state);
        break;
    }
    case 1:
        if (popup_update_input() == 0) {
            pause_list_menu_popup_state = 0;
            if (popup_answer_get() == state) {
                request_level_change(-1, 1);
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
/* localdecomp:end func_L01_00492B50 */
