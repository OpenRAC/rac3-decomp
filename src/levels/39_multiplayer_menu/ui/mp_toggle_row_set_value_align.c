#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct MpToggleRowWidget {
    u8 pad[0x68];
    s32 f68;
    s32 f6C;
    s32 f70;
} MpToggleRowWidget;

/* declared by functions of L39_0067FAE8.c, which this file was cut from */
s32 gui_l01_element_set_alignment(s32, s32, s32);

/* localdecomp:start func_L39_00680330 */
/*
 * Class method of the Yes/No toggle row class (vtable `mp_toggle_row_vtable`: a label at +0x68, a
 * separator at +0x6C and the value at +0x70): sets the value element's anchor from the
 * alignment arg1 (-1 gives 1, 1 gives 2, 0 gives 3, others unchanged) with `gui_l01_element_set_alignment`.
 */
s32 gui_l01_element_set_alignment(s32, s32, s32);

void mp_toggle_row_set_value_align(void *self, s32 alignment) {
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
    if ((*(s32 *)((u8 *)self + 0x70)) != -1) {
        gui_l01_element_set_alignment((*(s32 *)((u8 *)self + 0x70)), anchor, 3);
    }
}
/* localdecomp:end func_L39_00680330 */

/* localdecomp:start func_L39_00680390 */
/*
 * Class method of the Yes/No toggle row class (vtable `mp_toggle_row_vtable`: a label at +0x68, a
 * separator at +0x6C and the value at +0x70): forgets the three elements (ids -1) without
 * freeing them. Same code as rac4-decomp's func_L00_0053BEF0.
 */
typedef struct {
    char _p0[0x68];
    s32 label_id;
    s32 separator_id;
    s32 value_id;
} MpToggleRowElementIds;

/* from rac4-decomp's func_L00_0053BEF0 */
void mp_toggle_row_forget_elements(MpToggleRowElementIds *self) {
    self->label_id = -1;
    self->separator_id = -1;
    self->value_id = -1;
}
/* localdecomp:end func_L39_00680390 */
