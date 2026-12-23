#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_container_set_flags_and_gui_textbox_set_flags.h"

typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } GuiManagerHead;

/* localdecomp:start func_L01_00518670 */
extern s32 func_L01_00518670(s32 arg0, s32 arg1, s32 arg2);
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 gui_manager_current_page();

extern GuiManagerHead gui_manager_l01[];
extern s32 gui_textbox_type_id_00518670;
extern void text_box_widget_set_alignment(void *p, s32, s32);
/* Sets the two mode bits of a text block element from two 0/1 arguments: bit 1 follows mode_a,
   bit 2 is the inverse of mode_b. Returns 1 for such an element, else 0. */
s32 func_L01_00518670(s32 element_id, s32 mode_a, s32 mode_b) {
    GuiManagerHead *ready_manager;
    GuiManagerHead *manager;
    void *element;
    void *textbox;
    s32 result = 0;
    manager = gui_manager_l01;
    if (manager->x4) ready_manager = manager;
    else ready_manager = gui_manager_init(manager);
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    textbox = (element != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_textbox_type_id_00518670) != 0) ? element : 0;
    if (textbox != 0) {
        result = 1;
        text_box_widget_set_alignment(textbox, mode_a, mode_b);
    }
    return result;
}
/* localdecomp:end func_L01_00518670 */

/* localdecomp:start func_L01_00518728 */
extern s32 gui_textbox_set_flags(s32 arg0, s32 arg1, s32 arg2);
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 gui_manager_current_page();

extern GuiManagerHead gui_manager_l01[];
extern s32 gui_textbox_type_id;
extern void text_box_widget_set_flag(void *p, s32, s32);
/* Sets or clears mask bits in a text block element's option flags (+0x48 of its block). Returns
   1 for such an element, else 0. */
s32 gui_textbox_set_flags(s32 element_id, s32 mask, s32 set) {
    GuiManagerHead *ready_manager;
    GuiManagerHead *manager;
    void *element;
    void *textbox;
    s32 result = 0;
    manager = gui_manager_l01;
    if (manager->x4) ready_manager = manager;
    else ready_manager = gui_manager_init(manager);
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    textbox = (element != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_textbox_type_id) != 0) ? element : 0;
    if (textbox != 0) {
        result = 1;
        text_box_widget_set_flag(textbox, mask, set);
    }
    return result;
}
/* localdecomp:end func_L01_00518728 */
