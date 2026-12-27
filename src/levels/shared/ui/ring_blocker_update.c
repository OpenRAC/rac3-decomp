#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/ring_blocker_update.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"
#include "structs/shared_ui_records.h"
#include "vu0.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L03_003B68D8 */
typedef struct {
    vu0_v4 end;
    vu0_v4 start;
    f32 speed;
    f32 progress;
    s32 ring;
    u8 pad2C[4];
    s32 joint;
    u8 pad34[0x48 - 0x34];
    f32 sink;
} RingBlockerVars;

extern void moby_point_position(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec3_dot(void *, void *);
extern void matrix_to_angles(void *, void *);
extern f32 angle_add(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void ring_blocker_move(struct Moby *);
extern void ring_blocker_draw(struct Moby *);
extern void ring_game_add_hit(struct Moby *);
extern void moby_set_state(void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern s32 moby_state_entered(void *);
extern void moby_remove(void *);
__asm__(".extern D_L03_001DEA3C, 4");
extern s32 ring_blocker_lane_axis_index;
__asm__(".extern D_L03_001DEA40, 4");
extern s32 ring_blocker_ring_axis_index;
__asm__(".extern D_L03_001DEA44, 4");
extern s32 ring_blocker_side_axis_index;
__asm__(".extern D_L03_001DEA48, 4");
extern f32 ring_blocker_lane_axis_scale;
__asm__(".extern D_L03_001DEA4C, 4");
extern f32 ring_blocker_ring_axis_scale;
__asm__(".extern D_L03_001DEA50, 4");
extern f32 ring_blocker_side_axis_scale;
__asm__(".extern D_L03_001DEA54, 4");
extern f32 ring_blocker_rise_depth;
__asm__(".extern D_L03_001DEA58, 4");
extern s32 ring_blocker_rise_frames;
__asm__(".extern D_L03_001DEA5C, 4");
extern f32 ring_blocker_rise_step;
__asm__(".extern D_L03_001DEA60, 4");
extern f32 ring_blocker_sink_step;

/* Update of a ring blocker (class 0x1C06): rises into its lane, travels along it oriented to the
   ring, then sinks and is removed at the end. */
void ring_blocker_update(struct Moby *moby) {
    struct RingBlockerVars *vars;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 t;
    vu0_v4 basis[3];
    struct Moby *p;

    vars = moby->pvar;
    switch (moby->state) {
    /* Rising. */
    case 5:
        ring_blocker_move(moby);
        a = moby->matrix[2];
        vec_set_length(&a, &a, -ring_blocker_rise_depth);
        vec_add_ba(&moby->position, &a, &moby->position);
        b = moby->matrix[2];
        vars->sink += ring_blocker_rise_step;
        vec_set_length(&b, &b, vars->sink);
        vec_add_ba(&moby->position, &b, &moby->position);
        if (moby->state_time >= ring_blocker_rise_frames) {
            vars->sink = 0.0f;
            moby_set_state(moby, 0, -1);
        }
        draw_callback2_add(ring_blocker_draw, moby);
        break;
    case 0:
        moby_point_position(vars->ring, vars->joint, &vars->unk_10);
        moby_point_position(vars->ring, vars->joint + 0x20, vars);
        vars->progress += vars->unk_20;
        moby_point_position(vars->ring, 0x40, &t);
        vec_sub_ab(&b, &t, &vars->unk_10);
        vec_set_length(&b, &b, ring_blocker_ring_axis_scale);
        vec_sub_ab(&a, vars, &vars->unk_10);
        vec_set_length(&c, &a, ring_blocker_lane_axis_scale);
        vec_set_length(&a, &a, vars->progress);
        vec_add_ba(&moby->position, &vars->unk_10, &a);
        vec3_cross(&d, &b, &c);
        vec_set_length(&d, &d, ring_blocker_side_axis_scale);
        vec3_dot(&b, &c);
        vec3_dot(&c, &d);
        vec3_dot(&d, &b);
        *(vu0_q *)&basis[ring_blocker_lane_axis_index] = *(vu0_q *)&c;
        *(vu0_q *)&basis[ring_blocker_ring_axis_index] = *(vu0_q *)&b;
        *(vu0_q *)&basis[ring_blocker_side_axis_index] = *(vu0_q *)&d;
        matrix_to_angles(basis, &moby->rotation);
        moby->rotation.x = angle_add(moby->rotation.x, 1.5707964f);
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        if (vec_distance_xy(&moby->position, vars) <= vars->unk_20 * 0.88f) {
            moby_set_state(moby, 6, -1);
        }
        moby->hit = 0xFF;
        draw_callback2_add(ring_blocker_draw, moby);
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            moby->collision = 0;
        }
        draw_callback2_add(ring_blocker_draw, moby);
        break;
    case 4:
        moby->in_view = 1;
        moby->mode_flags &= 0xFFFE;
        moby_set_state(moby, 0, -1);
        break;
    case 2:
        p = moby->parent;
        if (p != 0 && p->oclass == 0x1AE0) {
            ring_game_add_hit(p);
        }
        moby_remove(moby);
        return;
    case 6:
        ring_blocker_move(moby);
        a = moby->matrix[2];
        vars->sink -= ring_blocker_sink_step;
        vec_set_length(&a, &a, vars->sink);
        vec_add_ba(&moby->position, &a, vars);
        if (moby->state_time >= ring_blocker_rise_frames) {
            vars->sink = 0.0f;
            moby_remove(moby);
            return;
        }
        draw_callback2_add(ring_blocker_draw, moby);
        break;
    }
    moby->state_time += 1;
}
/* localdecomp:end func_L03_003B68D8 */

/* localdecomp:start func_L03_003B6CB8 */
#include "vu0.h"


typedef struct {
    struct Moby *owner;
} RingBlockerOwnerVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    f32 unk_20;
    s32 unk_24;
    struct Moby *owner;
    u8 pad2C[4];
    s32 joint;
    s32 unk_34;
    f32 unk_38;
    f32 unk_3C;
    u8 pad40[4];
    f32 rotation_x;
    s32 unk_48;
} RingBlockerSpawnVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xF];
    u8 update_dist;
    u8 in_view;
    s16 draw_dist;
    u8 pad34[0x68 - 0x34];
    void *vars;
    u8 pad6C[0x96 - 0x6C];
    s16 state_time;
    u8 pad98[0xB8 - 0x98];
    void *owner;
} RingBlockerSpawnMoby;

extern struct Moby *moby_spawn(s32, s32);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void ring_blocker_particle_update_003B6CB8(void);
extern s32 D_L03_001E1DE8_003B6CB8;
__asm__(".extern D_L03_001DEA68_003B6CB8, 4");
extern f32 ring_blocker_pulse_start_size_003B6CB8;
__asm__(".extern D_L03_001DEA64_003B6CB8, 4");
extern f32 ring_blocker_pulse_target_size_003B6CB8;
__asm__(".extern D_L03_001DEA38_003B6CB8, 4");
extern s32 D_L03_001DEA38_003B6CB8;

/* Spawns a ring blocker (class 0x1C06) on a lane with the given speed, starting in the rising
   state, and creates the shared particle emitter on first use. */
RingBlockerSpawnMoby *ring_blocker_spawn(struct Moby *owner, s32 joint, f32 speed)
{
    struct Moby *blocker = moby_spawn(0x1C06, 0x80);
    if (blocker != 0) {
        RingBlockerSpawnVars *vars;
        RingBlockerOwnerVars *owner_vars;
        blocker->update_dist = 0xFF;
        blocker->in_view = 1;
        blocker->state = 5;
        vars = blocker->pvar;
        blocker->draw_dist = 0x40;
        blocker->parent = owner;
        blocker->state_time = 0;
        vars->unk_20 = speed * 0.020000001f;
        vars->unk_38 = ring_blocker_pulse_start_size_003B6CB8;
        vars->unk_3C = ring_blocker_pulse_target_size_003B6CB8;
        vars->unk_24 = 0;
        vars->joint = joint;
        vars->unk_34 = 0;
        vars->unk_48 = 0;
        owner_vars = owner->pvar;
        moby_point_position((s32)owner_vars->owner, joint, &vars->pos);
        moby_point_position((s32)owner_vars->owner, joint + 0x20, vars);
        vars->rotation_x = owner_vars->owner->rotation.x;
        vars->owner = owner_vars->owner;
        *(vu0_q *)&blocker->position = vars->pos;
    }
    if (D_L03_001DEA38_003B6CB8 == 0) {
        D_L03_001DEA38_003B6CB8 = 1;
        particle_emitter_init((u8 *)&D_L03_001E1DE8_003B6CB8, 0x19, 0x11, 2.1f, 0, ring_blocker_particle_update_003B6CB8);
    }
    return blocker;
}
/* localdecomp:end func_L03_003B6CB8 */

/* localdecomp:start func_L03_003B6DF8 */
typedef struct MobyTexturedQuad {
    vu0_v4 v[4];
    s32 c[4];
    f32 z0;
    f32 z1;
    f32 z2;
    f32 g0;
    f32 g1;
    f32 z3;
    f32 g2;
    f32 g3;
    u8 pad70[0x20];
} MobyTexturedQuad;
extern void fx_quad_setup(void *, s32, s32, s32);
extern void matrix_multiply(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void fx_quad_draw(void *, s32, s32);
extern vu0_v4 moby_quad_corners[];
__asm__(".extern D_L03_001DEA70, 4");
extern f32 moby_quad_set_back;

/* Draws a textured square of the given size in the moby's frame, set back along one axis,
   shifted along another and rolled by an angle. */
void moby_draw_quad(struct Moby *moby, s32 texture, s32 color, s32 a3, f32 size, f32 offset, f32 roll) {
    MobyTexturedQuad quad;
    vu0_v4 frame[4];
    vu0_v4 set_back;
    vu0_v4 tmp;
    vu0_v4 roll_matrix[3];
    s32 i;

    fx_quad_setup(&quad, texture, a3, 0x80);
    quad.c[3] = color;
    quad.c[2] = color;
    quad.c[1] = color;
    quad.c[0] = color;
    quad.z0 = 0.0f;
    quad.z1 = 0.0f;
    quad.z2 = 0.0f;
    quad.g0 = 1.0f;
    quad.g1 = 1.0f;
    quad.z3 = 0.0f;
    quad.g2 = 1.0f;
    quad.g3 = 1.0f;
    frame[3] = moby->position;
    frame[0] = moby->matrix[1];
    frame[1] = moby->matrix[0];
    frame[2] = moby->matrix[2];
    set_back = moby->matrix[2];
    vec_set_length(&set_back, &set_back, moby_quad_set_back);
    vec_add_ab(&frame[3], &set_back, &frame[3]);
    if (roll != 0.0f) {
        *(vu0_q *)&tmp = 0;
        tmp.x = roll;
        mat3_from_euler_vu0(roll_matrix, &tmp);
        matrix_multiply(frame, frame, roll_matrix);
    }
    vec_scale(&tmp, frame, offset);
    vec_add_ab(&frame[3], &frame[3], &tmp);
    for (i = 0; i < 4; i++) {
        vec_scale(&quad.v[i], &moby_quad_corners[i], size);
        vec4_transform(&quad.v[i], &quad.v[i], frame);
    }
    fx_quad_draw(&quad, 0, 1);
}
/* localdecomp:end func_L03_003B6DF8 */

/* localdecomp:start func_L03_003B6F98 */
extern f32 approach_float(void *, f32, f32);
extern void moby_draw_quad(struct Moby *, s32, s32, s32, f32, f32, f32);
__asm__(".extern D_L03_001DEA6C, 4");
extern f32 ring_blocker_pulse_rate;
__asm__(".extern D_L03_001DEA64, 4");
extern f32 ring_blocker_pulse_target_size;
__asm__(".extern D_L03_001DEA68, 4");
extern f32 ring_blocker_pulse_start_size;
__asm__(".extern D_L03_001DEA74, 4");
extern u32 ring_blocker_forward_colour;
__asm__(".extern D_L03_001DEA78, 4");
extern u32 ring_blocker_reverse_colour;
__asm__(".extern D_L03_001DEA7C, 4");
extern s32 ring_blocker_forward_texture;
__asm__(".extern D_L03_001DEA80, 4");
extern s32 ring_blocker_reverse_texture;
__asm__(".extern D_L03_001DEA84, 4");
extern f32 ring_blocker_quad_shift;

/* Draw callback of a ring blocker: two counter-rolling quads whose size pulses, fading out while
   the blocker sinks (state 6). */
void ring_blocker_draw(struct Moby *moby_ptr) {
    struct Moby *moby = moby_ptr;
    RingBlockerDrawVarsUs *vars;
    f32 roll;
    u32 color_a;
    u32 color_b;
    s32 alpha;
    u32 r;
    u32 g;
    u32 blue;

    vars = moby->pvar;
    if (approach_float(&vars->size, vars->target, ring_blocker_pulse_rate) == 0.0f) {
        if (vars->target == ring_blocker_pulse_target_size) {
            vars->target = ring_blocker_pulse_start_size;
        } else {
            vars->target = ring_blocker_pulse_target_size;
        }
    }
    roll = angle_add(0.0f, vars->unk_34 * 0.017453292f);
    if (moby->state == 6) {
        color_a = ring_blocker_forward_colour;
        color_b = ring_blocker_reverse_colour;
        r = color_a & 0xFF;
        g = (color_a >> 8) & 0xFF;
        blue = (color_a >> 16) & 0xFF;
        alpha = color_a >> 24;
        alpha -= moby->state_time * 5;
        if (alpha < 0) {
            alpha = 0;
        }
        color_a = (alpha << 24) | (blue << 16) | (g << 8) | r;
        r = color_b & 0xFF;
        g = (color_b >> 8) & 0xFF;
        blue = (color_b >> 16) & 0xFF;
        alpha = color_b >> 24;
        alpha -= moby->state_time * 5;
        if (alpha < 0) {
            alpha = 0;
        }
        color_b = (alpha << 24) | (blue << 16) | (g << 8) | r;
        moby_draw_quad(moby, ring_blocker_reverse_texture, color_b, 1, vars->size, ring_blocker_quad_shift, -roll);
        moby_draw_quad(moby, ring_blocker_forward_texture, color_a, 1, vars->size, ring_blocker_quad_shift, roll);
    } else {
        moby_draw_quad(moby, ring_blocker_reverse_texture, ring_blocker_reverse_colour, 1, vars->size, ring_blocker_quad_shift, -roll);
        moby_draw_quad(moby, ring_blocker_forward_texture, ring_blocker_forward_colour, 1, vars->size, ring_blocker_quad_shift, roll);
    }
    vars->unk_34 = vars->unk_34 + 1.0f;
    if (vars->unk_34 > 359.0f) {
        vars->unk_34 = 0.0f;
    } else if (vars->unk_34 < 0.0f) {
        vars->unk_34 = 359.0f;
    }
}
/* localdecomp:end func_L03_003B6F98 */

/* localdecomp:start func_L03_003B7190 */
extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 progress_ease_in(s32, s32, f32);
extern f32 lerp(f32, f32, f32);

/* Particle update for a ring blocker's sparks: places a new particle near the blocker, then each
   frame fades it and moves it along with the blocker. */
void ring_blocker_particle_update(struct RingBlockerParticleRecord *particle, struct RingBlockerParticleSource *source) {
    struct Moby *moby;
    s32 n;
    f32 zero;
    f32 angle;
    f32 radius;
    u16 e;
    f32 lo;
    f32 hi;

    if (source == 0) {
        return;
    }
    moby = source->moby;
    n = source->unk_04;
    if (moby == 0 || n == 0) {
        return;
    }
    if ((u8)(moby->state + 2) < 2) {
        particle->unk_0A = 0;
        return;
    }
    if (source->unk_0A & 1) {
        zero = 0.0f;
        angle = angle_wrap_front(rand_range(zero, 6.2831855f));
        radius = rand_range(0.25f, 0.6f);
        *(vu0_q *)&particle->unk_10 = *(vu0_q *)&moby->position;
        particle->unk_10.x += radius * fast_cos(angle);
        particle->unk_10.y += radius * fast_cos(angle);
        particle->unk_10.z += radius * fast_sin(angle);
        source->position_x = moby->position.x;
        source->position_y = moby->position.y;
        source->position_z = moby->position.z;
        particle->unk_04 = 0x88880220;
        particle->unk_04 = ((s32)((f32)particle->unk_0A * 128.0f / (f32)source->total) << 24) | 0x880220;
        e = source->unk_0E;
        lo = (f32)(e & 0xFF);
        hi = lo + (f32)source->total * (f32)(e >> 8) * 0.00390625f;
        particle->unk_08 = (s32)lerp(lo, hi, progress_ease_in(particle->unk_0A, source->total, zero));
        particle->unk_0C = 210000.0f;
    }
    particle->unk_04 = (particle->unk_04 & 0xFFFFFF) | ((s32)((f32)particle->unk_0A * 128.0f / (f32)source->total) << 24);
    particle->unk_10.x += moby->position.x - source->position_x;
    source->position_x = moby->position.x;
    particle->unk_10.y += moby->position.y - source->position_y;
    source->position_y = moby->position.y;
    particle->unk_10.z += moby->position.z - source->position_z;
    source->position_z = moby->position.z;
}
/* localdecomp:end func_L03_003B7190 */

/* localdecomp:start func_L03_003B7458 */
__asm__(".extern D_L03_001DEA3C, 4");
__asm__(".extern D_L03_001DEA40, 4");
__asm__(".extern D_L03_001DEA44, 4");
__asm__(".extern D_L03_001DEA48, 4");
__asm__(".extern D_L03_001DEA4C, 4");
__asm__(".extern D_L03_001DEA50, 4");

/* Advances a ring blocker along its lane and orients it to the ring, using the joints it travels
   between. */
void ring_blocker_move(struct Moby *moby) {
    struct RingBlockerVars *vars;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 t;
    vu0_v4 basis[3];

    vars = moby->pvar;
    moby_point_position(vars->ring, vars->joint, &vars->unk_10);
    moby_point_position(vars->ring, vars->joint + 0x20, vars);
    vars->progress += vars->unk_20;
    moby_point_position(vars->ring, 0x40, &t);
    vec_sub_ab(&b, &t, &vars->unk_10);
    vec_set_length(&b, &b, ring_blocker_ring_axis_scale);
    vec_sub_ab(&a, vars, &vars->unk_10);
    vec_set_length(&c, &a, ring_blocker_lane_axis_scale);
    vec_set_length(&a, &a, vars->progress);
    vec_add_ba(&moby->position, &vars->unk_10, &a);
    vec3_cross(&d, &b, &c);
    vec_set_length(&d, &d, ring_blocker_side_axis_scale);
    vec3_dot(&b, &c);
    vec3_dot(&c, &d);
    vec3_dot(&d, &b);
    *(vu0_q *)&basis[ring_blocker_lane_axis_index] = *(vu0_q *)&c;
    *(vu0_q *)&basis[ring_blocker_ring_axis_index] = *(vu0_q *)&b;
    *(vu0_q *)&basis[ring_blocker_side_axis_index] = *(vu0_q *)&d;
    matrix_to_angles(basis, &moby->rotation);
    moby->rotation.x = angle_add(moby->rotation.x, 1.5707964f);
    mat3_from_euler_vu0(moby->matrix, &moby->rotation);
}
/* localdecomp:end func_L03_003B7458 */
