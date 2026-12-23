#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/gameplay/game_mode_is_pending.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 screen_is_pending(s32);
/* --- end of declarations from other files --- */

/* declarations of 3A0EC0.c's earlier functions (tools/port_from_us.py) */
extern s32 game_mode;
extern s32 game_mode_pending_003A1148;
extern s32 game_mode_previous;
extern s32 game_mode_change_delay;
extern s32 game_mode_arg;
extern s32 game_mode_arg_second;
extern u8 *game_mode_done_flag;
extern f32 render_view_fov_tangent[];
extern void finish_movie_playback(void);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);
extern void view_projection_setup();
extern void queue_movie();
extern void card_screen_open();
extern s32 game_mode_change_delay;

/* localdecomp:start func_003A12A8 */
extern s32 game_mode_pending[];

/* Returns whether the pending game mode change is to the given mode. */
s32 screen_is_pending(s32 mode) {
    return game_mode_pending[0] == mode;
}
/* localdecomp:end func_003A12A8 */
