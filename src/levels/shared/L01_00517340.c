#include "common.h"

typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E23C0;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E1E50;

/* localdecomp:start func_L01_00517340 */
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2618;

extern S_003E2618 D_L01_001E15E0_00517340;
extern s32 func_L01_00515E00(void *);
extern s32 func_L01_00515340();
extern void *func_L01_00515BD0();
extern s32 D_L01_001DC0B8;
extern u8 func_L01_00519C98[];
extern u8 D_L01_0026DFA8[];

/* Finds a GUI element by id and passes four values to its type's handler from the table
   D_L01_0026DFA8; callers pass color words, probably one per corner. Returns the handler's
   result, 0 without element or handler. */
s32 func_L01_00517340(s32 element_id, s32 value0, s32 value1, s32 value2, s32 value3) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32, s32, s32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E2618 *manager;

    result = 0;
    manager = &D_L01_001E15E0_00517340;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_L01_00515BD0(manager);
    }
    element = (void *)func_L01_00515340(func_L01_00515E00(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_L01_001DC0B8) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))func_L01_00519C98)(D_L01_0026DFA8, element_type);
        if (handler != 0) {
            result = handler(element, value0, value1, value2, value3);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00517340 */

/* localdecomp:start func_L01_00517448 */
extern s32 func_L01_00517448(s32, s32, s32);
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern s32 D_L01_001DC0B8;

extern u8 func_L01_00519D18_00517448[];
extern S_003E23C0 D_L01_001E15E0;
extern u8 D_L01_0026DDB0[];
/* Finds a GUI element by id and passes two values to its type's handler from the table
   D_L01_0026DDB0. Returns the handler's result, 0 without element or handler. */
s32 func_L01_00517448(s32 element_id, s32 value0, s32 value1) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E23C0 *manager;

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
        handler = (void *)((void *(*)(void *, s32))func_L01_00519D18_00517448)(D_L01_0026DDB0, element_type);
        if (handler != 0) {
            result = handler(element, value0, value1);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00517448 */

LINKER_REMNANT("asm/levels", func_L01_00517530);

/* localdecomp:start func_L01_00517538 */
extern S_003E23C0 D_L01_001E15E0;
extern s32 func_L01_00517538(s32, f32, f32);

extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern u8 func_L01_00519600[];
extern s32 D_L01_001DC0B8;
extern u8 D_L01_0026DA98[];
/* Sets a GUI element's width and height (screen fractions; text takes them as its scale) through
   its type's handler. Returns the handler's result, 0 without element or handler. */
s32 func_L01_00517538(s32 element_id, f32 width, f32 height) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E1E50 *manager;

    result = 0;
    manager = &(*(S_003E1E50 *)&D_L01_001E15E0);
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
        handler = (void *)((void *(*)(void *, s32))func_L01_00519600)(D_L01_0026DA98, element_type);
        if (handler != 0) {
            result = handler(element, width, height);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00517538 */
