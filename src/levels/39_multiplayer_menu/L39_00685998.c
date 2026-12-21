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

/* declared by functions of L39_00681758.c, which this file was cut from */
extern void func_L39_0067EEC8(u8 *, s32);
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 func_003E7F20(s32, s32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_00516818(s32);
extern S_00683550 *func_L39_0067EE40(void *, void *);
s32 func_L01_00516C78(s32, s32, s32);
s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_00516C78(s32, s32, s32);
s32 func_L01_00517538(s32, f32, f32);

/* declared by functions of L39_00684488.c, which this file was cut from */
void func_0011D534(s32, s32, s32);
extern S_00683550 *func_L39_0067EE40(void *, void *);
extern void func_L39_0067EEC8(u8 *, s32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L39_0067F1B0(void);
extern void func_003E8630(s32, s32);
extern s32 D_001DBC5C_sda;
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 func_L01_005170B8(s32, s32);
void func_00120D28(s32, s32, s32);
extern void func_00120D28(s32, s32, s32);

/* localdecomp:start func_L39_00685998 */
/*
 * mp_text_field_set_value_offset: Class method of the text field widget class (vtable
 * D_L39_0047C028): sets the offset of the name text from the label (+0x58) and marks it as set
 * (+0x23C = 1).
 */
void func_L39_00685998(void *self, f32 offset) {
    *(f32 *)((u8 *)self + 0x58) = offset;
    *(s32 *)((u8 *)self + 0x23C) = 1;
}
/* localdecomp:end func_L39_00685998 */

/* localdecomp:start func_L39_006859A8 */
/*
 * mp_text_field_clear: Class method of the text field widget class (vtable D_L39_0047C028):
 * clears the name (+0x64) and its masked copy (+0x3DC), each 0xC8 bytes.
 */
void func_0011D534(s32, s32, s32);

void func_L39_006859A8(s32 self) {
    func_0011D534(self + 0x64, 0, 0xC8);
    func_0011D534(self + 0x3DC, 0, 0xC8);
}
/* localdecomp:end func_L39_006859A8 */

/* localdecomp:start func_L39_006859E8 */
/*
 * mp_text_field_set_text: Class method of the text field widget class (vtable D_L39_0047C028):
 * copies text into the name (at most 0xC7 characters), rebuilds the masked copy (D_00247790
 * once per character) and puts the cursor on the first character.
 */
extern void func_00120D28(s32, s32, s32);
extern void func_0011D534(s32, s32, s32);
extern s32 func_00120884(s32);
extern void func_001202F4(s32, void *);
extern u8 D_00247790[];

void func_L39_006859E8(s32 self, s32 text) {
    s32 n;
    s32 i;

    func_00120D28(self + 0x64, text, 0xC8);
    *(u8 *)(self + 0x12B) = 0;
    func_0011D534(self + 0x3DC, 0, 0xC8);
    n = func_00120884(self + 0x64);
    for (i = 0; i < n; i++) {
        func_001202F4(self + 0x3DC, D_00247790);
    }
    *(s32 *)(self + 0x234) = 0;
}
/* localdecomp:end func_L39_006859E8 */

/* localdecomp:start func_L39_00685A78 */
/*
 * mp_text_field_get_text: Class method of the text field widget class (vtable D_L39_0047C028):
 * returns a pointer to the name (+0x64).
 */
s32 func_L39_00685A78(s32 self) {
    return self + 0x64;
}
/* localdecomp:end func_L39_00685A78 */

/* localdecomp:start func_L39_00685A80 */
/*
 * mp_text_field_allow_char: Class method of the text field widget class (vtable D_L39_0047C028)
 * (vtable +0xC8): adds character ch to the set of characters the pad can step through (bit ch
 * of the 256-bit set at +0x144).
 */
typedef struct Type1 {
    char _p0[0x144];
    u8 f144[32];
} Type1;

/* from rac4-decomp's func_L00_00717A08 */
void func_L39_00685A80(Type1 *self, u8 ch) {
    self->f144[ch >> 3] |= 1 << (ch & 7);
}
/* localdecomp:end func_L39_00685A80 */

/* localdecomp:start func_L39_00685AB0 */
/*
 * mp_text_field_forbid_char: Class method of the text field widget class (vtable
 * D_L39_0047C028) (vtable +0xCC): removes character ch from the allowed set.
 */
typedef struct {
    char _p0[0x144];
    u8 flags[32];
} S_685AB0;

/* from rac4-decomp's func_L00_00717A38 */
void func_L39_00685AB0(S_685AB0 *self, u8 ch) {
    self->flags[ch >> 3] &= ~(1 << (ch & 7));
}
/* localdecomp:end func_L39_00685AB0 */

/* localdecomp:start func_L39_00685AE0 */
/*
 * mp_text_field_allow_chars: Class method of the text field widget class (vtable
 * D_L39_0047C028): allows every character of a string, through the widget's allow method
 * (vtable +0xC8).
 */
void func_L39_00685AE0(u8 *self, u8 *chars) {
    u8 *p;

    if (chars != 0 && *chars != 0) {
        p = chars;
        do {
            (*(void (**)(u8 *, s32))(*(u8 **)(self + 0x60) + 0xC8))(self, *p);
            p++;
        } while (chars != 0 && *p != 0);
    }
}
/* localdecomp:end func_L39_00685AE0 */

/* localdecomp:start func_L39_00685B50 */
/*
 * mp_text_field_forbid_chars: Class method of the text field widget class (vtable
 * D_L39_0047C028): removes every character of a string from the allowed set, through the
 * widget's forbid method (vtable +0xCC).
 */
void func_L39_00685B50(u8 *self, u8 *chars) {
    u8 *p;

    if (chars != 0 && *chars != 0) {
        p = chars;
        do {
            (*(void (**)(u8 *, s32))(*(u8 **)(self + 0x60) + 0xCC))(self, *p);
            p++;
        } while (chars != 0 && *p != 0);
    }
}
/* localdecomp:end func_L39_00685B50 */

LINKER_REMNANT("asm/levels", func_L39_00685BC0);

/* localdecomp:start func_L39_00685BC8 */
/*
 * mp_panel_init: Constructor of the panel widget class (vtable D_L39_0047C118: one quad element
 * at +0x64, blend mode +0x68, colour +0x6C, a float at +0x70). Runs the base constructor, sets
 * the vtable and copies from the item description four floats (+0x74 to +0x80), the blend mode
 * (+0x68) and the colour (+0x6C).
 */
extern S_00683550 *func_L39_0067EE40(void *, void *);
extern u8 D_L39_0047C118[];

void *func_L39_00685BC8(void *self, void *item) {
    func_L39_0067EE40(self, item);
    *(s32 *)((u8 *)self + 0x64) = -1;
    *(void **)((u8 *)self + 0x60) = D_L39_0047C118;
    *(f32 *)((u8 *)self + 0x74) = *(f32 *)((u8 *)item + 0x48);
    *(f32 *)((u8 *)self + 0x7C) = *(f32 *)((u8 *)item + 0x50);
    *(f32 *)((u8 *)self + 0x78) = *(f32 *)((u8 *)item + 0x4C);
    *(f32 *)((u8 *)self + 0x80) = *(f32 *)((u8 *)item + 0x54);
    *(s32 *)((u8 *)self + 0x68) = *(s32 *)((u8 *)item + 0x58);
    *(s32 *)((u8 *)self + 0x6C) = *(s32 *)((u8 *)item + 0x5C);
    *(s32 *)((u8 *)self + 0x70) = 0;
    return self;
}
/* localdecomp:end func_L39_00685BC8 */

/* localdecomp:start func_L39_00685C48 */
/*
 * mp_panel_destroy: Destructor of the panel widget class (vtable D_L39_0047C118: one quad
 * element at +0x64, blend mode +0x68, colour +0x6C, a float at +0x70): sets the vtable and runs
 * the base destructor.
 */
extern u8 D_L39_0047C118[];
extern void func_L39_0067EEC8(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void func_L39_00685C48(void *widget, s32 flags)
{
    *(void **)((u8 *)widget + 96) = D_L39_0047C118;
    func_L39_0067EEC8(widget, flags);
}
/* localdecomp:end func_L39_00685C48 */

/* localdecomp:start func_L39_00685C70 */
/*
 * mp_panel_create_element: Class method of the panel widget class (vtable D_L39_0047C118: one
 * quad element at +0x64, blend mode +0x68, colour +0x6C, a float at +0x70): creates the quad
 * element (grey 0x80808080, at the widget's box and the blend mode) if it does not exist,
 * applies the float at +0x70 and attaches it to D_001DBC5C_sda.
 */
typedef struct S_00685C70 {
    u8 pad0[0x50];
    f32 f50;
    f32 f54;
    f32 f58;
    f32 f5C;
    u8 pad60[4];
    s32 f64;
    s32 f68;
    u8 pad6C[4];
    f32 f70;
} S_00685C70;

extern s32 func_L39_0067F1B0(void);
extern s32 func_003E9138_00685C70(s32, s32, f32, f32, f32, f32, s32);
extern void func_L01_005168F0(s32);
extern void func_003E8630(s32, s32);
extern s32 D_001DBC5C_sda;

void func_L39_00685C70(void *widget) {
    S_00685C70 *self = (S_00685C70 *)widget;

    if (self->f64 == -1) {
        self->f64 = func_L39_0067F1B0();
        func_003E9138_00685C70(self->f64, 0x80808080, self->f50, self->f54, self->f58, self->f5C, self->f68);
        ((void (*)(s32, f32))func_L01_005168F0)(self->f64, self->f70);
        func_003E8630(D_001DBC5C_sda, self->f64);
    }
}
/* localdecomp:end func_L39_00685C70 */

/* localdecomp:start func_L39_00685CE8 */
/*
 * mp_panel_forget_element: Class method of the panel widget class (vtable D_L39_0047C118: one
 * quad element at +0x64, blend mode +0x68, colour +0x6C, a float at +0x70): forgets the element
 * (id -1).
 */
void func_L39_00685CE8(void *self) {
    *(s32 *)((u8 *)self + 0x64) = -1;
}
/* localdecomp:end func_L39_00685CE8 */

/* localdecomp:start func_L39_00685CF8 */
/*
 * mp_panel_set_float: Class method of the panel widget class (vtable D_L39_0047C118: one quad
 * element at +0x64, blend mode +0x68, colour +0x6C, a float at +0x70): stores the float (+0x70)
 * and applies it to the element through func_L01_005168F0.
 */
extern void func_L01_005168F0(s32);

void func_L39_00685CF8(void *self, f32 value) {
    s32 element_id;

    *(f32 *)((u8 *)self + 0x70) = value;
    element_id = *(s32 *)((u8 *)self + 0x64);
    if (element_id >= 0) {
        func_L01_005168F0(element_id);
    }
}
/* localdecomp:end func_L39_00685CF8 */

/* localdecomp:start func_L39_00685D28 */
/*
 * mp_panel_set_blend: Class method of the panel widget class (vtable D_L39_0047C118: one quad
 * element at +0x64, blend mode +0x68, colour +0x6C, a float at +0x70): sets the blend mode
 * (+0x68). Returns 1.
 */
s32 func_L39_00685D28(void *self, s32 mode) {
    *(s32 *)((u8 *)self + 0x68) = mode;
    return 1;
}
/* localdecomp:end func_L39_00685D28 */

/* localdecomp:start func_L39_00685D38 */
/*
 * mp_panel_set_colour: Class method of the panel widget class (vtable D_L39_0047C118: one quad
 * element at +0x64, blend mode +0x68, colour +0x6C, a float at +0x70): sets the colour (+0x6C).
 * Returns 1.
 */
s32 func_L39_00685D38(void *self, s32 colour) {
    *(s32 *)((u8 *)self + 0x6C) = colour;
    return 1;
}
/* localdecomp:end func_L39_00685D38 */

/* localdecomp:start func_L39_00685D48 */
/*
 * mp_panel_update: Per-frame update of the panel widget class (vtable D_L39_0047C118: one quad
 * element at +0x64, blend mode +0x68, colour +0x6C, a float at +0x70): hides the element with
 * state 0; otherwise places it at the widget position and size (vtable +0x30 and +0x34), with
 * the stored colour and blend mode (func_L01_00517190).
 */
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 func_L01_005170B8(s32, s32);
extern s32 func_L01_00517190(s32, s32);


void func_L39_00685D48(void *self) {
    f32 x;
    f32 y;
    f32 w;
    f32 h;

    if (*(s32 *)((u8 *)self + 0x64) == -1) {
        return;
    }
    if (*(s32 *)((u8 *)self + 0x4) == 0) {
        func_L01_00516AA0(*(s32 *)((u8 *)self + 0x64), 1, 0);
        return;
    }
    func_L01_00516AA0(*(s32 *)((u8 *)self + 0x64), 1, 1);
    (*(Vt_00685D48 **)((u8 *)self + 0x60))->f30(self, &x, &y);
    func_L01_00516470(*(s32 *)((u8 *)self + 0x64), x, y);
    (*(Vt_00685D48 **)((u8 *)self + 0x60))->f34(self, &w, &h);
    func_L01_00517538(*(s32 *)((u8 *)self + 0x64), w, h);
    func_L01_005170B8(*(s32 *)((u8 *)self + 0x64), *(s32 *)((u8 *)self + 0x6C));
    func_L01_00517190(*(s32 *)((u8 *)self + 0x64), *(s32 *)((u8 *)self + 0x68));
}
/* localdecomp:end func_L39_00685D48 */

/* localdecomp:start func_L39_00685E08 */
/*
 * mp_menu_manager_destroy: Destructor of the lobby screen manager class (vtable D_L39_0047C208,
 * constructed by func_L39_00687968): sets the vtable and runs the base destructor.
 */
extern u8 D_L39_0047C208[];
extern void func_L39_0067EEC8(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void func_L39_00685E08(void *manager, s32 flags)
{
    *(void **)((u8 *)manager + 96) = D_L39_0047C208;
    func_L39_0067EEC8(manager, flags);
}
/* localdecomp:end func_L39_00685E08 */
