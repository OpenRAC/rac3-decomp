#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/options_apply_display_mode.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 language_name_text_id(void);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void save_screen_set_mode(s32);
extern void options_apply_display_mode(void);


/* `options_apply_display_mode`: from the US C of func_003B0F58 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags. */


/* localdecomp:start func_003B6438 */
extern void packet_wait_flags(s32);
extern void front_video_reset_gs_mode(void);
extern s32 display_wide_buffer_enabled[];
extern void gfx_init_buffers(s32, s32, s32, s32, s32, s32);
/* Sets up the display buffers again after a display mode change: 0x280 wide when `display_wide_buffer_enabled` is
   set, else 0x200. */
void options_apply_display_mode(void)
{
  unsigned int new_var;
  if (new_var)
  {
    packet_wait_flags(1);
    front_video_reset_gs_mode();
    new_var = display_wide_buffer_enabled[0];
  }
  else
  {
    packet_wait_flags(1);
    front_video_reset_gs_mode();
    new_var = display_wide_buffer_enabled[0];
  }
  if (new_var != 0)
  {
    gfx_init_buffers(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
  }
  else
  {
    gfx_init_buffers(0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
  }
}
/* localdecomp:end func_003B6438 */

/* localdecomp:start func_003B64A8 */
/* First C switch: its jump table comes from gcc now (tools/migrate_jtbls.py). */
extern u8 current_language[];
/* Returns the text id of the current language's name. */
s32 language_name_text_id(void) {
    switch (current_language[0]) {
    case 2: return 0x151;
    case 3: return 0x153;
    case 4: return 0x152;
    case 5: return 0x154;
    case 6: case 7: return 0x150;
    case 0: case 1: default: return 0x150;
    }
}
/* localdecomp:end func_003B64A8 */

/* localdecomp:start func_003B6508 */
extern s32 save_screen_mode;
/* Sets the mode of the save slot screen: 0 save, 1 load; 2 and 3 are further save variants. */
void save_screen_set_mode(s32 mode) { save_screen_mode = mode; }
/* localdecomp:end func_003B6508 */

/* localdecomp:start func_003B6510 */
extern s32 save_card_message_active(void);
extern void boot_screen_step_set(s32);
extern s32 save_card_next_step;
/* Save completion callback: sets the save screen to state 5 if card flag 0x40 is set, else moves
   the boot screen loop to step 1. */
void save_screen_new_game_done(void) {
    if (save_card_message_active()) save_card_next_step = 5;
    else boot_screen_step_set(1);
}
/* localdecomp:end func_003B6510 */
