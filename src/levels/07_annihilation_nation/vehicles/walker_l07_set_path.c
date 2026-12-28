#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/vehicles/walker_l07_set_path.h"
#include "pvars/annihilation_nation.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/particle.h"

extern void moby_point_position(struct Moby *, s32, f32 *);

/* localdecomp:start func_L07_003C9488 */
extern u8 *map_path_table_annihilation[];
extern s32 path_nearest_point(void *, void *, u8);

/* Makes the walker follow path number idx from its current position. mode 0 and 1 pick the
   direction; mode 2 chooses it from which half of the path the nearest point is in. */
void walker_l07_set_path(struct Moby *moby, s32 path_index, u8 mode) {
    struct WalkerSetPathVars *vars = moby->pvar;
    u8 *path = map_path_table_annihilation[path_index];
    vu0_q pos;
    s32 point;
    u8 forward;

    vars->walker.path = path;
    pos = *(vu0_q *)&moby->position;
    point = path_nearest_point(&pos, path, 0);
    vars->walker.path_point = point;
    forward = mode;
    if (mode == 2) {
        forward = (*(s32 *)path >> 1) < (s16)point;
    }
    if (forward == 0) {
        vars->walker.path_end_point = *(u16 *)path - 1;
    } else {
        vars->walker.path_end_point = 0;
    }
}
/* localdecomp:end func_L07_003C9488 */

/* localdecomp:start func_L07_003C9528 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ u8 pad[12];
    /* 0x10 */ vu0_v4 points[1];
} WalkerPath;
typedef struct {
    u8 pad[0xC4];
    WalkerPath *path;
    s16 index;
    s16 backwards;
} WalkerPathFollow;

/* Returns how far along its path the walker is, from 0 to 1, or -1 if it has no path. */
f32 walker_path_fraction(struct Moby *moby) {
    extern f32 vec_length(vu0_v4 *);
    extern void vec_set_length_003C9528(vu0_v4 *, vu0_v4 *, f32);
    extern f32 vec3_dot(vu0_v4 *, vu0_v4 *);
    WalkerPathFollow *follow = (WalkerPathFollow *)((u8 *)moby->pvar + 0x150);
    WalkerPath *path = follow->path;
    s16 first, last;
    vu0_v4 direction, offset;
    f32 length, t;
    if (path == 0) return -1.0f;
    if (follow->backwards == 0) {
        if (follow->index >= path->count - 1) return 1.0f;
        first = follow->index;
        last = follow->index + 1;
    } else {
        if (follow->index <= 0) return 0.0f;
        last = follow->index;
        first = follow->index - 1;
    }
    vec_sub_ab(&direction, &path->points[last], &path->points[first]);
    length = vec_length(&direction);
    vec_set_length_003C9528(&direction, &direction, 1.0f);
    vec_sub_ab(&offset, &moby->position, &path->points[first]);
    t = vec3_dot(&direction, &offset) / length;
    if (t > 1.0f) t = 1.0f;
    else if (t < 0.0f) t = 0.0f;
    return ((f32)first + t) / (f32)(path->count - 1);
}
/* localdecomp:end func_L07_003C9528 */

#include "vu0.h"

/* localdecomp:start func_L07_003C96C0 */
typedef struct Path_003C96C0 {
    s32 count;
    u8 pad04[0xC];
    vu0_q pts[1];
} Path_003C96C0;

extern void vec_scale(void *, void *, f32);

/* Writes to out the position at parameter t along the path, where the integer part is the point
   number; past the end it gives the last point. */
void path_point_at(Path_003C96C0 *path, vu0_q *out, f32 t) {
    vu0_v4 segment;
    s32 index = (u8)(s32)t;

    if (index >= path->count - 1) {
        *out = ((vu0_q *)path)[path->count];
    } else {
        vec_sub_ba(&segment, &path->pts[(u8)(index + 1)], &path->pts[index]);
        vec_scale(&segment, &segment, t - (f32)index);
        vec_add_ba(out, &path->pts[index], &segment);
    }
}
/* localdecomp:end func_L07_003C96C0 */

/* localdecomp:start func_L07_003C9780 */
/* Advances two beam parameters: a grows by da and stops at 1, b grows by db and wraps past 1. */
void laser_beam_advance(float *extend, float *scroll, float extend_step, float scroll_step) {
    *extend += extend_step;
    if (*extend > 1.0f) {
        *extend = 1.0f;
    }
    *scroll += scroll_step;
    if (*scroll > 1.0f) {
        *scroll -= 1.0f;
    }
}
/* localdecomp:end func_L07_003C9780 */

/* localdecomp:start func_L07_003C97D0 */
/* from rac2-decomp's func_00312E10, renamed */
int laser_bot_is_done(struct Moby *moby) { return moby->state == 1; }
/* localdecomp:end func_L07_003C97D0 */

/* localdecomp:start func_L07_003C97E0 */
#include "vu0.h"
/* Spawns two ray particles that converge on the current gun joint, a charge-up effect that ends
   no later than the shot timer. */
void laser_bot_charge_effect(struct Moby *moby) {
    extern void moby_point_position(struct Moby *, s32, f32 *);
    extern f32 rand_range(f32, f32);
    extern f32 angle_wrap_front(f32);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern s32 rand_int(s32, s32);
    extern void vec_scale(void *, void *, f32);
    extern void particle_spawn_moving_ray(void *, void *, s32, u32, u32, s32, s32, f32, f32, f32, f32);
    vu0_q muzzle, offset, origin;
    struct LaserBotVars *vars = moby->pvar;
    s32 i;
    moby_point_position(moby, vars->joint, (f32 *)&muzzle);
    for (i = 1; i >= 0; i--) {
        f32 speed, angle, pitch;
        s32 life;
        speed = rand_range(3.0f, 5.0f);
        angle = rand_range(-DEG_TO_RAD(45.0f), DEG_TO_RAD(45.0f));
        angle = angle_wrap_front(moby->rotation.z + vars->unk_288 + angle);
        pitch = rand_range(-DEG_TO_RAD(45.0f), DEG_TO_RAD(45.0f));
        dir_from_angles(&offset, speed, angle, pitch);
        life = rand_int(20, 30);
        if (vars->life < life) life = vars->life;
        origin = muzzle;
        vec_add_ab(&origin, &muzzle, &offset);
        vec_scale(&offset, &offset, -1.0f / life);
        particle_spawn_moving_ray(&origin, &offset, life, 0x80808020, 0x30FF8020, 4, 0, 0.04f, 3.0f, 1.5f, 0.5f);
    }
}
/* localdecomp:end func_L07_003C97E0 */

/* localdecomp:start func_L07_003C99A0 */
extern struct ParticleTextureLists particle_texture_lists_l07;

/* Spawns up to one pair of short-lived flame particles at the end of the current beam. */
void laser_bot_beam_sparks(struct Moby *moby) {
    extern void vec_scale(void *, void *, f32);
    extern s32 rand_int(s32, s32);
    extern s32 rand_below(s32);
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern void vec_jitter(void *, f32);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern struct Particle *particle_spawn_flame(void *, void *, s32, u32, s32, s32, s32, f32, f32, s32, f32);
    vu0_v4 tip;
    vu0_v4 position;
    vu0_v4 velocity;
    struct LaserBotVars *vars = moby->pvar;
    f32 speed;
    f32 angle;
    f32 size;
    s32 count;
    s32 i;
    s32 duration;
    u8 kind;
    u8 frame;
    struct Particle *effect;

    if (vars->hit_distance == 1.0f) {
        tip = vars->unk_470;
    } else {
        moby_point_position(moby, vars->joint, (f32 *)&position);
        vec_sub_ba(&tip, &vars->unk_470, &position);
        vec_scale(&tip, &tip, vars->hit_distance);
        vec_add_ab(&tip, &position, &tip);
    }
    count = rand_int(0, 2);
    for (i = 0; i < count; i++) {
        position = tip;
        vec_jitter(&position, 0.3f);
        speed = rand_range(3.0f, 5.5f) * 0.020000001f;
        angle = rand_angle();
        dir_from_angles(&velocity, speed, angle, rand_range(1.0471976f, 3.1415927f));
        kind = 253;
        if (rand_below(2) == 0) {
            kind = 3;
        }
        frame = rand_below(256);
        duration = (rand_int(20, 40) * 5 + 2) / 6;
        size = rand_range(0.25f, 0.75f) * 210000.0f;
        effect = particle_spawn_flame(&position, &velocity, duration, 0x806020, kind, 127, 0, size, size, 0, 0.00392f);
        if (effect) {
            effect->texture = *particle_texture_lists_l07.texture;
            frame = effect->spin + 32;
        }
        size *= 0.3f;
        effect = particle_spawn_flame(&position, &velocity, duration, 0xFFFFFF, kind, 127, 64, size, size, 0, 0.00392f);
        if (effect) {
            effect->spin = frame;
            effect->texture = *particle_texture_lists_l07.texture;
        }
    }
}
/* localdecomp:end func_L07_003C99A0 */

/* localdecomp:start func_L07_003C9C40 */
#include "vu0.h"
/* Draw callback for the single aimed beam, from the current gun joint to the aim point; its
   width grows over the start of the shot. */
void laser_bot_beam_draw(struct Moby *moby) {
    extern void moby_point_position(struct Moby *, s32, f32 *);
    extern void vec_scale(void *, void *, f32);
    extern void laser_beam_draw(void *, void *, f32, f32);
    vu0_v4 start, to_aim, end;
    struct LaserBotVars *vars = moby->pvar;
    f32 width;
    moby_point_position(moby, vars->joint, (f32 *)&start);
    vec_sub_ab(&to_aim, &vars->unk_470, &start);
    if (vars->hit_distance == 1.0f) {
        end = vars->unk_470;
    } else {
        vec_scale(&end, &to_aim, vars->hit_distance);
        vec_add_ab(&end, &start, &end);
    }
    if (moby->state != 0x1A) {
        width = vars->life / 10.0f;
        if (width > 1.0f) width = 1.0f;
        laser_beam_draw(&start, &end, width, vars->scroll);
    } else {
        laser_beam_draw(&start, &end, 1.0f, vars->scroll);
    }
}
/* localdecomp:end func_L07_003C9C40 */

/* localdecomp:start func_L07_003C9D50 */
extern void laser_bot_side_beam(struct Moby *o, s32 a);

/* Draw callback that draws the beams of both sides. */
void laser_bot_both_beams_draw(struct Moby *moby) {
    laser_bot_side_beam(moby, 0);
    laser_bot_side_beam(moby, 1);
}
/* localdecomp:end func_L07_003C9D50 */

/* localdecomp:start func_L07_003C9D88 */
#include "vu0.h"
/* Traces and draws the beam of one side, straight out from that side's joint up to 20 units. */
void laser_bot_side_beam(struct Moby *moby, s32 side_index) {
    extern void moby_joint_matrix(void *, s32, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void laser_bot_beam_trace(void *);
    extern void vec_scale(void *, void *, f32);
    extern void laser_beam_draw(void *, void *, f32, f32);
    vu0_v4 matrix[4];
    vu0_v4 muzzle;
    vu0_v4 reach;
    vu0_v4 tip;
    struct LaserBotVars *vars = moby->pvar;
    s32 side = (u8)side_index;
    moby_joint_matrix(moby, side, matrix);
    muzzle = matrix[3];
    vec_set_length(&reach, &matrix[1], side == 0 ? 20.0f : -20.0f);
    vec_add_ab(&vars->unk_470, &muzzle, &reach);
    laser_bot_beam_trace(moby);
    if (vars->hit_distance == 1.0f) {
        vec_add_ab(&tip, &muzzle, &reach);
    } else {
        vec_scale(&tip, &reach, vars->hit_distance);
        vec_add_ab(&tip, &muzzle, &tip);
    }
    laser_beam_draw(&muzzle, &tip, 1.0f, vars->scroll);
}
/* localdecomp:end func_L07_003C9D88 */

/* localdecomp:start func_L07_003C9E88 */
#include "vu0.h"
extern vu0_v4 annihilation_camera;
typedef struct {
    /* 0x00 */ vu0_v4 pos[4];
    /* 0x40 */ s32 color[4];
    /* 0x50 */ f32 uv[8];
    /* 0x70 */ u8 rest[32];
} LaserBeamQuad;
/* Draws a beam between start and end as two camera-facing quads (a wide dim one and a scrolling
   core) with glows at both ends. fraction scales the width and offset scrolls the texture. */
void laser_beam_draw(vu0_v4 *start, vu0_v4 *end, f32 width_scale, f32 scroll) {
    extern void vec3_cross(void *, void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void fx_quad_setup(void *, s32, s32, s32);
    extern void fx_quad_draw(void *, s32, s32);
    extern f32 vec_distance_xy(void *, void *);
    extern f32 rand_angle(void);
    extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
    vu0_v4 start_side;
    vu0_v4 end_side;
    vu0_v4 direction;
    LaserBeamQuad quad;
    f32 width;
    f32 width2;
    f32 length;
    f32 random;
    vec_sub_ab(&direction, end, start);
    vec_sub_ab(&start_side, start, &annihilation_camera);
    width = width_scale * 0.25f;
    vec3_cross(&start_side, &start_side, &direction);
    vec_set_length(&start_side, &start_side, width);
    vec_sub_ba(&end_side, end, &annihilation_camera);
    vec3_cross(&end_side, &end_side, &direction);
    vec_set_length(&end_side, &end_side, width);
    fx_quad_setup(&quad, 0x2B, 1, 0x80);
    quad.color[3] = 0x40802020;
    quad.color[2] = 0x40802020;
    quad.color[1] = 0x40802020;
    quad.color[0] = 0x40802020;
    vec_add_ab(&quad.pos[0], start, &start_side);
    vec_sub_ba(&quad.pos[1], start, &start_side);
    vec_add_ba(&quad.pos[2], end, &end_side);
    vec_sub_ba(&quad.pos[3], end, &end_side);
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    fx_quad_draw(&quad, 0, 0);
    fx_quad_setup(&quad, 0x27, 1, 0x80);
    quad.color[1] = -256;
    quad.color[3] = 0x80FF0000;
    quad.color[0] = -256;
    quad.color[2] = 0x80FF0000;
    width2 = width_scale * 0.35f;
    vec_set_length(&start_side, &start_side, width2);
    vec_set_length(&end_side, &end_side, width2);
    vec_add_ba(&quad.pos[0], start, &start_side);
    vec_sub_ba(&quad.pos[1], start, &start_side);
    vec_add_ba(&quad.pos[2], end, &end_side);
    vec_sub_ba(&quad.pos[3], end, &end_side);
    length = vec_distance_xy(start, end) * 0.6f;
    if (length > 14.0f) length = 14.0f;
    quad.uv[0] = -7.0f - scroll;
    quad.uv[1] = 0.0f;
    quad.uv[2] = -7.0f - scroll;
    quad.uv[3] = 1.0f;
    quad.uv[4] = (length + -7.0f) - scroll;
    quad.uv[5] = 0.0f;
    quad.uv[6] = (length + -7.0f) - scroll;
    quad.uv[7] = 1.0f;
    fx_quad_draw(&quad, 0, 0);
    random = rand_angle();
    fx_billboard(start, 0x47, 0x60606020, 1, 0.9f, 0.4f, random);
    random = rand_angle();
    fx_billboard(start, 0x47, 0x80FFFFFF, 1, 0.25f, 0.4f, random);
    random = rand_angle();
    fx_billboard(end, 0x47, 0x60604020, 0, 0.75f, 0.0f, random);
    random = rand_angle();
    fx_billboard(end, 0x47, 0x80FFFFFF, 0, 0.5f, 0.0f, random);
}
/* localdecomp:end func_L07_003C9E88 */
