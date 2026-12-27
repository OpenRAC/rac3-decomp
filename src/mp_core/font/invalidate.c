#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_invalidate_fonts(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_invalidate_fonts */
extern s32 mp_frame_number[];
extern s32 mp_font_upload_frame;
/* Backdate the upload stamp so the next text draw reloads both fonts. */
void mp_invalidate_fonts(void) { mp_font_upload_frame = mp_frame_number[0] - 1; }
/* localdecomp:end mp_invalidate_fonts */
