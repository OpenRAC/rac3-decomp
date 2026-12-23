#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/text/font_textures_invalidate.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void font_textures_invalidate(void);
/* --- end of declarations from other files --- */

/* declarations of 38E488.c's earlier functions */
extern s32 font_upload_stamp;
extern u8 *font_active_pages;
extern u8 *font_active_palettes;
extern s32 font_current_index;
extern s32 font_decode_char(u8 *p, s32 off, s32 *out);

extern s32 frame_counter_total[];

/* localdecomp:start func_0038E518 */
extern s32 frame_counter_total[];
extern s32 font_upload_stamp;
/* Marks the uploaded fonts as out of date, so the next `font_textures_upload` call uploads them again. */
void font_textures_invalidate(void) { font_upload_stamp = frame_counter_total[0] - 1; }
/* localdecomp:end func_0038E518 */
