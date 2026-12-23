#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/render/ribbon_l07_draw.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3DCFF8;
extern V_3DCFF8 annihilation_camera_position;

/* localdecomp:start func_L07_003DCB60 */
typedef union { vu0_q q; f32 f[4]; } RopeRibbonVector;
typedef struct {
    RopeRibbonVector points[4];
    s32 colors[4];
    f32 uv[4][2];
    unsigned long alpha, texture, state, clamp;
} RopeRibbonPacket;

extern long fx_tex0(s32);
extern void ribbon_l07_quad_init(void *);
extern void vec_scale(f32 *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void fx_quad_draw(void *, s32, s32);

/* Draws a camera-facing ribbon through pointCount points as two layered strips, one in each
   color, fading out at the last segment. blend is the fixed alpha of the first strip; the
   second, width_ratio times as wide, uses a third of it. */
void ribbon_l07_draw(RopeRibbonVector *points, s32 pointCount, s32 blend, s32 primaryColor, s32 secondaryColor,
                       s32 unused, f32 width, f32 widthRatio)
{
    RopeRibbonVector matrix[4];
    RopeRibbonPacket primary;
    RopeRibbonPacket secondary;
    RopeRibbonVector primaryWidth, secondaryWidth;
    s32 i;
    f32 u, nextU;

    primary.texture = fx_tex0(0x2B);
    primary.state = 0xFF9000000260UL;
    primary.clamp = ((unsigned long)blend << 32) | 0x68;
    primary.colors[3] = primaryColor;
    primary.colors[2] = primaryColor;
    primary.colors[1] = primaryColor;
    primary.colors[0] = primaryColor;
    primary.alpha = 0;
    ribbon_l07_quad_init(&primary);
    primary.uv[0][0] = 0.0f;
    primary.uv[0][1] = 0.0f;
    primary.uv[1][0] = 0.0f;
    primary.uv[1][1] = 1.0f;
    primary.uv[2][0] = 1.0f;
    primary.uv[2][1] = 0.0f;
    primary.uv[3][0] = 1.0f;
    primary.uv[3][1] = 1.0f;
    secondary.texture = fx_tex0(0x2B);
    secondary.state = 0xFF9000000260UL;
    secondary.colors[3] = secondaryColor;
    secondary.colors[2] = secondaryColor;
    secondary.colors[1] = secondaryColor;
    secondary.colors[0] = secondaryColor;
    secondary.alpha = 0;
    secondary.clamp = ((unsigned long)(blend / 3) << 32) | 0x68;
    ribbon_l07_quad_init(&secondary);
    primaryWidth.q = 0;
    secondaryWidth.q = 0;
    secondary.uv[0][0] = 0.0f;
    secondary.uv[0][1] = 0.0f;
    secondary.uv[1][0] = 0.0f;
    secondary.uv[1][1] = 1.0f;
    secondary.uv[2][0] = 0.33f;
    secondary.uv[2][1] = 0.0f;
    secondary.uv[3][0] = 0.33f;
    secondary.uv[3][1] = 1.0f;
    primaryWidth.f[3] = 1.0f;
    secondaryWidth.f[3] = 1.0f;
    primaryWidth.f[2] = width;
    secondaryWidth.f[2] = width * widthRatio;
    vec_sub_ba(&matrix[0], points + 1, points);
    vec_set_length(&matrix[0], &matrix[0], 1.0f);
    vec_sub_ba(&matrix[1], &annihilation_camera_position, points);
    vec3_cross(&matrix[2], &matrix[1], &matrix[0]);
    vec_set_length(&matrix[2], &matrix[2], 1.0f);
    vec3_cross(&matrix[1], &matrix[0], &matrix[2]);
    primary.points[0].q = primaryWidth.q;
    matrix[3].q = points[0].q;
    vec_scale(primary.points[1].f, &primary.points[0], -1.0f);
    vec4_transform(&primary.points[0], &primary.points[0], &matrix[0]);
    vec4_transform(&primary.points[1], &primary.points[1], &matrix[0]);
    secondary.points[0].q = secondaryWidth.q;
    vec_scale(secondary.points[1].f, &secondary.points[0], -1.0f);
    vec4_transform(&secondary.points[0], &secondary.points[0], &matrix[0]);
    vec4_transform(&secondary.points[1], &secondary.points[1], &matrix[0]);

    for (i = 1; i < pointCount; i++) {
        primary.points[2].q = primaryWidth.q;
        vec_scale(primary.points[3].f, &primary.points[2], -1.0f);
        secondary.points[2].q = secondaryWidth.q;
        vec_scale(secondary.points[3].f, &secondary.points[2], -1.0f);
        vec_sub_ab(&matrix[0], points + i + 1, points + i);
        vec_set_length(&matrix[0], &matrix[0], 1.0f);
        vec_sub_ab(&matrix[1], &annihilation_camera_position, points + i);
        vec3_cross(&matrix[2], &matrix[1], &matrix[0]);
        vec_set_length(&matrix[2], &matrix[2], 1.0f);
        vec3_cross(&matrix[1], &matrix[0], &matrix[2]);
        matrix[3].q = points[i].q;
        vec4_transform(&primary.points[2], &primary.points[2], &matrix[0]);
        vec4_transform(&primary.points[3], &primary.points[3], &matrix[0]);
        vec4_transform(&secondary.points[2], &secondary.points[2], &matrix[0]);
        vec4_transform(&secondary.points[3], &secondary.points[3], &matrix[0]);
        if (i == pointCount - 1) {
            primary.colors[2] = 0;
            primary.colors[3] = 0;
            secondary.colors[2] = 0;
            secondary.colors[3] = 0;
        }
        primary.texture = fx_tex0(0x47);
        primary.clamp = ((unsigned long)blend << 32) | 0x68;
        primary.texture = fx_tex0(0x2B);
        fx_quad_draw(&primary, 0, 0);
        fx_quad_draw(&secondary, 0, 0);
        u = i * 0.33f;
        nextU = u + 0.33f;
        if (u >= 1.0f) {
            u -= 1.0f;
            nextU -= 1.0f;
        }
        secondary.uv[0][0] = u;
        secondary.uv[2][0] = nextU;
        secondary.uv[1][0] = u;
        secondary.uv[3][0] = nextU;
        primary.points[0].q = primary.points[2].q;
        primary.points[1].q = primary.points[3].q;
        secondary.points[0].q = secondary.points[2].q;
        secondary.points[1].q = secondary.points[3].q;
    }
}
/* localdecomp:end func_L07_003DCB60 */

/* localdecomp:start func_L07_003DCFF8 */
#include "vu0.h"
typedef struct { f32 u, v; } RopeSegmentUv;
typedef struct { V_3DCFF8 p[4]; s32 c[4]; RopeSegmentUv uv[4]; } RopeSegmentQuad;
__asm__(".extern D_L07_001DE958, 4");
__asm__(".extern D_L07_001DE948, 4");
__asm__(".extern D_L07_001DE94C, 4");
__asm__(".extern D_L07_001DE950, 4");
__asm__(".extern D_L07_001DE954, 4");
extern s32 rope_segment_texture_id;
extern s32 rope_segment_outer_color;
extern s32 rope_segment_inner_color;
extern f32 rope_segment_start_width;
extern f32 rope_segment_end_width;
extern void fx_quad_setup(void *, s32, s32, s32);

/* Returns the vector a minus b. */
static __inline__ V_3DCFF8 vsub_3DCFF8(V_3DCFF8 *a, V_3DCFF8 *b) {
    V_3DCFF8 result;
    vec_sub_ba(&result, a, b);
    return result;
}

/* Returns the sum of vectors a and b. */
static __inline__ V_3DCFF8 vadd_3DCFF8(V_3DCFF8 *a, V_3DCFF8 *b) {
    V_3DCFF8 result;
    vec_add_ba(&result, a, b);
    return result;
}

/* Draws one glowing segment from pa to pb as two camera-facing quads, one over the other at half
   the width, with the texture scrolled by the rope's pvars. */
void rope_segment_draw(void *rope, void *start, void *end) {
    V_3DCFF8 a = *(V_3DCFF8 *)start;
    V_3DCFF8 b = *(V_3DCFF8 *)end;
    RopeSegmentQuad q;
    char buf[32];
    V_3DCFF8 e;
    V_3DCFF8 f;
    V_3DCFF8 d;
    V_3DCFF8 *ap = &a;
    V_3DCFF8 *bp = &b;
    u8 *pvars = *(u8 **)((u8 *)rope + 0x68);
    s32 c;
    s32 i;

    fx_quad_setup(&q, rope_segment_texture_id, 1, 0x80);
    c = rope_segment_outer_color;
    q.c[3] = c;
    q.c[2] = c;
    q.c[1] = c;
    q.c[0] = c;
    q.uv[0].u = 0.0f;
    q.uv[0].v = 0.0f;
    q.uv[1].u = 0.0f;
    q.uv[1].v = 1.0f;
    q.uv[2].u = 1.0f;
    q.uv[2].v = 0.0f;
    q.uv[3].u = 1.0f;
    q.uv[3].v = 1.0f;
    for (i = 0; i < 4; i++) {
        q.uv[i].u -= *(f32 *)(pvars + 0x120);
        if (q.uv[i].u <= 7.0f) {
            q.uv[i].u += 7.0f;
        }
    }
    vec_sub_ba(&d, ap, bp);
    vec_set_length(&d, &d, 1.0f);
    vec_sub_ba(&e, ap, &annihilation_camera_position);
    vec_sub_ba(&f, bp, &annihilation_camera_position);
    vec3_cross(&e, &e, &d);
    vec_set_length(&e, &e, rope_segment_start_width);
    vec3_cross(&f, &f, &d);
    vec_set_length(&f, &f, rope_segment_end_width);
    {
        q.p[0] = vsub_3DCFF8(ap, &e);
    }
    {
        q.p[1] = vadd_3DCFF8(ap, &e);
    }
    {
        q.p[2] = vsub_3DCFF8(bp, &f);
    }
    {
        q.p[3] = vadd_3DCFF8(bp, &f);
    }
    fx_quad_draw(&q, 0, 0);

    fx_quad_setup(&q, 0xE, 1, 0x80);
    c = rope_segment_inner_color;
    q.c[3] = c;
    q.c[2] = c;
    q.c[1] = c;
    q.c[0] = c;
    q.uv[0].u = 0.0f;
    q.uv[0].v = 0.0f;
    q.uv[1].u = 0.0f;
    q.uv[1].v = 1.0f;
    q.uv[2].u = 1.0f;
    q.uv[2].v = 0.0f;
    q.uv[3].u = 1.0f;
    q.uv[3].v = 1.0f;
    for (i = 0; i < 4; i++) {
        q.uv[i].u -= *(f32 *)(pvars + 0x120);
        if (q.uv[i].u <= 7.0f) {
            q.uv[i].u += 7.0f;
        }
    }
    vec_sub_ba(&d, ap, bp);
    vec_set_length(&d, &d, 1.0f);
    vec_sub_ba(&e, ap, &annihilation_camera_position);
    vec_sub_ba(&f, bp, &annihilation_camera_position);
    vec3_cross(&e, &e, &d);
    vec_set_length(&e, &e, rope_segment_start_width * 0.5f);
    vec3_cross(&f, &f, &d);
    vec_set_length(&f, &f, rope_segment_end_width * 0.5f);
    {
        q.p[0] = vsub_3DCFF8(ap, &e);
    }
    {
        q.p[1] = vadd_3DCFF8(ap, &e);
    }
    {
        q.p[2] = vsub_3DCFF8(bp, &f);
    }
    {
        q.p[3] = vadd_3DCFF8(bp, &f);
    }
    fx_quad_draw(&q, 0, 0);
}
/* localdecomp:end func_L07_003DCFF8 */

/* localdecomp:start func_L07_003DD3C8 */
typedef struct O_3DD3C8 O_3DD3C8;
typedef struct {
    u8 pad0[8];
    u8 state;
    u8 pad9[0x17];
    u8 f20[0x30];
    u8 f50[0x10];
    O_3DD3C8 *child;
    f32 progress;
} SpinningTrapVars;

struct O_3DD3C8 {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x47];
    SpinningTrapVars *vars;
    u8 pad6C[0x84];
    f32 rot;
};

extern void spinning_trap_init();
extern s32 moby_state_entered(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void quat_multiply(void *, void *, void *);
extern void spinning_trap_hurt_hero();
extern void class_sounds_stop(s32, void *);
extern void moby_set_state(void *, s32, s32);
extern f32 cosine_ease(f32, f32, f32);
extern void moby_update_bounds(void *);

/* Update for a spinning version of the flip-over floor trap. It flips between hidden and live as
   the pvars byte at 8 requests, and while live turns its joint and damages a hero on it. */
void spinning_trap_update(void *moby_ptr)
{
    O_3DD3C8 *moby = moby_ptr;
    SpinningTrapVars *pvars;
    f32 angle;

    spinning_trap_init(moby);
    pvars = moby->vars;
    switch (moby->state) {
    case 0:
        break;
    case 1:
        if (pvars->state == 2) moby_set_state(moby, 4, -1);
        break;
    case 2:
        if (moby_state_entered(moby)) moby_play_sound(1, 4, moby);
        quat_multiply(pvars->f20, pvars->f20, pvars->f50);
        spinning_trap_hurt_hero(moby);
        if (pvars->state == 1) {
            class_sounds_stop(1, moby);
            moby_set_state(moby, 5, -1);
        }
        break;
    case 3:
        break;
    case 4:
        if (moby_state_entered(moby)) moby_play_sound(0, 4, moby);
        pvars->progress += 0.012f;
        if (pvars->progress >= 1.0f) {
            pvars->progress = 1.0f;
            class_sounds_stop(0, moby);
            moby_set_state(moby, 2, -1);
        }
        angle = cosine_ease(3.1415927f, 0.0f, pvars->progress);
        moby->rot = angle;
        pvars->child->rot = angle;
        moby_update_bounds(pvars->child);
        break;
    case 5:
        if (moby_state_entered(moby)) moby_play_sound(0, 4, moby);
        pvars->progress -= 0.012f;
        if (pvars->progress <= 0.0f) {
            pvars->progress = 0.0f;
            class_sounds_stop(0, moby);
            moby_set_state(moby, 1, -1);
        }
        angle = cosine_ease(3.1415927f, 0.0f, pvars->progress);
        moby->rot = angle;
        pvars->child->rot = angle;
        moby_update_bounds(pvars->child);
        break;
    }
}
/* localdecomp:end func_L07_003DD3C8 */

/* localdecomp:start func_L07_003DD5D8 */
#include "vu0.h"
typedef struct {
    u8 pad[0x24];
    f32 scale;
} SpinningTrapClass;

typedef struct SpinningTrapMoby {
    u8 p0[0x10];
    vu0_q pos;
    u8 state;
    u8 p21[3];
    SpinningTrapClass *cls;
    u8 p28[4];
    f32 scale;
    u8 b30, b31;
    u16 h32;
    u8 p34[4];
    unsigned long flags38;
    u8 p40[0x28];
    void *vars;
    u8 p6C[0x84];
    vu0_q rot;
} SpinningTrapMoby;

typedef struct {
    void *f0;
    void (*cb)(void *);
    u8 p8[8];
    u8 f10[0x40];
    u8 f50[0x10];
    SpinningTrapMoby *child;
} Vars_3DD5D8;

extern SpinningTrapMoby *moby_spawn(s32, s32);
extern void moby_update_bounds(void *);
extern void quat_from_axis_rotation(void *, s32, f32);
extern void fill_words(void *, s32, s32);
extern void joint_layer_hook(void *, s32, void *);
extern void spinning_trap_reset();

/* On the first frame spawns the trap's second half (class 0x1D2D), sets up the spinning joint
   and resets the trap. */
void spinning_trap_init(SpinningTrapMoby *moby)
{
    Vars_3DD5D8 *pvars;
    SpinningTrapMoby *child;

    if (moby->state != 0) return;
    pvars = moby->vars;
    child = moby_spawn(0x1D2D, 0x80);
    if (child) {
        child->b31 = 1;
        child->h32 = moby->h32;
        child->b30 = moby->b30;
        child->flags38 = moby->flags38;
        child->scale = child->cls->scale * 1.1f;
        child->pos = moby->pos;
        child->rot = moby->rot;
        moby_update_bounds(child);
    }
    pvars->child = child;
    quat_from_axis_rotation(pvars->f50, 2, -0.1466076672f);
    fill_words(pvars->f10, 0, 0x40);
    joint_layer_hook(moby, 0, pvars->f10);
    pvars->cb = spinning_trap_reset;
    spinning_trap_reset(moby);
}
/* localdecomp:end func_L07_003DD5D8 */

/* localdecomp:start func_L07_003DD6D8 */
typedef struct {
    u8 pad_0[8];
    u8 x8;              /* 0x8 */
    u8 pad_9[0x60 - 0x9];
    void *x60;          /* 0x60 */
    f32 x64;            /* 0x64 */
} S_3DD6D8_OBJ;

typedef struct {
    u8 pad_0[0x68];
    S_3DD6D8_OBJ *obj;  /* 0x68 */
    u8 pad_6C[0xF0 - 0x6C];
    f32 xF0;            /* 0xF0 */
} S_3DD6D8;

typedef struct {
    u8 pad_0[0xF0];
    f32 xF0;            /* 0xF0 */
} S_3DD6D8_XF0;

extern f32 cosine_ease(f32, f32, f32);
extern void moby_update_bounds(void *);
extern void moby_set_state(void *, s32, s32);

/* Resets the trap: flip progress 0 (angle pi on both halves), requested stage 1 and state 1. */
void spinning_trap_reset(S_3DD6D8 *moby)
{
    S_3DD6D8_OBJ *pvars = moby->obj;
    f32 angle;

    pvars->x64 = 0;
    angle = cosine_ease(3.1415927f, pvars->x64, pvars->x64);
    moby->xF0 = angle;
    ((S_3DD6D8_XF0 *)pvars->x60)->xF0 = angle;
    moby_update_bounds(pvars->x60);
    pvars->x8 = 1;
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L07_003DD6D8 */

/* localdecomp:start func_L07_003DD750 */
/* Vec4f, declared locally: the owning source file includes only common.h. */
typedef struct {
    f32 x, y, z, w;
} V4_3DD750;

typedef struct {
    u8 pad_0[0x10];
    V4_3DD750 v10;      /* 0x10 */
} S_3DD750;

typedef struct {
    u8 pad_0[0x80];
    V4_3DD750 pos;      /* 0x80 */
    u8 pad_90[0x25C0 - 0x90];
    void *moby;         /* 0x25C0 */
} S_3DD750_HERO;

extern S_3DD750_HERO hero;
extern s32 level_current;
extern u8 annihilation_alt_scale_flag[];
extern f32 spinning_trap_alt_damage;
extern f32 challenge_damage_by_level[];
extern u8 zero_vector[8];

extern f32 dist2_xy(void *a, void *b);
extern s32 challenge_mode_active(void);
extern void damage_queue_add(void *a, void *b, s32 c, void *d, void *e, f32 f);

/* Damages the hero when within 2 units of the trap horizontally and less than 0.5 from its
   height; in challenge mode the amount depends on the level. */
void spinning_trap_hurt_hero(S_3DD750 *moby)
{
    S_3DD750_HERO *ratchet = &hero;

    if (fabsf(moby->v10.z - ratchet->pos.z) < 0.5f) {
        if (dist2_xy(&moby->v10, &ratchet->pos) <= 4.0f) {
            f32 damage;
            if (challenge_mode_active()) {
                s32 level = level_current;
                if (level == 7 && annihilation_alt_scale_flag[0] != 0) damage = spinning_trap_alt_damage;
                else damage = challenge_damage_by_level[level];
            } else {
                damage = 1.0f;
            }
            damage_queue_add(ratchet->moby, moby, 1, zero_vector,
                          zero_vector, damage);
        }
    }
}
/* localdecomp:end func_L07_003DD750 */

/* localdecomp:start func_L07_003DD838 */
extern f32 selector_wheel_spin_speed;
extern f32 selector_wheel_pulse_speed;
extern void *kerwan_boss_joint_damping;
extern s32 selector_wheel_pulse_color;
extern u8 *annihilation_moby_base;
__asm__(".extern D_L07_001DE960, 4");
__asm__(".extern D_L07_001DE970, 4");
__asm__(".extern D_001DE968_sda, 4");
__asm__(".extern D_L07_001DE96C, 4");
__asm__(".extern D_L07_001DF41C, 16");
/* Update for a selector wheel, probably part of a puzzle or game. Once triggered it spins to the
   angle set for it, sets a flag on one of two linked mobys and then pulses its color. */
void selector_wheel_update(u8 *moby) {
    extern void moby_set_state(void *, s32, s32);
    extern s32 moby_state_entered(void *);
    extern void class_sound_play(s32, s32, void *, s32);
    extern void class_sounds_stop(s32, void *);
    extern f32 cosine_ease(f32, f32, f32);
    extern f32 angle_wrap_front(f32);
    extern void *colour_lerp(void *, s32, f32);
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        *(void **)(moby + 0x78) = kerwan_boss_joint_damping;
        *(u16 *)(moby + 0x34) |= 0x10;
        moby_set_state(moby, 1, -1);
    }
    switch (moby[0x20]) {
    case 2:
        if (moby[0xBE] & 4) moby_set_state(moby, 3, -1);
        break;
    case 3:
        if (moby_state_entered(moby)) class_sound_play(0, 0x114, moby, 0x1D6B);
        *(f32 *)(pvars + 0x10) += selector_wheel_spin_speed * 1.2f;
        if (*(f32 *)(pvars + 0x10) >= 1.0f) {
            *(f32 *)(pvars + 0x10) = 1.0f;
            class_sounds_stop(0, moby);
            moby_set_state(moby, 4, -1);
        }
        *(f32 *)(moby + 0xF0) = angle_wrap_front(cosine_ease(0.0f, *(f32 *)(pvars + 0x18), *(f32 *)(pvars + 0x10)));
        break;
    case 4: {
        s32 unused_index;
        u8 *linked_moby;
        linked_moby = annihilation_moby_base + ((*(u8 *)((s32)pvars + pvars[0x1C] + 8) == 1 ? *(s32 *)pvars : *(s32 *)(pvars + 4)) << 8);
        linked_moby[0xBE] |= 4;
        *(f32 *)(pvars + 0x14) = 0.0f;
        moby_set_state(moby, 5, -1);
        break;
    }
    case 1:
        break;
    case 5: {
        f32 phase;
        *(f32 *)(pvars + 0x14) += selector_wheel_pulse_speed * 1.2f;
        if (*(f32 *)(pvars + 0x14) >= 2.0f) *(f32 *)(pvars + 0x14) -= 2.0f;
        if (*(f32 *)(pvars + 0x14) > 1.0f) phase = 2.0f - *(f32 *)(pvars + 0x14);
        else phase = *(f32 *)(pvars + 0x14);
        *(void **)(moby + 0x78) = colour_lerp(kerwan_boss_joint_damping, selector_wheel_pulse_color, phase);
        break;
    }
    }
}
/* localdecomp:end func_L07_003DD838 */

/* localdecomp:start func_L07_003DDA38 */
typedef struct {
    u8 pad_0[0x68];
    u8 *obj;            /* 0x68 */
    u8 pad_6C[0x78 - 0x6C];
    void *x78;          /* 0x78 */
    u8 pad_7C[0xF0 - 0x7C];
    s32 xF0;            /* 0xF0 */
} SelectorWheelMoby;

typedef struct {
    s32 x0;             /* 0x0 */
    s32 x4;             /* 0x4 */
    u8 x8[0x8];         /* 0x8 */
    s32 x10;            /* 0x10 */
    u8 pad_14[4];
    f32 x18;            /* 0x18 */
    u8 x1C;             /* 0x1C */
} SelectorWheelVars;

extern u8 *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");
extern s32 kerwan_boss_joint_gain;
__asm__(".extern D_001DE964_sda, 4");
extern void *kerwan_boss_joint_damping;
__asm__(".extern D_001DE968_sda, 4");

extern void class_sounds_stop(s32, void *);
extern void extending_platform_reset(u8 *);
extern void moby_set_state(void *, s32, s32);

/* Restarts the selector wheel on entry arg1: clears both linked mobys and picks a target angle
   of whole turns plus 240 degrees for value 1 or 120 for value 2. Values other than 1 and 2
   leave it in state 1. */
void selector_wheel_start(void *moby, u8 entry)
{
    SelectorWheelMoby *wheel = moby;
    SelectorWheelVars *pvars = (SelectorWheelVars *)wheel->obj;
    s32 value;

    pvars->x1C = entry;
    pvars->x10 = 0;
    wheel->x78 = kerwan_boss_joint_damping;
    wheel->xF0 = 0;
    class_sounds_stop(0, moby);
    extending_platform_reset(annihilation_moby_base + (pvars->x0 << 8));
    extending_platform_reset(annihilation_moby_base + (pvars->x4 << 8));
    pvars->x18 = (f32)kerwan_boss_joint_gain * 3.1415927f * 2.0f;
    value = pvars->x8[entry];
    if (value == 1) {
        pvars->x18 = pvars->x18 + 4.1887903f;
        moby_set_state(moby, 2, -1);
    } else if (value == 2) {
        pvars->x18 = pvars->x18 + 2.0943952f;
        moby_set_state(moby, 2, -1);
    } else {
        moby_set_state(moby, 1, -1);
    }
}
/* localdecomp:end func_L07_003DDA38 */
