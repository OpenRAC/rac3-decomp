#include "common.h"

typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E1E50;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E23C0;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2118;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E21F8;
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E24B0;

/* localdecomp:start func_L01_00516438 */
extern f32 D_L01_001DC0E8;
extern f32 D_L01_001DC0EC;
extern void func_003E7268(void);
/* Stores two floats, probably the screen width and height, and recomputes the GUI's scale
   factors. */
void func_L01_00516438(f32 width, f32 height) {
    D_L01_001DC0E8 = width;
    D_L01_001DC0EC = height;
    func_003E7268();
}
/* localdecomp:end func_L01_00516438 */

/* localdecomp:start func_L01_00516458 */
extern s32 D_L01_001DC108_00516458;

/* Sets the word at D_L01_001DC108. */
void func_L01_00516458(s32 value) {
    D_L01_001DC108_00516458 = value;
}
/* localdecomp:end func_L01_00516458 */

/* localdecomp:start func_L01_00516460 */
extern s32 D_L01_001DC108_00516460;
/* Returns the word at D_L01_001DC108. */
s32 func_L01_00516460(void) {
    return D_L01_001DC108_00516460;
}
/* localdecomp:end func_L01_00516460 */

/* localdecomp:start func_L01_00516468 */
/* Does nothing. */
void func_L01_00516468(void) {

}
/* localdecomp:end func_L01_00516468 */

/* localdecomp:start func_L01_00516470 */
extern s32 func_L01_00516470(s32, f32, f32);

extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern u8 func_L01_00519600[];
extern s32 D_L01_001DC0B8;
extern S_003E1E50 D_L01_001E15E0;
extern u8 D_L01_0026DA08[];
/* Sets a GUI element's position (screen fractions) through its type's handler. Returns the
   handler's result, 0 without element or handler. */
s32 func_L01_00516470(s32 element_id, f32 x, f32 y) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E1E50 *manager;

    result = 0;
    manager = &D_L01_001E15E0;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_L01_001DC0B8) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_L01_00519600)(D_L01_0026DA08, element_type);
        if (handler != 0) {
            result = handler(element, x, y);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00516470 */

/* localdecomp:start func_L01_00516558 */
extern S_003E1E50 D_L01_001E15E0;
extern s32 func_L01_00516558(s32, s32, s32);
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern s32 D_L01_001DC0B8;

extern u8 func_L01_00519680[];
extern u8 D_L01_0026DA50[];
/* Finds a GUI element by id and passes two words to its type's handler from the table
   D_L01_0026DA50. Returns the handler's result, 0 without element or handler. */
s32 func_L01_00516558(s32 element_id, s32 value0, s32 value1) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E23C0 *manager;

    result = 0;
    manager = &(*(S_003E23C0 *)&D_L01_001E15E0);
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_L01_001DC0B8) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_L01_00519680)(D_L01_0026DA50, element_type);
        if (handler != 0) {
            result = handler(element, value0, value1);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00516558 */

/* localdecomp:start func_L01_00516640 */
extern s32 func_L01_00515E00(void *);
extern s32 func_L01_00515340();
extern void *func_L01_00515BD0();
extern void *func_L01_00519700();
extern s32 D_L01_001DC0B8_00516640;
extern S_003E1E50 D_L01_001E15E0_00516640;
extern u8 D_L01_001E1670;
__asm__(".extern D_L01_001E1670, 64");

/* Finds a GUI element by id and passes two floats to its type's handler from the table
   D_L01_001E1670. Returns the handler's result, 0 without element or handler. */
s32 func_L01_00516640(s32 element_id, f32 value0, f32 value1) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E1E50 *manager;

    result = 0;
    manager = &D_L01_001E15E0_00516640;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_L01_00515BD0(manager);
    }
    element = (void *)func_L01_00515340(func_L01_00515E00(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_L01_001DC0B8_00516640) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_L01_00519700)(&D_L01_001E1670, element_type);
        if (handler != 0) {
            result = handler(element, value0, value1);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00516640 */

/* localdecomp:start func_L01_00516728 */
extern s32 func_L01_00516728(s32, f32, f32);

extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern u8 func_L01_00519600[];
extern s32 D_L01_001DC0B8;
extern S_003E1E50 D_L01_001E15E0;
extern u8 D_L01_0026DBB8[];
/* Sets the offset of a GUI element's drop shadow through its type's handler. Returns the
   handler's result, 0 without element or handler. */
s32 func_L01_00516728(s32 element_id, f32 x, f32 y) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E1E50 *manager;

    result = 0;
    manager = &D_L01_001E15E0;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_L01_001DC0B8) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_L01_00519600)(D_L01_0026DBB8, element_type);
        if (handler != 0) {
            result = handler(element, x, y);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00516728 */

LINKER_REMNANT("asm/levels", func_L01_00516810);

/* localdecomp:start func_L01_00516818 */
extern S_003E1E50 D_L01_001E15E0;
extern s32 func_L01_00516818(s32, f32);
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern s32 D_L01_001DC0B8;

extern u8 D_L01_001E1610[];
/* Finds a GUI element by id and passes one float to its type's handler from the table
   D_L01_001E1610. Returns the handler's result, 0 without element or handler. */
s32 func_L01_00516818(s32 element_id, f32 value)
{
  s32 *ready_manager;
  unsigned char missing;
  s32 (*handler)(void *, f32);
  s32 result;
  s32 element_type;
  void *element;
  S_003E2118 *manager;
  result = 0;
  manager = &(*(S_003E2118 *)&D_L01_001E15E0);
  if (manager->f4 != 0)
  {
    ready_manager = (s32 *) manager;
  }
  else
  {
    ready_manager = (s32 *) func_003E6C08(manager);
  }
  element = (void *) func_003E6378(func_003E6DE8(ready_manager), element_id);
  missing = element == 0;
  if (missing || ((*((s32 (**)(void *, s32)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0x10)))(element, D_L01_001DC0B8) == 0))
  {
    element = 0;
  }
  if (element != 0)
  {
    element_type = (*((s32 (**)(void *)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0xC)))(element);
 do { } while (0);
    handler = (void *) func_L01_00519788(D_L01_001E1610, element_type);
    if (handler != 0)
    {
      result = handler(element, value);
    }
  }
  return result;
}
/* localdecomp:end func_L01_00516818 */

/* localdecomp:start func_L01_005168F0 */
extern S_003E1E50 D_L01_001E15E0;
extern s32 func_L01_005168F0(s32, f32);
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern s32 D_L01_001DC0B8;

extern u8 func_L01_00519810[];
extern u8 D_L01_0026DFF0[];
/* Sets a GUI element's rotation angle through its type's handler. Returns the handler's result,
   0 without element or handler. */
s32 func_L01_005168F0(s32 element_id, f32 angle) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E21F8 *manager;

    result = 0;
    manager = &(*(S_003E21F8 *)&D_L01_001E15E0);
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_L01_001DC0B8) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_L01_00519810)(D_L01_0026DFF0, element_type);
        if (handler != 0) {
            result = handler(element, angle);
        }
    }
    return result;
}
/* localdecomp:end func_L01_005168F0 */

/* localdecomp:start func_L01_005169C8 */
extern S_003E1E50 D_L01_001E15E0;
extern s32 func_L01_005169C8(s32, f32);
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern s32 D_L01_001DC0B8;

extern u8 func_L01_00519810[];
extern u8 D_L01_0026DDF8[];
/* Sets the animation frame of a model element through its type's handler. Returns the handler's
   result, 0 without element or handler. */
s32 func_L01_005169C8(s32 element_id, f32 frame) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E21F8 *manager;

    result = 0;
    manager = &(*(S_003E21F8 *)&D_L01_001E15E0);
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_L01_001DC0B8) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_L01_00519810)(D_L01_0026DDF8, element_type);
        if (handler != 0) {
            result = handler(element, frame);
        }
    }
    return result;
}
/* localdecomp:end func_L01_005169C8 */

/* localdecomp:start func_L01_00516AA0 */
extern S_003E1E50 D_L01_001E15E0;
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern s32 D_L01_001DC0B8;

extern u8 func_L01_00519890[];
extern u8 D_L01_0026DE40[];
/* Sets or clears bits of a GUI element's flags word through its type's handler. Returns the
   handler's result, 0 without element or handler. */
s32 func_L01_00516AA0(s32 element_id, s32 mask, s32 set) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E23C0 *manager;

    result = 0;
    manager = &(*(S_003E23C0 *)&D_L01_001E15E0);
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_L01_001DC0B8) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_L01_00519890)(D_L01_0026DE40, element_type);
        if (handler != 0) {
            result = handler(element, mask, set);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00516AA0 */

LINKER_REMNANT("asm/levels", func_L01_00516B88);

/* localdecomp:start func_L01_00516B90 */
extern S_003E1E50 D_L01_001E15E0;
extern s32 func_L01_00516B90(s32, s32, s32);
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern s32 D_L01_001DC0B8;

extern u8 func_L01_00519890_00516B90[];
extern u8 D_L01_0026DED0[];
/* Finds a GUI element by id and passes two words to its type's handler from the table
   D_L01_0026DED0. Returns the handler's result, 0 without element or handler. */
s32 func_L01_00516B90(s32 element_id, s32 value0, s32 value1) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E23C0 *manager;

    result = 0;
    manager = &(*(S_003E23C0 *)&D_L01_001E15E0);
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_L01_001DC0B8) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_L01_00519890_00516B90)(D_L01_0026DED0, element_type);
        if (handler != 0) {
            result = handler(element, value0, value1);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00516B90 */

/* localdecomp:start func_L01_00516C78 */
extern S_003E1E50 D_L01_001E15E0;
extern s32 func_L01_00516C78(s32, s32, s32);
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern s32 D_L01_001DC0B8;

extern u8 func_L01_00519990_00516C78[];
extern u8 D_L01_0026DF18[];
/* Sets a GUI element's horizontal and vertical alignment (1 start, 2 middle, 3 end, probably)
   through its type's handler. Returns the handler's result, 0 without element or handler. */
s32 func_L01_00516C78(s32 element_id, s32 horizontal, s32 vertical) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E23C0 *manager;

    result = 0;
    manager = &(*(S_003E23C0 *)&D_L01_001E15E0);
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_003E6C08(manager);
    }
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_L01_001DC0B8) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_L01_00519990_00516C78)(D_L01_0026DF18, element_type);
        if (handler != 0) {
            result = handler(element, horizontal, vertical);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00516C78 */

/* localdecomp:start func_L01_00516D60 */
extern S_003E1E50 D_L01_001E15E0;
extern s32 func_L01_00516D60(s32, s32);
extern s32 func_L01_00516D60(s32 arg0, s32 arg1);
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();

extern s32 func_003E6DE8();
extern s32 D_L01_001DC120;
extern void func_003EDAD0(void *p, s32, s32);
/* Shows or hides the GUI element with the given id. Returns 1 when it is found, else 0. */
s32 func_L01_00516D60(s32 element_id, s32 visible) {
    S_003E24B0 *ready_manager;
    S_003E24B0 *manager;
    void *element;
    void *checked;
    s32 result = 0;
    manager = ((S_003E24B0 *)&D_L01_001E15E0);
    if (manager->x4) ready_manager = manager;
    else ready_manager = func_003E6C08(manager);
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    checked = (element != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_L01_001DC120) != 0) ? element : 0;
    if (checked != 0) {
        result = 1;
        func_003EDAD0(checked, 1, visible);
    }
    return result;
}
/* localdecomp:end func_L01_00516D60 */
