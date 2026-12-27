#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);


typedef void (*Fn_00686768)(void *);

/* declared by functions of L39_00681758.c, which this file was cut from */
extern s32 gui_element_set_font(s32, s32);
s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);

/* localdecomp:start func_L39_00684130 */
/*
 * Maps arg1 (-1, 0, 1, otherwise unchanged) to the alignment code 1, 3, 2 and passes it to the
 * value text element.
 */
void mp_text_row_set_value_align(struct MpTextRow *self, s32 align) {
    s32 code;

    switch (align) {
    case -1:
        code = 1;
        break;
    case 0:
        code = 3;
        break;
    case 1:
        code = 2;
        break;
    default:
        code = align;
        break;
    }
    if (self->value_id != -1) {
        gui_l01_element_set_alignment(self->value_id, code, 3);
    }
}
/* localdecomp:end func_L39_00684130 */

/* localdecomp:start func_L39_00684190 */
/*
 * Sets the font of all texts of the row. Stores the font mode and applies it (1 when it is 1, else
 * 2) to the three text elements. Returns 1.
 */
s32 mp_text_row_set_font_mode(struct MpTextRow *self, s32 font_mode) {
    s32 mode;
    self->font_mode = font_mode;
    mode = (font_mode == 1) ? 1 : 2;
    if (self->label_id != -1) {
        gui_element_set_font(self->label_id, mode);
    }
    if (self->label_shadow_id != -1) {
        gui_element_set_font(self->label_shadow_id, mode);
    }
    if (self->value_id != -1) {
        gui_element_set_font(self->value_id, mode);
    }
    return 1;
}
/* localdecomp:end func_L39_00684190 */

/* localdecomp:start func_L39_00684218 */
/* From rac4-decomp's func_L00_0053BEF0 Forgets the three text elements (ids -1). */
void mp_text_row_forget_elements(struct MpTextRow *self) {
    self->label_id = -1;
    self->label_shadow_id = -1;
    self->value_id = -1;
}
/* localdecomp:end func_L39_00684218 */
