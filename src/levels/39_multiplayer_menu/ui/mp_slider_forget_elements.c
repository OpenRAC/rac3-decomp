#include "common.h"
#include "names/levels/level_39.h"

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
extern void mp_widget_destroy(u8 *, s32);
s32 level_sound_play_now(s32, s32, s32);
extern MpButtonWidget *mp_menu_widget_init(void *, void *);

/* localdecomp:start func_L39_00683180 */
/*
 * mp_slider_forget_elements: Class method of the slider widget class (vtable `mp_slider_vtable`:
 * minimum +0x78, maximum +0x7C, value +0x80, step +0x84): forgets the five elements (ids -1).
 */
typedef struct MpSliderElements {
    u8 pad0[0x64];
    s32 f64;
    s32 f68;
    s32 track_id;
    s32 thumb_id;
    s32 thumb_highlight_id;
} MpSliderElements;

void mp_slider_forget_elements(MpSliderElements *self) {
    self->track_id = -1;
    self->thumb_id = -1;
    self->thumb_highlight_id = -1;
    self->f64 = -1;
    self->f68 = -1;
}
/* localdecomp:end func_L39_00683180 */

/* localdecomp:start func_L39_006831A0 */
/*
 * mp_slider_input: Class method of the slider widget class (vtable `mp_slider_vtable`: minimum
 * +0x78, maximum +0x7C, value +0x80, step +0x84): handles a menu event. Right (4) or Cross (7)
 * adds the step to the value, Left (3) subtracts it, each with the move sound (3). The value is
 * then clamped to the minimum and maximum. Returns 1 when the event was used.
 */
s32 level_sound_play_now(s32, s32, s32);

s32 mp_slider_input(void *self, s32 event) {
    s32 used = 0;
    s32 value;

    if (event == 4 || event == 7) {
        used = 1;
        *(s32 *)((u8 *)self + 0x80) += *(s32 *)((u8 *)self + 0x84);
        level_sound_play_now(3, 0, 0);
    } else if (event == 3) {
        used = 1;
        *(s32 *)((u8 *)self + 0x80) -= *(s32 *)((u8 *)self + 0x84);
        level_sound_play_now(3, 0, 0);
    }
    value = *(s32 *)((u8 *)self + 0x80);
    if (*(s32 *)((u8 *)self + 0x7C) < value) {
        *(s32 *)((u8 *)self + 0x80) = *(s32 *)((u8 *)self + 0x7C);
    } else if (value < *(s32 *)((u8 *)self + 0x78)) {
        *(s32 *)((u8 *)self + 0x80) = *(s32 *)((u8 *)self + 0x78);
    }
    return used;
}
/* localdecomp:end func_L39_006831A0 */
