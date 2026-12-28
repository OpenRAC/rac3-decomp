#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"


/* declared by functions of L39_0067FAE8.c, which this file was cut from */
extern void *mp_menu_widget_init(void *, void *);
extern void mp_widget_destroy(u8 *, s32);
s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_flags(s32, s32, s32);
s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
s32 level_sound_play_now(s32, s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);

/* localdecomp:start func_L39_00680578 */
/*
 * Stores offset of the widget (its horizontal scale, which the toggle row uses as the value column
 * offset).
 */
void mp_toggle_row_set_value_offset(struct MpToggleRow *widget, f32 offset) {
    widget->width = offset;
}
/* localdecomp:end func_L39_00680578 */

/* localdecomp:start func_L39_00680580 */
/* Stores on in the byte of the widget (the toggle row's on/off state) and returns the old byte. */
u8 mp_toggle_row_set_on(struct MpToggleRow *widget, u8 on) {
    u8 was_on;

    was_on = widget->is_on;
    widget->is_on = on;
    return was_on;
}
/* localdecomp:end func_L39_00680580 */

/* localdecomp:start func_L39_00680590 */
/* Returns the byte of the widget (the toggle row's on/off state). */
u8 mp_toggle_row_is_on(struct MpToggleRow *widget) {
    return (widget->is_on);
}
/* localdecomp:end func_L39_00680590 */

LINKER_REMNANT("asm/levels", func_L39_00680598);

/* localdecomp:start func_L39_006805A0 */
/*
 * Constructor of the choice row class (vtable `mp_choice_row_vtable`: up to 0x40 option names of
 * 0x50 bytes, the selected index, the previous index, the count, and three GUI elements).
 */
typedef struct MpChoiceName {
    char name[0x50];
} MpChoiceName;
typedef struct MpChoiceRowItem {
    u8 pad[0x48];
    s32 count;
    void **option_names;
    s32 start_index;
} MpChoiceRowItem;

extern u8 mp_choice_row_vtable[];
extern void mp_strncpy(void *, void *, s32);

/*
 * Initializes the widget from its item. Its GUI elements are made later. The three elements start
 * at -1.
 */
struct MpChoiceRow *mp_choice_row_init(struct MpChoiceRow *self, MpChoiceRowItem *item) {
    s32 index;
    s32 option_count;

    mp_menu_widget_init(self, item);
    self->vtable = mp_choice_row_vtable;
    option_count = item->count;
    self->count = option_count;
    self->label_id = -1;
    self->separator_id = -1;
    self->value_id = -1;
    self->value_offset_set = 0;
    if (option_count > 0x40) {
        self->count = 0x40;
    }
    for (index = 0; index < self->count; index++) {
        if (item->option_names[index] != 0) {
            mp_strncpy(self->options[index].name, item->option_names[index], 0x50);
            self->options[index].name[0x4F] = 0;
        } else {
            self->options[index].name[0] = 0;
        }
    }
    self->selected = item->start_index;
    return self;
}
/* localdecomp:end func_L39_006805A0 */

/* localdecomp:start func_L39_00680688 */
/*
 * Destructor of the choice row class (vtable `mp_choice_row_vtable`: up to 0x40 option names of
 * 0x50 bytes, the selected index, the previous index, the count, and three GUI elements): sets the
 * vtable and runs the base destructor (`mp_widget_destroy`).
 */

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_choice_row_destroy(struct MpImageWidgetDestroyWidget *widget, s32 flags)
{
    widget->unk_60 = mp_choice_row_vtable;
    mp_widget_destroy(widget, flags);
}
/* localdecomp:end func_L39_00680688 */

/* localdecomp:start func_L39_006806B0 */
s32 gui_l01_element_set_alignment(s32, s32, s32);

/*
 * Sets the alignment of all texts of the widget. Returns 0 if it has none. Forwards
 * `gui_l01_element_set_alignment` (the anchor) with arg1 and arg2 to each of its three elements.
 */
s32 mp_choice_row_set_anchor(struct MpChoiceRow *self, s32 anchor_x, s32 anchor_y) {
    s32 any;

    any = 0;
    if ((self->label_id) != -1) {
        any = gui_l01_element_set_alignment((self->label_id), anchor_x, anchor_y);
    }
    if ((self->separator_id) != -1) {
        any |= gui_l01_element_set_alignment((self->separator_id), anchor_x, anchor_y);
    }
    if ((self->value_id) != -1) {
        any |= gui_l01_element_set_alignment((self->value_id), anchor_x, anchor_y);
    }
    return any != 0;
}
/* localdecomp:end func_L39_006806B0 */

/* localdecomp:start func_L39_00680748 */
s32 gui_element_set_flags(s32, s32, s32);

/*
 * Sets the flags of all texts of the widget. Returns 0 if it has none. Sets the flags (mask arg1,
 * value arg2) on each element with gui_element_set_flags.
 */
s32 mp_choice_row_set_flags(struct MpChoiceRow *self, s32 mask, s32 value) {
    s32 any;

    any = 0;
    if (self->label_id != -1) {
        any = gui_element_set_flags(self->label_id, mask, value);
    }
    if (self->separator_id != -1) {
        any |= gui_element_set_flags(self->separator_id, mask, value);
    }
    if (self->value_id != -1) {
        any |= gui_element_set_flags(self->value_id, mask, value);
    }
    return any != 0;
}
/* localdecomp:end func_L39_00680748 */

/* localdecomp:start func_L39_006807E0 */
s32 gui_element_set_font(s32, s32);

/*
 * Sets the font of all texts of the widget. Returns 0 if it has none. Forwards
 * `gui_element_set_font` with arg1 to each element.
 */
s32 mp_choice_row_set_all_elements_s32(struct MpChoiceRow *self, s32 value) {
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
/* localdecomp:end func_L39_006807E0 */

/* localdecomp:start func_L39_00680870 */
s32 gui_text_set_shrink_to_fit(s32, s32);
s32 gui_text_set_fit(s32, f32, f32);

/*
 * Turns shrinking to fit on or off and sets its two limits. Returns 0 if there is no text. Sets
 * shrink-to-fit mode arg1 on the third element, the option text, and the limits arg2 and arg3 when
 * it is on.
 */
s32 mp_choice_row_set_shrink_to_fit(struct MpChoiceRow *self, s32 enable, f32 limit_a, f32 limit_b) {
    if (self->value_id != -1 && gui_text_set_shrink_to_fit(self->value_id, enable)) {
        if (enable != 0) {
            gui_text_set_fit(self->value_id, limit_a, limit_b);
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00680870 */

/* localdecomp:start func_L39_006808F0 */
s32 gui_element_set_size(s32, f32, f32);

/*
 * Sets the size of all texts of the widget. Returns 0 if it has none. Sets the size (fparg0,
 * fparg1) on each element with gui_element_set_size.
 */
s32 mp_choice_row_set_size(struct MpChoiceRow *self, f32 width, f32 height) {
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
/* localdecomp:end func_L39_006808F0 */

/* localdecomp:start func_L39_00680988 */
/*
 * Input method of the choice row class (vtable `mp_choice_row_vtable`: up to 0x40 option names of
 * 0x50 bytes, the selected index, the previous index, the count, and three GUI elements).
 */
s32 level_sound_play_now(s32, s32, s32);

/*
 * Input of a choice: goes to the next or the last option and around at the ends. Returns 1 if
 * used. Event 3 steps the selection back (wrapping from the first to the last) and events 4 and 7
 * step it forward (wrapping from the last to the first).
 */
s32 mp_choice_row_input(struct MpChoiceRow *self, s32 event) {
    s32 selected;
    s32 new_index;

    selected = self->selected;
    self->previous_selected = selected;
    if (event == 3) {
        self->changed = 1;
        if (selected > 0) {
            new_index = selected - 1;
        } else {
            new_index = self->count - 1;
        }
        self->selected = new_index;
    } else if (event == 4 || event == 7 ASIA_ONLY(|| event == 6)) {
        s32 has_next;
#ifdef VERSION_ASIA
        s32 selected = self->selected;
#endif

        has_next = selected < self->count - 1;
        self->changed = 1;
        if (has_next) {
            self->selected = selected + 1;
        } else {
            self->selected = 0;
        }
    } else {
        return 0;
    }
    level_sound_play_now(3, 0, 0);
    return 1;
}
/* localdecomp:end func_L39_00680988 */

/* localdecomp:start func_L39_00680A20 */
/*
 * Replaces the options of the choice row class (vtable `mp_choice_row_vtable`: up to 0x40 option
 * names of 0x50 bytes, the selected index, the previous index, the count, and three GUI elements)
 * with count names (at most 0x40, each cut to 0x4F characters) from the array src, selects the
 * first (or none, -1, for an empty list) and returns the count.
 */
typedef struct S_00680A20 {
    u8 pad[0x64];
    s32 count;
    MpChoiceName options[0x40];
    s32 selected;
    s32 previous_selected;
} S_00680A20;


/* Sets the names of the options, at most 0x40 of them. */
s32 mp_choice_row_set_options(S_00680A20 *self, s32 count, void **names) {
    s32 index;

    self->count = count;
    if (count > 0x40) {
        self->count = 0x40;
    }
    for (index = 0; index < self->count; index++) {
        if (names[index] != 0) {
            mp_strncpy(self->options[index].name, names[index], 0x50);
            self->options[index].name[0x4F] = 0;
        } else {
            self->options[index].name[0] = 0;
        }
    }
    if (self->count > 0) {
        self->selected = 0;
    } else {
        self->selected = -1;
    }
    self->previous_selected = self->selected;
    return self->count;
}
/* localdecomp:end func_L39_00680A20 */

/* localdecomp:start func_L39_00680AF0 */
/* Selects option index when it is in range and sets the previous index to the selected one. */
void mp_choice_row_set_selected(struct MpChoiceRow *self, s32 index) {
    if ((index >= 0) && (index < (self->count))) {
        self->selected = index;
    }
    self->previous_selected = (s32) (self->selected);
}
/* localdecomp:end func_L39_00680AF0 */
