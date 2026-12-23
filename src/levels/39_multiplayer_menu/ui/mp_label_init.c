#include "common.h"

typedef struct S_00680198 {
    u8 pad[0x68];
    s32 label_id;
    s32 separator_id;
    s32 value_id;
} S_00680198;

/* localdecomp:start func_L39_0067FAE8 */
/*
 * mp_label_init: Constructor of the text label widget class (vtable D_L39_0047B6C0; its GUI
 * element id is at +0x64, -1 when none, and an optional colour at +0x68). Runs the base
 * constructor mp_menu_widget_init (func_L39_0067EE40) on the item, sets the vtable, no element
 * and no colour override.
 */
extern u8 D_L39_0047B6C0[];
extern void *func_L39_0067EE40(void *, void *);

void *func_L39_0067FAE8(void *self, void *item) {
    func_L39_0067EE40(self, item);
    *(u8 **)((u8 *)self + 0x60) = D_L39_0047B6C0;
    *(s32 *)((u8 *)self + 0x64) = -1;
    *(s32 *)((u8 *)self + 0x68) = 0;
    return self;
}
/* localdecomp:end func_L39_0067FAE8 */

/* localdecomp:start func_L39_0067FB28 */
/*
 * Destructor of the text label widget class (vtable D_L39_0047B6C0; its GUI element id is at
 * +0x64, -1 when none, and an optional colour at +0x68): sets the vtable and runs the base
 * destructor (func_L39_0067EEC8). Same shape as rac4-decomp's func_004EE7B0.
 */
extern u8 D_L39_0047B6C0[];
extern void func_L39_0067EEC8(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void func_L39_0067FB28(void *widget, s32 flags)
{
    *(void **)((u8 *)widget + 96) = D_L39_0047B6C0;
    func_L39_0067EEC8(widget, flags);
}
/* localdecomp:end func_L39_0067FB28 */

/* localdecomp:start func_L39_0067FB50 */
/*
 * Class method of the text label widget class (vtable D_L39_0047B6C0; its GUI element id is at
 * +0x64, -1 when none, and an optional colour at +0x68): when it has an element, forwards to
 * func_L01_00516C78 (sets the anchor) for it; returns 0 without one. The arguments the real
 * method takes are not visible in the matched C.
 */
s32 func_L01_00516C78(s32, s32, s32);

s32 func_L39_0067FB50(u8 *self) {
    s32 element = *(s32 *)(self + 0x64);
    if (element != -1) {
        return ((s32 (*)(s32))func_L01_00516C78)(element);
    }
    return 0;
}
/* localdecomp:end func_L39_0067FB50 */

/* localdecomp:start func_L39_0067FB80 */
/*
 * Class method of the text label widget class (vtable D_L39_0047B6C0; its GUI element id is at
 * +0x64, -1 when none, and an optional colour at +0x68): when it has an element, forwards to
 * gui_element_set_flags (func_L01_00516AA0) for it, else 0.
 */
s32 func_L01_00516AA0(s32, s32, s32);

s32 func_L39_0067FB80(u8 *self) {
    s32 element = *(s32 *)(self + 0x64);
    if (element != -1) {
        return ((s32 (*)(s32))func_L01_00516AA0)(element);
    }
    return 0;
}
/* localdecomp:end func_L39_0067FB80 */

/* localdecomp:start func_L39_0067FBB0 */
/*
 * Class method of the text label widget class (vtable D_L39_0047B6C0; its GUI element id is at
 * +0x64, -1 when none, and an optional colour at +0x68): stores the colour arg1 as the override
 * at +0x68 and, when it is not 0, sets it on the element (gui_element_set_colour,
 * func_L01_005170B8). Returns 1 for a 0 colour (nothing to set), 0 without an element.
 */
s32 func_L01_005170B8(s32, s32);

s32 func_L39_0067FBB0(u8 *self, s32 colour) {
    s32 element = *(s32 *)((u8 *)self + 0x64);

    if (element == -1) {
        return 0;
    }
    *(s32 *)((u8 *)self + 0x68) = colour;
    if (colour == 0) {
        return 1;
    }
    return func_L01_005170B8(element, colour);
}
/* localdecomp:end func_L39_0067FBB0 */

/* localdecomp:start func_L39_0067FBF0 */
/*
 * Class method of the text label widget class (vtable D_L39_0047B6C0; its GUI element id is at
 * +0x64, -1 when none, and an optional colour at +0x68): forwards to gui_element_set_size
 * (func_L01_00517538) for its element, else 0.
 */
s32 func_L01_00517538(s32, f32, f32);

s32 func_L39_0067FBF0(u8 *self) {
    s32 element = *(s32 *)(self + 0x64);
    if (element != -1) {
        return ((s32 (*)(s32))func_L01_00517538)(element);
    }
    return 0;
}
/* localdecomp:end func_L39_0067FBF0 */

/* localdecomp:start func_L39_0067FC20 */
/*
 * Class method of the text label widget class (vtable D_L39_0047B6C0; its GUI element id is at
 * +0x64, -1 when none, and an optional colour at +0x68): forwards to func_003E7F20 for its
 * element, else 0.
 */
extern s32 func_003E7F20(s32, s32);

s32 func_L39_0067FC20(u8 *self) {
    s32 element = *(s32 *)(self + 0x64);
    if (element != -1) {
        return ((s32 (*)(s32))func_003E7F20)(element);
    }
    return 0;
}
/* localdecomp:end func_L39_0067FC20 */

/* localdecomp:start func_L39_0067FC50 */
/*
 * Class method of the text label widget class (vtable D_L39_0047B6C0; its GUI element id is at
 * +0x64, -1 when none, and an optional colour at +0x68): sets the text shrink-to-fit mode arg1
 * on its element (gui_text_set_shrink_to_fit, func_L01_00518010) and, when on, the limits a and
 * b (func_003E8898). Returns 1 if it worked.
 */
extern s32 func_L01_00518010(s32, s32);
extern s32 func_003E8898(s32, f32, f32);

s32 func_L39_0067FC50(u8 *self, s32 enable, f32 limit_a, f32 limit_b) {
    if (*(s32 *)(self + 0x64) != -1) {
        if (func_L01_00518010(*(s32 *)(self + 0x64), enable) != 0) {
            if (enable != 0) {
                return func_003E8898(*(s32 *)(self + 0x64), limit_a, limit_b);
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0067FC50 */

/* localdecomp:start func_L39_0067FCD8 */
/*
 * Class method of the text label widget class (vtable D_L39_0047B6C0; its GUI element id is at
 * +0x64, -1 when none, and an optional colour at +0x68): when it has no element yet, takes the
 * next id from the current slot (mp_menu_slot_next_id, func_L39_0067F1B0), creates it
 * (func_003E5360) and attaches it to the slot's root (func_003E8630).
 */
s32 func_003E5360(s32);
s32 func_003E8630(s32, s32);
s32 func_L39_0067F1B0(void);
extern s32 D_001DBC5C_sda;

void func_L39_0067FCD8(void *self) {
    s32 element;

    if ((*(s32 *)((u8 *)self + 0x64)) == -1) {
        element = func_L39_0067F1B0();
        *(s32 *)((u8 *)self + 0x64) = element;
        func_003E5360(element);
        func_003E8630(D_001DBC5C_sda, (*(s32 *)((u8 *)self + 0x64)));
    }
}
/* localdecomp:end func_L39_0067FCD8 */

/* localdecomp:start func_L39_0067FD28 */
/*
 * Class method of the text label widget class (vtable D_L39_0047B6C0; its GUI element id is at
 * +0x64, -1 when none, and an optional colour at +0x68): forgets the element (sets the id to
 * -1) without freeing it.
 */
void func_L39_0067FD28(void *self) {
    *(s32 *)((u8 *)self + 0x64) = -1;
}
/* localdecomp:end func_L39_0067FD28 */

/* localdecomp:start func_L39_0067FD38 */
/*
 * mp_label_update: Per-frame update of the text label widget class (vtable D_L39_0047B6C0; its
 * GUI element id is at +0x64, -1 when none, and an optional colour at +0x68). Gives the element
 * the widget's text (+0x14), hides it when the state at +4 is 0, otherwise shows it and picks
 * the colour from the state: with no override, state 2 is grey (0x80808080), 3 the normal
 * 0x8066CCFF, 4 a pulse between 0x8066CCFF and 0x66D6EEFA (func_003825F8) and 5 is 0x66D6EEFA;
 * with an override the colour is that (pulsing in state 4). The element is then placed at the
 * widget's absolute position (class method +0x30).
 */
s32 func_L01_00516FD8(s32, void *);
s32 func_L01_00516AA0(s32, s32, s32);
s32 func_L01_005170B8(s32, s32);
u32 func_003825F8(u32, u32, s32, s32, s32, s32);
s32 func_L01_00516470(s32, f32, f32);

void func_L39_0067FD38(void *widget) {
    u8 *self = widget;
    u32 colour;
    f32 x, y;
    u32 colour_override;
    s32 state;

    if (*(s32 *)(self + 0x64) == -1) {
        return;
    }
    colour = 0x8066CCFF;
    func_L01_00516FD8(*(s32 *)(self + 0x64), self + 0x14);
    if (*(s32 *)(self + 0x4) == 0) {
        func_L01_00516AA0(*(s32 *)(self + 0x64), 1, 0);
        return;
    }
    func_L01_00516AA0(*(s32 *)(self + 0x64), 1, 1);
    colour_override = *(u32 *)(self + 0x68);
    state = *(s32 *)(self + 0x4);
    if (colour_override == 0) {
        if (state == 2) {
            colour = 0x80808080;
        } else if (state == 3) {
            /* keeps the default colour */
        } else if (state == 4) {
            colour = func_003825F8(0x8066CCFF, 0x66D6EEFA, 0x25, 1, 0, 1);
        } else if (state == 5) {
            colour = 0x66D6EEFA;
        }
    } else if (state == 4) {
        colour = func_003825F8(colour_override, 0x66D6EEFA, 0x25, 1, 0, 1);
    } else {
        colour = colour_override;
    }
    func_L01_005170B8(*(s32 *)(self + 0x64), colour);
    (*(void (**)(void *, f32 *, f32 *))(*(u8 **)(self + 0x60) + 0x30))(self, &x, &y);
    func_L01_00516470(*(s32 *)(self + 0x64), x, y);
}
/* localdecomp:end func_L39_0067FD38 */

LINKER_REMNANT("asm/levels", func_L39_0067FE70);

/* localdecomp:start func_L39_0067FE78 */
/*
 * mp_toggle_row_init: Constructor of the Yes/No toggle row class (a label, a separator and a Yes/No value) (vtable D_L39_0047B7B0;
 * its GUI element ids are at +0x68, +0x6C and +0x70, -1 when none). Runs the base constructor
 * (func_L39_0067EE40) on the item, sets the vtable and clears the three element ids to -1.
 */
extern u8 D_L39_0047B7B0[];
extern void *func_L39_0067EE40(void *, void *);

void *func_L39_0067FE78(void *self, void *item) {
    func_L39_0067EE40(self, item);
    *(u8 **)((u8 *)self + 0x60) = D_L39_0047B7B0;
    *(s32 *)((u8 *)self + 0x68) = -1;
    *(s32 *)((u8 *)self + 0x6C) = -1;
    *(s32 *)((u8 *)self + 0x70) = -1;
    return self;
}
/* localdecomp:end func_L39_0067FE78 */

/* localdecomp:start func_L39_0067FEC0 */
/*
 * Destructor of the Yes/No toggle row class (a label, a separator and a Yes/No value) (vtable D_L39_0047B7B0; its GUI element ids are
 * at +0x68, +0x6C and +0x70, -1 when none): sets the vtable and runs the base destructor
 * (func_L39_0067EEC8).
 */
extern u8 D_L39_0047B7B0[];
extern void func_L39_0067EEC8(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void func_L39_0067FEC0(void *widget, s32 flags)
{
    *(void **)((u8 *)widget + 96) = D_L39_0047B7B0;
    func_L39_0067EEC8(widget, flags);
}
/* localdecomp:end func_L39_0067FEC0 */

/* localdecomp:start func_L39_0067FEE8 */
/*
 * Class method of the Yes/No toggle row class (a label, a separator and a Yes/No value) (vtable D_L39_0047B7B0; its GUI element ids
 * are at +0x68, +0x6C and +0x70, -1 when none): sets the size (fparg0, fparg1) on each of its
 * elements with gui_element_set_size (func_L01_00517538). Returns 1 if any call worked.
 */
s32 func_L01_00517538(s32, f32, f32);

s32 func_L39_0067FEE8(void *self, f32 width, f32 height) {
    s32 any = 0;
    s32 element;

    element = *(s32 *)((u8 *)self + 0x68);
    if (element != -1) {
        any = func_L01_00517538(element, width, height);
    }
    element = *(s32 *)((u8 *)self + 0x6C);
    if (element != -1) {
        any |= func_L01_00517538(element, width, height);
    }
    element = *(s32 *)((u8 *)self + 0x70);
    if (element != -1) {
        any |= func_L01_00517538(element, width, height);
    }
    return any != 0;
}
/* localdecomp:end func_L39_0067FEE8 */

/* localdecomp:start func_L39_0067FF80 */
/*
 * Class method of the Yes/No toggle row class (a label, a separator and a Yes/No value) (vtable D_L39_0047B7B0; its GUI element ids
 * are at +0x68, +0x6C and +0x70, -1 when none): forwards func_003E7F20 with arg1 to each of its
 * elements. Returns 1 if any call worked.
 */
extern s32 func_003E7F20(s32, s32);

s32 func_L39_0067FF80(u8 *self, s32 value) {
    s32 any = 0;

    if (*(s32 *)(self + 0x68) != -1) {
        any = func_003E7F20(*(s32 *)(self + 0x68), value);
    }
    if (*(s32 *)(self + 0x6C) != -1) {
        any |= func_003E7F20(*(s32 *)(self + 0x6C), value);
    }
    if (*(s32 *)(self + 0x70) != -1) {
        any |= func_003E7F20(*(s32 *)(self + 0x70), value);
    }
    return any != 0;
}
/* localdecomp:end func_L39_0067FF80 */

/* localdecomp:start func_L39_00680010 */
/*
 * Class method of the Yes/No toggle row class (a label, a separator and a Yes/No value) (vtable D_L39_0047B7B0; its GUI element ids
 * are at +0x68, +0x6C and +0x70, -1 when none): sets shrink-to-fit mode arg1 on its first
 * element and, when on, the limits a and b. Returns 1 if it worked.
 */
extern s32 func_L01_00518010(s32, s32);
extern s32 func_003E8898(s32, f32, f32);

s32 func_L39_00680010(u8 *self, s32 enable, f32 limit_a, f32 limit_b) {
    if (*(s32 *)(self + 0x68) != -1) {
        if (func_L01_00518010(*(s32 *)(self + 0x68), enable) != 0) {
            if (enable != 0) {
                return func_003E8898(*(s32 *)(self + 0x68), limit_a, limit_b);
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00680010 */

/* localdecomp:start func_L39_00680098 */
/*
 * mp_toggle_row_input: Input method of the Yes/No toggle row class (a label, a separator and a Yes/No value) (vtable
 * D_L39_0047B7B0; its GUI element ids are at +0x68, +0x6C and +0x70, -1 when none). For the
 * events 3, 4 and 7 (the activate and select events of the menu's event codes) it plays sound 3
 * (func_L39_00688340), sets the changed flag at +0xC to 1 and toggles the on/off byte at +0x64.
 * Returns 1 when it handled the event, else 0.
 */
s32 func_L39_00688340(s32, s32, s32);

s32 func_L39_00680098(u8 *widget, s32 event) {
    u8 *self = widget;
    s32 handled = 0;

    if ((event >= 3 && event < 5) || event == 7) {
        func_L39_00688340(3, 0, 0);
        self[0xC] = 1;
        self[0x64] = self[0x64] ^ 1;
        handled = 1;
    }
    return handled;
}
/* localdecomp:end func_L39_00680098 */

/* localdecomp:start func_L39_00680100 */
/*
 * Class method of the Yes/No toggle row class (a label, a separator and a Yes/No value) (vtable D_L39_0047B7B0; its GUI element ids
 * are at +0x68, +0x6C and +0x70, -1 when none): sets the flags (arg1 mask, arg2 value) on each
 * element with gui_element_set_flags (func_L01_00516AA0). Returns 1 if any call worked.
 */
extern s32 func_L01_00516AA0(s32, s32, s32);

s32 func_L39_00680100(void *self, s32 mask, s32 value) {
    s32 any;

    any = 0;
    if ((*(s32 *)((u8 *)self + 0x68)) != -1) {
        any = func_L01_00516AA0((*(s32 *)((u8 *)self + 0x68)), mask, value);
    }
    if ((*(s32 *)((u8 *)self + 0x6C)) != -1) {
        any |= func_L01_00516AA0((*(s32 *)((u8 *)self + 0x6C)), mask, value);
    }
    if ((*(s32 *)((u8 *)self + 0x70)) != -1) {
        any |= func_L01_00516AA0((*(s32 *)((u8 *)self + 0x70)), mask, value);
    }
    return any != 0;
}
/* localdecomp:end func_L39_00680100 */

/* localdecomp:start func_L39_00680198 */
/*
 * Class method of the Yes/No toggle row class (a label, a separator and a Yes/No value) (vtable D_L39_0047B7B0; its GUI element ids
 * are at +0x68, +0x6C and +0x70, -1 when none): forwards func_L01_00516C78 (the anchor) with a1
 * and a2 to each element. Returns 1 if any call worked.
 */
s32 func_L01_00516C78(s32, s32, s32);


s32 func_L39_00680198(S_00680198 *self, s32 anchor_x, s32 anchor_y) {
    s32 any = 0;

    if (self->label_id != -1) {
        any = func_L01_00516C78(self->label_id, anchor_x, anchor_y);
    }
    if (self->separator_id != -1) {
        any |= func_L01_00516C78(self->separator_id, anchor_x, anchor_y);
    }
    if (self->value_id != -1) {
        any |= func_L01_00516C78(self->value_id, anchor_x, anchor_y);
    }
    return any != 0;
}
/* localdecomp:end func_L39_00680198 */
