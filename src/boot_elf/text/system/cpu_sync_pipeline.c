#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/cpu_sync_pipeline.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void screen_change_apply(void);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/boot_elf/handwritten", func_003A1000);

ASM_FUNC("asm/boot_elf/handwritten", func_003A1018);

ASM_FUNC("asm/boot_elf/handwritten", func_003A1040);

ASM_FUNC("asm/boot_elf/handwritten", func_003A1070);

ASM_FUNC("asm/boot_elf/handwritten", func_003A1080);

/* localdecomp:start func_003A1090 */
#include "cpu.h"
/* Waits for the CPU pipeline to drain (the sync.p instruction). */
void cpu_sync_pipeline(void) {
    CpuSyncP();
}
/* localdecomp:end func_003A1090 */

ASM_FUNC("asm/boot_elf/handwritten", func_003A10A0);

ASM_FUNC("asm/boot_elf/handwritten", func_003A10C8);

ASM_FUNC("asm/boot_elf/handwritten", func_003A1108);

/* localdecomp:start func_003A1140 */
/* Does nothing. */
s32 func_003A1140(void) {
}
/* localdecomp:end func_003A1140 */

extern s32 game_mode;
extern s32 game_mode_pending;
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
/* localdecomp:start func_003A1148 */
/* from frontbin's func_003A0D48 */
extern s32 game_mode;
extern s32 game_mode_pending;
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
/* Applies a pending game mode change, once the delay in `game_mode_change_delay` has counted down. It runs the
   leaving steps for mode 1 and the entry steps for modes 1 and 18, sets the requester's done
   flag and makes the pending mode current. */
void screen_change_apply(void) {
    s32 current_mode = game_mode;
    s32 delay;
    u8 *done_flag;
    s32 new_mode;
    game_mode_previous = current_mode;
    if (game_mode_pending == -2) return;
    delay = game_mode_change_delay;
    if (delay > 0) {
        game_mode_change_delay = delay - 1;
        return;
    }
    switch (current_mode) {
    case 1:
        finish_movie_playback();
        render_view_fov_tangent[0] = 0.62f;
        camera_fov_set(0, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
        view_projection_setup();
        break;
    case 0:
    case 2:
    case 4:
    case 18:
        break;
    }
    switch (game_mode_pending) {
    case 1:
        queue_movie(game_mode_arg_second);
        done_flag = game_mode_done_flag;
        break;
    case 18:
        card_screen_open(game_mode_arg);
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    default:
        done_flag = game_mode_done_flag;
        break;
    }
    if (done_flag) *done_flag = 1;
    new_mode = game_mode_pending;
    game_mode_pending = -2;
    game_mode = new_mode;
    game_mode_done_flag = 0;
}
/* localdecomp:end func_003A1148 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A1290);

/* localdecomp:start func_003A12A0 */
extern s32 game_mode_change_delay;
/* Sets how many updates to wait before the pending game mode change is applied. */
void screen_change_set_delay(s32 frames) {
    game_mode_change_delay = frames;
}
/* localdecomp:end func_003A12A0 */
