#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/video_dec_error_callback.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 video_dec_error_callback();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B2D90 */
extern s32 libc_printf(void *, s32);
extern u8 video_dec_error_format[];
 
/* MPEG error callback: prints the error message and returns 1. */
s32 video_dec_error_callback(s32 mpeg, void *error_data) {
    libc_printf(video_dec_error_format, *(s32 *)((u8 *)error_data + 0x4));
    return 1;
}
/* localdecomp:end func_003B2D90 */
