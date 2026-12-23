#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/video_dec_error_callback.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 video_dec_error_callback();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B29D8 */
extern s32 libc_printf(void *, s32);
extern u8 video_dec_error_format[];
 
/* MPEG decoder error callback: prints the error message. Returns 1. */
s32 video_dec_error_callback(s32 mpeg, void *error_data) {
    libc_printf(video_dec_error_format, *(s32 *)((u8 *)error_data + 0x4));
    return 1;
}
/* localdecomp:end func_003B29D8 */
