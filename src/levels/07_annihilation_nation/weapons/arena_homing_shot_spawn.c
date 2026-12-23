#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L07_003BF158 */
/* Spawns a homing shot (class 0x1A9F) and, recursively, the rest of its chain of count segments,
   each fainter than the one before. Returns the moby, or 0. */
u8 *arena_homing_shot_spawn(u8 *owner, u128_t *position, u128_t *rotation, s32 target, u8 damage, s32 count, s32 index) {
    extern u8 *moby_spawn(s32, s32);
    extern void moby_update_bounds(void *);
    u8 *moby = moby_spawn(0x1A9F, 0x80);
    u8 *vars;
    u128_t *moby_position, *moby_rotation;
    if (moby != 0) {
        *(u8 **)(moby + 0xB8) = owner;
        vars = *(u8 **)(moby + 0x68);
        moby_position = (u128_t *)(moby + 0x10);
        moby_rotation = (u128_t *)(moby + 0xF0);
        *moby_position = *position;
        *moby_rotation = *rotation;
        *(u16 *)(moby + 0x34) = *(u16 *)(owner + 0x34);
        *(u16 *)(moby + 0x32) = *(u16 *)(owner + 0x32);
        moby[0x30] = 0xFF;
        moby[0x31] = 1;
        *(u16 *)(vars + 0xC) = 0x19;
        *(s32 *)(vars + 0x10) = 0;
        moby[0x20] = 1;
        *(s32 *)(vars + 4) = target;
        vars[0xE] = index;
        vars[0xF] = damage;
        if (index > 0) {
            moby[0x23] = (1.0f - (f32)index / (f32)count) * 128.0f;
            *(u16 *)(moby + 0x34) |= 9;
        }
        if (index + 1 < count) {
            *(u8 **)vars = arena_homing_shot_spawn(moby, moby_position, moby_rotation, target, damage, count, index + 1);
        }
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L07_003BF158 */

/* localdecomp:start func_L07_003BF2D0 */
/* Clears mode bit 1 on this segment and all that follow, probably making them visible. */
void arena_homing_shot_show_chain(void *moby) {
    void *next;

    next = *(*(void ***)((u8 *)moby + 0x68));
    if (next != 0) {
        arena_homing_shot_show_chain(next);
    }
    *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) & 0xFFFE);
}
/* localdecomp:end func_L07_003BF2D0 */

/* localdecomp:start func_L07_003BF318 */
/* Gives every following segment of the chain the position and rotation of a. */
void arena_homing_shot_move_chain(u8 *leader, u8 *segment) {
    if (segment != 0) {
        arena_homing_shot_move_chain(segment, **(u8 ***)(segment + 0x68));
        *(u128_t *)(segment + 0x10) = *(u128_t *)(leader + 0x10);
        *(u128_t *)(segment + 0xF0) = *(u128_t *)(leader + 0xF0);
    }
}
/* localdecomp:end func_L07_003BF318 */

/* localdecomp:start func_L07_003BF368 */
void moby_remove(void *);

/* Removes the moby and every segment after it. */
void arena_homing_shot_remove_chain(void *moby) {
    void *next;

    next = *(*(void ***)((u8 *)moby + 0x68));
    if (next != 0) {
        arena_homing_shot_remove_chain(next);
    }
    moby_remove(moby);
}
/* localdecomp:end func_L07_003BF368 */

/* localdecomp:start func_L07_003BF3A8 */
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_003BF3A8;
/* Turns the moby's yaw toward the target by at most maxTurn radians; if a direction is given,
   only while the target lies ahead of it. */
void arena_homing_shot_turn_toward(u8 *moby, u8 *target, f32 max_turn, void *direction) {
    extern f32 vec3_dot(void *, void *);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_sub(f32, f32);
    extern f32 angle_add(f32, f32);
    V_003BF3A8 to_target;
    f32 angle;
    if (target != 0) {
        __asm__(
            "lqc2 $vf1, 16(%1)\n"
            "lqc2 $vf2, 16(%2)\n"
            "vsub.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "=m"(to_target) : "r"(target), "r"(moby) : "vf1", "vf2", "memory");
        if (direction == 0 || vec3_dot(&to_target, direction) > 0.0f) {
            angle = fast_atan2(*(f32 *)(target + 0x10) - *(f32 *)(moby + 0x10),
                                  *(f32 *)(target + 0x14) - *(f32 *)(moby + 0x14));
            angle = angle_sub(angle, *(f32 *)(moby + 0xF8));
            if (angle > max_turn) angle = max_turn;
            else if (angle < -max_turn) angle = -max_turn;
            *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), angle);
        }
    }
}
/* localdecomp:end func_L07_003BF3A8 */

/* localdecomp:start func_L07_003BF480 */
/* PAL near miss, reserved50 P01 (2026-11-23): 28 differing words with
 * -mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division @ps2as.
 * The flag-only whole level-07 build matches. Shared vec_add_ab removes the
 * original eight-word opaque-VU interleaving residue (historical draft: 36).
 * The remaining alpha/conditional-move allocation is unresolved: retail keeps
 * 0x44 in fp; this C hoists 2 instead. Narrow alpha/rotation and a conditional
 * expression produced the same wrong bytes; stopped after three formulations.
 * Earlier alpha-placement searches are not reset. Requires owner V_003BF3A8
 * and u128_t declarations. Not promoted. */
#include "vu0.h"

/* localdecomp:start func_L07_003BF480 */
extern f32 D_001DE520_sda[] __attribute__((section(".sdata"))); __asm__(".extern D_001DE520_sda, 4");
extern s32 D_001DE510_sda[] __attribute__((section(".sdata"))); __asm__(".extern D_001DE510_sda, 4");
extern u8 particle_texture_lists_l07[];
/* Emits the shot's flight effects behind it: a flash effect moby, two sparks and, one frame in
   six, an extra sprite particle. */
void arena_homing_shot_emit_effects(u8 *moby) {
    extern s32 rand_below(s32);
    extern s32 rand_int(s32, s32);
    extern f32 rand_range(f32, f32);
    extern void fx_flash_spawn(void *, s32, s32, s32, s32, f32, f32, f32, f32);
    extern void quat_from_axis_rotation(void *, s32, f32);
    extern void front_mat3_from_quat(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void vec_jitter(void *, f32);
    extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    f32 yaw_rotation[4];
    f32 matrix[3][4];
    V_003BF3A8 tail, position, velocity, scratch;
    s32 index;
    s32 tint;
    s32 i;
    f32 scale;
    u8 *base;

    index = (u8)rand_below(3);
    scale = D_001DE520_sda[index];
    tint = D_001DE510_sda[index];
    fx_flash_spawn(moby + 0x10, 8, 2, tint, tint, scale * 3.0f, scale * 15.0f, scale * 3.0f, scale * 8.0f);
    quat_from_axis_rotation(yaw_rotation, 2, *(f32 *)(moby + 0xF8));
    front_mat3_from_quat(yaw_rotation, matrix);
    vec_scale(&tail, matrix, 1.25f);
    vec_add_ab(&tail, moby + 0x10, &tail);
    base = particle_texture_lists_l07;
    for (i = 1; i >= 0; i--) {
        s32 life;
        s32 rotation;
        f32 size;
        u8 *particle;

        *(u128_t *)&position = *(u128_t *)&tail;
        vec_jitter(&position, 1.5f);
        *(u128_t *)&scratch = 0;
        scratch.y = rand_below(2) ? -0.060000002f : 0.060000002f;
        scratch.z = 0.060000002f;
        *(u128_t *)&velocity = *(u128_t *)&scratch;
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
            particle[2] = **(u8 **)(base + 0x10);
            particle[3] = 0x44;
        }
    }
    if (rand_below(6) == 0) {
        s32 life;
        s32 color;
        s32 rotation;
        f32 size;
        u8 *particle;

        *(u128_t *)&position = *(u128_t *)&tail;
        vec_jitter(&position, 0.15f);
        *(u128_t *)&scratch = 0;
        scratch.y = rand_below(2) ? -0.3f : 0.3f;
        scratch.z = 0.2000000179f;
        *(u128_t *)&velocity = *(u128_t *)&scratch;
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
            particle[3] = 0x44;
        }
    }
}
/* localdecomp:end func_L07_003BF480 */
/* localdecomp:end func_L07_003BF480 */

/* localdecomp:start func_L07_003BF838 */
typedef struct {
    u8 pad0[0x10];
    f32 f10;
} HomingShotVars;

extern void draw_callback2_add(void (*)(void *), void *);
void arena_homing_shot_draw(void *);

/* Advances the shot's animation phase, wrapping it back, and registers its draw callback. */
void arena_homing_shot_animate(u8 *moby) {
    HomingShotVars *vars = *(HomingShotVars **)(moby + 0x68);
    f32 phase = vars->f10 + 0.036000002f;

    vars->f10 = phase;
    if (phase > 1.0f) {
        vars->f10 = phase - 0.180000007f;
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
    u8 *moby = moby_arg;
    u8 *vars;
    f32 strength, view_angle;
    s32 count, i, j;
    u8 side;
    if (!moby || moby[0x20] == 0xFE || moby[0x20] == 0xFD || *(s16 *)(moby + 0xAA) != 0x1A9F) return;
    vars = *(u8 **)(moby + 0x68);
    i = (s32)(*(f32 *)(vars + 0x10) / 0.15f);
    strength = *(f32 *)(vars + 0x10) / 0.85f;
    count = i + 1;
    if (strength > 1.0f) strength = 1.0f;
    view_angle = fast_atan2(camera_position_floats[0] - *(f32 *)(moby + 0x10), camera_position_floats[1] - *(f32 *)(moby + 0x14));
    view_angle = angle_sub(view_angle, *(f32 *)(moby + 0xF8));
    if (__builtin_fabsf(view_angle) < 0.34906584f) {
        for (j = 0; j < count; i--, j++) {
            f32 t = *(f32 *)(vars + 0x10) - i * 0.15f;
            arena_homing_shot_draw_ribbon(moby, t, strength, 0);
            arena_homing_shot_draw_ribbon(moby, t, strength, 1);
        }
    } else {
        f32 step = 0.15f;
        side = view_angle > 0.0f;
        for (i = 0; i < count * 2; i++) {
            if (i < count) arena_homing_shot_draw_ribbon(moby, *(f32 *)(vars + 0x10) - i * step, strength, !side);
            else arena_homing_shot_draw_ribbon(moby, *(f32 *)(vars + 0x10) - (count * 2 - i - 1) * step, strength, side);
        }
    }
}
/* localdecomp:end func_L07_003BF8A8 */

/* localdecomp:start func_L07_003BFAE8 */
#include "vu0.h"
typedef struct { f32 x, y, z; } HomingShotRibbonVertex;
extern HomingShotRibbonVertex homing_shot_ribbon_vertices[];
static __inline__ void put_003BFAE8(HomingShotRibbonVertex *d, vu0_v4 *s) {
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
    u8 *self;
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
    a0 = lerp(1.5707964f, 1.3089969f, blend);
    a1 = lerp(1.5707964f, 0.0f, blend);
    position = 0.0f;
    f1 = lerp(-0.5f, 4.0f, age);
    if (age < 0.5f) {
        color = ((s32)(age * 2.0f * 128.0f) << 24) | 0x808080;
    } else {
        color = ((s32)((1.0f - age) * 2.0f * 128.0f) << 24) | 0x808080;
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
        quat_from_axis_rotation(&rot, 2, *(f32 *)(self + 0xF8));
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
        if (**(u8 ***)(self + 0x68) != 0) {
            self = **(u8 ***)(self + 0x68);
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
