#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/card_load_done.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 disc_read_update(s32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 disc_read_update();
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
extern s32 front_task_step;
extern void save_card_request_save();
extern void card_save_to_slot_0();
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern void card_screen_close(void);
extern s32 front_task_step;
extern void save_card_request_overwrite();
extern void card_save_to_slot_0();
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern void card_screen_close(void);
extern void save_card_request_save();
extern void card_screen_close(void);
extern void card_message_handle_input(void);
extern void boot_screen_step_set(s32);
extern s32 front_task_step;
extern s32 card_check_prompt_delay;
extern s32 save_card_step;

/* localdecomp:start func_003B39F8 */
extern s32 level_1_requested[];
extern s32 D_00143958[];
extern s32 level_current_gp_003AE098;
extern s32 level_current;
extern u8 level_1_visited;
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern void sound_group_volumes_rebuild(void);
extern void snd_queue_command_0b(s32);
extern void request_level_1(void);
/* Card prompt callback that carries on without the save operation: then either calls
   `request_level_1` or requests screen 6 with `level_current` as argument. */
void card_load_done(void) {
    level_1_requested[0] = 1;
    sound_group_volumes_rebuild();
    ((s32 (*)(s32))disc_read_update)(1);
    snd_queue_command_0b(D_00143958[0] == 0);
    {
    s32 level = level_current_gp_003AE098;
    if (level_current < 2 && level_1_visited == 0) {
        request_level_1();
        return;
    }
    game_mode_push(6, 2, 5, level, 0);
    }
}
/* localdecomp:end func_003B39F8 */

/* localdecomp:start func_003B3A80 */
__asm__(".extern D_001D545C_gp_003AE120, 4");
extern s32 level_1_requested[];
extern s32 D_00143958[];
extern s32 level_current_gp_003AE120;
extern s32 level_current;
extern u8 level_1_visited;
extern s32 boot_front_end_done;
extern s32 level_pending;
extern void sound_group_volumes_rebuild(void);
extern s32 disc_read_update(s32);
extern void snd_queue_command_0b(s32);
extern void request_level_1(void);
/* Like `card_load_done`, but ends the front-end main loop (`boot_front_end_done` = 1) with `level_current` copied
   to `level_pending`, unless `request_level_1` is called instead. */
void card_load_done_deferred(void) {
    s32 level;
    level_1_requested[0] = 1;
    sound_group_volumes_rebuild();
    disc_read_update(1);
    snd_queue_command_0b(D_00143958[0] == 0);
    level = level_current_gp_003AE120;
    if (level_current < 2 && level_1_visited == 0) {
        request_level_1();
        return;
    }
    *(volatile s32 *)&boot_front_end_done = 1;
    *(volatile s32 *)&level_pending = level;
}
/* localdecomp:end func_003B3A80 */
