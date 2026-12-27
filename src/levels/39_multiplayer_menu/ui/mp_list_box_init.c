#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);



typedef void (*Fn_00686768)(void *);

/* localdecomp:start func_L39_00681758 */
/*
 * Constructor of the list box widget class (vtable `mp_list_box_vtable`), a scrolling list of up
 * to 256 text entries (0x100 bytes each, from +0x68, count).
 */
extern u8 mp_list_box_vtable[];
extern struct MpWidget *mp_menu_widget_init(void *, void *);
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

/*
 * Initializes the widget from its item. Its GUI elements are made later. The scale starts at 1.0.
 */
struct MpListBox *mp_list_box_init(struct MpListBox *self, MpListBoxDesc *item) {
    s32 i;

    mp_menu_widget_init(self, item);
    self->vtable = mp_list_box_vtable;
    self->label_id = -1;
    self->label_shadow_id = -1;
    self->text_id = -1;
    self->count = item->entry_count;
    if (item->clip_width > 0.0f) {
        self->clipping = 1;
    }
    self->clip_width = item->clip_width;
    self->scale = 1.0f;
    if (self->count > 0x100) {
        self->count = 0x100;
    }
    for (i = 0; i < self->count; i++) {
        if (item->entries[i] != 0) {
            mp_strncpy((s32)self->names[i], item->entries[i], 0x100);
            self->names[i][0xFF] = 0;
        } else {
            self->names[i][0] = 0;
        }
    }
    if (item->empty_text != 0) {
        mp_strncpy((s32)self->empty_text, item->empty_text, 0x100);
    } else {
        self->empty_text[0] = 0;
    }
    self->visible_rows = item->visible_rows;
    self->cursor = item->cursor;
    self->first_visible = item->first_visible;
    self->unk_10584 = 0;
    self->selects_on_enter = 0;
    self->font_mode = item->font_mode;
    return self;
}
/* localdecomp:end func_L39_00681758 */
