#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/popup_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B8A38.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void popup_draw();
extern s32 popup_closed;
extern s32 popup_kind;
extern s32 popup_left_label;
extern s32 popup_right_label;
extern s32 D_001D8BCC;
extern s8 prompt_draw_flag;
extern s32 popup_left_edge;
extern s32 popup_right_edge;

extern void font_select(s32);
extern s32 text_get(s32);
extern void font_set_window_forward(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void gui_draw_framed_message(void *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
extern s32 popup_closed;
extern s32 popup_kind;
extern s32 popup_left_label;
extern s32 popup_right_label;
extern s32 D_001D8BCC;
extern s8 prompt_draw_flag;
extern s32 popup_left_edge;
extern s32 popup_right_edge;
extern f32 gui_aspect_scale_x;
extern s32 gui_widescreen_enabled;
/* localdecomp:start func_003B98A0 */
__asm__(".extern D_001D8BBC, 4");
__asm__(".extern D_001D8BB8, 4");
__asm__(".extern D_001D8BC4, 4");
__asm__(".extern D_001D8BC8, 4");
__asm__(".extern D_001D8BCC, 4");
__asm__(".extern D_001D8BD0, 1");
__asm__(".extern D_001D8BDC, 4");
__asm__(".extern D_001D8BE0, 4");
extern void font_select(s32);
extern s32 text_get(s32);
extern void font_set_window_forward(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void gui_draw_framed_message(void *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
extern s32 popup_closed;
extern s32 popup_kind;
extern s32 popup_left_label;
extern s32 popup_right_label;
extern s32 D_001D8BCC;
extern s8 prompt_draw_flag;
extern s32 popup_left_edge;
extern s32 popup_right_edge;
extern f32 gui_aspect_scale_x;
extern s32 gui_widescreen_enabled;
/* Draws the open popup: its box, body text and button labels, using default texts for the ones
   not given. */
void popup_draw(void) {
    s16 box[16];
    s32 alpha;
    if (popup_closed == 1) return;
    font_select(1);
    switch (popup_kind) {
    case 0: {
        char *left_label, *right_label, *body;
        { f32 z0 = 0.0f, z1 = 0.0f; alpha = (s32)(gui_aspect_scale_x * 100.0f + 0.5f + (gui_widescreen_enabled == 1 ? z0 : z1)); }
        font_set_window_forward(box, 0xF0, 0x1E0, popup_left_edge, popup_right_edge, 0x100, alpha, 0x10, 3);
        if ((left_label = (char *)popup_left_label) == 0) left_label = (char *)text_get(0x8E2);
        if ((right_label = (char *)popup_right_label) == 0) right_label = (char *)text_get(0x8DF);
        if ((body = (char *)D_001D8BCC) == 0) body = (char *)text_get(0x17C);
        gui_draw_framed_message(box, 0x8066CCFF, body, 1, 1, -1, 0, left_label, right_label, *(u8 *)&prompt_draw_flag);
        break;
    }
    case 1: {
        char *left_label, *body;
        { f32 z0 = 0.0f, z1 = 0.0f; alpha = (s32)(gui_aspect_scale_x * 100.0f + 0.5f + (gui_widescreen_enabled == 1 ? z0 : z1)); }
        font_set_window_forward(box, 0xF0, 0x1E0, popup_left_edge, popup_right_edge, 0x100, alpha, 0x10, 3);
        if ((left_label = (char *)popup_left_label) == 0) left_label = (char *)text_get(0x8E2);
        if ((body = (char *)D_001D8BCC) == 0) body = (char *)text_get(0x17C);
        gui_draw_framed_message(box, 0x8066CCFF, body, 1, 1, -1, 0, left_label, 0, *(u8 *)&prompt_draw_flag);
        break;
    }
    }
}
/* localdecomp:end func_003B98A0 */
