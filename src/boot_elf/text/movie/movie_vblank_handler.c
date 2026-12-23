#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/movie_vblank_handler.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void movie_display_start(s32);
extern void movie_display_stop(void);
extern void movie_vsync_handler();
/* --- end of declarations from other files --- */

ASM_FUNC("asm/boot_elf/handwritten", func_003B1118);

/* localdecomp:start func_003B1308 */
#include "cpu.h"
extern volatile s32 movie_frame_release_pending;
__asm__(".extern D_001DA0D8, 16");
extern volatile s32 *movie_vo_buf;
extern s32 movie_vblank_handler(void);

/* GIF DMA completion handler for movie playback: if `movie_frame_release_pending` is set, releases the frame at the
   head of the output queue and clears the flag. */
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
/* localdecomp:end func_003B1308 */

/* localdecomp:start func_003B1348 */
extern s32 sce_gs_sync_v(s32);
extern s32 video_wide_buffer;
extern volatile s32 movie_display_enabled_003B1348[];
extern volatile s32 movie_display_field_count[];
/* Waits until the field reported by `sce_gs_sync_v` differs from `field` (or `video_wide_buffer` is set),
   then turns on movie frame display. */
void movie_display_start(s32 field) {
    while (sce_gs_sync_v(0) == field && video_wide_buffer == 0) {
    }
    movie_display_enabled_003B1348[0] = 1;
    movie_display_field_count[0] = 0;
}
/* localdecomp:end func_003B1348 */

/* localdecomp:start func_003B1398 */
extern s32 movie_display_enabled[];

/* Turns movie frame display off by clearing `movie_display_enabled`. */
void movie_display_stop(void) {
    movie_display_enabled[0] = 0;
}
/* localdecomp:end func_003B1398 */
