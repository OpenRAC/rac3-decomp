#include "common.h"

/* localdecomp:start func_L40_00423CB0 */
#include "vu0.h"

typedef struct V4_00423CB0 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_00423CB0;

typedef struct Info_00423CB0 {
    u8 pad0[0xC];
    u8 fC;
    u8 padD[0x10 - 0xD];
    s32 f10;
    u8 pad14[0x44 - 0x14];
    u16 f44;
} Info_00423CB0;

typedef struct Moby_00423CB0 {
    u8 pad0[0x10];
    V4_00423CB0 pos;
    u8 pad20[0x24 - 0x20];
    Info_00423CB0 *f24;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 pad31;
    u16 f32;
    u16 f34;
    u8 pad36[0x64 - 0x36];
    s32 f64;
    struct S2_00423CB0 *f68;
    u8 pad6C[0x98 - 0x6C];
    s32 f98;
    u8 pad9C[0xE0 - 0x9C];
    V4_00423CB0 fE0;
    f32 fF0;
    f32 fF4;
    f32 fF8;
} Moby_00423CB0;

typedef struct S2_00423CB0 {
    u8 pad0[0x78];
    Moby_00423CB0 *f78;
} S2_00423CB0;

extern s32 func_L40_00422C30(void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L40_00422550(void *);
extern u8 *func_L40_003D9CA0(u8 *, s32);
extern s32 func_L40_004224E0(void *);
extern s32 func_L40_00422560(void *);
extern s32 func_L40_00422540(void *);
extern u8 *func_003C24B0(s32, s32);
extern s32 func_L40_00422530(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_003C7C38(void *);

/* moby_spawn_attached_child: spawns the child moby (glow or fitting) of a structure: does nothing when pVar +0x78 already has one. A class 0x1AF2 parent gets a glow (func_L40_003D9CA0) offset 0.75 along its up axis; classes 0x1F1E, 0x1B0B
 * or one with an attachment spawn the class func_L40_00422C30 names at the parent's position plus the same offset, copy its colour and flags, and tilt it (-1.57 for the 1ABA family or 0x1F1E, plus the parent's own tilt). The child is stored in pVar +0x78.
 * @param parent_arg the parent moby */
void func_L40_00423CB0(void *parent_arg) {
    Moby_00423CB0 *parent = parent_arg;
    S2_00423CB0 *parent_vars = parent->f68;
    s32 child_class;
    Moby_00423CB0 *child;
    V4_00423CB0 tmp;

    if (parent_vars->f78 != 0) {
        return;
    }
    child_class = func_L40_00422C30(parent);
    tmp = parent->fE0;
    func_0038CF68(&tmp, &tmp, 0.75f);
    if (func_L40_00422550(parent) != 0) {
        Moby_00423CB0 *n = (Moby_00423CB0 *)func_L40_003D9CA0((u8 *)parent, 0);
        vec_add_ba(&n->pos, &n->pos, &tmp);
        parent_vars->f78 = n;
        return;
    }
    if (func_L40_004224E0(parent) == 0 && func_L40_00422560(parent) == 0 && func_L40_00422540(parent) == 0) {
        return;
    }
    child = (Moby_00423CB0 *)func_003C24B0(child_class, 0);
    child->f64 = 0;
    child->f34 &= 0xFFFD;
    child->f30 = parent->f30;
    child->f32 = parent->f32;
    child->pos = parent->pos;
    vec_add_ab(&child->pos, &child->pos, &tmp);
    child->fF0 = 0.0f;
    child->fF8 = 0.0f;
    if (func_L40_00422530(parent) != 0 || func_L40_00422540(parent) != 0) {
        child->fF4 = -1.57f;
    }
    if (parent->fF0 != 0.0f) {
        child->fF4 += parent->fF0;
    } else if (parent->fF4 != 0.0f) {
        child->fF4 += parent->fF4;
    }
    child->f34 &= 0xFFBE;
    child->f34 |= child->f24->f44 & 0x1000;
    child->f98 = child->f24->f10;
    if (child->f24->fC >= 2) {
        func_003C3A10(child, 1, 0, 0);
    }
    func_003C7C38(child);
    parent_vars->f78 = child;
}
/* localdecomp:end func_L40_00423CB0 */
