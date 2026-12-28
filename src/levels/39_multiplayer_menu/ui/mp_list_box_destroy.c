#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_list_box_destroy.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);


typedef void (*Fn_00686768)(void *);

/* localdecomp:start func_L39_006818D0 */
extern u8 mp_list_box_vtable[];
extern void mp_widget_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_list_box_destroy(struct MpImageWidgetDestroyWidget *widget, s32 flags)
{
    widget->unk_60 = mp_list_box_vtable;
    mp_widget_destroy(widget, flags);
}
/* localdecomp:end func_L39_006818D0 */

/* localdecomp:start func_L39_006818F8 */
extern s32 gui_element_set_size(s32, f32, f32);

/*
 * Sets the size of all texts of the widget. Returns 0 if it has none. Passes a size pair to each
 * of its three elements (frame, cursor bar, text) through gui_element_set_size.
 */
s32 mp_list_box_set_size(void *self, f32 width, f32 height) {
    struct MpListBoxUpper *upper = (u8 *)self + 0x10000;
    s32 any = 0;

    if (upper->element_id_170 != -1) {
        any = gui_element_set_size(upper->element_id_170, width, height);
    }
    if (upper->element_id_174 != -1) {
        any |= gui_element_set_size(upper->element_id_174, width, height);
    }
    if (upper->element_id_178 != -1) {
        any |= gui_element_set_size(upper->element_id_178, width, height);
    }
    return any != 0;
}
/* localdecomp:end func_L39_006818F8 */

/* localdecomp:start func_L39_00681998 */
/* Stores the font mode used for the list's text. Always returns 1. */
s32 mp_list_box_set_font_mode(struct MpListBox *self, s32 font_mode) {
    self->font_mode = font_mode;
    return 1;
}
/* localdecomp:end func_L39_00681998 */

/* localdecomp:start func_L39_006819B0 */
extern s32 gui_element_set_font(s32, s32);

/*
 * Sets the font of all texts of the widget. Returns 0 if it has none. Calls `gui_element_set_font`
 * with one value on each of its three elements.
 */
s32 mp_list_box_set_all_elements_s32(struct MpListBox *self, s32 value) {
    s32 any;

    any = 0;
    if (self->label_id != -1) {
        any = gui_element_set_font(self->label_id, value);
    }
    if (self->label_shadow_id != -1) {
        any |= gui_element_set_font(self->label_shadow_id, value);
    }
    if (self->text_id != -1) {
        any |= gui_element_set_font(self->text_id, value);
    }
    return any != 0;
}
/* localdecomp:end func_L39_006819B0 */

/* localdecomp:start func_L39_00681A40 */
s32 level_sound_play_now(s32, s32, s32);

/*
 * Input of a list box: moves through its entries. Returns 1 if the event was used. When always
 * active, the events move the cursor with the move sound (`level_sound_play_now` sound 3); Up and
 * Down step one entry and 11 and 12 move by a page (the visible rows less one), clamped to the
 * list.
 */
s32 mp_list_box_input(struct MpListBox *self, s32 event)
{
    s32 cursor = self->cursor;

    self->previous_cursor = cursor;
    if (self->always_active == 1) {
        self->is_active = 1;
        if (event == 1) {
            if (cursor > 0) {
                level_sound_play_now(3, 0, 0);
                self->cursor -= 1;
            }
            return 1;
        }
        if (event == 2) {
            if (cursor < self->count - 1) {
                level_sound_play_now(3, 0, 0);
                self->cursor += 1;
            }
            return 1;
        }
        if (event == 11) {
            self->cursor = cursor - (self->visible_rows - 1);
            if (self->cursor < 0) {
                level_sound_play_now(3, 0, 0);
                self->cursor = 0;
            }
            return 1;
        }
        if (event == 12) {
            self->cursor = cursor + (self->visible_rows - 1);
            if (self->count - 1 < self->cursor) {
                level_sound_play_now(3, 0, 0);
                self->cursor = self->count - 1;
            }
            return 1;
        }
        return 0;
    }
    if (self->is_active == 0) {
        if (event == 7 ASIA_ONLY(|| event == 6)) {
            level_sound_play_now(4, 0, 0);
            self->is_active = 1;
            return 1;
        }
        return 0;
    }
    if (event == 7 ASIA_ONLY(|| event == 6)) {
        self->is_active = 0;
    } else if (event == 1) {
        if (cursor > 0) {
            level_sound_play_now(3, 0, 0);
            self->cursor -= 1;
        }
        return 1;
    } else if (event == 2) {
        if (cursor < self->count - 1) {
            level_sound_play_now(3, 0, 0);
            self->cursor += 1;
        }
        return 1;
    } else if (event == 11) {
        self->cursor = cursor - (self->visible_rows - 1);
        if (self->cursor < 0) {
            level_sound_play_now(3, 0, 0);
            self->cursor = 0;
        }
        return 1;
    } else if (event == 12) {
        self->cursor = cursor + (self->visible_rows - 1);
        if (self->count - 1 < self->cursor) {
            level_sound_play_now(3, 0, 0);
            self->cursor = self->count - 1;
        }
        return 1;
    } else if (event == 5) {
        self->is_active = 0;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00681A40 */

/* localdecomp:start func_L39_00681CA8 */
typedef void (*Fn_00681CA8)(void *, s32);
extern s32 mp_widget_state_set(void *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x88];
    /* 0x88 */ void *unk_88;
} MpListBoxDestroyVtable;


/*
 * Sets the state of the list box. When it is entered it can select its first or last entry. A list
 * that is not always active drops its active flag when the state is below 4.
 */
s32 mp_list_box_state_set(struct MpListBox *self, s32 state, s32 direction) {
    s32 old_state = mp_widget_state_set(self, state);
    struct MpListBoxUpper *upper = (u8 *)self + 0x10000;

    if (upper->unk_585 == 1) {
        if (old_state != 4 && state == 4) {
            if (direction == 1) {
                (*(Fn_00681CA8 *)&((MpListBoxDestroyVtable *)self->vtable)->unk_88)(self, -2);
            } else if (direction == 2 || upper->unk_168 < 0) {
                (*(Fn_00681CA8 *)&((MpListBoxDestroyVtable *)self->vtable)->unk_88)(self, -1);
            }
        }
    } else if (state < 4) {
        upper->unk_584 = 0;
    }
    return old_state;
}
/* localdecomp:end func_L39_00681CA8 */

/* localdecomp:start func_L39_00681D78 */
extern void *mp_strncpy(void *, const char *, s32);
extern s32 mp_strlen(u8 *);
extern void font_select(s32);
extern s32 font_string_width(u8 *str, s32 len, f32 scale);
extern f32 D_00245C38;
__asm__(".extern D_00245C38, 16");

/*
 * Sets the names of the entries, at most 256, and keeps the selection in the list. Replaces the
 * entries with n strings (at most 256). Each is copied into its 0x100-byte slot with a terminating
 * zero and trailing spaces cut.
 */
s32 mp_list_box_set_entries(struct MpListBox *self, s32 entry_count, char **strings)
{
    s32 i, last, cut;

    self->count = entry_count;
    if (entry_count > 256) {
        self->count = 256;
    }
    for (i = 0; i < self->count; i++) {
        if (strings[i] != 0) {
            mp_strncpy(self->names[i], strings[i], 0x100);
            self->names[i][0xFF] = 0;
        } else {
            self->names[i][0] = 0;
        }
        last = mp_strlen(self->names[i]);
        if (last != 0) {
            last--;
            while (self->names[i][last] == ' ') {
                last--;
            }
            self->names[i][last + 1] = 0;
        }
        if (self->clipping != 0) {
            font_select(self->font_mode == 1);
            cut = mp_strlen(self->names[i]);
            if (self->clip_width < font_string_width(self->names[i], mp_strlen(self->names[i]), self->scale) * (1.0f / D_00245C38)) {
                do {
                    self->names[i][cut - 1] = '.';
                    self->names[i][cut] = '.';
                    self->names[i][cut + 1] = '.';
                    self->names[i][cut + 2] = 0;
                    cut--;
                } while (self->clip_width < font_string_width(self->names[i], mp_strlen(self->names[i]), self->scale) * (1.0f / D_00245C38));
            }
        }
    }
    if (self->count > 0) {
        self->cursor = 0;
    } else {
        self->cursor = -1;
    }
    self->previous_cursor = self->cursor;
    return self->count;
}
/* localdecomp:end func_L39_00681D78 */

/* localdecomp:start func_L39_00682018 */
/* Sets the number of visible rows. */
void mp_list_box_set_visible_rows(struct MpListBox *self, s32 rows) {
    self->visible_rows = rows;
}
/* localdecomp:end func_L39_00682018 */

/* localdecomp:start func_L39_00682028 */
/*
 * Moves the cursor to entry index. -1 means the first entry and -2 the last; a value past the list
 * is ignored. Also syncs the previous-cursor copy. The port calls it to pick a row.
 */
void mp_list_box_set_cursor(struct MpListBox *self, s32 index) {
    if (index == -1) {
        self->cursor = 0;
    } else if (index == -2) {
        self->cursor = self->count - 1;
    } else if (index >= 0 && index <= self->count) {
        self->cursor = index;
    }
    self->previous_cursor = self->cursor;
}
/* localdecomp:end func_L39_00682028 */

/* localdecomp:start func_L39_00682098 */
extern s32 mp_gui_element_call_f32(s32);
/* Calls the element of the text with a number. Returns its result, or 0. */
s32 mp_list_box_call_text_element_f32(struct MpListBox *self) {
    s32 text_id = self->text_id;
    if (text_id != -1) {
        return mp_gui_element_call_f32(text_id);
    }
    return 0;
}
/* localdecomp:end func_L39_00682098 */

/* localdecomp:start func_L39_006820D0 */
extern s32 gui_element_set_flags(s32, s32, s32);

/*
 * Sets the flags of the text. Returns 0 if there is none. Sets flags (mask arg1, value arg2) on
 * the text element with gui_element_set_flags.
 */
s32 mp_list_box_text_set_flags(struct MpListBox *self, s32 mask, s32 value) {
    if (self->text_id != -1) {
        return gui_element_set_flags(self->text_id, mask, value);
    }
    return 0;
}
/* localdecomp:end func_L39_006820D0 */

/* localdecomp:start func_L39_00682108 */
extern s32 gui_element_set_text_scale(s32);

/*
 * Sets the scale of the text. Stores the text scale and passes it on to the text element
 * (`gui_element_set_text_scale`). Returns 0 when there is no text element.
 */
s32 mp_list_box_set_scale(struct MpListBox *self, f32 scale) {
    s32 text_id = self->text_id;

    if (text_id != -1) {
        self->scale = scale;
        return gui_element_set_text_scale(text_id);
    }
    return 0;
}
/* localdecomp:end func_L39_00682108 */

/* localdecomp:start func_L39_00682148 */
extern s32 gui_container_set_flags_l01(s32, s32, s32);

/*
 * Sets the container flags of the text. Passes two values to the text element through
 * `gui_container_set_flags_l01`. Returns 0 when there is none.
 */
s32 mp_list_box_text_call_s32x2(struct MpListBox *self, s32 a, s32 b) {
    if (self->text_id != -1) {
        return gui_container_set_flags_l01(self->text_id, a, b);
    }
    return 0;
}
/* localdecomp:end func_L39_00682148 */

/* localdecomp:start func_L39_00682180 */
/* The callee takes (s32, f32, f32): func_00610CA8 saves $f12/$f13 on entry and passes them on, so
   this function has two float parameters that it hands through untouched (as `mp_list_box_set_size`
   does with `gui_element_set_size`). They cost no instruction, but their copies fill the scheduler's
   slots, which is what lets -1 reuse the lui temp $v0. */
extern s32 mp_gui_element_call_f32x2(s32, f32, f32);

/*
 * Calls the element of the text with two numbers. Passes two floats to the text element through
 * mp_gui_element_call_f32x2. The comment explains why the float parameters exist.
 */
s32 mp_list_box_text_call_f32x2(struct MpListBox *self, f32 x, f32 y) {
    s32 text_id;
    s32 result;

    text_id = self->text_id;
    result = 0;
    if (text_id != -1) {
        result = mp_gui_element_call_f32x2(text_id, x, y);
    }
    return result;
}
/* localdecomp:end func_L39_00682180 */

/* localdecomp:start func_L39_006821C0 */
/* Sets the width at which entries are clipped and turns clipping on (+0x48 = 1). */
void mp_list_box_set_clip_width(struct MpListBox *self, f32 width) {
    self->clip_width = width;
    self->clipping = 1;
}
/* localdecomp:end func_L39_006821C0 */

/* localdecomp:start func_L39_006821D0 */
extern s32 mp_menu_slot_next_id(void);
extern void gui_create_text(s32);
extern void gui_container_add(s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 gui_element_set_text(s32, u8 *);
extern void gui_text_box_add(s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 mp_widget_parent_element_id;
__asm__(".extern D_0024736C, 16");
extern u8 mp_colon_text;
__asm__(".extern D_00247388, 16");
extern s32 mp_menu_widget_container_id;

/*
 * Makes the GUI elements of the widget that are not there yet. Creates its three GUI elements if
 * they do not exist yet. The text element is placed at the widget's position, sized and attached
 * to `mp_menu_widget_container_id`.
 */
void mp_list_box_create_elements(struct MpListBox *self)
{
    struct MpListBoxRecord2 *base = (u8 *)self + 0x10000;

    if (base->element_id_170 == -1) {
        base->element_id_170 = mp_menu_slot_next_id();
        gui_create_text(base->element_id_170);
        gui_container_add(mp_widget_parent_element_id, base->element_id_170);
        gui_l01_element_set_alignment(base->element_id_170, 1, 3);
    }
    if (base->element_id_174 == -1) {
        base->element_id_174 = mp_menu_slot_next_id();
        gui_create_text(base->element_id_174);
        gui_element_set_text(base->element_id_174, &mp_colon_text);
        gui_container_add(mp_widget_parent_element_id, base->element_id_174);
        gui_l01_element_set_alignment(base->element_id_174, 1, 3);
    }
    if (base->element_id_178 == -1) {
        base->element_id_178 = mp_menu_slot_next_id();
        gui_text_box_add(base->element_id_178);
        gui_element_set_position(base->element_id_178, self->x, self->y);
        gui_element_set_size(base->element_id_178, self->width, self->height);
        gui_container_add(mp_menu_widget_container_id, base->element_id_178);
    }
}
/* localdecomp:end func_L39_006821D0 */

/* localdecomp:start func_L39_006822E8 */
/* Forgets the three elements (ids -1). */
void mp_list_box_forget_elements(struct MpListBox *self)
{
    self->label_id = -1;
    self->label_shadow_id = -1;
    self->text_id = -1;
}
/* localdecomp:end func_L39_006822E8 */

/* localdecomp:start func_L39_00682308 */
extern void mp_gui_element_call_s32_s16_s16_s32(s32, void *, s16, s16, s32);
extern void gui_element_set_colour(s32, s32);

/*
 * Per-frame update of a list box: scrolls to the selection and sets its texts, places and colors.
 * Keeps the cursor and the first visible entry inside the list and the window (the cursor always
 * visible). With state 0 the elements are hidden.
 */
void mp_list_box_update(struct MpListBox *self) {
    struct MpListBoxTail *tail = (u8 *)self + 0x10000;
    struct MpListBoxTail *tail2;
    s32 color;
    s32 row_colour;
    s32 highlight_colour;
    s32 highlight_row;
    s32 rows_shown;
    s32 i;
    s32 entry;
    s32 state;
    s32 x;
    s32 y;

    if (tail->element_id_170 == -1) {
        return;
    }
    if (self->count - 1 < tail->unk_168) {
        tail->unk_168 = self->count - 1;
    }
    if (self->count - tail->unk_57C < tail->unk_580) {
        tail->unk_580 = self->count - tail->unk_57C;
    }
    if (tail->unk_580 > tail->unk_168) {
        tail->unk_580 = tail->unk_168;
    }
    if (tail->unk_580 < tail->unk_168 + (1 - tail->unk_57C)) {
        tail->unk_580 = tail->unk_168 + (1 - tail->unk_57C);
    }
    if (tail->unk_580 < 0) {
        tail->unk_580 = 0;
    }
    if (self->state == 0) {
        gui_element_set_flags(tail->element_id_170, 1, 0);
        gui_element_set_flags(tail->element_id_174, 1, 0);
        gui_element_set_flags(tail->element_id_178, 1, 0);
        return;
    }
    gui_element_set_flags(tail->element_id_170, 1, 1);
    gui_element_set_flags(tail->element_id_174, 1, 1);
    gui_element_set_flags(tail->element_id_178, 1, 1);
    state = self->state;
    if (self->state == 2) {
        color = 0x80808080;
    } else if (state == 3) {
        color = 0x8066CCFF;
    } else if (state == 4) {
        color = 0x66D6EEFA;
    } else if (state == 5) {
        color = 0x66D6EEFA;
    } else {
        color = 0x8066CCFF;
    }
    ((void (*)(void *, s32 *, s32 *))(self->vtable->get_position))(self, &x, &y);
    tail2 = (u8 *)self + 0x10000;
    gui_element_set_flags(tail2->element_id_170, 1, 0);
    gui_element_set_flags(tail2->element_id_174, 1, 0);
    if (tail2->unk_59C != -1) {
        gui_element_set_font(tail2->element_id_178, tail2->unk_59C);
    }
    if (self->count == 0) {
        tail2->unk_17C = self->empty_text;
        mp_gui_element_call_s32_s16_s16_s32(tail2->element_id_178, &self->unk_1017C[0], 1, -1, 0);
        gui_element_set_colour(tail2->element_id_178, color);
        return;
    }
    highlight_row = -1;
    highlight_colour = 0x80808080;
    row_colour = 0x80808080;
    rows_shown = 0;
    for (i = 0; i < self->visible_rows; i++) {
        entry = self->first_visible + i;
        if (entry < self->count) {

            if (self->state == 1) {
                row_colour = 0x8066CCFF;
            } else if (self->state == 2) {
                row_colour = 0x80808080;
            } else if (self->is_active == 1 && self->state >= 4 && entry == self->cursor) {
                highlight_row = (s16)i;
                highlight_colour = 0x66D6EEFA;
            } else {
                row_colour = 0x8066CCFF;
            }
            rows_shown++;
            ((u8 **)(&self->unk_1017C[0]))[i] = (u8 *)self + (((self->first_visible + i) << 8) + 0x68);
        } else {
            ((u8 **)(&self->unk_1017C[0]))[i] = 0;
        }
    }
    mp_gui_element_call_s32_s16_s16_s32(self->text_id, &self->unk_1017C[0], rows_shown, highlight_row, highlight_colour);
    gui_element_set_colour(self->text_id, row_colour);
}
/* localdecomp:end func_L39_00682308 */

/* localdecomp:start func_L39_00682640 */
extern s32 mp_gui_element_call_s32x2_b(s32, s32, s32);

/* Moves the list box and puts its text at the new place. Returns 1. */
s32 mp_list_box_set_position(struct MpListBox *self, s32 x, s32 y) {
    s32 out_a;
    s32 out_b;

    ((void (*)(void *, s32, s32))(self->vtable->get_position))(self, x, y);
    ((void (*)(void *, s32 *, s32 *))(self->vtable->get_size))(self, &out_a, &out_b);
    if (self->text_id != -1) {
        mp_gui_element_call_s32x2_b(self->text_id, x, y);
    }
    return 1;
}
/* localdecomp:end func_L39_00682640 */

/* localdecomp:start func_L39_006826C0 */
extern s32 mp_gui_element_call_s32(s32, s32);


/* Sets the style of the list box and of its text. Returns 1. */
s32 mp_list_box_set_text_style(struct MpListBox *self, s32 arg1, s32 style) {
    struct MpWidgetMethods *vtable = self->vtable;

    (vtable->get_size)(self, arg1, style);
    if (self->text_id != -1) {
        mp_gui_element_call_s32(self->text_id, style);
    }
    return 1;
}
/* localdecomp:end func_L39_006826C0 */

/* localdecomp:start func_L39_00682720 */
typedef struct S_682720_B S_682720_B;
typedef struct S_682720_A {
    char _p0[0x6C];
    void (*unk_6C)(S_682720_B *arg0, s32 arg1, s32 arg2);
} S_682720_A;
struct S_682720_B {
    char _p0[0x60];
    S_682720_A *vtable;
};

/* from rac4-decomp's func_L00_007131A8 */
void mp_widget_call_vtable_6C(S_682720_B *widget) {
    widget->vtable->unk_6C(widget, 0, 0);
}
/* localdecomp:end func_L39_00682720 */

/* localdecomp:start func_L39_00682748 */
/* Returns the number of entries. */
s32 mp_list_box_get_count(struct MpListBox *self) {
    return (self->count);
}
/* localdecomp:end func_L39_00682748 */

/* localdecomp:start func_L39_00682750 */
/* Returns the number of visible rows. */
s32 mp_list_box_get_visible_rows(struct MpListBox *self) {
    return (self->visible_rows);
}
/* localdecomp:end func_L39_00682750 */

/* localdecomp:start func_L39_00682760 */
/* Returns the cursor entry index. */
s32 mp_list_box_get_cursor(struct MpListBox *self) {
    return (self->cursor);
}
/* localdecomp:end func_L39_00682760 */

/* localdecomp:start func_L39_00682770 */
/* Returns the index of the first visible entry. */
s32 mp_list_box_get_first_visible(struct MpListBox *self) {
    return (self->first_visible);
}
/* localdecomp:end func_L39_00682770 */

/* localdecomp:start func_L39_00682780 */
/*
 * From rac4-decomp's func_L00_007142A8, renamed, constants adapted Returns the text of entry
 * index, or 0 past the end.
 */
s32 mp_list_box_get_entry(struct MpListBox *self, s32 index) {
    if (index < self->count) {
        return (s32)((u8 *)self + ((index << 8) + 0x68));
    }
    return 0;
}
/* localdecomp:end func_L39_00682780 */

/* localdecomp:start func_L39_006827A8 */
/* Returns the text of the entry under the cursor. */
void *mp_list_box_get_selected_text(struct MpListBox *self) {
    return (u8 *)self + (((self->cursor) << 8) + 0x68);
}
/* localdecomp:end func_L39_006827A8 */

/* localdecomp:start func_L39_006827C8 */
/* Returns 1 when the cursor differs from the previous one. */
s32 mp_list_box_cursor_changed(struct MpListBox *self) {
    return (self->cursor) != self->previous_cursor;
}
/* localdecomp:end func_L39_006827C8 */

/* localdecomp:start func_L39_006827E8 */
/* Returns the active flag. */
u8 mp_list_box_is_active(struct MpListBox *self) {
    return (self->is_active);
}
/* localdecomp:end func_L39_006827E8 */

/* localdecomp:start func_L39_006827F8 */
/*
 * From rac4-decomp's func_L00_00714320, renamed, constants adapted Sets the active flag, unless
 * the list is always active.
 */
void mp_list_box_set_active(u8 *self, s32 active)
{
    u8 *upper = (self + 0x10000);
    if (!upper[0x585])
        upper[0x584] = active;
}
/* localdecomp:end func_L39_006827F8 */

/* localdecomp:start func_L39_00682818 */
/*
 * From rac4-decomp's func_L00_00714340, renamed, constants adapted Sets the always-active flag
 * and, when turning it on, the active flag too.
 */
void mp_list_box_set_always_active(u8 *self, s32 flag)
{
    u8 *upper = (self + 0x10000);
    upper[0x585] = flag;
    if (flag == 1)
        upper[0x584] = flag;
}
/* localdecomp:end func_L39_00682818 */

LINKER_REMNANT("asm/levels", func_L39_00682838);

/* localdecomp:start func_L39_00682840 */
extern struct MpWidget *mp_menu_widget_init(void *, void *);
extern u8 mp_spinner_vtable[];


typedef struct {
    u8 pad0[0x48];
    s32 value;
    s32 minimum;
    s32 maximum;
    s32 step;
    s32 text_for_zero;
    s32 text_for_one;
    s32 text_for_many;
} MpSpinnerItem;

/* Initializes the widget from its item. Its GUI elements are made later. */
struct MpSpinner *mp_spinner_init(struct MpSpinner *self, MpSpinnerItem *item) {
    s32 first_value;

    mp_menu_widget_init(self, item);
    self->vtable = mp_spinner_vtable;
    self->label_id = -1;
    self->label_shadow_id = -1;
    self->value_id = -1;
    first_value = item->value;
    self->value = first_value;
    self->shown_value = first_value + 1;
    self->minimum = item->minimum;
    self->maximum = item->maximum;
    self->step = item->step;
    self->text_for_zero = item->text_for_zero;
    self->text_for_one = item->text_for_one;
    self->text_for_many = item->text_for_many;
    return self;
}
/* localdecomp:end func_L39_00682840 */

/* localdecomp:start func_L39_006828D0 */

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_spinner_destroy(struct MpImageWidgetDestroyWidget *widget, s32 flags)
{
    widget->unk_60 = mp_spinner_vtable;
    mp_widget_destroy(widget, flags);
}
/* localdecomp:end func_L39_006828D0 */

/* localdecomp:start func_L39_006828F8 */

/*
 * Sets the size of all texts of the widget. Returns 0 if it has none. Passes a size pair to each
 * of its three elements through gui_element_set_size.
 */
s32 mp_spinner_set_size(struct MpSpinner *self, f32 width, f32 height) {
    s32 any = 0;
    s32 element_id;

    element_id = self->label_id;
    if (element_id != -1) {
        any = gui_element_set_size(element_id, width, height);
    }
    element_id = self->label_shadow_id;
    if (element_id != -1) {
        any |= gui_element_set_size(element_id, width, height);
    }
    element_id = self->value_id;
    if (element_id != -1) {
        any |= gui_element_set_size(element_id, width, height);
    }
    return any != 0;
}
/* localdecomp:end func_L39_006828F8 */

/* localdecomp:start func_L39_00682990 */

/*
 * Sets the font of all texts of the widget. Returns 0 if it has none. Calls `gui_element_set_font`
 * with one value on each of its three elements.
 */
s32 mp_spinner_set_all_elements_s32(struct MpSpinner *self, s32 value) {
    s32 any;

    any = 0;
    if (self->label_id != -1) {
        any = gui_element_set_font(self->label_id, value);
    }
    if (self->label_shadow_id != -1) {
        any |= gui_element_set_font(self->label_shadow_id, value);
    }
    if (self->value_id != -1) {
        any |= gui_element_set_font(self->value_id, value);
    }
    return any != 0;
}
/* localdecomp:end func_L39_00682990 */

/* localdecomp:start func_L39_00682A20 */
s32 level_sound_play_now(s32, s32, s32);

/*
 * Input of a spinner: goes to the next or the last value and around at the ends. Returns 1 if
 * used. Handles a menu event.
 */
s32 mp_spinner_input(struct MpSpinner *self, s32 event) {
    s32 used = 0;

    if (event == 4 || event == 7 ASIA_ONLY(|| event == 6)) {
        s32 next = self->value + self->step;
        self->value = next;
        if (self->maximum < next) {
            self->value = self->minimum;
        }
    } else if (event == 3) {
        s32 next = self->value - self->step;
        self->value = next;
        if (next < self->minimum) {
            self->value = self->maximum;
        }
    } else {
        goto done;
    }
    level_sound_play_now(3, 0, 0);
    used = 1;
done:
    return used;
}
/* localdecomp:end func_L39_00682A20 */

/* localdecomp:start func_L39_00682AB8 */
/* Sets the value, clamped to the minimum and maximum. */
void mp_spinner_set_value(struct MpSpinner *self, s32 value) {
    s32 limit = self->maximum;

    if (limit < value) {
        self->value = limit;
        return;
    }
    limit = self->minimum;
    if (value < limit) {
        self->value = limit;
        return;
    }
    self->value = value;
}
/* localdecomp:end func_L39_00682AB8 */

/* localdecomp:start func_L39_00682AE8 */

/*
 * Sets the flags of all texts of the widget. Returns 0 if it has none. Sets flags (mask arg1,
 * value arg2) on each of its three elements with gui_element_set_flags.
 */
s32 mp_spinner_set_flags(struct MpSpinner *self, s32 mask, s32 value) {
    s32 any = 0;
    s32 element_id;

    element_id = self->label_id;
    if (element_id != -1) {
        any = gui_element_set_flags(element_id, mask, value);
    }
    element_id = self->label_shadow_id;
    if (element_id != -1) {
        any |= gui_element_set_flags(element_id, mask, value);
    }
    element_id = self->value_id;
    if (element_id != -1) {
        any |= gui_element_set_flags(element_id, mask, value);
    }
    return any != 0;
}
/* localdecomp:end func_L39_00682AE8 */
