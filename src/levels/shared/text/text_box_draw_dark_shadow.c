#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/text/text_box_draw_dark_shadow.h"

/* localdecomp:start func_L01_00412D00 */
extern void text_box_draw(s32, long, s32, s32, unsigned long, s32, f32, f32);

/* Calls `text_box_draw` (probably a variant of the word-wrapped text box drawer) at scale 1
   with a half-opaque black shadow color. The fifth argument is ignored. */
void text_box_draw_dark_shadow(s32 box, s32 color, s32 str, s32 length, s32 unused, s32 g) {
    text_box_draw(box, color, str, length, 0x80000000, g, 1.0f, 1.0f);
}
/* localdecomp:end func_L01_00412D00 */

LINKER_REMNANT("asm/levels", func_L01_00412D30);
