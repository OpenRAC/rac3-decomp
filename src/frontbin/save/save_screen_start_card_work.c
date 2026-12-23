#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_screen_start_card_work.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern s32 disc_read_update(s32);
extern void font_select(s32);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 disc_read_update();
extern s32 save_screen_gui_get(void);
extern s32 gui_slot_release_current_page();
extern s32 gui_element_set_visible_by_id(s32, s32);
extern s32 func_00381D40(void);
extern s32 gui_element_set_visible_by_id(s32 arg0, s32 arg1);
extern void temp_buffer_set_override(s32);
extern void *image_loader_get(s32);


/* localdecomp:start func_003B7B20 */
extern void save_screen_recheck_card(void);
extern s32 save_screen_create_data(void);
extern s32 save_screen_create_data_alt(void);
extern s32 save_screen_mode;
extern s8 save_card_is_load;
extern s32 save_card_next_step;
extern s32 overlay_message_id[];
/* Starts the card work the save screen needs, chosen from the card state (`overlay_message_id`) and the
   screen's mode, then sets the screen to state 2. Records in `save_card_is_load` whether the mode is
   load. */
void save_screen_start_card_work(void) {
    s32 mode = save_screen_mode;
    s32 card_state = overlay_message_id[0];
    save_card_is_load = (mode == 1);
    if (card_state == 0xB || ((u32)(card_state - 6) < 2U && mode == 1)) {
        save_screen_recheck_card();
    } else if ((u32)(card_state - 6) < 2U) {
        save_screen_create_data();
    } else if (card_state == 0xE && mode != 1 && (mode == 0 || mode == 3)) {
        save_screen_create_data_alt();
    }
    save_card_next_step = 2;
}
/* localdecomp:end func_003B7B20 */

/* localdecomp:start func_003B7BC8 */
extern void save_slot_actions_assign(s32);
extern void save_screen_refresh_slots(void);
extern void save_screen_handle_input(s32);
/* Per-frame work of the slot list state: assigns the slot actions, refreshes the slot texts and
   handles input. */
void save_screen_update_list(s32 screen) {
    save_slot_actions_assign(screen);
    save_screen_refresh_slots();
    save_screen_handle_input(screen);
}
/* localdecomp:end func_003B7BC8 */

/* localdecomp:start func_003B7C00 */
extern s32 save_card_next_step;
extern s32 overlay_message_id[];
/* In screen state 0, shows the slot list when the card state is 1 or 18; otherwise hides it and
   goes to state 1. */
void save_screen_check_ready(void) {
    s32 card_state;

    if (save_card_next_step == 0) {
        card_state = overlay_message_id[0];
        switch (card_state) {                           /* irregular */
        case 18:
            /* fallthrough */
        case 1:
            gui_element_set_visible_by_id(0x4C003C, 1);
            gui_element_set_visible_by_id(0xD000B, 1);
            return;
        default:
            gui_element_set_visible_by_id(0x4C003C, 0);
            gui_element_set_visible_by_id(0xD000B, 0);
            save_card_next_step = 1;
            break;
        }
    }
}
/* localdecomp:end func_003B7C00 */
