#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_005212A0 */
/* from frontbin's func_003EEE20 */
typedef struct { u8 b[16]; } GuiTextBoxRectCopy;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } GuiTextBoxLayout;
extern void gui_element_get_alignment_front(void *, s32 *, s32 *);
extern s32 gui_element_test_flags(void *, s32);
extern s32 func_0011A264(void *, s32, s32);
/* Computes an element's rectangle (left, top, right, bottom) inside its parent's from its
   relative position, size and alignment, widened to take in the drop shadow when flag 0x40 is
   set. With flag 0 the alignment is ignored. */
void gui_l01_text_box_calc_bounds(GuiTextBoxLayout *element, f32 *parent_rect, f32 *rect, s32 use_alignment) {
    f32 divisor_y = 2.0f;
    f32 anchor_y = 0.0f;
    f32 divisor_x = 2.0f;
    f32 anchor_x = 0.0f;
    f32 shadow_rect[4];
    f32 x0, y0, h, shadow_x, shadow_y;
    s32 align_x, align_y;
    if (use_alignment) do {
        align_x = 0;
        align_y = 0;
        gui_element_get_alignment_front(element, &align_x, &align_y);
        if (align_x != 3) {
            if (align_x == 1) {
                anchor_x = 1.0f;
            } else {
                divisor_x = 2.0f;
                anchor_x = -1.0f;
            }
        }
        if (align_y != 3) {
            if (align_y == 2) {
                divisor_y = 2.0f;
                anchor_y = -1.0f;
            } else {
                divisor_y = 2.0f;
                anchor_y = 1.0f;
            }
        }
    } while (0);
    x0 = element->f10;
    x0 = (parent_rect[2] - parent_rect[0]) * x0 + parent_rect[0];
    y0 = element->f14;
    y0 = (parent_rect[3] - parent_rect[1]) * y0 + parent_rect[1];
    rect[0] = (x0 - element->f18 / divisor_x) + (anchor_x * element->f18) / divisor_x;
    h = element->f1C;
    rect[1] = (y0 - h / divisor_y) + (anchor_y * h) / divisor_y;
    rect[2] = rect[0] + element->f18;
    rect[3] = rect[1] + element->f1C;
    if (gui_element_test_flags(element, 0x40)) {
        shadow_x = element->f20;
        shadow_y = element->f24;
        func_0011A264(shadow_rect, 0, 0x10);
        *(GuiTextBoxRectCopy *)shadow_rect = *(GuiTextBoxRectCopy *)rect;
        shadow_rect[0] += shadow_x;
        shadow_rect[2] += shadow_x;
        shadow_rect[1] += shadow_y;
        shadow_rect[3] += shadow_y;
        rect[0] = (shadow_rect[0] < rect[0]) ? shadow_rect[0] : rect[0];
        rect[2] = (rect[2] < shadow_rect[2]) ? shadow_rect[2] : rect[2];
        rect[3] = (rect[3] < shadow_rect[3]) ? shadow_rect[3] : rect[3];
        rect[1] = (shadow_rect[1] < rect[1]) ? shadow_rect[1] : rect[1];
    }
}
/* localdecomp:end func_L01_005212A0 */
