#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `walker_check_ground`: the `moby_anim_blend_us` calls pass 10 instead of 8 (60
 * Hz frames).
 */
/* localdecomp:start func_L01_00457E08 */
typedef struct WalkerGroundZone {
    u8 pad0[0x49];
    u8 unk_49;
    u16 unk_4A;
} WalkerGroundZone;
typedef struct WalkerGroundVars {
    u8 pad0[8];
    f32 unk_08;
    f32 unk_0C;
    f32 unk_10;
    u8 pad14[0x28 - 0x14];
    f32 unk_28;
    u8 pad2C[0x34 - 0x2C];
    f32 unk_34;
    s32 unk_38;
    u8 pad3C[0x50 - 0x3C];
    u8 unk_50[8];
    f32 unk_58;
    u8 pad5C[0x90 - 0x5C];
    f32 unk_90;
    s32 unk_94;
    u8 pad98[4];
    s32 unk_9C;
    u8 padA0[8];
    f32 unk_A8;
    u8 padAC[4];
    f32 unk_B0;
    f32 unk_B4;
    u8 padB8[8];
    s16 unk_C0;
    s16 unk_C2;
    u8 padC4[8];
    f32 distance;
    f32 unk_D0;
    f32 anim_speed;
    s32 unk_D8;
    u8 padDC[0xE6 - 0xDC];
    u8 unk_E6;
    u8 unk_E7;
    u8 unk_E8;
    u8 unk_E9;
    u8 unk_EA;
} WalkerGroundVars;

extern void walker_probe_ground(void *, void *, f32);
extern void walker_restore_position(void *, void *);
extern f32 vec_length_xy_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern WalkerGroundZone *moby_reaction_vars(void *);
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
    WalkerGroundZone *r;

    hit = 0;
    walker_probe_ground(obj, d, 0.0f);
    if (obj->position.z < d->unk_90 - d->unk_08) {
        hit = 1;
        d->unk_94 |= 2;
    }
    if (((*(u8 *)&d->unk_38 ^ 1) & 1) && d->unk_C2 < 5 && d->unk_90 + d->unk_0C < obj->position.z) {
        hit = 1;
        d->unk_94 |= 1;
    }
    if (d->unk_C0 != 0) {
        f = fast_atan2_us(d->unk_58, vec_length_xy_us(d->unk_50));
        if (d->unk_10 < f) {
            hit = 1;
            d->unk_94 |= 4;
        }
    }
    if (d->unk_D8 != -1 && d->unk_C0 != 0) {
        r = moby_reaction_vars(obj);
        if (r != 0 && r->unk_49 != 0 && r->unk_4A != 0 && ((r->unk_4A >> d->unk_D8) & 1)) {
            hit = 1;
            d->unk_94 |= 0x200;
        }
    }
    if (hit) {
        walker_restore_position(obj, d);
        walker_probe_ground(obj, d, 0.0f);
    }
    if (obj->position.z <= d->unk_90) {
        if (d->unk_90 <= obj->position.z - d->unk_A8) {
            obj->position.z = d->unk_90;
        }
        d->unk_C2 = 0;
        d->unk_C0 = d->unk_C0 + 1;
    } else {
        d->unk_C0 = 0;
        d->unk_C2 = d->unk_C2 + 1;
    }
    if (d->unk_38 & 0x400) {
        d->distance = vec_distance_us((u8 *)&obj->position, pos);
    } else {
        d->distance = vec_distance_xy_us((u8 *)&obj->position, pos);
    }
    if (d->distance <= d->unk_34) {
        d->unk_94 |= 0x80;
    }
    if (d->unk_9C & 1) {
        if (walker_inside_boundary(obj) != 0) {
            d->unk_9C &= ~1;
        } else {
            d->unk_94 |= 0x100;
        }
    }
    if (d->unk_38 & 0x80) {
        if (obj->cur_seq == d->unk_E8 || obj->cur_seq == d->unk_E9) {
            f = d->unk_D0 == 0.0f ? d->unk_28 : d->unk_D0;
            f = d->unk_B0 / f;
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
    if (d->unk_38 & 0x40) {
        if ((d->unk_9C & 2) && d->unk_B4 != 0.0f) {
            if (obj->cur_seq == d->unk_E8 || obj->cur_seq == d->unk_E9) {
                d->unk_EA = obj->cur_seq;
                if (0.0f < d->unk_B4) {
                    moby_anim_blend_us(obj, d->unk_E6, 0, 10);
                } else {
                    moby_anim_blend_us(obj, d->unk_E7, 0, 10);
                }
            }
        } else {
            if (obj->cur_seq == d->unk_E6 || obj->cur_seq == d->unk_E7) {
                if (d->unk_EA != 0xFF) {
                    moby_anim_blend_us(obj, d->unk_EA, 0, 10);
                }
            }
        }
    }
    if (d->unk_38 & 0x200) {
        if (walker_below_zone_height(obj, d) != 0) {
            damage_queue_add_unpushed(obj, 0, 0x10000, (u8 *)&obj->position, 255.0f);
        }
    }
}
/* localdecomp:end func_L01_00457E08 */
