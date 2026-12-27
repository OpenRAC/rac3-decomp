#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/shared_audio_records.h"

/* localdecomp:start func_L39_005E6610 */
__asm__(".extern D_001D8470_sda, 4");
extern s32 D_001D8470_sda;
__asm__(".extern D_L39_002429AC, 16");
extern u8 D_L39_002429AC;
extern s32 gui_context_index(void);
extern struct MpHero *hero_local_get(s32);
extern void mp_request_slot_hold(s32, s32);
extern s32 list_widget_get(s32);
extern void list_widget_update_mp(s32, s32);
extern void pause_list_track_selection(void);
extern void pause_list_handle_buttons(s32, s32);
extern void mp_option_rows_refresh(void);
extern s32 popup_update_input(void);
extern s32 level_custom_gravity_get(void);
extern void level_request_mp(s32, s32);
extern void mp_set_menu_value(s32);
extern s32 func_L01_00432F50(void);
extern void temp_buffer_flag_clear_level(void);
extern void tyhrranoid_one_eyed_remove_quiet(s32);
extern s32 gui_empty_screen_get(void);
extern void gui_screen_set_next(s32);

/* Update callback of the same menu: in state 0 it moves the option list with the player's
   buttons and handles the choice; in state 1 it waits for the open popup to close and may then
   request level -1 (leaving the game, probably). Finally it closes the screen if a close was
   flagged. */
void pause_screen_update_mp(s32 screen) {
    s32 context = 0;
    s32 pressed;
    struct MpHero *ratchet;
    ratchet = hero_local_get(gui_context_index());
    pressed = D_001D8470_sda;
    switch (pressed) {
    case 0:
        ((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1CC = 2;
        pressed = ((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->pressed;
        mp_request_slot_hold(gui_context_index(), 10);
        switch (gui_context_index()) {
        case 0:
            context = 0;
            break;
        case 1:
            context = 1;
            break;
        case 2:
            context = 2;
            break;
        case 3:
            context = 3;
            break;
        }
        list_widget_update_mp(list_widget_get(context), pressed);
        pause_list_track_selection();
        pause_list_handle_buttons(screen, pressed);
        mp_option_rows_refresh();
        break;
    case 1:
        if (popup_update_input() == 0) {
            D_001D8470_sda = 0;
            if (level_custom_gravity_get() == 1) {
                level_request_mp(-1, 1);
                mp_set_menu_value(8);
            }
        }
        break;
    }
    if (func_L01_00432F50() != 0) {
        temp_buffer_flag_clear_level();
        tyhrranoid_one_eyed_remove_quiet(screen);
        if (D_L39_002429AC == 0) {
            gui_screen_set_next(gui_empty_screen_get());
        }
    }
}
/* localdecomp:end func_L39_005E6610 */
