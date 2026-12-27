#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0051F4B8 */
typedef struct {
    /* 0x00 */ u8 b[16];
} GuiSpriteRectCopy;
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 shadow_x;
    /* 0x24 */ f32 shadow_y;
} GuiSpriteLayout;
extern void gui_element_get_alignment_front(void *, s32 *, s32 *);
extern s32 gui_element_test_flags(void *, s32);
extern s32 mem_set(void *, s32, s32);

/* Computes an element's rectangle (left, top, right, bottom) inside its parent's from its
   relative position, size and alignment, widened to take in the drop shadow when flag 0x40 is
   set. With flag 0 the alignment is ignored. Same routine as frontbin's `image_widget_draw`. */
void gui_l01_sprite_calc_bounds(GuiSpriteLayout *element, f32 *parent_rect, f32 *rect, s32 use_alignment) {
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
    x0 = element->unk_10;
    x0 = (parent_rect[2] - parent_rect[0]) * x0 + parent_rect[0];
    y0 = element->unk_14;
    y0 = (parent_rect[3] - parent_rect[1]) * y0 + parent_rect[1];
    rect[0] = (x0 - element->unk_18 / divisor_x) + (anchor_x * element->unk_18) / divisor_x;
    h = element->unk_1C;
    rect[1] = (y0 - h / divisor_y) + (anchor_y * h) / divisor_y;
    rect[2] = rect[0] + element->unk_18;
    rect[3] = rect[1] + element->unk_1C;
    if (gui_element_test_flags(element, 0x40)) {
        shadow_x = element->shadow_x;
        shadow_y = element->shadow_y;
        mem_set(shadow_rect, 0, 0x10);
        *(GuiSpriteRectCopy *)shadow_rect = *(GuiSpriteRectCopy *)rect;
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
/* localdecomp:end func_L01_0051F4B8 */
