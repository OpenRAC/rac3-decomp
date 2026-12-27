#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/text/mp_text_field_set_value_offset.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/moby.h"
#include "structs/mp_widgets.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);


typedef void (*Fn_00686768)(void *);

/* declared by functions of L39_00681758.c, which this file was cut from */
extern void mp_widget_destroy(u8 *, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern struct MpWidget *mp_menu_widget_init(void *, void *);
s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_size(s32, f32, f32);

/* declared by functions of L39_00684488.c, which this file was cut from */
void mp_memset(s32, s32, s32);
extern s32 mp_menu_slot_next_id(void);
extern void gui_container_add(s32, s32);
extern s32 mp_menu_widget_container_id;
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
void mp_strncpy(s32, s32, s32);
extern void mp_strncpy(s32, s32, s32);

/* localdecomp:start func_L39_00685998 */
/* Sets the offset of the name text from the label and marks it as set (+0x23C = 1). */
void mp_text_field_set_value_offset(struct MpTextField *self, f32 offset) {
    self->width = offset;
    self->value_offset_set = 1;
}
/* localdecomp:end func_L39_00685998 */

/* localdecomp:start func_L39_006859A8 */
/* Clears the name and its masked copy, each 0xC8 bytes. */
void mp_memset(s32, s32, s32);

/* Clears the text of a text field and its masked copy. */
void mp_text_field_clear(s32 self) {
    mp_memset(self + 0x64, 0, 0xC8);
    mp_memset(self + 0x3DC, 0, 0xC8);
}
/* localdecomp:end func_L39_006859A8 */

/* localdecomp:start func_L39_006859E8 */
extern void mp_memset(s32, s32, s32);
extern s32 mp_strlen(s32);
extern void mp_strcat(s32, void *);
extern u8 mp_text_field_mask_char[];

/*
 * Sets the text of a text field and its masked copy, which has one mask character for each letter.
 * Copies text into the name (at most 0xC7 characters), rebuilds the masked copy
 * (`mp_text_field_mask_char` once per character) and puts the cursor on the first character.
 */
void mp_text_field_set_text(s32 self, s32 text) {
    s32 name_len;
    s32 i;

    mp_strncpy(self + 0x64, text, 0xC8);
    ((struct MpTextField *)self)->text[199] = 0;
    mp_memset(self + 0x3DC, 0, 0xC8);
    name_len = mp_strlen(self + 0x64);
    for (i = 0; i < name_len; i++) {
        mp_strcat(self + 0x3DC, mp_text_field_mask_char);
    }
    ((struct MpTextField *)self)->cursor = 0;
}
/* localdecomp:end func_L39_006859E8 */

/* localdecomp:start func_L39_00685A78 */
/* Returns a pointer to the name. */
s32 mp_text_field_get_text(s32 self) {
    return self + 0x64;
}
/* localdecomp:end func_L39_00685A78 */

/* localdecomp:start func_L39_00685A80 */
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
/* from rac4-decomp's func_L00_00717A38 */
void mp_text_field_forbid_char(Type1 *self, u8 ch) {
    self->allowed_chars[ch >> 3] &= ~(1 << (ch & 7));
}
/* localdecomp:end func_L39_00685AB0 */

/* localdecomp:start func_L39_00685AE0 */
/* Allows every character of a string, through the widget's allow method (vtable +0xC8). */
void mp_text_field_allow_chars(struct MpTextField *self, u8 *chars) {
    u8 *next_char;

    if (chars != 0 && *chars != 0) {
        next_char = chars;
        do {
            (*(void (**)(u8 *, s32))((u8 *)self->vtable + 0xC8))(self, *next_char);
            next_char++;
        } while (chars != 0 && *next_char != 0);
    }
}
/* localdecomp:end func_L39_00685AE0 */

/* localdecomp:start func_L39_00685B50 */
/*
 * Removes every character of a string from the allowed set, through the widget's forbid method
 * (vtable +0xCC).
 */
void mp_text_field_forbid_chars(struct MpTextField *self, u8 *chars) {
    u8 *next_char;

    if (chars != 0 && *chars != 0) {
        next_char = chars;
        do {
            (*(void (**)(u8 *, s32))((u8 *)self->vtable + 0xCC))(self, *next_char);
            next_char++;
        } while (chars != 0 && *next_char != 0);
    }
}
/* localdecomp:end func_L39_00685B50 */

LINKER_REMNANT("asm/levels", func_L39_00685BC0);

/* localdecomp:start func_L39_00685BC8 */
extern u8 mp_panel_vtable[];

/* Initializes a panel from its item. */
struct MpPanel *mp_panel_init(struct MpPanel *self, struct MpPanelRecord3 *item) {
    mp_menu_widget_init(self, item);
    self->element_id = -1;
    self->vtable = mp_panel_vtable;
    self->unk_74 = item->unk_48;
    self->unk_7C = item->unk_50;
    self->unk_78 = item->unk_4C;
    self->unk_80 = item->unk_54;
    self->sprite = item->sprite;
    self->colour = item->colour;
    self->rotation = 0;
    return self;
}
/* localdecomp:end func_L39_00685BC8 */

/* localdecomp:start func_L39_00685C48 */

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_panel_destroy(struct MpImageWidgetDestroyWidget *widget, s32 flags)
{
    widget->unk_60 = mp_panel_vtable;
    mp_widget_destroy(widget, flags);
}
/* localdecomp:end func_L39_00685C48 */

/* localdecomp:start func_L39_00685C70 */
extern s32 gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern void gui_element_set_rotation(s32);

/* Makes the sprite of a panel. */
void mp_panel_create_element(struct MpPanel *widget) {
    struct MpPanel *self = widget;

    if (self->element_id == -1) {
        self->element_id = mp_menu_slot_next_id();
        gui_sprite_create(self->element_id, 0x80808080, self->x, self->y, self->width, self->height, self->sprite);
        ((void (*)(s32, f32))gui_element_set_rotation)(self->element_id, self->rotation);
        gui_container_add(mp_menu_widget_container_id, self->element_id);
    }
}
/* localdecomp:end func_L39_00685C70 */

/* localdecomp:start func_L39_00685CE8 */
/* Forgets the element (id -1). */
void mp_panel_forget_element(struct MpPanel *self) {
    self->element_id = -1;
}
/* localdecomp:end func_L39_00685CE8 */

/* localdecomp:start func_L39_00685CF8 */

/*
 * Turns a panel. Stores the float and applies it to the element through
 * `gui_element_set_rotation`.
 */
void mp_panel_set_float(struct MpPanel *self, f32 rotation) {
    s32 element_id;

    self->rotation = rotation;
    element_id = self->element_id;
    if (element_id >= 0) {
        gui_element_set_rotation(element_id);
    }
}
/* localdecomp:end func_L39_00685CF8 */

/* localdecomp:start func_L39_00685D28 */
/* Sets the blend mode. Returns 1. */
s32 mp_panel_set_blend(struct Moby *self, s32 sprite) {
    self->pvar = sprite;
    return 1;
}
/* localdecomp:end func_L39_00685D28 */

/* localdecomp:start func_L39_00685D38 */
/* Sets the colour. Returns 1. */
s32 mp_panel_set_colour(struct MpPanel *self, s32 colour) {
    self->colour = colour;
    return 1;
}
/* localdecomp:end func_L39_00685D38 */

/* localdecomp:start func_L39_00685D48 */
extern s32 gui_element_set_sprite(s32, s32);


/* Per-frame update of a panel: shows or hides it and sets its place, size and color. */
void mp_panel_update(struct MpPanel *self) {
    f32 x;
    f32 y;
    f32 width;
    f32 height;

    if (self->element_id == -1) {
        return;
    }
    if (self->state == 0) {
        gui_element_set_flags(self->element_id, 1, 0);
        return;
    }
    gui_element_set_flags(self->element_id, 1, 1);
    (self->vtable)->get_position(self, &x, &y);
    gui_element_set_position(self->element_id, x, y);
    (self->vtable)->get_size(self, &width, &height);
    gui_element_set_size(self->element_id, width, height);
    gui_element_set_colour(self->element_id, self->colour);
    gui_element_set_sprite(self->element_id, self->sprite);
}
/* localdecomp:end func_L39_00685D48 */

/* localdecomp:start func_L39_00685E08 */
extern u8 mp_menu_manager_vtable[];

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_menu_manager_destroy(struct MpImageWidgetDestroyWidget *manager, s32 flags)
{
    manager->unk_60 = mp_menu_manager_vtable;
    mp_widget_destroy(manager, flags);
}
/* localdecomp:end func_L39_00685E08 */
