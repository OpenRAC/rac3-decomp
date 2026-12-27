#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/shared_ui_records.h"
#include "structs/gui.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L01_00517BF8 */
typedef struct S_513C08o S_513C08o;
typedef struct {
    u8 pad0[0x10];
    s32 (*fn10)(S_513C08o *, s32);
} S_513C08vt;
struct S_513C08o {
    u8 pad0[8];
    S_513C08vt *vt;
};


extern CardScreenRecheckGuiManager gui_manager_l01[];
extern s32 gui_textbox_type_id;
extern CardScreenRecheckGuiManager *gui_manager_init(void);
extern s32 gui_manager_current_page(CardScreenRecheckGuiManager *);
extern S_513C08o *gui_page_find_element(s32, s32);
extern void text_box_widget_set_flag(S_513C08o *, s32, s32);

/* Sets five option bits of a text block element (type `gui_textbox_type_id`) from the flags: mask 4
   from option_4, 8 from option_8, 16 from option_16, 32 from option_32 and 64 from option_64.
   Returns 1 for such an element, else 0. */
s32 gui_textbox_set_options(s32 element_id, s32 option_4, s32 option_32, s32 option_8, s32 option_16, s32 option_64) {
    CardScreenRecheckGuiManager *manager;
    CardScreenRecheckGuiManager *ready_manager;
    S_513C08o *element;
    s32 result = 0;

    manager = gui_manager_l01;
    if (manager->unk_04 != 0) {
        ready_manager = manager;
    } else {
        ready_manager = gui_manager_init();
    }
    element = gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if (element == 0 || element->vt->fn10(element, gui_textbox_type_id) == 0) {
        element = 0;
    }
    if (element != 0) {
        result = 1;
        text_box_widget_set_flag(element, 4, option_4);
        text_box_widget_set_flag(element, 8, option_8);
        text_box_widget_set_flag(element, 16, option_16);
        text_box_widget_set_flag(element, 32, option_32);
        text_box_widget_set_flag(element, 64, option_64);
    }
    return result;
}
/* localdecomp:end func_L01_00517BF8 */

/* localdecomp:start func_L01_00517D18 */



extern int gui_textbox_type_id;

extern void text_box_widget_reset_scroll(struct GuiElement *);

/* Restarts a text block element: resets the block's progress counters. Returns 1 for such an
   element, else 0. */
int gui_textbox_restart(int element_id) {
    CardScreenRecheckGuiManager *manager;
    struct GuiElement *element;
    struct GuiElement *textbox;
    int result = 0;
    if (((CardScreenRecheckGuiManager *)&gui_manager_l01)->unk_04 != 0) {
        manager = ((CardScreenRecheckGuiManager *)&gui_manager_l01);
    } else {
        manager = ((CardScreenRecheckGuiManager * (*)(CardScreenRecheckGuiManager *))gui_manager_init)(((CardScreenRecheckGuiManager *)&gui_manager_l01));
    }
    element = ((struct GuiElement * (*)(void *, int))gui_page_find_element)(((void * (*)(CardScreenRecheckGuiManager *))gui_manager_current_page)(manager), element_id);
    textbox = (element != 0 && element->methods->is_kind(element, gui_textbox_type_id)) ? element : 0;
    if (textbox != 0) {
        text_box_widget_reset_scroll(textbox);
        result = 1;
    }
    return result;
}
/* localdecomp:end func_L01_00517D18 */

/* localdecomp:start func_L01_00517DB8 */

extern void text_box_widget_set_scroll_speed(void *, f32);
extern void text_box_widget_set_start_delay(void *, s32);
extern void text_box_widget_set_end_delay(void *, s32);

/* Sets the timing of a text block element: a rate (scaled by 5/6) and two frame counts given in
   60ths of a second, stored converted to 50ths. Returns 1 for such an element, else 0. */
s32 gui_textbox_set_scroll_timing(s32 element_id, s32 delay_a, s32 delay_b, f32 rate) {
    CardScreenRecheckGuiManager *manager = &(*(CardScreenRecheckGuiManager *)&gui_manager_l01);
    void *ready_manager;
    struct GuiTextBoxElement *element;
    s32 result = 0;
    if (manager->unk_04 != 0) {
        ready_manager = manager;
    } else {
        ready_manager = ((void * (*)())gui_manager_init)();
    }
    element = (void *)((s32 (*)())gui_page_find_element)(((s32 (*)(void *))gui_manager_current_page)(ready_manager), element_id);
    if (element == 0 || (*(s32 (**)(void *, s32))(((u8 *)element->methods) + 0x10))(element, gui_textbox_type_id) == 0) {
        element = 0;
    }
    if (element != 0) {
        text_box_widget_set_scroll_speed(element, rate);
        result = 1;
        text_box_widget_set_start_delay(element, delay_a);
        text_box_widget_set_end_delay(element, delay_b);
    }
    return result;
}
/* localdecomp:end func_L01_00517DB8 */
