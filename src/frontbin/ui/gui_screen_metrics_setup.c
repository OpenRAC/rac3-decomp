#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_screen_metrics_setup.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void gui_screen_metrics_setup(s32);
extern void gui_draw_begin_front();
extern void gui_draw_end_front(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003E7188 */
extern f32 front_render_view[];
extern f32 gui_saved_fov_tangent;
extern s32 gui_saved_font_index;
extern s32 font_current_index;
extern void view_projection_setup();
extern void packet_set_gs_register(s32, unsigned long);
/* Prepares for GUI drawing: saves the view's value at `front_render_view`+0xB0 (probably the horizontal
   half-angle tangent), sets it to 0.62, rebuilds the projection, sets GS register 0x47 and saves
   the current font. */
void gui_draw_begin_front(void) {
    gui_saved_fov_tangent = front_render_view[0xB0/4];
    front_render_view[0xB0/4] = 0.62f;
    view_projection_setup();
    packet_set_gs_register(0x47, 0x33001);
    gui_saved_font_index = font_current_index;
}
/* localdecomp:end func_003E7188 */

/* localdecomp:start func_003E71E0 */
extern s32 gui_saved_font_index;
extern f32 gui_saved_fov_tangent;
extern f32 render_view_fov_tangent[];
extern void font_select();
extern void view_projection_setup();
/* Undoes the GUI drawing setup: reselects the saved font, restores the saved view value and
   rebuilds the projection. */
void gui_draw_end_front(void) {
    font_select(gui_saved_font_index);
    render_view_fov_tangent[0] = gui_saved_fov_tangent;
    view_projection_setup();
}
/* localdecomp:end func_003E71E0 */

extern void begin_dma_section();
/* localdecomp:start func_003E7218 */
/* Calls `begin_dma_section` with 0, which resets the per-frame effect texture state. */
void gui_draw_section_begin_front(void) {
    begin_dma_section(0);
}
/* localdecomp:end func_003E7218 */

extern void dma_close_draw_section();
/* localdecomp:start func_003E7238 */
/* Calls `dma_close_draw_section`, which flushes the queued GIF drawing. */
void gui_draw_section_end(void) {
    dma_close_draw_section();
}
/* localdecomp:end func_003E7238 */

LINKER_REMNANT("asm/remnants", func_003E7258);

extern f32 gui_screen_width;
extern f32 gui_screen_height;
extern f32 gui_reference_width;
extern f32 gui_reference_height;
extern f32 gui_screen_scale_x;
extern f32 gui_screen_scale_y;
/* localdecomp:start func_003E7268 */
/* Ported from rac4-decomp/src/game/00501988.c. */
__asm__(".extern D_001D9698, 4");
__asm__(".extern D_001D969C, 4");
__asm__(".extern D_001D96A0, 4");
__asm__(".extern D_001D96A4, 4");
__asm__(".extern D_001D96A8, 4");
__asm__(".extern D_001D96AC, 4");
extern f32 gui_screen_width;
extern f32 gui_screen_height;
extern f32 gui_reference_width;
extern f32 gui_reference_height;
extern f32 gui_screen_scale_x;
extern f32 gui_screen_scale_y;
/* Recomputes the GUI's two scale factors: screen width over reference width, and screen height
   over reference height. */
void gui_screen_update_scale_front(void) {
    f32 screen_width = gui_screen_width;
    f32 reference_width = gui_reference_width;
    f32 screen_height = gui_screen_height;
    f32 reference_height = gui_reference_height;
    gui_screen_scale_x = screen_width / reference_width;
    gui_screen_scale_y = screen_height / reference_height;
}
/* localdecomp:end func_003E7268 */

/* PAL candidate for `gui_screen_get_scale_front` (US draft of rac3-uya-decomp func_003E1D50).

   Retail reaches `gui_screen_scale_x`/`gui_screen_scale_y` through $gp (lwc1 $f0, -0x3208($gp)),
   which is SN's assembler (Ps2EeAs) using $gp for a global it knows to be
   small. Ps2EeAs is single pass, so the size has to be known before the use:
   gcc's own .extern hints come at the end of the file, too late. The size
   hints below (the project's documented Option A pattern) tell Ps2EeAs the
   two globals are 4-byte objects before the function is assembled. */

/* localdecomp:start func_003E72A0 */
__asm__(".extern D_001D96A8, 4");
__asm__(".extern D_001D96AC, 4");
extern f32 gui_screen_scale_x;
extern f32 gui_screen_scale_y;
/* Returns the GUI's horizontal and vertical screen scale factors. */
void gui_screen_get_scale_front(f32 *out_x_scale, f32 *out_y_scale) { *out_x_scale = gui_screen_scale_x; *out_y_scale = gui_screen_scale_y; }
/* localdecomp:end func_003E72A0 */

/* localdecomp:start func_003E72B8 */
__asm__(".extern D_001D9688, 4");
__asm__(".extern D_001D968C, 4");
__asm__(".extern D_001D9690, 4");
__asm__(".extern D_001D9694, 4");
__asm__(".extern D_001D96B0, 4");
__asm__(".extern D_001D96B4, 4");
extern f32 gui_width_scale;
extern f32 gui_height_scale;
extern s32 gui_offset_x;
extern s32 gui_offset_y;
extern f32 gui_font_line_height;
extern f32 gui_font_center_offset;
extern void font_get_line_metrics_forward(f32 *, f32 *, s32);
/* Sets up the GUI's screen metrics for video mode 0 (512 x 416) or 1 (512 x 448): the screen and
   reference sizes, the scale factors and two screen-relative values derived from what
   `font_get_line_metrics_forward` returns (probably font metrics). */
void gui_screen_metrics_setup(s32 mode) {
    f32 metrics[2];
    gui_width_scale = 1.0f;
    gui_height_scale = 1.0f;
    gui_offset_x = 0;
    gui_offset_y = 0;
    gui_screen_width = 512.0f;
    switch (mode) {
    case 0:
        gui_reference_width = 512.0f;
        gui_screen_height = 416.0f;
        gui_reference_height = 416.0f;
        break;
    case 1:
        gui_reference_width = 512.0f;
        gui_screen_height = 448.0f;
        gui_reference_height = 448.0f;
        break;
    }
    gui_screen_update_scale_front();
    metrics[1] = metrics[0] = 0.0f;
    font_get_line_metrics_forward(&metrics[0], &metrics[1], 1);
    gui_font_line_height = metrics[0] * 1.0769231f / gui_screen_height;
    gui_font_center_offset = (metrics[1] + metrics[0] * 0.5f) * 1.0769231f / gui_screen_height;
}
/* localdecomp:end func_003E72B8 */
