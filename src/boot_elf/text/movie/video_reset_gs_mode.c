#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/video_reset_gs_mode.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

extern s32 display_is_50hz[];
extern s32 video_wide_buffer;
extern void reset_vif1_gif(void);
extern void sceGsResetGraph(s32, s32, s32, s32);
/* localdecomp:start func_00391708 */
/* Resets the GS video mode: 480p when the progressive flag (`video_wide_buffer`) is set, otherwise
   interlaced PAL or NTSC depending on `display_is_50hz`[0]. A nonzero `display_is_50hz`[0] also clears the
   progressive flag. */
void front_video_reset_gs_mode(void) {
    reset_vif1_gif();
    if (display_is_50hz[0]) video_wide_buffer = 0;
    if (video_wide_buffer) sceGsResetGraph(0, 0, 0x50, 1);
    else sceGsResetGraph(0, 1, display_is_50hz[0] ? 3 : 2, 0);
}
/* localdecomp:end func_00391708 */
