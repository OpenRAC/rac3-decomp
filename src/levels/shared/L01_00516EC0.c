#include "common.h"

typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2618;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2808;

LINKER_REMNANT("asm/levels", func_L01_00516EC0);

/* localdecomp:start func_L01_00516EC8 */
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern s32 D_L01_001DC0B8;
extern s32 func_003E6DE8();

extern u8 func_L01_00519A10[];
extern S_003E2618 D_L01_001E15E0;
extern u8 D_L01_0026DF60[];
/* Gets a GUI element's bounds: finds element_id in the GUI manager and calls its type's handler
   with four output pointers (left, top, right, bottom). Returns the handler's result, 0 without
   element or handler. */
s32 func_L01_00516EC8(s32 element_id, s32 left_out, s32 top_out, s32 right_out, s32 bottom_out) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32, s32, s32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E2618 *manager;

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
        handler = (void *)((void *(*)(void *, s32))func_L01_00519A10)(D_L01_0026DF60, element_type);
        if (handler != 0) {
            result = handler(element, left_out, top_out, right_out, bottom_out);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00516EC8 */

LINKER_REMNANT("asm/levels", func_L01_00516FD0);

/* localdecomp:start func_L01_00516FD8 */
extern S_003E2618 D_L01_001E15E0;
extern s32 func_L01_00516FD8(s32, s32);
extern s32 func_L01_00516FD8();
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern s32 D_L01_001DC0B8;
extern s32 func_003E6DE8();

extern u8 func_L01_00519A90[];
extern u8 D_L01_0026DAE0[];
/* Sets the string of a text element. The pointer is kept, not copied. Returns the type handler's
   result, 0 without element or handler. */
s32 func_L01_00516FD8(s32 element_id, s32 text) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E2808 *manager;

    result = 0;
    manager = &(*(S_003E2808 *)&D_L01_001E15E0);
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
        handler = (void *)((void *(*)(void *, s32))func_L01_00519A90)(D_L01_0026DAE0, element_type);
        if (handler != 0) {
            result = handler(element, text);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00516FD8 */

LINKER_REMNANT("asm/levels", func_L01_005170B0);

/* localdecomp:start func_L01_005170B8 */
extern S_003E2618 D_L01_001E15E0;
extern s32 func_L01_005170B8(s32, s32);
extern s32 func_L01_005170B8();
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern s32 D_L01_001DC0B8;
extern s32 func_003E6DE8();

extern u8 func_L01_00519B90[];
extern u8 D_L01_0026DB70[];
/* Sets a GUI element's color (an RGBA word) through its type's handler. Returns the handler's
   result, 0 without element or handler. */
s32 func_L01_005170B8(s32 element_id, s32 colour) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E2808 *manager;

    result = 0;
    manager = &(*(S_003E2808 *)&D_L01_001E15E0);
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
        handler = (void *)((void *(*)(void *, s32))func_L01_00519B90)(D_L01_0026DB70, element_type);
        if (handler != 0) {
            result = handler(element, colour);
        }
    }
    return result;
}
/* localdecomp:end func_L01_005170B8 */

/* localdecomp:start func_L01_00517190 */
extern S_003E2618 D_L01_001E15E0;
extern s32 func_L01_00517190(s32, s32);
extern s32 func_L01_00517190();
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern s32 D_L01_001DC0B8;
extern s32 func_003E6DE8();

extern u8 func_L01_00519B90[];
extern u8 D_L01_0026DC90[];
/* Sets the sprite of a sprite element through its type's handler. Returns the handler's result,
   0 without element or handler. */
s32 func_L01_00517190(s32 element_id, s32 sprite) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E2808 *manager;

    result = 0;
    manager = &(*(S_003E2808 *)&D_L01_001E15E0);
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
        handler = (void *)((void *(*)(void *, s32))func_L01_00519B90)(D_L01_0026DC90, element_type);
        if (handler != 0) {
            result = handler(element, sprite);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00517190 */
