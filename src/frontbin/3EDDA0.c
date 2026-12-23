#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003F2380();
extern s32 func_003EDF58();
extern void func_003EE160(void *p, s32, s32);
typedef struct S_3E7EC8 S_3E7EC8;
typedef struct { u8 pad[0x10]; s32 (*f10)(S_3E7EC8 *, s32); } V_3E7EC8;
struct S_3E7EC8 { u8 pad[8]; V_3E7EC8 *vt; };
extern s32 func_003EDDA0(S_3E7EC8 *a, s32 b);
extern void func_003EDED8();
typedef struct { u8 p0[8]; void *f8; u8 pC[4]; s32 f10, f14, f18, f1C; f32 f20, f24; s32 f28; } O_3E8420;
/* --- end of declarations from other files --- */

typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E8838;
typedef struct { s32 *e[16]; s32 pad[2]; s32 n; } O_003E8838;
typedef struct { u8 p0[0x2C]; O_003E8838 *x2C; } T_003E8838;
extern S_003E8838 D_001DA938_003EDDA0[];
extern s32 *func_003E6C08();
extern s32 func_003E6DE8();
extern s32 func_003E6378();
extern s32 D_001D96D0;
extern s32 func_003E7118();
extern void func_003E7108();
/* localdecomp:start func_003EDDA0 */
/* Adds the element with the given id to a container, taking a reference. Returns 1 when added; 0
   if the element does not exist, is already a child or the container holds 16. */
s32 func_003EDDA0(S_3E7EC8 *element, s32 child_id) {
    T_003E8838 *container = (T_003E8838 *)element;
    S_003E8838 *ready_manager;
    S_003E8838 *manager;
    void *found;
    s32 child;
    s32 i, matches;
    s32 *entry;
    manager = D_001DA938_003EDDA0;
    if (manager->x4) ready_manager = manager;
    else ready_manager = (S_003E8838 *)func_003E6C08(manager);
    found = (void *)func_003E6378(func_003E6DE8(ready_manager), child_id);
    if (found == 0 || (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, D_001D96D0) == 0) found = 0;
    child = (s32)found;
    if (child == 0) return 0;
    matches = 0;
    for (i = 0; i < container->x2C->n; i++) {
        if (*(s32 *)((i << 2) + (s32)container->x2C) == child) matches++;
    }
    if (matches != 0) return 0;
    if (container->x2C->n < 16) {
        entry = (s32 *)((container->x2C->n << 2) + (s32)container->x2C);
        if (*entry != 0) func_003E7118(*entry);
        *entry = child;
        if (child != 0) func_003E7108(child);
        container->x2C->n = container->x2C->n + 1;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EDDA0 */

/* localdecomp:start func_003EDED8 */
extern s32 func_003E7118();
typedef struct { s32 a[0x12]; s32 x48; } S_E8;
typedef struct { u8 p[0x2C]; S_E8 *x2C; } T_E8;
/* Releases every child of a container and empties its entries; the count is left as it was. */
void func_003EDED8(T_E8 *container) {
    s32 i;
    for (i = 0; i < container->x2C->x48; i++) {
        s32 *entry = (s32 *)((u8 *)(i << 2) + (s32)container->x2C);
        if (*entry != 0) {
            func_003E7118(*entry);
        }
        *entry = 0;
    }
}
/* localdecomp:end func_003EDED8 */

typedef struct { s32 *arr[16]; s32 x40, x44, x48, x4C, x50, x54; f32 x58, x5C; } O_3E89F0;
typedef struct { u8 p0[8]; void *f8; u8 p1[0x2C - 0xC]; O_3E89F0 *x2C; } T_3E89F0;
typedef struct { s32 (*f0)(); s32 (*f4)(); s32 (*f8)(); } VT_3E89F0;
extern u8 D_001D9708[8];
void **func_003E6CC0(s32 *, s32);
/* localdecomp:start func_003EDF58 */
/* func_003F2388 is operator new (size, heap): under the name malloc gcc knows its result aliases nothing */
extern void *malloc(s32, s32) __asm__("func_003F2388");
/* Constructs a container element: the base element plus a child list from the GUI's heap
   covering the whole rectangle, with clipping off. Returns the element. */
s32 func_003EDF58(T_3E89F0 *element) {
    S_003E8838 *manager;
    void **heap;
    O_3E89F0 *list;
    s32 i;
    s32 **entry;
    func_003ED988((O_3E8420 *)element);
    element->f8 = &D_001D9708;
    if (D_001DA938_003EDDA0->x4 != 0) manager = D_001DA938_003EDDA0;
    else manager = (S_003E8838 *)func_003E6C08(D_001DA938_003EDDA0);
    heap = func_003E6CC0((s32 *)manager, 1);
    if (heap != 0) {
        list = (O_3E89F0 *)malloc(0x60, ((VT_3E89F0 *)*heap)->f8(heap, 0x60));
        entry = list->arr;
        i = 15;
        do { *entry++ = 0; } while (--i != -1);
        element->x2C = list;
        list->x40 = 0;
        list->x54 = 0;
        list->x5C = 1.0f;
        list->x50 = 0;
        list->x44 = 0;
        list->x58 = 1.0f;
        list->x48 = 0;
        func_003EE160(element, 1, 0);
    }
    return (s32)element;
}
/* localdecomp:end func_003EDF58 */

typedef struct { s32 *arr[16]; s32 x40; s32 x44; } O_3E8AD0;
typedef struct { u8 p0[8]; void *f8; u8 p1[0x2C - 0xC]; O_3E8AD0 *x2C; } T_3E8AD0;
typedef struct { u8 p0[4]; s32 f4; } S_3E8AD0;
typedef struct { s32 (*f0)(); s32 (*f4)(); s32 (*f8)(); s32 (*fC)(); } VT_3E8AD0;
extern u8 D_001D9708[8];
extern u8 D_001D9670_003EE038[8];
extern S_3E8AD0 D_001DA938_003EE038[];
extern s32 *func_003E6C08();
extern s32 **func_003E6CC0_003EE038();
extern s32 func_003E7118();
/* localdecomp:start func_003EE038 */
/* Destroys a container: releases its children and the other reference it holds (+0x44 of the
   child list), returns the list to the GUI's heap and, if bit 0 of flags is set, frees the
   element. */
void func_003EE038(T_3E8AD0 *element, s32 flags) {
    O_3E8AD0 *list, *list_again;
    s32 *manager;
    s32 **heap;
    s32 **entry;
    element->f8 = D_001D9708;
    func_003EDED8(element);
    list = element->x2C;
    if (list->x44 != 0) func_003E7118(list->x44);
    list->x44 = 0;
    list_again = element->x2C;
    if (list_again->x44 != 0) func_003E7118(list_again->x44);
    list_again->x44 = 0;
    if (list_again->arr != 0) {
        entry = list_again->arr + 16;
        if (list_again->arr != entry) {
            do {
                entry--;
                if (*entry) func_003E7118(*entry);
                *entry = 0;
            } while (list_again->arr != entry);
        }
    }
    {
        S_3E8AD0 *gui_manager = D_001DA938_003EE038;
        if (gui_manager->f4 != 0) {
            manager = (s32 *)gui_manager;
        } else {
            manager = func_003E6C08(gui_manager);
        }
    }
    heap = func_003E6CC0_003EE038(manager, 1);
    if (heap != 0) {
        ((VT_3E8AD0 *)*heap)->fC(heap, element->x2C);
        element->x2C = 0;
    }
    element->f8 = D_001D9670_003EE038;
    if (flags & 1) func_003F2380(element);
}
/* localdecomp:end func_003EE038 */
