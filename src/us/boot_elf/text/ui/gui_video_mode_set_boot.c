#include "common.h"
#include "names/us/boot_elf.h"

/*
 * NTSC-U version of `gui_screen_metrics_setup` in
 * src/boot_elf/text/ui/gui_draw_section_begin_boot.c: (boot_elf).
 */
extern f32 gui_screen_width_us;
extern f32 D_U_001D96DC;
extern f32 D_U_001D96E0;
extern f32 gui_layout_height_us;
__asm__(".extern D_U_001D96D8, 4");
__asm__(".extern D_U_001D96DC, 4");
__asm__(".extern D_U_001D96E0, 4");
__asm__(".extern D_U_001D96E4, 4");

/* localdecomp:start func_U_003E7528 */
__asm__(".extern D_U_001D96C8, 4");
__asm__(".extern D_U_001D96CC, 4");
__asm__(".extern D_U_001D96D0, 4");
__asm__(".extern D_U_001D96D4, 4");
__asm__(".extern D_U_001D96F0, 4");
__asm__(".extern D_U_001D96F4, 4");
extern f32 gui_draw_scale_x_us;
extern f32 gui_draw_scale_y_us;
extern s32 gui_draw_offset_x_us;
extern s32 gui_draw_offset_y_us;
extern f32 gui_font_line_height_us;
extern f32 gui_font_center_offset_us;
extern void gui_screen_update_scale_front(void);
extern void font_get_line_metrics_forward(f32 *, f32 *, s32);
/* Sets up the GUI's screen metrics for video mode 0 (512 x 416) or 1 (512 x 448): the screen and
   reference sizes, the scale factors and two screen-relative values derived from what
   `font_get_line_metrics_forward` returns (probably font metrics). */
void gui_screen_metrics_setup(s32 mode) {
    f32 v[2];
    gui_draw_scale_x_us = 1.0f;
    gui_draw_scale_y_us = 1.0f;
    gui_draw_offset_x_us = 0;
    gui_draw_offset_y_us = 0;
    gui_screen_width_us = 512.0f;
    switch (mode) {
    case 0:
        D_U_001D96E0 = 512.0f;
        D_U_001D96DC = 416.0f;
        gui_layout_height_us = 416.0f;
        break;
    case 1:
        D_U_001D96E0 = 512.0f;
        D_U_001D96DC = 448.0f;
        gui_layout_height_us = 448.0f;
        break;
    }
    gui_screen_update_scale_front();
    v[1] = v[0] = 0.0f;
    font_get_line_metrics_forward(&v[0], &v[1], 1);
    gui_font_line_height_us = v[0] / D_U_001D96DC;
    gui_font_center_offset_us = (v[1] + v[0] * 0.5f) / D_U_001D96DC;
}
/* localdecomp:end func_U_003E7528 */
