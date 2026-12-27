#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/text/text_width_font1.h"

/* localdecomp:start func_L01_004126A8 */
extern void font_get_line_metrics();

/* Forwards its arguments unchanged to `font_get_line_metrics`, the glyph height query. */
void font_get_line_metrics_forward_level(void) {
    font_get_line_metrics();
}
/* localdecomp:end func_L01_004126A8 */

/* localdecomp:start func_L01_004126C8 */
extern void font_colour_codes_enable_004126C8(s32);

/* from rac2-decomp's func_0034F3B8, renamed */
void font_color_codes_on_level(void) {
    font_colour_codes_enable_004126C8(1);
}
/* localdecomp:end func_L01_004126C8 */

/* localdecomp:start func_L01_004126E8 */
extern void font_colour_codes_enable_004126E8();

/* Sets the byte flag `font_colour_codes_enabled_level` to 0. */
void font_color_codes_off_level(void) {
    font_colour_codes_enable_004126E8(0);
}
/* localdecomp:end func_L01_004126E8 */

/* localdecomp:start func_L01_00412708 */
extern void font_string_width_00412708(f32);

/* Calls `font_string_width`, the text width routine, at scale 1.0; the string and length pass straight
   through. */
void font_string_width_unscaled(void) {
    font_string_width_00412708(1.0f);
}
/* localdecomp:end func_L01_00412708 */

LINKER_REMNANT("asm/levels", func_L01_00412730);

/* localdecomp:start func_L01_00412750 */
extern s32 font_current_index_level;
extern void font_select(s32);
extern s32 font_string_width(u8 *str, s32 len, f32 scale);

/* Returns the width in pixels of the first len characters of str in font 1 at scale 1.0, then
   restores the previously selected font. */
s32 text_width_font1(u8 *str, s32 len) {
    s32 previous_font = font_current_index_level;
    s32 width;

    font_select(1);
    width = font_string_width(str, len, 1.0f);
    font_select(previous_font);
    return width;
}
/* localdecomp:end func_L01_00412750 */

LINKER_REMNANT("asm/levels", func_L01_004127B8);

/* localdecomp:start func_L01_004127C0 */
extern void font_string_width_004127C0();

/* Forwards its arguments unchanged to `font_string_width`, the text width routine. */
void text_width_font1_forward(void) {
    font_string_width_004127C0();
}
/* localdecomp:end func_L01_004127C0 */

LINKER_REMNANT("asm/levels", func_L01_004127E0);

/* localdecomp:start func_L01_004127E8 */
extern void font_string_width_004127E8();

/* Forwards its arguments unchanged to `font_string_width`, the text width routine. */
void text_width_font2_forward(void) {
    font_string_width_004127E8();
}
/* localdecomp:end func_L01_004127E8 */

LINKER_REMNANT("asm/levels", func_L01_00412808);

/* localdecomp:start func_L01_00412810 */
extern void font_string_width_00412810();

/* Forwards its arguments unchanged to `font_string_width`, the text width routine. */
void text_width_font3_forward(void) {
    font_string_width_00412810();
}
/* localdecomp:end func_L01_00412810 */
