#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006A0BF8 (src/levels/39_multiplayer_menu/L39_006A0BF8.c) */
typedef struct MpDialogWidget MpDialogWidget;
typedef struct {
    u8 pad0[0x1C];
    void (*f1C)(MpDialogWidget *, s32, s32);
    u8 pad20[4];
    void (*f24)(MpDialogWidget *, void *);
} MpDialogWidgetMethods;
struct MpDialogWidget {
    u8 pad0[0x60];
    MpDialogWidgetMethods *vt;
};
typedef struct {
    u8 pad0[4];
    s32 state;
} MpDialogElement;
typedef struct {
    u8 pad0[0x110];
    MpDialogWidget *w110;
    MpDialogWidget *w114;
    u8 pad118[4];
    MpDialogElement *t11C;
    u8 pad120[4];
    MpDialogElement *t124;
    MpDialogElement *t128;
} MpErrorDialogWidgets;
extern void mp_menu_select_item_us(MpErrorDialogWidgets *, s32, s32);

/* localdecomp:start func_L39_0069E3E8 */
typedef struct {
    u8 pad0[0x284];
    s32 f284;
} S_006A0BF8_g;

typedef struct {
    u8 pad0[0x290];
    s32 f290;
    u8 pad294[0x14];
    s32 f2A8;
    s32 f2AC;
    u8 pad2B0[0x14];
    s32 f2C4;
    u8 pad2C8[0x4];
    u8 f2CC;
} S_006A0BF8_self;

extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 mp_menu_next_selectable(void *, s32);
extern s32 mp_menu_input(void *, s32);
extern s32 mp_first_card_type_us[];
extern S_006A0BF8_g *D_L39_00247A74_0069E3E8;

/* Menu helper: positions and scales a widget by the current selection mode (f290), handles input
 * codes 1-4 and 7 (selecting or going back) and returns 1 when it handled the input, else 0. */
s32 mp_error_dialog_input_us(S_006A0BF8_self *self, s32 arg1)
{
    s32 ok;
    s32 sel;

    switch (self->f290) {
    case 6:
        gui_element_set_position(self->f2C4, 0.36f, 0.6f);
        gui_element_set_size(self->f2C4, 0.16f, 0.05f);
        break;
    case 2:
        gui_element_set_position(self->f2C4, 0.4f, 0.6f);
        break;
    case 4:
        gui_element_set_position(self->f2C4, 0.5f, 0.6f);
        break;
    case 3:
    case 5:
    case 7:
        gui_element_set_position(self->f2C4, 0.6f, 0.6f);
        gui_element_set_size(self->f2C4, 0.25f, 0.05f);
        break;
    }
    if (arg1 >= 1 && arg1 <= 4) {
        if (arg1 == 3 || arg1 == 4) {
            mp_menu_select_item_us((MpErrorDialogWidgets *)self, mp_menu_next_selectable(self, -1), arg1);
        }
        return 1;
    }
    if (mp_menu_input(self, arg1) == 1) {
        return 1;
    }
    if (self->f2CC != 0 && mp_first_card_type_us[0] != 2) {
        self->f2A8 = 0x40;
        D_L39_00247A74_0069E3E8->f284 = 0x2C;
        return 1;
    }
    if (arg1 == 7) {
        ok = 0;
        sel = self->f290;
        if (sel == 2) {
            self->f2A8 = 1;
            ok = 1;
        } else if (sel == 3) {
            self->f2A8 = 2;
            ok = 1;
        } else if (sel == 4) {
            self->f2A8 = 4;
            ok = 1;
        } else if (sel == 5) {
            self->f2A8 = 8;
            ok = 1;
        } else if (sel == 6) {
            self->f2A8 = 0x10;
            ok = 1;
        } else if (sel == 7) {
            self->f2A8 = 0x20;
            ok = 1;
        }
        if (ok == 1) {
            D_L39_00247A74_0069E3E8->f284 = 0x2C;
            return 1;
        }
        return 0;
    }
    if (arg1 == 5 && self->f2AC >= 2) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_0069E3E8 */
