#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_screen_update.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B7B20.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 save_card_next_step;
extern void save_screen_update_list(s32 a);
extern void save_screen_check_ready(void);

extern s32 save_card_next_step;
extern u8 save_write_started;
extern s32 overlay_message_id;
extern void save_screen_start_card_work();
extern void save_screen_handle_card_dialog(void);
extern void front_end_idle_reset(void);
extern s32 front_end_exit_requested;
extern u8 front_end_active;
extern u8 D_001D5BDD;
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
/* localdecomp:start func_003B7C88 */
__asm__(".extern D_001D8A40, 4");
__asm__(".extern D_001D8AB8, 1");
__asm__(".extern D_001D4CE8, 4");
__asm__(".extern D_001D5B74, 4");
extern s32 save_card_next_step;
extern u8 save_write_started;
extern s32 overlay_message_id;
extern void save_screen_check_ready(void);
extern void save_screen_update_list(s32);
extern void save_screen_start_card_work();
extern void save_screen_handle_card_dialog(void);
extern void front_end_idle_reset(void);
extern s32 front_end_exit_requested;
extern u8 front_end_active;
extern u8 D_001D5BDD;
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
/* Update callback of the save slot screen: runs the handler for its state (slot list, start card
   work, card dialog, return to list, close). Also leaves the screen when a close has been
   requested (`save_screen_close_requested`). */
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
            if (save_write_started != 0 && overlay_message_id == 1) {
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
            if (front_end_exit_requested != 0 || save_screen_request_is(1) != 0) {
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
/* localdecomp:end func_003B7C88 */
