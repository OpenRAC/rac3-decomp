#include "common.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);

typedef struct {
    u8 pad0[0x60];
    void *f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} S_00683550;
typedef struct {
    u8 pad0[0x48];
    s32 f48;
} T_00683550;

typedef struct Vt_00685D48 {
    u8 pad_00[0x30];
    s32 (*f30)(void *, void *, void *);
    s32 (*f34)(void *, void *, void *);
} Vt_00685D48;

typedef void (*Fn_00686768)(void *);
typedef struct S_00686768 {
    u8 pad[0x110];
    u8 *arr[1];
} S_00686768;

/* localdecomp:start func_L39_00682C88 */
/*
 * mp_spinner_set_value_align: Class method of the number spinner widget class (vtable
 * D_L39_0047BB78): maps arg1 (-1, 1 or 0, otherwise unchanged) to the alignment code 1, 2 or 3
 * and passes it to the value text element (func_L01_00516C78).
 */
s32 func_L01_00516C78(s32, s32, s32);

void func_L39_00682C88(void *self, s32 align) {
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
        func_L01_00516C78((*(s32 *)((u8 *)self + 0xA8)), code, 3);
    }
}
/* localdecomp:end func_L39_00682C88 */

/* localdecomp:start func_L39_00682CE8 */
/*
 * mp_spinner_forget_elements: Class method of the number spinner widget class (vtable
 * D_L39_0047BB78): forgets the three elements (ids -1).
 */
typedef struct S_682CE8 {
    char _p0[0xA0];
    s32 label_id;
    s32 label_shadow_id;
    s32 value_id;
} S_682CE8;

/* from rac4-decomp's func_L00_0053BEF0 */
void func_L39_00682CE8(S_682CE8 *self) {
    self->label_id = -1;
    self->label_shadow_id = -1;
    self->value_id = -1;
}
/* localdecomp:end func_L39_00682CE8 */
