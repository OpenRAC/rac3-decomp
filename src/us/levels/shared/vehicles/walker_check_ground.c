#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/enemy.h"

/*
 * NTSC-U version of `walker_check_ground`: the `moby_anim_blend_us` calls pass 10 instead of 8 (60
 * Hz frames).
 */
/* localdecomp:start func_L01_00457E08 */
typedef struct WalkerGroundVars {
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
    f32 unk_58;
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
    f32 distance;
    f32 anim_full_speed;
    f32 anim_speed;
    s32 ground_material;
    u8 padDC[0xE6 - 0xDC];
    u8 turn_anim_a;
    u8 turn_anim_b;
    u8 move_anim_a;
    u8 move_anim_b;
    u8 saved_anim;
} WalkerGroundVars;

extern void walker_probe_ground(void *, void *, f32);
extern void walker_restore_position(void *, void *);
extern f32 vec_length_xy_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern struct HitReaction *moby_reaction_vars(void *);
extern f32 vec_distance_us(void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 walker_inside_boundary(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 walker_below_zone_height(void *, void *);
extern void damage_queue_add_unpushed(void *, void *, s32, void *, f32);

/* Ground and state checks after a walker has moved: undoes the step if it leads to too high a
   rise, too deep a drop, too steep a slope or flagged ground, updates the grounded and airborne
   counts and status flags, picks the turning animation and animation speed, and kills the moby if
   it is in deep water or a death zone (probably). */
void walker_check_ground_us(struct Moby *obj, WalkerGroundVars *d, void *pos) {
    s32 hit;
    f32 f;
    f32 g;
    struct HitReaction *r;

    hit = 0;
    walker_probe_ground(obj, d, 0.0f);
    if (obj->position.z < d->ground_z - d->step_up) {
        hit = 1;
        d->status |= 2;
    }
    if (((*(u8 *)&d->flags ^ 1) & 1) && d->airborne_frames < 5 && d->ground_z + d->step_down < obj->position.z) {
        hit = 1;
        d->status |= 1;
    }
    if (d->grounded_frames != 0) {
        f = fast_atan2_us(d->unk_58, vec_length_xy_us(d->ground_normal));
        if (d->max_slope < f) {
            hit = 1;
            d->status |= 4;
        }
    }
    if (d->ground_material != -1 && d->grounded_frames != 0) {
        r = moby_reaction_vars(obj);
        if (r != 0 && r->checks_ground != 0 && r->lethal_materials != 0 && ((r->lethal_materials >> d->ground_material) & 1)) {
            hit = 1;
            d->status |= 0x200;
        }
    }
    if (hit) {
        walker_restore_position(obj, d);
        walker_probe_ground(obj, d, 0.0f);
    }
    if (obj->position.z <= d->ground_z) {
        if (d->ground_z <= obj->position.z - d->vertical_speed) {
            obj->position.z = d->ground_z;
        }
        d->airborne_frames = 0;
        d->grounded_frames = d->grounded_frames + 1;
    } else {
        d->grounded_frames = 0;
        d->airborne_frames = d->airborne_frames + 1;
    }
    if (d->flags & 0x400) {
        d->distance = vec_distance_us((u8 *)&obj->position, pos);
    } else {
        d->distance = vec_distance_xy_us((u8 *)&obj->position, pos);
    }
    if (d->distance <= d->arrive_radius) {
        d->status |= 0x80;
    }
    if (d->state_flags & 1) {
        if (walker_inside_boundary(obj) != 0) {
            d->state_flags &= ~1;
        } else {
            d->status |= 0x100;
        }
    }
    if (d->flags & 0x80) {
        if (obj->cur_seq == d->move_anim_a || obj->cur_seq == d->move_anim_b) {
            f = d->anim_full_speed == 0.0f ? d->max_speed : d->anim_full_speed;
            f = d->speed / f;
            obj->anim_speed = f;
            if (d->anim_speed < f) {
                obj->anim_speed = d->anim_speed;
            } else {
                g = 1.0f / d->anim_speed;
                if (f < g) {
                    obj->anim_speed = g;
                }
            }
        }
    }
    if (d->flags & 0x40) {
        if ((d->state_flags & 2) && d->turn_speed != 0.0f) {
            if (obj->cur_seq == d->move_anim_a || obj->cur_seq == d->move_anim_b) {
                d->saved_anim = obj->cur_seq;
                if (0.0f < d->turn_speed) {
                    moby_anim_blend_us(obj, d->turn_anim_a, 0, 10);
                } else {
                    moby_anim_blend_us(obj, d->turn_anim_b, 0, 10);
                }
            }
        } else {
            if (obj->cur_seq == d->turn_anim_a || obj->cur_seq == d->turn_anim_b) {
                if (d->saved_anim != 0xFF) {
                    moby_anim_blend_us(obj, d->saved_anim, 0, 10);
                }
            }
        }
    }
    if (d->flags & 0x200) {
        if (walker_below_zone_height(obj, d) != 0) {
            damage_queue_add_unpushed(obj, 0, 0x10000, (u8 *)&obj->position, 255.0f);
        }
    }
}
/* localdecomp:end func_L01_00457E08 */
