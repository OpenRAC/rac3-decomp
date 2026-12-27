#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void font_textures_invalidate(void);
/* --- end of declarations from other files --- */

/* declarations of 38E488.c's earlier functions */
extern s32 font_upload_stamp;

extern s32 frame_counter_total[];

/* localdecomp:start func_0038E518 */
/* Marks the uploaded fonts as out of date, so the next `font_textures_upload` call uploads them again. */
void font_textures_invalidate(void) { font_upload_stamp = frame_counter_total[0] - 1; }
/* localdecomp:end func_0038E518 */
