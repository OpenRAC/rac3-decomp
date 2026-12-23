#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_gui_element_call_f32.h"

/* localdecomp:start func_L39_00611CA0 */
/*
 * mp_gui_element_call_f32: Looks up the GUI element arg0 on the multiplayer menu's own GUI
 * manager (`mp_gui_manager`, set up by `gui_manager_init` when it has no pages yet; `gui_manager_current_page`
 * gives the current page and `gui_page_find_element` finds the element by id). The element counts only if
 * its class answers a type check: the virtual call at class +0x10 with the type word. Then it
 * takes the element's type id (virtual call at class +0xC), finds the handler for that type in
 * a hash table with func_L39_00613990 (table `mp_gui_f32_handlers`) and calls it with the extra
 * arguments. Returns the handler's result, or 0 when there is no such element or handler. It is
 * level 39's copy of one of the gui_element_set_* functions of level 1. Extra argument: one
 * float. The type check word is `mp_gui_element_type_word_s32x2`.
 */
typedef struct { s32 f0; s32 f4; s32 f8[4]; } GuiManager;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2118;
extern GuiManager mp_gui_manager_00611CA0;
extern s32 mp_gui_element_call_f32(s32, f32);
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 mp_gui_element_type_word_s32x2;

extern u8 mp_gui_f32_handlers[];
s32 mp_gui_element_call_f32(s32 element_id, f32 arg_a)
{
  s32 *pages;
  unsigned char is_missing;
  s32 (*handler)(void *, f32);
  s32 result;
  s32 type_id;
  void *element;
  S_003E2118 *manager;
  result = 0;
  manager = &(*(S_003E2118 *)&mp_gui_manager_00611CA0);
  if (manager->f4 != 0)
  {
    pages = (s32 *) manager;
  }
  else
  {
    pages = (s32 *) gui_manager_init(manager);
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
/*
 * mp_gui_element_call_s32: Looks up the GUI element arg0 on the multiplayer menu's own GUI
 * manager (`mp_gui_manager`, set up by `gui_manager_init` when it has no pages yet; `gui_manager_current_page`
 * gives the current page and `gui_page_find_element` finds the element by id). The element counts only if
 * its class answers a type check: the virtual call at class +0x10 with the type word. Then it
 * takes the element's type id (virtual call at class +0xC), finds the handler for that type in
 * a hash table with `gui_l01_handlers_find_get_value` (table `mp_gui_s32_handlers`) and calls it with the extra
 * arguments. Returns the handler's result, or 0 when there is no such element or handler. It is
 * level 39's copy of one of the gui_element_set_* functions of level 1. Extra argument: one
 * s32. The type check word is `mp_gui_element_type_word_s32x2`.
 */
extern s32 mp_gui_element_call_s32(s32, s32);
extern s32 mp_gui_element_call_s32();
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 mp_gui_element_type_word_s32x2;
extern s32 gui_manager_current_page();

extern u8 gui_l01_handlers_find_get_value[];
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2808;
extern S_003E2808 mp_gui_manager;
extern u8 mp_gui_s32_handlers[];
s32 mp_gui_element_call_s32(s32 element_id, s32 arg_a) {
    s32 *pages;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2808 *manager;

    result = 0;
    manager = &mp_gui_manager;
    if (manager->f4 != 0) {
        pages = (s32 *)manager;
    } else {
        pages = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(pages), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, mp_gui_element_type_word_s32x2) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_l01_handlers_find_get_value)(mp_gui_s32_handlers, type_id);
        if (handler != 0) {
            result = handler(element, arg_a);
        }
    }
    return result;
}
/* localdecomp:end func_L39_00611D78 */

/* localdecomp:start func_L39_00611E50 */
/*
 * mp_gui_element_call_s32x2_b: Looks up the GUI element arg0 on the multiplayer menu's own GUI
 * manager (`mp_gui_manager`, set up by `gui_manager_init` when it has no pages yet; `gui_manager_current_page`
 * gives the current page and `gui_page_find_element` finds the element by id). The element counts only if
 * its class answers a type check: the virtual call at class +0x10 with the type word. Then it
 * takes the element's type id (virtual call at class +0xC), finds the handler for that type in
 * a hash table with `gui_l01_handlers_find_get_pair` (table `mp_gui_s32x2_b_handlers`) and calls it with the extra
 * arguments. Returns the handler's result, or 0 when there is no such element or handler. It is
 * level 39's copy of one of the gui_element_set_* functions of level 1. Extra arguments: two
 * s32. The type check word is `mp_gui_element_type_word_s32x2`.
 */
extern S_003E2808 mp_gui_manager;
extern s32 mp_gui_element_call_s32x2_b(s32, s32, s32);
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 mp_gui_element_type_word_s32x2;

extern u8 gui_l01_handlers_find_get_pair[];
typedef struct { s32 f0; s32 f4; s32 f8[4]; } MpGuiManagerHead;
extern u8 mp_gui_s32x2_b_handlers[];
s32 mp_gui_element_call_s32x2_b(s32 element_id, s32 a1, s32 a2) {
    s32 *pages;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    MpGuiManagerHead *manager;

    result = 0;
    manager = &(*(MpGuiManagerHead *)&mp_gui_manager);
    if (manager->f4 != 0) {
        pages = (s32 *)manager;
    } else {
        pages = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(pages), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, mp_gui_element_type_word_s32x2) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_l01_handlers_find_get_pair)(mp_gui_s32x2_b_handlers, type_id);
        if (handler != 0) {
            result = handler(element, a1, a2);
        }
    }
    return result;
}
/* localdecomp:end func_L39_00611E50 */
