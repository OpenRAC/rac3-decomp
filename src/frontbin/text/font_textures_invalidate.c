#include "common.h"
#include "names/frontbin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void font_textures_invalidate(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0038E138 */
extern s32 frame_counter[];
extern s32 font_upload_stamp;
/* Marks the font textures as stale so that the next `font_textures_upload` uploads them again. */
void font_textures_invalidate(void) { font_upload_stamp = frame_counter[0] - 1; }
/* localdecomp:end func_0038E138 */
