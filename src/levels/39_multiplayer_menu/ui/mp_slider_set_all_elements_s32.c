#include "common.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);

typedef struct {
    u8 pad0[0x60];
    void *vtable;
    s32 text_id;
    s32 frame_id;
    s32 highlight_id;
    s32 shadow_id;
    s32 style;
} S_00683550;
typedef struct {
    u8 pad0[0x48];
    s32 style;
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
extern s32 func_003E7F20(s32, s32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern S_00683550 *func_L39_0067EE40(void *, void *);

/* localdecomp:start func_L39_00683420 */
/*
 * mp_slider_set_all_elements_s32: Class method of the slider widget class (vtable
 * D_L39_0047BC68: minimum +0x78, maximum +0x7C, value +0x80, step +0x84): calls func_003E7F20
 * on its first two elements with 1 when arg1 is 1, otherwise 2. Returns 1.
 */
extern s32 func_003E7F20(s32, s32);

s32 func_L39_00683420(u8 *self, s32 font_mode) {
    s32 mode = 2;

    if (font_mode == 1) {
        mode = 1;
    }
    if (*(s32 *)(self + 0x64) != -1) {
        func_003E7F20(*(s32 *)(self + 0x64), mode);
    }
    if (*(s32 *)(self + 0x68) != -1) {
        func_003E7F20(*(s32 *)(self + 0x68), mode);
    }
    return 1;
}
/* localdecomp:end func_L39_00683420 */

/* localdecomp:start func_L39_00683490 */
/*
 * mp_slider_set_flags: Class method of the slider widget class (vtable D_L39_0047BC68: minimum
 * +0x78, maximum +0x7C, value +0x80, step +0x84): sets flags (mask arg1, value arg2) on its
 * first two elements with gui_element_set_flags. Returns 1 if any returned non-zero.
 */
s32 func_L01_00516AA0(s32, s32, s32);

s32 func_L39_00683490(void *self, s32 mask, s32 value) {
    s32 result = 0;

    if (*(s32 *)((u8 *)self + 0x64) != -1) {
        result = func_L01_00516AA0(*(s32 *)((u8 *)self + 0x64), mask, value);
    }
    if (*(s32 *)((u8 *)self + 0x68) != -1) {
        result |= func_L01_00516AA0(*(s32 *)((u8 *)self + 0x68), mask, value);
    }
    return result != 0;
}
/* localdecomp:end func_L39_00683490 */

/* localdecomp:start func_L39_00683510 */
/*
 * mp_slider_set_value: Class method of the slider widget class (vtable D_L39_0047BC68: minimum
 * +0x78, maximum +0x7C, value +0x80, step +0x84): sets the value, clamped to the minimum and
 * maximum.
 */
void func_L39_00683510(void *self, s32 value) {
    s32 limit;

    limit = *(s32 *)((u8 *)self + 0x7C);
    *(s32 *)((u8 *)self + 0x80) = value;
    if ((limit < value) || (limit = (*(s32 *)((u8 *)self + 0x78)), ((value < limit) != 0))) {
        *(s32 *)((u8 *)self + 0x80) = limit;
    }
}
/* localdecomp:end func_L39_00683510 */

/* localdecomp:start func_L39_00683540 */
/*
 * mp_slider_get_value: Class method of the slider widget class (vtable D_L39_0047BC68: minimum
 * +0x78, maximum +0x7C, value +0x80, step +0x84): returns the current value (+0x80).
 */
s32 func_L39_00683540(void *self) {
    return (*(s32 *)((u8 *)self + 0x80));
}
/* localdecomp:end func_L39_00683540 */

LINKER_REMNANT("asm/levels", func_L39_00683548);

/* localdecomp:start func_L39_00683550 */
/*
 * mp_button_init: Constructor of the text button widget class (vtable D_L39_0047BD58: elements
 * text +0x64, frame +0x68, highlight +0x6C, shadow +0x70, style +0x74). Runs the base
 * constructor, sets the vtable, clears the four element ids and takes the style from the item
 * description (+0x48).
 */
extern S_00683550 *func_L39_0067EE40(void *, void *);
extern u8 D_L39_0047BD58[];

S_00683550 *func_L39_00683550(S_00683550 *self, T_00683550 *item) {
    func_L39_0067EE40(self, item);
    self->vtable = D_L39_0047BD58;
    self->text_id = -1;
    self->frame_id = -1;
    self->highlight_id = -1;
    self->shadow_id = -1;
    self->style = item->style;
    return self;
}
/* localdecomp:end func_L39_00683550 */

/* localdecomp:start func_L39_006835B0 */
/*
 * mp_button_destroy: Destructor of the text button widget class (vtable D_L39_0047BD58:
 * elements text +0x64, frame +0x68, highlight +0x6C, shadow +0x70, style +0x74): sets the
 * vtable and runs the base destructor.
 */
extern u8 D_L39_0047BD58[];
extern void func_L39_0067EEC8(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void func_L39_006835B0(void *widget, s32 flags)
{
    *(void **)((u8 *)widget + 96) = D_L39_0047BD58;
    func_L39_0067EEC8(widget, flags);
}
/* localdecomp:end func_L39_006835B0 */
