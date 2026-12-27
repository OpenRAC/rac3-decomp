#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_00423CB0 */
#include "vu0.h"


typedef struct PickupChildClassData {
    u8 pad0[0xC];
    u8 unk_0C;
    u8 padD[0x10 - 0xD];
    s32 unk_10;
    u8 pad14[0x44 - 0x14];
    u16 unk_44;
} PickupChildClassData;

typedef struct PickupAttachMoby {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x24 - 0x20];
    PickupChildClassData *unk_24;
    u8 pad28[0x30 - 0x28];
    u8 unk_30;
    u8 pad31;
    u16 f32;
    u16 unk_34;
    u8 pad36[0x64 - 0x36];
    s32 unk_64;
    struct PickupAttachVars *parent_vars;
    u8 pad6C[0x98 - 0x6C];
    s32 unk_98;
    u8 pad9C[0xE0 - 0x9C];
    vu0_v4 unk_E0;
    f32 unk_F0;
    f32 unk_F4;
    f32 unk_F8;
} PickupAttachMoby;

typedef struct PickupAttachVars {
    u8 pad0[0x78];
    PickupAttachMoby *child;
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

/*
 * Spawns the child moby (glow or fitting) of a structure: does nothing when pVar +0x78 already has
 * one. A class 0x1AF2 parent gets a glow (`moby_spawn_linked_effect`) offset 0.75 along its up
 * axis; classes 0x1F1E, 0x1B0B or one with an attachment spawn the class
 * `pickup_class_to_held_class` names at the parent's position plus the same offset, copy its
 * colour and flags, and tilt it (-1.57 for the 1ABA family or 0x1F1E, plus the parent's own tilt).
 * The child is stored in pVar +0x78.
 * @param parent_arg the parent moby.
 */
void moby_spawn_attached_child(void *parent_arg) {
    PickupAttachMoby *parent = parent_arg;
    PickupAttachVars *parent_vars = parent->parent_vars;
    s32 child_class;
    PickupAttachMoby *child;
    vu0_v4 tmp;

    if (parent_vars->child != 0) {
        return;
    }
    child_class = pickup_class_to_held_class(parent);
    tmp = parent->unk_E0;
    vec_set_length(&tmp, &tmp, 0.75f);
    if (moby_is_class_1af2(parent) != 0) {
        PickupAttachMoby *n = (PickupAttachMoby *)moby_spawn_linked_effect((u8 *)parent, 0);
        vec_add_ba(&n->pos, &n->pos, &tmp);
        parent_vars->child = n;
        return;
    }
    if (moby_has_attachment(parent) == 0 && moby_is_class_1b0b(parent) == 0 && moby_is_class_1f1e(parent) == 0) {
        return;
    }
    child = (PickupAttachMoby *)moby_spawn(child_class, 0);
    child->unk_64 = 0;
    child->unk_34 &= 0xFFFD;
    child->unk_30 = parent->unk_30;
    child->f32 = parent->f32;
    child->pos = parent->pos;
    vec_add_ab(&child->pos, &child->pos, &tmp);
    child->unk_F0 = 0.0f;
    child->unk_F8 = 0.0f;
    if (moby_class_in_range_1aba(parent) != 0 || moby_is_class_1f1e(parent) != 0) {
        child->unk_F4 = -1.57f;
    }
    if (parent->unk_F0 != 0.0f) {
        child->unk_F4 += parent->unk_F0;
    } else if (parent->unk_F4 != 0.0f) {
        child->unk_F4 += parent->unk_F4;
    }
    child->unk_34 &= 0xFFBE;
    child->unk_34 |= child->unk_24->unk_44 & 0x1000;
    child->unk_98 = child->unk_24->unk_10;
    if (child->unk_24->unk_0C >= 2) {
        moby_anim_blend(child, 1, 0, 0);
    }
    moby_update_bounds(child);
    parent_vars->child = child;
}
/* localdecomp:end func_L40_00423CB0 */
