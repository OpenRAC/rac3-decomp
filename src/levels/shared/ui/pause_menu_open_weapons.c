#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_menu_open_weapons.h"

/* localdecomp:start func_L01_0047F220 */
extern u8 pause_menu_confirm_popup_state;
extern s32 text_get(s32);
extern s32 popup_open(s32, s32, s32, s32, s32);
extern s32 popup_update_input(void);
extern s32 popup_answer_get(void);
extern void *class_vtable_get_kind0(s32, s32);
extern s32 pause_menu_exit_screen(void);
extern void gui_screen_set_next(s32);
extern s32 pause_menu_main_screen(void);
extern void gui_screen_set_stopped_0047F220(s32);
extern s32 gui_element_set_visible(s32, s32);

/* Runs the confirmation popup of a pause menu option. Returns 1 while it is busy. Result 1
   (probably confirm) calls a hook if one is found, leaves the menu and shows elements 0xD000B
   and 0xD0025 again; result 2 only shows them. */
s32 pause_menu_confirm_popup_update(void) {
    s32 left_label;
    s32 right_label;
    s32 body_text;
    s32 result;
    void **hook;

    switch (pause_menu_confirm_popup_state) {
    case 0:
        return 0;
    case 1:
        left_label = text_get(2274);
        right_label = text_get(2271);
        body_text = text_get(4145);
        popup_open(0, left_label, right_label, body_text, 0);
        pause_menu_confirm_popup_state = 2;
        return 1;
    case 2:
        if (popup_update_input() != 0) {
            return 1;
        }
        result = popup_answer_get();
        if (result == 1) {
            hook = class_vtable_get_kind0(6747, 4);
            if (hook != 0) {
                ((void (*)(void))*hook)();
            }
            gui_screen_set_next(pause_menu_exit_screen());
            gui_screen_set_stopped_0047F220(pause_menu_main_screen());
            pause_menu_confirm_popup_state = 0;
            gui_element_set_visible(0xD000B, 1);
            gui_element_set_visible(0xD0025, 1);
            return 1;
        }
        if (result == 2) {
            pause_menu_confirm_popup_state = 0;
            gui_element_set_visible(0xD000B, 1);
            gui_element_set_visible(0xD0025, 1);
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0047F220 */

/* localdecomp:start func_L01_0047F370 */
extern u8 pause_menu_confirm_popup_state;
extern s32 gui_element_set_visible(s32, s32);

/* Starts the confirmation popup run by `pause_menu_confirm_popup_update` and hides elements 0xD000B and 0xD0025. */
void pause_menu_confirm_popup_start(void) {
    pause_menu_confirm_popup_state = 1;
    gui_element_set_visible(0xD000B, 0);
    gui_element_set_visible(0xD0025, 0);
}
/* localdecomp:end func_L01_0047F370 */

/* localdecomp:start func_L01_0047F3B0 */
extern s32 weapon_menu_screen(void);
extern void gui_screen_set_next_0047F3B0(s32);

/* Menu action: queues the weapon menu screen. */
void pause_menu_open_weapons(void) {
    gui_screen_set_next_0047F3B0(weapon_menu_screen());
}
/* localdecomp:end func_L01_0047F3B0 */

/* localdecomp:start func_L01_0047F3D8 */
extern s32 pause_menu_gadget_screen(void);
extern void gui_screen_set_next_0047F3D8(s32);

/* Menu action: queues the screen of `pause_menu_gadget_screen`. */
void pause_menu_open_gadgets(void) {
    gui_screen_set_next_0047F3D8(pause_menu_gadget_screen());
}
/* localdecomp:end func_L01_0047F3D8 */

/* localdecomp:start func_L01_0047F400 */
extern s32 mission_screen_get(void);

/* Menu action: queues the screen of `mission_screen_get`. */
void pause_menu_open_missions(void) {
    gui_screen_set_next(mission_screen_get());
}
/* localdecomp:end func_L01_0047F400 */

/* localdecomp:start func_L01_0047F428 */
extern s32 pause_menu_quick_select_screen(void);

/* Menu action: queues the screen of `pause_menu_quick_select_screen`. */
void pause_menu_open_quick_select(void) {
    gui_screen_set_next(pause_menu_quick_select_screen());
}
/* localdecomp:end func_L01_0047F428 */

/* localdecomp:start func_L01_0047F450 */
extern s32 pause_menu_collection_screen(void);

/* Menu action: queues the screen of `pause_menu_collection_screen`. */
void pause_menu_open_collection(void) {
    gui_screen_set_next(pause_menu_collection_screen());
}
/* localdecomp:end func_L01_0047F450 */

/* localdecomp:start func_L01_0047F478 */
extern void gui_screen_set_stopped_0047F478(s32);
extern s32 pause_menu_main_screen(void);
extern void gui_screen_set_next(s32);

extern s32 pause_list_menu_get(void);
/* no prototype: func_0047C878 passes an arg */

/* Menu action: queues the screen of `pause_list_menu_get` and resets the main menu screen. */
void func_L01_0047F478(void) {
    ((s32 (*)())gui_screen_set_next)(pause_list_menu_get());
    ((void (*)(void *p))gui_screen_set_stopped_0047F478)(((void * (*)())pause_menu_main_screen)());
}
/* localdecomp:end func_L01_0047F478 */

/* localdecomp:start func_L01_0047F4B0 */
extern void gui_screen_set_stopped_0047F4B0(s32);
extern s32 pause_menu_main_screen(void);
extern void gui_screen_set_next(s32);

extern s32 menu_106_get_screen(void);
/* no prototype: func_0047C878 passes an arg */

/* Menu action: queues the screen of `menu_106_get_screen` and resets the main menu screen. */
void func_L01_0047F4B0(void) {
    ((s32 (*)())gui_screen_set_next)(menu_106_get_screen());
    ((void (*)(void *p))gui_screen_set_stopped_0047F4B0)(((void * (*)())pause_menu_main_screen)());
}
/* localdecomp:end func_L01_0047F4B0 */

/* localdecomp:start func_L01_0047F4E8 */
extern s32 pause_options_menu_get(s32);
extern void gui_screen_set_next(s32);
extern s32 pause_menu_main_screen(void);
extern void gui_screen_set_stopped_0047F4E8(s32);
/* Menu action: queues screen 0 of `pause_options_menu_get` and resets the main menu screen. */
void pause_menu_open_options_page(void) {
    gui_screen_set_next(pause_options_menu_get(0));
    gui_screen_set_stopped_0047F4E8(pause_menu_main_screen());
}
/* localdecomp:end func_L01_0047F4E8 */
