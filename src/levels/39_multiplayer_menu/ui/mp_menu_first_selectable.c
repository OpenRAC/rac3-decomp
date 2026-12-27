#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_0068A8F8.c, which this file was cut from */
s32 mp_menu_fix_highlight();

/* localdecomp:start func_L39_0068B178 */
typedef struct S_68B178_B {
    char _p0[0x4];
    s32 state;
} S_68B178_B;
typedef struct S_68B178_A {
    char _p0[0x10C];
    s32 widget_count;
    S_68B178_B *widgets[1];
} S_68B178_A;

/*
 * From rac4-decomp's func_L00_0071B768 Returns the index of the first widget of the menu whose
 * state is 3 or more (selectable), or -1.
 */
s32 mp_menu_first_selectable(S_68B178_A *menu) {
    s32 found = -1;
    s32 i;
    for (i = 0; i < menu->widget_count; i++) {
        if (menu->widgets[i]->state >= 3) {
            found = i;
            break;
        }
    }
    return found;
}
/* localdecomp:end func_L39_0068B178 */

/* localdecomp:start func_L39_0068B1E0 */
typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ s32 state;
} E_0068B1E0;
typedef struct {
    /* 0x000 */ u8 pad0[0x10C];
    /* 0x10C */ s32 count;
    /* 0x110 */ E_0068B1E0 *items[1];
} L_0068B1E0;

/*
 * Returns the next widget that can be selected, going around at the end, or -1. Returns the index
 * of the next selectable widget (state 3 or more) after start, wrapping around the list; start of
 * -1 means the highlighted widget. Returns -1 if there is none.
 */
s32 mp_menu_next_selectable(L_0068B1E0 *menu, s32 start) {
    s32 found = -1;
    s32 i;
    s32 index;
    s32 count;
    if (start == -1) start = menu->items[96];
    for (i = 0; i < menu->count; i++) {
        count = menu->count;
        index = (start + 1 + i) % count;
        if (menu->items[index]->state >= 3) { found = index; break; }
    }
    return found;
}
/* localdecomp:end func_L39_0068B1E0 */

/* localdecomp:start func_L39_0068B260 */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 state;
} S_0068B260_E;
typedef struct { u8 pad[0x10C]; s32 widget_count; S_0068B260_E *widgets[(0x290 - 0x110) / 4]; s32 highlighted; } MpMenu;
/*
 * Returns the last widget before this one that can be selected, going around at the start, or -1.
 * Returns the index of the previous selectable widget (state 3 or more) before arg1, wrapping
 * around; arg1 of -1 means the highlighted widget (or the first one if none).
 */
s32 mp_menu_prev_selectable(MpMenu *menu, s32 start) {
    s32 found = -1;
    s32 i;
    if (start == -1) {
        start = menu->highlighted;
    }
    if (start == -1) {
        start = 0;
    }
    for (i = 0; i < menu->widget_count; i++) {
        s32 index = (start - 1 - i + menu->widget_count) % menu->widget_count;
        if (menu->widgets[index]->state >= 3) {
            found = index;
            break;
        }
    }
    return found;
}
/* localdecomp:end func_L39_0068B260 */

/* localdecomp:start func_L39_0068B2F8 */
typedef struct MpMenuWidget MpMenuWidget;
typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ void (*message)(MpMenuWidget *, s32, s32);
} MpMenuWidgetVtable;
struct MpMenuWidget {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ s32 state;
    /* 0x08 */ u8 pad8[0x58];
    /* 0x60 */ MpMenuWidgetVtable *vt;
};
typedef struct {
    /* 0x000 */ u8 pad0[0x110];
    /* 0x110 */ MpMenuWidget *items[1];
} L_0068B2F8;
extern void func_L01_0041BE20(s32);

/*
 * Moves the light from the old widget to the widget at `index`, and tells both. Moves a menu's
 * highlight to widget sel (-1 for none).
 */
s32 mp_menu_select_item(L_0068B2F8 *menu, s32 index, s32 message_arg) {
    s32 old_index = menu->items[96];
    MpMenuWidget *widget;

    if (old_index >= 0) {
        widget = menu->items[old_index];
        if (widget->state >= 3) {
            widget->vt->message(widget, 3, 0);
        }
    }
    menu->items[96] = index;
    if (index >= 0) {
        widget = menu->items[index];
        if (widget->state >= 3) {
            widget->vt->message(widget, 4, message_arg);
        } else {
            *(s32 *)&menu->items[96] = -1;
        }
    }
    func_L01_0041BE20(1);
    return old_index;
}
/* localdecomp:end func_L39_0068B2F8 */

/* localdecomp:start func_L39_0068B3C0 */
typedef struct {
    s32 pad0;
    s32 state;
} S1_68B3C0;
typedef struct {
    u8 pad0[0x110];
    S1_68B3C0 *widgets[(0x290 - 0x110) / 4];
    s32 highlighted;
} S0_68B3C0;
s32 mp_menu_next_selectable();
s32 mp_menu_select_item();

/*
 * From rac4-decomp's func_L00_0071B9B0 Keeps a menu's highlight valid: with no highlight it picks
 * the first selectable widget, and when the highlighted widget is no longer selectable (state
 * below 3) it moves to the next one. A widget that is at state 3 is sent message 4 again.
 */
s32 mp_menu_fix_highlight(S0_68B3C0 *menu) {
    s32 old_index;
    s32 state;
    s32 index;
    old_index = menu->highlighted;
    if (old_index == -1) {
        index = mp_menu_first_selectable((S_68B178_A *)menu);
        goto block_4;
    }
    state = menu->widgets[old_index]->state;
    if (state < 3) {
        index = mp_menu_next_selectable(menu, -1);
block_4:
        mp_menu_select_item(menu, index, 0);
        return old_index;
    }
    if (state < 4) mp_menu_select_item(menu, old_index, 0);
    return old_index;
}
/* localdecomp:end func_L39_0068B3C0 */
