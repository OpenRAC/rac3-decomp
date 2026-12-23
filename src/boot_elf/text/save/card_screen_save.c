#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/card_screen_save.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B3068.c's earlier functions (tools/port_from_us.py) */
extern void *gui_manager_init();
extern void gui_manager_update_image_sources(void *);
extern u8 gui_manager[];
extern u8 front_gui_update_blocked;
extern void gui_context_select();
extern void *gui_manager_init();
extern void gui_manager_update();
extern s32 gui_page_element_sweep();
extern s32 gui_sweep_step();
extern u8 gui_manager[];
extern void *gui_manager_init();
extern void gui_manager_run_deferred_calls();
extern u8 gui_manager[];
extern void *gui_manager_init();
extern void gui_manager_run_deferred_calls_2(void *);
extern void widget3d_set_aspect_correction();
extern void gui_manager_select_page();
extern void gui_manager_draw();
extern void *gui_manager_init();
extern s32 front_gui_hidden;
extern s32 letterbox_active;
extern u8 front_gui_draw_blocked;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } GuiManager;
extern GuiManager gui_manager_003B3510;
extern s32 front_task_current;
extern s32 front_task_step;
extern s32 front_task_current;
extern s32 front_task_step;
extern void *front_save_buffer;
extern void *front_save_buffer;
extern void card_request_write(void *, s32);
typedef struct { u8 pad0[0x18]; u16 h18; u8 pad1a[0x12E]; s32 f148; u8 pad14c[0x18]; s32 f164; s32 f168; u8 pad16c[8]; s32 f174; } CardMessageCardState;
extern CardMessageCardState memory_card_state;
extern u8 memcard_save_clock;
extern u8 memcard_save_clock_b_003ADCB0;
extern void boot_sce_cd_read_clock();
extern void sce_scf_get_local_time_from_rtc();
extern void save_data_build();
extern s32 front_task_step;
extern void (*front_task_leave_callback)();
extern void game_mode_pop(s32, s32);
extern void card_screen_close(void);
extern s32 front_task_step;
extern s8 save_card_is_load[];

/* localdecomp:start func_003B37C8 */
extern s32 front_task_step;
extern void save_card_request_save();
extern void card_save_to_slot_0();
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern void card_screen_close(void);
/* Front-end task 2: starts the memory card check with `card_save_to_slot_0` (save) as its callback,
   requests screen 4, then finishes. */
void card_screen_save(void) {
    switch (front_task_step) {
    case 0:
        save_card_request_save(card_save_to_slot_0, 0, 0);
    case 1:
        game_mode_push(4, 1, 1, 0, 0);
        front_task_step++;
        break;
    case 2:
        card_screen_close();
        break;
    }
}
/* localdecomp:end func_003B37C8 */

/* localdecomp:start func_003B3858 */
extern s32 front_task_step;
extern void save_card_request_overwrite();
extern void card_save_to_slot_0();
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern void card_screen_close(void);
/* Front-end task 1: like task 2 (`card_screen_save`), but starts the card check through
   `save_card_request_overwrite`, which also sets flag 0x4000. */
void card_screen_save_overwrite(void) {
    switch (front_task_step) {
    case 0:
        save_card_request_overwrite(card_save_to_slot_0, 0, 0);
    case 1:
        game_mode_push(4, 1, 1, 0, 0);
        front_task_step++;
        break;
    case 2:
        card_screen_close();
        break;
    }
}
/* localdecomp:end func_003B3858 */

extern void save_card_request_save();
extern void card_screen_close(void);
extern void card_message_handle_input(void);
extern void boot_screen_step_set(s32);
extern s32 front_task_step;
extern s32 card_check_prompt_delay;
extern s32 save_card_step;
/* localdecomp:start func_003B38E8 */
extern s32 front_task_step;
extern s32 card_check_prompt_delay;
extern s32 save_card_step;
__asm__(".extern D_001D4CE8, 16");
extern void card_save_to_slot_0(void);
extern void save_card_request_save(void (*)(void), s32, s32);
extern void card_message_draw(void);
extern void card_message_handle_input(void);
extern void card_screen_close(void);
extern void boot_screen_step_set(s32);

/* Front-end task 7: starts the memory card check, draws its prompt and accepts button input
   after 30 frames, then calls `boot_screen_step_set`(1) if the prompt state is 1 or 18 and finishes. */
void card_screen_save_with_message(void) {
    switch (front_task_step) {
    case 0:
        save_card_request_save(card_save_to_slot_0, 0, 0);
        card_message_draw();
        card_check_prompt_delay = 30;
        front_task_step++;
        break;
    case 1:
        card_message_draw();
        {
        s32 frames_left = card_check_prompt_delay;
        if (frames_left > 0) {
            frames_left--;
            card_check_prompt_delay = frames_left;
        }
        card_check_prompt_delay = frames_left;
        if (frames_left == 0) {
            card_message_handle_input();
        }
        }
        break;
    case 2:
        if (save_card_step == 1 || save_card_step == 18) {
            boot_screen_step_set(1);
        }
        card_screen_close();
        break;
    }
}
/* localdecomp:end func_003B38E8 */

/* localdecomp:start func_003B39C8 */
/* Queues memory card operation 0xD for slot 0, unless an operation is already queued. */
void card_load_from_slot_0(void) {
    u8 *card = (u8 *)&memory_card_state;
    s32 operation = *(s32 *)(card + 0x164);
    *(s16 *)(card + 0x18) = 0;
    *(s32 *)(card + 0x148) = 0;
    if (operation < 0) {
        *(s32 *)(card + 0x168) = 0;
        *(s32 *)(card + 0x164) = 0xD;
    }
}
/* localdecomp:end func_003B39C8 */
