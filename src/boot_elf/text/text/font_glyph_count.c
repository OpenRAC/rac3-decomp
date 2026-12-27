#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0038E5A8 */
extern s32 *font_current_glyphs[];
/* Returns the number of glyphs in the current font (the word before its glyph table), or -1 if
   no font is selected. */
s32 font_glyph_count(void) {
    s32 *glyphs = font_current_glyphs[0];
    s32 count = -1;
    if (glyphs) count = glyphs[-1];
    return count;
}
/* localdecomp:end func_0038E5A8 */
