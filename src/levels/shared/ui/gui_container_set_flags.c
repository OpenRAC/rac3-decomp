#include "common.h"

/* localdecomp:start func_L01_00518590 */
extern s32 func_L01_00518590(s32 arg0, s32 arg1, s32 arg2);
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern s32 func_003E6DE8();

typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E37F0;
extern S_003E37F0 D_L01_001E15E0[];
extern s32 D_L01_001DC150;
extern void func_003EE160(void *p, s32, s32);
/* Sets or clears mask bits in a container element's block flags (bit 1 clips children to its
   rectangle). Returns 1 for a container, else 0. */
s32 func_L01_00518590(s32 element_id, s32 mask, s32 set) {
    S_003E37F0 *ready_manager;
    S_003E37F0 *manager;
    void *element;
    void *container;
    s32 result = 0;
    manager = D_L01_001E15E0;
    if (manager->x4) ready_manager = manager;
    else ready_manager = func_003E6C08(manager);
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    container = (element != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_L01_001DC150) != 0) ? element : 0;
    if (container != 0) {
        result = 1;
        func_003EE160(container, mask, set);
    }
    return result;
}
/* localdecomp:end func_L01_00518590 */

LINKER_REMNANT("asm/levels", func_L01_00518648);
