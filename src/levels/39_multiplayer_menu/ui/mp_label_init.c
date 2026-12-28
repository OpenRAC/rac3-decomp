#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_label_init.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/moby.h"
#include "structs/mp_widgets.h"


/* localdecomp:start func_L39_0067FAE8 */
extern u8 mp_label_vtable[];
extern void *mp_menu_widget_init(void *, void *);

/* Initializes the widget from its item. Its GUI elements are made later. */
struct MpLabel *mp_label_init(struct MpLabel *self, void *item) {
    mp_menu_widget_init(self, item);
    self->vtable = mp_label_vtable;
    self->text_id = -1;
    self->colour = 0;
    return self;
}
/* localdecomp:end func_L39_0067FAE8 */

/* localdecomp:start func_L39_0067FB28 */
/* Same shape as rac4-decomp's func_004EE7B0. */
extern void mp_widget_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_label_destroy(struct MpImageWidgetDestroyWidget *widget, s32 flags)
{
    widget->unk_60 = mp_label_vtable;
    mp_widget_destroy((u8 *)widget, flags);
}
/* localdecomp:end func_L39_0067FB28 */

/* localdecomp:start func_L39_0067FB50 */
/* The arguments the real method takes are not visible in the matched C. */
s32 gui_l01_element_set_alignment(s32, s32, s32);

/*
 * Sets the alignment of the text. Returns 0 if there is none. When it has an element, forwards to
 * `gui_l01_element_set_alignment` (sets the anchor) for it; returns 0 without one.
 */
s32 mp_label_set_anchor(struct MpLabel *self) {
    s32 element = self->text_id;
    if (element != -1) {
        return ((s32 (*)(s32))gui_l01_element_set_alignment)(element);
    }
    return 0;
}
/* localdecomp:end func_L39_0067FB50 */

/* localdecomp:start func_L39_0067FB80 */
s32 gui_element_set_flags(s32, s32, s32);

/*
 * Sets the flags of the text. Returns 0 if there is none. When it has an element, forwards to
 * gui_element_set_flags (`gui_element_set_flags`) for it, else 0.
 */
s32 mp_label_set_flags(struct MpLabel *self) {
    s32 element = self->text_id;
    if (element != -1) {
        return ((s32 (*)(s32))gui_element_set_flags)(element);
    }
    return 0;
}
/* localdecomp:end func_L39_0067FB80 */

/* localdecomp:start func_L39_0067FBB0 */
s32 gui_element_set_colour(s32, s32);

/*
 * Sets the color of the label. 0 gives it its own colors back. Stores the colour arg1 as the
 * override and, when it is not 0, sets it on the element (gui_element_set_colour,
 * `gui_element_set_colour`).
 */
s32 mp_label_set_colour(struct MpLabel *self, s32 colour) {
    s32 element = self->text_id;

    if (element == -1) {
        return 0;
    }
    self->colour = colour;
    if (colour == 0) {
        return 1;
    }
    return gui_element_set_colour(element, colour);
}
/* localdecomp:end func_L39_0067FBB0 */

/* localdecomp:start func_L39_0067FBF0 */
s32 gui_element_set_size(s32, f32, f32);

/*
 * Sets the size of the text. Returns 0 if there is none. Forwards to gui_element_set_size
 * (`gui_element_set_size`) for its element, else 0.
 */
s32 mp_label_set_size(struct MpLabel *self) {
    s32 element = self->text_id;
    if (element != -1) {
        return ((s32 (*)(s32))gui_element_set_size)(element);
    }
    return 0;
}
/* localdecomp:end func_L39_0067FBF0 */

/* localdecomp:start func_L39_0067FC20 */
extern s32 gui_element_set_font(s32, s32);

/*
 * Sets the font of the text. Returns 0 if there is none. Forwards to `gui_element_set_font` for
 * its element, else 0.
 */
s32 mp_label_set_font(struct MpLabel *self) {
    s32 element = self->text_id;
    if (element != -1) {
        return ((s32 (*)(s32))gui_element_set_font)(element);
    }
    return 0;
}
/* localdecomp:end func_L39_0067FC20 */

/* localdecomp:start func_L39_0067FC50 */
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_text_set_fit(s32, f32, f32);

/* Turns shrinking to fit on or off and sets its two limits. Returns 0 if there is no text. */
s32 mp_label_set_shrink_to_fit(struct MpLabel *self, s32 enable, f32 limit_a, f32 limit_b) {
    if (self->text_id != -1) {
        if (gui_text_set_shrink_to_fit(self->text_id, enable) != 0) {
            if (enable != 0) {
                return gui_text_set_fit(self->text_id, limit_a, limit_b);
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0067FC50 */

/* localdecomp:start func_L39_0067FCD8 */
s32 gui_create_text(s32);
s32 gui_container_add(s32, s32);
s32 mp_menu_slot_next_id(void);
extern s32 mp_menu_widget_container_id;

/*
 * Makes the GUI elements of the widget that are not there yet. When it has no element yet, takes
 * the next id from the current slot (mp_menu_slot_next_id, `mp_menu_slot_next_id`), creates it
 * (`gui_create_text`) and attaches it to the slot's root (`gui_container_add`).
 */
void mp_label_create_element(struct MpLabel *self) {
    s32 element;

    if ((self->text_id) == -1) {
        element = mp_menu_slot_next_id();
        self->text_id = element;
        gui_create_text(element);
        gui_container_add(mp_menu_widget_container_id, (self->text_id));
    }
}
/* localdecomp:end func_L39_0067FCD8 */

/* localdecomp:start func_L39_0067FD28 */
/* Forgets the element (sets the id to -1) without freeing it. */
void mp_label_forget_element(struct MpLabel *self) {
    self->text_id = -1;
}
/* localdecomp:end func_L39_0067FD28 */

/* localdecomp:start func_L39_0067FD38 */
s32 gui_element_set_text(s32, void *);
s32 gui_element_set_flags(s32, s32, s32);
s32 gui_element_set_colour(s32, s32);
u32 color_pulse_blend(u32, u32, s32, s32, s32, s32);
s32 gui_element_set_position(s32, f32, f32);

/* Per-frame update of a label: sets its text, place and color, which pulses while it is lit up.
   */
void mp_label_update(void *widget) {
    struct MpLabel *self = widget;
    u32 colour;
    f32 x, y;
    u32 colour_override;
    s32 state;

    if (self->text_id == -1) {
        return;
    }
    colour = 0x8066CCFF;
    gui_element_set_text(self->text_id, self->name);
    if (self->state == 0) {
        gui_element_set_flags(self->text_id, 1, 0);
        return;
    }
    gui_element_set_flags(self->text_id, 1, 1);
    colour_override = self->colour;
    state = self->state;
    if (colour_override == 0) {
        if (state == 2) {
            colour = 0x80808080;
        } else if (state == 3) {
            /* keeps the default colour */
        } else if (state == 4) {
            colour = color_pulse_blend(0x8066CCFF, 0x66D6EEFA, 0x25, 1, 0, 1);
        } else if (state == 5) {
            colour = 0x66D6EEFA;
        }
    } else if (state == 4) {
        colour = color_pulse_blend(colour_override, 0x66D6EEFA, 0x25, 1, 0, 1);
    } else {
        colour = colour_override;
    }
    gui_element_set_colour(self->text_id, colour);
    self->vtable->get_position(self, &x, &y);
    gui_element_set_position(self->text_id, x, y);
}
/* localdecomp:end func_L39_0067FD38 */

LINKER_REMNANT("asm/levels", func_L39_0067FE70);

/* localdecomp:start func_L39_0067FE78 */
extern u8 mp_toggle_row_vtable[];

/* Initializes the widget from its item. Its GUI elements are made later. */
struct MpToggleRow *mp_toggle_row_init(struct MpToggleRow *self, void *item) {
    mp_menu_widget_init(self, item);
    self->vtable = mp_toggle_row_vtable;
    self->label_id = -1;
    self->separator_id = -1;
    self->value_id = -1;
    return self;
}
/* localdecomp:end func_L39_0067FE78 */

/* localdecomp:start func_L39_0067FEC0 */

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_toggle_row_destroy(struct MpImageWidgetDestroyWidget *widget, s32 flags)
{
    widget->unk_60 = mp_toggle_row_vtable;
    mp_widget_destroy((u8 *)widget, flags);
}
/* localdecomp:end func_L39_0067FEC0 */

/* localdecomp:start func_L39_0067FEE8 */
s32 gui_element_set_size(s32, f32, f32);

/*
 * Sets the size of all texts of the widget. Returns 0 if it has none. Returns 1 if any call
 * worked.
 */
s32 mp_toggle_row_set_size(struct MpToggleRow *self, f32 width, f32 height) {
    s32 any = 0;
    s32 element;

    element = self->label_id;
    if (element != -1) {
        any = gui_element_set_size(element, width, height);
    }
    element = self->separator_id;
    if (element != -1) {
        any |= gui_element_set_size(element, width, height);
    }
    element = self->value_id;
    if (element != -1) {
        any |= gui_element_set_size(element, width, height);
    }
    return any != 0;
}
/* localdecomp:end func_L39_0067FEE8 */

/* localdecomp:start func_L39_0067FF80 */

/*
 * Sets the font of all texts of the widget. Returns 0 if it has none. Returns 1 if any call
 * worked.
 */
s32 mp_toggle_row_set_all_elements_s32(struct MpToggleRow *self, s32 value) {
    s32 any = 0;

    if (self->label_id != -1) {
        any = gui_element_set_font(self->label_id, value);
    }
    if (self->separator_id != -1) {
        any |= gui_element_set_font(self->separator_id, value);
    }
    if (self->value_id != -1) {
        any |= gui_element_set_font(self->value_id, value);
    }
    return any != 0;
}
/* localdecomp:end func_L39_0067FF80 */

/* localdecomp:start func_L39_00680010 */

/* Turns shrinking to fit on or off and sets its two limits. Returns 0 if there is no text. */
s32 mp_toggle_row_set_shrink_to_fit(struct MpToggleRow *self, s32 enable, f32 limit_a, f32 limit_b) {
    if (self->label_id != -1) {
        if (gui_text_set_shrink_to_fit(self->label_id, enable) != 0) {
            if (enable != 0) {
                return gui_text_set_fit(self->label_id, limit_a, limit_b);
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00680010 */

/* localdecomp:start func_L39_00680098 */
s32 level_sound_play_now(s32, s32, s32);

/*
 * Input of a toggle: switches it. Returns 1 if the event was used. For the events 3, 4 and 7 (the
 * activate and select events of the menu's event codes) it plays sound 3 (`level_sound_play_now`),
 * sets the changed flag to 1 and toggles the on/off byte.
 */
s32 mp_toggle_row_input(u8 *widget, s32 event) {
    u8 *self = widget;
    s32 handled = 0;

    if ((event >= 3 && event < 5) || event == 7 ASIA_ONLY(|| event == 6)) {
        level_sound_play_now(3, 0, 0);
        self[0xC] = 1;
        self[0x64] = self[0x64] ^ 1;
        handled = 1;
    }
    return handled;
}
/* localdecomp:end func_L39_00680098 */

/* localdecomp:start func_L39_00680100 */
extern s32 gui_element_set_flags(s32, s32, s32);

/*
 * Sets the flags of all texts of the widget. Returns 0 if it has none. Returns 1 if any call
 * worked.
 */
s32 mp_toggle_row_set_flags(struct MpToggleRow *self, s32 mask, s32 value) {
    s32 any;

    any = 0;
    if ((self->label_id) != -1) {
        any = gui_element_set_flags((self->label_id), mask, value);
    }
    if ((self->separator_id) != -1) {
        any |= gui_element_set_flags((self->separator_id), mask, value);
    }
    if ((self->value_id) != -1) {
        any |= gui_element_set_flags((self->value_id), mask, value);
    }
    return any != 0;
}
/* localdecomp:end func_L39_00680100 */

/* localdecomp:start func_L39_00680198 */
s32 gui_l01_element_set_alignment(s32, s32, s32);


/*
 * Sets the alignment of all texts of the widget. Returns 0 if it has none. Returns 1 if any call
 * worked.
 */
s32 mp_toggle_row_set_anchor(struct MpToggleRow *self, s32 anchor_x, s32 anchor_y) {
    s32 any = 0;

    if (self->label_id != -1) {
        any = gui_l01_element_set_alignment(self->label_id, anchor_x, anchor_y);
    }
    if (self->separator_id != -1) {
        any |= gui_l01_element_set_alignment(self->separator_id, anchor_x, anchor_y);
    }
    if (self->value_id != -1) {
        any |= gui_l01_element_set_alignment(self->value_id, anchor_x, anchor_y);
    }
    return any != 0;
}
/* localdecomp:end func_L39_00680198 */
