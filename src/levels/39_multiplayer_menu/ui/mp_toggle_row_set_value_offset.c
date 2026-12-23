#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef struct MpToggleRowWidget {
    u8 pad[0x68];
    s32 f68;
    s32 f6C;
    s32 f70;
} MpToggleRowWidget;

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
/* Stores offset at +0x58 of the widget (its horizontal scale, which the toggle row uses as the
   value column offset). */
void mp_toggle_row_set_value_offset(void *widget, f32 offset) {
    *(f32 *)((u8 *)widget + 0x58) = offset;
}
/* localdecomp:end func_L39_00680578 */

/* localdecomp:start func_L39_00680580 */
/* Stores on in the byte at +0x64 of the widget (the toggle row's on/off state) and returns the
   old byte. */
u8 mp_toggle_row_set_on(void *widget, u8 on) {
    u8 was_on;

    was_on = *(u8 *)((u8 *)widget + 0x64);
    *(u8 *)((u8 *)widget + 0x64) = on;
    return was_on;
}
/* localdecomp:end func_L39_00680580 */

/* localdecomp:start func_L39_00680590 */
/* Returns the byte at +0x64 of the widget (the toggle row's on/off state). */
u8 mp_toggle_row_is_on(void *widget) {
    return (*(u8 *)((u8 *)widget + 0x64));
}
/* localdecomp:end func_L39_00680590 */

LINKER_REMNANT("asm/levels", func_L39_00680598);

/* localdecomp:start func_L39_006805A0 */
/*
 * mp_choice_row_init: Constructor of the choice row class (vtable `mp_choice_row_vtable`: up to 0x40
 * option names of 0x50 bytes, the selected index at +0x1468, the previous index at +0x146C, the
 * count at +0x64, and three GUI elements at +0x1470, +0x1474 and +0x1478). Runs the base
 * constructor (`mp_menu_widget_init`), sets the vtable, copies up to 0x40 option names from the
 * item's list (each cut to 0x4F characters) and the starting index from the item's +0x50. The
 * three elements start at -1.
 */
typedef struct MpChoiceName {
    char name[0x50];
} MpChoiceName;
typedef struct MpChoiceRowWidget {
    u8 pad[0x60];
    void *vtable;
    s32 count;
    MpChoiceName options[0x40];
    s32 selected;
    s32 previous_selected;
    s32 label_id;
    s32 separator_id;
    s32 option_text_id;
    s32 value_offset_set;
} MpChoiceRowWidget;
typedef struct MpChoiceRowItem {
    u8 pad[0x48];
    s32 count;
    void **option_names;
    s32 start_index;
} MpChoiceRowItem;

extern u8 mp_choice_row_vtable[];
extern void *mp_menu_widget_init(void *, void *);
extern void mp_strncpy(void *, void *, s32);

MpChoiceRowWidget *mp_choice_row_init(MpChoiceRowWidget *self, MpChoiceRowItem *item) {
    s32 index;
    s32 option_count;

    mp_menu_widget_init(self, item);
    self->vtable = mp_choice_row_vtable;
    option_count = item->count;
    self->count = option_count;
    self->label_id = -1;
    self->separator_id = -1;
    self->option_text_id = -1;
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
 * Destructor of the choice row class (vtable `mp_choice_row_vtable`: up to 0x40 option names of 0x50
 * bytes, the selected index at +0x1468, the previous index at +0x146C, the count at +0x64, and
 * three GUI elements at +0x1470, +0x1474 and +0x1478): sets the vtable and runs the base
 * destructor (`mp_widget_destroy`).
 */
extern u8 mp_choice_row_vtable[];
extern void mp_widget_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_choice_row_destroy(void *widget, s32 flags)
{
    *(void **)((u8 *)widget + 96) = mp_choice_row_vtable;
    mp_widget_destroy(widget, flags);
}
/* localdecomp:end func_L39_00680688 */

/* localdecomp:start func_L39_006806B0 */
/*
 * Class method of the choice row class (vtable `mp_choice_row_vtable`: up to 0x40 option names of 0x50
 * bytes, the selected index at +0x1468, the previous index at +0x146C, the count at +0x64, and
 * three GUI elements at +0x1470, +0x1474 and +0x1478): forwards `gui_l01_element_set_alignment` (the anchor)
 * with arg1 and arg2 to each of its three elements. Returns 1 if any call worked.
 */
s32 gui_l01_element_set_alignment(s32, s32, s32);

s32 mp_choice_row_set_anchor(void *self, s32 anchor_x, s32 anchor_y) {
    s32 any;

    any = 0;
    if ((*(s32 *)((u8 *)self + 0x1470)) != -1) {
        any = gui_l01_element_set_alignment((*(s32 *)((u8 *)self + 0x1470)), anchor_x, anchor_y);
    }
    if ((*(s32 *)((u8 *)self + 0x1474)) != -1) {
        any |= gui_l01_element_set_alignment((*(s32 *)((u8 *)self + 0x1474)), anchor_x, anchor_y);
    }
    if ((*(s32 *)((u8 *)self + 0x1478)) != -1) {
        any |= gui_l01_element_set_alignment((*(s32 *)((u8 *)self + 0x1478)), anchor_x, anchor_y);
    }
    return any != 0;
}
/* localdecomp:end func_L39_006806B0 */

/* localdecomp:start func_L39_00680748 */
/*
 * Class method of the choice row class (vtable `mp_choice_row_vtable`: up to 0x40 option names of 0x50
 * bytes, the selected index at +0x1468, the previous index at +0x146C, the count at +0x64, and
 * three GUI elements at +0x1470, +0x1474 and +0x1478): sets the flags (mask arg1, value arg2)
 * on each element with gui_element_set_flags. Returns 1 if any worked.
 */
s32 gui_element_set_flags(s32, s32, s32);

s32 mp_choice_row_set_flags(void *self, s32 mask, s32 value) {
    s32 any;

    any = 0;
    if (*(s32 *)((u8 *)self + 0x1470) != -1) {
        any = gui_element_set_flags(*(s32 *)((u8 *)self + 0x1470), mask, value);
    }
    if (*(s32 *)((u8 *)self + 0x1474) != -1) {
        any |= gui_element_set_flags(*(s32 *)((u8 *)self + 0x1474), mask, value);
    }
    if (*(s32 *)((u8 *)self + 0x1478) != -1) {
        any |= gui_element_set_flags(*(s32 *)((u8 *)self + 0x1478), mask, value);
    }
    return any != 0;
}
/* localdecomp:end func_L39_00680748 */

/* localdecomp:start func_L39_006807E0 */
/*
 * Class method of the choice row class (vtable `mp_choice_row_vtable`: up to 0x40 option names of 0x50
 * bytes, the selected index at +0x1468, the previous index at +0x146C, the count at +0x64, and
 * three GUI elements at +0x1470, +0x1474 and +0x1478): forwards `gui_element_set_font` with arg1 to each
 * element. Returns 1 if any worked.
 */
s32 gui_element_set_font(s32, s32);

s32 mp_choice_row_set_all_elements_s32(void *self, s32 value) {
    s32 any = 0;

    if (*(s32 *)((u8 *)self + 0x1470) != -1) {
        any = gui_element_set_font(*(s32 *)((u8 *)self + 0x1470), value);
    }
    if (*(s32 *)((u8 *)self + 0x1474) != -1) {
        any |= gui_element_set_font(*(s32 *)((u8 *)self + 0x1474), value);
    }
    if (*(s32 *)((u8 *)self + 0x1478) != -1) {
        any |= gui_element_set_font(*(s32 *)((u8 *)self + 0x1478), value);
    }
    return any != 0;
}
/* localdecomp:end func_L39_006807E0 */

/* localdecomp:start func_L39_00680870 */
/*
 * Class method of the choice row class (vtable `mp_choice_row_vtable`: up to 0x40 option names of 0x50
 * bytes, the selected index at +0x1468, the previous index at +0x146C, the count at +0x64, and
 * three GUI elements at +0x1470, +0x1474 and +0x1478): sets shrink-to-fit mode arg1 on the
 * third element (+0x1478), the option text, and the limits arg2 and arg3 when it is on. Returns
 * 1 if that worked.
 */
s32 gui_text_set_shrink_to_fit(s32, s32);
s32 gui_text_set_fit(s32, f32, f32);

s32 mp_choice_row_set_shrink_to_fit(void *self, s32 enable, f32 limit_a, f32 limit_b) {
    if (*(s32 *)((u8 *)self + 0x1478) != -1 && gui_text_set_shrink_to_fit(*(s32 *)((u8 *)self + 0x1478), enable)) {
        if (enable != 0) {
            gui_text_set_fit(*(s32 *)((u8 *)self + 0x1478), limit_a, limit_b);
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00680870 */

/* localdecomp:start func_L39_006808F0 */
/*
 * Class method of the choice row class (vtable `mp_choice_row_vtable`: up to 0x40 option names of 0x50
 * bytes, the selected index at +0x1468, the previous index at +0x146C, the count at +0x64, and
 * three GUI elements at +0x1470, +0x1474 and +0x1478): sets the size (fparg0, fparg1) on each
 * element with gui_element_set_size. Returns 1 if any worked.
 */
s32 gui_element_set_size(s32, f32, f32);

s32 mp_choice_row_set_size(void *self, f32 width, f32 height) {
    s32 any = 0;
    s32 element;

    element = *(s32 *)((u8 *)self + 0x1470);
    if (element != -1) {
        any = gui_element_set_size(element, width, height);
    }
    element = *(s32 *)((u8 *)self + 0x1474);
    if (element != -1) {
        any |= gui_element_set_size(element, width, height);
    }
    element = *(s32 *)((u8 *)self + 0x1478);
    if (element != -1) {
        any |= gui_element_set_size(element, width, height);
    }
    return any != 0;
}
/* localdecomp:end func_L39_006808F0 */

/* localdecomp:start func_L39_00680988 */
/*
 * mp_choice_row_input: Input method of the choice row class (vtable `mp_choice_row_vtable`: up to 0x40
 * option names of 0x50 bytes, the selected index at +0x1468, the previous index at +0x146C, the
 * count at +0x64, and three GUI elements at +0x1470, +0x1474 and +0x1478). Event 3 steps the
 * selection back (wrapping from the first to the last) and events 4 and 7 step it forward
 * (wrapping from the last to the first). The old index goes to +0x146C, the changed flag at
 * +0xC is set and sound 3 plays (`level_sound_play_now`). Returns 1 when the event was used, else 0.
 */
s32 level_sound_play_now(s32, s32, s32);

s32 mp_choice_row_input(void *self, s32 event) {
    s32 selected;
    s32 new_index;

    selected = *(s32 *)((u8 *)self + 0x1468);
    *(s32 *)((u8 *)self + 0x146C) = selected;
    if (event == 3) {
        *(u8 *)((u8 *)self + 0xC) = 1;
        if (selected > 0) {
            new_index = selected - 1;
        } else {
            new_index = *(s32 *)((u8 *)self + 0x64) - 1;
        }
        *(s32 *)((u8 *)self + 0x1468) = new_index;
    } else if (event == 4 || event == 7) {
        s32 has_next;

        has_next = selected < *(s32 *)((u8 *)self + 0x64) - 1;
        *(u8 *)((u8 *)self + 0xC) = 1;
        if (has_next) {
            *(s32 *)((u8 *)self + 0x1468) = selected + 1;
        } else {
            *(s32 *)((u8 *)self + 0x1468) = 0;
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
 * mp_choice_row_set_options: Replaces the options of the choice row class (vtable
 * `mp_choice_row_vtable`: up to 0x40 option names of 0x50 bytes, the selected index at +0x1468, the
 * previous index at +0x146C, the count at +0x64, and three GUI elements at +0x1470, +0x1474 and
 * +0x1478) with count names (at most 0x40, each cut to 0x4F characters) from the array src,
 * selects the first (or none, -1, for an empty list) and returns the count.
 */
typedef struct E_00680A20 {
    char name[0x50];
} E_00680A20;
typedef struct S_00680A20 {
    u8 pad[0x64];
    s32 count;
    E_00680A20 options[0x40];
    s32 selected;
    s32 previous_selected;
} S_00680A20;

extern void mp_strncpy(void *, void *, s32);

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
/* Class method of the choice row class (vtable `mp_choice_row_vtable`: up to 0x40 option names of 0x50
   bytes, the selected index at +0x1468, the previous index at +0x146C, the count at +0x64, and
   three GUI elements at +0x1470, +0x1474 and +0x1478): selects option index when it is in range
   and sets the previous index to the selected one. */
void mp_choice_row_set_selected(void *self, s32 index) {
    if ((index >= 0) && (index < (*(s32 *)((u8 *)self + 0x64)))) {
        *(s32 *)((u8 *)self + 0x1468) = index;
    }
    *(s32 *)((u8 *)self + 0x146C) = (s32) (*(s32 *)((u8 *)self + 0x1468));
}
/* localdecomp:end func_L39_00680AF0 */
