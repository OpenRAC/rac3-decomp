#include "common.h"

/* localdecomp:start func_L01_00517BF8 */
typedef struct S_513C08o S_513C08o;
typedef struct {
    u8 pad0[0x10];
    s32 (*fn10)(S_513C08o *, s32);
} S_513C08vt;
struct S_513C08o {
    u8 pad0[8];
    S_513C08vt *vt;
};

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
} S_513C08g;

extern S_513C08g D_L01_001E15E0[];
extern s32 D_L01_001DC210;
extern S_513C08g *func_003E6C08(void);
extern s32 func_003E6DE8(S_513C08g *);
extern S_513C08o *func_003E6378(s32, s32);
extern void func_003F0B70(S_513C08o *, s32, s32);

/* Sets five option bits of a text block element (type D_L01_001DC210) from the flags: mask 4
   from option_4, 8 from option_8, 16 from option_16, 32 from option_32 and 64 from option_64.
   Returns 1 for such an element, else 0. */
s32 func_L01_00517BF8(s32 element_id, s32 option_4, s32 option_32, s32 option_8, s32 option_16, s32 option_64) {
    S_513C08g *manager;
    S_513C08g *ready_manager;
    S_513C08o *element;
    s32 result = 0;

    manager = D_L01_001E15E0;
    if (manager->w4 != 0) {
        ready_manager = manager;
    } else {
        ready_manager = func_003E6C08();
    }
    element = func_003E6378(func_003E6DE8(ready_manager), element_id);
    if (element == 0 || element->vt->fn10(element, D_L01_001DC210) == 0) {
        element = 0;
    }
    if (element != 0) {
        result = 1;
        func_003F0B70(element, 4, option_4);
        func_003F0B70(element, 8, option_8);
        func_003F0B70(element, 16, option_16);
        func_003F0B70(element, 32, option_32);
        func_003F0B70(element, 64, option_64);
    }
    return result;
}
/* localdecomp:end func_L01_00517BF8 */

/* localdecomp:start func_L01_00517D18 */
extern S_513C08o *func_003E6378(s32, s32);
extern s32 func_003E6DE8(S_513C08g *);
extern S_513C08g *func_003E6C08(void);
extern S_513C08g D_L01_001E15E0[];
typedef struct UnkObj513D28 UnkObj513D28;

typedef struct {
    void *pad0;
    void *pad4;
    void *pad8;
    void *padC;
    int (*isA)(UnkObj513D28 *, int);
} UnkVtbl513D28;

struct UnkObj513D28 {
    int pad0;
    int pad4;
    UnkVtbl513D28 *vtbl;
};

typedef struct {
    int w0;
    int w4;
} UnkMgr513D28;

extern int D_L01_001DC210;

extern void func_003F0990(UnkObj513D28 *);

/* Restarts a text block element: resets the block's progress counters. Returns 1 for such an
   element, else 0. */
int func_L01_00517D18(int element_id) {
    UnkMgr513D28 *manager;
    UnkObj513D28 *element;
    UnkObj513D28 *textbox;
    int result = 0;
    if (((UnkMgr513D28 *)&D_L01_001E15E0)->w4 != 0) {
        manager = ((UnkMgr513D28 *)&D_L01_001E15E0);
    } else {
        manager = ((UnkMgr513D28 * (*)(UnkMgr513D28 *))func_003E6C08)(((UnkMgr513D28 *)&D_L01_001E15E0));
    }
    element = ((UnkObj513D28 * (*)(void *, int))func_003E6378)(((void * (*)(UnkMgr513D28 *))func_003E6DE8)(manager), element_id);
    textbox = (element != 0 && element->vtbl->isA(element, D_L01_001DC210)) ? element : 0;
    if (textbox != 0) {
        func_003F0990(textbox);
        result = 1;
    }
    return result;
}
/* localdecomp:end func_L01_00517D18 */

/* localdecomp:start func_L01_00517DB8 */
extern S_513C08g *func_003E6C08(void);
extern S_513C08o *func_003E6378(s32, s32);
extern s32 func_003E6DE8(S_513C08g *);
extern S_513C08g D_L01_001E15E0[];
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_00513DC8;

extern s32 D_L01_001DC210;
extern void func_003F0B00(void *, f32);
extern void func_003F0B20(void *, s32);
extern void func_003F0B48(void *, s32);

/* Sets the timing of a text block element: a rate (scaled by 5/6) and two frame counts given in
   60ths of a second, stored converted to 50ths. Returns 1 for such an element, else 0. */
s32 func_L01_00517DB8(s32 element_id, s32 delay_a, s32 delay_b, f32 rate) {
    S_00513DC8 *manager = &(*(S_00513DC8 *)&D_L01_001E15E0);
    void *ready_manager;
    void *element;
    s32 result = 0;
    if (manager->f4 != 0) {
        ready_manager = manager;
    } else {
        ready_manager = ((void * (*)())func_003E6C08)();
    }
    element = (void *)((s32 (*)())func_003E6378)(((s32 (*)(void *))func_003E6DE8)(ready_manager), element_id);
    if (element == 0 || (*(s32 (**)(void *, s32))(*(u8 **)((u8 *)element + 8) + 0x10))(element, D_L01_001DC210) == 0) {
        element = 0;
    }
    if (element != 0) {
        func_003F0B00(element, rate);
        result = 1;
        func_003F0B20(element, delay_a);
        func_003F0B48(element, delay_b);
    }
    return result;
}
/* localdecomp:end func_L01_00517DB8 */
