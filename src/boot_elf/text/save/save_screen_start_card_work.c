#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "structs/pad.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 gui_element_set_visible_by_id(s32, s32);
extern s32 gui_element_set_visible_by_id(s32 arg0, s32 arg1);
/* --- end of declarations from other files --- */

/* declarations of 3B6CD8.c's earlier functions (tools/port_from_us.py) */
extern s32 save_card_next_step;
extern void save_slot_actions_assign();

/* localdecomp:start func_003B7ED8 */
#ifdef VERSION_ASIA
extern void func_003B6C40(void);
extern s32 func_003B6C68(void);
extern s32 func_003B6C98(void);
extern s32 save_screen_mode;
extern s8 save_card_is_load;
extern s32 save_card_next_step;
extern s32 overlay_message_id[];
void save_screen_start_card_work(void) {
    s32 mode = save_screen_mode;
    s32 card_state = overlay_message_id[0];
    save_card_is_load = (mode == 1);
    if (card_state == 0xB || (ASIA_OR(card_state == 7, (u32)(card_state - 6) < 2U) && mode == 1)) {
        func_003B6C40();
    } else if (ASIA_OR(card_state == 7, (u32)(card_state - 6) < 2U)) {
        func_003B6C68();
    } else if (card_state == 0xE && mode != 1 && (mode == 0 || mode == 3)) {
        func_003B6C98();
    }
    save_card_next_step = 2;
}
#else
#ifdef VERSION_ASIA
extern void func_003B6C40(void);
extern s32 func_003B6C68(void);
extern s32 func_003B6C98(void);
extern s32 save_screen_mode;
extern s8 save_card_is_load;
extern s32 save_card_next_step;
extern s32 overlay_message_id[];
void save_screen_start_card_work(void) {
    s32 mode = save_screen_mode;
    s32 card_state = overlay_message_id[0];
    save_card_is_load = (mode == 1);
    if (card_state == 0xB || (ASIA_OR(card_state == 7, (u32)(card_state - 6) < 2U) && mode == 1)) {
        func_003B6C40();
    } else if (ASIA_OR(card_state == 7, (u32)(card_state - 6) < 2U)) {
        func_003B6C68();
    } else if (card_state == 0xE && mode != 1 && (mode == 0 || mode == 3)) {
        func_003B6C98();
    }
    save_card_next_step = 2;
}
#else
extern void save_screen_recheck_card(void);
extern s32 save_screen_create_data(void);
extern s32 save_screen_create_data_alt(void);
extern s32 save_screen_mode;
extern s8 save_card_is_load;
extern s32 save_card_step[];
/* Starts the card work the save screen needs, chosen from `save_card_step` and the screen's mode, then
   sets the screen to state 2. */
void save_screen_start_card_work(void) {
    s32 mode = save_screen_mode;
    s32 card_state = save_card_step[0];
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
#endif
#endif
/* localdecomp:end func_003B7ED8 */

/* localdecomp:start func_003B7F80 */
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
/* localdecomp:end func_003B7F80 */

/* localdecomp:start func_003B7FB8 */
/* In state 0, shows the slot list when `save_card_step` is 1 or 18; otherwise hides it and goes to
   state 1. */
void save_screen_check_ready(void) {
    s32 card_state;

    if (save_card_next_step == 0) {
        card_state = save_card_step[0];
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
/* localdecomp:end func_003B7FB8 */
