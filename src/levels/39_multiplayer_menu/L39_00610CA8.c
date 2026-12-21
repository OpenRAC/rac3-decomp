#include "common.h"

/* localdecomp:start func_L39_00610CA8 */
/*
 * mp_gui_element_call_f32x2: Looks up the GUI element arg0 on the multiplayer menu's own GUI
 * manager (D_L39_0024CD50, set up by func_003E6C08 when it has no pages yet; func_003E6DE8
 * gives the current page and func_003E6378 finds the element by id). The element counts only if
 * its class answers a type check: the virtual call at class +0x10 with the type word. Then it
 * takes the element's type id (virtual call at class +0xC), finds the handler for that type in
 * a hash table with func_L01_00519700 (table D_L39_0024CD60) and calls it with the extra
 * arguments. Returns the handler's result, or 0 when there is no such element or handler. It is
 * level 39's copy of one of the gui_element_set_* functions of level 1. Extra arguments: two
 * floats.
 */
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_00610CA8;
extern S_00610CA8 D_L39_0024CD50;
extern u8 D_L39_0024CD60; __asm__(".extern D_L39_0024CD60, 16");
extern s32 D_001DA4F8_sda;
extern void *func_003E6C08();
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_L01_00519700(void *, s32);

s32 func_L39_00610CA8(s32 element_id, f32 arg_a, f32 arg_b)
{
  s32 *pages;
  unsigned char new_var;
  s32 (*handler)(void *, f32, f32);
  s32 result;
  s32 type_id;
  void *element;
  S_00610CA8 *manager;
  result = 0;
  manager = &D_L39_0024CD50;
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
  if (new_var || ((*((s32 (**)(void *, s32)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0x10)))(element, D_001DA4F8_sda) == 0))
  {
    element = 0;
  }
  if (element != 0)
  {
    type_id = (*((s32 (**)(void *)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0xC)))(element);
    handler = (void *) func_L01_00519700(&D_L39_0024CD60, type_id);
    if (handler != 0)
    {
      result = handler(element, arg_a, arg_b);
    }
  }
  return result;
}
/* localdecomp:end func_L39_00610CA8 */
