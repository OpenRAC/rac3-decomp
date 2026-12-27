#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_gui_element_call_f32.h"
#include "structs/shared_ui_records.h"
#include "structs/ui_types.h"
#include "structs/gui.h"

/* localdecomp:start func_L39_00611CA0 */
extern CardScreenRecheckGuiManager mp_gui_manager_00611CA0;
extern s32 mp_gui_element_call_f32(s32, f32);
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 mp_gui_element_type_word_s32x2;

extern u8 mp_gui_f32_handlers[];
/*
 * Finds a GUI element by its number and calls the function that its type has for this. Returns 0
 * if the element or the function is missing. Looks up the GUI element arg0 on the multiplayer
 * menu's own GUI manager (`mp_gui_manager`, set up by `gui_manager_init` when it has no pages yet;
 * `gui_manager_current_page` gives the current page and `gui_page_find_element` finds the element
 * by id).
 */
s32 mp_gui_element_call_f32(s32 element_id, f32 arg_a)
{
  s32 *pages;
  unsigned char is_missing;
  s32 (*handler)(void *, f32);
  s32 result;
  s32 type_id;
  void *element;
  CardScreenRecheckGuiManager *manager;
  result = 0;
  manager = &(*(CardScreenRecheckGuiManager *)&mp_gui_manager_00611CA0);
  if (manager->unk_04 != 0)
  {
    pages = (s32 *) manager;
  }
  else
  {
    pages = gui_manager_init(manager);
  }
  element = (void *) gui_page_find_element(gui_manager_current_page(pages), element_id);
  is_missing = element == 0;
  if (is_missing || ((*((s32 (**)(void *, s32)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0x10)))(element, mp_gui_element_type_word_s32x2) == 0))
  {
    element = 0;
  }
  if (element != 0)
  {
    type_id = (*((s32 (**)(void *)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0xC)))(element);
 do { } while (0);
    handler = (void *) func_L39_00613990(mp_gui_f32_handlers, type_id);
    if (handler != 0)
    {
      result = handler(element, arg_a);
    }
  }
  return result;
}
/* localdecomp:end func_L39_00611CA0 */

/* localdecomp:start func_L39_00611D78 */
extern s32 mp_gui_element_call_s32(s32, s32);
extern s32 mp_gui_element_call_s32();
extern s32 gui_manager_current_page();

extern u8 gui_l01_handlers_find_get_value[];
extern CardScreenRecheckGuiManager mp_gui_manager;
extern u8 mp_gui_s32_handlers[];
/*
 * Finds a GUI element by its number and calls the function that its type has for this. Returns 0
 * if the element or the function is missing. Looks up the GUI element arg0 on the multiplayer
 * menu's own GUI manager (`mp_gui_manager`, set up by `gui_manager_init` when it has no pages yet;
 * `gui_manager_current_page` gives the current page and `gui_page_find_element` finds the element
 * by id).
 */
s32 mp_gui_element_call_s32(s32 element_id, s32 style) {
    s32 *pages;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 type_id;
    struct GuiElementSetCornerColoursElement *element;
    CardScreenRecheckGuiManager *manager;

    result = 0;
    manager = &mp_gui_manager;
    if (manager->unk_04 != 0) {
        pages = (s32 *)manager;
    } else {
        pages = gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(pages), element_id);
    if ((element == 0) || (element->methods->is_kind(element, mp_gui_element_type_word_s32x2) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = element->methods->get_kind(element);
        handler = ((void *(*)(void *, s32))gui_l01_handlers_find_get_value)(mp_gui_s32_handlers, type_id);
        if (handler != 0) {
            result = handler(element, style);
        }
    }
    return result;
}
/* localdecomp:end func_L39_00611D78 */

/* localdecomp:start func_L39_00611E50 */
extern s32 mp_gui_element_call_s32x2_b(s32, s32, s32);

extern u8 gui_l01_handlers_find_get_pair[];
extern u8 mp_gui_s32x2_b_handlers[];
/*
 * Finds a GUI element by its number and calls the function that its type has for this. Returns 0
 * if the element or the function is missing. Looks up the GUI element arg0 on the multiplayer
 * menu's own GUI manager (`mp_gui_manager`, set up by `gui_manager_init` when it has no pages yet;
 * `gui_manager_current_page` gives the current page and `gui_page_find_element` finds the element
 * by id).
 */
s32 mp_gui_element_call_s32x2_b(s32 element_id, s32 a1, s32 a2) {
    s32 *pages;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 type_id;
    struct GuiElementSetCornerColoursElement *element;
    CardScreenRecheckGuiManager *manager;

    result = 0;
    manager = &(*(CardScreenRecheckGuiManager *)&mp_gui_manager);
    if (manager->unk_04 != 0) {
        pages = (s32 *)manager;
    } else {
        pages = gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(pages), element_id);
    if ((element == 0) || (element->methods->is_kind(element, mp_gui_element_type_word_s32x2) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = element->methods->get_kind(element);
        handler = ((void *(*)(void *, s32))gui_l01_handlers_find_get_pair)(mp_gui_s32x2_b_handlers, type_id);
        if (handler != 0) {
            result = handler(element, a1, a2);
        }
    }
    return result;
}
/* localdecomp:end func_L39_00611E50 */
