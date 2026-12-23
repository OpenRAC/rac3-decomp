#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L01_00412BB0);

/* localdecomp:start func_L01_00412BC0 */
extern void font_draw_string(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);

/* Draws len characters of str in the given color with its top left at (x, y), scaled by z in
   both directions, without a drop shadow. */
void font_print_scaled_no_shadow(s32 color, s32 str, s32 len, f32 x, f32 y, f32 scale) {
    font_draw_string(x, y, scale, scale, color, str, len, 0, 0, 0x80000000, 0.0f, 0.0f);
}
/* localdecomp:end func_L01_00412BC0 */

LINKER_REMNANT("asm/levels", func_L01_00412BF8);
