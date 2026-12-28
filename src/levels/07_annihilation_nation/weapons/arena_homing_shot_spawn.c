#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/particle.h"


/* localdecomp:start func_L07_003BF158 */
/* Spawns a homing shot (class 0x1A9F) and, recursively, the rest of its chain of count segments,
   each fainter than the one before. Returns the moby, or 0. */
struct Moby *arena_homing_shot_spawn(struct Moby *owner, vu0_q *position, vu0_q *rotation, s32 target, u8 damage, s32 count, s32 index) {
    extern struct Moby *moby_spawn(s32, s32);
    extern void moby_update_bounds(void *);
    struct Moby *moby = moby_spawn(0x1A9F, 0x80);
    struct ArenaHomingShotL07Vars *vars;
    vu0_q *moby_position, *moby_rotation;
    if (moby != 0) {
        moby->parent = owner;
        vars = moby->pvar;
        moby_position = (vu0_q *)&moby->position;
        moby_rotation = (vu0_q *)&moby->rotation;
        *moby_position = *position;
        *moby_rotation = *rotation;
        moby->mode_flags = owner->mode_flags;
        moby->draw_dist = (u16)owner->draw_dist;
        moby->update_dist = 0xFF;
        moby->in_view = 1;
        vars->unk_0C = 0x19;
        vars->unk_10 = 0;
        moby->state = 1;
        vars->target = target;
        vars->unk_0E = index;
        vars->damage = damage;
        if (index > 0) {
            moby->opacity = (1.0f - (f32)index / (f32)count) * 128.0f;
            moby->mode_flags |= 9;
        }
        if (index + 1 < count) {
            vars->unk_00 = arena_homing_shot_spawn(moby, moby_position, moby_rotation, target, damage, count, index + 1);
        }
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L07_003BF158 */

/* localdecomp:start func_L07_003BF2D0 */
/* Clears mode bit 1 on this segment and all that follow, probably making them visible. */
void arena_homing_shot_show_chain(struct Moby *moby) {
    void *next;

    next = *((void * *)moby->pvar);
    if (next != 0) {
        arena_homing_shot_show_chain(next);
    }
    moby->mode_flags = (u16) ((moby->mode_flags) & 0xFFFE);
}
/* localdecomp:end func_L07_003BF2D0 */

/* localdecomp:start func_L07_003BF318 */
/* Gives every following segment of the chain the position and rotation of a. */
void arena_homing_shot_move_chain(struct Moby *leader, struct Moby *segment) {
    if (segment != 0) {
        arena_homing_shot_move_chain(segment, *(u8 **)segment->pvar);
        *(vu0_q *)&segment->position = *(vu0_q *)&leader->position;
        *(vu0_q *)&segment->rotation = *(vu0_q *)&leader->rotation;
    }
}
/* localdecomp:end func_L07_003BF318 */

/* localdecomp:start func_L07_003BF368 */
void moby_remove(void *);

/* Removes the moby and every segment after it. */
void arena_homing_shot_remove_chain(struct Moby *moby) {
    void *next;

    next = *((void * *)moby->pvar);
    if (next != 0) {
        arena_homing_shot_remove_chain(next);
    }
    moby_remove(moby);
}
/* localdecomp:end func_L07_003BF368 */

/* localdecomp:start func_L07_003BF3A8 */
/* Turns the moby's yaw toward the target by at most maxTurn radians; if a direction is given,
   only while the target lies ahead of it. */
void arena_homing_shot_turn_toward(struct Moby *moby, struct Moby *target, f32 max_turn, void *direction) {
    extern f32 vec3_dot(void *, void *);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_sub(f32, f32);
    extern f32 angle_add(f32, f32);
    vu0_v4 to_target;
    f32 angle;
    if (target != 0) {
        __asm__(
            "lqc2 $vf1, 16(%1)\n"
            "lqc2 $vf2, 16(%2)\n"
            "vsub.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "=m"(to_target) : "r"(target), "r"(moby) : "vf1", "vf2", "memory");
        if (direction == 0 || vec3_dot(&to_target, direction) > 0.0f) {
            angle = fast_atan2(target->position.x - moby->position.x,
                                  target->position.y - moby->position.y);
            angle = angle_sub(angle, moby->rotation.z);
            if (angle > max_turn) angle = max_turn;
            else if (angle < -max_turn) angle = -max_turn;
            moby->rotation.z = angle_add(moby->rotation.z, angle);
        }
    }
}
/* localdecomp:end func_L07_003BF3A8 */

/* localdecomp:start func_L07_003BF480 */
#include "vu0.h"

/* localdecomp:start func_L07_003BF480 */
extern f32 D_001DE520_sda[] __attribute__((section(".sdata"))); __asm__(".extern D_001DE520_sda, 4");
extern s32 D_001DE510_sda[] __attribute__((section(".sdata"))); __asm__(".extern D_001DE510_sda, 4");
extern u8 particle_texture_lists_l07[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u8 *unk_10;
} ArenaHomingShotSpawnBase;

/* Emits the shot's flight effects behind it: a flash effect moby, two sparks and, one frame in
   six, an extra sprite particle. */
void arena_homing_shot_emit_effects(struct Moby *moby) {
    extern s32 rand_below(s32);
    extern s32 rand_int(s32, s32);
    extern f32 rand_range(f32, f32);
    extern void fx_flash_spawn(void *, s32, s32, s32, s32, f32, f32, f32, f32);
    extern void quat_from_axis_rotation(void *, s32, f32);
    extern void front_mat3_from_quat(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void vec_jitter(void *, f32);
    extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
    extern struct Particle *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    f32 yaw_rotation[4];
    f32 matrix[3][4];
    vu0_v4 tail, position, velocity, scratch;
    s32 index;
    s32 tint;
    s32 i;
    f32 scale;
    ArenaHomingShotSpawnBase *base;

    index = (u8)rand_below(3);
    scale = D_001DE520_sda[index];
    tint = D_001DE510_sda[index];
    fx_flash_spawn(&moby->position, 8, 2, tint, tint, scale * 3.0f, scale * 15.0f, scale * 3.0f, scale * 8.0f);
    quat_from_axis_rotation(yaw_rotation, 2, moby->rotation.z);
    front_mat3_from_quat(yaw_rotation, matrix);
    vec_scale(&tail, matrix, 1.25f);
    vec_add_ab(&tail, &moby->position, &tail);
    base = particle_texture_lists_l07;
    for (i = 1; i >= 0; i--) {
        s32 life;
        s32 rotation;
        f32 size;
        struct Particle *particle;

        *(vu0_q *)&position = *(vu0_q *)&tail;
        vec_jitter(&position, 1.5f);
        *(vu0_q *)&scratch = 0;
        scratch.y = rand_below(2) ? -0.060000002f : 0.060000002f;
        scratch.z = 0.060000002f;
        *(vu0_q *)&velocity = *(vu0_q *)&scratch;
        vec_rotate_by_matrix(&velocity, &velocity, matrix);
        vec_jitter(&velocity, 0.0200000014f);
        life = rand_int(17, 33);
        rotation = 254;
        if (rand_below(2) != 0) {
            rotation = 2;
        }
        size = rand_range(126000.0078125f, 189000.0f);
        particle = particle_spawn_spinning_sprite(&position, &velocity, life, rotation, 0x7F5786AE, 0x2E475C, size, size * 1.5f, 0.0200000014f, 0);
        if (particle != 0) {
            particle->texture = *base->unk_10;
            particle->blend = 0x44;
        }
    }
    if (rand_below(6) == 0) {
        s32 life;
        s32 color;
        s32 rotation;
        f32 size;
        struct Particle *particle;

        *(vu0_q *)&position = *(vu0_q *)&tail;
        vec_jitter(&position, 0.15f);
        *(vu0_q *)&scratch = 0;
        scratch.y = rand_below(2) ? -0.3f : 0.3f;
        scratch.z = 0.2000000179f;
        *(vu0_q *)&velocity = *(vu0_q *)&scratch;
        vec_rotate_by_matrix(&velocity, &velocity, matrix);
        vec_jitter(&velocity, 0.100000009f);
        life = rand_int(50, 67);
        color = 0x2E475C;
        if (rand_below(2) != 0) {
            color = 0x5786AE;
        }
        rotation = 254;
        if (rand_below(2) != 0) {
            rotation = 2;
        }
        size = rand_range(42000.0f, 63000.00390625f);
        particle = particle_spawn_sprite(&position, &velocity, life, color, rotation, 127, 127, size, size, 0.0100000007f, rand_below(3) + 10);
        if (particle != 0) {
            particle->blend = 0x44;
        }
    }
}
/* localdecomp:end func_L07_003BF480 */
/* localdecomp:end func_L07_003BF480 */

/* localdecomp:start func_L07_003BF838 */

extern void draw_callback2_add(void (*)(void *), void *);
void arena_homing_shot_draw(void *);

/* Advances the shot's animation phase, wrapping it back, and registers its draw callback. */
void arena_homing_shot_animate(struct Moby *moby) {
    struct ArenaHomingShotVars *vars = moby->pvar;
    f32 phase = vars->phase + 0.036000002f;

    vars->phase = phase;
    if (phase > 1.0f) {
        vars->phase = phase - 0.180000007f;
    }
    draw_callback2_add(arena_homing_shot_draw, moby);
}
/* localdecomp:end func_L07_003BF838 */

/* localdecomp:start func_L07_003BF8A8 */
extern f32 camera_position_floats[];
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern void arena_homing_shot_draw_ribbon(void *, f32, f32, u8);

/* Draw callback of a homing shot: draws a pair of ribbons for each animation step, ordered by
   which side the camera is on. */
void arena_homing_shot_draw(void *moby_arg) {
    struct Moby *moby = moby_arg;
    struct ArenaHomingShotVars *vars;
    f32 strength, view_angle;
    s32 count, i, j;
    u8 side;
    if (!moby || moby->state == 0xFE || moby->state == 0xFD || moby->oclass != 0x1A9F) return;
    vars = moby->pvar;
    i = (s32)(vars->phase / 0.15f);
    strength = vars->phase / 0.85f;
    count = i + 1;
    if (strength > 1.0f) strength = 1.0f;
    view_angle = fast_atan2(camera_position_floats[0] - moby->position.x, camera_position_floats[1] - moby->position.y);
    view_angle = angle_sub(view_angle, moby->rotation.z);
    if (__builtin_fabsf(view_angle) < DEG_TO_RAD(20.0f)) {
        for (j = 0; j < count; i--, j++) {
            f32 t = vars->phase - i * 0.15f;
            arena_homing_shot_draw_ribbon(moby, t, strength, 0);
            arena_homing_shot_draw_ribbon(moby, t, strength, 1);
        }
    } else {
        f32 step = 0.15f;
        side = view_angle > 0.0f;
        for (i = 0; i < count * 2; i++) {
            if (i < count) arena_homing_shot_draw_ribbon(moby, vars->phase - i * step, strength, !side);
            else arena_homing_shot_draw_ribbon(moby, vars->phase - (count * 2 - i - 1) * step, strength, side);
        }
    }
}
/* localdecomp:end func_L07_003BF8A8 */

/* localdecomp:start func_L07_003BFAE8 */
#include "vu0.h"
extern Vec3f homing_shot_ribbon_vertices[];
static __inline__ void put_003BFAE8(Vec3f *d, vu0_v4 *s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}
extern f32 homing_shot_ribbon_texcoords[];
extern u32 homing_shot_ribbon_colors[] __attribute__((section(".sdata")));

/* Draws one curved ribbon trailing along the shot's chain of segments: t sets its length, width
   and fade, mode which side it is on. */
void arena_homing_shot_draw_ribbon(void *moby_arg, f32 age, f32 strength, u8 side)
{
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 lerp(f32, f32, f32);
    extern void quat_from_axis_rotation(void *, s32, f32);
    extern void front_mat3_from_quat(void *, void *);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void fx_strip_vu1_setup(void);
    extern long fx_tex0(s32);
    extern void packet_set_gs_register(s32, unsigned long);
    extern void fx_strip(s32, void *, void *, void *, s32);
    vu0_v4 rot;
    vu0_v4 matrix_rows[3];
    vu0_v4 offset;
    vu0_v4 radial;
    vu0_v4 temp;
    u8 *original = moby_arg;
    struct Moby *self;
    f32 blend, height, r0, r1, a0, a1, f0, f1, position, sign, negh, phase, x;
    f32 s, radius, angle, fade, u;
    u32 color, edge;
    s32 i;
    vu0_v4 *matrix;
    u32 *colors;

    blend = (1.0f - fast_cos(age * 3.1415927f)) * 0.5f;
    height = lerp(12.0f, 8.0f, age) * strength;
    r0 = lerp(1.8f, 1.0f, age);
    r1 = lerp(3.0f, 6.0f, age);
    a0 = lerp(DEG_TO_RAD(90.0f), DEG_TO_RAD(75.0f), blend);
    a1 = lerp(DEG_TO_RAD(90.0f), 0.0f, blend);
    position = 0.0f;
    f1 = lerp(-0.5f, 4.0f, age);
#ifdef VERSION_KR
    if (age >= 0.5f) {
        color = ((s32)((1.0f - age) * 2.0f * 128.0f) << 24) | 0x808080;
    } else {
#else
    if (age < 0.5f) {
#endif
        color = ((s32)(age * 2.0f * 128.0f) << 24) | 0x808080;
#ifndef VERSION_KR
    } else {
        color = ((s32)((1.0f - age) * 2.0f * 128.0f) << 24) | 0x808080;
#endif
    }
    x = age * 2.3f * age * 2.0f;
    phase = x - cvtsw_asm(cvtws_asm(x));
    sign = 1.0f;
    if (side) {
        sign = -1.0f;
    }
    negh = -height;
    self = original;
    i = 0;
    matrix = matrix_rows;
    edge = 0x808080;
    colors = homing_shot_ribbon_colors;
    for (; i < 8; i++) {
        quat_from_axis_rotation(&rot, 2, self->rotation.z);
        front_mat3_from_quat(&rot, matrix);
        s = (1.0f - fast_cos(position * 3.1415927f)) * 0.5f;
        radius = lerp(r0, r1, s);
        angle = lerp(a0, a1, s);
        fade = lerp(0.12f, f1, position);
        *(vu0_q *)&offset = 0;
        offset.x = negh * position;
        offset.y = sign * fade;
        vec_rotate_by_matrix(&offset, &offset, matrix);
        *(vu0_q *)&temp = 0;
        temp.y = sign * radius * fast_cos(angle);
        temp.z = radius * fast_sin(angle);
        radial = temp;
        vec_rotate_by_matrix(&radial, &radial, matrix);
        vec_add_ba(&temp, original + 0x10, &offset);
        u = s * 2.3f - phase;
        homing_shot_ribbon_texcoords[i * 4 + 1] = 1.0f;
        put_003BFAE8(&homing_shot_ribbon_vertices[i * 2], &temp);
        vec_add_ab(&temp, &temp, &radial);
        put_003BFAE8(&homing_shot_ribbon_vertices[i * 2 + 1], &temp);
        homing_shot_ribbon_texcoords[i * 4] = u;
        homing_shot_ribbon_texcoords[i * 4 + 2] = u;
        homing_shot_ribbon_texcoords[i * 4 + 3] = 0.0f;
        if (i == 0 || i == 7) {
            colors[0] = edge;
        } else {
            colors[0] = color;
        }
        colors[1] = edge;
        if (*(u8 **)self->pvar != 0) {
            self = *(u8 **)self->pvar;
            position = 0.0f;
        } else {
            position += 0.16666667f;
        }
        colors += 2;
    }
    fx_strip_vu1_setup();
    packet_set_gs_register(6, fx_tex0(0x65));
    packet_set_gs_register(8, 4);
    packet_set_gs_register(0x42, 0x8000000044UL);
    fx_strip(16, homing_shot_ribbon_vertices, homing_shot_ribbon_colors, homing_shot_ribbon_texcoords, 1);
}
/* localdecomp:end func_L07_003BFAE8 */
