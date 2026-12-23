#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *func_003B5388();
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003B5580(void);
extern s32 func_003B5418(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B5350 */
extern s32 func_003E8960();
 
/* Exit callback of the screen made by func_003B5388: releases GUI slots 16 and 17. */
void func_003B5350(void) {
    func_003E8960(0x10);
    func_003E8960(0x11);
}
/* localdecomp:end func_003B5350 */

/* localdecomp:start func_003B5378 */
/* Empty draw callback of the screen made by func_003B5388. */
s32 func_003B5378(void) {
}
/* localdecomp:end func_003B5378 */

/* localdecomp:start func_003B5380 */
/* Second empty draw callback of the screen made by func_003B5388. */
s32 func_003B5380(void) {
}
/* localdecomp:end func_003B5380 */

/* localdecomp:start func_003B5388 */
extern s32 func_003E7358(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 D_001DA160;
extern s32 D_001DA148[2];
extern void func_003B4C30();
extern void func_003B5350(void);
extern void func_003B5088();
extern s32 func_003B5378(void);
extern s32 func_003B5380(void);
/* Returns the screen object with the callbacks func_003B4C30, func_003B5350, func_003B5088 and
   two empty ones, constructing it on first use. It is probably the pause menu. */
void *func_003B5388() {
    if (D_001DA160 == 0) {
        func_003E7358(D_001DA148, (s32)func_003B4C30, (s32)func_003B5350, (s32)func_003B5088, (s32)func_003B5378, (s32)func_003B5380);
        D_001DA160 = 1;
    }
    return D_001DA148;
}
/* localdecomp:end func_003B5388 */

/* localdecomp:start func_003B53E0 */
/* Calls func_003B5388, so it returns that screen; the argument is not used by it. */
void func_003B53E0(s32 unused) {
    func_003B5388(unused);
}
/* localdecomp:end func_003B53E0 */

/* localdecomp:start func_003B5400 */
extern u8 D_00337690[];
 
/* Returns the address of the i-th 0x9000-byte buffer in D_00337690. */
void *func_003B5400(s32 i) {
    return D_00337690 + i * 0x9000;
}
/* localdecomp:end func_003B5400 */

/* localdecomp:start func_003B5418 */
typedef struct { void *f0; void *f4; void *(*f8)(void *, void *); void (*fC)(void *, void *); } VT_3AFAA8;
typedef struct { VT_3AFAA8 *vt; } O_3AFAA8;
typedef struct { void *f0; void *f4; void (*f8)(void *, s32); } VT2_3AFAA8;
typedef struct { s32 f0; s32 f4; VT2_3AFAA8 *vt; } P_3AFAA8;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_3AFAA8;
extern u8 D_001DA938[];
extern void *func_003E6FC0();
extern s32 func_003E71A0();
extern void func_003E7758(s32);
extern s32 func_003E7760();
extern s32 func_003E5CB0();
extern s32 func_003E7078();
extern s32 func_003F2740(s32, s32);
extern s32 func_003EE310();
extern void func_003E6700();
/* Creates the GUI element with id a0 on the current page unless one is already there, using
   memory from the manager's pool. Returns 1 when a new element was registered, else 0; if
   registering fails the element is destroyed and freed again. */
s32 func_003B5418(s32 id) {
    S_3AFAA8 *manager;
    void *manager_ptr;
    void *page;
    void *pool_arg;
    void *memory;
    P_3AFAA8 *element;
    O_3AFAA8 *pool;
    s32 created = 0;
    manager_ptr = D_001DA938;
    if (((S_3AFAA8 *)manager_ptr)->f4 == 0) manager_ptr = func_003E6FC0();
    page = (void *)func_003E71A0(manager_ptr);
    func_003E7758(0x30);
    pool_arg = (void *)func_003E7760();
    if (page != 0) {
        if (func_003E5CB0(page, id) == 0) {
            manager = (S_3AFAA8 *)D_001DA938;
            if (manager->f4 != 0) manager_ptr = manager; else manager_ptr = func_003E6FC0(manager);
            pool = (O_3AFAA8 *)func_003E7078(manager_ptr, 1);
            memory = pool->vt->f8(pool, pool_arg);
            if (memory != 0) {
                element = (P_3AFAA8 *)func_003EE310(func_003F2740(0x30, (s32)memory));
                created = ((s32 (*)())func_003E6700)(page, element, id) != 0;
                if (created == 0) {
                    element->vt->f8(element, 2);
                    manager = (S_3AFAA8 *)D_001DA938;
                    if (manager->f4 != 0) manager_ptr = manager; else manager_ptr = func_003E6FC0(manager);
                    pool = (O_3AFAA8 *)func_003E7078(manager_ptr, 1);
                    pool->vt->fC(pool, memory);
                }
            }
        }
    }
    return created;
}
/* localdecomp:end func_003B5418 */

/* localdecomp:start func_003B5580 */
extern s32 func_003E7358(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 D_001DA180;
extern s32 D_001DA168[2];
extern void func_003B55D8();
extern void func_003B5B80(void);
extern void func_003B5890();
extern void func_003B5BC8(void);
extern void func_003B5BE8(void);
/* Returns the address of the options screen object (func_003B55D8 enters it, func_003B5890
   updates it), constructing it on first use. */
s32 func_003B5580(void) {
    if (D_001DA180 == 0) {
        func_003E7358(D_001DA168, (s32)func_003B55D8, (s32)func_003B5B80, (s32)func_003B5890, (s32)func_003B5BC8, (s32)func_003B5BE8);
        D_001DA180 = 1;
    }
    return (s32)D_001DA168;
}
/* localdecomp:end func_003B5580 */
