#include "common.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003DBE28 */
void func_L01_00404808(void *, void *);
s32 func_L01_004561B8(void *);
void func_L07_003DC0C8(void *);
void func_L07_003DC6E8(void *);
extern s32 D_L07_001DE908;
extern s32 D_L07_001DE928;
__asm__(".extern D_L07_001DE908, 4");
__asm__(".extern D_L07_001DE928, 4");
extern u8 D_L07_003DC940[];

/* Update for a simulated eight-point rope (whip or tentacle) hanging from a moby's joint. State
   picks the parameter set to blend toward, state 1 also hurts whatever the rope touches, and
   pvars are simulated and drawn every frame. */
void func_L07_003DBE28(void *moby) {
    u16 frames;
    u8 state;
    void *pvars;

    state = *(u8 *)((u8 *)moby + 0x20);
    pvars = *(void **)((u8 *)moby + 0x68);
    switch (state) {                              /* irregular */
    case 0:
        if (func_L01_004561B8(moby) != 0) {
            *(void **)((u8 *)pvars + 0x114) = &D_L07_001DE908;
        }
        if ((u16) (*(u16 *)((u8 *)moby + 0x96)) >= 0x12U) {
            *(void **)((u8 *)pvars + 0x110) = &D_L07_001DE908;
        }
        break;
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            *(void **)((u8 *)pvars + 0x114) = &D_L07_001DE928;
        }
        if ((u16) (*(u16 *)((u8 *)moby + 0x96)) >= 0x12U) {
            *(void **)((u8 *)pvars + 0x110) = &D_L07_001DE928;
        }
        func_L07_003DC6E8(moby);
        break;
    }
    func_L07_003DC0C8(moby);
    func_L01_00404808(D_L07_003DC940, moby);
    frames = *(u16 *)((u8 *)moby + 0x96);
    if (frames <= 0xFFFEU) {
        *(u16 *)((u8 *)moby + 0x96) = (u16) (frames + 1);
    }
}
/* localdecomp:end func_L07_003DBE28 */

/* localdecomp:start func_L07_003DBF10 */
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_003DBF10;
typedef struct { u8 pad_0[0x100]; V_003DBF10 anchor; u8 pad_110[8]; s32 joint; f32 damage; s32 pad_120; s32 timer; f32 floor_z; } P_003DBF10;
extern struct Moby *func_003C24B0(s32,s32);
extern void func_L01_004450F0(void *,s32,s32);
extern void func_L01_0044FD88(struct Moby *,struct Moby *,s32,s32);
extern void func_003C7C38(struct Moby *);
extern void func_L07_003DC040(struct Moby *);
/* Spawns a rope (class 0x1D3F) on a joint of parent. anchor is the point, local to the parent,
   that the rope is pushed away from, floor_z the floor height and damage what it deals on a hit.
   Returns the moby, or 0. */
struct Moby *func_L07_003DBF10(struct Moby *parent, s32 joint, V_003DBF10 *anchor, f32 floor_z, f32 damage) {
    V_003DBF10 anchor_copy = *anchor;
    struct Moby *moby = func_003C24B0(0x1D3F,0x130);
    P_003DBF10 *pvars;
    if (moby) {
        struct MobyClass *moby_class = moby->pclass;
        moby->pad_30[0] = 0xFF;
        moby->draw_dist = parent->draw_dist;
        moby->scale = moby_class->scale * 0.3f;
        moby->mode_flags |= 0x100;
        pvars = moby->pvar;
        func_L01_004450F0(moby,0,0);
        moby->parent = parent;
        func_L01_0044FD88(parent,moby,joint,0);
        moby->mode_flags &= ~2;
        pvars->damage = damage;
        pvars->joint = joint;
        pvars->anchor = anchor_copy;
        pvars->floor_z = floor_z;
        func_003C7C38(moby);
        func_L07_003DC040(moby);
        pvars->timer = -1;
    }
    return moby;
}
/* localdecomp:end func_L07_003DBF10 */

/* localdecomp:start func_L07_003DC020 */
void func_L01_004450F0(void *, s32, s32);
/* Sets the state of a rope moby, doing nothing if the pointer is null. */
void func_L07_003DC020(s32 rope, s32 new_state) {
    if (rope != 0) {
        func_L01_004450F0((void *)rope, new_state, -1);
    }
}
/* localdecomp:end func_L07_003DC020 */

/* localdecomp:start func_L07_003DC040 */
typedef int Q_3DC040 __attribute__((mode(TI)));
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_3DC040;
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 D_L07_001DE908;
__asm__(".extern D_L07_001DE908, 4");
/* Lays the rope out straight from its joint along the joint's first axis, with no motion
   (previous positions equal the current ones). */
void func_L07_003DC040(struct Moby *moby) {
    V_3DC040 matrix[4];
    V_3DC040 step;
    P_003DBF10 *pvars = moby->pvar;
    u8 *p = (u8 *)pvars;
    Q_3DC040 *pos;
    Q_3DC040 translation;
    s32 i;
    func_003C2EC0(moby->parent, pvars->joint, matrix);
    translation = *(Q_3DC040 *)&matrix[3];
    *(Q_3DC040 *)p = translation;
    *(Q_3DC040 *)(p + 0x80) = translation;
    func_0038CF68(&step, matrix, *(f32 *)&D_L07_001DE908);
    pos = (Q_3DC040 *)(p + 0x10);
    for (i = 6; i >= 0; i--) {
        vec_add_ab(pos, pos-1, &step);
        pos[8] = *pos;
        pos++;
    }
    *(void **)(p+0x114) = &D_L07_001DE908;
    *(void **)(p+0x110) = &D_L07_001DE908;
}
/* localdecomp:end func_L07_003DC040 */

/* localdecomp:start func_L07_003DC0C8 */
typedef struct {
    f32 link_length;
    f32 accel_z;
    f32 velocity_scale;
    f32 floor_offset;
    f32 anchor_radius;
    u8 constraint_passes;
    u8 fixed_count;
    u8 anchor_start;
    u8 max_span;
    u8 pad18[8];
} RopeParams_003DC0C8;

typedef struct {
    vu0_v4 link[8];
    vu0_v4 prev[8];
    vu0_v4 anchor;
    RopeParams_003DC0C8 *params_from;
    RopeParams_003DC0C8 *params_to;
    s32 joint;
    u8 pad11C[12];
    f32 floor_z;
} RopeState_003DC0C8;

extern void func_L07_003DC598(RopeParams_003DC0C8 *, RopeParams_003DC0C8 *, RopeParams_003DC0C8 *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L07_003DC4C8(void *, void *, s32, s32, f32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_L01_0040E4C0(void *);

/* Advances the rope simulation by one frame: verlet motion with gravity, several passes of
   length constraints, then keeps the points above the floor and pushes them out of a sphere
   around the parent's anchor. */
void func_L07_003DC0C8(void *moby) {
    struct Moby *rope = moby;
    RopeParams_003DC0C8 params;
    vu0_v4 gravity, step, saved, delta, scaled;
    RopeState_003DC0C8 *rope_state;
    f32 radius_sq, correction;
    s32 i, index, pass, span, next_index;
    vu0_v4 *link, *previous, *first, *next_first;
    vu0_v4 *anchor, *anchor_pos;

    rope_state = rope->pvar;
    func_L07_003DC598(&params, rope_state->params_from, rope_state->params_to,
                      (f32)*(u16 *)((u8 *)rope + 0x96) / 17.0f);
    if (*(u16 *)((u8 *)rope + 0x96) < 17) {
        params.velocity_scale = 1.0f;
    }

    *(vu0_q *)&step = 0;
    step.z = params.accel_z;
    anchor = &rope_state->anchor;
    gravity = step;
    func_L01_0044FD88(rope->parent, rope, rope_state->joint, 0);
    rope->mode_flags &= 0xFFFD;
    *(vu0_q *)&rope_state->link[0] = *(vu0_q *)&rope->position;
    *(vu0_q *)&rope_state->prev[0] = *(vu0_q *)&rope->position;
    func_0038CF68(&step, rope->matrix, params.link_length);
    i = 1;
    anchor_pos = &saved;

    for (; i < params.fixed_count; i++) {
        vec_add_ab(&rope_state->link[i], &rope_state->link[i - 1], &step);
        *(vu0_q *)&rope_state->prev[i] = *(vu0_q *)&rope_state->link[i];
    }
    link = &rope_state->link[params.fixed_count];
    previous = &rope_state->prev[params.fixed_count];
    index = params.fixed_count;
    for (; index < 8; link++, previous++, index++) {
        *(vu0_q *)&saved = *(vu0_q *)link;
        vec_sub_ba(&delta, link, previous);
        func_0038CE20(&delta, &delta, params.velocity_scale);
        vec_add_ab(link, link, &delta);
        vec_add_ab(link, link, &gravity);
        *(vu0_q *)previous = *(vu0_q *)&saved;
    }

    for (pass = 0; pass < params.constraint_passes; pass++) {
        first = &rope_state->link[0];
        for (index = 0; index < 7; index = next_index) {
            span = 1;
            next_index = index + 1;
            next_first = first + 1;
            if (span <= params.max_span && next_index < 8) {
                s32 in_bounds;

                do {
                    f32 rest = (f32)span * params.link_length;

                    func_L07_003DC4C8(first, first + span, index >= params.fixed_count,
                                      index + span >= params.fixed_count, rest * rest);
                    ++span;
                    in_bounds = (index + span < 8);
                } while (span <= params.max_span && in_bounds);
            }
            first = next_first;
        }
    }

    func_0038D000(anchor_pos, anchor, rope->parent->matrix);
    vec_add_ab(&saved, &saved, &rope->parent->position);

    link = rope_state->link;
    for (index = 0; index < 8; index++, link++) {
        f32 lower = params.floor_offset + rope_state->floor_z;
        if (link->z < lower) {
            link->z = lower;
        }
        if (index >= params.anchor_start) {
            vec_sub_ab(&delta, &saved, link);
            radius_sq = params.anchor_radius * params.anchor_radius;
            correction = func_L01_0040E4C0(&delta);
            correction = radius_sq / (correction + radius_sq) - 0.5f;
            if (correction > 0.0f) {
                func_0038CE20(&scaled, &delta, correction + correction);
                vec_sub_ab(link, link, &scaled);
            }
            if (link->z < saved.z) {
                delta.z = 0.0f;
                correction = radius_sq / (func_L01_0040E4C0(&delta) + radius_sq) - 0.5f;
                if (correction > 0.0f) {
                    func_0038CE20(&scaled, &delta, correction + correction);
                    vec_sub_ab(link, link, &scaled);
                }
            }
        }
    }
}
/* localdecomp:end func_L07_003DC0C8 */

/* localdecomp:start func_L07_003DC4C8 */
extern f32 func_L01_0040E4C0(void *);
extern void func_0038CE20(void *, void *, f32);

/* Pushes two rope points toward a rest distance, moving only the ones flagged as free. rest_sq
   is the rest distance squared; the square root is approximated. */
void func_L07_003DC4C8(void *point_a, void *point_b, s32 move_point_a, s32 move_point_b, f32 rest_sq) {
    vu0_v4 delta;
    f32 length_sq;
    vec_sub_ab(&delta, point_b, point_a);
    length_sq = func_L01_0040E4C0(&delta);
    rest_sq = rest_sq / (length_sq + rest_sq);
    func_0038CE20(&delta, &delta, rest_sq - 0.5f);
    if (move_point_a) vec_sub_ab(point_a, point_a, &delta);
    if (move_point_b) vec_add_ab(point_b, point_b, &delta);
}
/* localdecomp:end func_L07_003DC4C8 */
