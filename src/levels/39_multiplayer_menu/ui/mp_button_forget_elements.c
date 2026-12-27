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
extern s32 gui_element_set_flags(s32, s32, s32);
s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_flags(s32, s32, s32);

/* localdecomp:start func_L39_00683718 */
/* From rac4-decomp's func_L00_004F7328 Forgets the four elements (ids -1). */
void mp_button_forget_elements(struct MpButton *self) {
    self->text_id = -1;
    self->frame_id = -1;
    self->highlight_id = -1;
    self->shadow_id = -1;
}
/* localdecomp:end func_L39_00683718 */

/* localdecomp:start func_L39_00683730 */

/*
 * Sets the font of the text. Returns 0 if there is none. Calls `gui_element_set_font` on the text
 * element with arg1.
 */
s32 mp_button_set_text_s32(struct MpButton *self, s32 value) {
    s32 text_id = self->text_id;

    if (text_id != -1) {
        return gui_element_set_font(text_id, value);
    }
    return 0;
}
/* localdecomp:end func_L39_00683730 */

/* localdecomp:start func_L39_00683760 */
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_text_set_fit(s32, f32, f32);

/*
 * Turns shrinking to fit on or off and sets its two limits. Returns 0 if there is no text. Tests
 * whether the text element accepts the query arg1 (`gui_text_set_shrink_to_fit`) and, when arg1 is
 * set, passes the point (a, b) on to `gui_text_set_fit`.
 */
s32 mp_button_hit_test(struct MpButton *self, s32 enable, f32 max_width, f32 min_scale) {
    if (self->text_id != -1) {
        /* This turns shrink-to-fit on or off; `gui_text_set_fit` then sets the width the text must
           fit and the smallest scale it may shrink to. */
        if (gui_text_set_shrink_to_fit(self->text_id, enable) != 0) {
            if (enable != 0) {
                return gui_text_set_fit(self->text_id, max_width, min_scale);
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00683760 */

/* localdecomp:start func_L39_006837E8 */
/*
 * Stores the style and sets it on the text element (`gui_l01_element_set_alignment`). Returns 0
 * when there is none.
 */
s32 mp_button_set_style(struct MpButton *self, s32 style, s32 vertical) {
    s32 text_id;
    self->style = style;
    text_id = self->text_id;
    if (text_id != -1) {
        return gui_l01_element_set_alignment(text_id, style, vertical);
    }
    return 0;
}
/* localdecomp:end func_L39_006837E8 */

/* localdecomp:start func_L39_00683818 */

/*
 * Sets the flags of the text. Returns 0 if there is none. Sets flags (mask arg1, value arg2) on
 * the text element with gui_element_set_flags.
 */
s32 mp_button_set_flags(struct MpButton *self, s32 mask, s32 value) {
    s32 text_id = self->text_id;

    if (text_id != -1) {
        return gui_element_set_flags(text_id, mask, value);
    }
    return 0;
}
/* localdecomp:end func_L39_00683818 */
