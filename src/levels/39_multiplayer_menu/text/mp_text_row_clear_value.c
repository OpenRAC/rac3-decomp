#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/text/mp_text_row_clear_value.h"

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
typedef struct S_00686768 {
    u8 pad[0x110];
    u8 *arr[1];
} S_00686768;

/* declared by functions of L39_00681758.c, which this file was cut from */
extern void mp_widget_destroy(u8 *, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_text_scale(s32);
extern MpButtonWidget *mp_menu_widget_init(void *, void *);
s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_size(s32, f32, f32);

/* localdecomp:start func_L39_00684488 */
/*
 * mp_text_row_clear_value: Class method of the text row widget class (vtable `mp_text_row_vtable`):
 * clears the 0x50-byte value string (+0x64).
 */
void mp_memset(s32, s32, s32);

void mp_text_row_clear_value(s32 self) {
    mp_memset(self + 0x64, 0, 0x50);
}
/* localdecomp:end func_L39_00684488 */

/* localdecomp:start func_L39_006844B0 */
/*
 * mp_text_row_set_value_offset: Class method of the text row widget class (vtable
 * `mp_text_row_vtable`): sets the offset of the value text from the name (+0x58) and turns the offset
 * on (+0xC0 = 1).
 */
void mp_text_row_set_value_offset(void *self, f32 offset) {
    *(f32 *)((u8 *)self + 0x58) = offset;
    *(s32 *)((u8 *)self + 0xC0) = 1;
}
/* localdecomp:end func_L39_006844B0 */

/* localdecomp:start func_L39_006844C0 */
/*
 * mp_text_row_set_clip_width: Class method of the text row widget class (vtable
 * `mp_text_row_vtable`): sets the width (+0x4C) beyond which the value is clipped and turns clipping
 * on (+0x48 = 1).
 */
void mp_text_row_set_clip_width(void *self, f32 width) {
    *(f32 *)((u8 *)self + 0x4C) = width;
    *(s32 *)((u8 *)self + 0x48) = 1;
}
/* localdecomp:end func_L39_006844C0 */

/* localdecomp:start func_L39_006844D0 */
/*
 * mp_text_row_get_value: Class method of the text row widget class (vtable `mp_text_row_vtable`):
 * returns a pointer to the value string (+0x64).
 */
s32 mp_text_row_get_value(s32 self) {
    return self + 0x64;
}
/* localdecomp:end func_L39_006844D0 */

LINKER_REMNANT("asm/levels", func_L39_006844D8);

/* localdecomp:start func_L39_006844E0 */
/*
 * mp_text_line_init: Constructor of the text line widget class (vtable `mp_text_line_vtable`: one text
 * element at +0x468, a 0x400-byte text buffer at +0x64, an optional external text pointer at
 * +0x464, font mode at +0x46C). Runs the base constructor, sets the vtable and clears the
 * element id (-1), the external text pointer and the font mode.
 */
extern MpButtonWidget *mp_menu_widget_init(void *, void *);
extern u8 mp_text_line_vtable[];

void *mp_text_line_init(void *self, void *item) {
    mp_menu_widget_init(self, item);
    *(s32 *)((u8 *)self + 0x468) = -1;
    *(void **)((u8 *)self + 0x60) = mp_text_line_vtable;
    *(s32 *)((u8 *)self + 0x464) = 0;
    *(s32 *)((u8 *)self + 0x46C) = 0;
    return self;
}
/* localdecomp:end func_L39_006844E0 */

/* localdecomp:start func_L39_00684528 */
/*
 * mp_text_line_destroy: Destructor of the text line widget class (vtable `mp_text_line_vtable`: one
 * text element at +0x468, a 0x400-byte text buffer at +0x64, an optional external text pointer
 * at +0x464, font mode at +0x46C): sets the vtable and runs the base destructor.
 */
extern u8 mp_text_line_vtable[];
extern void mp_widget_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_text_line_destroy(void *widget, s32 flags)
{
    *(void **)((u8 *)widget + 96) = mp_text_line_vtable;
    mp_widget_destroy(widget, flags);
}
/* localdecomp:end func_L39_00684528 */

/* localdecomp:start func_L39_00684550 */
/*
 * mp_text_line_set_text_pointer: Class method of the text line widget class (vtable
 * `mp_text_line_vtable`: one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional
 * external text pointer at +0x464, font mode at +0x46C): sets the external text pointer
 * (+0x464). When it is set the line shows that string instead of its own buffer.
 */
void mp_text_line_set_text_pointer(void *self, s32 text) {
    *(s32 *)((u8 *)self + 0x464) = text;
}
/* localdecomp:end func_L39_00684550 */

/* localdecomp:start func_L39_00684558 */
/*
 * mp_text_line_set_size: Class method of the text line widget class (vtable `mp_text_line_vtable`: one
 * text element at +0x468, a 0x400-byte text buffer at +0x64, an optional external text pointer
 * at +0x464, font mode at +0x46C): stores the size (+0x58, +0x5C) when the element exists.
 * Returns 1, or 0 when there is no element.
 */
s32 mp_text_line_set_size(void *self, f32 width, f32 height) {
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
 * mp_text_line_set_origin: Class method of the text line widget class (vtable `mp_text_line_vtable`:
 * one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional external text
 * pointer at +0x464, font mode at +0x46C): stores the origin (+0x50, +0x54) when the element
 * exists.
 */
void mp_text_line_set_origin(void *self, f32 x, f32 y) {
    if (*(s32 *)((u8 *)self + 0x468) != -1) {
        *(f32 *)((u8 *)self + 0x50) = x;
        *(f32 *)((u8 *)self + 0x54) = y;
    }
}
/* localdecomp:end func_L39_00684580 */

/* localdecomp:start func_L39_006845A0 */
/*
 * mp_text_line_call_element: Class method of the text line widget class (vtable `mp_text_line_vtable`:
 * one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional external text
 * pointer at +0x464, font mode at +0x46C): calls `gui_element_set_text_scale` on the text element. Returns
 * 0 when there is none.
 */
extern s32 gui_element_set_text_scale(s32);

s32 mp_text_line_call_element(void *self) {
    s32 element_id = *(s32 *)((u8 *)self + 0x468);

    if (element_id != -1) {
        return gui_element_set_text_scale(element_id);
    }
    return 0;
}
/* localdecomp:end func_L39_006845A0 */

/* localdecomp:start func_L39_006845D0 */
/*
 * mp_text_line_set_flags: Class method of the text line widget class (vtable `mp_text_line_vtable`:
 * one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional external text
 * pointer at +0x464, font mode at +0x46C): sets flags (mask arg1, value arg2) on the text
 * element with gui_element_set_flags. Returns 0 when there is none.
 */
extern s32 gui_element_set_flags(s32, s32, s32);

s32 mp_text_line_set_flags(void *self, s32 mask, s32 value) {
    s32 element_id = *(s32 *)((u8 *)self + 0x468);

    if (element_id != -1) {
        return gui_element_set_flags(element_id, mask, value);
    }
    return 0;
}
/* localdecomp:end func_L39_006845D0 */

/* localdecomp:start func_L39_00684600 */
/*
 * mp_text_line_call_element_b: Class method of the text line widget class (vtable
 * `mp_text_line_vtable`: one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional
 * external text pointer at +0x464, font mode at +0x46C): calls func_L01_00518670 on the text
 * element. Returns 0 when there is none.
 */
extern s32 func_L01_00518670(s32);

s32 mp_text_line_call_element_b(void *self) {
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
 * `mp_text_line_vtable`: one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional
 * external text pointer at +0x464, font mode at +0x46C): calls `mp_gui_element_call_f32x2` on the text
 * element. Returns 0 when there is none.
 */
s32 mp_gui_element_call_f32x2(s32);

s32 mp_text_line_call_element_c(void *self) {
    s32 element_id;
    s32 result;

    element_id = *(s32 *)((u8 *)self + 0x468);
    result = 0;
    if (element_id != -1) {
        result = mp_gui_element_call_f32x2(element_id);
    }
    return result;
}
/* localdecomp:end func_L39_00684630 */

/* localdecomp:start func_L39_00684668 */
/*
 * mp_text_line_set_font_mode: Class method of the text line widget class (vtable
 * `mp_text_line_vtable`: one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional
 * external text pointer at +0x464, font mode at +0x46C): stores the font mode (+0x46C) and
 * applies it (1 when it is 1, else 2) to the text element. Returns 1.
 */
extern s32 gui_element_set_font(s32, s32);

s32 mp_text_line_set_font_mode(void *self, s32 font_mode) {
    s32 mode;

    *(s32 *)((u8 *)self + 0x46C) = font_mode;
    mode = 2;
    if (font_mode == 1) {
        mode = 1;
    }
    if (*(s32 *)((u8 *)self + 0x468) != -1) {
        gui_element_set_font(*(s32 *)((u8 *)self + 0x468), mode);
    }
    return 1;
}
/* localdecomp:end func_L39_00684668 */

/* localdecomp:start func_L39_006846B0 */
/*
 * mp_text_line_create_element: Class method of the text line widget class (vtable
 * `mp_text_line_vtable`: one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional
 * external text pointer at +0x464, font mode at +0x46C): creates the text element if it does
 * not exist yet, gives it the font mode and attaches it to `mp_menu_widget_container_id`.
 */
extern s32 mp_menu_slot_next_id(void);
extern void gui_text_box_add(s32);
extern s32 gui_element_set_font(s32, s32);
extern void gui_container_add(s32, s32);
extern s32 mp_menu_widget_container_id;

void mp_text_line_create_element(void *self) {
    s32 mode = (*(s32 *)((u8 *)self + 0x46C) == 1) ? 1 : 2;

    if (*(s32 *)((u8 *)self + 0x468) == -1) {
        *(s32 *)((u8 *)self + 0x468) = mp_menu_slot_next_id();
        gui_text_box_add(*(s32 *)((u8 *)self + 0x468));
        gui_element_set_font(*(s32 *)((u8 *)self + 0x468), mode);
        gui_container_add(mp_menu_widget_container_id, *(s32 *)((u8 *)self + 0x468));
    }
}
/* localdecomp:end func_L39_006846B0 */

/* localdecomp:start func_L39_00684728 */
/*
 * mp_text_line_forget_element: Class method of the text line widget class (vtable
 * `mp_text_line_vtable`: one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional
 * external text pointer at +0x464, font mode at +0x46C): forgets the text element (id -1).
 */
void mp_text_line_forget_element(void *self) {
    *(s32 *)((u8 *)self + 0x468) = -1;
}
/* localdecomp:end func_L39_00684728 */

/* localdecomp:start func_L39_00684738 */
/*
 * mp_text_line_update: Per-frame update of the text line widget class (vtable `mp_text_line_vtable`:
 * one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional external text
 * pointer at +0x464, font mode at +0x46C). Hides the element for state 0. Otherwise it shows
 * the external text if one is set, or the own buffer, with the stored size, at the widget's
 * position in gold (0x8066CCFF).
 */
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);

void mp_text_line_update(void *self) {
    f32 pos[2];
    f32 y;

    if (*(s32 *)((u8 *)self + 0x468) == -1) {
        return;
    }
    if (*(s32 *)((u8 *)self + 0x4) == 0) {
        gui_element_set_flags(*(s32 *)((u8 *)self + 0x468), 1, 0);
        return;
    }
    gui_element_set_flags(*(s32 *)((u8 *)self + 0x468), 1, 1);
    (*(s32 (**)(void *, void *, void *))((u8 *)(*(void **)((u8 *)self + 0x60)) + 0x30))(self, pos, &pos[1]);
    if (*(s32 *)((u8 *)self + 0x464) != 0) {
        gui_element_set_text(*(s32 *)((u8 *)self + 0x468), *(s32 *)((u8 *)self + 0x464));
    } else {
        gui_element_set_text(*(s32 *)((u8 *)self + 0x468), (s32)((u8 *)self + 0x64));
    }
    gui_element_set_size(*(s32 *)((u8 *)self + 0x468), *(f32 *)((u8 *)self + 0x58), *(f32 *)((u8 *)self + 0x5C));
    y = pos[1];
    gui_element_set_position(*(s32 *)((u8 *)self + 0x468), pos[0], y);
    gui_element_set_colour(*(s32 *)((u8 *)self + 0x468), 0x8066CCFF);
}
/* localdecomp:end func_L39_00684738 */

/* localdecomp:start func_L39_006847F8 */
/*
 * mp_text_line_clear_text: Class method of the text line widget class (vtable `mp_text_line_vtable`:
 * one text element at +0x468, a 0x400-byte text buffer at +0x64, an optional external text
 * pointer at +0x464, font mode at +0x46C): clears the 0x400-byte text buffer (+0x64).
 */
void mp_memset(s32, s32, s32);

void mp_text_line_clear_text(s32 self) {
    mp_memset(self + 0x64, 0, 0x400);
}
/* localdecomp:end func_L39_006847F8 */

/* localdecomp:start func_L39_00684820 */
/*
 * mp_text_line_set_text: Class method of the text line widget class (vtable `mp_text_line_vtable`: one
 * text element at +0x468, a 0x400-byte text buffer at +0x64, an optional external text pointer
 * at +0x464, font mode at +0x46C): copies text into its 0x400-byte buffer and clears the byte
 * at +0x463.
 */
void mp_strncpy(s32, s32, s32);
void mp_text_line_set_text(void *self, s32 text) {
    mp_strncpy(self + 0x64, text, 0x400);
    *(s8 *)((u8 *)self + 0x463) = 0;
}
/* localdecomp:end func_L39_00684820 */

/* localdecomp:start func_L39_00684850 */
/*
 * mp_text_line_get_text: Class method of the text line widget class (vtable `mp_text_line_vtable`: one
 * text element at +0x468, a 0x400-byte text buffer at +0x64, an optional external text pointer
 * at +0x464, font mode at +0x46C): returns a pointer to the text buffer (+0x64).
 */
s32 mp_text_line_get_text(s32 self) {
    return self + 0x64;
}
/* localdecomp:end func_L39_00684850 */

LINKER_REMNANT("asm/levels", func_L39_00684858);

/* localdecomp:start func_L39_00684860 */
/*
 * mp_text_field_init: Constructor of the text field widget class (vtable `mp_text_field_vtable`: a name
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
extern MpButtonWidget *mp_menu_widget_init(void *, void *);
extern u8 mp_text_field_vtable[];
extern void mp_strncpy(s32, s32, s32);
extern u8 *D_001DC0A4_sda;
extern u8 *D_001DC0C4_sda;
extern u8 *D_001DC0D4_sda;
extern u8 *D_001DC0EC_sda;

void *mp_text_field_init(void *self, void *item_raw) {
    S_00684860 *fields = self;
    u8 *widget = self;
    u8 *item = item_raw;
    u8 *chars;
    u8 *next_char;
    s32 max_len;

    mp_menu_widget_init(self, item_raw);
    fields->vtable = mp_text_field_vtable;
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
        mp_strncpy((s32)(widget + 0x64), (s32)(item + 0x48), 0xC8);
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
 * mp_text_field_destroy: Destructor of the text field widget class (vtable `mp_text_field_vtable`: a
 * name string at +0x64 edited in place with the pad, five text elements at +0x130 to +0x140):
 * sets the vtable and runs the base destructor.
 */
extern u8 mp_text_field_vtable[];
extern void mp_widget_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_text_field_destroy(void *widget, s32 flags)
{
    *(void **)((u8 *)widget + 96) = mp_text_field_vtable;
    mp_widget_destroy(widget, flags);
}
/* localdecomp:end func_L39_00684A68 */

/* localdecomp:start func_L39_00684A90 */
/*
 * mp_text_field_set_size: Class method of the text field widget class (vtable `mp_text_field_vtable`: a
 * name string at +0x64 edited in place with the pad, five text elements at +0x130 to +0x140):
 * passes a size pair to each of its five text elements through gui_element_set_size. Returns 1
 * if any returned non-zero.
 */
extern s32 gui_element_set_size(s32, f32, f32);

s32 mp_text_field_set_size(void *self, f32 width, f32 height) {
    u8 *widget = (u8 *)self;
    s32 result = 0;

    if (*(s32 *)(widget + 0x130) != -1) {
        result = gui_element_set_size(*(s32 *)(widget + 0x130), width, height);
    }
    if (*(s32 *)(widget + 0x134) != -1) {
        result |= gui_element_set_size(*(s32 *)(widget + 0x134), width, height);
    }
    if (*(s32 *)(widget + 0x138) != -1) {
        result |= gui_element_set_size(*(s32 *)(widget + 0x138), width, height);
    }
    if (*(s32 *)(widget + 0x13C) != -1) {
        result |= gui_element_set_size(*(s32 *)(widget + 0x13C), width, height);
    }
    if (*(s32 *)(widget + 0x140) != -1) {
        result |= gui_element_set_size(*(s32 *)(widget + 0x140), width, height);
    }
    return result != 0;
}
/* localdecomp:end func_L39_00684A90 */

/* localdecomp:start func_L39_00684B58 */
/*
 * mp_text_field_set_flag: Class method of the text field widget class (vtable `mp_text_field_vtable`: a
 * name string at +0x64 edited in place with the pad, five text elements at +0x130 to +0x140):
 * stores a flag byte (+0x248). Always returns 1.
 */
s32 mp_text_field_set_flag(void *self, s8 shrink_to_fit) {
    *(s8 *)((u8 *)self + 0x248) = shrink_to_fit;
    return 1;
}
/* localdecomp:end func_L39_00684B58 */

/* localdecomp:start func_L39_00684B68 */
/*
 * mp_text_field_set_flags: Class method of the text field widget class (vtable `mp_text_field_vtable`:
 * a name string at +0x64 edited in place with the pad, five text elements at +0x130 to +0x140):
 * sets flags (mask fa, value fb) on its five text elements with gui_element_set_flags. Returns
 * 1 if any returned non-zero.
 */
extern s32 gui_element_set_flags(s32, s32, s32);

s32 mp_text_field_set_flags(void *self, s32 mask, s32 value) {
    u8 *widget = (u8 *)self;
    s32 result = 0;

    if (*(s32 *)(widget + 0x130) != -1) {
        result = gui_element_set_flags(*(s32 *)(widget + 0x130), mask, value);
    }
    if (*(s32 *)(widget + 0x134) != -1) {
        result |= gui_element_set_flags(*(s32 *)(widget + 0x134), mask, value);
    }
    if (*(s32 *)(widget + 0x138) != -1) {
        result |= gui_element_set_flags(*(s32 *)(widget + 0x138), mask, value);
    }
    if (*(s32 *)(widget + 0x13C) != -1) {
        result |= gui_element_set_flags(*(s32 *)(widget + 0x13C), mask, value);
    }
    if (*(s32 *)(widget + 0x140) != -1) {
        result |= gui_element_set_flags(*(s32 *)(widget + 0x140), mask, value);
    }
    return result != 0;
}
/* localdecomp:end func_L39_00684B68 */

/* localdecomp:start func_L39_00684C30 */
/*
 * mp_text_field_set_main_text_size: Class method of the text field widget class (vtable
 * `mp_text_field_vtable`: a name string at +0x64 edited in place with the pad, five text elements at
 * +0x130 to +0x140): passes a size pair to the third text element (+0x138), the one that shows
 * the name.
 */
extern s32 gui_element_set_size(s32, f32, f32);

s32 mp_text_field_set_main_text_size(void *self, f32 width, f32 height) {
    s32 element_id = *(s32 *)((u8 *)self + 0x138);

    if (element_id != -1) {
        return gui_element_set_size(element_id, width, height);
    }
    return 0;
}
/* localdecomp:end func_L39_00684C30 */

/* localdecomp:start func_L39_00684C60 */
/*
 * mp_text_field_set_style: Class method of the text field widget class (vtable `mp_text_field_vtable`:
 * a name string at +0x64 edited in place with the pad, five text elements at +0x130 to +0x140):
 * passes a style pair to each of its five text elements (`gui_l01_element_set_alignment`). Returns 1 if any
 * returned non-zero.
 */
extern s32 gui_l01_element_set_alignment(s32, s32, s32);

s32 mp_text_field_set_style(void *self, s32 style, s32 arg2) {
    
    s32 result = 0;

    if (*(s32 *)((u8 *)self + 0x130) != -1) {
        result = gui_l01_element_set_alignment(*(s32 *)((u8 *)self + 0x130), style, arg2);
    }
    if (*(s32 *)((u8 *)self + 0x134) != -1) {
        result |= gui_l01_element_set_alignment(*(s32 *)((u8 *)self + 0x134), style, arg2);
    }
    if (*(s32 *)((u8 *)self + 0x138) != -1) {
        result |= gui_l01_element_set_alignment(*(s32 *)((u8 *)self + 0x138), style, arg2);
    }
    if (*(s32 *)((u8 *)self + 0x13C) != -1) {
        result |= gui_l01_element_set_alignment(*(s32 *)((u8 *)self + 0x13C), style, arg2);
    }
    if (*(s32 *)((u8 *)self + 0x140) != -1) {
        result |= gui_l01_element_set_alignment(*(s32 *)((u8 *)self + 0x140), style, arg2);
    }
    return result != 0;
}
/* localdecomp:end func_L39_00684C60 */

/* localdecomp:start func_L39_00684D28 */
/*
 * mp_text_field_input: Class method of the text field widget class (vtable `mp_text_field_vtable`: a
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
} MpTextFieldWidget;

extern s32 level_sound_play_now(s32, s32, s32);
extern void *mp_strcpy(void *, void *);
extern void *mp_memcpy(void *, const void *, unsigned int);
extern void mp_menu_text_input(s32, void *, void *, s32, s32, u8, u8);
__asm__(".extern D_L39_00247914, 16");
extern s32 mp_menu_manager;
extern u8 mp_text_field_keyboard_title[];

s32 mp_text_field_input(MpTextFieldWidget *self, s32 event) {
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
        level_sound_play_now(4, 0, 0);
        mp_strcpy(saved_name, self->name);
        mp_menu_text_input(mp_menu_manager, mp_text_field_keyboard_title, self->name, 0, self->max_len, self->f4A4, self->f4A5);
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
                    mp_memcpy((u8 *)(delete_at + (s32)self + 0x164), (u8 *)(delete_at + (s32)self + 0x165), self->max_len - delete_at);
                    self->cursor = self->cursor - 1;
                    self->len = self->len - 1;
                } else {
                    mp_memcpy(&self->text[0], &self->text[1], self->max_len - 1);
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
 * `mp_text_field_vtable`: a name string at +0x64 edited in place with the pad, five text elements at
 * +0x130 to +0x140): creates its five text elements if they do not exist yet. Each gets an id,
 * is attached to the slot container `mp_widget_parent_element_id`, gets alignment 1 and the font mode (1 when
 * +0x240 is 1, else 2). The second one shows `mp_colon_text`.
 */
extern s32 mp_menu_slot_next_id(void);
extern s32 gui_create_text(s32);
extern void gui_container_add(s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 mp_widget_parent_element_id;
__asm__(".extern D_0024736C, 16");
extern s32 mp_colon_text;
__asm__(".extern D_00247388, 16");

void mp_text_field_create_elements(void *self) {
    s32 font_mode = (*(s32 *)((u8 *)self + 0x240) == 1) ? 1 : 2;

    if (*(s32 *)((u8 *)self + 0x130) == -1) {
        *(s32 *)((u8 *)self + 0x130) = mp_menu_slot_next_id();
        gui_create_text(*(s32 *)((u8 *)self + 0x130));
        gui_container_add(mp_widget_parent_element_id, *(s32 *)((u8 *)self + 0x130));
        gui_l01_element_set_alignment(*(s32 *)((u8 *)self + 0x130), 1, 3);
        gui_element_set_font(*(s32 *)((u8 *)self + 0x130), font_mode);
    }
    if (*(s32 *)((u8 *)self + 0x134) == -1) {
        *(s32 *)((u8 *)self + 0x134) = mp_menu_slot_next_id();
        gui_create_text(*(s32 *)((u8 *)self + 0x134));
        gui_element_set_text(*(s32 *)((u8 *)self + 0x134), (s32)&mp_colon_text);
        gui_container_add(mp_widget_parent_element_id, *(s32 *)((u8 *)self + 0x134));
        gui_l01_element_set_alignment(*(s32 *)((u8 *)self + 0x134), 1, 3);
        gui_element_set_font(*(s32 *)((u8 *)self + 0x134), font_mode);
    }
    if (*(s32 *)((u8 *)self + 0x138) == -1) {
        *(s32 *)((u8 *)self + 0x138) = mp_menu_slot_next_id();
        gui_create_text(*(s32 *)((u8 *)self + 0x138));
        gui_container_add(mp_widget_parent_element_id, *(s32 *)((u8 *)self + 0x138));
        gui_l01_element_set_alignment(*(s32 *)((u8 *)self + 0x138), 1, 3);
        gui_element_set_font(*(s32 *)((u8 *)self + 0x138), font_mode);
    }
    if (*(s32 *)((u8 *)self + 0x13C) == -1) {
        *(s32 *)((u8 *)self + 0x13C) = mp_menu_slot_next_id();
        gui_create_text(*(s32 *)((u8 *)self + 0x13C));
        gui_container_add(mp_widget_parent_element_id, *(s32 *)((u8 *)self + 0x13C));
        gui_l01_element_set_alignment(*(s32 *)((u8 *)self + 0x13C), 1, 3);
        gui_element_set_font(*(s32 *)((u8 *)self + 0x13C), font_mode);
    }
    if (*(s32 *)((u8 *)self + 0x140) == -1) {
        *(s32 *)((u8 *)self + 0x140) = mp_menu_slot_next_id();
        gui_create_text(*(s32 *)((u8 *)self + 0x140));
        gui_container_add(mp_widget_parent_element_id, *(s32 *)((u8 *)self + 0x140));
        gui_l01_element_set_alignment(*(s32 *)((u8 *)self + 0x140), 1, 3);
        gui_element_set_font(*(s32 *)((u8 *)self + 0x140), font_mode);
    }
}
/* localdecomp:end func_L39_006850F8 */

/* localdecomp:start func_L39_006852C8 */
/*
 * mp_text_field_set_font_mode: Class method of the text field widget class (vtable
 * `mp_text_field_vtable`: a name string at +0x64 edited in place with the pad, five text elements at
 * +0x130 to +0x140): stores the font mode (+0x240) and applies it (1 when it is 1, else 2) to
 * the five text elements. Returns 1.
 */
extern s32 gui_element_set_font(s32, s32);

s32 mp_text_field_set_font_mode(void *self, s32 font_mode) {
    s32 mode;

    *(s32 *)((u8 *)self + 0x240) = font_mode;
    mode = 2;
    if (font_mode == 1) {
        mode = 1;
    }
    if (*(s32 *)((u8 *)self + 0x130) != -1) {
        gui_element_set_font(*(s32 *)((u8 *)self + 0x130), mode);
    }
    if (*(s32 *)((u8 *)self + 0x134) != -1) {
        gui_element_set_font(*(s32 *)((u8 *)self + 0x134), mode);
    }
    if (*(s32 *)((u8 *)self + 0x138) != -1) {
        gui_element_set_font(*(s32 *)((u8 *)self + 0x138), mode);
    }
    if (*(s32 *)((u8 *)self + 0x13C) != -1) {
        gui_element_set_font(*(s32 *)((u8 *)self + 0x13C), mode);
    }
    if (*(s32 *)((u8 *)self + 0x140) != -1) {
        gui_element_set_font(*(s32 *)((u8 *)self + 0x140), mode);
    }
    return 1;
}
/* localdecomp:end func_L39_006852C8 */

/* localdecomp:start func_L39_00685378 */
/*
 * mp_text_field_forget_elements: Class method of the text field widget class (vtable
 * `mp_text_field_vtable`: a name string at +0x64 edited in place with the pad, five text elements at
 * +0x130 to +0x140): forgets the five text elements (ids -1).
 */
void mp_text_field_forget_elements(void *self) {
    *(s32 *)((u8 *)self + 0x130) = -1;
    *(s32 *)((u8 *)self + 0x134) = -1;
    *(s32 *)((u8 *)self + 0x138) = -1;
    *(s32 *)((u8 *)self + 0x13C) = -1;
    *(s32 *)((u8 *)self + 0x140) = -1;
}
/* localdecomp:end func_L39_00685378 */
