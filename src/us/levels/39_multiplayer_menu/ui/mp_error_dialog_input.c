#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/ui_types.h"

typedef struct MpDialogWidget MpDialogWidget;
extern void mp_menu_select_item_us(MpErrorDialogWidgets *, s32, s32);

/* localdecomp:start func_L39_0069E3E8 */

typedef struct {
    u8 pad0[0x290];
    s32 state;
    u8 pad294[0x14];
    s32 result;
    s32 button_count;
    u8 pad2B0[0x14];
    s32 element_id;
    u8 pad2C8[0x4];
    u8 monitor_card;
} S_006A0BF8_self;

extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 mp_menu_next_selectable(void *, s32);
extern s32 mp_menu_input(void *, s32);
extern s32 mp_first_card_type_us[];
extern struct MpMenuManager *D_L39_00247A74_0069E3E8;

/* Menu helper: positions and scales a widget by the current selection mode (f290), handles input
 * codes 1-4 and 7 (selecting or going back) and returns 1 when it handled the input, else 0. */
s32 mp_error_dialog_input_us(S_006A0BF8_self *self, s32 event)
{
    s32 ok;
    s32 sel;

    switch (self->state) {
    case 6:
        gui_element_set_position(self->element_id, 0.36f, 0.6f);
        gui_element_set_size(self->element_id, 0.16f, 0.05f);
        break;
    case 2:
        gui_element_set_position(self->element_id, 0.4f, 0.6f);
        break;
    case 4:
        gui_element_set_position(self->element_id, 0.5f, 0.6f);
        break;
    case 3:
    case 5:
    case 7:
        gui_element_set_position(self->element_id, 0.6f, 0.6f);
        gui_element_set_size(self->element_id, 0.25f, 0.05f);
        break;
    }
    if (event >= 1 && event <= 4) {
        if (event == 3 || event == 4) {
            mp_menu_select_item_us((MpErrorDialogWidgets *)self, mp_menu_next_selectable(self, -1), event);
        }
        return 1;
    }
    if (mp_menu_input(self, event) == 1) {
        return 1;
    }
    if (self->monitor_card != 0 && mp_first_card_type_us[0] != 2) {
        self->result = 0x40;
        D_L39_00247A74_0069E3E8->goto_id = 0x2C;
        return 1;
    }
    if (event == 7) {
        ok = 0;
        sel = self->state;
        if (sel == 2) {
            self->result = 1;
            ok = 1;
        } else if (sel == 3) {
            self->result = 2;
            ok = 1;
        } else if (sel == 4) {
            self->result = 4;
            ok = 1;
        } else if (sel == 5) {
            self->result = 8;
            ok = 1;
        } else if (sel == 6) {
            self->result = 0x10;
            ok = 1;
        } else if (sel == 7) {
            self->result = 0x20;
            ok = 1;
        }
        if (ok == 1) {
            D_L39_00247A74_0069E3E8->goto_id = 0x2C;
            return 1;
        }
        return 0;
    }
    if (event == 5 && self->button_count >= 2) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_0069E3E8 */
