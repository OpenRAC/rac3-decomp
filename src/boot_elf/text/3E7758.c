#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_003E88E0(s32, s32 *);
extern s32 func_003E8868(s32);
extern s32 func_003E87F8(s32 arg0);
extern s32 func_003E88E0(s32 arg0, s32 *arg1);
extern s32 func_003E8868(s32 a);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003E9828(void);
extern void func_003E86B0();
extern s32 func_003E8780();
extern s32 func_003E92A8(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E94F0(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E8EA0(s32, s32, s32, s32, s32, s32);
extern s32 func_003E9710(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E91F0(s32, s32, s32);
extern s32 func_003E8C50(s32, f32, f32);
extern s32 func_003E8D10(s32, s32);
extern s32 func_003E8DC0(s32, s32, s32);
extern s32 func_003E93A0(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E7BF0(s32, s32, s32);
extern s32 func_003E89E8(s32, s32);
extern s32 func_003E8700(s32, s32);
extern s32 func_003E7770(s32, f32, f32);
extern s32 func_003E85A8(s32, f32, f32);
extern s32 func_003E8128(s32, s32);
extern s32 func_003E8960();
extern void func_003E7758(s32);
extern s32 func_003E7760();
extern s32 func_003E7CE0(s32, s32, s32);
extern s32 func_003E7DD0(s32, s32);
extern s32 func_003E8AC8(s32, s32);
extern s32 func_003E8200(s32, s32);
extern s32 func_003E8B70(s32, s32, s32);
extern void func_003E9808();
extern s32 func_003E9110(s32 arg0, s32 arg1, s32 arg2);
extern s32 func_003E9628(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E9470(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E7A38(s32, f32);
extern s32 func_003E7948(s32, f32, f32);
extern s32 func_003E7DD0(s32 arg0, s32 arg1);
extern s32 func_003E8048(s32, s32);
extern s32 func_003E82D8(s32, s32);
extern s32 func_003E7E80(s32, s32);
extern s32 func_003E9020(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003E8E10(s32, s32, s32, s32, s32);
extern s32 func_003E8F50(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003E7B18(s32, f32);
extern s32 func_003E8128();
extern s32 func_003E7BF0();
extern s32 func_003E8048();
extern s32 func_003E83B0(s32, s32, s32, s32, s32);
extern s32 func_003E84B8(s32, s32, s32);
extern s32 func_003E7760(void);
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
extern void func_003E7620();
extern void func_00391068(f32 *, f32 *, s32);
/* localdecomp:start func_003E7758 */
extern s32 D_001D96B8;
/* Records the byte size of the next GUI allocation. */
void func_003E7758(s32 bytes) {
    D_001D96B8 = bytes;
}
/* localdecomp:end func_003E7758 */

/* localdecomp:start func_003E7760 */
extern s32 D_001D96B8;
/* Returns the byte size recorded for the next GUI allocation. */
s32 func_003E7760(void) {
    return D_001D96B8;
}
/* localdecomp:end func_003E7760 */

/* localdecomp:start func_003E7768 */
/* Empty function; returns nothing meaningful. */
s32 func_003E7768(void) {
}
/* localdecomp:end func_003E7768 */

/* localdecomp:start func_003E7770 */
extern s32 func_003E71A0(void *);
extern s32 func_003E6730();
extern void *func_003E6FC0();
extern u8 func_003EA0B0_003E7770[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E1E50;
extern S_003E1E50 D_001DA938;
extern u8 D_0031B7C8[];
/* Sets the position of GUI element id, through the handler registered for its type. Returns the
   handler's result, or 0 if there is no such element or handler. */
s32 func_003E7770(s32 id, f32 x, f32 y) {
    s32 *manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E1E50 *gui;

    result = 0;
    gui = &D_001DA938;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)func_003E6FC0(gui);
    }
    element = (void *)func_003E6730(func_003E71A0(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003EA0B0_003E7770)(D_0031B7C8, type_id);
        if (handler != 0) {
            result = handler(element, x, y);
        }
    }
    return result;
}
/* localdecomp:end func_003E7770 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E7858);

extern s32 func_003E71A0(void *);
extern s32 func_003E6730();
extern void *func_003E6FC0();
extern u8 func_003EA1B0_003E7860[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E1F40;
extern S_003E1F40 D_001DA938_003E7860;
extern s32 D_001DA9C8[2];
/* localdecomp:start func_003E7860 */
/* from frontbin's twin func_003E74A8 */
/* declarations are above the marker in 3E7758.c */
__asm__(".extern D_001DA9C8, 32");
/* Sets the bar thickness of frame element id, through the handler registered for its type.
   Returns the handler's result, or 0 if there is no such element or handler. */
s32 func_003E7860(s32 id, f32 width, f32 height) {
    s32 *manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E1F40 *gui;

    result = 0;
    gui = &D_001DA938_003E7860;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)func_003E6FC0(gui);
    }
    element = (void *)func_003E6730(func_003E71A0(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003EA1B0_003E7860)(D_001DA9C8, type_id);
        if (handler != 0) {
            result = handler(element, width, height);
        }
    }
    return result;
}
/* localdecomp:end func_003E7860 */

/* localdecomp:start func_003E7948 */
extern s32 func_003E71A0(void *);
extern s32 func_003E6730();
extern void *func_003E6FC0();
extern u8 func_003EA0B0_003E7948[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2028;
extern S_003E2028 D_001DA938_003E7948;
extern u8 D_0031B978[];
/* Sets the drop shadow offset of GUI element id, through the handler registered for its type.
   Returns the handler's result, or 0 if there is no such element or handler. */
s32 func_003E7948(s32 id, f32 x, f32 y) {
    s32 *manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2028 *gui;

    result = 0;
    gui = &D_001DA938_003E7948;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)func_003E6FC0(gui);
    }
    element = (void *)func_003E6730(func_003E71A0(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003EA0B0_003E7948)(D_0031B978, type_id);
        if (handler != 0) {
            result = handler(element, x, y);
        }
    }
    return result;
}
/* localdecomp:end func_003E7948 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E7A30);

/* localdecomp:start func_003E7A38 */
extern s32 func_003E71A0(void *);
extern s32 func_003E6730();
extern void *func_003E6FC0();
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2118;
extern S_003E2118 D_001DA938_003E7A38;
extern u8 D_001DA968[];
/* Sets the value at +0x28 of the data of text box id (1.0 when new), through the handler
   registered for its type. Returns the handler's result, or 0 if there is no such element or
   handler. */
s32 func_003E7A38(s32 id, f32 value)
{
  s32 *manager;
  unsigned char new_var;
  s32 (*handler)(void *, f32);
  s32 result;
  s32 type_id;
  void *element;
  S_003E2118 *gui;
  result = 0;
  gui = &D_001DA938_003E7A38;
  if (gui->f4 != 0)
  {
    manager = (s32 *) gui;
  }
  else
  {
    manager = (s32 *) func_003E6FC0(gui);
  }
  element = (void *) func_003E6730(func_003E71A0(manager), id);
  new_var = element == 0;
  if (new_var || ((*((s32 (**)(void *, s32)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0x10)))(element, D_001D9668) == 0))
  {
    element = 0;
  }
  if (element != 0)
  {
    type_id = (*((s32 (**)(void *)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0xC)))(element);
 do { } while (0);
    handler = (void *) func_003EA238(D_001DA968, type_id);
    if (handler != 0)
    {
      result = handler(element, value);
    }
  }
  return result;
}
/* localdecomp:end func_003E7A38 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E7B10);

/* localdecomp:start func_003E7B18 */
extern s32 func_003E71A0(void *);
extern s32 func_003E6730();
extern void *func_003E6FC0();
extern u8 func_003EA2C0_003E7B18[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E21F8;
extern S_003E21F8 D_001DA938_003E7B18;
extern u8 D_0031BBB8[];
/* Sets the animation frame of model element id, through the handler registered for its type.
   Returns the handler's result, or 0 if there is no such element or handler. */
s32 func_003E7B18(s32 id, f32 frame) {
    s32 *manager;
    s32 (*handler)(void *, f32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E21F8 *gui;

    result = 0;
    gui = &D_001DA938_003E7B18;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)func_003E6FC0(gui);
    }
    element = (void *)func_003E6730(func_003E71A0(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003EA2C0_003E7B18)(D_0031BBB8, type_id);
        if (handler != 0) {
            result = handler(element, frame);
        }
    }
    return result;
}
/* localdecomp:end func_003E7B18 */

/* localdecomp:start func_003E7BF0 */
extern s32 func_003E71A0(void *);
extern s32 func_003E6730();
extern void *func_003E6FC0();
extern u8 func_003EA340_003E7BF0[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E22D0;
extern S_003E22D0 D_001DA938_003E7BF0;
extern u8 D_0031BC00[];
/* Sets or clears flag bits of GUI element id (the bits in mask; on non-zero sets them), through
   the handler registered for its type. Returns the handler's result, or 0 if there is no such
   element or handler. */
s32 func_003E7BF0(s32 id, s32 mask, s32 on) {
    s32 *manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E22D0 *gui;

    result = 0;
    gui = &D_001DA938_003E7BF0;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)func_003E6FC0(gui);
    }
    element = (void *)func_003E6730(func_003E71A0(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003EA340_003E7BF0)(D_0031BC00, type_id);
        if (handler != 0) {
            result = handler(element, mask, on);
        }
    }
    return result;
}
/* localdecomp:end func_003E7BF0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E7CD8);

/* localdecomp:start func_003E7CE0 */
extern s32 func_003E71A0(void *);
extern s32 func_003E6730();
extern void *func_003E6FC0();
extern u8 func_003EA340_003E7CE0[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E23C0;
extern S_003E23C0 D_001DA938_003E7CE0;
extern u8 D_0031BC90[];
/* Sets the two 2-bit alignment fields in the flags of GUI element id, through the handler
   registered for its type. Returns the handler's result, or 0 if there is no such element or
   handler. */
s32 func_003E7CE0(s32 id, s32 align_x, s32 align_y) {
    s32 *manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E23C0 *gui;

    result = 0;
    gui = &D_001DA938_003E7CE0;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)func_003E6FC0(gui);
    }
    element = (void *)func_003E6730(func_003E71A0(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003EA340_003E7CE0)(D_0031BC90, type_id);
        if (handler != 0) {
            result = handler(element, align_x, align_y);
        }
    }
    return result;
}
/* localdecomp:end func_003E7CE0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E7DC8);

/* localdecomp:start func_003E7DD0 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E24B0;
extern S_003E24B0 D_001DA938_003E7DD0[];
extern void *func_003E6FC0();
extern s32 func_003E71A0();
extern s32 func_003E6730();
extern s32 D_001D96D0;
extern void func_003EDE88(void *p, s32, s32);
/* Shows or hides GUI element id (flag 1). Returns 1 if the element exists. */
s32 func_003E7DD0(s32 id, s32 visible) {
    S_003E24B0 *gui;
    S_003E24B0 *manager;
    void *found;
    void *element;
    s32 ok = 0;
    manager = D_001DA938_003E7DD0;
    if (manager->x4) gui = manager;
    else gui = func_003E6FC0(manager);
    found = (void *)func_003E6730(func_003E71A0(gui), id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, D_001D96D0) != 0) ? found : 0;
    if (element != 0) {
        ok = 1;
        func_003EDE88(element, 1, visible);
    }
    return ok;
}
/* localdecomp:end func_003E7DD0 */

/* localdecomp:start func_003E7E80 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E2560;
extern S_003E2560 D_001DA938_003E7E80[];
extern void *func_003E6FC0();
extern s32 func_003E71A0();
extern s32 func_003E6730();
extern s32 D_001D96D0;
extern void func_003EDE88(void *p, s32, s32);
/* Turns the drop shadow of GUI element id on or off (flag 0x40). Returns 1 if the element
   exists. */
s32 func_003E7E80(s32 id, s32 on) {
    S_003E2560 *gui;
    S_003E2560 *manager;
    void *found;
    void *element;
    s32 ok = 0;
    manager = D_001DA938_003E7E80;
    if (manager->x4) gui = manager;
    else gui = func_003E6FC0(manager);
    found = (void *)func_003E6730(func_003E71A0(gui), id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, D_001D96D0) != 0) ? found : 0;
    if (element != 0) {
        ok = 1;
        func_003EDE88(element, 0x40, on);
    }
    return ok;
}
/* localdecomp:end func_003E7E80 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E7F30);

/* localdecomp:start func_003E7F38 */
extern s32 func_003E71A0(void *);
extern s32 func_003E6730();
extern void *func_003E6FC0();
extern u8 func_003EA4C0_003E7F38[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2618;
extern S_003E2618 D_001DA938_003E7F38;
extern u8 D_0031BD20[];
/* Writes the four bounds values of GUI element id through the pointers, through the handler
   registered for its type. Returns the handler's result, or 0 if there is no such element or
   handler. */
s32 func_003E7F38(s32 id, s32 x0, s32 y0, s32 x1, s32 y1) {
    s32 *manager;
    s32 (*handler)(void *, s32, s32, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2618 *gui;

    result = 0;
    gui = &D_001DA938_003E7F38;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)func_003E6FC0(gui);
    }
    element = (void *)func_003E6730(func_003E71A0(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003EA4C0_003E7F38)(D_0031BD20, type_id);
        if (handler != 0) {
            result = handler(element, x0, y0, x1, y1);
        }
    }
    return result;
}
/* localdecomp:end func_003E7F38 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E8040);

/* localdecomp:start func_003E8048 */
extern s32 func_003E71A0(void *);
extern s32 func_003E6730();
extern void *func_003E6FC0();
extern u8 func_003EA540_003E8048[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_3E2728;
extern S_3E2728 D_001DA938_003E8048;
extern u8 D_0031B8A0[];
/* Sets the string of a text or text box element, through the handler registered for its type.
   Returns the handler's result, or 0 if there is no such element or handler. */
s32 func_003E8048(s32 id, s32 text) {
    s32 *manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_3E2728 *gui;

    result = 0;
    gui = &D_001DA938_003E8048;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)func_003E6FC0(gui);
    }
    element = (void *)func_003E6730(func_003E71A0(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003EA540_003E8048)(D_0031B8A0, type_id);
        if (handler != 0) {
            result = handler(element, text);
        }
    }
    return result;
}
/* localdecomp:end func_003E8048 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E8120);

/* localdecomp:start func_003E8128 */
extern s32 func_003E71A0(void *);
extern s32 func_003E6730();
extern void *func_003E6FC0();
extern u8 func_003EA640_003E8128[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2808;
extern S_003E2808 D_001DA938_003E8128;
extern u8 D_0031B930[];
/* Sets the color of GUI element id, through the handler registered for its type. Returns the
   handler's result, or 0 if there is no such element or handler. */
s32 func_003E8128(s32 id, s32 color) {
    s32 *manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2808 *gui;

    result = 0;
    gui = &D_001DA938_003E8128;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)func_003E6FC0(gui);
    }
    element = (void *)func_003E6730(func_003E71A0(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003EA640_003E8128)(D_0031B930, type_id);
        if (handler != 0) {
            result = handler(element, color);
        }
    }
    return result;
}
/* localdecomp:end func_003E8128 */

/* localdecomp:start func_003E8200 */
extern s32 func_003E71A0(void *);
extern s32 func_003E6730();
extern void *func_003E6FC0();
extern u8 func_003EA640_003E8200[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E28E0;
extern S_003E28E0 D_001DA938_003E8200;
extern u8 D_0031BA50[];
/* Sets the image of sprite element id, through the handler registered for its type. Returns the
   handler's result, or 0 if there is no such element or handler. */
s32 func_003E8200(s32 id, s32 image) {
    s32 *manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E28E0 *gui;

    result = 0;
    gui = &D_001DA938_003E8200;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)func_003E6FC0(gui);
    }
    element = (void *)func_003E6730(func_003E71A0(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003EA640_003E8200)(D_0031BA50, type_id);
        if (handler != 0) {
            result = handler(element, image);
        }
    }
    return result;
}
/* localdecomp:end func_003E8200 */

/* localdecomp:start func_003E82D8 */
extern s32 func_003E71A0(void *);
extern s32 func_003E6730();
extern void *func_003E6FC0();
extern void *func_003EA6C0();
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E29B8;
extern S_003E29B8 D_001DA938_003E82D8;
extern u8 D_001DA9E8[];
/* Passes a value to the handler in table D_001DA9E8 for element id; for text elements it is
   stored at +0x58, through the handler registered for its type. Returns the handler's result, or
   0 if there is no such element or handler. */
s32 func_003E82D8(s32 id, s32 value)
{
  s32 *manager;
  s32 (*handler)(void *, s32);
  s32 result;
  s32 type_id;
  void *element;
  S_003E29B8 *gui;
  result = 0;
  gui = &D_001DA938_003E82D8;
  if (gui->f4 != 0)
  {
    manager = (s32 *) gui;
  }
  else
  {
    manager = (s32 *) func_003E6FC0(gui);
  }
  element = (void *) func_003E6730(func_003E71A0(manager), id);
  if ((element == 0) || ((*((s32 (**)(void *, s32)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0x10)))(element, D_001D9668) == 0))
  {
    element = 0;
  }
  if (element != 0)
  {
 do { type_id = (*((s32 (**)(void *)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0xC)))(element); } while (0);
    handler = (void *) func_003EA6C0(D_001DA9E8, type_id);
    if (handler != 0)
    {
      result = handler(element, value);
    }
  }
  return result;
}
/* localdecomp:end func_003E82D8 */

/* localdecomp:start func_003E83B0 */
extern s32 func_003E71A0(void *);
extern s32 func_003E6730();
extern void *func_003E6FC0();
extern u8 func_003EA748_003E83B0[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2A90;
extern S_003E2A90 D_001DA938_003E83B0;
extern u8 D_0031BD68[];
/* Sets the four corner colors of sprite element id, through the handler registered for its type.
   Returns the handler's result, or 0 if there is no such element or handler. */
s32 func_003E83B0(s32 id, s32 color0, s32 color1, s32 color2, s32 color3) {
    s32 *manager;
    s32 (*handler)(void *, s32, s32, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2A90 *gui;

    result = 0;
    gui = &D_001DA938_003E83B0;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)func_003E6FC0(gui);
    }
    element = (void *)func_003E6730(func_003E71A0(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003EA748_003E83B0)(D_0031BD68, type_id);
        if (handler != 0) {
            result = handler(element, color0, color1, color2, color3);
        }
    }
    return result;
}
/* localdecomp:end func_003E83B0 */

/* localdecomp:start func_003E84B8 */
extern s32 func_003E71A0(void *);
extern s32 func_003E6730();
extern void *func_003E6FC0();
extern u8 func_003EA7C8_003E84B8[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2B98;
extern S_003E2B98 D_001DA938_003E84B8;
extern u8 D_0031BB70[];
/* Sets the two model source words (+0x40, +0x44) of model element id, through the handler
   registered for its type. Returns the handler's result, or 0 if there is no such element or
   handler. */
s32 func_003E84B8(s32 id, s32 class_data, s32 model) {
    s32 *manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2B98 *gui;

    result = 0;
    gui = &D_001DA938_003E84B8;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)func_003E6FC0(gui);
    }
    element = (void *)func_003E6730(func_003E71A0(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003EA7C8_003E84B8)(D_0031BB70, type_id);
        if (handler != 0) {
            result = handler(element, class_data, model);
        }
    }
    return result;
}
/* localdecomp:end func_003E84B8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E85A0);

/* localdecomp:start func_003E85A8 */
extern s32 func_003E71A0(void *);
extern s32 func_003E6730();
extern void *func_003E6FC0();
extern u8 func_003EA0B0_003E85A8[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2C88;
extern S_003E2C88 D_001DA938_003E85A8;
extern u8 D_0031B858[];
/* Sets the size (for text, the scale) of GUI element id, through the handler registered for its
   type. Returns the handler's result, or 0 if there is no such element or handler. */
s32 func_003E85A8(s32 id, f32 width, f32 height) {
    s32 *manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2C88 *gui;

    result = 0;
    gui = &D_001DA938_003E85A8;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)func_003E6FC0(gui);
    }
    element = (void *)func_003E6730(func_003E71A0(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003EA0B0_003E85A8)(D_0031B858, type_id);
        if (handler != 0) {
            result = handler(element, width, height);
        }
    }
    return result;
}
/* localdecomp:end func_003E85A8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E8690);

/* localdecomp:start func_003E86B0 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_3E2D90;
extern S_3E2D90 D_001DA938_003E86B0;
extern void *func_003E6FC0();
extern void func_003E71C8();
/* Makes GUI context a current, initializing the manager first if needed. */
void func_003E86B0(s32 index) {
    S_3E2D90 *manager;
    if (D_001DA938_003E86B0.x4) manager = &D_001DA938_003E86B0;
    else manager = func_003E6FC0(&D_001DA938_003E86B0);
    func_003E71C8(manager, index);
}
/* localdecomp:end func_003E86B0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E86F8);

/* localdecomp:start func_003E8700 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_3E2DE0;
extern S_3E2DE0 D_001DA938_003E8700;
extern void *func_003E6FC0();
extern s32 func_003E71A0();
extern s32 func_003E60A0(s32, s32, s32);
/* Puts the element with the given id into the given root slot of the current context. Returns 0
   on failure. */
s32 func_003E8700(s32 slot, s32 id) {
    S_3E2DE0 *manager;
    s32 ok = 0;
    s32 context;
    if (D_001DA938_003E8700.x4) manager = &D_001DA938_003E8700;
    else manager = func_003E6FC0(&D_001DA938_003E8700);
    context = func_003E71A0(manager);
    if (context) ok = func_003E60A0(context, slot, id);
    return ok;
}
/* localdecomp:end func_003E8700 */

/* localdecomp:start func_003E8780 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_3E2E60;
extern S_3E2E60 D_001DA938_003E8780;
extern void *func_003E6FC0();
extern s32 func_003E71A0();
extern s32 func_003E6680();
/* Queues the screen to follow the one currently running in the current context. Returns 1 if it
   was queued. */
s32 func_003E8780(s32 screen) {
    S_3E2E60 *manager;
    s32 ok = 0;
    s32 context;
    if (D_001DA938_003E8780.x4) manager = &D_001DA938_003E8780;
    else manager = func_003E6FC0(&D_001DA938_003E8780);
    context = func_003E71A0(manager);
    if (context) ok = func_003E6680(context, screen);
    return ok;
}
/* localdecomp:end func_003E8780 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E87F0);

/* localdecomp:start func_003E87F8 */
extern s32 func_003E65C8(s32, s32);
s32 *func_003E6FC0_003E87F8(s32 *);                  /* extern */
s32 func_003E71A0_003E87F8(s32 *);                       /* extern */
typedef struct { u8 pad0[0x4]; s32 f4; } S_001DA9B8_003E2ED8;
extern S_001DA9B8_003E2ED8 D_001DA938_003E87F8[];

/* Queues a screen in a free place of the current context. Returns the place's index, or -1. */
s32 func_003E87F8(s32 screen) {
    s32 *manager;
    s32 context;
    s32 place;

    place = -1;
    if (D_001DA938_003E87F8->f4 != 0) {
        manager = D_001DA938_003E87F8;
    } else {
        manager = func_003E6FC0_003E87F8(D_001DA938_003E87F8);
    }
    context = func_003E71A0_003E87F8(manager);
    if (context != 0) {
        place = func_003E65C8(context, screen);
    }
    return place;
}
/* localdecomp:end func_003E87F8 */

/* localdecomp:start func_003E8868 */
typedef struct { s32 a; s32 b; } S_3E2F48;
extern S_3E2F48 D_001DA938_003E8868[];
extern void *func_003E6FC0();
extern s32 func_003E71A0();
extern s32 func_003E6750(void *, s32);
static inline S_3E2F48 *get_3E2F48(void) {
    S_3E2F48 *p = D_001DA938_003E8868;
    if (p->b != 0) return p;
    return func_003E6FC0();
}
/* Closes the screen in the given place of the current context. Returns 1 if it did. */
s32 func_003E8868(s32 place) {
    s32 closed = 0;
    void *context = func_003E71A0(get_3E2F48());
    if (context != 0) closed = func_003E6750(context, place);
    return closed;
}
/* localdecomp:end func_003E8868 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E88D8);

/* localdecomp:start func_003E88E0 */
s32 func_003E6088(s32, s32);                        /* extern */
s32 *func_003E6FC0_003E88E0(s32 *);                  /* extern */
s32 func_003E71A0_003E88E0(s32 *);                       /* extern */
typedef struct { u8 pad0[0x4]; s32 f4; } S_001DA9B8_003E2FC0;
extern S_001DA9B8_003E2FC0 D_001DA938_003E88E0[];

/* Writes the screen running in the given place of the current context to *screen_out. Returns 0
   only when there is no context. */
s32 func_003E88E0(s32 place, s32 *screen_out) {
    s32 *manager;
    s32 context;
    s32 ok;

    ok = 0;
    if (D_001DA938_003E88E0->f4 != 0) {
        manager = D_001DA938_003E88E0;
    } else {
        manager = func_003E6FC0_003E88E0(D_001DA938_003E88E0);
    }
    context = func_003E71A0_003E88E0(manager);
    if (context != 0) {
        ok = 1;
        *screen_out = func_003E6088(context, place);
    }
    return ok;
}
/* localdecomp:end func_003E88E0 */

/* localdecomp:start func_003E8960 */
typedef struct { s32 a; s32 b; } S_3E3040;
extern S_3E3040 D_001DA938_003E8960[];
extern void *func_003E6FC0();
extern s32 func_003E71A0();
extern void func_003E6178(void *, s32);
/* Releases the given root slot of the current context. Returns 1 if there is a context. */
s32 func_003E8960(s32 slot) {
    S_3E3040 *manager = D_001DA938_003E8960;
    void *context;
    s32 ok = 0;
    { S_3E3040 *ready; if (manager->b != 0) ready = manager; else ready = func_003E6FC0(); context = func_003E71A0(ready); }
    if (context) { func_003E6178(context, slot); ok = 1; }
    return ok;
}
/* localdecomp:end func_003E8960 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E89D0);

/* localdecomp:start func_003E89E8 */
extern s32 func_003E71A0(void *);
extern s32 func_003E6730();
extern void *func_003E6FC0();
extern u8 func_003EA640_003E89E8[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E30C8;
extern S_003E30C8 D_001DA938_003E89E8;
extern u8 D_0031BA98[];
/* Adds element child_id to container element id, through the handler registered for its type.
   Returns the handler's result, or 0 if there is no such element or handler. */
s32 func_003E89E8(s32 id, s32 child_id) {
    s32 *manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E30C8 *gui;

    result = 0;
    gui = &D_001DA938_003E89E8;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)func_003E6FC0(gui);
    }
    element = (void *)func_003E6730(func_003E71A0(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_003EA640_003E89E8)(D_0031BA98, type_id);
        if (handler != 0) {
            result = handler(element, child_id);
        } else {
            result = 0;
        }
    }
    return result;
}
/* localdecomp:end func_003E89E8 */

/* localdecomp:start func_003E8AC8 */
extern s32 func_003E71A0(void *);
extern s32 func_003E6730();
extern void *func_003E6FC0();
extern s32 D_001D9760;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E31A8;
extern S_003E31A8 D_001DA938_003E8AC8;
/* Stores value at +0x50 of sprite element id. Returns 1 if the sprite exists. */
s32 func_003E8AC8(s32 id, s32 value) {
    s32 *manager;
    s32 ok;
    void *found;
    void *sprite;
    S_003E31A8 *gui;

    ok = 0;
    gui = &D_001DA938_003E8AC8;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)func_003E6FC0(gui);
    }
    found = (void *)func_003E6730(func_003E71A0(manager), id);
    sprite = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, D_001D9760) != 0) ? found : 0;
    if (sprite != 0) {
        *(s32 *)((u8 *)sprite + 0x50) = value;
        ok = 1;
    }
    return ok;
}
/* localdecomp:end func_003E8AC8 */

/* localdecomp:start func_003E8B70 */
void *func_003E6730_003E8B70(s32, s32);                      /* extern */
s32 *func_003E6FC0_003E8B70(s32 *);                  /* extern */
s32 func_003E71A0_003E8B70(s32 *);                       /* extern */
s32 func_003E7BF0(s32, s32, s32);
void func_003F0250(void *, s32);
extern s32 D_001D9760;
typedef struct { u8 pad0[0x4]; s32 f4; } S_001DA9B8_003E3250;
extern S_001DA9B8_003E3250 D_001DA938_003E8B70[];

/* For sprite element id, sets or clears flag 0x8000 from on and stores value (0 becomes 1) in
   its byte at +0x4C. Returns 1 if the sprite exists. */
s32 func_003E8B70(s32 id, s32 on, s32 value) {
    s32 *manager;
    s32 ok;
    void *sprite;

    ok = 0;
    if (D_001DA938_003E8B70->f4 != 0) {
        manager = D_001DA938_003E8B70;
    } else {
        manager = func_003E6FC0_003E8B70(D_001DA938_003E8B70);
    }
    sprite = func_003E6730_003E8B70(func_003E71A0_003E8B70(manager), id);
    if ((sprite == 0) || ((*(s32 (**)(void *, s32))((u8 *)((*(void **)((u8 *)(sprite) + 8))) + 0x10))(sprite, D_001D9760) == 0)) {
        sprite = 0;
    }
    if (sprite != 0) {
        ok = 1;
        func_003E7BF0(id, 0x8000, on);
        func_003F0250(sprite, value);
    }
    return ok;
}
/* localdecomp:end func_003E8B70 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E8C40);

/* localdecomp:start func_003E8C50 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E3330;
extern S_003E3330 D_001DA938_003E8C50[];
extern void *func_003E6FC0();
extern s32 func_003E71A0();
extern s32 func_003E6730();
extern s32 D_001D9790;
extern void func_003F03A0(void *p, f32, f32);
/* Sets the width limit and the minimum scale used to shrink the text of text element id to fit.
   Returns 1 if the element exists. */
s32 func_003E8C50(s32 id, f32 max_width, f32 min_scale) {
    S_003E3330 *gui;
    S_003E3330 *manager;
    void *found;
    void *element;
    s32 ok = 0;
    manager = D_001DA938_003E8C50;
    if (manager->x4) gui = manager;
    else gui = func_003E6FC0(manager);
    found = (void *)func_003E6730(func_003E71A0(gui), id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, D_001D9790) != 0) ? found : 0;
    if (element != 0) {
        ok = 1;
        func_003F03A0(element, max_width, min_scale);
    }
    return ok;
}
/* localdecomp:end func_003E8C50 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E8D08);

/* localdecomp:start func_003E8D10 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E33F0;
extern S_003E33F0 D_001DA938_003E8D10[];
extern void *func_003E6FC0();
extern s32 func_003E71A0();
extern s32 func_003E6730();
extern s32 D_001D9790;
extern void func_003F0358(u8 *p, u8, s32);
/* Turns shrink-to-fit on or off for text element id. Returns 1 if the element exists. */
s32 func_003E8D10(s32 id, s32 on) {
    S_003E33F0 *gui;
    S_003E33F0 *manager;
    void *found;
    void *element;
    s32 ok = 0;
    manager = D_001DA938_003E8D10;
    if (manager->x4) gui = manager;
    else gui = func_003E6FC0(manager);
    found = (void *)func_003E6730(func_003E71A0(gui), id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, D_001D9790) != 0) ? found : 0;
    if (element != 0) {
        ok = 1;
        func_003F0358(element, 1, on);
    }
    return ok;
}
/* localdecomp:end func_003E8D10 */

/* localdecomp:start func_003E8DC0 */
s32 func_003E89E8(s32, s32);
/* Adds two elements to a container. Every add is attempted; returns 1 only if all succeeded. */
s32 func_003E8DC0(s32 container_id, s32 child1, s32 child2) {
    s32 x = func_003E89E8(container_id, child1) != 0;
    s32 y = func_003E89E8(container_id, child2) != 0;
    return x & y;
}
/* localdecomp:end func_003E8DC0 */

/* localdecomp:start func_003E8E10 */
extern s32 func_003E89E8();
/* Adds four elements to a container. Every add is attempted; returns 1 only if all succeeded. */
s32 func_003E8E10(s32 container_id, s32 child1, s32 child2, s32 child3, s32 child4) {
    s32 ok;
    s32 added;
    ok = func_003E89E8(container_id, child1) != 0;
    added = func_003E89E8(container_id, child2) != 0;
    ok = ok & added;
    added = func_003E89E8(container_id, child3) != 0;
    ok = ok & added;
    added = func_003E89E8(container_id, child4) != 0;
    return ok & added;
}
/* localdecomp:end func_003E8E10 */

/* localdecomp:start func_003E8EA0 */
extern s32 func_003E89E8();
/* Adds five elements to a container. Every add is attempted; returns 1 only if all succeeded. */
s32 func_003E8EA0(s32 container_id, s32 child1, s32 child2, s32 child3, s32 child4, s32 child5) {
    s32 ok;
    s32 added;
    ok = func_003E89E8(container_id, child1) != 0;
    added = func_003E89E8(container_id, child2) != 0;
    ok = ok & added;
    added = func_003E89E8(container_id, child3) != 0;
    ok = ok & added;
    added = func_003E89E8(container_id, child4) != 0;
    ok = ok & added;
    added = func_003E89E8(container_id, child5) != 0;
    return ok & added;
}
/* localdecomp:end func_003E8EA0 */

/* localdecomp:start func_003E8F50 */
extern s32 func_003E89E8();
/* Adds six elements to a container. Every add is attempted; returns 1 only if all succeeded. */
s32 func_003E8F50(s32 container_id, s32 child1, s32 child2, s32 child3, s32 child4, s32 child5, s32 child6) {
    s32 ok;
    s32 added;
    ok = func_003E89E8(container_id, child1) != 0;
    added = func_003E89E8(container_id, child2) != 0;
    ok = ok & added;
    added = func_003E89E8(container_id, child3) != 0;
    ok = ok & added;
    added = func_003E89E8(container_id, child4) != 0;
    ok = ok & added;
    added = func_003E89E8(container_id, child5) != 0;
    ok = ok & added;
    added = func_003E89E8(container_id, child6) != 0;
    return ok & added;
}
/* localdecomp:end func_003E8F50 */

/* localdecomp:start func_003E9020 */
extern s32 func_003E89E8(s32, s32);
/* Adds seven elements to a container. Every add is attempted; returns 1 only if all succeeded. */
s32 func_003E9020(s32 container_id, s32 child1, s32 child2, s32 child3, s32 child4, s32 child5, s32 child6, s32 child7) {
    s32 ok;
    s32 added;
    ok = func_003E89E8(container_id, child1) != 0;
    added = func_003E89E8(container_id, child2) != 0; ok = ok & added;
    added = func_003E89E8(container_id, child3) != 0; ok = ok & added;
    added = func_003E89E8(container_id, child4) != 0; ok = ok & added;
    added = func_003E89E8(container_id, child5) != 0; ok = ok & added;
    added = func_003E89E8(container_id, child6) != 0; ok = ok & added;
    added = func_003E89E8(container_id, child7) != 0; ok = ok & added;
    return ok;
}
/* localdecomp:end func_003E9020 */

/* localdecomp:start func_003E9110 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E37F0;
extern S_003E37F0 D_001DA938_003E9110[];
extern void *func_003E6FC0();
extern s32 func_003E71A0();
extern s32 func_003E6730();
extern s32 D_001D9700;
extern void func_003EE518(void *p, s32, s32);
/* Sets or clears the bits in mask in the flag byte of container element id (set when on is
   non-zero). Returns 1 if the container exists. */
s32 func_003E9110(s32 id, s32 mask, s32 on) {
    S_003E37F0 *gui;
    S_003E37F0 *manager;
    void *found;
    void *element;
    s32 ok = 0;
    manager = D_001DA938_003E9110;
    if (manager->x4) gui = manager;
    else gui = func_003E6FC0(manager);
    found = (void *)func_003E6730(func_003E71A0(gui), id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, D_001D9700) != 0) ? found : 0;
    if (element != 0) {
        ok = 1;
        func_003EE518(element, mask, on);
    }
    return ok;
}
/* localdecomp:end func_003E9110 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E91C8);

/* localdecomp:start func_003E91D0 */
extern s32 func_003E9110(s32 arg0, s32 arg1, s32 arg2);
 
/* Turns flag 1 of a container on or off, which probably clips its children to its rectangle. */
void func_003E91D0(void *id, s32 on) {
    func_003E9110(id, 1, on);
}
/* localdecomp:end func_003E91D0 */

/* localdecomp:start func_003E91F0 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E38D0;
extern S_003E38D0 D_001DA938_003E91F0[];
extern void *func_003E6FC0();
extern s32 func_003E71A0();
extern s32 func_003E6730();
extern s32 D_001D97C0;
extern s32 func_003F0FA0(u8 *arg0, s32, s32);
/* Sets the two options of text box id (each 0 or 1). Returns 1 if the element exists; the
   handler's own result is ignored. */
s32 func_003E91F0(s32 id, s32 option1, s32 option2) {
    S_003E38D0 *gui;
    S_003E38D0 *manager;
    void *found;
    void *element;
    s32 ok = 0;
    manager = D_001DA938_003E91F0;
    if (manager->x4) gui = manager;
    else gui = func_003E6FC0(manager);
    found = (void *)func_003E6730(func_003E71A0(gui), id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, D_001D97C0) != 0) ? found : 0;
    if (element != 0) {
        ok = 1;
        func_003F0FA0(element, option1, option2);
    }
    return ok;
}
/* localdecomp:end func_003E91F0 */

/* localdecomp:start func_003E92A8 */
extern s32 func_003E5448();
extern s32 func_00392DF8();
extern s32 func_003E84B8(s32, s32, s32);
extern s32 func_003E8128(s32, s32);
extern s32 func_003E85A8(s32, f32, f32);
extern s32 func_003E7770(s32, f32, f32);
extern s32 func_003E7B18(s32, f32);
/* Creates a model element with the given model, color, position, size and animation frame.
   Returns 1 only if creation and every setting succeeded. */
s32 func_003E92A8(s32 id, s32 model, s32 color, f32 x, f32 y, f32 width, f32 height, f32 frame) {
    s32 created = func_003E5448(id);
    s32 success = func_003E84B8(id, func_00392DF8(), model) != 0;
    s32 step;
    if (!created) success = 0;
    step = func_003E8128(id, color) != 0;
    success = success & step;
    step = func_003E85A8(id, width, height) != 0;
    success = success & step;
    step = func_003E7770(id, x, y) != 0;
    success = success & step;
    step = func_003E7B18(id, frame) != 0;
    return success & step;
}
/* localdecomp:end func_003E92A8 */

/* localdecomp:start func_003E93A0 */
extern s32 func_003E5718();
extern s32 func_003E8048(s32, s32);
extern s32 func_003E8128(s32, s32);
extern s32 func_003E85A8(s32, f32, f32);
extern s32 func_003E7770(s32, f32, f32);
/* Creates a text element with the given string, color, position and scale. Returns 1 only if
   everything succeeded. */
s32 func_003E93A0(s32 id, s32 text, s32 color, f32 x, f32 y, f32 width, f32 height) {
    s32 created = func_003E5718(id);
    s32 success = func_003E8048(id, text) != 0;
    s32 step;
    if (!created) success = 0;
    step = func_003E8128(id, color) != 0;
    success = success & step;
    step = func_003E85A8(id, width, height) != 0;
    success = success & step;
    step = func_003E7770(id, x, y) != 0;
    return success & step;
}
/* localdecomp:end func_003E93A0 */

/* localdecomp:start func_003E9470 */
extern s32 func_003E93A0(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E7948(s32, f32, f32);
/* Creates a text element as func_003E93A0 does, then sets its drop shadow offset (shadow_x,
   shadow_y) and turns the shadow on. The result covers the offset and shadow flag but only
   forces 0 when the text itself failed. */
s32 func_003E9470(s32 id, s32 text, s32 color, f32 x, f32 y, f32 width, f32 height, f32 shadow_x, f32 shadow_y) {
    s32 success;
    s32 step;
    s32 created;
    created = func_003E93A0(id, text, color, x, y, width, height);
    success = func_003E7948(id, shadow_x, shadow_y) != 0;
    if (created == 0) success = 0;
    step = ((s32 (*)(s32, s32, s32))func_003E7BF0)(id, 0x40, 1) != 0;
    return success & step;
}
/* localdecomp:end func_003E9470 */

/* localdecomp:start func_003E94F0 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E3BD0;
extern S_003E3BD0 D_001DA938_003E94F0[];
extern void *func_003E6FC0();
extern s32 func_003E71A0();
extern s32 func_003E6730();
extern s32 func_003E55B0(s32);
extern s32 D_001D9760;
/* Creates a sprite element with the given color, image, position and size and clears its
   halfword at +0x4A. Returns 1 only if everything succeeded. */
s32 func_003E94F0(s32 id, s32 color, s32 image, f32 x, f32 y, f32 width, f32 height) {
    S_003E3BD0 *manager;
    S_003E3BD0 *gui;
    void *found;
    void *element;
    s32 success;
    s32 step;
    success = func_003E55B0(id);
    step = func_003E7770(id, x, y) != 0;
    if (!success) step = 0;
    success = step;
    step = func_003E8128(id, color) != 0;
    success = success & step;
    step = func_003E85A8(id, width, height) != 0;
    success = success & step;
    step = func_003E8200(id, image) != 0;
    success = success & step;
    manager = D_001DA938_003E94F0;
    if (manager->x4) gui = manager;
    else gui = func_003E6FC0(manager);
    found = (void *)func_003E6730(func_003E71A0(gui), id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, D_001D9760) != 0) ? found : 0;
    *(s16 *)((u8 *)element + 0x4A) = 0;
    return success;
}
/* localdecomp:end func_003E94F0 */

/* localdecomp:start func_003E9628 */
extern s32 func_003EA9C8();
extern s32 func_003E7770(s32, f32, f32);
extern s32 func_003E8128(s32, s32);
extern s32 func_003E85A8(s32, f32, f32);
extern s32 func_003E7860(s32, f32, f32);
/* Creates a frame element with the given color, position, size and bar thickness. Returns 1 only
   if everything succeeded. */
s32 func_003E9628(s32 id, s32 color, f32 x, f32 y, f32 width, f32 height, f32 bar_width, f32 bar_height) {
    s32 created = func_003EA9C8(id);
    s32 success = func_003E7770(id, x, y) != 0;
    s32 step;
    if (!created) success = 0;
    step = func_003E8128(id, color) != 0;
    success = success & step;
    step = func_003E85A8(id, width, height) != 0;
    success = success & step;
    step = func_003E7860(id, bar_width, bar_height) != 0;
    return success & step;
}
/* localdecomp:end func_003E9628 */

/* localdecomp:start func_003E9710 */
extern s32 func_003EAB30();
extern s32 func_003E7770(s32, f32, f32);
extern s32 func_003E8128(s32, s32);
extern s32 func_003E85A8(s32, f32, f32);
extern s32 func_003E8048(s32, s32);
extern s32 func_003E7A38(s32, f32);
/* Creates a text box element with the given string, color, position, size and +0x28 value.
   Returns 1 only if everything succeeded. */
s32 func_003E9710(s32 id, s32 text, s32 color, f32 x, f32 y, f32 width, f32 height, f32 value) {
    s32 created = func_003EAB30(id);
    s32 success = func_003E7770(id, x, y) != 0;
    s32 step;
    if (!created) success = 0;
    step = func_003E8128(id, color) != 0;
    success = success & step;
    step = func_003E85A8(id, width, height) != 0;
    success = success & step;
    step = func_003E8048(id, text) != 0;
    success = success & step;
    step = func_003E7A38(id, value) != 0;
    return success & step;
}
/* localdecomp:end func_003E9710 */

/* localdecomp:start func_003E9808 */
extern void func_003B5418();
 
/* Creates a container element; the id passes straight through in the argument register. */
void func_003E9808(void) {
    func_003B5418();
}
/* localdecomp:end func_003E9808 */

extern u8 D_001D96BC;
extern s32 D_001D9700;
extern s32 D_001D9730;
extern s32 D_001D9760;
extern s32 D_001D9790;
extern s32 D_001D97C0;
extern s32 D_001D97F0;
extern s32 D_001DA948[2];
extern s32 D_001DA968_003E9828[2];
extern s32 D_001DA988[2];
extern s32 D_001DA9A8[2];
extern s32 D_001DA9C8[2];
extern s32 D_001DA9E8_003E9828[2];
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
extern s32 func_003EAD00_003E9828(void *, s32, void *);
extern s32 func_003EAE38_003E9828(void *, s32, void *);
extern s32 func_003EAF58_003E9828(void *, s32, void *);
extern s32 func_003EB0E0_003E9828(void *, s32, void *);
extern s32 func_003EB218_003E9828(void *, s32, void *);
extern s32 func_003EB350_003E9828(void *, s32, void *);
extern s32 func_003EB4F0_003E9828(void *, s32, void *);
extern s32 func_003EB700_003E9828(void *, s32, void *);
extern s32 func_003EB820_003E9828(void *, s32, void *);
extern s32 func_003EBAB8_003E9828(void *, s32, void *);
extern s32 func_003EBFA0_003E9828(void *, s32, void *);
extern s32 func_003EC0D8(void *, s32, void *);
extern s32 func_003EC2D8_003E9828(void *, s32, void *);
extern s32 func_003EC9D0_003E9828(void *, s32, void *);
extern s32 func_003ECAF8_003E9828(void *, s32, void *);
extern s32 func_003ED280_003E9828(void *, s32, void *);
extern s32 func_003ED718_003E9828(void *, s32, void *);
extern s32 func_003ED890_003E9828(void *, s32, void *);
extern s32 func_003EAC98(u8 *p, f32 a, f32 b);
extern s32 func_003EADD0(u8 *p, s32 a, s32 b);
extern s32 func_003EAF08(u8 *p, s32 a);
extern s32 func_003EB028(u8 *p, f32 a, f32 b);
extern s32 func_003EB090(u8 *p, s32 a);
extern s32 func_003EB1B0(u8 *p, s32 a, s32 b);
extern s32 func_003EB2E8(u8 *p, s32 a, u8 *out);
extern s32 func_003EB420(u8 *p, s32 a, s32 b);
extern s32 func_003EB488(u8 *p, s32 a, s32 b);
extern s32 func_003EB5C0(u8 *p, f32 a, f32 b);
extern s32 func_003EB628(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 func_003EB7D0(u8 *p, s32 a);
extern s32 func_003EB8F8(u8 *p, f32 a, f32 b);
extern s32 func_003EB968(u8 *p, s32 a, s32 b);
extern s32 func_003EB9D0(u8 *p, s32 a);
extern s32 func_003EBA28(u8 *p, s32 a, s16 b, s16 c, s32 d);
extern s32 func_003EBB88(u8 *p, f32 a, f32 b);
extern s32 func_003EBBF8(u8 *p, s32 a);
extern s32 func_003EBC50(u8 *p, s32 a, s32 b);
extern s32 func_003EBCB8(u8 *p, s32 a, u8 *out);
extern s32 func_003EBD20(u8 *p, s32 a, s32 b);
extern s32 func_003EBD88(u8 *p, s32 a, s32 b);
extern s32 func_003EBDF0(u8 *p, f32 a, f32 b);
extern s32 func_003EBE58(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 func_003EBF30(u8 *p, f32 a, f32 b);
extern s32 func_003EC078(u8 *p, f32 a);
extern s32 func_003EC1B0(u8 *p, f32 a);
extern s32 func_003EC210(u8 *p, f32 a, f32 b);
extern s32 func_003EC280(u8 *p, s32 a);
extern s32 func_003EC3A8(u8 *p, s32 a, s32 b);
extern s32 func_003EC410(u8 *p, s32 a);
extern s32 func_003EC468(u8 *p, f32 a, f32 b);
extern s32 func_003EC4D0(u8 *p, s32 a, s32 b);
extern s32 func_003EC538(u8 *p, f32 a, f32 b);
extern s32 func_003EC5A0();
extern s32 func_003EC608();
extern s32 func_003EC668(u8 *p, s32 a, s32 b);
extern s32 func_003EC6D0(u8 *p, s32 a, u8 *out);
extern s32 func_003EC738(u8 *p, s32 a, s32 b);
extern s32 func_003EC7A0(u8 *p, s32 a, s32 b);
extern s32 func_003EC808(u8 *p, f32 a, f32 b);
extern s32 func_003EC870(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 func_003EC948(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 func_003ECAA0(u8 *p, f32 a);
extern s32 func_003ECBC8(u8 *p, f32 a, f32 b);
extern s32 func_003ECC30(u8 *p, s32 a, s32 b);
extern s32 func_003ECC98(u8 *p, f32 a, f32 b);
extern s32 func_003ECD00(u8 *p, s32 a);
extern s32 func_003ECD50(u8 *p, s32 a, s32 b);
extern s32 func_003ECDB8(u8 *p, s32 a, u8 *out);
extern s32 func_003ECE20(u8 *p, s32 a, s32 b);
extern s32 func_003ECE88(u8 *p, s32 a, s32 b);
extern s32 func_003ECEF0(u8 *p, f32 a, f32 b);
extern s32 func_003ECF58(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 func_003ED030(u8 *p, f32 a, f32 b);
extern s32 func_003ED098(u8 *p, f32 a, f32 b);
extern s32 func_003ED100(u8 *p, s32 a, s32 b);
extern s32 func_003ED168(u8 *p, f32 a, f32 b);
extern s32 func_003ED1D0(u8 *p, s32 a);
extern s32 func_003ED220();
extern s32 func_003ED350(u8 *p, s32 a, s32 b);
extern s32 func_003ED3B8(u8 *p, s32 a, u8 *out);
extern s32 func_003ED420(u8 *p, s32 a, s32 b);
extern s32 func_003ED488(u8 *p, s32 a, s32 b);
extern s32 func_003ED4F0(u8 *p, f32 a, f32 b);
extern s32 func_003ED558(u8 *p, f32 a);
extern s32 func_003ED5B0(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 func_003ED688(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3);
extern s32 func_003ED7E8();
extern s32 func_003ED840();
extern s32 func_003ED960(u8 *p, s32 a, s32 b);
extern s32 func_003ED9C8(u8 *p, s32 a, u8 *out);
extern s32 func_003EDA30(u8 *p, s32 a, s32 b);
extern s32 func_003EDA98(u8 *p, s32 a, s32 b);
extern s32 func_003EDB00(u8 *p, f32 a, f32 b);
extern s32 func_003EDB68(u8 *p, f32 a, f32 b);
extern s32 func_003EDBD8(u8 *p, s32 a, s32 b);
extern s32 func_003EDC40(u8 *p, f32 a, f32 b);
/* localdecomp:start func_003E9828 */
/* declarations are above the marker in 3E7758.c; the assembler reaches these through lui (not $gp) */
__asm__(".extern D_001D9700, 32");
__asm__(".extern D_001D9730, 32");
__asm__(".extern D_001D9760, 32");
__asm__(".extern D_001D9790, 32");
__asm__(".extern D_001D97C0, 32");
__asm__(".extern D_001D97F0, 32");
__asm__(".extern D_001DA948, 32");
__asm__(".extern D_001DA968_003E9828, 32");
__asm__(".extern D_001DA988, 32");
__asm__(".extern D_001DA9A8, 32");
__asm__(".extern D_001DA9C8, 32");
__asm__(".extern D_001DA9E8_003E9828, 32");

/* On the first call registers, for each property setter, the handler of every element type that
   supports it. Always returns 1. */
s32 func_003E9828(void) {
    if (D_001D96BC == 0) {
        D_001D96BC = 1;
        func_003EAD00_003E9828(D_0031B7C8, D_001D9790, func_003EAC98);
        func_003EAE38_003E9828(D_0031B810, D_001D9790, func_003EADD0);
        func_003EAF58_003E9828(D_0031B8A0, D_001D9790, func_003EAF08);
        func_003EAD00_003E9828(D_0031B858, D_001D9790, func_003EB028);
        func_003EB0E0_003E9828(D_0031B930, D_001D9790, func_003EB090);
        func_003EB218_003E9828(D_0031BC00, D_001D9790, func_003EB1B0);
        func_003EB350_003E9828(D_0031BC48, D_001D9790, func_003EB2E8);
        func_003EB218_003E9828(D_0031BC90, D_001D9790, func_003EB420);
        func_003EB4F0_003E9828(D_0031BCD8, D_001D9790, func_003EB488);
        func_003EAD00_003E9828(D_0031B978, D_001D9790, func_003EB5C0);
        func_003EB700_003E9828(D_0031BD20, D_001D9790, func_003EB628);
        func_003EB820_003E9828(D_001DA9E8_003E9828, D_001D9790, func_003EB7D0);
        func_003EAD00_003E9828(D_0031B7C8, D_001D97C0, func_003EB8F8);
        func_003EAE38_003E9828(D_0031B810, D_001D97C0, func_003EB968);
        func_003EAF58_003E9828(D_0031B8A0, D_001D97C0, func_003EB9D0);
        func_003EBAB8_003E9828(D_0031B8E8, D_001D97C0, func_003EBA28);
        func_003EAD00_003E9828(D_0031B858, D_001D97C0, func_003EBB88);
        func_003EB0E0_003E9828(D_0031B930, D_001D97C0, func_003EBBF8);
        func_003EB218_003E9828(D_0031BC00, D_001D97C0, func_003EBC50);
        func_003EB350_003E9828(D_0031BC48, D_001D97C0, func_003EBCB8);
        func_003EB218_003E9828(D_0031BC90, D_001D97C0, func_003EBD20);
        func_003EB4F0_003E9828(D_0031BCD8, D_001D97C0, func_003EBD88);
        func_003EAD00_003E9828(D_0031B978, D_001D97C0, func_003EBDF0);
        func_003EB700_003E9828(D_0031BD20, D_001D97C0, func_003EBE58);
        func_003EBFA0_003E9828(D_001DA948, D_001D97C0, func_003EBF30);
        func_003EC0D8(D_001DA968_003E9828, D_001D97C0, func_003EC078);
        func_003EC0D8(D_001DA988, D_001D97C0, func_003EC1B0);
        func_003EBFA0_003E9828(D_001DA9A8, D_001D97C0, func_003EC210);
        func_003EC2D8_003E9828(D_0031B9C0, D_001D97C0, func_003EC280);
        func_003EAE38_003E9828(D_0031BA08, D_001D97C0, func_003EC3A8);
        func_003EB820_003E9828(D_001DA9E8_003E9828, D_001D97C0, func_003EC410);
        func_003EAD00_003E9828(D_0031B7C8, D_001D9760, func_003EC468);
        func_003EAE38_003E9828(D_0031B810, D_001D9760, func_003EC4D0);
        func_003EAD00_003E9828(D_0031B858, D_001D9760, func_003EC538);
        func_003EB0E0_003E9828(D_0031B930, D_001D9760, func_003EC5A0);
        func_003EB0E0_003E9828(D_0031BA50, D_001D9760, func_003EC608);
        func_003EB218_003E9828(D_0031BC00, D_001D9760, func_003EC668);
        func_003EB350_003E9828(D_0031BC48, D_001D9760, func_003EC6D0);
        func_003EB218_003E9828(D_0031BC90, D_001D9760, func_003EC738);
        func_003EB4F0_003E9828(D_0031BCD8, D_001D9760, func_003EC7A0);
        func_003EAD00_003E9828(D_0031B978, D_001D9760, func_003EC808);
        func_003EB700_003E9828(D_0031BD20, D_001D9760, func_003EC870);
        func_003EC9D0_003E9828(D_0031BD68, D_001D9760, func_003EC948);
        func_003ECAF8_003E9828(D_0031BDB0, D_001D9760, func_003ECAA0);
        func_003EAD00_003E9828(D_0031B7C8, D_001D9730, func_003ECBC8);
        func_003EAE38_003E9828(D_0031B810, D_001D9730, func_003ECC30);
        func_003EAD00_003E9828(D_0031B858, D_001D9730, func_003ECC98);
        func_003EB0E0_003E9828(D_0031B930, D_001D9730, func_003ECD00);
        func_003EB218_003E9828(D_0031BC00, D_001D9730, func_003ECD50);
        func_003EB350_003E9828(D_0031BC48, D_001D9730, func_003ECDB8);
        func_003EB218_003E9828(D_0031BC90, D_001D9730, func_003ECE20);
        func_003EB4F0_003E9828(D_0031BCD8, D_001D9730, func_003ECE88);
        func_003EAD00_003E9828(D_0031B978, D_001D9730, func_003ECEF0);
        func_003EB700_003E9828(D_0031BD20, D_001D9730, func_003ECF58);
        func_003EBFA0_003E9828(D_001DA9C8, D_001D9730, func_003ED030);
        func_003EAD00_003E9828(D_0031B7C8, D_001D97F0, func_003ED098);
        func_003EAE38_003E9828(D_0031B810, D_001D97F0, func_003ED100);
        func_003EAD00_003E9828(D_0031B858, D_001D97F0, func_003ED168);
        func_003EB0E0_003E9828(D_0031B930, D_001D97F0, func_003ED1D0);
        func_003ED280_003E9828(D_0031BB70, D_001D97F0, func_003ED220);
        func_003EB218_003E9828(D_0031BC00, D_001D97F0, func_003ED350);
        func_003EB350_003E9828(D_0031BC48, D_001D97F0, func_003ED3B8);
        func_003EB218_003E9828(D_0031BC90, D_001D97F0, func_003ED420);
        func_003EB4F0_003E9828(D_0031BCD8, D_001D97F0, func_003ED488);
        func_003EAD00_003E9828(D_0031B978, D_001D97F0, func_003ED4F0);
        func_003ECAF8_003E9828(D_0031BBB8, D_001D97F0, func_003ED558);
        func_003EB700_003E9828(D_0031BD20, D_001D97F0, func_003ED5B0);
        func_003ED718_003E9828(D_0031BB28, D_001D9700, func_003ED688);
        func_003EB0E0_003E9828(D_0031BA98, D_001D9700, func_003ED7E8);
        func_003ED890_003E9828(D_0031BAE0, D_001D9700, func_003ED840);
        func_003EB218_003E9828(D_0031BC00, D_001D9700, func_003ED960);
        func_003EB350_003E9828(D_0031BC48, D_001D9700, func_003ED9C8);
        func_003EB218_003E9828(D_0031BC90, D_001D9700, func_003EDA30);
        func_003EB4F0_003E9828(D_0031BCD8, D_001D9700, func_003EDA98);
        func_003EAD00_003E9828(D_0031B978, D_001D9700, func_003EDB00);
        func_003EAD00_003E9828(D_0031B7C8, D_001D9700, func_003EDB68);
        func_003EAE38_003E9828(D_0031B810, D_001D9700, func_003EDBD8);
        func_003EAD00_003E9828(D_0031B858, D_001D9700, func_003EDC40);
    }
    return 1;
}
/* localdecomp:end func_003E9828 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003EA0A8);

/* localdecomp:start func_003EA0B0 */
typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
extern u8 D_001DAA09;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
void *func_003EA0B0(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA09) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA0B0 */

/* localdecomp:start func_003EA130 */
extern u8 D_001DAA0A;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
void *func_003EA130(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA0A) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA130 */

/* localdecomp:start func_003EA1B0 */
typedef struct { u32 key; void *val; } HE_003E4890;
typedef struct { s32 f0; s32 n; HE_003E4890 e[3]; } HT_003E4890;
extern u8 D_001DAA0B;
/* Returns the handler stored for element type id key in a 3-entry open-addressed table, or 0 if
   there is none. */
void *func_003EA1B0(HT_003E4890 *table, u32 type_id) {
    s32 probe_offset;
    s32 size;
    void *removed;
    s32 i;
    s32 slot;
    void * handler;
    s32 next_offset;
    i = 0;
    size = 3;
    removed = &D_001DAA0B;
    probe_offset = 0;
    for (; i < 3; i++) {
        slot = ((type_id % size) + probe_offset) % size;
        handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != removed) return handler;
        next_offset = probe_offset + 1;
        probe_offset = (type_id & 1) + next_offset;
    }
    return 0;
}
/* localdecomp:end func_003EA1B0 */

/* localdecomp:start func_003EA238 */
typedef struct { u32 key; void *val; } HE_003E4918;
typedef struct { s32 f0; s32 n; HE_003E4918 e[3]; } HT_003E4918;
extern u8 D_001DAA0C;
/* Returns the handler stored for element type id key in a 3-entry open-addressed table, or 0 if
   there is none. */
void *func_003EA238(HT_003E4918 *table, u32 type_id) {
    s32 probe_offset;
    s32 size;
    void *removed;
    s32 i;
    s32 slot;
    void * handler;
    s32 next_offset;
    i = 0;
    size = 3;
    removed = &D_001DAA0C;
    probe_offset = 0;
    for (; i < 3; i++) {
        slot = ((type_id % size) + probe_offset) % size;
        handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != removed) return handler;
        next_offset = probe_offset + 1;
        probe_offset = (type_id & 1) + next_offset;
    }
    return 0;
}
/* localdecomp:end func_003EA238 */

/* localdecomp:start func_003EA2C0 */
extern u8 D_001DAA0D;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
void *func_003EA2C0(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA0D) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA2C0 */

/* localdecomp:start func_003EA340 */
extern u8 D_001DAA0E;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
void *func_003EA340(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA0E) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA340 */

/* localdecomp:start func_003EA3C0 */
extern u8 D_001DAA0F;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
void *func_003EA3C0(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA0F) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA3C0 */

/* localdecomp:start func_003EA440 */
extern u8 D_001DAA10;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
void *func_003EA440(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA10) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA440 */

/* localdecomp:start func_003EA4C0 */
extern u8 D_001DAA11;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
void *func_003EA4C0(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA11) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA4C0 */

/* localdecomp:start func_003EA540 */
extern u8 D_001DAA12;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
void *func_003EA540(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA12) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA540 */

/* localdecomp:start func_003EA5C0 */
extern u8 D_001DAA13;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
void *func_003EA5C0(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA13) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA5C0 */

/* localdecomp:start func_003EA640 */
extern u8 D_001DAA14;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
void *func_003EA640(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA14) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA640 */

/* localdecomp:start func_003EA6C0 */
typedef struct { u32 key; void *val; } HE_003E4DA0;
typedef struct { s32 f0; s32 n; HE_003E4DA0 e[3]; } HT_003E4DA0;
extern u8 D_001DAA15;
/* Returns the handler stored for element type id key in a 3-entry open-addressed table, or 0 if
   there is none. */
void *func_003EA6C0(HT_003E4DA0 *table, u32 type_id) {
    s32 probe_offset;
    s32 size;
    void *removed;
    s32 i;
    s32 slot;
    void * handler;
    s32 next_offset;
    i = 0;
    size = 3;
    removed = &D_001DAA15;
    probe_offset = 0;
    for (; i < 3; i++) {
        slot = ((type_id % size) + probe_offset) % size;
        handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != removed) return handler;
        next_offset = probe_offset + 1;
        probe_offset = (type_id & 1) + next_offset;
    }
    return 0;
}
/* localdecomp:end func_003EA6C0 */

/* localdecomp:start func_003EA748 */
extern u8 D_001DAA16;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
void *func_003EA748(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA16) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA748 */

/* localdecomp:start func_003EA7C8 */
extern u8 D_001DAA17;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
void *func_003EA7C8(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA17) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA7C8 */

/* localdecomp:start func_003EA848 */
extern u8 D_001DAA18;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
void *func_003EA848(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA18) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA848 */

/* localdecomp:start func_003EA8C8 */
extern u8 D_001DAA19;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
void *func_003EA8C8(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA19) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA8C8 */

/* localdecomp:start func_003EA948 */
extern u8 D_001DAA1A;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
void *func_003EA948(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &D_001DAA1A) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA948 */

/* localdecomp:start func_003EA9C8 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E50A8;
extern S_003E50A8 D_001DA938_003EA9C8[];
extern void *func_003E6FC0();
extern s32 func_003E71A0();
extern s32 func_003E7078();
extern s32 func_003E5CB0();
extern s32 func_003E6700();
extern void *func_003EEB18();
extern s32 func_003F2740();
extern void func_003E7758(s32);
extern s32 func_003E7760();
/* Creates a frame element (0x3C bytes, from GUI heap 1) and adds it to the current context under
   the given id. Does nothing if the id is taken; frees the element again if it cannot be added.
   Returns 1 on success. */
s32 func_003EA9C8(s32 id) {
    S_003E50A8 *p;
    S_003E50A8 *q;
    s32 created = 0;
    s32 context;
    s32 memory;
    s32 element;
    s32 bytes;
    s32 heap;
    s32 heap_for_alloc;
    q = D_001DA938_003EA9C8;
    if (!q->x4) q = func_003E6FC0();
    context = func_003E71A0(q);
    func_003E7758(0x3C);
    bytes = func_003E7760();
    if (context != 0) {
        if (func_003E5CB0(context, id) == 0) {
            p = D_001DA938_003EA9C8;
            if (p->x4) q = p;
            else q = func_003E6FC0(p);
            heap_for_alloc = func_003E7078(q, 1);
            memory = (*(s32 (**)(s32, s32))(*(s32 *)heap_for_alloc + 8))(heap_for_alloc, bytes);
            if (memory != 0) {
                element = (s32)func_003EEB18(func_003F2740(0x3C, memory));
                created = func_003E6700(context, element, id) != 0;
                if (created == 0) {
                    (*(void (**)(s32, s32))(*(s32 *)(element + 8) + 8))(element, 2);
                    p = D_001DA938_003EA9C8;
                    if (p->x4) q = p;
                    else q = func_003E6FC0(p);
                    heap = func_003E7078(q, 1);
                    (*(s32 (**)(s32, s32))(*(s32 *)heap + 0xC))(heap, memory);
                }
            }
        }
    }
    return created;
}
/* localdecomp:end func_003EA9C8 */

/* localdecomp:start func_003EAB30 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E5210;
extern S_003E5210 D_001DA938_003EAB30[];
extern void *func_003E6FC0();
extern s32 func_003E71A0();
extern s32 func_003E7078();
extern s32 func_003E5CB0();
extern s32 func_003E6700();
extern void *func_003F0AC0();
extern s32 func_003F2740();
extern void func_003E7758(s32);
extern s32 func_003E7760();
/* Creates a text box element (0x38 bytes, from GUI heap 1) and adds it to the current context
   under the given id. Does nothing if the id is taken; frees the element again if it cannot be
   added. Returns 1 on success. */
s32 func_003EAB30(s32 id) {
    S_003E5210 *p;
    S_003E5210 *q;
    s32 created = 0;
    s32 context;
    s32 memory;
    s32 element;
    s32 bytes;
    s32 heap;
    s32 heap_for_alloc;
    q = D_001DA938_003EAB30;
    if (!q->x4) q = func_003E6FC0();
    context = func_003E71A0(q);
    func_003E7758(0x38);
    bytes = func_003E7760();
    if (context != 0) {
        if (func_003E5CB0(context, id) == 0) {
            p = D_001DA938_003EAB30;
            if (p->x4) q = p;
            else q = func_003E6FC0(p);
            heap_for_alloc = func_003E7078(q, 1);
            memory = (*(s32 (**)(s32, s32))(*(s32 *)heap_for_alloc + 8))(heap_for_alloc, bytes);
            if (memory != 0) {
                element = (s32)func_003F0AC0(func_003F2740(0x38, memory));
                created = func_003E6700(context, element, id) != 0;
                if (created == 0) {
                    (*(void (**)(s32, s32))(*(s32 *)(element + 8) + 8))(element, 2);
                    p = D_001DA938_003EAB30;
                    if (p->x4) q = p;
                    else q = func_003E6FC0(p);
                    heap = func_003E7078(q, 1);
                    (*(s32 (**)(s32, s32))(*(s32 *)heap + 0xC))(heap, memory);
                }
            }
        }
    }
    return created;
}
/* localdecomp:end func_003EAB30 */
