#include "common.h"
#include "version.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);


typedef void (*Fn_00686768)(void *);

/* declared by functions of L39_00681758.c, which this file was cut from */
s32 level_sound_play_now(s32, s32, s32);

/* localdecomp:start func_L39_00683180 */
/* Forgets the GUI elements of the widget, so that they are made again. */
void mp_slider_forget_elements(struct MpSlider *self) {
    self->track_id = -1;
    self->thumb_id = -1;
    self->thumb_highlight_id = -1;
    self->label_id = -1;
    self->value_id = -1;
}
/* localdecomp:end func_L39_00683180 */

/* localdecomp:start func_L39_006831A0 */
s32 level_sound_play_now(s32, s32, s32);

/*
 * Input of a slider: moves its value by one step, within its limits. Returns 1 if the event was
 * used. Handles a menu event.
 */
s32 mp_slider_input(struct MpSlider *self, s32 event) {
    s32 used = 0;
    s32 value;

    if (event == 4 || event == 7 ASIA_ONLY(|| event == 6)) {
        used = 1;
        self->value += self->step;
        level_sound_play_now(3, 0, 0);
    } else if (event == 3) {
        used = 1;
        self->value -= self->step;
        level_sound_play_now(3, 0, 0);
    }
    value = self->value;
    if (self->maximum < value) {
        self->value = self->maximum;
    } else if (value < self->minimum) {
        self->value = self->minimum;
    }
    return used;
}
/* localdecomp:end func_L39_006831A0 */
