#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0038E5A8 */
extern s32 *D_001D55C4[];
/* Returns the number of glyphs in the current font (the word before its glyph table), or -1 if
   no font is selected. */
s32 func_0038E5A8(void) {
    s32 *glyphs = D_001D55C4[0];
    s32 count = -1;
    if (glyphs) count = glyphs[-1];
    return count;
}
/* localdecomp:end func_0038E5A8 */
