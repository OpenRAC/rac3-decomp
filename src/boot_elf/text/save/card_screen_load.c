#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/card_screen_load.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void card_screen_update(void);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void card_screen_close(void);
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
extern s32 front_task_step;
extern s8 save_card_is_load[];
extern s32 front_task_step;
extern void save_card_request_save();
extern void card_save_to_slot_0();
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern s32 front_task_step;
extern void save_card_request_overwrite();
extern void card_save_to_slot_0();
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern void save_card_request_save();
extern void card_message_handle_input(void);
extern void boot_screen_step_set(s32);
extern s32 front_task_step;
extern s32 card_check_prompt_delay;
extern s32 save_card_step;
extern s32 level_1_requested[];
extern s32 D_00143958[];
extern s32 level_current_gp_003AE098;
extern s32 level_current;
extern u8 level_1_visited;
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern void sound_group_volumes_rebuild(void);
extern void snd_queue_command_0b(s32);
extern void request_level_1(void);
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

/* localdecomp:start func_003B3B08 */
extern void save_card_request_load();
extern void card_load_from_slot_0();
extern void card_load_done();
extern s32 front_task_step;
/* Front-end task 3: starts the card prompt with `card_load_from_slot_0` and `card_load_done` as its two
   callbacks, requests screen 4, then finishes. */
void card_screen_load(void)
{
  s32 (*accept_callback)();
  s32 *step_ptr;
  s32 step;
  step = front_task_step;
  step_ptr = &front_task_step;
  switch (*step_ptr)
  {
    case 0:
      accept_callback = &card_load_from_slot_0;
      save_card_request_load(accept_callback, 0, &card_load_done);

    case 1:
      game_mode_push(4, 1, 1, 0, 0);
 do { } while (0);
      step = *step_ptr;
      step = (s32) (step + 1);
      front_task_step = step;
      return;

    case 2:
      card_screen_close();
      break;

  }

}
/* localdecomp:end func_003B3B08 */

/* PAL draft of `card_screen_load_with_message` (from the US draft of rac3-uya-decomp func_003B3A00, commit 13cf5c5),
   names moved to PAL addresses where known. The US call target func_003B3BF8 is `card_message_draw` in
   PAL (src/boot_elf/text/3B3B08.c has INCLUDE_ASM for it). */


/* localdecomp:start func_003B3BA0 */
extern s32 front_task_step;
extern s32 card_load_prompt_delay;
extern void save_card_request_load();
extern void card_load_from_slot_0();
extern void card_load_done_deferred();
extern void card_message_draw(void);
extern void card_message_handle_input(void);
extern void card_screen_close(void);
/* Front-end task 8: starts the card prompt with `card_load_from_slot_0` and `card_load_done_deferred` as callbacks,
   draws the prompt, accepts input after 30 frames, then finishes. */
void card_screen_load_with_message(void) {
    switch (front_task_step) {
    case 0:
        save_card_request_load(card_load_from_slot_0, 0, card_load_done_deferred);
        card_message_draw();
        card_load_prompt_delay = 30;
        front_task_step++;
        break;
    case 1:
        card_message_draw();
        { s32 frames_left = card_load_prompt_delay; if (frames_left > 0) { frames_left--; card_load_prompt_delay = frames_left; } card_load_prompt_delay = frames_left; if (frames_left == 0) card_message_handle_input(); }
        break;
    case 2:
        card_screen_close();
        break;
    }
}
/* localdecomp:end func_003B3BA0 */

/* localdecomp:start func_003B3C60 */
extern s32 front_task_step;
extern void card_screen_close(void);
/* Front-end task 5: waits two frames and finishes. */
void card_screen_wait(void) {
    switch (front_task_step) {
    case 0: front_task_step = 1; break;
    case 1: front_task_step = 2; break;
    case 2: card_screen_close(); break;
    }
}
/* localdecomp:end func_003B3C60 */

/* localdecomp:start func_003B3CC8 */
__asm__(".extern D_001D8888, 4");
extern s32 front_task_current;
extern void card_screen_save_overwrite(void);
extern void card_screen_save(void);
extern void card_screen_load(void);
extern void card_screen_save_with_message(void);
extern void card_screen_load_with_message_003B3CC8(void);
extern void card_screen_wait(void);
extern void card_screen_recheck(void);
extern void card_screen_run_callback(void);
extern void game_mode_pop(s32, s32);
/* Runs one step of the current front-end task (`front_task_current`, 1 to 8); with no task it asks to
   leave the current screen. */
void card_screen_update(void) {
    switch (front_task_current) {
    case 1:
        card_screen_save_overwrite();
        break;
    case 2:
        card_screen_save();
        break;
    case 3:
        card_screen_load();
        break;
    case 7:
        card_screen_save_with_message();
        break;
    case 8:
        card_screen_load_with_message_003B3CC8();
        break;
    case 5:
        card_screen_wait();
        break;
    case 4:
        card_screen_recheck();
        break;
    case 6:
        card_screen_run_callback();
        break;
    case 0:
    default:
        game_mode_pop(0, 0);
        break;
    }
}
/* localdecomp:end func_003B3CC8 */

/* localdecomp:start func_003B3D90 */
extern s32 front_task_current;
/* Ends the current front-end task. */
void card_screen_close(void) {
    front_task_current = 0;
}
/* localdecomp:end func_003B3D90 */
