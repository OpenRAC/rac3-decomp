#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_menu_main_screen.h"

/* declared by functions of L01_0047F220.c, which this file was cut from */
extern s32 text_get(s32);
extern s32 popup_open(s32, s32, s32, s32, s32);
extern s32 popup_update_input(void);
extern void gui_screen_set_next(s32);
extern s32 pause_menu_main_screen(void);

/* localdecomp:start func_L01_0047FDC0 */
extern s32 gui_slot_release();

/* Stop callback of the main page: releases GUI slots 0x10 and 0x11. */
void pause_menu_main_stop(void) {
    gui_slot_release(0x10);
    gui_slot_release(0x11);
}
/* localdecomp:end func_L01_0047FDC0 */

/* localdecomp:start func_L01_0047FDE8 */
extern void pause_menu_screen_draw_empty_0047FDE8();

/* First draw callback of the main page; only calls an empty function. */
void pause_menu_main_predraw(void) {
    pause_menu_screen_draw_empty_0047FDE8();
}
/* localdecomp:end func_L01_0047FDE8 */

/* localdecomp:start func_L01_0047FE08 */
extern void pause_menu_screen_post_draw_0047FE08();

/* Second draw callback of the main page: draws the open popup. */
void pause_menu_main_draw(void) {
    pause_menu_screen_post_draw_0047FE08();
}
/* localdecomp:end func_L01_0047FE08 */

/* localdecomp:start func_L01_0047FE28 */
extern s32 pause_menu_main_screen(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 pause_menu_main_record_ready;
extern s32 pause_menu_main_record[2];
extern void pause_menu_main_start();
extern void pause_menu_main_stop();
extern void pause_menu_main_update();
extern void pause_menu_main_predraw_0047FE28(void);
extern void pause_menu_main_draw_0047FE28();
/* Returns the main page's screen record, setting up its callbacks on the first call. */
s32 pause_menu_main_screen(void) {
    if (pause_menu_main_record_ready == 0) {
        gui_screen_init(pause_menu_main_record, (s32)pause_menu_main_start, (s32)pause_menu_main_stop, (s32)pause_menu_main_update, (s32)pause_menu_main_predraw_0047FE28, (s32)pause_menu_main_draw_0047FE28);
        pause_menu_main_record_ready = 1;
    }
    return (s32)pause_menu_main_record;
}
/* localdecomp:end func_L01_0047FE28 */

/* localdecomp:start func_L01_0047FE80 */
extern s32 pause_menu_main_screen_0047FE80(void);

/* Calls `pause_menu_main_screen`, ignoring the screen it returns. */
void pause_menu_main_screen_init(void) {
    ((void (*)())pause_menu_main_screen_0047FE80)();
}
/* localdecomp:end func_L01_0047FE80 */

/* localdecomp:start func_L01_0047FEA0 */
/* Returns 0. */
s32 func_L01_0047FEA0(void) {
    return 0;
}
/* localdecomp:end func_L01_0047FEA0 */

/* localdecomp:start func_L01_0047FEA8 */
extern s32 request_level_change();
/* Asks to change to level 22, recording it in the save. */
void pause_menu_request_level_22(void) {
    request_level_change(22, 1);
}
/* localdecomp:end func_L01_0047FEA8 */

/* localdecomp:start func_L01_0047FEC8 */
extern s32 pause_menu_save_prompt_screen(void);
extern void gui_screen_set_stopped_0047FEC8(s32);
extern void gui_screen_set_next(s32);
extern void save_slot_screen_set_mode(s32);
extern s32 save_slot_screen(void);
/* Sets `save_slot_screen_mode` to 3, queues the save slot screen and resets the popup screen of
   `pause_menu_save_prompt_screen`. */
void pause_menu_open_save_screen(void) {
    save_slot_screen_set_mode(3);
    ((s32 (*)())gui_screen_set_next)(save_slot_screen());
    ((void (*)(void *p))gui_screen_set_stopped_0047FEC8)(((void * (*)())pause_menu_save_prompt_screen)());
}
/* localdecomp:end func_L01_0047FEC8 */

/* localdecomp:start func_L01_0047FF08 */
extern u32 save_screen_flags_veldin;
__asm__(".extern D_L01_001D4CEC_0047FF08, 16");
extern u8 pause_menu_save_prompt_state_0047FF08;
extern s32 text_get(s32);
extern s32 popup_open(s32, s32, s32, s32, s32);
extern void popup_set_buttons();
extern s32 popup_update_input(void);
extern s32 popup_answer_get(void);
extern void func_L01_004981E0_0047FF08(s32, s32);
extern void pause_menu_set_exit_action_11(void);
extern s32 pause_menu_save_prompt_screen_0047FF08(void);
extern s32 pause_menu_exit_screen(void);
extern void gui_screen_set_stopped_0047FF08(s32);
extern void gui_screen_set_next_0047FF08(s32);
extern void pause_menu_open_save_screen_0047FF08(void);
extern void pause_menu_request_level_22_0047FF08(void);

/* Update of the popup screen of `pause_menu_save_prompt_screen`: opens a popup and waits for the answer. Popup
   result 1 goes on to the save screen, result 2 changes to level 22. Bit 0 of `save_screen_flags_veldin`
   instead leaves the menu with exit action 11. Returns 0 only on the first step or an unknown
   state. */
s32 pause_menu_save_prompt_step(void) {
    s32 left_label;
    s32 right_label;
    s32 body_text;
    s32 result;

    if (save_screen_flags_veldin & 1) {
        pause_menu_set_exit_action_11();
        gui_screen_set_stopped_0047FF08(pause_menu_save_prompt_screen_0047FF08());
        gui_screen_set_next_0047FF08(pause_menu_exit_screen());
        return 1;
    }
    switch (pause_menu_save_prompt_state_0047FF08) {
    case 0:
        pause_menu_save_prompt_state_0047FF08 = 1;
        return 0;
    case 1:
        left_label = text_get(1410);
        right_label = text_get(2863);
        body_text = text_get(3848);
        popup_open(0, left_label, right_label, body_text, 1);
        func_L01_004981E0_0047FF08(0x40, 0x1C0);
        popup_set_buttons(0x20, 0x80);
        pause_menu_save_prompt_state_0047FF08 = pause_menu_save_prompt_state_0047FF08 + 1;
        return 1;
    case 2:
        if (popup_update_input() != 0) {
            return 1;
        }
        result = popup_answer_get();
        if (result == 1) {
            pause_menu_save_prompt_state_0047FF08 = 0;
            pause_menu_open_save_screen_0047FF08();
            return 1;
        }
        if (result == 2) {
            pause_menu_save_prompt_state_0047FF08 = 0;
            pause_menu_request_level_22_0047FF08();
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0047FF08 */

/* localdecomp:start func_L01_00480060 */
extern s8 pause_menu_popup_open;
/* Start callback of the popup screen: sets `pause_menu_popup_open`. */
void pause_menu_save_prompt_start(void) {
    pause_menu_popup_open = 1;
}
/* localdecomp:end func_L01_00480060 */

/* localdecomp:start func_L01_00480070 */
extern void pause_menu_save_prompt_step_00480070();

/* Update callback of the popup screen. */
void pause_menu_save_prompt_update(void) {
    pause_menu_save_prompt_step_00480070();
}
/* localdecomp:end func_L01_00480070 */

/* localdecomp:start func_L01_00480090 */
extern s8 pause_menu_save_prompt_state;

/* Stop callback of the popup screen: resets the popup's step. */
void pause_menu_save_prompt_stop(void) {
    pause_menu_save_prompt_state = 0;
}
/* localdecomp:end func_L01_00480090 */

/* localdecomp:start func_L01_00480098 */
extern void pause_menu_screen_draw_empty_00480098();

/* First draw callback of the popup screen; only calls an empty function. */
void pause_menu_save_prompt_predraw(void) {
    pause_menu_screen_draw_empty_00480098();
}
/* localdecomp:end func_L01_00480098 */

/* localdecomp:start func_L01_004800B8 */
extern void pause_menu_screen_post_draw_004800B8();

/* Second draw callback of the popup screen: draws the popup. */
void pause_menu_save_prompt_draw(void) {
    pause_menu_screen_post_draw_004800B8();
}
/* localdecomp:end func_L01_004800B8 */

/* localdecomp:start func_L01_004800D8 */
extern s32 pause_menu_save_prompt_screen(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 pause_menu_save_prompt_record_ready;
extern s32 pause_menu_save_prompt_record[2];
extern void pause_menu_save_prompt_start_004800D8();
extern void pause_menu_save_prompt_stop();
extern void pause_menu_save_prompt_update_004800D8();
extern void pause_menu_save_prompt_predraw_004800D8(void);
extern void pause_menu_save_prompt_draw_004800D8();
/* Returns the popup screen's record, setting up its callbacks on the first call. */
s32 pause_menu_save_prompt_screen(void) {
    if (pause_menu_save_prompt_record_ready == 0) {
        gui_screen_init(pause_menu_save_prompt_record, (s32)pause_menu_save_prompt_start_004800D8, (s32)pause_menu_save_prompt_stop, (s32)pause_menu_save_prompt_update_004800D8, (s32)pause_menu_save_prompt_predraw_004800D8, (s32)pause_menu_save_prompt_draw_004800D8);
        pause_menu_save_prompt_record_ready = 1;
    }
    return (s32)pause_menu_save_prompt_record;
}
/* localdecomp:end func_L01_004800D8 */

/* localdecomp:start func_L01_00480130 */
extern s32 skill_points_earned(s32);

/* Returns 1 when at least required skill points have been earned. */
s32 has_skill_points(s32 required) {
    return skill_points_earned(required) >= required;
}
/* localdecomp:end func_L01_00480130 */

/* localdecomp:start func_L01_00480160 */
extern u8 D_001427A1[];

/* Returns 1 when the flag at D_001427A1 is set. */
s32 func_L01_00480160(void) {
    return D_001427A1[0] != 0;
}
/* localdecomp:end func_L01_00480160 */

