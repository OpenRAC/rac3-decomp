#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_003E8528(s32, s32 *);
extern s32 func_003E84B0(s32);
extern s32 func_003E8440(s32 arg0);
extern s32 func_003E8528(s32 arg0, s32 *arg1);
extern s32 func_003E84B0(s32 a);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003E9470();
extern void func_003E82F8();
extern s32 func_003E83C8();
extern s32 func_003E8EF0(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E9138(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E8AE8(s32, s32, s32, s32, s32, s32);
extern s32 func_003E9358(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E8E38(s32, s32, s32);
extern s32 func_003E8898(s32, f32, f32);
extern s32 func_003E8958(s32, s32);
extern s32 func_003E8A08(s32, s32, s32);
extern s32 func_003E8FE8(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E7838(s32, s32, s32);
extern s32 func_003E8630(s32, s32);
extern s32 func_003E8348(s32, s32);
extern s32 func_003E73B8(s32, f32, f32);
extern s32 func_003E81F0(s32, f32, f32);
extern s32 func_003E7D70(s32, s32);
extern s32 func_003E85A8();
extern void func_003E73A0(s32);
extern s32 func_003E73A8();
extern s32 func_003E7928(s32, s32, s32);
extern s32 func_003E7A18(s32, s32);
extern s32 func_003E8710(s32, s32);
extern s32 func_003E7E48(s32, s32);
extern s32 func_003E87B8(s32, s32, s32);
extern void func_003E9450();
extern s32 func_003E8D58(s32 arg0, s32 arg1, s32 arg2);
extern s32 func_003E9270(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E90B8(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E7680(s32, f32);
extern s32 func_003E7590(s32, f32, f32);
extern s32 func_003E7A18(s32 arg0, s32 arg1);
extern s32 func_003E7C90(s32, s32);
extern s32 func_003E7F20(s32, s32);
extern s32 func_003E7AC8(s32, s32);
extern s32 func_003E8C68(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003E8A58(s32, s32, s32, s32, s32);
extern s32 func_003E82D8(s32, s32);
extern s32 func_003E8E10(s32, s32, s32, s32, s32);
extern s32 func_003E8B98(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003E7760(s32, f32);
extern s32 func_003E7D70();
extern s32 func_003E7838();
extern s32 func_003E7C90();
extern s32 func_003E7FF8(s32, s32, s32, s32, s32);
extern s32 func_003E8100(s32, s32, s32);
extern s32 func_003E73A8(void);
/* --- end of declarations from other files --- */

extern f32 D_001D9688;
extern f32 D_001D968C;
extern s32 D_001D9690;
extern s32 D_001D9694;
extern f32 D_001D9698;
extern f32 D_001D969C;
extern f32 D_001D96A0;
extern f32 D_001D96A4;
extern f32 D_001D96B0;
extern f32 D_001D96B4;
extern void func_003E7268();
extern void func_00390C88(f32 *, f32 *, s32);
/* localdecomp:start func_003E73A0 */
extern s32 D_001D96B8;
/* Sets the size in bytes of the element about to be allocated. */
void func_003E73A0(s32 size) {
    D_001D96B8 = size;
}
/* localdecomp:end func_003E73A0 */

/* localdecomp:start func_003E73A8 */
extern s32 D_001D96B8;
/* Returns the size set for the element about to be allocated. */
s32 func_003E73A8(void) {
    return D_001D96B8;
}
/* localdecomp:end func_003E73A8 */

/* localdecomp:start func_003E73B0 */
/* Empty: does nothing and returns no defined value. */
s32 func_003E73B0(void) {
}
/* localdecomp:end func_003E73B0 */

/* localdecomp:start func_003E73B8 */
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern u8 func_003E9CF8_003E73B8[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E1E50;
extern S_003E1E50 D_001DA938;
extern u8 D_0031B7C8[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets its position in screen fractions. Returns the handler's result, or 0 when there is no
   element or handler. */
s32 func_003E73B8(s32 element_id, f32 x, f32 y) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E1E50 *manager;

    result = 0;
    manager = &D_001DA938;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003E9CF8_003E73B8)(D_0031B7C8, type_id);
        if (handler != 0) {
            result = handler(element, x, y);
        }
    }
    return result;
}
/* localdecomp:end func_003E73B8 */

LINKER_REMNANT("asm/remnants", func_003E74A0);

extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern u8 func_003E9DF8_003E74A8[];
extern s32 D_001D9668;
extern s32 D_001DA9C8[2];
/* localdecomp:start func_003E74A8 */
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern u8 func_003E9DF8_003E74A8[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E1F40;
extern S_003E1F40 D_001DA938_003E74A8;
extern s32 D_001DA9C8[2]; __asm__(".extern D_001DA9C8, 32");
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets the two bar thicknesses of an outline element. Returns the handler's result, or 0 when
   there is no element or handler. */
s32 func_003E74A8(s32 element_id, f32 bar_width, f32 bar_height) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E1F40 *manager;

    result = 0;
    manager = &D_001DA938_003E74A8;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003E9DF8_003E74A8)(D_001DA9C8, type_id);
        if (handler != 0) {
            result = handler(element, bar_width, bar_height);
        }
    }
    return result;
}
/* localdecomp:end func_003E74A8 */

/* localdecomp:start func_003E7590 */
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern u8 func_003E9CF8_003E7590[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2028;
extern S_003E2028 D_001DA938_003E7590;
extern u8 D_0031B978[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets the offset of its drop shadow. Returns the handler's result, or 0 when there is no
   element or handler. */
s32 func_003E7590(s32 element_id, f32 x_offset, f32 y_offset) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2028 *manager;

    result = 0;
    manager = &D_001DA938_003E7590;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003E9CF8_003E7590)(D_0031B978, type_id);
        if (handler != 0) {
            result = handler(element, x_offset, y_offset);
        }
    }
    return result;
}
/* localdecomp:end func_003E7590 */

LINKER_REMNANT("asm/remnants", func_003E7678);

/* localdecomp:start func_003E7680 */
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2118;
extern S_003E2118 D_001DA938_003E7680;
extern u8 D_001DA968[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   stores a float at +0x28 of a text box's data (probably the text scale). Returns the handler's
   result, or 0 when there is no element or handler. */
s32 func_003E7680(s32 element_id, f32 value)
{
  s32 *ready_manager;
  unsigned char element_missing;
  s32 (*handler)(void *, f32);
  s32 result;
  s32 type_id;
  void *element;
  S_003E2118 *manager;
  result = 0;
  manager = &D_001DA938_003E7680;
  if (manager->f4 != 0)
  {
    ready_manager = (s32 *) manager;
  }
  else
  {
    ready_manager = (s32 *) func_003E6C08(manager);
  }
  element = (void *) func_003E6378(func_003E6DE8(ready_manager), element_id);
  element_missing = element == 0;
  if (element_missing || ((*((s32 (**)(void *, s32)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0x10)))(element, D_001D9668) == 0))
  {
    element = 0;
  }
  if (element != 0)
  {
    type_id = (*((s32 (**)(void *)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0xC)))(element);
 do { } while (0);
    handler = (void *) func_003E9E80(D_001DA968, type_id);
    if (handler != 0)
    {
      result = handler(element, value);
    }
  }
  return result;
}
/* localdecomp:end func_003E7680 */

LINKER_REMNANT("asm/remnants", func_003E7758);

/* localdecomp:start func_003E7760 */
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern u8 func_003E9F08_003E7760[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E21F8;
extern S_003E21F8 D_001DA938_003E7760;
extern u8 D_0031BBB8[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets the animation frame of a model element. Returns the handler's result, or 0 when there is
   no element or handler. */
s32 func_003E7760(s32 element_id, f32 frame) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E21F8 *manager;

    result = 0;
    manager = &D_001DA938_003E7760;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003E9F08_003E7760)(D_0031BBB8, type_id);
        if (handler != 0) {
            result = handler(element, frame);
        }
    }
    return result;
}
/* localdecomp:end func_003E7760 */

/* localdecomp:start func_003E7838 */
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern u8 func_003E9F88_003E7838[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E22D0;
extern S_003E22D0 D_001DA938_003E7838;
extern u8 D_0031BC00[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets or clears bits of its flags word. Returns the handler's result, or 0 when there is no
   element or handler. */
s32 func_003E7838(s32 element_id, s32 mask, s32 set) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E22D0 *manager;

    result = 0;
    manager = &D_001DA938_003E7838;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003E9F88_003E7838)(D_0031BC00, type_id);
        if (handler != 0) {
            result = handler(element, mask, set);
        }
    }
    return result;
}
/* localdecomp:end func_003E7838 */

LINKER_REMNANT("asm/remnants", func_003E7920);

/* localdecomp:start func_003E7928 */
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern u8 func_003E9F88_003E7928[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E23C0;
extern S_003E23C0 D_001DA938_003E7928;
extern u8 D_0031BC90[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets its horizontal and vertical alignment (1 start, 2 end, 3 center). Returns the handler's
   result, or 0 when there is no element or handler. */
s32 func_003E7928(s32 element_id, s32 horizontal, s32 vertical) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E23C0 *manager;

    result = 0;
    manager = &D_001DA938_003E7928;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003E9F88_003E7928)(D_0031BC90, type_id);
        if (handler != 0) {
            result = handler(element, horizontal, vertical);
        }
    }
    return result;
}
/* localdecomp:end func_003E7928 */

LINKER_REMNANT("asm/remnants", func_003E7A10);

/* localdecomp:start func_003E7A18 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E24B0;
extern S_003E24B0 D_001DA938_003E7A18[];
extern void *func_003E6C08();
extern s32 func_003E6DE8();
extern s32 func_003E6378();
extern s32 D_001D96D0;
extern void func_003EDAD0(void *p, s32, s32);
/* Finds the element by id on the current GUI page and shows or hides it (flag 1). Returns 1 when
   the element exists, else 0. */
s32 func_003E7A18(s32 element_id, s32 on) {
    S_003E24B0 *ready_manager;
    S_003E24B0 *manager;
    void *found;
    void *element;
    s32 result = 0;
    manager = D_001DA938_003E7A18;
    if (manager->x4) ready_manager = manager;
    else ready_manager = func_003E6C08(manager);
    found = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, D_001D96D0) != 0) ? found : 0;
    if (element != 0) {
        result = 1;
        func_003EDAD0(element, 1, on);
    }
    return result;
}
/* localdecomp:end func_003E7A18 */

/* localdecomp:start func_003E7AC8 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E2560;
extern S_003E2560 D_001DA938_003E7AC8[];
extern void *func_003E6C08();
extern s32 func_003E6DE8();
extern s32 func_003E6378();
extern s32 D_001D96D0;
extern void func_003EDAD0(void *p, s32, s32);
/* Finds the element by id on the current GUI page and turns the drop shadow on or off for it
   (flag 0x40). Returns 1 when the element exists, else 0. */
s32 func_003E7AC8(s32 element_id, s32 on) {
    S_003E2560 *ready_manager;
    S_003E2560 *manager;
    void *found;
    void *element;
    s32 result = 0;
    manager = D_001DA938_003E7AC8;
    if (manager->x4) ready_manager = manager;
    else ready_manager = func_003E6C08(manager);
    found = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, D_001D96D0) != 0) ? found : 0;
    if (element != 0) {
        result = 1;
        func_003EDAD0(element, 0x40, on);
    }
    return result;
}
/* localdecomp:end func_003E7AC8 */

LINKER_REMNANT("asm/remnants", func_003E7B78);

/* localdecomp:start func_003E7B80 */
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern u8 func_003EA108_003E7B80[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2618;
extern S_003E2618 D_001DA938_003E7B80;
extern u8 D_0031BD20[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   returns its bounding rectangle in screen fractions. Returns the handler's result, or 0 when
   there is no element or handler. */
s32 func_003E7B80(s32 element_id, s32 out_left, s32 out_top, s32 out_right, s32 out_bottom) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2618 *manager;

    result = 0;
    manager = &D_001DA938_003E7B80;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003EA108_003E7B80)(D_0031BD20, type_id);
        if (handler != 0) {
            result = handler(element, out_left, out_top, out_right, out_bottom);
        }
    }
    return result;
}
/* localdecomp:end func_003E7B80 */

LINKER_REMNANT("asm/remnants", func_003E7C88);

/* localdecomp:start func_003E7C90 */
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern u8 func_003EA188_003E7C90[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_3E2728;
extern S_3E2728 D_001DA938_003E7C90;
extern u8 D_0031B8A0[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets the string it shows. The pointer is kept, not copied. Returns the handler's result, or 0
   when there is no element or handler. */
s32 func_003E7C90(s32 element_id, s32 text) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_3E2728 *manager;

    result = 0;
    manager = &D_001DA938_003E7C90;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003EA188_003E7C90)(D_0031B8A0, type_id);
        if (handler != 0) {
            result = handler(element, text);
        }
    }
    return result;
}
/* localdecomp:end func_003E7C90 */

LINKER_REMNANT("asm/remnants", func_003E7D68);

/* localdecomp:start func_003E7D70 */
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern u8 func_003EA288_003E7D70[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2808;
extern S_003E2808 D_001DA938_003E7D70;
extern u8 D_0031B930[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets its RGBA color. Returns the handler's result, or 0 when there is no element or handler. */
s32 func_003E7D70(s32 element_id, s32 colour) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2808 *manager;

    result = 0;
    manager = &D_001DA938_003E7D70;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003EA288_003E7D70)(D_0031B930, type_id);
        if (handler != 0) {
            result = handler(element, colour);
        }
    }
    return result;
}
/* localdecomp:end func_003E7D70 */

/* localdecomp:start func_003E7E48 */
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern u8 func_003EA288_003E7E48[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E28E0;
extern S_003E28E0 D_001DA938_003E7E48;
extern u8 D_0031BA50[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets the sprite a sprite element shows. Returns the handler's result, or 0 when there is no
   element or handler. */
s32 func_003E7E48(s32 element_id, s32 sprite) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E28E0 *manager;

    result = 0;
    manager = &D_001DA938_003E7E48;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003EA288_003E7E48)(D_0031BA50, type_id);
        if (handler != 0) {
            result = handler(element, sprite);
        }
    }
    return result;
}
/* localdecomp:end func_003E7E48 */

/* localdecomp:start func_003E7F20 */
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern void *func_003EA308();
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E29B8;
extern S_003E29B8 D_001DA938_003E7F20;
extern u8 D_001DA9E8[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets the font of a text or text box element. Returns the handler's result, or 0 when there is
   no element or handler. */
s32 func_003E7F20(s32 element_id, s32 font)
{
  s32 *ready_manager;
  s32 (*handler)(void *, s32);
  s32 result;
  s32 type_id;
  void *element;
  S_003E29B8 *manager;
  result = 0;
  manager = &D_001DA938_003E7F20;
  if (manager->f4 != 0)
  {
    ready_manager = (s32 *) manager;
  }
  else
  {
    ready_manager = (s32 *) func_003E6C08(manager);
  }
  element = (void *) func_003E6378(func_003E6DE8(ready_manager), element_id);
  if ((element == 0) || ((*((s32 (**)(void *, s32)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0x10)))(element, D_001D9668) == 0))
  {
    element = 0;
  }
  if (element != 0)
  {
 do { type_id = (*((s32 (**)(void *)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0xC)))(element); } while (0);
    handler = (void *) func_003EA308(D_001DA9E8, type_id);
    if (handler != 0)
    {
      result = handler(element, font);
    }
  }
  return result;
}
/* localdecomp:end func_003E7F20 */

/* localdecomp:start func_003E7FF8 */
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern u8 func_003EA390_003E7FF8[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2A90;
extern S_003E2A90 D_001DA938_003E7FF8;
extern u8 D_0031BD68[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets the four corner colors of a sprite element. Returns the handler's result, or 0 when there
   is no element or handler. */
s32 func_003E7FF8(s32 element_id, s32 colour0, s32 colour1, s32 colour2, s32 colour3) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2A90 *manager;

    result = 0;
    manager = &D_001DA938_003E7FF8;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003EA390_003E7FF8)(D_0031BD68, type_id);
        if (handler != 0) {
            result = handler(element, colour0, colour1, colour2, colour3);
        }
    }
    return result;
}
/* localdecomp:end func_003E7FF8 */

/* localdecomp:start func_003E8100 */
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern u8 func_003EA410_003E8100[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2B98;
extern S_003E2B98 D_001DA938_003E8100;
extern u8 D_0031BB70[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets a model element's model table (+0x44) and the model's index in it (+0x40). Returns the
   handler's result, or 0 when there is no element or handler. */
s32 func_003E8100(s32 element_id, s32 model_table, s32 model_index) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2B98 *manager;

    result = 0;
    manager = &D_001DA938_003E8100;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003EA410_003E8100)(D_0031BB70, type_id);
        if (handler != 0) {
            result = handler(element, model_table, model_index);
        }
    }
    return result;
}
/* localdecomp:end func_003E8100 */

LINKER_REMNANT("asm/remnants", func_003E81E8);

/* localdecomp:start func_003E81F0 */
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern u8 func_003E9CF8_003E81F0[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2C88;
extern S_003E2C88 D_001DA938_003E81F0;
extern u8 D_0031B858[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets its width and height in screen fractions. Returns the handler's result, or 0 when there
   is no element or handler. */
s32 func_003E81F0(s32 element_id, f32 width, f32 height) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2C88 *manager;

    result = 0;
    manager = &D_001DA938_003E81F0;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003E9CF8_003E81F0)(D_0031B858, type_id);
        if (handler != 0) {
            result = handler(element, width, height);
        }
    }
    return result;
}
/* localdecomp:end func_003E81F0 */

LINKER_REMNANT("asm/remnants", func_003E82D8);

/* localdecomp:start func_003E82F8 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_3E2D90;
extern S_3E2D90 D_001DA938_003E82F8;
extern void *func_003E6C08();
extern void func_003E6E10();
/* Selects which of the GUI manager's contexts is current; page and element lookups go through
   it. */
void func_003E82F8(s32 index) {
    S_3E2D90 *manager;
    if (D_001DA938_003E82F8.x4) manager = &D_001DA938_003E82F8;
    else manager = func_003E6C08(&D_001DA938_003E82F8);
    func_003E6E10(manager, index);
}
/* localdecomp:end func_003E82F8 */

LINKER_REMNANT("asm/remnants", func_003E8340);

/* localdecomp:start func_003E8348 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_3E2DE0;
extern S_3E2DE0 D_001DA938_003E8348;
extern void *func_003E6C08();
extern s32 func_003E6DE8();
extern s32 func_003E5CE8(s32, s32, s32);
/* Puts the element with the given id into a numbered slot (0-34) of the current page. Returns 1
   when done, 0 when the slot is taken or the element does not exist. */
s32 func_003E8348(s32 slot, s32 element_id) {
    S_3E2DE0 *manager;
    s32 result = 0;
    s32 page;
    if (D_001DA938_003E8348.x4) manager = &D_001DA938_003E8348;
    else manager = func_003E6C08(&D_001DA938_003E8348);
    page = func_003E6DE8(manager);
    if (page) result = func_003E5CE8(page, slot, element_id);
    return result;
}
/* localdecomp:end func_003E8348 */

/* localdecomp:start func_003E83C8 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_3E2E60;
extern S_3E2E60 D_001DA938_003E83C8;
extern void *func_003E6C08();
extern s32 func_003E6DE8();
extern s32 func_003E62C8();
/* Queues a screen to replace the one whose callbacks are running now, on the current page.
   Returns 1 when queued, else 0. */
s32 func_003E83C8(s32 screen) {
    S_3E2E60 *manager;
    s32 result = 0;
    s32 page;
    if (D_001DA938_003E83C8.x4) manager = &D_001DA938_003E83C8;
    else manager = func_003E6C08(&D_001DA938_003E83C8);
    page = func_003E6DE8(manager);
    if (page) result = func_003E62C8(page, screen);
    return result;
}
/* localdecomp:end func_003E83C8 */

LINKER_REMNANT("asm/remnants", func_003E8438);

/* localdecomp:start func_003E8440 */
extern s32 func_003E6210(s32, s32);
s32 *func_003E6C08_003E8440(s32 *);                  /* extern */
s32 func_003E6DE8_003E8440(s32 *);                       /* extern */
typedef struct { u8 pad0[0x4]; s32 f4; } S_001DA9B8_003E2ED8;
extern S_001DA9B8_003E2ED8 D_001DA938_003E8440[];

/* Queues a screen in a free screen place of the current page. Returns the place's index, or -1. */
s32 func_003E8440(s32 screen) {
    s32 *manager;
    s32 page;
    s32 place;

    place = -1;
    if (D_001DA938_003E8440->f4 != 0) {
        manager = D_001DA938_003E8440;
    } else {
        manager = func_003E6C08_003E8440(D_001DA938_003E8440);
    }
    page = func_003E6DE8_003E8440(manager);
    if (page != 0) {
        place = func_003E6210(page, screen);
    }
    return place;
}
/* localdecomp:end func_003E8440 */

/* localdecomp:start func_003E84B0 */
typedef struct { s32 a; s32 b; } S_3E2F48;
extern S_3E2F48 D_001DA938_003E84B0[];
extern void *func_003E6C08();
extern s32 func_003E6DE8();
extern s32 func_003E6398(void *, s32);
static inline S_3E2F48 *get_3E2F48(void) {
    S_3E2F48 *p = D_001DA938_003E84B0;
    if (p->b != 0) return p;
    return func_003E6C08();
}
/* Asks the screen in the given place of the current page to close and drops any screen queued
   behind it. Returns 1 when a request was made, else 0. */
s32 func_003E84B0(s32 place) {
    s32 result = 0;
    void *page = func_003E6DE8(get_3E2F48());
    if (page != 0) result = func_003E6398(page, place);
    return result;
}
/* localdecomp:end func_003E84B0 */

LINKER_REMNANT("asm/remnants", func_003E8520);

/* localdecomp:start func_003E8528 */
s32 func_003E5CD0(s32, s32);                        /* extern */
s32 *func_003E6C08_003E8528(s32 *);                  /* extern */
s32 func_003E6DE8_003E8528(s32 *);                       /* extern */
typedef struct { u8 pad0[0x4]; s32 f4; } S_001DA9B8_003E2FC0;
extern S_001DA9B8_003E2FC0 D_001DA938_003E8528[];

/* Writes the screen running in the given place of the current page to *arg1. Returns 0 when
   there is no current page, else 1. */
s32 func_003E8528(s32 place, s32 *out_screen) {
    s32 *manager;
    s32 page;
    s32 result;

    result = 0;
    if (D_001DA938_003E8528->f4 != 0) {
        manager = D_001DA938_003E8528;
    } else {
        manager = func_003E6C08_003E8528(D_001DA938_003E8528);
    }
    page = func_003E6DE8_003E8528(manager);
    if (page != 0) {
        result = 1;
        *out_screen = func_003E5CD0(page, place);
    }
    return result;
}
/* localdecomp:end func_003E8528 */

/* localdecomp:start func_003E85A8 */
typedef struct { s32 a; s32 b; } S_3E3040;
extern S_3E3040 D_001DA938_003E85A8[];
extern void *func_003E6C08();
extern s32 func_003E6DE8();
extern void func_003E5DC0(void *, s32);
/* Releases a numbered slot of the current page, dropping its reference to the element. Returns 1
   when there is a current page. */
s32 func_003E85A8(s32 slot) {
    S_3E3040 *manager = D_001DA938_003E85A8;
    void *page;
    s32 result = 0;
    { S_3E3040 *ready_manager; if (manager->b != 0) ready_manager = manager; else ready_manager = func_003E6C08(); page = func_003E6DE8(ready_manager); }
    if (page) { func_003E5DC0(page, slot); result = 1; }
    return result;
}
/* localdecomp:end func_003E85A8 */

LINKER_REMNANT("asm/remnants", func_003E8618);

/* localdecomp:start func_003E8630 */
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern u8 func_003EA288_003E8630[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E30C8;
extern S_003E30C8 D_001DA938_003E8630;
extern u8 D_0031BA98[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   adds a child element to a container. Returns the handler's result, or 0 when there is no
   element or handler. */
s32 func_003E8630(s32 container_id, s32 child_id) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 type_id;
    void *container;
    S_003E30C8 *manager;

    result = 0;
    manager = &D_001DA938_003E8630;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    container = (void *)func_003E6378(func_003E6DE8(ready_manager), container_id);
    if ((container == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)container + 8)) + 0x10))(container, D_001D9668) == 0)) {
        container = 0;
    }
    if (container != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)container + 8)) + 0xC))(container);
        handler = (void *)((void *(*)(void *, s32))func_003EA288_003E8630)(D_0031BA98, type_id);
        if (handler != 0) {
            result = handler(container, child_id);
        } else {
            result = 0;
        }
    }
    return result;
}
/* localdecomp:end func_003E8630 */

/* localdecomp:start func_003E8710 */
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern s32 D_001D9760;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E31A8;
extern S_003E31A8 D_001DA938_003E8710;
/* Finds the sprite element by id and stores a pointer at its +0x50, the object its sprite
   changes drive (probably an animation player). Returns 1 when found. */
s32 func_003E8710(s32 element_id, s32 player) {
    s32 *ready_manager;
    s32 result;
    void *found;
    void *element;
    S_003E31A8 *manager;

    result = 0;
    manager = &D_001DA938_003E8710;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    found = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, D_001D9760) != 0) ? found : 0;
    if (element != 0) {
        *(s32 *)((u8 *)element + 0x50) = player;
        result = 1;
    }
    return result;
}
/* localdecomp:end func_003E8710 */

/* localdecomp:start func_003E87B8 */
void *func_003E6378_003E87B8(s32, s32);                      /* extern */
s32 *func_003E6C08_003E87B8(s32 *);                  /* extern */
s32 func_003E6DE8_003E87B8(s32 *);                       /* extern */
s32 func_003E7838(s32, s32, s32);
void func_003EFE98(void *, s32);
extern s32 D_001D9760;
typedef struct { u8 pad0[0x4]; s32 f4; } S_001DA9B8_003E3250;
extern S_001DA9B8_003E3250 D_001DA938_003E87B8[];

/* For a sprite element, sets or clears flag 0x8000 and stores a byte at +0x4C (0 becomes 1);
   with the flag set a sprite change is deferred, so this probably configures animated sprite
   changes. Returns 1 when the element is a sprite. */
s32 func_003E87B8(s32 element_id, s32 on, s32 value) {
    s32 *manager;
    s32 result;
    void *element;

    result = 0;
    if (D_001DA938_003E87B8->f4 != 0) {
        manager = D_001DA938_003E87B8;
    } else {
        manager = func_003E6C08_003E87B8(D_001DA938_003E87B8);
    }
    element = func_003E6378_003E87B8(func_003E6DE8_003E87B8(manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)((*(void **)((u8 *)(element) + 8))) + 0x10))(element, D_001D9760) == 0)) {
        element = 0;
    }
    if (element != 0) {
        result = 1;
        func_003E7838(element_id, 0x8000, on);
        func_003EFE98(element, value);
    }
    return result;
}
/* localdecomp:end func_003E87B8 */

LINKER_REMNANT("asm/remnants", func_003E8888);

/* localdecomp:start func_003E8898 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E3330;
extern S_003E3330 D_001DA938_003E8898[];
extern void *func_003E6C08();
extern s32 func_003E6DE8();
extern s32 func_003E6378();
extern s32 D_001D9790;
extern void func_003EFFE8(void *p, f32, f32);
/* For a text element, sets the width its text is fitted to and the smallest scale it may shrink
   to. Returns 1 when found. */
s32 func_003E8898(s32 element_id, f32 width, f32 min_scale) {
    S_003E3330 *ready_manager;
    S_003E3330 *manager;
    void *found;
    void *element;
    s32 result = 0;
    manager = D_001DA938_003E8898;
    if (manager->x4) ready_manager = manager;
    else ready_manager = func_003E6C08(manager);
    found = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, D_001D9790) != 0) ? found : 0;
    if (element != 0) {
        result = 1;
        func_003EFFE8(element, width, min_scale);
    }
    return result;
}
/* localdecomp:end func_003E8898 */

LINKER_REMNANT("asm/remnants", func_003E8950);

/* localdecomp:start func_003E8958 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E33F0;
extern S_003E33F0 D_001DA938_003E8958[];
extern void *func_003E6C08();
extern s32 func_003E6DE8();
extern s32 func_003E6378();
extern s32 D_001D9790;
extern void func_003EFFA0(u8 *p, u8, s32);
/* For a text element, turns shrinking to the fit width on or off. Returns 1 when found. */
s32 func_003E8958(s32 element_id, s32 on) {
    S_003E33F0 *ready_manager;
    S_003E33F0 *manager;
    void *found;
    void *element;
    s32 result = 0;
    manager = D_001DA938_003E8958;
    if (manager->x4) ready_manager = manager;
    else ready_manager = func_003E6C08(manager);
    found = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, D_001D9790) != 0) ? found : 0;
    if (element != 0) {
        result = 1;
        func_003EFFA0(element, 1, on);
    }
    return result;
}
/* localdecomp:end func_003E8958 */

/* localdecomp:start func_003E8A08 */
s32 func_003E8630(s32, s32);
/* Adds two child elements to a container, trying every one. Returns 1 only if all were added. */
s32 func_003E8A08(s32 container_id, s32 child1_id, s32 child2_id) {
    s32 first_added = func_003E8630(container_id, child1_id) != 0;
    s32 second_added = func_003E8630(container_id, child2_id) != 0;
    return first_added & second_added;
}
/* localdecomp:end func_003E8A08 */

/* localdecomp:start func_003E8A58 */
extern s32 func_003E8630();
/* Adds four child elements to a container, trying every one. Returns 1 only if all were added. */
s32 func_003E8A58(s32 container_id, s32 child1_id, s32 child2_id, s32 child3_id, s32 child4_id) {
    s32 all_added;
    s32 added;
    all_added = func_003E8630(container_id, child1_id) != 0;
    added = func_003E8630(container_id, child2_id) != 0;
    all_added = all_added & added;
    added = func_003E8630(container_id, child3_id) != 0;
    all_added = all_added & added;
    added = func_003E8630(container_id, child4_id) != 0;
    return all_added & added;
}
/* localdecomp:end func_003E8A58 */

/* localdecomp:start func_003E8AE8 */
extern s32 func_003E8630();
/* Adds five child elements to a container, trying every one. Returns 1 only if all were added. */
s32 func_003E8AE8(s32 container_id, s32 child1_id, s32 child2_id, s32 child3_id, s32 child4_id, s32 child5_id) {
    s32 all_added;
    s32 added;
    all_added = func_003E8630(container_id, child1_id) != 0;
    added = func_003E8630(container_id, child2_id) != 0;
    all_added = all_added & added;
    added = func_003E8630(container_id, child3_id) != 0;
    all_added = all_added & added;
    added = func_003E8630(container_id, child4_id) != 0;
    all_added = all_added & added;
    added = func_003E8630(container_id, child5_id) != 0;
    return all_added & added;
}
/* localdecomp:end func_003E8AE8 */

/* localdecomp:start func_003E8B98 */
extern s32 func_003E8630();
/* Adds six child elements to a container, trying every one. Returns 1 only if all were added. */
s32 func_003E8B98(s32 container_id, s32 child1_id, s32 child2_id, s32 child3_id, s32 child4_id, s32 child5_id, s32 child6_id) {
    s32 all_added;
    s32 added;
    all_added = func_003E8630(container_id, child1_id) != 0;
    added = func_003E8630(container_id, child2_id) != 0;
    all_added = all_added & added;
    added = func_003E8630(container_id, child3_id) != 0;
    all_added = all_added & added;
    added = func_003E8630(container_id, child4_id) != 0;
    all_added = all_added & added;
    added = func_003E8630(container_id, child5_id) != 0;
    all_added = all_added & added;
    added = func_003E8630(container_id, child6_id) != 0;
    return all_added & added;
}
/* localdecomp:end func_003E8B98 */

/* localdecomp:start func_003E8C68 */
extern s32 func_003E8630(s32, s32);
/* Adds seven child elements to a container, trying every one. Returns 1 only if all were added. */
s32 func_003E8C68(s32 container_id, s32 child1_id, s32 child2_id, s32 child3_id, s32 child4_id, s32 child5_id, s32 child6_id, s32 child7_id) {
    s32 all_added;
    s32 added;
    all_added = func_003E8630(container_id, child1_id) != 0;
    added = func_003E8630(container_id, child2_id) != 0; all_added = all_added & added;
    added = func_003E8630(container_id, child3_id) != 0; all_added = all_added & added;
    added = func_003E8630(container_id, child4_id) != 0; all_added = all_added & added;
    added = func_003E8630(container_id, child5_id) != 0; all_added = all_added & added;
    added = func_003E8630(container_id, child6_id) != 0; all_added = all_added & added;
    added = func_003E8630(container_id, child7_id) != 0; all_added = all_added & added;
    return all_added;
}
/* localdecomp:end func_003E8C68 */

/* localdecomp:start func_003E8D58 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E37F0;
extern S_003E37F0 D_001DA938_003E8D58[];
extern void *func_003E6C08();
extern s32 func_003E6DE8();
extern s32 func_003E6378();
extern s32 D_001D9700;
extern void func_003EE160(void *p, s32, s32);
/* For a container element, sets or clears bits of the flag byte in its child list (bit 0 clips
   the children to the container). Returns 1 when found. */
s32 func_003E8D58(s32 element_id, s32 mask, s32 set) {
    S_003E37F0 *ready_manager;
    S_003E37F0 *manager;
    void *found;
    void *element;
    s32 result = 0;
    manager = D_001DA938_003E8D58;
    if (manager->x4) ready_manager = manager;
    else ready_manager = func_003E6C08(manager);
    found = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, D_001D9700) != 0) ? found : 0;
    if (element != 0) {
        result = 1;
        func_003EE160(element, mask, set);
    }
    return result;
}
/* localdecomp:end func_003E8D58 */

LINKER_REMNANT("asm/remnants", func_003E8E10);

/* localdecomp:start func_003E8E18 */
extern s32 func_003E8D58(s32 arg0, s32 arg1, s32 arg2);
 
/* Turns clipping of a container's children to its rectangle on or off. */
void func_003E8E18(void *container_id, s32 on) {
    func_003E8D58(container_id, 1, on);
}
/* localdecomp:end func_003E8E18 */

/* localdecomp:start func_003E8E38 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E38D0;
extern S_003E38D0 D_001DA938_003E8E38[];
extern void *func_003E6C08();
extern s32 func_003E6DE8();
extern s32 func_003E6378();
extern s32 D_001D97C0;
extern s32 func_003F0BE8(u8 *arg0, s32, s32);
/* For a text box element, sets its alignment: horizontal 0 left or 1 center, vertical 0 top or 1
   middle. Returns 1 when the element is a text box, whatever the values. */
s32 func_003E8E38(s32 element_id, s32 horizontal, s32 vertical) {
    S_003E38D0 *ready_manager;
    S_003E38D0 *manager;
    void *found;
    void *element;
    s32 result = 0;
    manager = D_001DA938_003E8E38;
    if (manager->x4) ready_manager = manager;
    else ready_manager = func_003E6C08(manager);
    found = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, D_001D97C0) != 0) ? found : 0;
    if (element != 0) {
        result = 1;
        func_003F0BE8(element, horizontal, vertical);
    }
    return result;
}
/* localdecomp:end func_003E8E38 */

/* localdecomp:start func_003E8EF0 */
extern s32 func_003E5090();
extern s32 func_00392A18();
extern s32 func_003E8100(s32, s32, s32);
extern s32 func_003E7D70(s32, s32);
extern s32 func_003E81F0(s32, f32, f32);
extern s32 func_003E73B8(s32, f32, f32);
extern s32 func_003E7760(s32, f32);
/* Creates a model element and sets its model, color, size, position and frame. Returns 1 only if
   every step succeeded. */
s32 func_003E8EF0(s32 element_id, s32 model_index, s32 colour, f32 x, f32 y, f32 width, f32 height, f32 frame) {
    s32 created = func_003E5090(element_id);
    s32 ok = func_003E8100(element_id, func_00392A18(), model_index) != 0;
    s32 step_ok;
    if (!created) ok = 0;
    step_ok = func_003E7D70(element_id, colour) != 0;
    ok = ok & step_ok;
    step_ok = func_003E81F0(element_id, width, height) != 0;
    ok = ok & step_ok;
    step_ok = func_003E73B8(element_id, x, y) != 0;
    ok = ok & step_ok;
    step_ok = func_003E7760(element_id, frame) != 0;
    return ok & step_ok;
}
/* localdecomp:end func_003E8EF0 */

/* localdecomp:start func_003E8FE8 */
extern s32 func_003E5360();
extern s32 func_003E7C90(s32, s32);
extern s32 func_003E7D70(s32, s32);
extern s32 func_003E81F0(s32, f32, f32);
extern s32 func_003E73B8(s32, f32, f32);
/* Creates a text element and sets its string, color, size and position. Returns 1 only if every
   step succeeded. */
s32 func_003E8FE8(s32 element_id, s32 text, s32 colour, f32 x, f32 y, f32 width, f32 height) {
    s32 created = func_003E5360(element_id);
    s32 ok = func_003E7C90(element_id, text) != 0;
    s32 step_ok;
    if (!created) ok = 0;
    step_ok = func_003E7D70(element_id, colour) != 0;
    ok = ok & step_ok;
    step_ok = func_003E81F0(element_id, width, height) != 0;
    ok = ok & step_ok;
    step_ok = func_003E73B8(element_id, x, y) != 0;
    return ok & step_ok;
}
/* localdecomp:end func_003E8FE8 */

/* localdecomp:start func_003E90B8 */
extern s32 func_003E8FE8(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E7590(s32, f32, f32);
/* Creates a text element with a drop shadow at the given offset. Returns 1 only if it was
   created and the shadow set up. */
s32 func_003E90B8(s32 element_id, s32 text, s32 colour, f32 x, f32 y, f32 width, f32 height, f32 shadow_x, f32 shadow_y) {
    s32 ok;
    s32 flag_ok;
    s32 created;
    created = func_003E8FE8(element_id, text, colour, x, y, width, height);
    ok = func_003E7590(element_id, shadow_x, shadow_y) != 0;
    if (created == 0) ok = 0;
    flag_ok = ((s32 (*)(s32, s32, s32))func_003E7838)(element_id, 0x40, 1) != 0;
    return ok & flag_ok;
}
/* localdecomp:end func_003E90B8 */

/* localdecomp:start func_003E9138 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E3BD0;
extern S_003E3BD0 D_001DA938_003E9138[];
extern void *func_003E6C08();
extern s32 func_003E6DE8();
extern s32 func_003E6378();
extern s32 func_003E51F8(s32);
extern s32 D_001D9760;
/* Creates a sprite element, sets its position, color, size and sprite, and clears its halfword
   at +0x4A. Returns 1 only if every step succeeded. */
s32 func_003E9138(s32 element_id, s32 colour, s32 sprite, f32 x, f32 y, f32 width, f32 height) {
    S_003E3BD0 *manager;
    S_003E3BD0 *ready_manager;
    void *found;
    void *element;
    s32 ok;
    s32 step_ok;
    ok = func_003E51F8(element_id);
    step_ok = func_003E73B8(element_id, x, y) != 0;
    if (!ok) step_ok = 0;
    ok = step_ok;
    step_ok = func_003E7D70(element_id, colour) != 0;
    ok = ok & step_ok;
    step_ok = func_003E81F0(element_id, width, height) != 0;
    ok = ok & step_ok;
    step_ok = func_003E7E48(element_id, sprite) != 0;
    ok = ok & step_ok;
    manager = D_001DA938_003E9138;
    if (manager->x4) ready_manager = manager;
    else ready_manager = func_003E6C08(manager);
    found = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, D_001D9760) != 0) ? found : 0;
    *(s16 *)((u8 *)element + 0x4A) = 0;
    return ok;
}
/* localdecomp:end func_003E9138 */

/* localdecomp:start func_003E9270 */
extern s32 func_003EA610();
extern s32 func_003E73B8(s32, f32, f32);
extern s32 func_003E7D70(s32, s32);
extern s32 func_003E81F0(s32, f32, f32);
extern s32 func_003E74A8(s32, f32, f32);
/* Creates an outline element (a rectangle drawn as four bars) and sets its position, color, size
   and bar thickness. Returns 1 only if every step succeeded. */
s32 func_003E9270(s32 element_id, s32 colour, f32 x, f32 y, f32 width, f32 height, f32 bar_width, f32 bar_height) {
    s32 created = func_003EA610(element_id);
    s32 ok = func_003E73B8(element_id, x, y) != 0;
    s32 step_ok;
    if (!created) ok = 0;
    step_ok = func_003E7D70(element_id, colour) != 0;
    ok = ok & step_ok;
    step_ok = func_003E81F0(element_id, width, height) != 0;
    ok = ok & step_ok;
    step_ok = func_003E74A8(element_id, bar_width, bar_height) != 0;
    return ok & step_ok;
}
/* localdecomp:end func_003E9270 */

/* localdecomp:start func_003E9358 */
extern s32 func_003EA778();
extern s32 func_003E73B8(s32, f32, f32);
extern s32 func_003E7D70(s32, s32);
extern s32 func_003E81F0(s32, f32, f32);
extern s32 func_003E7C90(s32, s32);
extern s32 func_003E7680(s32, f32);
/* Creates a text box element and sets its position, color, size, string and the float at +0x28
   (probably the text scale). Returns 1 only if every step succeeded. */
s32 func_003E9358(s32 element_id, s32 text, s32 colour, f32 x, f32 y, f32 width, f32 height, f32 scale) {
    s32 created = func_003EA778(element_id);
    s32 ok = func_003E73B8(element_id, x, y) != 0;
    s32 step_ok;
    if (!created) ok = 0;
    step_ok = func_003E7D70(element_id, colour) != 0;
    ok = ok & step_ok;
    step_ok = func_003E81F0(element_id, width, height) != 0;
    ok = ok & step_ok;
    step_ok = func_003E7C90(element_id, text) != 0;
    ok = ok & step_ok;
    step_ok = func_003E7680(element_id, scale) != 0;
    return ok & step_ok;
}
/* localdecomp:end func_003E9358 */

/* localdecomp:start func_003E9450 */
extern void func_003B5060();
 
/* Calls func_003B5060. */
void func_003E9450(void) {
    func_003B5060();
}
/* localdecomp:end func_003E9450 */

extern u8 D_001D96BC;
extern s32 D_001D9700;
extern s32 D_001D9730;
extern s32 D_001D9760;
extern s32 D_001D9790;
extern s32 D_001D97C0;
extern s32 D_001D97F0;
extern s32 D_001DA948[2];
extern s32 D_001DA968_003E9470[2];
extern s32 D_001DA988[2];
extern s32 D_001DA9A8[2];
extern s32 D_001DA9C8[2];
extern s32 D_001DA9E8_003E9470[2];
extern u8 D_0031B7C8[];
extern u8 D_0031B810[];
extern u8 D_0031B858[];
extern u8 D_0031B8A0[];
extern u8 D_0031B8E8[];
extern u8 D_0031B930[];
extern u8 D_0031B978[];
extern u8 D_0031B9C0[];
extern u8 D_0031BA08[];
extern u8 D_0031BA50[];
extern u8 D_0031BA98[];
extern u8 D_0031BAE0[];
extern u8 D_0031BB28[];
extern u8 D_0031BB70[];
extern u8 D_0031BBB8[];
extern u8 D_0031BC00[];
extern u8 D_0031BC48[];
extern u8 D_0031BC90[];
extern u8 D_0031BCD8[];
extern u8 D_0031BD20[];
extern u8 D_0031BD68[];
extern u8 D_0031BDB0[];
extern s32 func_003EA948_003E9470(void *, s32, void *);
extern s32 func_003EAA80_003E9470(void *, s32, void *);
extern s32 func_003EABA0_003E9470(void *, s32, void *);
extern s32 func_003EAD28_003E9470(void *, s32, void *);
extern s32 func_003EAE60_003E9470(void *, s32, void *);
extern s32 func_003EAF98_003E9470(void *, s32, void *);
extern s32 func_003EB138_003E9470(void *, s32, void *);
extern s32 func_003EB348_003E9470(void *, s32, void *);
extern s32 func_003EB468_003E9470(void *, s32, void *);
extern s32 func_003EB700_003E9470(void *, s32, void *);
extern s32 func_003EBBE8_003E9470(void *, s32, void *);
extern s32 func_003EBD20(void *, s32, void *);
extern s32 func_003EBF20_003E9470(void *, s32, void *);
extern s32 func_003EC618_003E9470(void *, s32, void *);
extern s32 func_003EC740_003E9470(void *, s32, void *);
extern s32 func_003ECEC8_003E9470(void *, s32, void *);
extern s32 func_003ED360_003E9470(void *, s32, void *);
extern s32 func_003ED4D8_003E9470(void *, s32, void *);
extern s32 func_003EA8E0(u8 *p, f32 a, f32 b);
extern s32 func_003EAA18(u8 *p, s32 a, s32 b);
extern s32 func_003EAB50(u8 *p, s32 a);
extern s32 func_003EAC70(u8 *p, f32 a, f32 b);
extern s32 func_003EACD8(u8 *p, s32 a);
extern s32 func_003EADF8(u8 *p, s32 a, s32 b);
extern s32 func_003EAF30(u8 *p, s32 a, u8 *out);
extern s32 func_003EB068(u8 *p, s32 a, s32 b);
extern s32 func_003EB0D0(u8 *p, s32 a, s32 b);
extern s32 func_003EB208(u8 *p, f32 a, f32 b);
extern s32 func_003EB270(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 func_003EB418(u8 *p, s32 a);
extern s32 func_003EB540(u8 *p, f32 a, f32 b);
extern s32 func_003EB5B0(u8 *p, s32 a, s32 b);
extern s32 func_003EB618(u8 *p, s32 a);
extern s32 func_003EB670(u8 *p, s32 a, s16 b, s16 c, s32 d);
extern s32 func_003EB7D0(u8 *p, f32 a, f32 b);
extern s32 func_003EB840(u8 *p, s32 a);
extern s32 func_003EB898(u8 *p, s32 a, s32 b);
extern s32 func_003EB900(u8 *p, s32 a, u8 *out);
extern s32 func_003EB968(u8 *p, s32 a, s32 b);
extern s32 func_003EB9D0(u8 *p, s32 a, s32 b);
extern s32 func_003EBA38(u8 *p, f32 a, f32 b);
extern s32 func_003EBAA0(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 func_003EBB78(u8 *p, f32 a, f32 b);
extern s32 func_003EBCC0(u8 *p, f32 a);
extern s32 func_003EBDF8(u8 *p, f32 a);
extern s32 func_003EBE58(u8 *p, f32 a, f32 b);
extern s32 func_003EBEC8(u8 *p, s32 a);
extern s32 func_003EBFF0(u8 *p, s32 a, s32 b);
extern s32 func_003EC058(u8 *p, s32 a);
extern s32 func_003EC0B0(u8 *p, f32 a, f32 b);
extern s32 func_003EC118(u8 *p, s32 a, s32 b);
extern s32 func_003EC180(u8 *p, f32 a, f32 b);
extern s32 func_003EC1E8();
extern s32 func_003EC250();
extern s32 func_003EC2B0(u8 *p, s32 a, s32 b);
extern s32 func_003EC318(u8 *p, s32 a, u8 *out);
extern s32 func_003EC380(u8 *p, s32 a, s32 b);
extern s32 func_003EC3E8(u8 *p, s32 a, s32 b);
extern s32 func_003EC450(u8 *p, f32 a, f32 b);
extern s32 func_003EC4B8(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 func_003EC590(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 func_003EC6E8(u8 *p, f32 a);
extern s32 func_003EC810(u8 *p, f32 a, f32 b);
extern s32 func_003EC878(u8 *p, s32 a, s32 b);
extern s32 func_003EC8E0(u8 *p, f32 a, f32 b);
extern s32 func_003EC948(u8 *p, s32 a);
extern s32 func_003EC998(u8 *p, s32 a, s32 b);
extern s32 func_003ECA00(u8 *p, s32 a, u8 *out);
extern s32 func_003ECA68(u8 *p, s32 a, s32 b);
extern s32 func_003ECAD0(u8 *p, s32 a, s32 b);
extern s32 func_003ECB38(u8 *p, f32 a, f32 b);
extern s32 func_003ECBA0(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 func_003ECC78(u8 *p, f32 a, f32 b);
extern s32 func_003ECCE0(u8 *p, f32 a, f32 b);
extern s32 func_003ECD48(u8 *p, s32 a, s32 b);
extern s32 func_003ECDB0(u8 *p, f32 a, f32 b);
extern s32 func_003ECE18(u8 *p, s32 a);
extern s32 func_003ECE68();
extern s32 func_003ECF98(u8 *p, s32 a, s32 b);
extern s32 func_003ED000(u8 *p, s32 a, u8 *out);
extern s32 func_003ED068(u8 *p, s32 a, s32 b);
extern s32 func_003ED0D0(u8 *p, s32 a, s32 b);
extern s32 func_003ED138(u8 *p, f32 a, f32 b);
extern s32 func_003ED1A0(u8 *p, f32 a);
extern s32 func_003ED1F8(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 func_003ED2D0(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3);
extern s32 func_003ED430();
extern s32 func_003ED488();
extern s32 func_003ED5A8(u8 *p, s32 a, s32 b);
extern s32 func_003ED610(u8 *p, s32 a, u8 *out);
extern s32 func_003ED678(u8 *p, s32 a, s32 b);
extern s32 func_003ED6E0(u8 *p, s32 a, s32 b);
extern s32 func_003ED748(u8 *p, f32 a, f32 b);
extern s32 func_003ED7B0(u8 *p, f32 a, f32 b);
extern s32 func_003ED820(u8 *p, s32 a, s32 b);
extern s32 func_003ED888(u8 *p, f32 a, f32 b);
/* localdecomp:start func_003E9470 */
__asm__(".extern D_001D96BC, 1");
__asm__(".extern D_001D9700_003E9470, 48");
__asm__(".extern D_001D9730_003E9470, 48");
__asm__(".extern D_001D9760_003E9470, 48");
__asm__(".extern D_001D9790_003E9470, 48");
__asm__(".extern D_001D97C0_003E9470, 48");
__asm__(".extern D_001D97F0_003E9470, 48");
extern u8 D_001D96BC;
extern s32 D_001D9700_003E9470;
extern s32 D_001D9730_003E9470;
extern s32 D_001D9760_003E9470;
extern s32 D_001D9790_003E9470;
extern s32 D_001D97C0_003E9470;
extern s32 D_001D97F0_003E9470;
__asm__(".extern D_001DA948, 32");
__asm__(".extern D_001DA968_003E9470, 32");
__asm__(".extern D_001DA988, 32");
__asm__(".extern D_001DA9A8, 32");
__asm__(".extern D_001DA9C8, 32");
__asm__(".extern D_001DA9E8_003E9470, 32");
extern s32 D_001DA948[2];
extern s32 D_001DA968_003E9470[2];
extern s32 D_001DA988[2];
extern s32 D_001DA9A8[2];
extern s32 D_001DA9C8[2];
extern s32 D_001DA9E8_003E9470[2];
extern u8 D_0031B7C8[];
extern u8 D_0031B810[];
extern u8 D_0031B858[];
extern u8 D_0031B8A0[];
extern u8 D_0031B8E8[];
extern u8 D_0031B930[];
extern u8 D_0031B978[];
extern u8 D_0031B9C0[];
extern u8 D_0031BA08[];
extern u8 D_0031BA50[];
extern u8 D_0031BA98[];
extern u8 D_0031BAE0[];
extern u8 D_0031BB28[];
extern u8 D_0031BB70[];
extern u8 D_0031BBB8[];
extern u8 D_0031BC00[];
extern u8 D_0031BC48[];
extern u8 D_0031BC90[];
extern u8 D_0031BCD8[];
extern u8 D_0031BD20[];
extern u8 D_0031BD68[];
extern u8 D_0031BDB0[];
extern s32 func_003EA948_003E9470(void *, s32, void *);
extern s32 func_003EAA80_003E9470(void *, s32, void *);
extern s32 func_003EABA0_003E9470(void *, s32, void *);
extern s32 func_003EAD28_003E9470(void *, s32, void *);
extern s32 func_003EAE60_003E9470(void *, s32, void *);
extern s32 func_003EAF98_003E9470(void *, s32, void *);
extern s32 func_003EB138_003E9470(void *, s32, void *);
extern s32 func_003EB348_003E9470(void *, s32, void *);
extern s32 func_003EB468_003E9470(void *, s32, void *);
extern s32 func_003EB700_003E9470(void *, s32, void *);
extern s32 func_003EBBE8_003E9470(void *, s32, void *);
extern s32 func_003EBD20(void *, s32, void *);
extern s32 func_003EBF20_003E9470(void *, s32, void *);
extern s32 func_003EC618_003E9470(void *, s32, void *);
extern s32 func_003EC740_003E9470(void *, s32, void *);
extern s32 func_003ECEC8_003E9470(void *, s32, void *);
extern s32 func_003ED360_003E9470(void *, s32, void *);
extern s32 func_003ED4D8_003E9470(void *, s32, void *);
extern s32 func_003EA8E0(u8 *p, f32 a, f32 b);
extern s32 func_003EAA18(u8 *p, s32 a, s32 b);
extern s32 func_003EAB50(u8 *p, s32 a);
extern s32 func_003EAC70(u8 *p, f32 a, f32 b);
extern s32 func_003EACD8(u8 *p, s32 a);
extern s32 func_003EADF8(u8 *p, s32 a, s32 b);
extern s32 func_003EAF30(u8 *p, s32 a, u8 *out);
extern s32 func_003EB068(u8 *p, s32 a, s32 b);
extern s32 func_003EB0D0(u8 *p, s32 a, s32 b);
extern s32 func_003EB208(u8 *p, f32 a, f32 b);
extern s32 func_003EB270(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 func_003EB418(u8 *p, s32 a);
extern s32 func_003EB540(u8 *p, f32 a, f32 b);
extern s32 func_003EB5B0(u8 *p, s32 a, s32 b);
extern s32 func_003EB618(u8 *p, s32 a);
extern s32 func_003EB670(u8 *p, s32 a, s16 b, s16 c, s32 d);
extern s32 func_003EB7D0(u8 *p, f32 a, f32 b);
extern s32 func_003EB840(u8 *p, s32 a);
extern s32 func_003EB898(u8 *p, s32 a, s32 b);
extern s32 func_003EB900(u8 *p, s32 a, u8 *out);
extern s32 func_003EB968(u8 *p, s32 a, s32 b);
extern s32 func_003EB9D0(u8 *p, s32 a, s32 b);
extern s32 func_003EBA38(u8 *p, f32 a, f32 b);
extern s32 func_003EBAA0(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 func_003EBB78(u8 *p, f32 a, f32 b);
extern s32 func_003EBCC0(u8 *p, f32 a);
extern s32 func_003EBDF8(u8 *p, f32 a);
extern s32 func_003EBE58(u8 *p, f32 a, f32 b);
extern s32 func_003EBEC8(u8 *p, s32 a);
extern s32 func_003EBFF0(u8 *p, s32 a, s32 b);
extern s32 func_003EC058(u8 *p, s32 a);
extern s32 func_003EC0B0(u8 *p, f32 a, f32 b);
extern s32 func_003EC118(u8 *p, s32 a, s32 b);
extern s32 func_003EC180(u8 *p, f32 a, f32 b);
extern s32 func_003EC1E8();
extern s32 func_003EC250();
extern s32 func_003EC2B0(u8 *p, s32 a, s32 b);
extern s32 func_003EC318(u8 *p, s32 a, u8 *out);
extern s32 func_003EC380(u8 *p, s32 a, s32 b);
extern s32 func_003EC3E8(u8 *p, s32 a, s32 b);
extern s32 func_003EC450(u8 *p, f32 a, f32 b);
extern s32 func_003EC4B8(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 func_003EC590(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 func_003EC6E8(u8 *p, f32 a);
extern s32 func_003EC810(u8 *p, f32 a, f32 b);
extern s32 func_003EC878(u8 *p, s32 a, s32 b);
extern s32 func_003EC8E0(u8 *p, f32 a, f32 b);
extern s32 func_003EC948(u8 *p, s32 a);
extern s32 func_003EC998(u8 *p, s32 a, s32 b);
extern s32 func_003ECA00(u8 *p, s32 a, u8 *out);
extern s32 func_003ECA68(u8 *p, s32 a, s32 b);
extern s32 func_003ECAD0(u8 *p, s32 a, s32 b);
extern s32 func_003ECB38(u8 *p, f32 a, f32 b);
extern s32 func_003ECBA0(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 func_003ECC78(u8 *p, f32 a, f32 b);
extern s32 func_003ECCE0(u8 *p, f32 a, f32 b);
extern s32 func_003ECD48(u8 *p, s32 a, s32 b);
extern s32 func_003ECDB0(u8 *p, f32 a, f32 b);
extern s32 func_003ECE18(u8 *p, s32 a);
extern s32 func_003ECE68();
extern s32 func_003ECF98(u8 *p, s32 a, s32 b);
extern s32 func_003ED000(u8 *p, s32 a, u8 *out);
extern s32 func_003ED068(u8 *p, s32 a, s32 b);
extern s32 func_003ED0D0(u8 *p, s32 a, s32 b);
extern s32 func_003ED138(u8 *p, f32 a, f32 b);
extern s32 func_003ED1A0(u8 *p, f32 a);
extern s32 func_003ED1F8(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 func_003ED2D0(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3);
extern s32 func_003ED430();
extern s32 func_003ED488();
extern s32 func_003ED5A8(u8 *p, s32 a, s32 b);
extern s32 func_003ED610(u8 *p, s32 a, u8 *out);
extern s32 func_003ED678(u8 *p, s32 a, s32 b);
extern s32 func_003ED6E0(u8 *p, s32 a, s32 b);
extern s32 func_003ED748(u8 *p, f32 a, f32 b);
extern s32 func_003ED7B0(u8 *p, f32 a, f32 b);
extern s32 func_003ED820(u8 *p, s32 a, s32 b);
extern s32 func_003ED888(u8 *p, f32 a, f32 b);

/* On first call, fills the per-property handler tables with the function each element type
   (text, text box, sprite, outline, model, container) uses for that property. Returns 1. */
s32 func_003E9470(void) {
    if (D_001D96BC == 0) {
        D_001D96BC = 1;
        func_003EA948_003E9470(D_0031B7C8, D_001D9790_003E9470, func_003EA8E0);
        func_003EAA80_003E9470(D_0031B810, D_001D9790_003E9470, func_003EAA18);
        func_003EABA0_003E9470(D_0031B8A0, D_001D9790_003E9470, func_003EAB50);
        func_003EA948_003E9470(D_0031B858, D_001D9790_003E9470, func_003EAC70);
        func_003EAD28_003E9470(D_0031B930, D_001D9790_003E9470, func_003EACD8);
        func_003EAE60_003E9470(D_0031BC00, D_001D9790_003E9470, func_003EADF8);
        func_003EAF98_003E9470(D_0031BC48, D_001D9790_003E9470, func_003EAF30);
        func_003EAE60_003E9470(D_0031BC90, D_001D9790_003E9470, func_003EB068);
        func_003EB138_003E9470(D_0031BCD8, D_001D9790_003E9470, func_003EB0D0);
        func_003EA948_003E9470(D_0031B978, D_001D9790_003E9470, func_003EB208);
        func_003EB348_003E9470(D_0031BD20, D_001D9790_003E9470, func_003EB270);
        func_003EB468_003E9470(D_001DA9E8_003E9470, D_001D9790_003E9470, func_003EB418);
        func_003EA948_003E9470(D_0031B7C8, D_001D97C0_003E9470, func_003EB540);
        func_003EAA80_003E9470(D_0031B810, D_001D97C0_003E9470, func_003EB5B0);
        func_003EABA0_003E9470(D_0031B8A0, D_001D97C0_003E9470, func_003EB618);
        func_003EB700_003E9470(D_0031B8E8, D_001D97C0_003E9470, func_003EB670);
        func_003EA948_003E9470(D_0031B858, D_001D97C0_003E9470, func_003EB7D0);
        func_003EAD28_003E9470(D_0031B930, D_001D97C0_003E9470, func_003EB840);
        func_003EAE60_003E9470(D_0031BC00, D_001D97C0_003E9470, func_003EB898);
        func_003EAF98_003E9470(D_0031BC48, D_001D97C0_003E9470, func_003EB900);
        func_003EAE60_003E9470(D_0031BC90, D_001D97C0_003E9470, func_003EB968);
        func_003EB138_003E9470(D_0031BCD8, D_001D97C0_003E9470, func_003EB9D0);
        func_003EA948_003E9470(D_0031B978, D_001D97C0_003E9470, func_003EBA38);
        func_003EB348_003E9470(D_0031BD20, D_001D97C0_003E9470, func_003EBAA0);
        func_003EBBE8_003E9470(D_001DA948, D_001D97C0_003E9470, func_003EBB78);
        func_003EBD20(D_001DA968_003E9470, D_001D97C0_003E9470, func_003EBCC0);
        func_003EBD20(D_001DA988, D_001D97C0_003E9470, func_003EBDF8);
        func_003EBBE8_003E9470(D_001DA9A8, D_001D97C0_003E9470, func_003EBE58);
        func_003EBF20_003E9470(D_0031B9C0, D_001D97C0_003E9470, func_003EBEC8);
        func_003EAA80_003E9470(D_0031BA08, D_001D97C0_003E9470, func_003EBFF0);
        func_003EB468_003E9470(D_001DA9E8_003E9470, D_001D97C0_003E9470, func_003EC058);
        func_003EA948_003E9470(D_0031B7C8, D_001D9760_003E9470, func_003EC0B0);
        func_003EAA80_003E9470(D_0031B810, D_001D9760_003E9470, func_003EC118);
        func_003EA948_003E9470(D_0031B858, D_001D9760_003E9470, func_003EC180);
        func_003EAD28_003E9470(D_0031B930, D_001D9760_003E9470, func_003EC1E8);
        func_003EAD28_003E9470(D_0031BA50, D_001D9760_003E9470, func_003EC250);
        func_003EAE60_003E9470(D_0031BC00, D_001D9760_003E9470, func_003EC2B0);
        func_003EAF98_003E9470(D_0031BC48, D_001D9760_003E9470, func_003EC318);
        func_003EAE60_003E9470(D_0031BC90, D_001D9760_003E9470, func_003EC380);
        func_003EB138_003E9470(D_0031BCD8, D_001D9760_003E9470, func_003EC3E8);
        func_003EA948_003E9470(D_0031B978, D_001D9760_003E9470, func_003EC450);
        func_003EB348_003E9470(D_0031BD20, D_001D9760_003E9470, func_003EC4B8);
        func_003EC618_003E9470(D_0031BD68, D_001D9760_003E9470, func_003EC590);
        func_003EC740_003E9470(D_0031BDB0, D_001D9760_003E9470, func_003EC6E8);
        func_003EA948_003E9470(D_0031B7C8, D_001D9730_003E9470, func_003EC810);
        func_003EAA80_003E9470(D_0031B810, D_001D9730_003E9470, func_003EC878);
        func_003EA948_003E9470(D_0031B858, D_001D9730_003E9470, func_003EC8E0);
        func_003EAD28_003E9470(D_0031B930, D_001D9730_003E9470, func_003EC948);
        func_003EAE60_003E9470(D_0031BC00, D_001D9730_003E9470, func_003EC998);
        func_003EAF98_003E9470(D_0031BC48, D_001D9730_003E9470, func_003ECA00);
        func_003EAE60_003E9470(D_0031BC90, D_001D9730_003E9470, func_003ECA68);
        func_003EB138_003E9470(D_0031BCD8, D_001D9730_003E9470, func_003ECAD0);
        func_003EA948_003E9470(D_0031B978, D_001D9730_003E9470, func_003ECB38);
        func_003EB348_003E9470(D_0031BD20, D_001D9730_003E9470, func_003ECBA0);
        func_003EBBE8_003E9470(D_001DA9C8, D_001D9730_003E9470, func_003ECC78);
        func_003EA948_003E9470(D_0031B7C8, D_001D97F0_003E9470, func_003ECCE0);
        func_003EAA80_003E9470(D_0031B810, D_001D97F0_003E9470, func_003ECD48);
        func_003EA948_003E9470(D_0031B858, D_001D97F0_003E9470, func_003ECDB0);
        func_003EAD28_003E9470(D_0031B930, D_001D97F0_003E9470, func_003ECE18);
        func_003ECEC8_003E9470(D_0031BB70, D_001D97F0_003E9470, func_003ECE68);
        func_003EAE60_003E9470(D_0031BC00, D_001D97F0_003E9470, func_003ECF98);
        func_003EAF98_003E9470(D_0031BC48, D_001D97F0_003E9470, func_003ED000);
        func_003EAE60_003E9470(D_0031BC90, D_001D97F0_003E9470, func_003ED068);
        func_003EB138_003E9470(D_0031BCD8, D_001D97F0_003E9470, func_003ED0D0);
        func_003EA948_003E9470(D_0031B978, D_001D97F0_003E9470, func_003ED138);
        func_003EC740_003E9470(D_0031BBB8, D_001D97F0_003E9470, func_003ED1A0);
        func_003EB348_003E9470(D_0031BD20, D_001D97F0_003E9470, func_003ED1F8);
        func_003ED360_003E9470(D_0031BB28, D_001D9700_003E9470, func_003ED2D0);
        func_003EAD28_003E9470(D_0031BA98, D_001D9700_003E9470, func_003ED430);
        func_003ED4D8_003E9470(D_0031BAE0, D_001D9700_003E9470, func_003ED488);
        func_003EAE60_003E9470(D_0031BC00, D_001D9700_003E9470, func_003ED5A8);
        func_003EAF98_003E9470(D_0031BC48, D_001D9700_003E9470, func_003ED610);
        func_003EAE60_003E9470(D_0031BC90, D_001D9700_003E9470, func_003ED678);
        func_003EB138_003E9470(D_0031BCD8, D_001D9700_003E9470, func_003ED6E0);
        func_003EA948_003E9470(D_0031B978, D_001D9700_003E9470, func_003ED748);
        func_003EA948_003E9470(D_0031B7C8, D_001D9700_003E9470, func_003ED7B0);
        func_003EAA80_003E9470(D_0031B810, D_001D9700_003E9470, func_003ED820);
        func_003EA948_003E9470(D_0031B858, D_001D9700_003E9470, func_003ED888);
    }
    return 1;
}
/* localdecomp:end func_003E9470 */

LINKER_REMNANT("asm/remnants", func_003E9CF0);

/* localdecomp:start func_003E9CF8 */
typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
extern u8 D_001DAA09;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *func_003E9CF8(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA09) return handler;
    }
    return 0;
}
/* localdecomp:end func_003E9CF8 */

/* localdecomp:start func_003E9D78 */
extern u8 D_001DAA0A;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *func_003E9D78(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA0A) return handler;
    }
    return 0;
}
/* localdecomp:end func_003E9D78 */

/* localdecomp:start func_003E9DF8 */
typedef struct { u32 key; void *val; } HE_003E4890;
typedef struct { s32 f0; s32 n; HE_003E4890 e[3]; } HT_003E4890;
extern u8 D_001DAA0B;
/* Looks up the handler registered for an element type in a 3-entry open-addressed hash table.
   Returns the handler, or 0. */
void *func_003E9DF8(HT_003E4890 *table, u32 type_id) {
    s32 probe_offset;
    s32 table_size;
    void *deleted_marker;
    s32 i;
    s32 slot;
    void * handler;
    s32 next_offset;
    i = 0;
    table_size = 3;
    deleted_marker = &D_001DAA0B;
    probe_offset = 0;
    for (; i < 3; i++) {
        slot = ((type_id % table_size) + probe_offset) % table_size;
        handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != deleted_marker) return handler;
        next_offset = probe_offset + 1;
        probe_offset = (type_id & 1) + next_offset;
    }
    return 0;
}
/* localdecomp:end func_003E9DF8 */

/* localdecomp:start func_003E9E80 */
typedef struct { u32 key; void *val; } HE_003E4918;
typedef struct { s32 f0; s32 n; HE_003E4918 e[3]; } HT_003E4918;
extern u8 D_001DAA0C;
/* Looks up the handler registered for an element type in a 3-entry open-addressed hash table.
   Returns the handler, or 0. */
void *func_003E9E80(HT_003E4918 *table, u32 type_id) {
    s32 probe_offset;
    s32 table_size;
    void *deleted_marker;
    s32 i;
    s32 slot;
    void * handler;
    s32 next_offset;
    i = 0;
    table_size = 3;
    deleted_marker = &D_001DAA0C;
    probe_offset = 0;
    for (; i < 3; i++) {
        slot = ((type_id % table_size) + probe_offset) % table_size;
        handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != deleted_marker) return handler;
        next_offset = probe_offset + 1;
        probe_offset = (type_id & 1) + next_offset;
    }
    return 0;
}
/* localdecomp:end func_003E9E80 */

/* localdecomp:start func_003E9F08 */
extern u8 D_001DAA0D;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *func_003E9F08(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA0D) return handler;
    }
    return 0;
}
/* localdecomp:end func_003E9F08 */

/* localdecomp:start func_003E9F88 */
extern u8 D_001DAA0E;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *func_003E9F88(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA0E) return handler;
    }
    return 0;
}
/* localdecomp:end func_003E9F88 */

/* localdecomp:start func_003EA008 */
extern u8 D_001DAA0F;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *func_003EA008(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA0F) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA008 */

/* localdecomp:start func_003EA088 */
extern u8 D_001DAA10;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *func_003EA088(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA10) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA088 */

/* localdecomp:start func_003EA108 */
extern u8 D_001DAA11;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *func_003EA108(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA11) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA108 */

/* localdecomp:start func_003EA188 */
extern u8 D_001DAA12;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *func_003EA188(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA12) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA188 */

/* localdecomp:start func_003EA208 */
extern u8 D_001DAA13;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *func_003EA208(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA13) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA208 */

/* localdecomp:start func_003EA288 */
extern u8 D_001DAA14;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *func_003EA288(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA14) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA288 */

/* localdecomp:start func_003EA308 */
typedef struct { u32 key; void *val; } HE_003E4DA0;
typedef struct { s32 f0; s32 n; HE_003E4DA0 e[3]; } HT_003E4DA0;
extern u8 D_001DAA15;
/* Looks up the handler registered for an element type in a 3-entry open-addressed hash table.
   Returns the handler, or 0. */
void *func_003EA308(HT_003E4DA0 *table, u32 type_id) {
    s32 probe_offset;
    s32 table_size;
    void *deleted_marker;
    s32 i;
    s32 slot;
    void * handler;
    s32 next_offset;
    i = 0;
    table_size = 3;
    deleted_marker = &D_001DAA15;
    probe_offset = 0;
    for (; i < 3; i++) {
        slot = ((type_id % table_size) + probe_offset) % table_size;
        handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != deleted_marker) return handler;
        next_offset = probe_offset + 1;
        probe_offset = (type_id & 1) + next_offset;
    }
    return 0;
}
/* localdecomp:end func_003EA308 */

/* localdecomp:start func_003EA390 */
extern u8 D_001DAA16;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *func_003EA390(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA16) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA390 */

/* localdecomp:start func_003EA410 */
extern u8 D_001DAA17;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *func_003EA410(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA17) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA410 */

/* localdecomp:start func_003EA490 */
extern u8 D_001DAA18;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *func_003EA490(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA18) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA490 */

/* localdecomp:start func_003EA510 */
extern u8 D_001DAA19;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *func_003EA510(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA19) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA510 */

/* localdecomp:start func_003EA590 */
extern u8 D_001DAA1A;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *func_003EA590(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA1A) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA590 */

/* localdecomp:start func_003EA610 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E50A8;
extern S_003E50A8 D_001DA938_003EA610[];
extern void *func_003E6C08();
extern s32 func_003E6DE8();
extern s32 func_003E6CC0();
extern s32 func_003E58F8();
extern s32 func_003E6348();
extern void *func_003EE760();
extern s32 func_003F2388();
extern void func_003E73A0(s32);
extern s32 func_003E73A8();
/* Creates an outline element with the given id on the current page, unless the id is already
   used; frees it again if the page will not take it. Returns 1 when it was added. */
s32 func_003EA610(s32 element_id) {
    S_003E50A8 *manager;
    S_003E50A8 *ready_manager;
    s32 result = 0;
    s32 page;
    s32 memory;
    s32 element;
    s32 size;
    s32 free_heap;
    s32 heap;
    ready_manager = D_001DA938_003EA610;
    if (!ready_manager->x4) ready_manager = func_003E6C08();
    page = func_003E6DE8(ready_manager);
    func_003E73A0(0x3C);
    size = func_003E73A8();
    if (page != 0) {
        if (func_003E58F8(page, element_id) == 0) {
            manager = D_001DA938_003EA610;
            if (manager->x4) ready_manager = manager;
            else ready_manager = func_003E6C08(manager);
            heap = func_003E6CC0(ready_manager, 1);
            memory = (*(s32 (**)(s32, s32))(*(s32 *)heap + 8))(heap, size);
            if (memory != 0) {
                element = (s32)func_003EE760(func_003F2388(0x3C, memory));
                result = func_003E6348(page, element, element_id) != 0;
                if (result == 0) {
                    (*(void (**)(s32, s32))(*(s32 *)(element + 8) + 8))(element, 2);
                    manager = D_001DA938_003EA610;
                    if (manager->x4) ready_manager = manager;
                    else ready_manager = func_003E6C08(manager);
                    free_heap = func_003E6CC0(ready_manager, 1);
                    (*(s32 (**)(s32, s32))(*(s32 *)free_heap + 0xC))(free_heap, memory);
                }
            }
        }
    }
    return result;
}
/* localdecomp:end func_003EA610 */

/* localdecomp:start func_003EA778 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E5210;
extern S_003E5210 D_001DA938_003EA778[];
extern void *func_003E6C08();
extern s32 func_003E6DE8();
extern s32 func_003E6CC0();
extern s32 func_003E58F8();
extern s32 func_003E6348();
extern void *func_003F0708();
extern s32 func_003F2388();
extern void func_003E73A0(s32);
extern s32 func_003E73A8();
/* Creates a text box element with the given id on the current page, unless the id is already
   used; frees it again if the page will not take it. Returns 1 when it was added. */
s32 func_003EA778(s32 element_id) {
    S_003E5210 *manager;
    S_003E5210 *ready_manager;
    s32 result = 0;
    s32 page;
    s32 memory;
    s32 element;
    s32 size;
    s32 free_heap;
    s32 heap;
    ready_manager = D_001DA938_003EA778;
    if (!ready_manager->x4) ready_manager = func_003E6C08();
    page = func_003E6DE8(ready_manager);
    func_003E73A0(0x38);
    size = func_003E73A8();
    if (page != 0) {
        if (func_003E58F8(page, element_id) == 0) {
            manager = D_001DA938_003EA778;
            if (manager->x4) ready_manager = manager;
            else ready_manager = func_003E6C08(manager);
            heap = func_003E6CC0(ready_manager, 1);
            memory = (*(s32 (**)(s32, s32))(*(s32 *)heap + 8))(heap, size);
            if (memory != 0) {
                element = (s32)func_003F0708(func_003F2388(0x38, memory));
                result = func_003E6348(page, element, element_id) != 0;
                if (result == 0) {
                    (*(void (**)(s32, s32))(*(s32 *)(element + 8) + 8))(element, 2);
                    manager = D_001DA938_003EA778;
                    if (manager->x4) ready_manager = manager;
                    else ready_manager = func_003E6C08(manager);
                    free_heap = func_003E6CC0(ready_manager, 1);
                    (*(s32 (**)(s32, s32))(*(s32 *)free_heap + 0xC))(free_heap, memory);
                }
            }
        }
    }
    return result;
}
/* localdecomp:end func_003EA778 */
