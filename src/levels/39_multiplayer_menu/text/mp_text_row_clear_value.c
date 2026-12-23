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

/* localdecomp:start func_L39_00684488 */
/*
 * mp_text_row_clear_value: Class method of the text row widget class (vtable D_L39_0047BE48):
 * clears the 0x50-byte value string (+0x64).
 */
void func_0011D534(s32, s32, s32);

void func_L39_00684488(s32 self) {
    func_0011D534(self + 0x64, 0, 0x50);
}
/* localdecomp:end func_L39_00684488 */

/* localdecomp:start func_L39_006844B0 */
/*
 * mp_text_row_set_value_offset: Class method of the text row widget class (vtable
 * D_L39_0047BE48): sets the offset of the value text from the name (+0x58) and turns the offset
 * on (+0xC0 = 1).
 */
void func_L39_006844B0(void *self, f32 offset) {
    *(f32 *)((u8 *)self + 0x58) = offset;
    *(s32 *)((u8 *)self + 0xC0) = 1;
}
/* localdecomp:end func_L39_006844B0 */

/* localdecomp:start func_L39_006844C0 */
/*
 * mp_text_row_set_clip_width: Class method of the text row widget class (vtable
 * D_L39_0047BE48): sets the width (+0x4C) beyond which the value is clipped and turns clipping
 * on (+0x48 = 1).
 */
void func_L39_006844C0(void *self, f32 width) {
    *(f32 *)((u8 *)self + 0x4C) = width;
    *(s32 *)((u8 *)self + 0x48) = 1;
}
/* localdecomp:end func_L39_006844C0 */

/* localdecomp:start func_L39_006844D0 */
/*
 * mp_text_row_get_value: Class method of the text row widget class (vtable D_L39_0047BE48):
 * returns a pointer to the value string (+0x64).
 */
s32 func_L39_006844D0(s32 self) {
    return self + 0x64;
}
/* localdecomp:end func_L39_006844D0 */

LINKER_REMNANT("asm/levels", func_L39_006844D8);

/* localdecomp:start func_L39_006844E0 */
/*
 * mp_text_line_init: Constructor of the text line widget class (vtable D_L39_0047BF38: one text
 * element at +0x468, a 0x400-byte text buffer at +0x64, an optional external text pointer at
 * +0x464, font mode at +0x46C). Runs the base constructor, sets the vtable and clears the
 * element id (-1), the external text pointer and the font mode.
 */
extern S_00683550 *func_L39_0067EE40(void *, void *);
extern u8 D_L39_0047BF38[];

void *func_L39_006844E0(void *self, void *item) {
    func_L39_0067EE40(self, item);
    *(s32 *)((u8 *)self + 0x468) = -1;
    *(void **)((u8 *)self + 0x60) = D_L39_0047BF38;
    *(s32 *)((u8 *)self + 0x464) = 0;
    *(s32 *)((u8 *)self + 0x46C) = 0;
    return self;
}
/* localdecomp:end func_L39_006844E0 */

/* localdecomp:start func_L39_00684528 */
/*
 * mp_text_line_destroy: Destructor of the text line widget class (vtable D_L39_0047BF38: one
 * text element at +0x468, a 0x400-byte text buffer at +0x64, an optional external text pointer
 * at +0x464, font mode at +0x46C): sets the vtable and runs the base destructor.
 */
extern u8 D_L39_0047BF38[];
extern void func_L39_0067EEC8(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void func_L39_00684528(void *widget, s32 flags)
{
    *(void **)((u8 *)widget + 96) = D_L39_0047BF38;
    func_L39_0067EEC8(widget, flags);
}
/* localdecomp:end func_L39_00684528 */

/* localdecomp:start func_L39_00684550 */
/*
 * mp_text_line_set_text_pointer: Class method of the text line widget class (vtable
 * D_L39_0047BF38: one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional
 * external text pointer at +0x464, font mode at +0x46C): sets the external text pointer
 * (+0x464). When it is set the line shows that string instead of its own buffer.
 */
void func_L39_00684550(void *self, s32 text) {
    *(s32 *)((u8 *)self + 0x464) = text;
}
/* localdecomp:end func_L39_00684550 */

/* localdecomp:start func_L39_00684558 */
/*
 * mp_text_line_set_size: Class method of the text line widget class (vtable D_L39_0047BF38: one
 * text element at +0x468, a 0x400-byte text buffer at +0x64, an optional external text pointer
 * at +0x464, font mode at +0x46C): stores the size (+0x58, +0x5C) when the element exists.
 * Returns 1, or 0 when there is no element.
 */
s32 func_L39_00684558(void *self, f32 width, f32 height) {
    if (*(s32 *)((u8 *)self + 0x468) != -1) {
        *(f32 *)((u8 *)self + 0x58) = width;
        *(f32 *)((u8 *)self + 0x5C) = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00684558 */

/* localdecomp:start func_L39_00684580 */
/*
 * mp_text_line_set_origin: Class method of the text line widget class (vtable D_L39_0047BF38:
 * one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional external text
 * pointer at +0x464, font mode at +0x46C): stores the origin (+0x50, +0x54) when the element
 * exists.
 */
void func_L39_00684580(void *self, f32 x, f32 y) {
    if (*(s32 *)((u8 *)self + 0x468) != -1) {
        *(f32 *)((u8 *)self + 0x50) = x;
        *(f32 *)((u8 *)self + 0x54) = y;
    }
}
/* localdecomp:end func_L39_00684580 */

/* localdecomp:start func_L39_006845A0 */
/*
 * mp_text_line_call_element: Class method of the text line widget class (vtable D_L39_0047BF38:
 * one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional external text
 * pointer at +0x464, font mode at +0x46C): calls func_L01_00516818 on the text element. Returns
 * 0 when there is none.
 */
extern s32 func_L01_00516818(s32);

s32 func_L39_006845A0(void *self) {
    s32 element_id = *(s32 *)((u8 *)self + 0x468);

    if (element_id != -1) {
        return func_L01_00516818(element_id);
    }
    return 0;
}
/* localdecomp:end func_L39_006845A0 */

/* localdecomp:start func_L39_006845D0 */
/*
 * mp_text_line_set_flags: Class method of the text line widget class (vtable D_L39_0047BF38:
 * one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional external text
 * pointer at +0x464, font mode at +0x46C): sets flags (mask arg1, value arg2) on the text
 * element with gui_element_set_flags. Returns 0 when there is none.
 */
extern s32 func_L01_00516AA0(s32, s32, s32);

s32 func_L39_006845D0(void *self, s32 mask, s32 value) {
    s32 element_id = *(s32 *)((u8 *)self + 0x468);

    if (element_id != -1) {
        return func_L01_00516AA0(element_id, mask, value);
    }
    return 0;
}
/* localdecomp:end func_L39_006845D0 */

/* localdecomp:start func_L39_00684600 */
/*
 * mp_text_line_call_element_b: Class method of the text line widget class (vtable
 * D_L39_0047BF38: one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional
 * external text pointer at +0x464, font mode at +0x46C): calls func_L01_00518670 on the text
 * element. Returns 0 when there is none.
 */
extern s32 func_L01_00518670(s32);

s32 func_L39_00684600(void *self) {
    s32 element_id = *(s32 *)((u8 *)self + 0x468);

    if (element_id != -1) {
        return func_L01_00518670(element_id);
    }
    return 0;
}
/* localdecomp:end func_L39_00684600 */

/* localdecomp:start func_L39_00684630 */
/*
 * mp_text_line_call_element_c: Class method of the text line widget class (vtable
 * D_L39_0047BF38: one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional
 * external text pointer at +0x464, font mode at +0x46C): calls func_L39_00610CA8 on the text
 * element. Returns 0 when there is none.
 */
s32 func_L39_00610CA8(s32);

s32 func_L39_00684630(void *self) {
    s32 element_id;
    s32 result;

    element_id = *(s32 *)((u8 *)self + 0x468);
    result = 0;
    if (element_id != -1) {
        result = func_L39_00610CA8(element_id);
    }
    return result;
}
/* localdecomp:end func_L39_00684630 */

/* localdecomp:start func_L39_00684668 */
/*
 * mp_text_line_set_font_mode: Class method of the text line widget class (vtable
 * D_L39_0047BF38: one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional
 * external text pointer at +0x464, font mode at +0x46C): stores the font mode (+0x46C) and
 * applies it (1 when it is 1, else 2) to the text element. Returns 1.
 */
extern s32 func_003E7F20(s32, s32);

s32 func_L39_00684668(void *self, s32 font_mode) {
    s32 mode;

    *(s32 *)((u8 *)self + 0x46C) = font_mode;
    mode = 2;
    if (font_mode == 1) {
        mode = 1;
    }
    if (*(s32 *)((u8 *)self + 0x468) != -1) {
        func_003E7F20(*(s32 *)((u8 *)self + 0x468), mode);
    }
    return 1;
}
/* localdecomp:end func_L39_00684668 */

/* localdecomp:start func_L39_006846B0 */
/*
 * mp_text_line_create_element: Class method of the text line widget class (vtable
 * D_L39_0047BF38: one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional
 * external text pointer at +0x464, font mode at +0x46C): creates the text element if it does
 * not exist yet, gives it the font mode and attaches it to D_001DBC5C_sda.
 */
extern s32 func_L39_0067F1B0(void);
extern void func_003EA778(s32);
extern s32 func_003E7F20(s32, s32);
extern void func_003E8630(s32, s32);
extern s32 D_001DBC5C_sda;

void func_L39_006846B0(void *self) {
    s32 mode = (*(s32 *)((u8 *)self + 0x46C) == 1) ? 1 : 2;

    if (*(s32 *)((u8 *)self + 0x468) == -1) {
        *(s32 *)((u8 *)self + 0x468) = func_L39_0067F1B0();
        func_003EA778(*(s32 *)((u8 *)self + 0x468));
        func_003E7F20(*(s32 *)((u8 *)self + 0x468), mode);
        func_003E8630(D_001DBC5C_sda, *(s32 *)((u8 *)self + 0x468));
    }
}
/* localdecomp:end func_L39_006846B0 */

/* localdecomp:start func_L39_00684728 */
/*
 * mp_text_line_forget_element: Class method of the text line widget class (vtable
 * D_L39_0047BF38: one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional
 * external text pointer at +0x464, font mode at +0x46C): forgets the text element (id -1).
 */
void func_L39_00684728(void *self) {
    *(s32 *)((u8 *)self + 0x468) = -1;
}
/* localdecomp:end func_L39_00684728 */

/* localdecomp:start func_L39_00684738 */
/*
 * mp_text_line_update: Per-frame update of the text line widget class (vtable D_L39_0047BF38:
 * one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional external text
 * pointer at +0x464, font mode at +0x46C). Hides the element for state 0. Otherwise it shows
 * the external text if one is set, or the own buffer, with the stored size, at the widget's
 * position in gold (0x8066CCFF).
 */
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_00516FD8(s32, s32);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 func_L01_005170B8(s32, s32);

void func_L39_00684738(void *self) {
    f32 pos[2];
    f32 y;

    if (*(s32 *)((u8 *)self + 0x468) == -1) {
        return;
    }
    if (*(s32 *)((u8 *)self + 0x4) == 0) {
        func_L01_00516AA0(*(s32 *)((u8 *)self + 0x468), 1, 0);
        return;
    }
    func_L01_00516AA0(*(s32 *)((u8 *)self + 0x468), 1, 1);
    (*(s32 (**)(void *, void *, void *))((u8 *)(*(void **)((u8 *)self + 0x60)) + 0x30))(self, pos, &pos[1]);
    if (*(s32 *)((u8 *)self + 0x464) != 0) {
        func_L01_00516FD8(*(s32 *)((u8 *)self + 0x468), *(s32 *)((u8 *)self + 0x464));
    } else {
        func_L01_00516FD8(*(s32 *)((u8 *)self + 0x468), (s32)((u8 *)self + 0x64));
    }
    func_L01_00517538(*(s32 *)((u8 *)self + 0x468), *(f32 *)((u8 *)self + 0x58), *(f32 *)((u8 *)self + 0x5C));
    y = pos[1];
    func_L01_00516470(*(s32 *)((u8 *)self + 0x468), pos[0], y);
    func_L01_005170B8(*(s32 *)((u8 *)self + 0x468), 0x8066CCFF);
}
/* localdecomp:end func_L39_00684738 */

/* localdecomp:start func_L39_006847F8 */
/*
 * mp_text_line_clear_text: Class method of the text line widget class (vtable D_L39_0047BF38:
 * one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional external text
 * pointer at +0x464, font mode at +0x46C): clears the 0x400-byte text buffer (+0x64).
 */
void func_0011D534(s32, s32, s32);

void func_L39_006847F8(s32 self) {
    func_0011D534(self + 0x64, 0, 0x400);
}
/* localdecomp:end func_L39_006847F8 */

/* localdecomp:start func_L39_00684820 */
/*
 * mp_text_line_set_text: Class method of the text line widget class (vtable D_L39_0047BF38: one
 * text element at +0x468, a 0x400-byte text buffer at +0x64, an optional external text pointer
 * at +0x464, font mode at +0x46C): copies text into its 0x400-byte buffer and clears the byte
 * at +0x463.
 */
void func_00120D28(s32, s32, s32);
void func_L39_00684820(void *self, s32 text) {
    func_00120D28(self + 0x64, text, 0x400);
    *(s8 *)((u8 *)self + 0x463) = 0;
}
/* localdecomp:end func_L39_00684820 */

/* localdecomp:start func_L39_00684850 */
/*
 * mp_text_line_get_text: Class method of the text line widget class (vtable D_L39_0047BF38: one
 * text element at +0x468, a 0x400-byte text buffer at +0x64, an optional external text pointer
 * at +0x464, font mode at +0x46C): returns a pointer to the text buffer (+0x64).
 */
s32 func_L39_00684850(s32 self) {
    return self + 0x64;
}
/* localdecomp:end func_L39_00684850 */

LINKER_REMNANT("asm/levels", func_L39_00684858);

/* localdecomp:start func_L39_00684860 */
/*
 * mp_text_field_init: Constructor of the text field widget class (vtable D_L39_0047C028: a name
 * string at +0x64 edited in place with the pad, five text elements at +0x130 to +0x140). Runs
 * the base constructor, sets the vtable, clears the active flag, the length and the cursor, and
 * the five element ids. Copies the initial name (up to 0xC8 bytes) and takes the maximum length
 * (+0x12C, at most 199) and two flag bytes from the item description. Then it allows characters
 * by calling the class's allow-character method (vtable +0xC8) for every character of four
 * global strings (D_001DC0A4_sda, D_001DC0C4_sda, D_001DC0D4_sda and D_001DC0EC_sda), and
 * always allows the space (bit 0 of +0x148).
 */
typedef struct {
    u8 pad0[0x60];
    void *vtable;
    u8 pad64[0x130 - 0x64];
    s32 label_id, label_shadow_id, before_id, cursor_id, after_id;
    u8 pad144[4];
    u8 f148;
    u8 pad149[0x164 - 0x149];
    u8 editing;
    u8 pad165[0x230 - 0x165];
    s32 len, cursor, blink, offset_set, font_mode, f244;
    u8 shrink_to_fit;
} S_00684860;
extern S_00683550 *func_L39_0067EE40(void *, void *);
extern u8 D_L39_0047C028[];
extern void func_00120D28(s32, s32, s32);
extern u8 *D_001DC0A4_sda;
extern u8 *D_001DC0C4_sda;
extern u8 *D_001DC0D4_sda;
extern u8 *D_001DC0EC_sda;

void *func_L39_00684860(void *self, void *item_raw) {
    S_00684860 *fields = self;
    u8 *widget = self;
    u8 *item = item_raw;
    u8 *chars;
    u8 *next_char;
    s32 max_len;

    func_L39_0067EE40(self, item_raw);
    fields->vtable = D_L39_0047C028;
    fields->editing = 0;
    fields->len = 0;
    fields->cursor = 0;
    fields->blink = 0;
    fields->label_id = -1;
    fields->label_shadow_id = -1;
    fields->before_id = -1;
    fields->cursor_id = -1;
    fields->after_id = -1;
    fields->offset_set = 0;
    fields->font_mode = 0;
    if (item + 0x48 == 0) {
        *(u8 *)(widget + 0x64) = 0;
    } else {
        func_00120D28((s32)(widget + 0x64), (s32)(item + 0x48), 0xC8);
        *(u8 *)(widget + 0x12B) = 0;
    }
    max_len = *(s32 *)(item + 0x110);
    *(s32 *)(widget + 0x12C) = max_len;
    *(u8 *)(widget + 0x3DB) = *(u8 *)(item + 0x114);
    *(u8 *)(widget + 0x4A4) = *(u8 *)(item + 0x115);
    if (max_len >= 200) {
        *(s32 *)(widget + 0x12C) = 199;
    }
    chars = D_001DC0A4_sda;
    if (chars != 0 && *chars != 0) {
        next_char = chars;
        do {
            (*(void (**)(u8 *, s32))(*(u8 **)(widget + 0x60) + 0xC8))(widget, *next_char);
            next_char++;
        } while (chars != 0 && *next_char != 0);
    }
    chars = D_001DC0C4_sda;
    if (chars != 0 && *chars != 0) {
        next_char = chars;
        do {
            (*(void (**)(u8 *, s32))(*(u8 **)(widget + 0x60) + 0xC8))(widget, *next_char);
            next_char++;
        } while (chars != 0 && *next_char != 0);
    }
    chars = D_001DC0D4_sda;
    if (chars != 0 && *chars != 0) {
        next_char = chars;
        do {
            (*(void (**)(u8 *, s32))(*(u8 **)(widget + 0x60) + 0xC8))(widget, *next_char);
            next_char++;
        } while (chars != 0 && *next_char != 0);
    }
    chars = D_001DC0EC_sda;
    if (chars != 0 && *chars != 0) {
        next_char = chars;
        do {
            (*(void (**)(u8 *, s32))(*(u8 **)(widget + 0x60) + 0xC8))(widget, *next_char);
            next_char++;
        } while (chars != 0 && *next_char != 0);
    }
    fields->f148 |= 1;
    fields->f244 = 0;
    fields->shrink_to_fit = 0;
    *(u8 *)(widget + 0x4A5) = *(u8 *)(item + 0x116);
    return widget;
}
/* localdecomp:end func_L39_00684860 */

/* localdecomp:start func_L39_00684A68 */
/*
 * mp_text_field_destroy: Destructor of the text field widget class (vtable D_L39_0047C028: a
 * name string at +0x64 edited in place with the pad, five text elements at +0x130 to +0x140):
 * sets the vtable and runs the base destructor.
 */
extern u8 D_L39_0047C028[];
extern void func_L39_0067EEC8(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void func_L39_00684A68(void *widget, s32 flags)
{
    *(void **)((u8 *)widget + 96) = D_L39_0047C028;
    func_L39_0067EEC8(widget, flags);
}
/* localdecomp:end func_L39_00684A68 */

/* localdecomp:start func_L39_00684A90 */
/*
 * mp_text_field_set_size: Class method of the text field widget class (vtable D_L39_0047C028: a
 * name string at +0x64 edited in place with the pad, five text elements at +0x130 to +0x140):
 * passes a size pair to each of its five text elements through gui_element_set_size. Returns 1
 * if any returned non-zero.
 */
extern s32 func_L01_00517538(s32, f32, f32);

s32 func_L39_00684A90(void *self, f32 width, f32 height) {
    u8 *widget = (u8 *)self;
    s32 result = 0;

    if (*(s32 *)(widget + 0x130) != -1) {
        result = func_L01_00517538(*(s32 *)(widget + 0x130), width, height);
    }
    if (*(s32 *)(widget + 0x134) != -1) {
        result |= func_L01_00517538(*(s32 *)(widget + 0x134), width, height);
    }
    if (*(s32 *)(widget + 0x138) != -1) {
        result |= func_L01_00517538(*(s32 *)(widget + 0x138), width, height);
    }
    if (*(s32 *)(widget + 0x13C) != -1) {
        result |= func_L01_00517538(*(s32 *)(widget + 0x13C), width, height);
    }
    if (*(s32 *)(widget + 0x140) != -1) {
        result |= func_L01_00517538(*(s32 *)(widget + 0x140), width, height);
    }
    return result != 0;
}
/* localdecomp:end func_L39_00684A90 */

/* localdecomp:start func_L39_00684B58 */
/*
 * mp_text_field_set_flag: Class method of the text field widget class (vtable D_L39_0047C028: a
 * name string at +0x64 edited in place with the pad, five text elements at +0x130 to +0x140):
 * stores a flag byte (+0x248). Always returns 1.
 */
s32 func_L39_00684B58(void *self, s8 shrink_to_fit) {
    *(s8 *)((u8 *)self + 0x248) = shrink_to_fit;
    return 1;
}
/* localdecomp:end func_L39_00684B58 */

/* localdecomp:start func_L39_00684B68 */
/*
 * mp_text_field_set_flags: Class method of the text field widget class (vtable D_L39_0047C028:
 * a name string at +0x64 edited in place with the pad, five text elements at +0x130 to +0x140):
 * sets flags (mask fa, value fb) on its five text elements with gui_element_set_flags. Returns
 * 1 if any returned non-zero.
 */
extern s32 func_L01_00516AA0(s32, s32, s32);

s32 func_L39_00684B68(void *self, s32 mask, s32 value) {
    u8 *widget = (u8 *)self;
    s32 result = 0;

    if (*(s32 *)(widget + 0x130) != -1) {
        result = func_L01_00516AA0(*(s32 *)(widget + 0x130), mask, value);
    }
    if (*(s32 *)(widget + 0x134) != -1) {
        result |= func_L01_00516AA0(*(s32 *)(widget + 0x134), mask, value);
    }
    if (*(s32 *)(widget + 0x138) != -1) {
        result |= func_L01_00516AA0(*(s32 *)(widget + 0x138), mask, value);
    }
    if (*(s32 *)(widget + 0x13C) != -1) {
        result |= func_L01_00516AA0(*(s32 *)(widget + 0x13C), mask, value);
    }
    if (*(s32 *)(widget + 0x140) != -1) {
        result |= func_L01_00516AA0(*(s32 *)(widget + 0x140), mask, value);
    }
    return result != 0;
}
/* localdecomp:end func_L39_00684B68 */

/* localdecomp:start func_L39_00684C30 */
/*
 * mp_text_field_set_main_text_size: Class method of the text field widget class (vtable
 * D_L39_0047C028: a name string at +0x64 edited in place with the pad, five text elements at
 * +0x130 to +0x140): passes a size pair to the third text element (+0x138), the one that shows
 * the name.
 */
extern s32 func_L01_00517538(s32, f32, f32);

s32 func_L39_00684C30(void *self, f32 width, f32 height) {
    s32 element_id = *(s32 *)((u8 *)self + 0x138);

    if (element_id != -1) {
        return func_L01_00517538(element_id, width, height);
    }
    return 0;
}
/* localdecomp:end func_L39_00684C30 */

/* localdecomp:start func_L39_00684C60 */
/*
 * mp_text_field_set_style: Class method of the text field widget class (vtable D_L39_0047C028:
 * a name string at +0x64 edited in place with the pad, five text elements at +0x130 to +0x140):
 * passes a style pair to each of its five text elements (func_L01_00516C78). Returns 1 if any
 * returned non-zero.
 */
extern s32 func_L01_00516C78(s32, s32, s32);

s32 func_L39_00684C60(void *self, s32 style, s32 arg2) {
    
    s32 result = 0;

    if (*(s32 *)((u8 *)self + 0x130) != -1) {
        result = func_L01_00516C78(*(s32 *)((u8 *)self + 0x130), style, arg2);
    }
    if (*(s32 *)((u8 *)self + 0x134) != -1) {
        result |= func_L01_00516C78(*(s32 *)((u8 *)self + 0x134), style, arg2);
    }
    if (*(s32 *)((u8 *)self + 0x138) != -1) {
        result |= func_L01_00516C78(*(s32 *)((u8 *)self + 0x138), style, arg2);
    }
    if (*(s32 *)((u8 *)self + 0x13C) != -1) {
        result |= func_L01_00516C78(*(s32 *)((u8 *)self + 0x13C), style, arg2);
    }
    if (*(s32 *)((u8 *)self + 0x140) != -1) {
        result |= func_L01_00516C78(*(s32 *)((u8 *)self + 0x140), style, arg2);
    }
    return result != 0;
}
/* localdecomp:end func_L39_00684C60 */

/* localdecomp:start func_L39_00684D28 */
/*
 * mp_text_field_input: Class method of the text field widget class (vtable D_L39_0047C028: a
 * name string at +0x64 edited in place with the pad, five text elements at +0x130 to +0x140):
 * handles a menu event and returns 1 when it used it. Cross (7) opens the on-screen keyboard
 * (mp_menu_text_input) on the name. Triangle (5) leaves the editing mode. While the field is
 * active (+0x164), L1 (11) and R1 (14) move the cursor (R1 past the end adds a space), Right
 * (4) inserts a copy of the character under the cursor, Left (3) deletes it, Up (1) and Down
 * (2) step to the next and previous allowed character (the 256-bit set at +0x144), event 12
 * switches a letter between upper and lower case and event 15 starts a digit.
 */
typedef struct {
    u8 pad0[0x64];
    u8 name[0xC8];
    s32 max_len;
    u8 pad12C[0x144 - 0x130];
    u8 allowed_chars[0x20];
    u8 editing;
    u8 text[0xCB];
    s32 len;
    s32 cursor;
    u8 pad238[0x4A4 - 0x238];
    u8 f4A4;
    u8 f4A5;
} S_00684D28;

extern s32 func_L39_00688340(s32, s32, s32);
extern void *func_001206F4(void *, void *);
extern void *func_0011D380(void *, const void *, unsigned int);
extern void func_L39_00687450(s32, void *, void *, s32, s32, u8, u8);
__asm__(".extern D_L39_00247914, 16");
extern s32 D_L39_00247914;
extern u8 D_L39_00247848[];

s32 func_L39_00684D28(S_00684D28 *self, s32 event) {
    u8 saved_name[32];
    s32 cursor;
    s32 insert_at;
    s32 delete_at;
    s32 j;
    u8 ch;
    u8 first_up;
    u8 first_down;
    s32 used;

    used = 0;

    if (event == 7) {
        func_L39_00688340(4, 0, 0);
        func_001206F4(saved_name, self->name);
        func_L39_00687450(D_L39_00247914, D_L39_00247848, self->name, 0, self->max_len, self->f4A4, self->f4A5);
        used = 1;
    } else if (event == 5) {
        if (self->editing == 1) {
            self->editing = 0;
            used = 1;
        }
    } else if (self->editing != 0) {
        if (event == 11) {
            if (self->cursor > 0) {
                self->cursor = self->cursor - 1;
            }
        } else if (event == 14) {
            if (self->cursor < self->len - 1) {
                self->cursor = self->cursor + 1;
            } else if (self->cursor < self->max_len - 1) {
                self->len = self->len + 1;
                self->cursor = self->cursor + 1;
                self->text[self->cursor] = ' ';
            }
        }
        if (event == 4) {
            if (self->cursor < self->max_len - 1) {
                if (self->cursor < self->max_len - 2) {
                    for (j = self->max_len - 1; self->cursor < j; j--) {
                        self->text[j] = self->text[j - 1];
                    }
                    if (self->len < self->max_len) {
                        self->len = self->len + 1;
                    }
                }
                insert_at = self->cursor;
                self->cursor = insert_at + 1;
                if (self->cursor == 0) {
                    self->text[0] = 'A';
                } else {
                    self->text[self->cursor] = self->text[insert_at];
                }
                if (self->len - 1 < self->cursor) {
                    self->len = self->cursor + 1;
                }
            }
        } else if (event == 3) {
            delete_at = self->cursor;
            if (delete_at < 0) {
                goto done;
            }
            if (delete_at < self->len - 1) {
                if (delete_at > 0) {
                    func_0011D380((u8 *)(delete_at + (s32)self + 0x164), (u8 *)(delete_at + (s32)self + 0x165), self->max_len - delete_at);
                    self->cursor = self->cursor - 1;
                    self->len = self->len - 1;
                } else {
                    func_0011D380(&self->text[0], &self->text[1], self->max_len - 1);
                    self->len = self->len - 1;
                }
            } else {
                self->len = self->len - 1;
                self->cursor = delete_at - 1;
            }
        }
        cursor = self->cursor;
        if (self->cursor >= 0) {
            if (event == 1) {
                ch = self->text[cursor];
                first_up = ch;
                do {
                    if (ch < 0xFF) {
                        ch++;
                    } else {
                        ch = 0;
                    }
                    if ((self->allowed_chars[ch >> 3] >> (ch & 7)) & 1) {
                        break;
                    }
                } while (ch != first_up);
                self->text[self->cursor] = ch;
            } else if (event == 2) {
                ch = self->text[cursor];
                first_down = ch;
                do {
                    if (ch != 0) {
                        ch--;
                    } else {
                        ch = 0xFF;
                    }
                    if ((self->allowed_chars[ch >> 3] >> (ch & 7)) & 1) {
                        break;
                    }
                } while (ch != first_down);
                self->text[self->cursor] = ch;
            } else if (event == 12) {
                if (self->text[cursor] >= 'A' && self->text[cursor] <= 'Z') {
                    self->text[self->cursor] = self->text[cursor] + 0x20;
                } else if (self->text[cursor] >= 'a' && self->text[cursor] <= 'z') {
                    self->text[self->cursor] = self->text[cursor] - 0x20;
                } else {
                    self->text[cursor] = 'A';
                }
            } else if (event == 15) {
                if (self->text[cursor] < '0' || self->text[cursor] > '9') {
                    self->text[cursor] = '0';
                }
            }
        }
done:
        used = 1;
    }
    return used;
}
/* localdecomp:end func_L39_00684D28 */

/* localdecomp:start func_L39_006850F8 */
/*
 * mp_text_field_create_elements: Class method of the text field widget class (vtable
 * D_L39_0047C028: a name string at +0x64 edited in place with the pad, five text elements at
 * +0x130 to +0x140): creates its five text elements if they do not exist yet. Each gets an id,
 * is attached to the slot container D_0024736C, gets alignment 1 and the font mode (1 when
 * +0x240 is 1, else 2). The second one shows D_00247388.
 */
extern s32 func_L39_0067F1B0(void);
extern s32 func_003E5360(s32);
extern void func_003E8630(s32, s32);
extern s32 func_L01_00516C78(s32, s32, s32);
extern s32 func_003E7F20(s32, s32);
extern s32 func_L01_00516FD8(s32, s32);
extern s32 D_0024736C;
__asm__(".extern D_0024736C, 16");
extern s32 D_00247388;
__asm__(".extern D_00247388, 16");

void func_L39_006850F8(void *self) {
    s32 font_mode = (*(s32 *)((u8 *)self + 0x240) == 1) ? 1 : 2;

    if (*(s32 *)((u8 *)self + 0x130) == -1) {
        *(s32 *)((u8 *)self + 0x130) = func_L39_0067F1B0();
        func_003E5360(*(s32 *)((u8 *)self + 0x130));
        func_003E8630(D_0024736C, *(s32 *)((u8 *)self + 0x130));
        func_L01_00516C78(*(s32 *)((u8 *)self + 0x130), 1, 3);
        func_003E7F20(*(s32 *)((u8 *)self + 0x130), font_mode);
    }
    if (*(s32 *)((u8 *)self + 0x134) == -1) {
        *(s32 *)((u8 *)self + 0x134) = func_L39_0067F1B0();
        func_003E5360(*(s32 *)((u8 *)self + 0x134));
        func_L01_00516FD8(*(s32 *)((u8 *)self + 0x134), (s32)&D_00247388);
        func_003E8630(D_0024736C, *(s32 *)((u8 *)self + 0x134));
        func_L01_00516C78(*(s32 *)((u8 *)self + 0x134), 1, 3);
        func_003E7F20(*(s32 *)((u8 *)self + 0x134), font_mode);
    }
    if (*(s32 *)((u8 *)self + 0x138) == -1) {
        *(s32 *)((u8 *)self + 0x138) = func_L39_0067F1B0();
        func_003E5360(*(s32 *)((u8 *)self + 0x138));
        func_003E8630(D_0024736C, *(s32 *)((u8 *)self + 0x138));
        func_L01_00516C78(*(s32 *)((u8 *)self + 0x138), 1, 3);
        func_003E7F20(*(s32 *)((u8 *)self + 0x138), font_mode);
    }
    if (*(s32 *)((u8 *)self + 0x13C) == -1) {
        *(s32 *)((u8 *)self + 0x13C) = func_L39_0067F1B0();
        func_003E5360(*(s32 *)((u8 *)self + 0x13C));
        func_003E8630(D_0024736C, *(s32 *)((u8 *)self + 0x13C));
        func_L01_00516C78(*(s32 *)((u8 *)self + 0x13C), 1, 3);
        func_003E7F20(*(s32 *)((u8 *)self + 0x13C), font_mode);
    }
    if (*(s32 *)((u8 *)self + 0x140) == -1) {
        *(s32 *)((u8 *)self + 0x140) = func_L39_0067F1B0();
        func_003E5360(*(s32 *)((u8 *)self + 0x140));
        func_003E8630(D_0024736C, *(s32 *)((u8 *)self + 0x140));
        func_L01_00516C78(*(s32 *)((u8 *)self + 0x140), 1, 3);
        func_003E7F20(*(s32 *)((u8 *)self + 0x140), font_mode);
    }
}
/* localdecomp:end func_L39_006850F8 */

/* localdecomp:start func_L39_006852C8 */
/*
 * mp_text_field_set_font_mode: Class method of the text field widget class (vtable
 * D_L39_0047C028: a name string at +0x64 edited in place with the pad, five text elements at
 * +0x130 to +0x140): stores the font mode (+0x240) and applies it (1 when it is 1, else 2) to
 * the five text elements. Returns 1.
 */
extern s32 func_003E7F20(s32, s32);

s32 func_L39_006852C8(void *self, s32 font_mode) {
    s32 mode;

    *(s32 *)((u8 *)self + 0x240) = font_mode;
    mode = 2;
    if (font_mode == 1) {
        mode = 1;
    }
    if (*(s32 *)((u8 *)self + 0x130) != -1) {
        func_003E7F20(*(s32 *)((u8 *)self + 0x130), mode);
    }
    if (*(s32 *)((u8 *)self + 0x134) != -1) {
        func_003E7F20(*(s32 *)((u8 *)self + 0x134), mode);
    }
    if (*(s32 *)((u8 *)self + 0x138) != -1) {
        func_003E7F20(*(s32 *)((u8 *)self + 0x138), mode);
    }
    if (*(s32 *)((u8 *)self + 0x13C) != -1) {
        func_003E7F20(*(s32 *)((u8 *)self + 0x13C), mode);
    }
    if (*(s32 *)((u8 *)self + 0x140) != -1) {
        func_003E7F20(*(s32 *)((u8 *)self + 0x140), mode);
    }
    return 1;
}
/* localdecomp:end func_L39_006852C8 */

/* localdecomp:start func_L39_00685378 */
/*
 * mp_text_field_forget_elements: Class method of the text field widget class (vtable
 * D_L39_0047C028: a name string at +0x64 edited in place with the pad, five text elements at
 * +0x130 to +0x140): forgets the five text elements (ids -1).
 */
void func_L39_00685378(void *self) {
    *(s32 *)((u8 *)self + 0x130) = -1;
    *(s32 *)((u8 *)self + 0x134) = -1;
    *(s32 *)((u8 *)self + 0x138) = -1;
    *(s32 *)((u8 *)self + 0x13C) = -1;
    *(s32 *)((u8 *)self + 0x140) = -1;
}
/* localdecomp:end func_L39_00685378 */
