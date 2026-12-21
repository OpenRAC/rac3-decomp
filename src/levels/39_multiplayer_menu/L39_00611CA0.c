#include "common.h"

/* localdecomp:start func_L39_00611CA0 */
/*
 * mp_gui_element_call_f32: Looks up the GUI element arg0 on the multiplayer menu's own GUI
 * manager (D_L39_0024CD50, set up by func_003E6C08 when it has no pages yet; func_003E6DE8
 * gives the current page and func_003E6378 finds the element by id). The element counts only if
 * its class answers a type check: the virtual call at class +0x10 with the type word. Then it
 * takes the element's type id (virtual call at class +0xC), finds the handler for that type in
 * a hash table with func_L39_00613990 (table D_L39_0024CDA0) and calls it with the extra
 * arguments. Returns the handler's result, or 0 when there is no such element or handler. It is
 * level 39's copy of one of the gui_element_set_* functions of level 1. Extra argument: one
 * float. The type check word is D_L39_00245C08.
 */
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E1E50;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2118;
extern S_003E1E50 D_L39_0024CD50_00611CA0;
extern s32 func_L39_00611CA0(s32, f32);
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern s32 D_L39_00245C08;

extern u8 D_L39_0024CDA0[];
s32 func_L39_00611CA0(s32 element_id, f32 arg_a)
{
  s32 *pages;
  unsigned char new_var;
  s32 (*handler)(void *, f32);
  s32 result;
  s32 type_id;
  void *element;
  S_003E2118 *manager;
  result = 0;
  manager = &(*(S_003E2118 *)&D_L39_0024CD50_00611CA0);
  if (manager->f4 != 0)
  {
    pages = (s32 *) manager;
  }
  else
  {
    pages = (s32 *) func_003E6C08(manager);
  }
  element = (void *) func_003E6378(func_003E6DE8(pages), element_id);
  new_var = element == 0;
  if (new_var || ((*((s32 (**)(void *, s32)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0x10)))(element, D_L39_00245C08) == 0))
  {
    element = 0;
  }
  if (element != 0)
  {
    type_id = (*((s32 (**)(void *)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0xC)))(element);
 do { } while (0);
    handler = (void *) func_L39_00613990(D_L39_0024CDA0, type_id);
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
 * manager (D_L39_0024CD50, set up by func_003E6C08 when it has no pages yet; func_003E6DE8
 * gives the current page and func_003E6378 finds the element by id). The element counts only if
 * its class answers a type check: the virtual call at class +0x10 with the type word. Then it
 * takes the element's type id (virtual call at class +0xC), finds the handler for that type in
 * a hash table with func_L01_00519E18 (table D_L39_002FA0A0) and calls it with the extra
 * arguments. Returns the handler's result, or 0 when there is no such element or handler. It is
 * level 39's copy of one of the gui_element_set_* functions of level 1. Extra argument: one
 * s32. The type check word is D_L39_00245C08.
 */
extern s32 func_L39_00611D78(s32, s32);
extern s32 func_L39_00611D78();
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern s32 D_L39_00245C08;
extern s32 func_003E6DE8();

extern u8 func_L01_00519E18[];
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2808;
extern S_003E2808 D_L39_0024CD50;
extern u8 D_L39_002FA0A0[];
s32 func_L39_00611D78(s32 element_id, s32 arg_a) {
    s32 *pages;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2808 *manager;

    result = 0;
    manager = &D_L39_0024CD50;
    if (manager->f4 != 0) {
        pages = (s32 *)manager;
    } else {
        pages = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(pages), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_L39_00245C08) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_L01_00519E18)(D_L39_002FA0A0, type_id);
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
 * manager (D_L39_0024CD50, set up by func_003E6C08 when it has no pages yet; func_003E6DE8
 * gives the current page and func_003E6378 finds the element by id). The element counts only if
 * its class answers a type check: the virtual call at class +0x10 with the type word. Then it
 * takes the element's type id (virtual call at class +0xC), finds the handler for that type in
 * a hash table with func_L01_00519680 (table D_L39_002FA0E8) and calls it with the extra
 * arguments. Returns the handler's result, or 0 when there is no such element or handler. It is
 * level 39's copy of one of the gui_element_set_* functions of level 1. Extra arguments: two
 * s32. The type check word is D_L39_00245C08.
 */
extern S_003E2808 D_L39_0024CD50;
extern s32 func_L39_00611E50(s32, s32, s32);
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern s32 D_L39_00245C08;

extern u8 func_L01_00519680[];
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E23C0;
extern u8 D_L39_002FA0E8[];
s32 func_L39_00611E50(s32 element_id, s32 a1, s32 a2) {
    s32 *pages;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E23C0 *manager;

    result = 0;
    manager = &(*(S_003E23C0 *)&D_L39_0024CD50);
    if (manager->f4 != 0) {
        pages = (s32 *)manager;
    } else {
        pages = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(pages), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_L39_00245C08) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_L01_00519680)(D_L39_002FA0E8, type_id);
        if (handler != 0) {
            result = handler(element, a1, a2);
        }
    }
    return result;
}
/* localdecomp:end func_L39_00611E50 */
