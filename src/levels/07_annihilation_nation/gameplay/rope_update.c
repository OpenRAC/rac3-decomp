#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L07_003DBE28 */
void draw_callback2_add(void *, void *);
s32 moby_state_entered(void *);
void rope_simulate(void *);
void rope_hit_targets(void *);
extern s32 rope_params_rest;
extern s32 rope_params_strike;
__asm__(".extern D_L07_001DE908, 4");
__asm__(".extern D_L07_001DE928, 4");
extern u8 rope_draw_callback[];

/* Update for a simulated eight-point rope (whip or tentacle) hanging from a moby's joint. State
   picks the parameter set to blend toward, state 1 also hurts whatever the rope touches, and
   pvars are simulated and drawn every frame. */
void rope_update(struct Moby *moby) {
    u16 frames;
    u8 state;
    struct RopeVars *pvars;

    state = moby->state;
    pvars = moby->pvar;
    switch (state) {                              /* irregular */
    case 0:
        if (moby_state_entered(moby) != 0) {
            pvars->unk_114 = &rope_params_rest;
        }
        if ((u16) (moby->state_time) >= 0x12U) {
            pvars->unk_110 = &rope_params_rest;
        }
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            pvars->unk_114 = &rope_params_strike;
        }
        if ((u16) (moby->state_time) >= 0x12U) {
            pvars->unk_110 = &rope_params_strike;
        }
        rope_hit_targets(moby);
        break;
    }
    rope_simulate(moby);
    draw_callback2_add(rope_draw_callback, moby);
    frames = moby->state_time;
    if (frames <= 0xFFFEU) {
        moby->state_time = (u16) (frames + 1);
    }
}
/* localdecomp:end func_L07_003DBE28 */

/* localdecomp:start func_L07_003DBF10 */
extern struct Moby *moby_spawn(s32,s32);
extern void moby_set_state(void *,s32,s32);
extern void moby_attach_to_joint(struct Moby *,struct Moby *,s32,s32);
extern void moby_update_bounds(struct Moby *);
extern void rope_straighten(struct Moby *);
/* Spawns a rope (class 0x1D3F) on a joint of parent. anchor is the point, local to the parent,
   that the rope is pushed away from, floor_z the floor height and damage what it deals on a hit.
   Returns the moby, or 0. */
struct Moby *rope_spawn(struct Moby *parent, s32 joint, vu0_v4 *anchor, f32 floor_z, f32 damage) {
    vu0_v4 anchor_copy = *anchor;
    struct Moby *moby = moby_spawn(0x1D3F,0x130);
    struct RopeL07Vars *pvars;
    if (moby) {
        struct MobyClass *moby_class = moby->pclass;
        moby->update_dist = 0xFF;
        moby->draw_dist = parent->draw_dist;
        moby->scale = moby_class->scale * 0.3f;
        moby->mode_flags |= 0x100;
        pvars = moby->pvar;
        moby_set_state(moby,0,0);
        moby->parent = parent;
        moby_attach_to_joint(parent,moby,joint,0);
        moby->mode_flags &= ~2;
        pvars->damage = damage;
        pvars->joint = joint;
        *(vu0_v4 *)&pvars->anchor = anchor_copy;
        pvars->floor_z = floor_z;
        moby_update_bounds(moby);
        rope_straighten(moby);
        pvars->timer = -1;
    }
    return moby;
}
/* localdecomp:end func_L07_003DBF10 */

/* localdecomp:start func_L07_003DC020 */
void moby_set_state(void *, s32, s32);
/* Sets the state of a rope moby, doing nothing if the pointer is null. */
void rope_set_state(s32 rope, s32 new_state) {
    if (rope != 0) {
        moby_set_state((void *)rope, new_state, -1);
    }
}
/* localdecomp:end func_L07_003DC020 */

/* localdecomp:start func_L07_003DC040 */
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
__asm__(".extern D_L07_001DE908, 4");
/* Lays the rope out straight from its joint along the joint's first axis, with no motion
   (previous positions equal the current ones). */
void rope_straighten(struct Moby *moby) {
    vu0_v4 matrix[4];
    vu0_v4 step;
    struct RopeL07Vars *pvars = moby->pvar;
    struct RopeStraightenRecord *p = (struct RopeStraightenRecord *)pvars;
    vu0_q *pos;
    vu0_q translation;
    s32 i;
    moby_joint_matrix(moby->parent, pvars->joint, matrix);
    translation = *(vu0_q *)&matrix[3];
    *(vu0_q *)&p->translation_0 = translation;
    *(vu0_q *)&p->translation_80 = translation;
    vec_set_length(&step, matrix, *(f32 *)&rope_params_rest);
    pos = (vu0_q *)p->pos;
    for (i = 6; i >= 0; i--) {
        vec_add_ab(pos, pos-1, &step);
        pos[8] = *pos;
        pos++;
    }
    p->unk_114 = &rope_params_rest;
    p->unk_110 = &rope_params_rest;
}
/* localdecomp:end func_L07_003DC040 */

/* localdecomp:start func_L07_003DC0C8 */


extern void rope_params_lerp(RopeParams *, RopeParams *, RopeParams *, f32);
extern void vec_scale(void *, void *, f32);
extern void rope_constraint(void *, void *, s32, s32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 lensq_cc2e8(void *);

/* Advances the rope simulation by one frame: verlet motion with gravity, several passes of
   length constraints, then keeps the points above the floor and pushes them out of a sphere
   around the parent's anchor. */
void rope_simulate(void *moby) {
    struct Moby *rope = moby;
    RopeParams params;
    vu0_v4 gravity, step, saved, delta, scaled;
    struct RopeSimulateVars *rope_state;
    f32 radius_sq, correction;
    s32 i, index, pass, span, next_index;
    vu0_v4 *link, *previous, *first, *next_first;
    vu0_v4 *anchor, *anchor_pos;

    rope_state = rope->pvar;
    rope_params_lerp(&params, rope_state->params_from, rope_state->params_to,
                      (f32)rope->state_time / 17.0f);
    if (rope->state_time < 17) {
        params.velocity_scale = 1.0f;
    }

    *(vu0_q *)&step = 0;
    step.z = params.accel_z;
    anchor = &rope_state->unk_90[112];
    gravity = step;
    moby_attach_to_joint(rope->parent, rope, rope_state->joint, 0);
    rope->mode_flags &= 0xFFFD;
    rope_state->link = rope->position;
    rope_state->prev = rope->position;
    vec_set_length(&step, rope->matrix, params.link_length);
    i = 1;
    anchor_pos = &saved;

    for (; i < params.fixed_count; i++) {
        vec_add_ab(&((RopeState *)rope_state)->link[i], &((RopeState *)rope_state)->link[i - 1], &step);
        (&rope_state->prev)[i] = ((RopeState *)rope_state)->link[i];
    }
    link = &((RopeState *)rope_state)->link[params.fixed_count];
    previous = &(&rope_state->prev)[params.fixed_count];
    index = params.fixed_count;
    for (; index < 8; link++, previous++, index++) {
        saved = *link;
        vec_sub_ba(&delta, link, previous);
        vec_scale(&delta, &delta, params.velocity_scale);
        vec_add_ab(link, link, &delta);
        vec_add_ab(link, link, &gravity);
        *(vu0_q *)previous = *(vu0_q *)&saved;
    }

    for (pass = 0; pass < params.constraint_passes; pass++) {
        first = &((RopeState *)rope_state)->link[0];
        for (index = 0; index < 7; index = next_index) {
            span = 1;
            next_index = index + 1;
            next_first = first + 1;
            if (span <= params.max_span && next_index < 8) {
                s32 in_bounds;

                do {
                    f32 rest = (f32)span * params.link_length;

                    rope_constraint(first, first + span, index >= params.fixed_count,
                                      index + span >= params.fixed_count, rest * rest);
                    ++span;
                    in_bounds = (index + span < 8);
                } while (span <= params.max_span && in_bounds);
            }
            first = next_first;
        }
    }

    vec_rotate_by_matrix(anchor_pos, anchor, rope->parent->matrix);
    vec_add_ab(&saved, &saved, &rope->parent->position);

    link = ((RopeState *)rope_state)->link;
    for (index = 0; index < 8; index++, link++) {
        f32 lower = params.floor_offset + rope_state->floor_z;
        if (link->z < lower) {
            link->z = lower;
        }
        if (index >= params.anchor_start) {
            vec_sub_ab(&delta, &saved, link);
            radius_sq = params.anchor_radius * params.anchor_radius;
            correction = lensq_cc2e8(&delta);
            correction = radius_sq / (correction + radius_sq) - 0.5f;
            if (correction > 0.0f) {
                vec_scale(&scaled, &delta, correction + correction);
                vec_sub_ab(link, link, &scaled);
            }
            if (link->z < saved.z) {
                delta.z = 0.0f;
                correction = radius_sq / (lensq_cc2e8(&delta) + radius_sq) - 0.5f;
                if (correction > 0.0f) {
                    vec_scale(&scaled, &delta, correction + correction);
                    vec_sub_ab(link, link, &scaled);
                }
            }
        }
    }
}
/* localdecomp:end func_L07_003DC0C8 */

/* localdecomp:start func_L07_003DC4C8 */

/* Pushes two rope points toward a rest distance, moving only the ones flagged as free. rest_sq
   is the rest distance squared; the square root is approximated. */
void rope_constraint(void *point_a, void *point_b, s32 move_point_a, s32 move_point_b, f32 rest_sq) {
    vu0_v4 delta;
    f32 length_sq;
    vec_sub_ab(&delta, point_b, point_a);
    length_sq = lensq_cc2e8(&delta);
    rest_sq = rest_sq / (length_sq + rest_sq);
    vec_scale(&delta, &delta, rest_sq - 0.5f);
    if (move_point_a) vec_sub_ab(point_a, point_a, &delta);
    if (move_point_b) vec_add_ab(point_b, point_b, &delta);
}
/* localdecomp:end func_L07_003DC4C8 */
