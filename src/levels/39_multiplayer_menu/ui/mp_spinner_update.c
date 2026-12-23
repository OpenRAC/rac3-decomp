#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_spinner_update.h"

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

/* declared by functions of L39_00681758.c, which this file was cut from */
extern s32 gui_element_set_flags(s32, s32, s32);

/* localdecomp:start func_L39_00682D00 */
/*
 * mp_spinner_update: Per-frame update of the number spinner widget class (vtable
 * `mp_spinner_vtable`). With state 0 the three elements are hidden. Otherwise the colour comes from
 * the state (2 grey, 3 gold, 4 and 5 pulsing, else gold). The label (the widget's name text at
 * +0x14) is placed at the widget position and the second text just right of it. The value text
 * is rebuilt only when the value changed: value 0, 1 and 2 or more use the text numbers at
 * +0xAC, +0xB0 and +0xB4 when they are set (for example Off and On words), anything else prints
 * the number through the format string `mp_spinner_value_format`. It sits at the widget position plus the
 * value offset (+0x58).
 */
typedef struct MpSpinnerDisplay MpSpinnerDisplay;
typedef struct {
    u8 pad0[0x30];
    void (*f30)(MpSpinnerDisplay *, f32 *, f32 *);
} MpSpinnerDisplayVtable;
struct MpSpinnerDisplay {
    u8 pad0[0x4];
    s32 state;
    u8 pad8[0xC];
    u8 label[0x44];
    f32 value_offset;
    u8 pad5C[0x4];
    MpSpinnerDisplayVtable *vtable;
    s32 value;
    s32 shown_value;
    u8 pad6C[0xC];
    char value_text[0x28];
    s32 label_id;
    s32 label_shadow_id;
    s32 value_id;
    s32 text_for_zero;
    s32 text_for_one;
    s32 text_for_many;
};
extern char mp_spinner_value_format[];
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern void gui_element_get_rect_mp(s32);
extern char *text_get(s32);
extern void mp_sprintf(char *, char *, s32);

void mp_spinner_update(MpSpinnerDisplay *self) {
    f32 label_rect[4];
    f32 x;
    f32 y;
    s32 color;

    if (self->label_id == -1) {
        return;
    }
    if (self->state == 0) {
        gui_element_set_flags(self->label_id, 1, 0);
        gui_element_set_flags(self->label_shadow_id, 1, 0);
        gui_element_set_flags(self->value_id, 1, 0);
        return;
    }
    gui_element_set_flags(self->label_id, 1, 1);
    gui_element_set_flags(self->label_shadow_id, 1, 1);
    gui_element_set_flags(self->value_id, 1, 1);
    if (self->state == 2) {
        color = 0x80808080;
    } else if (self->state == 3) {
        color = 0x8066CCFF;
    } else if (self->state == 4) {
        color = 0x66D6EEFA;
    } else if (self->state == 5) {
        color = 0x66D6EEFA;
    } else {
        color = 0x8066CCFF;
    }
    self->vtable->f30(self, &x, &y);
    if (self->label[0] != 0) {
        gui_element_set_text(self->label_id, (s32)self->label);
        gui_element_set_position(self->label_id, x, y);
        gui_element_set_colour(self->label_id, color);
        ((s32 (*)(s32, f32 *))gui_element_get_rect_mp)(self->label_id, label_rect);
        x = label_rect[2] + 0.005f;
        gui_element_set_position(self->label_shadow_id, x, y);
        gui_element_set_colour(self->label_shadow_id, color);
    }
    self->vtable->f30(self, &x, &y);
    if (self->value != self->shown_value) {
        if (self->value == 0 && self->text_for_zero >= 0) {
            mp_sprintf(self->value_text, text_get(self->text_for_zero), self->value);
        } else if (self->value == 1 && self->text_for_one >= 0) {
            mp_sprintf(self->value_text, text_get(self->text_for_one), self->value);
        } else if (self->value >= 2 && self->text_for_many >= 0) {
            mp_sprintf(self->value_text, text_get(self->text_for_many), self->value);
        } else {
            mp_sprintf(self->value_text, mp_spinner_value_format, self->value);
        }
        gui_element_set_text(self->value_id, (s32)self->value_text);
        self->shown_value = self->value;
    }
    gui_element_set_position(self->value_id, x + self->value_offset, y);
    gui_element_set_colour(self->value_id, color);
}
/* localdecomp:end func_L39_00682D00 */
