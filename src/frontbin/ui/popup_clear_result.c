#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/popup_clear_result.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 popup_update_input(void);
extern s32 popup_get_result(void);
extern s32 popup_open();
extern void popup_set_buttons();
extern void popup_reset(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B96C8 */
extern s32 popup_result;
/* Clears the popup's result. */
void popup_clear_result(void) {
    popup_result = 0;
}
/* localdecomp:end func_003B96C8 */

/* localdecomp:start func_003B96D0 */
extern s32 popup_result;
/* Returns the popup's result: 0 none yet, 1 confirmed, 2 canceled. */
s32 popup_get_result(void) {
    return popup_result;
}
/* localdecomp:end func_003B96D0 */

/* localdecomp:start func_003B96D8 */
extern s32 popup_confirm_buttons;
extern s32 popup_cancel_buttons;
/* Sets the popup's button masks. A confirm mask of 0xFFFF keeps the default, Cross (0x40). The
   cancel mask is always the second argument, so passing 0xFFFF there lets any other button
   cancel. */
void popup_set_buttons(s32 confirm_mask, s32 cancel_mask) {
    popup_confirm_buttons = 0x40;
    popup_cancel_buttons = 0x10;
    if (confirm_mask != 0xFFFF) {
        popup_confirm_buttons = confirm_mask;
    }
    popup_cancel_buttons = cancel_mask;
}
/* localdecomp:end func_003B96D8 */

/* localdecomp:start func_003B9700 */
extern void popup_clear_result(void);
extern void popup_set_buttons(s32, s32);
extern void popup_set_extent(s32, s32);
extern s32 popup_closed;
extern s32 popup_kind;
extern s32 popup_left_label;
extern s32 popup_right_label;
extern s32 D_001D8BCC;
extern s8 prompt_draw_flag;
/* Opens a popup of the given kind (0 has confirm and cancel, 1 only confirm) with optional left
   label, right label and body text (0 gives the default). Returns 0 if a popup is already open. */
s32 popup_open(s32 kind, s32 left_label, s32 right_label, s32 body, s32 flag) {
    if (popup_closed != 1) {
        return 0;
    }
        popup_closed = 0;
        popup_clear_result();
        popup_kind = kind;
        popup_left_label = left_label;
        popup_right_label = right_label;
        D_001D8BCC = body;
        prompt_draw_flag = flag;
        popup_set_extent(0x60, 0x1A0);
        popup_set_buttons(0xFFFF, 0xFFFF);
    return 1;
}
/* localdecomp:end func_003B9700 */

extern s32 popup_left_edge;
extern s32 popup_right_edge;
/* localdecomp:start func_003B97A0 */
extern s32 popup_left_edge;
extern s32 popup_right_edge;
/* Sets the popup box's left and right edges. */
void popup_set_extent(s32 left, s32 right) { popup_left_edge = left; popup_right_edge = right; }
/* localdecomp:end func_003B97A0 */

/* localdecomp:start func_003B97B0 */
extern void front_end_idle_reset(void);
extern void level_sound_play(s32, s32, s32);
extern s32 popup_closed;
extern s32 popup_kind;
extern void * pad_player;
extern void *pad_player_003B97B0[];
extern s32 popup_confirm_buttons;
extern s32 popup_result;
extern s32 popup_cancel_buttons;
/* Per-frame input of the open popup: the confirm or cancel button stores the result, closes the
   popup and plays a sound. Returns 0 if no popup was open. */
s32 popup_update_input(void) {
    s32 kind;
    s32 pressed;
    /* `popup_closed` is 1 while no popup is open. */
    if (popup_closed == 1) {
        return 0;
    }
    front_end_idle_reset();
    kind = popup_kind;
    switch (kind) {
    case 0:
        pressed = *(s32 *)((u8 *)pad_player + 0x1C4);
        if (pressed & popup_confirm_buttons) {
            popup_result = 1;
            popup_closed = 1;
            level_sound_play(4, 0, 0);
        } else if (pressed & popup_cancel_buttons) {
            popup_closed = 1;
            popup_result = 2;
            level_sound_play(4, 0, 0);
        }
        break;
    case 1:
        if (*(s32 *)((u8 *)pad_player_003B97B0[0] + 0x1C4) & popup_confirm_buttons) {
            popup_result = kind;
            level_sound_play(0x12, 0, 0);
            popup_closed = kind;
        }
        break;
    }
    return 1;
}
/* localdecomp:end func_003B97B0 */

/* localdecomp:start func_003B9890 */
extern s32 popup_result;
extern s32 popup_closed;
/* Closes any popup and clears its result. */
void popup_reset(void) {
    popup_result = 0;
    popup_closed = 1;
}
/* localdecomp:end func_003B9890 */
