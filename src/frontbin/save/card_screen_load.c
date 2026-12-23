#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/card_screen_load.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void card_screen_close(void);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern void wad_decompress(u8 *, u32);
extern void card_screen_update(void);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
void wad_decompress(u8 *, u32);
extern s32 *icon_source_get();
extern s32 *image_source_get();
typedef struct { u8 pad0[0x18]; u16 h18; u8 pad1a[0x12E]; s32 f148; u8 pad14c[0x18]; s32 f164; s32 f168; u8 pad16c[8]; s32 f174; } CardMessageCardState;


/* localdecomp:start func_003B3750 */
extern void save_card_request_load();
extern void card_load_from_slot_0();
extern void card_load_done();
extern s32 front_task_step;
/* Card screen 3: requests a load from slot 0, enters game mode 4, then closes the card screen. */
void card_screen_load(void)
{
  s32 (*on_start)();
  s32 *step_ptr;
  s32 step;
  step = front_task_step;
  step_ptr = &front_task_step;
  switch (*step_ptr)
  {
    case 0:
      on_start = &card_load_from_slot_0;
      save_card_request_load(on_start, 0, &card_load_done);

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
/* localdecomp:end func_003B3750 */

/* localdecomp:start func_003B37E8 */
extern s32 front_task_step;
extern s32 card_load_prompt_delay;
extern void save_card_request_load();
extern void card_load_from_slot_0();
extern void card_load_done_deferred();
extern void card_message_draw(void);
extern void card_message_handle_input(void);
extern void card_screen_close(void);
/* Card screen 8: requests a load from slot 0, shows the card message for 30 frames and then lets
   the player answer it. */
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
/* localdecomp:end func_003B37E8 */

/* localdecomp:start func_003B38A8 */
extern s32 front_task_step;
extern void card_screen_close(void);
/* Card screen 5: does nothing for two frames and then closes the card screen. */
void card_screen_wait(void) {
    switch (front_task_step) {
    case 0: front_task_step = 1; break;
    case 1: front_task_step = 2; break;
    case 2: card_screen_close(); break;
    }
}
/* localdecomp:end func_003B38A8 */

/* localdecomp:start func_003B3910 */
__asm__(".extern D_001D8888, 4");
extern s32 front_task_current;
extern void card_screen_save_overwrite(void);
extern void card_screen_save(void);
extern void card_screen_load(void);
extern void card_screen_save_with_message(void);
extern void card_screen_load_with_message_003B3910(void);
extern void card_screen_wait(void);
extern void card_screen_recheck(void);
extern void card_screen_run_callback(void);
extern s32 game_mode_pop(s32, s32);
/* Runs one frame of whichever memory card screen is open (`front_task_current`). With none open it leaves
   the current game mode. */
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
        card_screen_load_with_message_003B3910();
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
/* localdecomp:end func_003B3910 */

/* localdecomp:start func_003B39D8 */
extern s32 front_task_current;
/* Closes the memory card screen. */
void card_screen_close(void) {
    front_task_current = 0;
}
/* localdecomp:end func_003B39D8 */
