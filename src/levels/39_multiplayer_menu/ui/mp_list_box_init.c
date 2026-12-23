#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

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
typedef struct MpMenuManager {
    u8 pad[0x110];
    u8 *arr[1];
} MpMenuManager;

/* localdecomp:start func_L39_00681758 */
/*
 * mp_list_box_init: Constructor of the list box widget class (vtable `mp_list_box_vtable`), a
 * scrolling list of up to 256 text entries (0x100 bytes each, from +0x68, count at +0x64). Runs
 * the base constructor (`mp_menu_widget_init`), sets the vtable, clears the three element ids
 * (+0x10170 frame, +0x10174 cursor bar, +0x10178 text) and copies the entries, the empty-list
 * text (+0x10068), the number of visible rows (+0x1057C), the first cursor (+0x10168), the
 * first visible entry (+0x10580) and the font mode (+0x1059C) from the item description. A
 * positive width in the item turns on clipping (+0x48 = 1, width at +0x4C). The scale
 * (+0x105A0) starts at 1.0.
 */
extern u8 mp_list_box_vtable[];
extern MpButtonWidget *mp_menu_widget_init(void *, void *);
extern void mp_strncpy(s32, s32, s32);

typedef struct {
    u8 pad0[0x48];
    s32 entry_count;
    s32 *entries;
    s32 empty_text;
    s32 visible_rows;
    s32 cursor;
    s32 first_visible;
    s32 font_mode;
    f32 clip_width;
} MpListBoxDesc;

void *mp_list_box_init(u8 *self, MpListBoxDesc *item) {
    s32 i;

    mp_menu_widget_init(self, item);
    *(void **)(self + 0x60) = mp_list_box_vtable;
    *(s32 *)(self + 0x10170) = -1;
    *(s32 *)(self + 0x10174) = -1;
    *(s32 *)(self + 0x10178) = -1;
    *(s32 *)(self + 0x64) = item->entry_count;
    if (item->clip_width > 0.0f) {
        *(s32 *)(self + 0x48) = 1;
    }
    *(f32 *)(self + 0x4C) = item->clip_width;
    *(f32 *)(self + 0x105A0) = 1.0f;
    if (*(s32 *)(self + 0x64) > 0x100) {
        *(s32 *)(self + 0x64) = 0x100;
    }
    for (i = 0; i < *(s32 *)(self + 0x64); i++) {
        if (item->entries[i] != 0) {
            mp_strncpy((s32)(self + 0x68 + i * 0x100), item->entries[i], 0x100);
            self[0x68 + i * 0x100 + 0xFF] = 0;
        } else {
            self[0x68 + i * 0x100] = 0;
        }
    }
    if (item->empty_text != 0) {
        mp_strncpy((s32)(self + 0x10068), item->empty_text, 0x100);
    } else {
        self[0x10068] = 0;
    }
    *(s32 *)(self + 0x1057C) = item->visible_rows;
    *(s32 *)(self + 0x10168) = item->cursor;
    *(s32 *)(self + 0x10580) = item->first_visible;
    self[0x10584] = 0;
    self[0x10585] = 0;
    *(s32 *)(self + 0x1059C) = item->font_mode;
    return self;
}
/* localdecomp:end func_L39_00681758 */
