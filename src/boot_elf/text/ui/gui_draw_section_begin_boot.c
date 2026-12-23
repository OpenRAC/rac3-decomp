#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_draw_section_begin_boot.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void gui_screen_metrics_setup(s32);
/* --- end of declarations from other files --- */

/* declarations of 3E73F8.c's earlier functions (tools/port_from_us.py) */
extern f32 render_view_state[];
extern f32 gui_saved_fov_tangent;
extern s32 gui_saved_font_index;
extern s32 font_current_index;
extern void view_projection_setup();
extern void packet_set_gs_register(s32, unsigned long);
extern s32 gui_saved_font_index;
extern f32 gui_saved_fov_tangent;
extern f32 render_view_fov_tangent[];
extern void font_select();
extern void view_projection_setup();

/* localdecomp:start func_003E75D0 */
extern void begin_dma_section();
 
/* Opens a DMA chain section with argument 0. */
void gui_draw_section_begin_front(void) {
    begin_dma_section(0);
}
/* localdecomp:end func_003E75D0 */

/* localdecomp:start func_003E75F0 */
extern void dma_close_draw_section();
 
/* Closes the current DMA chain section. */
void gui_draw_section_end(void) {
    dma_close_draw_section();
}
/* localdecomp:end func_003E75F0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E7610);

/* Ps2EeAs is one pass: it must know these are 4-byte gp objects before their first use
   (as src/frontbin/3E7188.c tells it). */
__asm__(".extern D_001D9698, 4");
__asm__(".extern D_001D969C, 4");
__asm__(".extern D_001D96A0, 4");
__asm__(".extern D_001D96A4, 4");
__asm__(".extern D_001D96A8, 4");
__asm__(".extern D_001D96AC, 4");
extern f32 gui_screen_width;
extern f32 gui_screen_height;
extern f32 gui_layout_width;
extern f32 gui_layout_height;
extern f32 gui_screen_scale_x;
extern f32 gui_screen_scale_y;
/* localdecomp:start func_003E7620 */
extern f32 gui_screen_width;
extern f32 gui_screen_height;
extern f32 gui_layout_width;
extern f32 gui_layout_height;
extern f32 gui_screen_scale_x;
extern f32 gui_screen_scale_y;
/* Recomputes the two GUI screen scale factors: stored width over the mode's width, and stored
   height over the mode's height. Taken from rac4-decomp's func_00501988. */
void gui_screen_update_scale_front(void) {
    f32 width = gui_screen_width;
    f32 mode_width = gui_layout_width;
    f32 height = gui_screen_height;
    f32 mode_height = gui_layout_height;
    gui_screen_scale_x = width / mode_width;
    gui_screen_scale_y = height / mode_height;
}
/* localdecomp:end func_003E7620 */

/* localdecomp:start func_003E7658 */
extern f32 gui_screen_scale_x;
extern f32 gui_screen_scale_y;
/* Returns the two GUI screen scale factors through the pointers. */
void gui_screen_get_scale_front(f32 *scale_x, f32 *scale_y) { *scale_x = gui_screen_scale_x; *scale_y = gui_screen_scale_y; }
/* localdecomp:end func_003E7658 */

/* localdecomp:start func_003E7670 */
__asm__(".extern D_001D9688, 4");
__asm__(".extern D_001D968C, 4");
__asm__(".extern D_001D9690, 4");
__asm__(".extern D_001D9694, 4");
__asm__(".extern D_001D96B0, 4");
__asm__(".extern D_001D96B4, 4");
extern f32 gui_draw_scale_x;
extern f32 gui_draw_scale_y;
extern s32 gui_draw_offset_x;
extern s32 gui_draw_offset_y;
extern f32 gui_font_line_height;
extern f32 gui_font_center_offset;
extern void font_get_line_metrics_forward(f32 *, f32 *, s32);
/* Sets up the GUI screen dimensions: 512 wide and 416 (mode 0) or 448 (mode 1) high, unit scales
   and zero offsets, then derives two vertical text metrics from the current font. The frontbin
   copy is func_003E72B8 (src/frontbin/3E7188.c). */
void gui_screen_metrics_setup(s32 mode) {
    f32 metrics[2];
    gui_draw_scale_x = 1.0f;
    gui_draw_scale_y = 1.0f;
    gui_draw_offset_x = 0;
    gui_draw_offset_y = 0;
    gui_screen_width = 512.0f;
    switch (mode) {
    case 0:
        gui_layout_width = 512.0f;
        gui_screen_height = 416.0f;
        gui_layout_height = 416.0f;
        break;
    case 1:
        gui_layout_width = 512.0f;
        gui_screen_height = 448.0f;
        gui_layout_height = 448.0f;
        break;
    }
    gui_screen_update_scale_front();
    metrics[1] = metrics[0] = 0.0f;
    font_get_line_metrics_forward(&metrics[0], &metrics[1], 1);
    gui_font_line_height = metrics[0] * 1.0769231f / gui_screen_height;
    gui_font_center_offset = (metrics[1] + metrics[0] * 0.5f) * 1.0769231f / gui_screen_height;
}
/* localdecomp:end func_003E7670 */
