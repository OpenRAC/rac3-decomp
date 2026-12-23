#include "common.h"

typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E37F0;

/* localdecomp:start func_L01_00518670 */
extern s32 func_L01_00518670(s32 arg0, s32 arg1, s32 arg2);
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern s32 func_003E6DE8();

extern S_003E37F0 D_L01_001E15E0[];
extern s32 D_L01_001DC210_00518670;
extern void func_003F0BE8(void *p, s32, s32);
/* Sets the two mode bits of a text block element from two 0/1 arguments: bit 1 follows mode_a,
   bit 2 is the inverse of mode_b. Returns 1 for such an element, else 0. */
s32 func_L01_00518670(s32 element_id, s32 mode_a, s32 mode_b) {
    S_003E37F0 *ready_manager;
    S_003E37F0 *manager;
    void *element;
    void *textbox;
    s32 result = 0;
    manager = D_L01_001E15E0;
    if (manager->x4) ready_manager = manager;
    else ready_manager = func_003E6C08(manager);
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    textbox = (element != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_L01_001DC210_00518670) != 0) ? element : 0;
    if (textbox != 0) {
        result = 1;
        func_003F0BE8(textbox, mode_a, mode_b);
    }
    return result;
}
/* localdecomp:end func_L01_00518670 */

/* localdecomp:start func_L01_00518728 */
extern s32 func_L01_00518728(s32 arg0, s32 arg1, s32 arg2);
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern void *func_003E6C08();
extern s32 func_003E6DE8();

extern S_003E37F0 D_L01_001E15E0[];
extern s32 D_L01_001DC210;
extern void func_003F0B70(void *p, s32, s32);
/* Sets or clears mask bits in a text block element's option flags (+0x48 of its block). Returns
   1 for such an element, else 0. */
s32 func_L01_00518728(s32 element_id, s32 mask, s32 set) {
    S_003E37F0 *ready_manager;
    S_003E37F0 *manager;
    void *element;
    void *textbox;
    s32 result = 0;
    manager = D_L01_001E15E0;
    if (manager->x4) ready_manager = manager;
    else ready_manager = func_003E6C08(manager);
    element = (void *)func_003E6378(func_003E6DE8(ready_manager), element_id);
    textbox = (element != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_L01_001DC210) != 0) ? element : 0;
    if (textbox != 0) {
        result = 1;
        func_003F0B70(textbox, mask, set);
    }
    return result;
}
/* localdecomp:end func_L01_00518728 */
