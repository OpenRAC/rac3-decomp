#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/card_screen_load.h"
#include "structs/globals_save.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void card_screen_update(void);
extern void card_screen_close(void);
/* --- end of declarations from other files --- */

/* declarations of 3B3068.c's earlier functions (tools/port_from_us.py) */
extern s32 front_task_current;
extern s32 front_task_step;
extern void game_mode_pop(s32, s32);
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern void card_message_handle_input(void);

/* localdecomp:start func_003B3B08 */
extern void save_card_request_load();
extern void card_load_from_slot_0();
extern void card_load_done();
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


/* localdecomp:start func_003B3BA0 */
extern s32 card_load_prompt_delay;
extern void card_load_done_deferred();
extern void card_message_draw(void);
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
extern void card_screen_save_overwrite(void);
extern void card_screen_save(void);
extern void card_screen_load(void);
extern void card_screen_save_with_message(void);
extern void card_screen_load_with_message_003B3CC8(void);
extern void card_screen_wait(void);
extern void card_screen_recheck(void);
extern void card_screen_run_callback(void);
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
/* Ends the current front-end task. */
void card_screen_close(void) {
    front_task_current = 0;
}
/* localdecomp:end func_003B3D90 */
