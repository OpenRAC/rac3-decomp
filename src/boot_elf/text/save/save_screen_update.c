#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_screen_update.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void save_screen_restore(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B7ED8.c's earlier functions */
extern s32 save_card_next_step;
extern u8 D_001D5BDD;
extern void save_screen_update_list(s32 a);
extern void save_screen_check_ready(void);

extern u8 save_write_started;
extern s32 save_card_step;
extern void save_screen_start_card_work();
extern void save_screen_handle_card_dialog(void);
extern void front_end_idle_reset(void);
extern s32 boot_front_end_done;
extern u8 front_end_active;
extern void front_end_combo_cooldown_start(void);
extern void *main_menu_screen();
extern void *main_menu_screen_get_with_arg();
extern s32 *gui_empty_screen_get();
extern s32 gui_empty_screen_ensure();
extern s32 save_screen_request_is(s32);
extern void request_level_change(s32, s32);
extern s32 gui_screen_queue_next();
extern void gui_screen_stop(void *);
extern s32 save_screen_close_requested(void);
extern void save_screen_clear_close_request(void);
/* localdecomp:start func_003B8040 */
#ifdef VERSION_ASIA
extern void func_003B7FB8(void);
extern void func_003824B8(void);
extern void func_00382490(void);
extern void func_003B87E8(void);
extern s32 overlay_message_id;
extern void func_003931D0(s32, s32);
extern s32 func_003E8780();
extern void func_003E73B0(void *);
extern void *func_003B5388();
extern s32 front_end_exit_requested;
extern s32 func_003BB4B8(s32);
extern s32 *func_00381BD0();
extern s32 func_003BB478(void);
extern void func_003BB480(void);
__asm__(".extern D_001D8A40, 4");
__asm__(".extern D_001D8AB8, 1");
__asm__(".extern D_001D4CE8, 4");
__asm__(".extern front_end_exit_requested, 4");
extern void save_screen_update_list(s32);
extern u8 save_data_restore_pending;
__asm__(".extern save_data_restore_pending, 1");
extern s32 save_screen_restore_slot;
extern s32 save_screen_restore_state;
__asm__(".extern save_screen_restore_slot, 4");
__asm__(".extern save_screen_restore_state, 4");
extern void save_screen_restore(s32);
extern void func_003C1078(void);
void save_screen_update(s32 screen) {
    func_003B7FB8();
    func_003824B8();
    if (save_card_next_step != 0) func_00382490();
    switch (save_card_next_step) {
    case 0:
        save_screen_update_list(screen);
        break;
    case 1:
        save_screen_start_card_work(screen);
        break;
    case 2:
    case 3:
        func_003B87E8();
        break;
    case 4:
    case 5:
        save_card_next_step = 0;
        if (save_data_restore_pending != 0 && D_001D5BDD != 0 && save_screen_restore_state == 3) {
            save_screen_restore(save_screen_restore_slot);
            func_003C1078();
        }
        break;
    case 6:
        if (D_001D5BDD != 0) {
            if (save_write_started != 0 && overlay_message_id == 1) {
                func_003931D0(1, 1);
            } else {
                save_card_next_step = 0;
                func_003E8780(main_menu_screen_get_with_arg());
                func_003E73B0((void *)screen);
            }
        } else if (front_end_active != 0) {
            func_003E8780(func_003B5388());
            func_003E73B0((void *)screen);
        } else {
            if (front_end_exit_requested != 0 || func_003BB4B8(1) != 0) {
                func_003E8780(func_00381BD0());
            } else {
                func_003E8780(gui_empty_screen_ensure(0));
            }
            func_003E73B0((void *)screen);
        }
        save_write_started = 0;
        break;
    }
    if (func_003BB478() != 0) {
        if (save_card_next_step != 6) {
            func_003BB480();
            func_003E73B0((void *)screen);
            if (front_end_active == 0) {
                func_003E8780(func_00381BD0());
            }
        }
    }
}
#else
__asm__(".extern D_001D8A40, 4");
__asm__(".extern D_001D8AB8, 1");
__asm__(".extern D_001D4CE8, 4");
__asm__(".extern D_001D5B74, 4");
extern void save_screen_update_list(s32);
/* Update callback of the save slot screen: runs the handler for its state (slot list, start card
   work, card dialog, return to list, close) and closes early if `save_screen_close_requested` asks for it. */
void save_screen_update(s32 screen) {
    save_screen_check_ready();
    front_end_combo_cooldown_start();
    if (save_card_next_step != 0) front_end_idle_reset();
    switch (save_card_next_step) {
    case 0:
        save_screen_update_list(screen);
        break;
    case 1:
        save_screen_start_card_work(screen);
        break;
    case 2:
    case 3:
        save_screen_handle_card_dialog();
        break;
    case 4:
    case 5:
        save_card_next_step = 0;
        break;
    case 6:
        if (D_001D5BDD != 0) {
            if (save_write_started != 0 && save_card_step == 1) {
                request_level_change(1, 1);
            } else {
                save_card_next_step = 0;
                gui_screen_queue_next(main_menu_screen_get_with_arg());
                gui_screen_stop((void *)screen);
            }
        } else if (front_end_active != 0) {
            gui_screen_queue_next(main_menu_screen());
            gui_screen_stop((void *)screen);
        } else {
            if (boot_front_end_done != 0 || save_screen_request_is(1) != 0) {
                gui_screen_queue_next(gui_empty_screen_get());
            } else {
                gui_screen_queue_next(gui_empty_screen_ensure(0));
            }
            gui_screen_stop((void *)screen);
        }
        save_write_started = 0;
        break;
    }
    if (save_screen_close_requested() != 0) {
        if (save_card_next_step != 6) {
            save_screen_clear_close_request();
            gui_screen_stop((void *)screen);
            if (front_end_active == 0) {
                gui_screen_queue_next(gui_empty_screen_get());
            }
        }
    }
}
#endif
/* localdecomp:end func_003B8040 */
