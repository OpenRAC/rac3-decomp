#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_draw_begin_boot.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void gui_draw_begin_front();
extern void gui_draw_end_front(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003E7540 */
extern f32 render_view_state[];
extern f32 gui_saved_fov_tangent;
extern s32 gui_saved_font_index;
extern s32 font_current_index;
extern void view_projection_setup();
extern void packet_set_gs_register(s32, unsigned long);
/* Begins GUI drawing: saves the view field at +0xB0 (probably the field of view) and sets it to
   0.62, rebuilds the view, sets the pixel tests and remembers the current font. */
void gui_draw_begin_front(void) {
    gui_saved_fov_tangent = render_view_state[0xB0/4];
    render_view_state[0xB0/4] = 0.62f;
    view_projection_setup();
    packet_set_gs_register(0x47, 0x33001);
    gui_saved_font_index = font_current_index;
}
/* localdecomp:end func_003E7540 */

/* localdecomp:start func_003E7598 */
extern s32 gui_saved_font_index;
extern f32 gui_saved_fov_tangent;
extern f32 render_view_fov_tangent[];
extern void font_select();
extern void view_projection_setup();
/* Ends GUI drawing: restores the font and the saved view value and rebuilds the view. */
void gui_draw_end_front(void) {
    font_select(gui_saved_font_index);
    render_view_fov_tangent[0] = gui_saved_fov_tangent;
    view_projection_setup();
}
/* localdecomp:end func_003E7598 */
