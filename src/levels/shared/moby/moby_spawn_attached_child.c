#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_00423CB0 */
#include "vu0.h"

typedef struct PickupAttachVec4 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) PickupAttachVec4;

typedef struct PickupChildClassData {
    u8 pad0[0xC];
    u8 fC;
    u8 padD[0x10 - 0xD];
    s32 f10;
    u8 pad14[0x44 - 0x14];
    u16 f44;
} PickupChildClassData;

typedef struct PickupAttachMoby {
    u8 pad0[0x10];
    PickupAttachVec4 pos;
    u8 pad20[0x24 - 0x20];
    PickupChildClassData *f24;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 pad31;
    u16 f32;
    u16 f34;
    u8 pad36[0x64 - 0x36];
    s32 f64;
    struct PickupAttachVars *f68;
    u8 pad6C[0x98 - 0x6C];
    s32 f98;
    u8 pad9C[0xE0 - 0x9C];
    PickupAttachVec4 fE0;
    f32 fF0;
    f32 fF4;
    f32 fF8;
} PickupAttachMoby;

typedef struct PickupAttachVars {
    u8 pad0[0x78];
    PickupAttachMoby *f78;
} PickupAttachVars;

extern s32 pickup_class_to_held_class(void *);
extern void vec_set_length(void *, void *, f32);
extern s32 moby_is_class_1af2(void *);
extern u8 *moby_spawn_linked_effect(u8 *, s32);
extern s32 moby_has_attachment(void *);
extern s32 moby_is_class_1b0b(void *);
extern s32 moby_is_class_1f1e(void *);
extern u8 *moby_spawn(s32, s32);
extern s32 moby_class_in_range_1aba(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_update_bounds(void *);

/* moby_spawn_attached_child: spawns the child moby (glow or fitting) of a structure: does nothing when pVar +0x78 already has one. A class 0x1AF2 parent gets a glow (`moby_spawn_linked_effect`) offset 0.75 along its up axis; classes 0x1F1E, 0x1B0B
 * or one with an attachment spawn the class `pickup_class_to_held_class` names at the parent's position plus the same offset, copy its colour and flags, and tilt it (-1.57 for the 1ABA family or 0x1F1E, plus the parent's own tilt). The child is stored in pVar +0x78.
 * @param parent_arg the parent moby */
void moby_spawn_attached_child(void *parent_arg) {
    PickupAttachMoby *parent = parent_arg;
    PickupAttachVars *parent_vars = parent->f68;
    s32 child_class;
    PickupAttachMoby *child;
    PickupAttachVec4 tmp;

    if (parent_vars->f78 != 0) {
        return;
    }
    child_class = pickup_class_to_held_class(parent);
    tmp = parent->fE0;
    vec_set_length(&tmp, &tmp, 0.75f);
    if (moby_is_class_1af2(parent) != 0) {
        PickupAttachMoby *n = (PickupAttachMoby *)moby_spawn_linked_effect((u8 *)parent, 0);
        vec_add_ba(&n->pos, &n->pos, &tmp);
        parent_vars->f78 = n;
        return;
    }
    if (moby_has_attachment(parent) == 0 && moby_is_class_1b0b(parent) == 0 && moby_is_class_1f1e(parent) == 0) {
        return;
    }
    child = (PickupAttachMoby *)moby_spawn(child_class, 0);
    child->f64 = 0;
    child->f34 &= 0xFFFD;
    child->f30 = parent->f30;
    child->f32 = parent->f32;
    child->pos = parent->pos;
    vec_add_ab(&child->pos, &child->pos, &tmp);
    child->fF0 = 0.0f;
    child->fF8 = 0.0f;
    if (moby_class_in_range_1aba(parent) != 0 || moby_is_class_1f1e(parent) != 0) {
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
        moby_anim_blend(child, 1, 0, 0);
    }
    moby_update_bounds(child);
    parent_vars->f78 = child;
}
/* localdecomp:end func_L40_00423CB0 */
