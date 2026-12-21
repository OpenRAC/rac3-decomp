#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void mp_invalidate_fonts(void);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_invalidate_fonts */
extern s32 mp_frame_number[];
extern s32 mp_font_upload_frame;
/* mp_invalidate_fonts: Backdate the upload stamp so the next text draw reloads both fonts. */
void mp_invalidate_fonts(void) { mp_font_upload_frame = mp_frame_number[0] - 1; }
/* localdecomp:end mp_invalidate_fonts */
