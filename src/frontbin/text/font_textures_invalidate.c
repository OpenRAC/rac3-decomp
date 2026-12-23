#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/text/font_textures_invalidate.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void font_textures_invalidate(void);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0038E138 */
extern s32 frame_counter[];
extern s32 frame_counter[];
extern s32 font_upload_stamp;
/* Marks the font textures as stale so that the next `font_textures_upload` uploads them again. */
void font_textures_invalidate(void) { font_upload_stamp = frame_counter[0] - 1; }
/* localdecomp:end func_0038E138 */
