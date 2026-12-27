#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_widgets.h"


/* declared by functions of L39_0067FAE8.c, which this file was cut from */
s32 gui_l01_element_set_alignment(s32, s32, s32);

/* localdecomp:start func_L39_00680C18 */
s32 gui_l01_element_set_alignment(s32, s32, s32);

/*
 * Aligns the value: -1 left, 0 centre, 1 right (assumed). Sets the option text's anchor from the
 * alignment arg1 (-1 gives 1, 1 gives 2, 0 gives 3, others unchanged) with
 * `gui_l01_element_set_alignment`.
 */
void mp_choice_row_set_value_align(struct MpChoiceRow *self, s32 alignment) {
    s32 anchor;

    anchor = alignment;
    switch (anchor) {                               /* irregular */
    case -1:
        anchor = 1;
        break;
    case 1:
        anchor = 2;
        break;
    case 0:
        anchor = 3;
        break;
    }
    if ((self->value_id) != -1) {
        gui_l01_element_set_alignment((self->value_id), anchor, 3);
    }
}
/* localdecomp:end func_L39_00680C18 */

/* localdecomp:start func_L39_00680C78 */
/* Same code as rac4-decomp's func_L00_0053BEF0. */

/* From rac4-decomp's func_L00_0053BEF0 Forgets the three elements (ids -1) without freeing them. */
void mp_choice_row_forget_elements(struct MpChoiceRow *self) {
    self->label_id = -1;
    self->separator_id = -1;
    self->value_id = -1;
}
/* localdecomp:end func_L39_00680C78 */
