#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_widgets.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);


typedef void (*Fn_00686768)(void *);

/* localdecomp:start func_L39_00682C88 */
s32 gui_l01_element_set_alignment(s32, s32, s32);

/*
 * Aligns the value: -1 left, 0 centre, 1 right (assumed). Maps arg1 (-1, 1 or 0, otherwise
 * unchanged) to the alignment code 1, 2 or 3 and passes it to the value text element
 * (`gui_l01_element_set_alignment`).
 */
void mp_spinner_set_value_align(struct MpSpinner *self, s32 align) {
    s32 code;

    code = align;
    switch (code) {                               /* irregular */
    case -1:
        code = 1;
        break;
    case 1:
        code = 2;
        break;
    case 0:
        code = 3;
        break;
    }
    if ((self->value_id) != -1) {
        gui_l01_element_set_alignment((self->value_id), code, 3);
    }
}
/* localdecomp:end func_L39_00682C88 */

/* localdecomp:start func_L39_00682CE8 */
/* From rac4-decomp's func_L00_0053BEF0 Forgets the three elements (ids -1). */
void mp_spinner_forget_elements(struct MpSpinner *self) {
    self->label_id = -1;
    self->label_shadow_id = -1;
    self->value_id = -1;
}
/* localdecomp:end func_L39_00682CE8 */
