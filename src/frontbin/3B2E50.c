#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_003B2E50(void);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B2A00.c's earlier functions */
extern s32 *func_003B2DC8(s32 idx);

/* localdecomp:start func_003B2E50 */
extern void func_003A9CA8();
extern s32 func_003E9470();
extern void func_003E72B8(s32);
extern void *func_003E6C08();
extern s32 func_003E5AA0();
extern s32 func_003E6CD8();
extern s32 *func_003B42C0();
extern void *func_003B42F8(s32);
extern s32 *func_003B4380();
extern s32 *func_003B43B0(s32);
extern s32 func_003E69B0();
extern s32 func_003E6D10();
extern s32 func_003E6E10();
extern u8 D_001DA938[];
extern u8 D_0022E820[];
extern u8 D_0022E420[];
/* Initializes the GUI: registers the element types, sets up context 0, installs the ten image
   sources in the manager and gives it two memory pools. Returns 0 if a pool could not be set up. */
s32 func_003B2E50(void) {
    s32 ok = 1;
    s32 i;
    s32 result;
    void *gui;
    u8 *manager;
    func_003A9CA8(1);
    func_003E9470();
    func_003E72B8(1);
    func_003E6C08();
    manager = D_001DA938;
    if (*(s32 *)(manager + 0x4) != 0) {
        gui = manager;
    } else {
        gui = func_003E6C08();
    }
    for (i = 0; i < 1; i++) {
        func_003E5AA0(func_003B2DC8(i), i);
        func_003E6CD8(gui, i, func_003B2DC8(i));
    }
    func_003E69B0(gui, 0, func_003B42C0());
    func_003E69B0(gui, 1, func_003B42F8(0));
    func_003E69B0(gui, 2, func_003B42F8(1));
    func_003E69B0(gui, 3, func_003B42F8(2));
    func_003E69B0(gui, 4, func_003B42F8(3));
    func_003E69B0(gui, 5, func_003B4380());
    func_003E69B0(gui, 6, func_003B43B0(0));
    func_003E69B0(gui, 7, func_003B43B0(1));
    func_003E69B0(gui, 8, func_003B43B0(2));
    func_003E69B0(gui, 9, func_003B43B0(3));
    result = func_003E6D10(gui, 0, 0x400, D_0022E820, 0x10);
    ok = (ok != 0) & (result != 0);
    result = func_003E6D10(gui, 1, 0x12000, D_0022E420, 0xC0);
    ok = (ok != 0) & (result != 0);
    func_003E6E10(gui, 0);
    return ok;
}
/* localdecomp:end func_003B2E50 */
