#include "common.h"
#include "version.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void popup_draw();
/* --- end of declarations from other files --- */

extern void font_select(s32);
extern s32 text_get(s32);
extern void font_set_window_forward(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void gui_draw_framed_message(void *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
extern s32 prompt_closed;
extern s32 prompt_style;
extern s32 prompt_confirm_label;
extern s32 prompt_cancel_label;
extern s32 D_001D8BCC;
extern s8 prompt_draw_flag;
extern s32 prompt_left;
extern s32 prompt_right;
extern f32 gui_y_scale;
extern s32 gui_aspect_mode;
/* localdecomp:start func_003B9C58 */
__asm__(".extern D_001D8BBC, 4");
__asm__(".extern D_001D8BB8, 4");
__asm__(".extern D_001D8BC4, 4");
__asm__(".extern D_001D8BC8, 4");
__asm__(".extern D_001D8BCC, 4");
__asm__(".extern D_001D8BD0, 1");
__asm__(".extern D_001D8BDC, 4");
__asm__(".extern D_001D8BE0, 4");
/* Draws the open prompt: a box with the body text and, for style 0, confirm and cancel labels
   (style 1: confirm only). Missing strings fall back to default string ids. */
void popup_draw(void) {
    s16 box[16];
    s32 box_value;
    if (prompt_closed == 1) return;
    font_select(1);
    switch (prompt_style) {
    case 0: {
        char *a, *b, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; box_value = (s32)(gui_y_scale * 100.0f + 0.5f + (gui_aspect_mode == 1 ? z0 : z1)); }
        font_set_window_forward(box, 0xF0, 0x1E0, prompt_left, prompt_right, 0x100, box_value, 0x10, 3);
        if ((a = (char *)prompt_confirm_label) == 0) a = (char *)text_get(ASIA_OR(0x8E3, 0x8E2));
        if ((b = (char *)prompt_cancel_label) == 0) b = (char *)text_get(0x8DF);
        if ((c = (char *)D_001D8BCC) == 0) c = (char *)text_get(0x17C);
        gui_draw_framed_message(box, 0x8066CCFF, c, 1, 1, -1, 0, a, b, *(u8 *)&prompt_draw_flag);
        break;
    }
    case 1: {
        char *a, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; box_value = (s32)(gui_y_scale * 100.0f + 0.5f + (gui_aspect_mode == 1 ? z0 : z1)); }
        font_set_window_forward(box, 0xF0, 0x1E0, prompt_left, prompt_right, 0x100, box_value, 0x10, 3);
        if ((a = (char *)prompt_confirm_label) == 0) a = (char *)text_get(ASIA_OR(0x8E3, 0x8E2));
        if ((c = (char *)D_001D8BCC) == 0) c = (char *)text_get(0x17C);
        gui_draw_framed_message(box, 0x8066CCFF, c, 1, 1, -1, 0, a, 0, *(u8 *)&prompt_draw_flag);
        break;
    }
    }
}
/* localdecomp:end func_003B9C58 */
