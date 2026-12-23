#include "common.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);

typedef struct {
    u8 pad0[0x60];
    void *vtable;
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

/* declared by functions of L39_00681758.c, which this file was cut from */
extern void func_L39_0067EEC8(u8 *, s32);
s32 func_L39_00688340(s32, s32, s32);
extern S_00683550 *func_L39_0067EE40(void *, void *);

/* localdecomp:start func_L39_00682F90 */
/*
 * mp_spinner_set_value_offset: Class method of the number spinner widget class (vtable
 * D_L39_0047BB78): sets the offset of the value text from the label (+0x58).
 */
void func_L39_00682F90(void *self, f32 offset) {
    *(f32 *)((u8 *)self + 0x58) = offset;
}
/* localdecomp:end func_L39_00682F90 */

/* localdecomp:start func_L39_00682F98 */
/*
 * mp_spinner_get_value: Class method of the number spinner widget class (vtable
 * D_L39_0047BB78): returns the current value (+0x64).
 */
s32 func_L39_00682F98(void *self) {
    return (*(s32 *)((u8 *)self + 0x64));
}
/* localdecomp:end func_L39_00682F98 */

/* localdecomp:start func_L39_00682FA0 */
/*
 * mp_spinner_value_changed: Class method of the number spinner widget class (vtable
 * D_L39_0047BB78): returns 1 when the value differs from the last one shown (+0x68).
 */
s32 func_L39_00682FA0(void *self) {
    return (*(s32 *)((u8 *)self + 0x64)) != *(s32 *)((u8 *)self + 0x68);
}
/* localdecomp:end func_L39_00682FA0 */

LINKER_REMNANT("asm/levels", func_L39_00682FB8);

/* localdecomp:start func_L39_00682FC0 */
/*
 * mp_slider_init: Constructor of the slider widget class (vtable D_L39_0047BC68: minimum +0x78,
 * maximum +0x7C, value +0x80, step +0x84). Runs the base constructor, sets the vtable, clears
 * the five element ids (+0x64 to +0x74) and takes the minimum, maximum, value and step from the
 * item description (+0x48 to +0x54).
 */
extern S_00683550 *func_L39_0067EE40(void *, void *);
extern u8 D_L39_0047BC68[];

void *func_L39_00682FC0(void *widget, void *item) {
    S_00683550 *self = (S_00683550 *)widget;

    func_L39_0067EE40(widget, item);
    self->vtable = D_L39_0047BC68;
    self->f6C = -1;
    self->f70 = -1;
    self->f74 = -1;
    self->f64 = -1;
    self->f68 = -1;
    *(s32 *)((u8 *)widget + 0x78) = *(s32 *)((u8 *)item + 0x48);
    *(s32 *)((u8 *)widget + 0x7C) = *(s32 *)((u8 *)item + 0x4C);
    *(s32 *)((u8 *)widget + 0x80) = *(s32 *)((u8 *)item + 0x50);
    *(s32 *)((u8 *)widget + 0x84) = *(s32 *)((u8 *)item + 0x54);
    return widget;
}
/* localdecomp:end func_L39_00682FC0 */

/* localdecomp:start func_L39_00683038 */
/*
 * mp_slider_destroy: Destructor of the slider widget class (vtable D_L39_0047BC68: minimum
 * +0x78, maximum +0x7C, value +0x80, step +0x84): sets the vtable and runs the base destructor.
 */
extern u8 D_L39_0047BC68[];
extern void func_L39_0067EEC8(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void func_L39_00683038(void *widget, s32 flags)
{
    *(void **)((u8 *)widget + 96) = D_L39_0047BC68;
    func_L39_0067EEC8(widget, flags);
}
/* localdecomp:end func_L39_00683038 */
