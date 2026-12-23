#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/front_movie_audio_send_mode4_empty.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B0048.c's earlier functions */
extern s32 front_movie_audio_send_mode4_empty(void);

/* localdecomp:start func_003B0BB0 */
/* Does nothing (the send routine for stream type 4). */
s32 front_movie_audio_send_mode4_empty(void) {
}
/* localdecomp:end func_003B0BB0 */
