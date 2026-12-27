#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L01_00444F38 */
typedef struct {
    /* 0x00 */ u8 pad0[0x11];
    /* 0x11 */ u8 count;
} MobyAnimSequence;
typedef struct {
    /* 0x00 */ u8 pad0[0x48];
    /* 0x48 */ MobyAnimSequence *anims[1];
} MobyAnimClass;
typedef struct {
    u8 pad0[0x24];
    MobyAnimClass *cls;
    u8 pad28[0x40 - 0x28];
    u8 anim_cur;
    u8 key;
    u8 anim_prev;
    u8 sequence;
    f32 blend_t;
    f32 blend_scale;
    f32 blend_rate;
    s32 anim_layer;
    s32 first_joint_layer;
    u8 pad58[0x60 - 0x58];
    u8 anim_flags;
    u8 pad61[0x6C - 0x61];
    u8 anim_count;
    u8 pad6D[0x7E - 0x6D];
    u8 armor_tint;
    u8 pad7F[0x80 - 0x7F];
    f32 pose[4];
    u8 pad90[0xA9 - 0x90];
    u8 anim_prev2;
} AnimBlendMoby;

extern Vec4 anim_pose_slot_positions[];
extern void moby_anim_cut(AnimBlendMoby *);
extern void moby_play_triggers_until(AnimBlendMoby *, s32, u16);
extern s32 anim_pose_slot_claim(AnimBlendMoby *);
extern void capture_moby_blend_pose(AnimBlendMoby *, s32);
extern void moby_anim_keys(AnimBlendMoby *);

/*
 * moby_anim_blend with a flags argument (1: bit 8 of the pose slot, 2: bit 9, 4: force a new pose
 * slot, 8: skip `moby_play_triggers_until`, 0x10: set b7E bit 4).
 */
void moby_anim_blend_flags(AnimBlendMoby *moby, s32 sequence, s32 key, s32 ticks, s32 flags) {
    s32 pose_slot;
    s32 slot_flags;

    if (ticks <= 0) {
        moby_anim_cut(moby);
        return;
    }
    if ((u32)(key - 1) < 10 && (flags & 8) == 0) {
        moby_play_triggers_until(moby, sequence, (u16)(key - 1));
    }
    if (moby->blend_t > 0.025f || moby->anim_layer != 0 || moby->first_joint_layer != 0 || (flags & 4) != 0) {
        pose_slot = anim_pose_slot_claim(moby);
        if (pose_slot >= 0) {
            slot_flags = pose_slot;
            if (flags & 1) {
                slot_flags = pose_slot | 0x100;
            }
            if (flags & 2) {
                slot_flags |= 0x200;
            }
            capture_moby_blend_pose(moby, slot_flags);
            anim_pose_slot_positions[pose_slot] = *(Vec4 *)moby->pose;
            if (moby->anim_prev != 0xFF) {
                moby->anim_prev2 = moby->anim_prev;
            }
            moby->anim_prev = 0xFF;
            moby->anim_cur = pose_slot;
        }
    }
    moby->key = key;
    moby->sequence = sequence;
    moby_anim_keys(moby);
    moby->anim_flags &= ~2;
    moby->blend_scale = 1.0f;
    moby->blend_t = 0.0f;
    moby->blend_rate = 1.0f / (f32)ticks;
    moby->anim_count = moby->cls->anims[sequence]->count;
    if (flags & 0x10) {
        moby->armor_tint |= 4;
    } else {
        moby->armor_tint &= ~4;
    }
}
/* localdecomp:end func_L01_00444F38 */

/* localdecomp:start func_L01_004450F0 */
/* from rac2-decomp's func_002A7750, renamed */
void moby_set_state(struct Moby *moby,s32 state,s32 substate) {
 u8 previous=moby->state;moby->state=state;moby->prev_state=previous;moby->state_time=0;
 moby->pending_flags&=~1;
 if(substate!=-1){moby->behavior=substate;moby->pending_flags&=~2;}
}
/* localdecomp:end func_L01_004450F0 */

/* localdecomp:start func_L01_00445130 */
/* Like moby_set_state, but does nothing if the moby is already in that state. */
void moby_change_state(struct Moby *moby, s32 state, s32 substate) {
    if (moby->state != state) {
        moby->prev_state = moby->state;
        moby->state = state;
        moby->state_time = 0;
        moby->pending_flags &= 0xFE;
        if (substate != -1) {
            moby->behavior = substate;
            moby->pending_flags &= 0xFD;
        }
    }
}
/* localdecomp:end func_L01_00445130 */

/* localdecomp:start func_L01_00445170 */
/* Sets the moby's sub-state byte and clears the bit that marks it as entered. */
void moby_set_substate(struct Moby *moby, u8 substate) {
    moby->behavior = substate;
    moby->pending_flags &= ~2;
}
/* localdecomp:end func_L01_00445170 */

/* localdecomp:start func_L01_00445188 */
/* Sets the moby's phase byte and clears the bit that marks it as entered. */
void moby_set_phase(struct Moby *moby, u8 phase) {
    moby->class_byte = phase;
    moby->pending_flags &= ~0x20;
}
/* localdecomp:end func_L01_00445188 */

/* localdecomp:start func_L01_004451A0 */
/* Returns x squared. */
float float_squared(float x) {
    return x * x;
}
/* localdecomp:end func_L01_004451A0 */

/* localdecomp:start func_L01_004451A8 */
/* Quadratic ease-out: 1 - (1 - t)^2. */
f32 quad_ease_out(f32 t) {
    t = 1.0f - t;
    return 1.0f - t * t;
}
/* localdecomp:end func_L01_004451A8 */

LINKER_REMNANT("asm/levels", func_L01_004451C8);

/* localdecomp:start func_L01_004451D0 */
/* Returns the value at `t` of a cubic through four control values, running from p1 at t 0 to p2
   at t 1. */
f32 scalar_cubic(f32 p0, f32 p1, f32 p2, f32 p3, f32 t) {
    f32 t2 = t * t;
    f32 a = (p3 - p2) - (p0 - p1);
    f32 b = (p0 - p1) - a;
    return a * (t2 * t) + b * t2 + (p2 - p0) * t + p1;
}
/* localdecomp:end func_L01_004451D0 */

/* localdecomp:start func_L01_00445208 */

/*
 * A point on a cubic curve of vectors, start at t 0 and end at t 1 (bow and far shape it between);
 * the Spitting Hydra lays its arcs' points on it. Per axis as 0x4451D0, with the three
 * coefficients in locals that every axis reuses.
 */
void vec_cubic(f32 t, vu0_v4 *out, vu0_v4 *start, vu0_v4 *end, vu0_v4 *bow, vu0_v4 *far) {
    f32 t2;
    f32 t3;
    f32 a;
    f32 b;
    f32 c;

    if (t == 0.0f) {
        *out = *start;
        return;
    }
    if (t == 1.0f) {
        *out = *end;
        return;
    }
    t2 = t * t;
    t3 = t2 * t;
    a = (far->x - end->x) - (bow->x - start->x);
    b = (bow->x - start->x) - a;
    c = end->x - bow->x;
    out->x = a * t3 + b * t2 + c * t + start->x;
    a = (far->y - end->y) - (bow->y - start->y);
    b = (bow->y - start->y) - a;
    c = end->y - bow->y;
    out->y = a * t3 + b * t2 + c * t + start->y;
    a = (far->z - end->z) - (bow->z - start->z);
    b = (bow->z - start->z) - a;
    c = end->z - bow->z;
    out->z = a * t3 + b * t2 + c * t + start->z;
    out->w = 0.0f;
}
/* localdecomp:end func_L01_00445208 */
