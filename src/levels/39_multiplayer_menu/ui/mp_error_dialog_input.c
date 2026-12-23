#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* declared by functions of L39_006A0AC0.c, which this file was cut from */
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
extern void mp_menu_select_item(MpErrorDialogWidgets *, s32, s32);

/* localdecomp:start func_L39_006A0BF8 */
typedef struct {
    u8 pad0[0x284];
    s32 nextScreen;
} ErrorDialogMenuStack;

typedef struct {
    u8 pad0[0x290];
    s32 focus;
    u8 pad294[0x14];
    s32 result;
    s32 buttonCount;
    u8 pad2B0[0x14];
    s32 highlight;
    u8 pad2C8[0x4];
    u8 monitorCard;
} ErrorDialogScreen;

extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 mp_menu_next_selectable(void *, s32);
extern s32 mp_menu_input(void *, s32);
extern s32 mp_first_card_type[];
extern ErrorDialogMenuStack *mp_menu_manager;

/* mp_error_dialog_input: (screen, event) Track the focused button. Store its bit on
 * confirmation or 0x40 if the monitored memory card stops being ready. Return 1 for a handled
 * event, 0 otherwise. */
s32 mp_error_dialog_input(ErrorDialogScreen *screen, s32 event)
{
    s32 accepted;
    s32 focus;

    switch (screen->focus) {
    case 6:
        gui_element_set_position(screen->highlight, 0.36f, 0.6f);
        gui_element_set_size(screen->highlight, 0.16f, 0.05f);
        break;
    case 2:
        gui_element_set_position(screen->highlight, 0.4f, 0.6f);
        break;
    case 4:
        gui_element_set_position(screen->highlight, 0.5f, 0.6f);
        break;
    case 3:
    case 5:
    case 7:
        gui_element_set_position(screen->highlight, 0.6f, 0.6f);
        gui_element_set_size(screen->highlight, 0.25f, 0.05f);
        break;
    }
    if (event >= 1 && event <= 4) {
        if (event == 3 || event == 4) {
            mp_menu_select_item((MpErrorDialogWidgets *)screen, mp_menu_next_selectable(screen, -1), event);
        }
        return 1;
    }
    if (mp_menu_input(screen, event) == 1) {
        return 1;
    }
    if (screen->monitorCard != 0 && mp_first_card_type[0] != 2) {
        screen->result = 0x40;
        mp_menu_manager->nextScreen = 0x2C;
        return 1;
    }
    /* Buttons 2 through 7 map to the low six result bits. */
    if (event == 7) {
        accepted = 0;
        focus = screen->focus;
        if (focus == 2) {
            screen->result = 1;
            accepted = 1;
        } else if (focus == 3) {
            screen->result = 2;
            accepted = 1;
        } else if (focus == 4) {
            screen->result = 4;
            accepted = 1;
        } else if (focus == 5) {
            screen->result = 8;
            accepted = 1;
        } else if (focus == 6) {
            screen->result = 0x10;
            accepted = 1;
        } else if (focus == 7) {
            screen->result = 0x20;
            accepted = 1;
        }
        if (accepted == 1) {
            mp_menu_manager->nextScreen = 0x2C;
            return 1;
        }
        return 0;
    }
    if (event == 5 && screen->buttonCount >= 2) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_006A0BF8 */
