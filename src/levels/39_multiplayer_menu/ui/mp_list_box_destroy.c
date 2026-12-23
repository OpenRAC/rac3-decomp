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

/* localdecomp:start func_L39_006818D0 */
/*
 * mp_list_box_destroy: Destructor of the list box widget class (vtable D_L39_0047BA80): sets
 * the vtable and runs the base destructor (func_L39_0067EEC8).
 */
extern u8 D_L39_0047BA80[];
extern void func_L39_0067EEC8(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void func_L39_006818D0(void *widget, s32 flags)
{
    *(void **)((u8 *)widget + 96) = D_L39_0047BA80;
    func_L39_0067EEC8(widget, flags);
}
/* localdecomp:end func_L39_006818D0 */

/* localdecomp:start func_L39_006818F8 */
/*
 * mp_list_box_set_size: Class method of the list box widget class (vtable D_L39_0047BA80):
 * passes a size pair to each of its three elements (frame, cursor bar, text) through
 * gui_element_set_size. Returns 1 if any of them returned non-zero.
 */
extern s32 func_L01_00517538(s32, f32, f32);

s32 func_L39_006818F8(void *self, f32 width, f32 height) {
    u8 *upper = (u8 *)self + 0x10000;
    s32 any = 0;

    if (*(s32 *)(upper + 0x170) != -1) {
        any = func_L01_00517538(*(s32 *)(upper + 0x170), width, height);
    }
    if (*(s32 *)(upper + 0x174) != -1) {
        any |= func_L01_00517538(*(s32 *)(upper + 0x174), width, height);
    }
    if (*(s32 *)(upper + 0x178) != -1) {
        any |= func_L01_00517538(*(s32 *)(upper + 0x178), width, height);
    }
    return any != 0;
}
/* localdecomp:end func_L39_006818F8 */

/* localdecomp:start func_L39_00681998 */
/*
 * mp_list_box_set_font_mode: Class method of the list box widget class (vtable D_L39_0047BA80):
 * stores the font mode (+0x1059C) used for the list's text. Always returns 1.
 */
s32 func_L39_00681998(void *self, s32 font_mode) {
    *(s32 *)((u8 *)self + 0x1059C) = font_mode;
    return 1;
}
/* localdecomp:end func_L39_00681998 */

/* localdecomp:start func_L39_006819B0 */
/*
 * mp_list_box_set_all_elements_s32: Class method of the list box widget class (vtable
 * D_L39_0047BA80): calls func_003E7F20 with one value on each of its three elements. Returns 1
 * if any call returned non-zero.
 */
extern s32 func_003E7F20(s32, s32);

s32 func_L39_006819B0(void *self, s32 value) {
    s32 any;

    any = 0;
    if (*(s32 *)((u8 *)self + 0x10170) != -1) {
        any = func_003E7F20(*(s32 *)((u8 *)self + 0x10170), value);
    }
    if (*(s32 *)((u8 *)self + 0x10174) != -1) {
        any |= func_003E7F20(*(s32 *)((u8 *)self + 0x10174), value);
    }
    if (*(s32 *)((u8 *)self + 0x10178) != -1) {
        any |= func_003E7F20(*(s32 *)((u8 *)self + 0x10178), value);
    }
    return any != 0;
}
/* localdecomp:end func_L39_006819B0 */

/* localdecomp:start func_L39_00681A40 */
/*
 * mp_list_box_input: Class method of the list box widget class (vtable D_L39_0047BA80): handles
 * one menu event (1 Up, 2 Down, 5 Triangle, 7 Cross, 11 and 12 page up and down) and returns 1
 * when it used it. +0x10585 is the always-active flag and +0x10584 is the active flag (the list
 * has the cursor). When always active, the events move the cursor with the move sound
 * (func_L39_00688340 sound 3); Up and Down step one entry and 11 and 12 move by a page (the
 * visible rows less one), clamped to the list. Otherwise Cross activates the list (sound 4)
 * and, while active, the same moves work and Cross or Triangle (5) deactivates it. The previous
 * cursor is saved in +0x1016C first, so the owner can see a change.
 */
s32 func_L39_00688340(s32, s32, s32);

s32 func_L39_00681A40(u8 *self, s32 event)
{
    s32 cursor = *(s32 *)(self + 0x10168);

    *(s32 *)(self + 0x1016C) = cursor;
    if (*(u8 *)(self + 0x10585) == 1) {
        *(u8 *)(self + 0x10584) = 1;
        if (event == 1) {
            if (cursor > 0) {
                func_L39_00688340(3, 0, 0);
                *(s32 *)(self + 0x10168) -= 1;
            }
            return 1;
        }
        if (event == 2) {
            if (cursor < *(s32 *)(self + 0x64) - 1) {
                func_L39_00688340(3, 0, 0);
                *(s32 *)(self + 0x10168) += 1;
            }
            return 1;
        }
        if (event == 11) {
            *(s32 *)(self + 0x10168) = cursor - (*(s32 *)(self + 0x1057C) - 1);
            if (*(s32 *)(self + 0x10168) < 0) {
                func_L39_00688340(3, 0, 0);
                *(s32 *)(self + 0x10168) = 0;
            }
            return 1;
        }
        if (event == 12) {
            *(s32 *)(self + 0x10168) = cursor + (*(s32 *)(self + 0x1057C) - 1);
            if (*(s32 *)(self + 0x64) - 1 < *(s32 *)(self + 0x10168)) {
                func_L39_00688340(3, 0, 0);
                *(s32 *)(self + 0x10168) = *(s32 *)(self + 0x64) - 1;
            }
            return 1;
        }
        return 0;
    }
    if (*(u8 *)(self + 0x10584) == 0) {
        if (event == 7) {
            func_L39_00688340(4, 0, 0);
            *(u8 *)(self + 0x10584) = 1;
            return 1;
        }
        return 0;
    }
    if (event == 7) {
        *(u8 *)(self + 0x10584) = 0;
    } else if (event == 1) {
        if (cursor > 0) {
            func_L39_00688340(3, 0, 0);
            *(s32 *)(self + 0x10168) -= 1;
        }
        return 1;
    } else if (event == 2) {
        if (cursor < *(s32 *)(self + 0x64) - 1) {
            func_L39_00688340(3, 0, 0);
            *(s32 *)(self + 0x10168) += 1;
        }
        return 1;
    } else if (event == 11) {
        *(s32 *)(self + 0x10168) = cursor - (*(s32 *)(self + 0x1057C) - 1);
        if (*(s32 *)(self + 0x10168) < 0) {
            func_L39_00688340(3, 0, 0);
            *(s32 *)(self + 0x10168) = 0;
        }
        return 1;
    } else if (event == 12) {
        *(s32 *)(self + 0x10168) = cursor + (*(s32 *)(self + 0x1057C) - 1);
        if (*(s32 *)(self + 0x64) - 1 < *(s32 *)(self + 0x10168)) {
            func_L39_00688340(3, 0, 0);
            *(s32 *)(self + 0x10168) = *(s32 *)(self + 0x64) - 1;
        }
        return 1;
    } else if (event == 5) {
        *(u8 *)(self + 0x10584) = 0;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00681A40 */

/* localdecomp:start func_L39_00681CA8 */
/*
 * mp_list_box_state_set: Class method of the list box widget class (vtable D_L39_0047BA80):
 * sets the widget state (func_L39_0067EF00) and, for an always-active list that is being left
 * through state 4, asks the owner (vtable +0x88, the set-cursor method) for entry -2 (the last)
 * when arg2 is 1, or -1 (the first) when arg2 is 2 or no entry is selected. A list that is not
 * always active drops its active flag when the state is below 4. Returns the previous state
 * result.
 */
typedef void (*Fn_00681CA8)(void *, s32);
extern s32 func_L39_0067EF00(void *, s32);

s32 func_L39_00681CA8(void *self, s32 state, s32 direction) {
    s32 old_state = func_L39_0067EF00(self, state);
    u8 *upper = (u8 *)self + 0x10000;

    if (upper[0x585] == 1) {
        if (old_state != 4 && state == 4) {
            if (direction == 1) {
                (*(Fn_00681CA8 *)(*(u8 **)((u8 *)self + 0x60) + 0x88))(self, -2);
            } else if (direction == 2 || *(s32 *)(upper + 0x168) < 0) {
                (*(Fn_00681CA8 *)(*(u8 **)((u8 *)self + 0x60) + 0x88))(self, -1);
            }
        }
    } else if (state < 4) {
        upper[0x584] = 0;
    }
    return old_state;
}
/* localdecomp:end func_L39_00681CA8 */

/* localdecomp:start func_L39_00681D78 */
/*
 * mp_list_box_set_entries: Class method of the list box widget class (vtable D_L39_0047BA80):
 * replaces the entries with n strings (at most 256). Each is copied into its 0x100-byte slot
 * with a terminating zero and trailing spaces cut. With clipping on (+0x48), a text wider than
 * the list width gets '...' put at its end until it fits (using the font mode and scale). The
 * cursor goes to entry 0, or -1 for an empty list. Returns the entry count.
 */
typedef struct S_00681D78 {
    u8 pad0[0x48];
    s32 clipping;
    f32 clip_width;
    u8 pad50[0x14];
    s32 count;
    u8 names[256][0x100];
    u8 pad10068[0x10168 - 0x10068];
    s32 cursor;
    s32 previous_cursor;
    u8 pad10170[0x1059C - 0x10170];
    s32 font_mode;
    f32 scale;
} S_00681D78;
extern void *func_00120D28(void *, const char *, s32);
extern s32 func_00120884(u8 *);
extern void func_0038E150(s32);
extern s32 func_0038E548(u8 *str, s32 len, f32 scale);
extern f32 D_00245C38;
__asm__(".extern D_00245C38, 16");

s32 func_L39_00681D78(S_00681D78 *self, s32 entry_count, char **strings)
{
    s32 i, last, cut;

    self->count = entry_count;
    if (entry_count > 256) {
        self->count = 256;
    }
    for (i = 0; i < self->count; i++) {
        if (strings[i] != 0) {
            func_00120D28(self->names[i], strings[i], 0x100);
            self->names[i][0xFF] = 0;
        } else {
            self->names[i][0] = 0;
        }
        last = func_00120884(self->names[i]);
        if (last != 0) {
            last--;
            while (self->names[i][last] == ' ') {
                last--;
            }
            self->names[i][last + 1] = 0;
        }
        if (self->clipping != 0) {
            func_0038E150(self->font_mode == 1);
            cut = func_00120884(self->names[i]);
            if (self->clip_width < func_0038E548(self->names[i], func_00120884(self->names[i]), self->scale) * (1.0f / D_00245C38)) {
                do {
                    self->names[i][cut - 1] = '.';
                    self->names[i][cut] = '.';
                    self->names[i][cut + 1] = '.';
                    self->names[i][cut + 2] = 0;
                    cut--;
                } while (self->clip_width < func_0038E548(self->names[i], func_00120884(self->names[i]), self->scale) * (1.0f / D_00245C38));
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
/*
 * mp_list_box_set_visible_rows: Class method of the list box widget class (vtable
 * D_L39_0047BA80): sets the number of visible rows (+0x1057C).
 */
void func_L39_00682018(void *self, s32 rows) {
    *(s32 *)((u8 *)self + 0x1057C) = rows;
}
/* localdecomp:end func_L39_00682018 */

/* localdecomp:start func_L39_00682028 */
/* Class method of the list box widget class (vtable D_L39_0047BA80, +0x88): moves the cursor to
   entry index. -1 means the first entry and -2 the last; a value past the list is ignored. Also
   syncs the previous-cursor copy (+0x1016C). The port calls it to pick a row. */
void func_L39_00682028(void *self, s32 index) {
    if (index == -1) {
        *(s32 *)((u8 *)self + 0x10168) = 0;
    } else if (index == -2) {
        *(s32 *)((u8 *)self + 0x10168) = *(s32 *)((u8 *)self + 0x64) - 1;
    } else if (index >= 0 && index <= *(s32 *)((u8 *)self + 0x64)) {
        *(s32 *)((u8 *)self + 0x10168) = index;
    }
    *(s32 *)((u8 *)self + 0x1016C) = *(s32 *)((u8 *)self + 0x10168);
}
/* localdecomp:end func_L39_00682028 */

/* localdecomp:start func_L39_00682098 */
/*
 * mp_list_box_call_text_element_f32: Class method of the list box widget class (vtable
 * D_L39_0047BA80): calls func_L39_00611CA0 on the text element when it exists. Returns its
 * result, or 0.
 */
extern s32 func_L39_00611CA0(s32);
s32 func_L39_00682098(u8 *self) {
    s32 text_id = *(s32 *)(self + 0x10178);
    if (text_id != -1) {
        return func_L39_00611CA0(text_id);
    }
    return 0;
}
/* localdecomp:end func_L39_00682098 */

/* localdecomp:start func_L39_006820D0 */
/*
 * mp_list_box_text_set_flags: Class method of the list box widget class (vtable
 * D_L39_0047BA80): sets flags (mask arg1, value arg2) on the text element with
 * gui_element_set_flags. Returns 0 when there is none.
 */
extern s32 func_L01_00516AA0(s32, s32, s32);

s32 func_L39_006820D0(void *self, s32 mask, s32 value) {
    if (*(s32 *)((u8 *)self + 0x10178) != -1) {
        return func_L01_00516AA0(*(s32 *)((u8 *)self + 0x10178), mask, value);
    }
    return 0;
}
/* localdecomp:end func_L39_006820D0 */

/* localdecomp:start func_L39_00682108 */
/*
 * mp_list_box_set_scale: Class method of the list box widget class (vtable D_L39_0047BA80):
 * stores the text scale (+0x105A0) and passes it on to the text element (func_L01_00516818).
 * Returns 0 when there is no text element.
 */
extern s32 func_L01_00516818(s32);

s32 func_L39_00682108(void *self, f32 scale) {
    s32 text_id = *(s32 *)((u8 *)self + 0x10178);

    if (text_id != -1) {
        *(f32 *)((u8 *)self + 0x105A0) = scale;
        return func_L01_00516818(text_id);
    }
    return 0;
}
/* localdecomp:end func_L39_00682108 */

/* localdecomp:start func_L39_00682148 */
/*
 * mp_list_box_text_call_s32x2: Class method of the list box widget class (vtable
 * D_L39_0047BA80): passes two values to the text element through func_L01_00518670. Returns 0
 * when there is none.
 */
extern s32 func_L01_00518670(s32, s32, s32);

s32 func_L39_00682148(void *self, s32 a, s32 b) {
    if (*(s32 *)((u8 *)self + 0x10178) != -1) {
        return func_L01_00518670(*(s32 *)((u8 *)self + 0x10178), a, b);
    }
    return 0;
}
/* localdecomp:end func_L39_00682148 */

/* localdecomp:start func_L39_00682180 */
/*
 * mp_list_box_text_call_f32x2: Class method of the list box widget class (vtable
 * D_L39_0047BA80): passes two floats to the text element through mp_gui_element_call_f32x2. The
 * comment explains why the float parameters exist.
 */
/* The callee takes (s32, f32, f32): func_00610CA8 saves $f12/$f13 on entry and passes them on, so
   this function has two float parameters that it hands through untouched (as func_L39_006818F8
   does with func_L01_00517538). They cost no instruction, but their copies fill the scheduler's
   slots, which is what lets -1 reuse the lui temp $v0. */
extern s32 func_L39_00610CA8(s32, f32, f32);

s32 func_L39_00682180(void *self, f32 x, f32 y) {
    s32 text_id;
    s32 result;

    text_id = *(s32 *)((u8 *)self + 0x10178);
    result = 0;
    if (text_id != -1) {
        result = func_L39_00610CA8(text_id, x, y);
    }
    return result;
}
/* localdecomp:end func_L39_00682180 */

/* localdecomp:start func_L39_006821C0 */
/*
 * mp_list_box_set_clip_width: Class method of the list box widget class (vtable
 * D_L39_0047BA80): sets the width (+0x4C) at which entries are clipped and turns clipping on
 * (+0x48 = 1).
 */
void func_L39_006821C0(void *self, f32 width) {
    *(f32 *)((u8 *)self + 0x4C) = width;
    *(s32 *)((u8 *)self + 0x48) = 1;
}
/* localdecomp:end func_L39_006821C0 */

/* localdecomp:start func_L39_006821D0 */
/*
 * mp_list_box_create_elements: Class method of the list box widget class (vtable
 * D_L39_0047BA80): creates its three GUI elements if they do not exist yet. The frame
 * (+0x10170) and the cursor bar (+0x10174, with a text from D_00247388) are made with ids from
 * func_L39_0067F1B0, set up, attached to the slot container D_0024736C and given flags 1 and 3.
 * The text element (+0x10178) is placed at the widget's position (+0x50, +0x54), sized (+0x58,
 * +0x5C) and attached to D_001DBC5C_sda.
 */
extern s32 func_L39_0067F1B0(void);
extern void func_003E5360(s32);
extern void func_003E8630(s32, s32);
extern s32 func_L01_00516C78(s32, s32, s32);
extern s32 func_L01_00516FD8(s32, u8 *);
extern void func_003EA778(s32);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 D_0024736C;
__asm__(".extern D_0024736C, 16");
extern u8 D_00247388;
__asm__(".extern D_00247388, 16");
extern s32 D_001DBC5C_sda;

void func_L39_006821D0(u8 *self)
{
    u8 *base = self + 0x10000;

    if (*(s32 *)(base + 0x170) == -1) {
        *(s32 *)(base + 0x170) = func_L39_0067F1B0();
        func_003E5360(*(s32 *)(base + 0x170));
        func_003E8630(D_0024736C, *(s32 *)(base + 0x170));
        func_L01_00516C78(*(s32 *)(base + 0x170), 1, 3);
    }
    if (*(s32 *)(base + 0x174) == -1) {
        *(s32 *)(base + 0x174) = func_L39_0067F1B0();
        func_003E5360(*(s32 *)(base + 0x174));
        func_L01_00516FD8(*(s32 *)(base + 0x174), &D_00247388);
        func_003E8630(D_0024736C, *(s32 *)(base + 0x174));
        func_L01_00516C78(*(s32 *)(base + 0x174), 1, 3);
    }
    if (*(s32 *)(base + 0x178) == -1) {
        *(s32 *)(base + 0x178) = func_L39_0067F1B0();
        func_003EA778(*(s32 *)(base + 0x178));
        func_L01_00516470(*(s32 *)(base + 0x178), *(f32 *)(self + 0x50), *(f32 *)(self + 0x54));
        func_L01_00517538(*(s32 *)(base + 0x178), *(f32 *)(self + 0x58), *(f32 *)(self + 0x5C));
        func_003E8630(D_001DBC5C_sda, *(s32 *)(base + 0x178));
    }
}
/* localdecomp:end func_L39_006821D0 */

/* localdecomp:start func_L39_006822E8 */
/*
 * mp_list_box_forget_elements: Class method of the list box widget class (vtable
 * D_L39_0047BA80): forgets the three elements (ids -1).
 */
void func_L39_006822E8(void *self)
{
    *(s32 *)((u8 *)self + 0x10170) = -1;
    *(s32 *)((u8 *)self + 0x10174) = -1;
    *(s32 *)((u8 *)self + 0x10178) = -1;
}
/* localdecomp:end func_L39_006822E8 */

/* localdecomp:start func_L39_00682308 */
/*
 * mp_list_box_update: Per-frame update of the list box widget class (vtable D_L39_0047BA80).
 * Keeps the cursor and the first visible entry (+0x10580) inside the list and the window (the
 * cursor always visible). With state 0 the elements are hidden. Otherwise the colour comes from
 * the state (2 grey 0x80808080, 3 gold 0x8066CCFF, 4 and 5 pulse 0x66D6EEFA, else gold). The
 * frame and cursor bar are hidden, and the text element gets the pointers to the visible rows
 * (+0x1017C), the number of rows shown, the highlighted row (only when active, with state 4 or
 * more) and its colour. An empty list shows its empty text (+0x10068) instead.
 */
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_003E7F20(s32, s32);
extern void func_L39_00611728(s32, void *, s16, s16, s32);
extern void func_L01_005170B8(s32, s32);

void func_L39_00682308(u8 *self) {
    u8 *tail = self + 0x10000;
    u8 *tail2;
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

    if (*(s32 *)(tail + 0x170) == -1) {
        return;
    }
    if (*(s32 *)(self + 0x64) - 1 < *(s32 *)(tail + 0x168)) {
        *(s32 *)(tail + 0x168) = *(s32 *)(self + 0x64) - 1;
    }
    if (*(s32 *)(self + 0x64) - *(s32 *)(tail + 0x57C) < *(s32 *)(tail + 0x580)) {
        *(s32 *)(tail + 0x580) = *(s32 *)(self + 0x64) - *(s32 *)(tail + 0x57C);
    }
    if (*(s32 *)(tail + 0x580) > *(s32 *)(tail + 0x168)) {
        *(s32 *)(tail + 0x580) = *(s32 *)(tail + 0x168);
    }
    if (*(s32 *)(tail + 0x580) < *(s32 *)(tail + 0x168) + (1 - *(s32 *)(tail + 0x57C))) {
        *(s32 *)(tail + 0x580) = *(s32 *)(tail + 0x168) + (1 - *(s32 *)(tail + 0x57C));
    }
    if (*(s32 *)(tail + 0x580) < 0) {
        *(s32 *)(tail + 0x580) = 0;
    }
    if (*(s32 *)(self + 4) == 0) {
        func_L01_00516AA0(*(s32 *)(tail + 0x170), 1, 0);
        func_L01_00516AA0(*(s32 *)(tail + 0x174), 1, 0);
        func_L01_00516AA0(*(s32 *)(tail + 0x178), 1, 0);
        return;
    }
    func_L01_00516AA0(*(s32 *)(tail + 0x170), 1, 1);
    func_L01_00516AA0(*(s32 *)(tail + 0x174), 1, 1);
    func_L01_00516AA0(*(s32 *)(tail + 0x178), 1, 1);
    state = *(s32 *)(self + 4);
    if (*(s32 *)(self + 4) == 2) {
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
    ((void (*)(void *, s32 *, s32 *))(*(s32 *)((u8 *)*(void **)(self + 0x60) + 0x30)))(self, &x, &y);
    tail2 = self + 0x10000;
    func_L01_00516AA0(*(s32 *)(tail2 + 0x170), 1, 0);
    func_L01_00516AA0(*(s32 *)(tail2 + 0x174), 1, 0);
    if (*(s32 *)(tail2 + 0x59C) != -1) {
        func_003E7F20(*(s32 *)(tail2 + 0x178), *(s32 *)(tail2 + 0x59C));
    }
    if (*(s32 *)(self + 0x64) == 0) {
        *(u8 **)(tail2 + 0x17C) = self + 0x10068;
        func_L39_00611728(*(s32 *)(tail2 + 0x178), self + 0x1017C, 1, -1, 0);
        func_L01_005170B8(*(s32 *)(tail2 + 0x178), color);
        return;
    }
    highlight_row = -1;
    highlight_colour = 0x80808080;
    row_colour = 0x80808080;
    rows_shown = 0;
    for (i = 0; i < *(s32 *)(self + 0x1057C); i++) {
        entry = *(s32 *)(self + 0x10580) + i;
        if (entry < *(s32 *)(self + 0x64)) {

            if (*(s32 *)(self + 4) == 1) {
                row_colour = 0x8066CCFF;
            } else if (*(s32 *)(self + 4) == 2) {
                row_colour = 0x80808080;
            } else if (*(u8 *)(self + 0x10584) == 1 && *(s32 *)(self + 4) >= 4 && entry == *(s32 *)(self + 0x10168)) {
                highlight_row = (s16)i;
                highlight_colour = 0x66D6EEFA;
            } else {
                row_colour = 0x8066CCFF;
            }
            rows_shown++;
            ((u8 **)(self + 0x1017C))[i] = self + (((*(s32 *)(self + 0x10580) + i) << 8) + 0x68);
        } else {
            ((u8 **)(self + 0x1017C))[i] = 0;
        }
    }
    func_L39_00611728(*(s32 *)(self + 0x10178), self + 0x1017C, rows_shown, highlight_row, highlight_colour);
    func_L01_005170B8(*(s32 *)(self + 0x10178), row_colour);
}
/* localdecomp:end func_L39_00682308 */

/* localdecomp:start func_L39_00682640 */
/*
 * mp_list_box_set_position: Class method of the list box widget class (vtable D_L39_0047BA80):
 * asks the widget's vtable (+0x30) for its position and then (+0x34) its size, and passes the
 * arguments on to the text element (func_L39_00611E50). Returns 1.
 */
extern s32 func_L39_00611E50(s32, s32, s32);

s32 func_L39_00682640(void *self, s32 x, s32 y) {
    s32 out_a;
    s32 out_b;

    ((void (*)(void *, s32, s32))(*(s32 *)((u8 *)*(void **)((u8 *)self + 0x60) + 0x30)))(self, x, y);
    ((void (*)(void *, s32 *, s32 *))(*(s32 *)((u8 *)*(void **)((u8 *)self + 0x60) + 0x34)))(self, &out_a, &out_b);
    if (*(s32 *)((u8 *)self + 0x10178) != -1) {
        func_L39_00611E50(*(s32 *)((u8 *)self + 0x10178), x, y);
    }
    return 1;
}
/* localdecomp:end func_L39_00682640 */

/* localdecomp:start func_L39_006826C0 */
/*
 * mp_list_box_set_text_style: Class method of the list box widget class (vtable
 * D_L39_0047BA80): calls the widget's vtable (+0x34) and passes arg2 on to the text element
 * (func_L39_00611D78). Returns 1.
 */
extern s32 func_L39_00611D78(s32, s32);


s32 func_L39_006826C0(void *self, s32 arg1, s32 style) {
    void *vtable = *(void **)((u8 *)self + 0x60);

    (*(FnVcall_006826C0 *)((u8 *)vtable + 0x34))(self, arg1, style);
    if (*(s32 *)((u8 *)self + 0x10178) != -1) {
        func_L39_00611D78(*(s32 *)((u8 *)self + 0x10178), style);
    }
    return 1;
}
/* localdecomp:end func_L39_006826C0 */

/* localdecomp:start func_L39_00682720 */
/*
 * mp_widget_call_vtable_6C: Calls the +0x6C method of the widget's vtable with two zero
 * arguments (a reset or default call).
 */
typedef struct S_682720_B S_682720_B;
typedef struct S_682720_A {
    char _p0[0x6C];
    void (*f6C)(S_682720_B *arg0, s32 arg1, s32 arg2);
} S_682720_A;
struct S_682720_B {
    char _p0[0x60];
    S_682720_A *vtable;
};

/* from rac4-decomp's func_L00_007131A8 */
void func_L39_00682720(S_682720_B *widget) {
    widget->vtable->f6C(widget, 0, 0);
}
/* localdecomp:end func_L39_00682720 */

/* localdecomp:start func_L39_00682748 */
/*
 * mp_list_box_get_count: Class method of the list box widget class (vtable D_L39_0047BA80):
 * returns the number of entries (+0x64).
 */
s32 func_L39_00682748(void *self) {
    return (*(s32 *)((u8 *)self + 0x64));
}
/* localdecomp:end func_L39_00682748 */

/* localdecomp:start func_L39_00682750 */
/*
 * mp_list_box_get_visible_rows: Class method of the list box widget class (vtable
 * D_L39_0047BA80): returns the number of visible rows (+0x1057C).
 */
s32 func_L39_00682750(void *self) {
    return (*(s32 *)((u8 *)self + 0x1057C));
}
/* localdecomp:end func_L39_00682750 */

/* localdecomp:start func_L39_00682760 */
/*
 * mp_list_box_get_cursor: Class method of the list box widget class (vtable D_L39_0047BA80):
 * returns the cursor entry index (+0x10168).
 */
s32 func_L39_00682760(void *self) {
    return (*(s32 *)((u8 *)self + 0x10168));
}
/* localdecomp:end func_L39_00682760 */

/* localdecomp:start func_L39_00682770 */
/*
 * mp_list_box_get_first_visible: Class method of the list box widget class (vtable
 * D_L39_0047BA80): returns the index of the first visible entry (+0x10580).
 */
s32 func_L39_00682770(void *self) {
    return (*(s32 *)((u8 *)self + 0x10580));
}
/* localdecomp:end func_L39_00682770 */

/* localdecomp:start func_L39_00682780 */
/*
 * mp_list_box_get_entry: Class method of the list box widget class (vtable D_L39_0047BA80):
 * returns the text of entry index, or 0 past the end.
 */
/* from rac4-decomp's func_L00_007142A8, renamed, constants adapted */
s32 func_L39_00682780(void *self, s32 index) {
    if (index < *(s32 *)((u8 *)self + 0x64)) {
        return (s32)((u8 *)self + ((index << 8) + 0x68));
    }
    return 0;
}
/* localdecomp:end func_L39_00682780 */

/* localdecomp:start func_L39_006827A8 */
/*
 * mp_list_box_get_selected_text: Class method of the list box widget class (vtable
 * D_L39_0047BA80): returns the text of the entry under the cursor.
 */
void *func_L39_006827A8(void *self) {
    return self + (((*(s32 *)((u8 *)self + 0x10168)) << 8) + 0x68);
}
/* localdecomp:end func_L39_006827A8 */

/* localdecomp:start func_L39_006827C8 */
/*
 * mp_list_box_cursor_changed: Class method of the list box widget class (vtable
 * D_L39_0047BA80): returns 1 when the cursor differs from the previous one (+0x1016C).
 */
s32 func_L39_006827C8(void *self) {
    return (*(s32 *)((u8 *)self + 0x10168)) != *(s32 *)((u8 *)self + 0x1016C);
}
/* localdecomp:end func_L39_006827C8 */

/* localdecomp:start func_L39_006827E8 */
/*
 * mp_list_box_is_active: Class method of the list box widget class (vtable D_L39_0047BA80):
 * returns the active flag (+0x10584).
 */
u8 func_L39_006827E8(void *self) {
    return (*(u8 *)((u8 *)self + 0x10584));
}
/* localdecomp:end func_L39_006827E8 */

/* localdecomp:start func_L39_006827F8 */
/*
 * mp_list_box_set_active: Class method of the list box widget class (vtable D_L39_0047BA80):
 * sets the active flag (+0x10584), unless the list is always active (+0x10585).
 */
/* from rac4-decomp's func_L00_00714320, renamed, constants adapted */
void func_L39_006827F8(u8 *self, s32 active)
{
    u8 *upper = (u8 *)((u32)self + 0x10000);
    if (!upper[0x585])
        upper[0x584] = active;
}
/* localdecomp:end func_L39_006827F8 */

/* localdecomp:start func_L39_00682818 */
/*
 * mp_list_box_set_always_active: Class method of the list box widget class (vtable
 * D_L39_0047BA80): sets the always-active flag (+0x10585) and, when turning it on, the active
 * flag too.
 */
/* from rac4-decomp's func_L00_00714340, renamed, constants adapted */
void func_L39_00682818(u8 *self, s32 flag)
{
    u8 *upper = (u8 *)((u32)self + 0x10000);
    upper[0x585] = flag;
    if (flag == 1)
        upper[0x584] = flag;
}
/* localdecomp:end func_L39_00682818 */

LINKER_REMNANT("asm/levels", func_L39_00682838);

/* localdecomp:start func_L39_00682840 */
/*
 * mp_spinner_init: Constructor of the number spinner widget class (vtable D_L39_0047BB78), a
 * number picker with a minimum, maximum and step. Runs the base constructor, sets the vtable,
 * clears three element ids (+0xA0 to +0xA8) and takes from the item description the first value
 * (+0x64; the last-shown value +0x68 is set to value + 1 so the first update redraws), the minimum
 * (+0x6C), the maximum (+0x70), the step (+0x74) and the text numbers for the values 0, 1 and 2
 * or more (+0xAC, +0xB0, +0xB4).
 */
extern S_00683550 *func_L39_0067EE40(void *, void *);
extern u8 D_L39_0047BB78[];

typedef struct {
    u8 pad0[0x60];
    void *vtable;
    s32 value;
    s32 shown_value;
    s32 minimum;
    s32 maximum;
    s32 step;
    u8 pad78[0xA0 - 0x78];
    s32 label_id;
    s32 label_shadow_id;
    s32 value_id;
    s32 text_for_zero;
    s32 text_for_one;
    s32 text_for_many;
} S_00682840;

typedef struct {
    u8 pad0[0x48];
    s32 value;
    s32 minimum;
    s32 maximum;
    s32 step;
    s32 text_for_zero;
    s32 text_for_one;
    s32 text_for_many;
} T_00682840;

S_00682840 *func_L39_00682840(S_00682840 *self, T_00682840 *item) {
    s32 first_value;

    func_L39_0067EE40(self, item);
    self->vtable = D_L39_0047BB78;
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
/*
 * mp_spinner_destroy: Destructor of the number spinner widget class (vtable D_L39_0047BB78):
 * sets the vtable and runs the base destructor.
 */
extern u8 D_L39_0047BB78[];
extern void func_L39_0067EEC8(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void func_L39_006828D0(void *widget, s32 flags)
{
    *(void **)((u8 *)widget + 96) = D_L39_0047BB78;
    func_L39_0067EEC8(widget, flags);
}
/* localdecomp:end func_L39_006828D0 */

/* localdecomp:start func_L39_006828F8 */
/*
 * mp_spinner_set_size: Class method of the number spinner widget class (vtable D_L39_0047BB78):
 * passes a size pair to each of its three elements through gui_element_set_size. Returns 1 if
 * any returned non-zero.
 */
extern s32 func_L01_00517538(s32, f32, f32);

s32 func_L39_006828F8(void *self, f32 width, f32 height) {
    s32 any = 0;
    s32 element_id;

    element_id = *(s32 *)((u8 *)self + 0xA0);
    if (element_id != -1) {
        any = func_L01_00517538(element_id, width, height);
    }
    element_id = *(s32 *)((u8 *)self + 0xA4);
    if (element_id != -1) {
        any |= func_L01_00517538(element_id, width, height);
    }
    element_id = *(s32 *)((u8 *)self + 0xA8);
    if (element_id != -1) {
        any |= func_L01_00517538(element_id, width, height);
    }
    return any != 0;
}
/* localdecomp:end func_L39_006828F8 */

/* localdecomp:start func_L39_00682990 */
/*
 * mp_spinner_set_all_elements_s32: Class method of the number spinner widget class (vtable
 * D_L39_0047BB78): calls func_003E7F20 with one value on each of its three elements. Returns 1
 * if any returned non-zero.
 */
extern s32 func_003E7F20(s32, s32);

s32 func_L39_00682990(void *self, s32 value) {
    s32 any;

    any = 0;
    if (*(s32 *)((u8 *)self + 0xA0) != -1) {
        any = func_003E7F20(*(s32 *)((u8 *)self + 0xA0), value);
    }
    if (*(s32 *)((u8 *)self + 0xA4) != -1) {
        any |= func_003E7F20(*(s32 *)((u8 *)self + 0xA4), value);
    }
    if (*(s32 *)((u8 *)self + 0xA8) != -1) {
        any |= func_003E7F20(*(s32 *)((u8 *)self + 0xA8), value);
    }
    return any != 0;
}
/* localdecomp:end func_L39_00682990 */

/* localdecomp:start func_L39_00682A20 */
/*
 * mp_spinner_input: Class method of the number spinner widget class (vtable D_L39_0047BB78):
 * handles a menu event. Events 4 (Right) and 7 (Cross) add the step to the value and wrap to
 * the minimum past the maximum. Event 3 (Left) subtracts it and wraps to the maximum. Each
 * change plays the move sound (3). Returns 1 when the event was used.
 */
s32 func_L39_00688340(s32, s32, s32);

s32 func_L39_00682A20(void *self, s32 event) {
    s32 used = 0;

    if (event == 4 || event == 7) {
        s32 next = *(s32 *)((u8 *)self + 0x64) + *(s32 *)((u8 *)self + 0x74);
        *(s32 *)((u8 *)self + 0x64) = next;
        if (*(s32 *)((u8 *)self + 0x70) < next) {
            *(s32 *)((u8 *)self + 0x64) = *(s32 *)((u8 *)self + 0x6C);
        }
    } else if (event == 3) {
        s32 next = *(s32 *)((u8 *)self + 0x64) - *(s32 *)((u8 *)self + 0x74);
        *(s32 *)((u8 *)self + 0x64) = next;
        if (next < *(s32 *)((u8 *)self + 0x6C)) {
            *(s32 *)((u8 *)self + 0x64) = *(s32 *)((u8 *)self + 0x70);
        }
    } else {
        goto done;
    }
    func_L39_00688340(3, 0, 0);
    used = 1;
done:
    return used;
}
/* localdecomp:end func_L39_00682A20 */

/* localdecomp:start func_L39_00682AB8 */
/*
 * mp_spinner_set_value: Class method of the number spinner widget class (vtable
 * D_L39_0047BB78): sets the value, clamped to the minimum and maximum.
 */
void func_L39_00682AB8(void *self, s32 value) {
    s32 limit = *(s32 *)((u8 *)self + 0x70);

    if (limit < value) {
        *(s32 *)((u8 *)self + 0x64) = limit;
        return;
    }
    limit = *(s32 *)((u8 *)self + 0x6C);
    if (value < limit) {
        *(s32 *)((u8 *)self + 0x64) = limit;
        return;
    }
    *(s32 *)((u8 *)self + 0x64) = value;
}
/* localdecomp:end func_L39_00682AB8 */

/* localdecomp:start func_L39_00682AE8 */
/*
 * mp_spinner_set_flags: Class method of the number spinner widget class (vtable
 * D_L39_0047BB78): sets flags (mask arg1, value arg2) on each of its three elements with
 * gui_element_set_flags. Returns 1 if any returned non-zero.
 */
extern s32 func_L01_00516AA0(s32, s32, s32);

s32 func_L39_00682AE8(void *self, s32 mask, s32 value) {
    s32 any = 0;
    s32 element_id;

    element_id = *(s32 *)((u8 *)self + 0xA0);
    if (element_id != -1) {
        any = func_L01_00516AA0(element_id, mask, value);
    }
    element_id = *(s32 *)((u8 *)self + 0xA4);
    if (element_id != -1) {
        any |= func_L01_00516AA0(element_id, mask, value);
    }
    element_id = *(s32 *)((u8 *)self + 0xA8);
    if (element_id != -1) {
        any |= func_L01_00516AA0(element_id, mask, value);
    }
    return any != 0;
}
/* localdecomp:end func_L39_00682AE8 */
