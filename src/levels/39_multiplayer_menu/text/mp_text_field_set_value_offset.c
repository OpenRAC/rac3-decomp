#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/text/mp_text_field_set_value_offset.h"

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
    s32 (*get_position)(void *, void *, void *);
    s32 (*get_size)(void *, void *, void *);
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

/* declared by functions of L39_00684488.c, which this file was cut from */
void mp_memset(s32, s32, s32);
extern MpButtonWidget *mp_menu_widget_init(void *, void *);
extern void mp_widget_destroy(u8 *, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 mp_menu_slot_next_id(void);
extern void gui_container_add(s32, s32);
extern s32 mp_menu_widget_container_id;
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
void mp_strncpy(s32, s32, s32);
extern void mp_strncpy(s32, s32, s32);

/* localdecomp:start func_L39_00685998 */
/*
 * mp_text_field_set_value_offset: Class method of the text field widget class (vtable
 * `mp_text_field_vtable`): sets the offset of the name text from the label (+0x58) and marks it as set
 * (+0x23C = 1).
 */
void mp_text_field_set_value_offset(void *self, f32 offset) {
    *(f32 *)((u8 *)self + 0x58) = offset;
    *(s32 *)((u8 *)self + 0x23C) = 1;
}
/* localdecomp:end func_L39_00685998 */

/* localdecomp:start func_L39_006859A8 */
/*
 * mp_text_field_clear: Class method of the text field widget class (vtable `mp_text_field_vtable`):
 * clears the name (+0x64) and its masked copy (+0x3DC), each 0xC8 bytes.
 */
void mp_memset(s32, s32, s32);

void mp_text_field_clear(s32 self) {
    mp_memset(self + 0x64, 0, 0xC8);
    mp_memset(self + 0x3DC, 0, 0xC8);
}
/* localdecomp:end func_L39_006859A8 */

/* localdecomp:start func_L39_006859E8 */
/*
 * mp_text_field_set_text: Class method of the text field widget class (vtable `mp_text_field_vtable`):
 * copies text into the name (at most 0xC7 characters), rebuilds the masked copy (`mp_text_field_mask_char`
 * once per character) and puts the cursor on the first character.
 */
extern void mp_strncpy(s32, s32, s32);
extern void mp_memset(s32, s32, s32);
extern s32 mp_strlen(s32);
extern void mp_strcat(s32, void *);
extern u8 mp_text_field_mask_char[];

void mp_text_field_set_text(s32 self, s32 text) {
    s32 name_len;
    s32 i;

    mp_strncpy(self + 0x64, text, 0xC8);
    *(u8 *)(self + 0x12B) = 0;
    mp_memset(self + 0x3DC, 0, 0xC8);
    name_len = mp_strlen(self + 0x64);
    for (i = 0; i < name_len; i++) {
        mp_strcat(self + 0x3DC, mp_text_field_mask_char);
    }
    *(s32 *)(self + 0x234) = 0;
}
/* localdecomp:end func_L39_006859E8 */

/* localdecomp:start func_L39_00685A78 */
/*
 * mp_text_field_get_text: Class method of the text field widget class (vtable `mp_text_field_vtable`):
 * returns a pointer to the name (+0x64).
 */
s32 mp_text_field_get_text(s32 self) {
    return self + 0x64;
}
/* localdecomp:end func_L39_00685A78 */

/* localdecomp:start func_L39_00685A80 */
/*
 * mp_text_field_allow_char: Class method of the text field widget class (vtable `mp_text_field_vtable`)
 * (vtable +0xC8): adds character ch to the set of characters the pad can step through (bit ch
 * of the 256-bit set at +0x144).
 */
typedef struct Type1 {
    char _p0[0x144];
    u8 allowed_chars[32];
} Type1;

/* from rac4-decomp's func_L00_00717A08 */
void mp_text_field_allow_char(Type1 *self, u8 ch) {
    self->allowed_chars[ch >> 3] |= 1 << (ch & 7);
}
/* localdecomp:end func_L39_00685A80 */

/* localdecomp:start func_L39_00685AB0 */
/*
 * mp_text_field_forbid_char: Class method of the text field widget class (vtable
 * `mp_text_field_vtable`) (vtable +0xCC): removes character ch from the allowed set.
 */
typedef struct {
    char _p0[0x144];
    u8 allowed_chars[32];
} MpTextFieldWidget;

/* from rac4-decomp's func_L00_00717A38 */
void mp_text_field_forbid_char(MpTextFieldWidget *self, u8 ch) {
    self->allowed_chars[ch >> 3] &= ~(1 << (ch & 7));
}
/* localdecomp:end func_L39_00685AB0 */

/* localdecomp:start func_L39_00685AE0 */
/*
 * mp_text_field_allow_chars: Class method of the text field widget class (vtable
 * `mp_text_field_vtable`): allows every character of a string, through the widget's allow method
 * (vtable +0xC8).
 */
void mp_text_field_allow_chars(u8 *self, u8 *chars) {
    u8 *next_char;

    if (chars != 0 && *chars != 0) {
        next_char = chars;
        do {
            (*(void (**)(u8 *, s32))(*(u8 **)(self + 0x60) + 0xC8))(self, *next_char);
            next_char++;
        } while (chars != 0 && *next_char != 0);
    }
}
/* localdecomp:end func_L39_00685AE0 */

/* localdecomp:start func_L39_00685B50 */
/*
 * mp_text_field_forbid_chars: Class method of the text field widget class (vtable
 * `mp_text_field_vtable`): removes every character of a string from the allowed set, through the
 * widget's forbid method (vtable +0xCC).
 */
void mp_text_field_forbid_chars(u8 *self, u8 *chars) {
    u8 *next_char;

    if (chars != 0 && *chars != 0) {
        next_char = chars;
        do {
            (*(void (**)(u8 *, s32))(*(u8 **)(self + 0x60) + 0xCC))(self, *next_char);
            next_char++;
        } while (chars != 0 && *next_char != 0);
    }
}
/* localdecomp:end func_L39_00685B50 */

LINKER_REMNANT("asm/levels", func_L39_00685BC0);

/* localdecomp:start func_L39_00685BC8 */
/*
 * mp_panel_init: Constructor of the panel widget class (vtable `mp_panel_vtable`: one quad element
 * at +0x64, blend mode +0x68, colour +0x6C, a float at +0x70). Runs the base constructor, sets
 * the vtable and copies from the item description four floats (+0x74 to +0x80), the blend mode
 * (+0x68) and the colour (+0x6C).
 */
extern MpButtonWidget *mp_menu_widget_init(void *, void *);
extern u8 mp_panel_vtable[];

void *mp_panel_init(void *self, void *item) {
    mp_menu_widget_init(self, item);
    *(s32 *)((u8 *)self + 0x64) = -1;
    *(void **)((u8 *)self + 0x60) = mp_panel_vtable;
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
 * mp_panel_destroy: Destructor of the panel widget class (vtable `mp_panel_vtable`: one quad
 * element at +0x64, blend mode +0x68, colour +0x6C, a float at +0x70): sets the vtable and runs
 * the base destructor.
 */
extern u8 mp_panel_vtable[];
extern void mp_widget_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_panel_destroy(void *widget, s32 flags)
{
    *(void **)((u8 *)widget + 96) = mp_panel_vtable;
    mp_widget_destroy(widget, flags);
}
/* localdecomp:end func_L39_00685C48 */

/* localdecomp:start func_L39_00685C70 */
/*
 * mp_panel_create_element: Class method of the panel widget class (vtable `mp_panel_vtable`: one
 * quad element at +0x64, blend mode +0x68, colour +0x6C, a float at +0x70): creates the quad
 * element (grey 0x80808080, at the widget's box and the blend mode) if it does not exist,
 * applies the float at +0x70 and attaches it to `mp_menu_widget_container_id`.
 */
typedef struct MpPanelWidget {
    u8 pad0[0x50];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    u8 pad60[4];
    s32 element_id;
    s32 sprite;
    u8 pad6C[4];
    f32 rotation;
} MpPanelWidget;

extern s32 mp_menu_slot_next_id(void);
extern s32 gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern void gui_element_set_rotation(s32);
extern void gui_container_add(s32, s32);
extern s32 mp_menu_widget_container_id;

void mp_panel_create_element(void *widget) {
    MpPanelWidget *self = (MpPanelWidget *)widget;

    if (self->element_id == -1) {
        self->element_id = mp_menu_slot_next_id();
        gui_sprite_create(self->element_id, 0x80808080, self->x, self->y, self->width, self->height, self->sprite);
        ((void (*)(s32, f32))gui_element_set_rotation)(self->element_id, self->rotation);
        gui_container_add(mp_menu_widget_container_id, self->element_id);
    }
}
/* localdecomp:end func_L39_00685C70 */

/* localdecomp:start func_L39_00685CE8 */
/*
 * mp_panel_forget_element: Class method of the panel widget class (vtable `mp_panel_vtable`: one
 * quad element at +0x64, blend mode +0x68, colour +0x6C, a float at +0x70): forgets the element
 * (id -1).
 */
void mp_panel_forget_element(void *self) {
    *(s32 *)((u8 *)self + 0x64) = -1;
}
/* localdecomp:end func_L39_00685CE8 */

/* localdecomp:start func_L39_00685CF8 */
/*
 * mp_panel_set_float: Class method of the panel widget class (vtable `mp_panel_vtable`: one quad
 * element at +0x64, blend mode +0x68, colour +0x6C, a float at +0x70): stores the float (+0x70)
 * and applies it to the element through `gui_element_set_rotation`.
 */
extern void gui_element_set_rotation(s32);

void mp_panel_set_float(void *self, f32 rotation) {
    s32 element_id;

    *(f32 *)((u8 *)self + 0x70) = rotation;
    element_id = *(s32 *)((u8 *)self + 0x64);
    if (element_id >= 0) {
        gui_element_set_rotation(element_id);
    }
}
/* localdecomp:end func_L39_00685CF8 */

/* localdecomp:start func_L39_00685D28 */
/*
 * mp_panel_set_blend: Class method of the panel widget class (vtable `mp_panel_vtable`: one quad
 * element at +0x64, blend mode +0x68, colour +0x6C, a float at +0x70): sets the blend mode
 * (+0x68). Returns 1.
 */
s32 mp_panel_set_blend(void *self, s32 sprite) {
    *(s32 *)((u8 *)self + 0x68) = sprite;
    return 1;
}
/* localdecomp:end func_L39_00685D28 */

/* localdecomp:start func_L39_00685D38 */
/*
 * mp_panel_set_colour: Class method of the panel widget class (vtable `mp_panel_vtable`: one quad
 * element at +0x64, blend mode +0x68, colour +0x6C, a float at +0x70): sets the colour (+0x6C).
 * Returns 1.
 */
s32 mp_panel_set_colour(void *self, s32 colour) {
    *(s32 *)((u8 *)self + 0x6C) = colour;
    return 1;
}
/* localdecomp:end func_L39_00685D38 */

/* localdecomp:start func_L39_00685D48 */
/*
 * mp_panel_update: Per-frame update of the panel widget class (vtable `mp_panel_vtable`: one quad
 * element at +0x64, blend mode +0x68, colour +0x6C, a float at +0x70): hides the element with
 * state 0; otherwise places it at the widget position and size (vtable +0x30 and +0x34), with
 * the stored colour and blend mode (`gui_element_set_sprite`).
 */
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);


void mp_panel_update(void *self) {
    f32 x;
    f32 y;
    f32 width;
    f32 height;

    if (*(s32 *)((u8 *)self + 0x64) == -1) {
        return;
    }
    if (*(s32 *)((u8 *)self + 0x4) == 0) {
        gui_element_set_flags(*(s32 *)((u8 *)self + 0x64), 1, 0);
        return;
    }
    gui_element_set_flags(*(s32 *)((u8 *)self + 0x64), 1, 1);
    (*(MpWidgetVtable **)((u8 *)self + 0x60))->get_position(self, &x, &y);
    gui_element_set_position(*(s32 *)((u8 *)self + 0x64), x, y);
    (*(MpWidgetVtable **)((u8 *)self + 0x60))->get_size(self, &width, &height);
    gui_element_set_size(*(s32 *)((u8 *)self + 0x64), width, height);
    gui_element_set_colour(*(s32 *)((u8 *)self + 0x64), *(s32 *)((u8 *)self + 0x6C));
    gui_element_set_sprite(*(s32 *)((u8 *)self + 0x64), *(s32 *)((u8 *)self + 0x68));
}
/* localdecomp:end func_L39_00685D48 */

/* localdecomp:start func_L39_00685E08 */
/*
 * mp_menu_manager_destroy: Destructor of the lobby screen manager class (vtable `mp_menu_manager_vtable`,
 * constructed by `mp_menu_manager_init`): sets the vtable and runs the base destructor.
 */
extern u8 mp_menu_manager_vtable[];
extern void mp_widget_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_menu_manager_destroy(void *manager, s32 flags)
{
    *(void **)((u8 *)manager + 96) = mp_menu_manager_vtable;
    mp_widget_destroy(manager, flags);
}
/* localdecomp:end func_L39_00685E08 */
