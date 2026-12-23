#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/movie_vblank_handler.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void movie_display_start(s32);
extern void movie_display_stop(void);
extern void movie_vsync_handler();
/* --- end of declarations from other files --- */

ASM_FUNC("asm/handwritten", func_003B0D60);

/* localdecomp:start func_003B0F50 */
#include "cpu.h"
extern volatile s32 movie_frame_release_pending;
__asm__(".extern D_001DA0D8, 16");
extern volatile s32 *movie_vo_buf;

s32 movie_vblank_handler(void);

/* Vertical blank handler of the movie player: when `movie_frame_release_pending` is set, drops the oldest frame
   from the decoded frame queue and clears the flag. Returns 0. */
s32 movie_vblank_handler(void) {
    extern void vo_buf_dec_count(volatile s32 *);

    if (movie_frame_release_pending) {
        vo_buf_dec_count(movie_vo_buf);
        movie_frame_release_pending = 0;
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
/* localdecomp:end func_003B0F50 */

/* localdecomp:start func_003B0F90 */
extern s32 sce_gs_sync_v(s32);
extern s32 display_wide_buffer_enabled;
extern volatile s32 movie_display_enabled_003B0F90[];
extern volatile s32 movie_vsync_count[];
/* Starts showing movie frames. Unless the display mode flag `display_wide_buffer_enabled` is set, it first waits
   until `sce_gs_sync_v` (vertical sync) stops returning field, then sets `movie_display_enabled` and clears
   `movie_vsync_count`. */
void movie_display_start(s32 field) {
    while (sce_gs_sync_v(0) == field && display_wide_buffer_enabled == 0) {
    }
    movie_display_enabled_003B0F90[0] = 1;
    movie_vsync_count[0] = 0;
}
/* localdecomp:end func_003B0F90 */

/* localdecomp:start func_003B0FE0 */
extern s32 movie_display_enabled[];

/* Stops showing movie frames by clearing `movie_display_enabled`. */
void movie_display_stop(void) {
    movie_display_enabled[0] = 0;
}
/* localdecomp:end func_003B0FE0 */
