#include "common.h"

/* localdecomp:start func_L01_0045B110 */
typedef struct Rec_0045B110 {
    u8 pad0[0x49];
    u8 active;
    u16 material_mask;
} Rec_0045B110;
typedef struct Obj_0045B110 {
    u8 pad0[0x10];
    u8 position[8];
    f32 z;
    u8 pad1C[0x43 - 0x1C];
    u8 anim;
    u8 pad44[4];
    f32 anim_speed;
} Obj_0045B110;
typedef struct Dsc_0045B110 {
    u8 pad0[8];
    f32 step_up;
    f32 step_down;
    f32 max_slope;
    u8 pad14[0x28 - 0x14];
    f32 max_speed;
    u8 pad2C[0x34 - 0x2C];
    f32 arrive_radius;
    s32 flags;
    u8 pad3C[0x50 - 0x3C];
    u8 ground_normal[8];
    f32 f58;
    u8 pad5C[0x90 - 0x5C];
    f32 ground_z;
    s32 status;
    u8 pad98[4];
    s32 state_flags;
    u8 padA0[8];
    f32 vertical_speed;
    u8 padAC[4];
    f32 speed;
    f32 turn_speed;
    u8 padB8[8];
    s16 grounded_frames;
    s16 airborne_frames;
    u8 padC4[8];
    f32 goal_distance;
    f32 anim_full_speed;
    f32 max_anim_speed;
    s32 ground_material;
    u8 padDC[0xE6 - 0xDC];
    u8 turn_anim_a;
    u8 turn_anim_b;
    u8 move_anim_a;
    u8 move_anim_b;
    u8 saved_anim;
} Dsc_0045B110;

extern void func_L01_0045B6C8(void *, void *, f32);
extern void func_L01_0045B8F0(void *, void *);
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern Rec_0045B110 *func_L01_00448FF0(void *);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CF38(void *, void *);
extern s32 func_L01_0045D0B0(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L01_0045D158(void *, void *);
extern void func_L01_00446BC8(void *, void *, s32, void *, f32);

/* Ground and state checks after a walker has moved: undoes the step if it leads to too high a
   rise, too deep a drop, too steep a slope or flagged ground, updates the grounded and airborne
   counts and status flags, picks the turning animation and animation speed, and kills the moby
   if it is in deep water or a death zone (probably). */
void func_L01_0045B110(Obj_0045B110 *moby, Dsc_0045B110 *walker, void *goal) {
    s32 blocked;
    f32 value;
    f32 min_rate;
    Rec_0045B110 *zone;

    blocked = 0;
    func_L01_0045B6C8(moby, walker, 0.0f);
    if (moby->z < walker->ground_z - walker->step_up) {
        blocked = 1;
        walker->status |= 2;
    }
    if (((*(u8 *)&walker->flags ^ 1) & 1) && walker->airborne_frames < 5 && walker->ground_z + walker->step_down < moby->z) {
        blocked = 1;
        walker->status |= 1;
    }
    if (walker->grounded_frames != 0) {
        value = func_0038D160(walker->f58, func_0038CED8(walker->ground_normal));
        if (walker->max_slope < value) {
            blocked = 1;
            walker->status |= 4;
        }
    }
    if (walker->ground_material != -1 && walker->grounded_frames != 0) {
        zone = func_L01_00448FF0(moby);
        if (zone != 0 && zone->active != 0 && zone->material_mask != 0 && ((zone->material_mask >> walker->ground_material) & 1)) {
            blocked = 1;
            walker->status |= 0x200;
        }
    }
    if (blocked) {
        func_L01_0045B8F0(moby, walker);
        func_L01_0045B6C8(moby, walker, 0.0f);
    }
    if (moby->z <= walker->ground_z) {
        if (walker->ground_z <= moby->z - walker->vertical_speed) {
            moby->z = walker->ground_z;
        }
        walker->airborne_frames = 0;
        walker->grounded_frames = walker->grounded_frames + 1;
    } else {
        walker->grounded_frames = 0;
        walker->airborne_frames = walker->airborne_frames + 1;
    }
    if (walker->flags & 0x400) {
        walker->goal_distance = func_0038CF00(moby->position, goal);
    } else {
        walker->goal_distance = func_0038CF38(moby->position, goal);
    }
    if (walker->goal_distance <= walker->arrive_radius) {
        walker->status |= 0x80;
    }
    if (walker->state_flags & 1) {
        if (func_L01_0045D0B0(moby) != 0) {
            walker->state_flags &= ~1;
        } else {
            walker->status |= 0x100;
        }
    }
    if (walker->flags & 0x80) {
        if (moby->anim == walker->move_anim_a || moby->anim == walker->move_anim_b) {
            value = walker->anim_full_speed == 0.0f ? walker->max_speed : walker->anim_full_speed;
            value = walker->speed / value;
            moby->anim_speed = value;
            if (walker->max_anim_speed < value) {
                moby->anim_speed = walker->max_anim_speed;
            } else {
                min_rate = 1.0f / walker->max_anim_speed;
                if (value < min_rate) {
                    moby->anim_speed = min_rate;
                }
            }
        }
    }
    if (walker->flags & 0x40) {
        if ((walker->state_flags & 2) && walker->turn_speed != 0.0f) {
            if (moby->anim == walker->move_anim_a || moby->anim == walker->move_anim_b) {
                walker->saved_anim = moby->anim;
                if (0.0f < walker->turn_speed) {
                    func_003C3A10(moby, walker->turn_anim_a, 0, 8);
                } else {
                    func_003C3A10(moby, walker->turn_anim_b, 0, 8);
                }
            }
        } else {
            if (moby->anim == walker->turn_anim_a || moby->anim == walker->turn_anim_b) {
                if (walker->saved_anim != 0xFF) {
                    func_003C3A10(moby, walker->saved_anim, 0, 8);
                }
            }
        }
    }
    if (walker->flags & 0x200) {
        if (func_L01_0045D158(moby, walker) != 0) {
            func_L01_00446BC8(moby, 0, 0x10000, moby->position, 255.0f);
        }
    }
}
/* localdecomp:end func_L01_0045B110 */
