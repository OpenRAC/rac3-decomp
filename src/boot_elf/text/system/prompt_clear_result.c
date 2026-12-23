#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/prompt_clear_result.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 popup_update_input(void);
extern s32 popup_get_result(void);
extern s32 popup_open();
extern void popup_set_buttons();
extern void popup_reset(void);
/* --- end of declarations from other files --- */

/* declarations of 3B8DF0.c's earlier functions */
extern void level_sound_play(s32, s32, s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 text_get();
extern s32 gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32);
extern void front_end_idle_reset(void);
extern void gui_draw_framed_message(void *, u32, void *, s32, s32, s32, s32, void *, void *, s32);

extern f32 menu_panel_x, menu_panel_y, menu_panel_width, menu_panel_height, menu_panel_border_x, menu_panel_border_y;
extern f32 menu_panel_bar_x[2];
extern f32 menu_panel_bar_y[];
extern f32 menu_panel_bar_width[];
extern f32 menu_panel_bar_height[];
extern void gui_title_fit(s32, void *, void *);
extern s32 gui_container_create(s32);
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_container_add_six(s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_slot_assign(s32, s32);
/* localdecomp:start func_003B9A80 */
extern s32 prompt_result_code;
/* Clears the yes/no prompt's result. */
void popup_clear_result(void) {
    prompt_result_code = 0;
}
/* localdecomp:end func_003B9A80 */

/* localdecomp:start func_003B9A88 */
extern s32 prompt_result_code;
/* Returns the prompt's result: 0 none yet, 1 confirmed, 2 canceled. */
s32 popup_get_result(void) {
    return prompt_result_code;
}
/* localdecomp:end func_003B9A88 */

/* localdecomp:start func_003B9A90 */
extern s32 prompt_confirm_mask;
extern s32 prompt_cancel_mask;
/* Sets the pad button masks that confirm and cancel the prompt. The confirm mask defaults to
   cross (0x40) when 0xFFFF is passed; the cancel mask is always replaced by the second argument,
   so passing 0xFFFF there lets any button cancel. */
void popup_set_buttons(s32 confirm_mask, s32 cancel_mask) {
    prompt_confirm_mask = 0x40;
    prompt_cancel_mask = 0x10;
    if (confirm_mask != 0xFFFF) {
        prompt_confirm_mask = confirm_mask;
    }
    prompt_cancel_mask = cancel_mask;
}
/* localdecomp:end func_003B9A90 */

/* localdecomp:start func_003B9AB8 */
extern void popup_clear_result(void);
extern void popup_set_buttons(s32, s32);
extern void popup_set_extent(s32, s32);
extern s32 prompt_closed;
extern s32 prompt_style;
extern s32 prompt_confirm_label;
extern s32 prompt_cancel_label;
extern s32 D_001D8BCC;
extern s8 prompt_draw_flag;
/* Opens the prompt if none is open: style 0 has confirm and cancel, style 1 only confirm. A
   label of 0 is replaced by a default string when drawn. Returns 1 if it opened. */
s32 popup_open(s32 style, s32 confirm_label, s32 cancel_label, s32 body_text, s32 draw_flag) {
    if (prompt_closed != 1) {
        return 0;
    }
        prompt_closed = 0;
        popup_clear_result();
        prompt_style = style;
        prompt_confirm_label = confirm_label;
        prompt_cancel_label = cancel_label;
        D_001D8BCC = body_text;
        prompt_draw_flag = draw_flag;
        popup_set_extent(0x60, 0x1A0);
        popup_set_buttons(0xFFFF, 0xFFFF);
    return 1;
}
/* localdecomp:end func_003B9AB8 */

extern s32 prompt_left;
extern s32 prompt_right;

/* localdecomp:start func_003B9B58 */
extern s32 prompt_left;
extern s32 prompt_right;
/* Sets the two horizontal extents of the prompt box, probably its left and right edges in
   pixels. */
void popup_set_extent(s32 left, s32 right) { prompt_left = left; prompt_right = right; }
/* localdecomp:end func_003B9B58 */

/* localdecomp:start func_003B9B68 */
extern void front_end_idle_reset(void);
extern void level_sound_play(s32, s32, s32);
extern s32 prompt_closed;
extern s32 prompt_style;
extern void * hero_pad;
extern void *hero_pad_003B9B68[];
extern s32 prompt_confirm_mask;
extern s32 prompt_result_code;
extern s32 prompt_cancel_mask;
/* Handles input for the open prompt: confirm or cancel closes it, records the result and plays a
   sound. Returns 1 while it was open on entry, 0 if it is closed. */
s32 popup_update_input(void) {
    s32 style;
    s32 pressed;
    if (prompt_closed == 1) {
        return 0;
    }
    front_end_idle_reset();
    style = prompt_style;
    switch (style) {
    case 0:
        pressed = *(s32 *)((u8 *)hero_pad + 0x1C4);
        if (pressed & prompt_confirm_mask) {
            prompt_result_code = 1;
            prompt_closed = 1;
            level_sound_play(4, 0, 0);
        } else if (pressed & prompt_cancel_mask) {
            prompt_closed = 1;
            prompt_result_code = 2;
            level_sound_play(4, 0, 0);
        }
        break;
    case 1:
        if (*(s32 *)((u8 *)hero_pad_003B9B68[0] + 0x1C4) & prompt_confirm_mask) {
            prompt_result_code = style;
            level_sound_play(0x12, 0, 0);
            prompt_closed = style;
        }
        break;
    }
    return 1;
}
/* localdecomp:end func_003B9B68 */

/* localdecomp:start func_003B9C48 */
extern s32 prompt_result_code;
extern s32 prompt_closed;
/* Closes the prompt and clears its result. */
void popup_reset(void) {
    prompt_result_code = 0;
    prompt_closed = 1;
}
/* localdecomp:end func_003B9C48 */
