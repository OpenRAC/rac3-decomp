#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_textbox_get_bounds.h"
#include "structs/gui.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L01_0051B3A8 */
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 (*isA)(void *, s32);
    /* 0x14 */ u8 pad14[0x20 - 0x14];
    /* 0x20 */ void (*fn)(void *, void *, void *, s32);
} GuiTextBlockBoundsVtable;
extern s32 gui_textbox_get_bounds(struct GuiElement *p, f32 *a, f32 *b, f32 *c, f32 *d);
__asm__(".extern D_L01_001DC210_0051B3A8, 4");
extern s32 gui_textbox_type_id;
extern GuiSpriteBoundsCopy gui_root_rect_l01;

/* Computes the element's bounds with `gui_root_rect_l01` as the parent rectangle and writes left,
   top, right and bottom to the four outputs if it is a text block element. Returns 1 then, else
   0. */
s32 gui_textbox_get_bounds(struct GuiElement *element, f32 *left_out, f32 *top_out, f32 *right_out, f32 *bottom_out) {
    GuiSpriteBoundsCopy parent_rect;
    f32 rect[4];
    if ((*(GuiTextBlockBoundsVtable **)&element->methods)->isA(element, gui_textbox_type_id)) {
        parent_rect = gui_root_rect_l01;
        (*(GuiTextBlockBoundsVtable **)&element->methods)->fn(element, &parent_rect, rect, 1);
        *left_out = rect[0];
        *top_out = rect[1];
        *right_out = rect[2];
        *bottom_out = rect[3];
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B3A8 */
