#include "common.h"

typedef struct GuiElement GuiElement;

typedef struct {
    /* 0x00 */ void *unk_00[4];
    /* 0x10 */ s32 (*is_type)(GuiElement *element, s32 type);
} GuiElementMethods;

struct GuiElement {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ GuiElementMethods *methods;
};

extern s32 gui_manager_asia[];
extern s32 gui_text_type_id_asia;
extern void *gui_manager_init(void);
extern void *gui_manager_current_page(void *manager);
extern GuiElement *gui_page_find_element(void *page, s32 id);
extern void text_widget_set_flag(GuiElement *element, u8 mask, s32 on);

/* Sets (ON) or clears the flags MASK of a text element. Returns 1 for a text element, else 0. */
s32 gui_text_set_flag_by_id(s32 element_id, u8 mask, s32 on) {
    s32 *manager;
    void *ready_manager;
    GuiElement *element;
    GuiElement *text_element;
    s32 result = 0;

    manager = gui_manager_asia;
    if (manager[1] != 0) ready_manager = manager;
    else ready_manager = gui_manager_init();
    element = gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    text_element = (element == 0 || element->methods->is_type(element, gui_text_type_id_asia) == 0) ? 0 : element;
    if (text_element != 0) {
        result = 1;
        text_widget_set_flag(text_element, mask, on);
    }
    return result;
}
