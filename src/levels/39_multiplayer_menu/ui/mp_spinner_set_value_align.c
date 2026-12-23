#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);

typedef struct {
    u8 pad0[0x60];
    void *f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} MpButtonWidget;
typedef struct {
    u8 pad0[0x48];
    s32 f48;
} MpButtonItem;

typedef struct MpWidgetVtable {
    u8 pad_00[0x30];
    s32 (*f30)(void *, void *, void *);
    s32 (*f34)(void *, void *, void *);
} MpWidgetVtable;

typedef void (*Fn_00686768)(void *);
typedef struct MpMenuManager {
    u8 pad[0x110];
    u8 *arr[1];
} MpMenuManager;

/* localdecomp:start func_L39_00682C88 */
/*
 * mp_spinner_set_value_align: Class method of the number spinner widget class (vtable
 * `mp_spinner_vtable`): maps arg1 (-1, 1 or 0, otherwise unchanged) to the alignment code 1, 2 or 3
 * and passes it to the value text element (`gui_l01_element_set_alignment`).
 */
s32 gui_l01_element_set_alignment(s32, s32, s32);

void mp_spinner_set_value_align(void *self, s32 align) {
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
    if ((*(s32 *)((u8 *)self + 0xA8)) != -1) {
        gui_l01_element_set_alignment((*(s32 *)((u8 *)self + 0xA8)), code, 3);
    }
}
/* localdecomp:end func_L39_00682C88 */

/* localdecomp:start func_L39_00682CE8 */
/*
 * mp_spinner_forget_elements: Class method of the number spinner widget class (vtable
 * `mp_spinner_vtable`): forgets the three elements (ids -1).
 */
typedef struct MpSpinnerElementIds {
    char _p0[0xA0];
    s32 label_id;
    s32 label_shadow_id;
    s32 value_id;
} MpSpinnerElementIds;

/* from rac4-decomp's func_L00_0053BEF0 */
void mp_spinner_forget_elements(MpSpinnerElementIds *self) {
    self->label_id = -1;
    self->label_shadow_id = -1;
    self->value_id = -1;
}
/* localdecomp:end func_L39_00682CE8 */
