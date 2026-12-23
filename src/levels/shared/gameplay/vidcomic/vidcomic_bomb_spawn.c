#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_bomb_spawn.h"
#include "vu0.h"

typedef struct {
    u8 pad0[3];
    u8 b3;
    s32 w4;
    u8 pad8[2];
    s16 hA;
    s32 wC;
    vu0_v4 v10;
    vu0_v4 v20;
} VidcomicBombSegmentParticle;
typedef struct {
    u8 *moby;
    s32 w4;
    u8 b8;
    u8 b9;
    u8 bA;
    u8 padB;
    f32 fC;
} VidcomicBombParticleData;

/* localdecomp:start func_L30_0034F1A8 */
#include "vu0.h"
typedef int u128_34F1A8 __attribute__((mode(TI)));
typedef struct { f32 vel_x; u8 pad4[4]; f32 vel_z; u8 padC[4]; s32 bounces; f32 aim_angle; s32 fuse; f32 x1C; } VidcomicBombVars;
typedef struct { u8 pad[0x10]; u128_34F1A8 pos; u8 pad20[0x10]; u8 x30; u8 pad31[0x34 - 0x31]; u16 x34; u8 pad36[0x68 - 0x36]; VidcomicBombVars *x68; u8 pad6C[0x98 - 0x6C]; s32 x98; } VidcomicBomb;
__asm__(".extern D_L30_001DD5FC, 4");
__asm__(".extern D_L30_001DD608, 4");
__asm__(".extern D_L30_001DD614, 4");
__asm__(".extern D_L30_001DD618, 4");
extern f32 vidcomic_bomb_bounce_restitution;
extern s32 vidcomic_bomb_fuse_frames;
extern f32 vidcomic_bomb_throw_speed;
extern f32 vidcomic_bomb_throw_lift;
extern u128_34F1A8 crawler_coll_hit_point;
extern void *moby_spawn(s32, s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 vidcomic_moby_behind_wall(VidcomicBomb *);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_set_state(void *, s32, s32);

/* Spawns a vid-comic bomb (class 0x1678) lobbed at the given angle. If a wall lies between it
   and the hero's side it starts at the hit point with one bounce already used and its x speed
   reversed. */
VidcomicBomb *vidcomic_bomb_spawn(u128_34F1A8 *pos, f32 angle) {
    VidcomicBomb *moby = moby_spawn(0x1678, 0x80);
    VidcomicBombVars *pvars;

    if (moby == 0) {
        return 0;
    }
    moby->pos = *pos;
    moby->x30 = 255;
    pvars = moby->x68;
    qzero(pvars);
    pvars->vel_x = fast_cos(angle) * vidcomic_bomb_throw_speed;
    pvars->vel_z = (fast_sin(angle) + vidcomic_bomb_throw_lift) * vidcomic_bomb_throw_speed;
    pvars->bounces = 0;
    pvars->aim_angle = angle;
    pvars->fuse = vidcomic_bomb_fuse_frames;
    pvars->x1C = angle;
    if (vidcomic_moby_behind_wall(moby) != 0) {
        moby->pos = crawler_coll_hit_point;
        pvars->bounces++;
        moby_play_sound(0, 0, moby);
        pvars->vel_x *= -vidcomic_bomb_bounce_restitution;
    }
    moby->x98 = 0;
    moby->x34 = (moby->x34 | 0x41) & ~0x1000;
    moby_sounds_stop(moby, 1);
    moby_set_state(moby, 0, -1);
    return moby;
}
/* localdecomp:end func_L30_0034F1A8 */

/* localdecomp:start func_L30_0034F2D8 */
__asm__(".extern D_L30_001DD5F8, 4");
__asm__(".extern D_L30_001DD720, 4");
__asm__(".extern D_L30_001DD724, 4");
__asm__(".extern D_L30_001DD728, 4");
extern f32 vidcomic_bomb_gravity;
extern f32 vidcomic_bomb_steer_max_accel_class_1c83;
extern f32 vidcomic_bomb_steer_max_accel_class_1974;
extern f32 vidcomic_bomb_steer_max_accel;
extern void vec_split_along(void *, void *, void *, void *);
extern f32 vec_length(void *);
extern f32 vec3_dot(void *, void *);
extern s32 quadratic_solve(f32 *, f32 *, f32, f32, f32);
extern void vec_scale(void *, void *, f32);
static __inline__ f32 shalf_0034F2D8(void *a, void *b) {
    f32 h = vec_length(a) * 0.5f;
    if (vec3_dot(a, b) < 0.0f) {
        return -h;
    }
    return h;
}
static __inline__ f32 slen_0034F2D8(void *a, void *b) {
    f32 l = vec_length(a);
    return vec3_dot(a, b) < 0.0f ? -l : l;
}

static __inline__ s16 oclass_0034F2D8(u8 *b) {
    return *(s16 *)(b + 0xAA);
}

/* Steers the bomb toward a target: solves for the time it would take to get there, then adds the
   sideways acceleration needed along its aim direction, limited by a value that depends on the
   target's class. */
void vidcomic_bomb_steer(u8 *bomb, u8 *target) {
    u8 *pvars = *(u8 **)(bomb + 0x68);
    vu0_v4 aim;
    vu0_v4 to_target;
    vu0_v4 gravity;
    vu0_v4 p30;
    vu0_v4 p40;
    vu0_v4 p50;
    vu0_v4 p60;
    vu0_v4 p70;
    vu0_v4 p80;
    f32 r[2];
    f32 max_accel = oclass_0034F2D8(target) == 0x1C83 ? vidcomic_bomb_steer_max_accel_class_1c83 : oclass_0034F2D8(target) == 0x1974 ? vidcomic_bomb_steer_max_accel_class_1974 : vidcomic_bomb_steer_max_accel;
    f32 tmin = 0.0f;
    f32 c;
    f32 y;
    f32 z;
    f32 time;
    f32 x2;
    f32 y2;
    f32 z2;
    f32 accel;
    f32 lx;
    f32 ly;
    s32 n;

    aim.x = fast_cos(*(f32 *)(pvars + 0x14));
    aim.z = fast_sin(*(f32 *)(pvars + 0x14));
    aim.y = 0.0f;
    vec_sub_ab(&to_target, target + 0x10, bomb + 0x10);
    qzero(&gravity);
    gravity.z = -vidcomic_bomb_gravity;
    vec_split_along(&to_target, &aim, &p30, &p40);
    vec_split_along(pvars, &aim, &p50, &p60);
    vec_split_along(&gravity, &aim, &p70, &p80);
    c = shalf_0034F2D8(&p80, &p40);
    y = slen_0034F2D8(&p60, &p40);
    z = vec_length(&p40);
    n = quadratic_solve(&r[0], &r[1], c, y, -z);
    if (n == 0) {
        return;
    }
    if (n == 1) {
        if (!(tmin < r[0])) {
            return;
        }
        time = r[0];
    }
    if (n == 2) {
        if (tmin < r[1]) {
            time = r[1];
        } else if (tmin < r[0]) {
            time = r[0];
        } else {
            return;
        }
    }
    lx = vec_length(&p30);
    x2 = vec3_dot(&p30, &aim) < 0.0f ? -lx : lx;
    ly = vec_length(&p50);
    y2 = vec3_dot(&p50, &aim) < 0.0f ? -ly : ly;
    z2 = vec_length(&p70);
    if (vec3_dot(&p70, &aim) < 0.0f) {
        z2 = -z2;
    }
    accel = (x2 / (time * time) - y2 / time) * 2.0f - z2;
    if (max_accel < accel) {
        accel = max_accel;
    } else if (accel < -max_accel) {
        accel = -max_accel;
    }
    vec_scale(&aim, &aim, accel);
    vec_add_ab(pvars, pvars, &aim);
}
/* localdecomp:end func_L30_0034F2D8 */

/* localdecomp:start func_L30_0034F5D8 */
typedef struct { u8 pad0[0x10]; u8 pos[0x10]; u8 pad20[0x68 - 0x20]; void *x68; } M_34F5D8;
typedef struct { M_34F5D8 *x0; s32 x4; s16 x8; u16 xA; u8 padC[4]; f32 x10; f32 x14; u8 pad18[4]; f32 x1C; } VidcomicBombEmberData;
typedef struct { u8 pad0[4]; u32 x4; u8 x8; u8 pad9; s16 xA; f32 xC; f32 x10; f32 x14; f32 x18; } VidcomicBombEmberParticle;
__asm__(".extern D_L30_001DD628, 4");
extern f32 vidcomic_bomb_ember_z_accel;
__asm__(".extern D_L30_001DD62C, 4");
extern f32 vidcomic_bomb_ember_hit_damping;
__asm__(".extern D_L30_001DD630, 4");
extern f32 vidcomic_bomb_ember_spawn_radius;
__asm__(".extern D_L30_001DD620_0034F5D8, 4");
extern s32 D_L30_001DD620_0034F5D8;
__asm__(".extern D_L30_001DD624, 4");
extern s32 vidcomic_bomb_ember_color_b;
__asm__(".extern D_L30_001DD63C, 4");
extern s32 vidcomic_bomb_ember_coll_frame_mask;
__asm__(".extern D_L30_001DD640, 4");
extern f32 vidcomic_bomb_ember_coll_radius;
__asm__(".extern D_L30_001DD644, 4");
extern f32 vidcomic_bomb_ember_size_max;
__asm__(".extern D_L30_001DD648, 4");
extern f32 vidcomic_bomb_ember_size_min;
__asm__(".extern D_L30_001DD654, 4");
extern s32 vidcomic_bomb_ember_alpha_max;
__asm__(".extern D_L30_001DD658, 4");
extern s32 vidcomic_bomb_ember_alpha_min;
__asm__(".extern D_L30_001DD65C, 4");
extern f32 vidcomic_bomb_ember_speed_max;
__asm__(".extern D_L30_001DD660, 4");
extern f32 vidcomic_bomb_ember_speed_min;
__asm__(".extern D_L30_001DF2C0, 16");
extern s32 frame_counter;
extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern s32 rand_int(s32, s32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern s32 rand_color_between(s32, s32);

/* Update for the bomb's ember particles: thrown from the bomb with a random velocity, they fall
   under gravity, lose speed when they hit the world and then flicker out. */
void vidcomic_bomb_ember_update(VidcomicBombEmberParticle *particle, VidcomicBombEmberData *params) {
    M_34F5D8 *owner;
    f32 a;
    f32 r;
    f32 t;
    s32 system;
    void *pvars;

    if (params == 0) {
        return;
    }
    owner = params->x0;
    pvars = owner->x68;
    system = params->x4;
    if (owner == 0 || pvars == 0 || system == 0) {
        return;
    }
    if (params->xA & 1) {
        {
            f32 a0 = angle_wrap_front(rand_range(0.0f, 6.2831855f));
            f32 r0 = rand_range(0.0f, vidcomic_bomb_ember_spawn_radius);
            particle->x10 = fast_cos(a0) * r0;
            particle->x18 = fast_sin(a0) * r0;
            particle->x14 = 0.0f;
        }
        vec_add_ba(&particle->x10, &particle->x10, owner->pos);
        r = rand_range(vidcomic_bomb_ember_speed_min, vidcomic_bomb_ember_speed_max);
        a = rand_range(0.0f, 6.2831855f);
        params->x10 = r * fast_cos(a);
        r *= fast_sin(a);
        params->x1C = 0.0f;
        params->x14 = r;
        particle->x4 = rand_color_between(D_L30_001DD620_0034F5D8, vidcomic_bomb_ember_color_b);
        particle->xC = rand_range(vidcomic_bomb_ember_size_min, vidcomic_bomb_ember_size_max);
    }
    cycle_phase_curve(1, 0, 0, particle->xA, params->x8, 1.0f);
    particle->x10 += params->x10;
    params->x14 += vidcomic_bomb_ember_z_accel;
    particle->x18 += params->x14;
    if (params->x1C <= 0.0f && (frame_counter & vidcomic_bomb_ember_coll_frame_mask) == (((s32)particle >> 8) & vidcomic_bomb_ember_coll_frame_mask)) {
        if (coll_sphere_push(&particle->x10, 0, (u8 *)owner, vidcomic_bomb_ember_coll_radius) != 0) {
            params->x10 *= vidcomic_bomb_ember_hit_damping;
            params->x1C = 1.0f;
            params->x14 *= vidcomic_bomb_ember_hit_damping;
        }
    }
    if (0.0f < params->x1C) {
        r = (particle->x4 & 0xFF000000) >> 24;
        r *= (f32)particle->xA / (f32)(particle->xA + 1);
        t = r - cvtsw_asm(cvtws_asm(r));
        if (t < rand_range(0.0f, 1.0f)) {
            particle->x4 = (particle->x4 & 0xFFFFFF) + ((s32)r << 24);
        } else {
            particle->x4 = (particle->x4 & 0xFFFFFF) + (((s32)r + 1) << 24);
        }
    } else {
        particle->x4 = (particle->x4 & 0xFFFFFF) + (rand_int(vidcomic_bomb_ember_alpha_min, vidcomic_bomb_ember_alpha_max) << 24);
    }
    if (params->x1C <= 0.0f) {
        particle->x8 = rand_int(0, 0xFF);
    }
    if (params->x1C <= 0.0f) {
        particle->xC *= (f32)particle->xA / (f32)(particle->xA + 1);
    }
}
/* localdecomp:end func_L30_0034F5D8 */

/* localdecomp:start func_L30_0034F998 */
extern s32 vidcomic_bomb_fuse_frames;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
typedef struct {
    u8 *moby;
    s32 w4;
    u8 b8;
    u8 b9;
    u16 hA;
} Q_0034F998; /* the object Q_0034FC30 describes, read here with bytes 0xA-0xB as one u16 */
typedef struct {
    u8 pad0[0x18];
    s32 x18;
    f32 f1C;
} V_0034F998;
__asm__(".extern D_L30_001DD664, 4");
__asm__(".extern D_L30_001DD668, 4");
__asm__(".extern D_L30_001DD66C, 4");
__asm__(".extern D_L30_001DD678, 4");
__asm__(".extern D_L30_001DD67C, 4");
__asm__(".extern D_L30_001DD688, 4");
extern s32 vidcomic_bomb_arc_color_late;
extern s32 vidcomic_bomb_arc_color_mid;
extern s32 vidcomic_bomb_arc_color_early;
extern f32 vidcomic_bomb_arc_tail_span;
extern f32 vidcomic_bomb_arc_radius;
extern f32 D_L30_001DD688;
extern u8 vidcomic_bomb_arc_emitter[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD608, 4");
extern f32 angle_add(f32, f32);
extern s32 colour_lerp(s32, s32, f32);

/* Update for the bomb's arc particles: each is a segment of a circle beside the bomb that sweeps
   round as it ages, colored by how much of the fuse has burned. */
void vidcomic_bomb_arc_update(VidcomicBombSegmentParticle *particle, Q_0034F998 *params) {
    u8 *owner;
    u8 *system;
    V_0034F998 *pvars;
    vu0_v4 center;
    f32 progress;
    f32 head;
    f32 tail;
    f32 a2;
    f32 b2;
    f32 fuse_fraction;
    s32 flag;

    if (params == 0) {
        return;
    }
    owner = params->moby;
    pvars = *(V_0034F998 **)(owner + 0x68);
    system = vidcomic_bomb_arc_emitter;
    if (owner == 0 || pvars == 0 || system == 0) {
        return;
    }
    progress = 1.0f - particle->hA * 0.25f / params->b8;
    head = (vidcomic_bomb_arc_tail_span + 1.0f) * progress;
    if (1.0f < head) {
        head = 1.0f;
    }
    tail = (vidcomic_bomb_arc_tail_span + 1.0f) * progress - vidcomic_bomb_arc_tail_span;
    if (tail < 0.0f) {
        tail = 0.0f;
    }
    flag = params->hA & 1;
    center.x = fast_cos(pvars->f1C) * vidcomic_bomb_arc_radius;
    center.z = fast_sin(pvars->f1C) * vidcomic_bomb_arc_radius;
    center.y = 0.0f;
    if (flag) {
        vec_add_ab(&center, owner + 0x10, &center);
    } else {
        vec_sub_ab(&center, owner + 0x10, &center);
    }
    a2 = angle_add(angle_add(pvars->f1C, 3.1415927f), head * 6.2831855f);
    b2 = angle_add(angle_add(pvars->f1C, 3.1415927f), tail * 6.2831855f);
    particle->v10.x = fast_cos(a2) * vidcomic_bomb_arc_radius;
    particle->v10.z = fast_sin(a2) * vidcomic_bomb_arc_radius;
    particle->v10.y = 0.0f;
    vec_add_ba(&particle->v10, &particle->v10, &center);
    particle->v20.x = fast_cos(b2) * vidcomic_bomb_arc_radius;
    particle->v20.z = fast_sin(b2) * vidcomic_bomb_arc_radius;
    particle->v20.y = 0.0f;
    vec_add_ba(&particle->v20, &particle->v20, &center);
    particle->v20.w = 1.0f;
    particle->v10.w = D_L30_001DD688;
    fuse_fraction = 1.0f - (f32)pvars->x18 / (f32)vidcomic_bomb_fuse_frames;
    if (0.5f < fuse_fraction) {
        particle->w4 = particle->wC = colour_lerp(vidcomic_bomb_arc_color_mid, vidcomic_bomb_arc_color_late, (fuse_fraction - 0.5f) * 2.0f);
    } else {
        particle->w4 = particle->wC = colour_lerp(vidcomic_bomb_arc_color_early, vidcomic_bomb_arc_color_mid, fuse_fraction * 2.0f);
    }
}
/* localdecomp:end func_L30_0034F998 */

/* localdecomp:start func_L30_0034FC30 */
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
__asm__(".extern D_L30_001DD68C, 4");
__asm__(".extern D_L30_001DD690, 4");
__asm__(".extern D_L30_001DD69C, 4");
__asm__(".extern D_L30_001DD6A0, 4");
__asm__(".extern D_L30_001DD6AC, 4");
__asm__(".extern D_L30_001DD6B0, 4");
__asm__(".extern D_L30_001DD6B4, 4");
__asm__(".extern D_L30_001DD6B8, 1");
extern s32 vidcomic_bomb_spoke_color_a;
extern s32 vidcomic_bomb_spoke_color_b;
extern f32 vidcomic_bomb_spoke_radius_max;
extern f32 vidcomic_bomb_spoke_radius_min;
extern f32 D_L30_001DD6AC;
extern f32 vidcomic_bomb_spoke_alpha_ease;
extern f32 vidcomic_bomb_spoke_grow_ease;
extern u8 vidcomic_bomb_spoke_blend;
extern u8 vidcomic_bomb_spoke_emitter[] __attribute__((section(".sdata")));
extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern s32 rand_color_between(s32, s32);
extern f32 progress_ease_in(s32, s32, f32);
extern f32 lerp(f32, f32, f32);

/* Update for the bomb's glow spoke particles: a segment through the bomb at a random angle that
   grows with age and fades out. */
void vidcomic_bomb_spoke_update(VidcomicBombSegmentParticle *particle, VidcomicBombParticleData *params) {
    u8 *owner;
    u8 *system;
    void *pvars;
    f32 fade;
    f32 radius;
    s32 alpha;

    if (params == 0) {
        return;
    }
    owner = params->moby;
    pvars = *(void **)(owner + 0x68);
    system = vidcomic_bomb_spoke_emitter;
    if (owner == 0 || pvars == 0 || system == 0) {
        return;
    }
    if (params->b9 & 1) {
        params->fC = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        particle->w4 = rand_color_between(vidcomic_bomb_spoke_color_a, vidcomic_bomb_spoke_color_b);
        particle->wC = rand_color_between(vidcomic_bomb_spoke_color_a, vidcomic_bomb_spoke_color_b);
        particle->b3 = vidcomic_bomb_spoke_blend;
    }
    fade = progress_ease_in(particle->hA, params->b8 << 2, vidcomic_bomb_spoke_grow_ease);
    radius = lerp(vidcomic_bomb_spoke_radius_min, vidcomic_bomb_spoke_radius_max, params->bA * 0.00390625f);
    particle->v10.x = fast_cos(params->fC) * (radius * fade);
    particle->v10.z = fast_sin(params->fC) * (radius * fade);
    particle->v10.y = 0.0f;
    vec_add_ba(&particle->v10, &particle->v10, owner + 0x10);
    particle->v20.x = fast_cos(params->fC) * (-radius * fade);
    particle->v20.z = fast_sin(params->fC) * (-radius * fade);
    particle->v20.y = 0.0f;
    vec_add_ba(&particle->v20, &particle->v20, owner + 0x10);
    particle->v10.w = D_L30_001DD6AC;
    particle->v20.w = 1.0f;
    alpha = (s32)((1.0f - progress_ease_in(particle->hA, params->b8 << 2, vidcomic_bomb_spoke_alpha_ease)) * 128.0f) << 24;
    particle->w4 = (particle->w4 & 0xFFFFFF) + alpha;
    particle->wC = (particle->wC & 0xFFFFFF) + alpha;
}
/* localdecomp:end func_L30_0034FC30 */

/* localdecomp:start func_L30_0034FE30 */
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
__asm__(".extern D_L30_001DD6BC, 4");
__asm__(".extern D_L30_001DD6C0, 4");
__asm__(".extern D_L30_001DD6C4, 4");
__asm__(".extern D_L30_001DD6C8, 4");
__asm__(".extern D_L30_001DD6D4, 4");
__asm__(".extern D_L30_001DD6D8, 4");
__asm__(".extern D_L30_001DD6E4, 4");
extern s32 vidcomic_bomb_streak_color_far;
extern s32 vidcomic_bomb_streak_color_near;
extern f32 D_L30_001DD6C4;
extern f32 vidcomic_bomb_streak_start_radius;
extern f32 vidcomic_bomb_streak_tail_span;
extern f32 vidcomic_bomb_streak_length;
extern f32 D_L30_001DD6E4;
extern u8 vidcomic_bomb_streak_emitter[] __attribute__((section(".sdata")));
extern s32 colour_lerp(s32, s32, f32);

/* Update for the bomb's outward streak particles: a segment on a ray from the bomb whose head
   and tail move out with age, colored by how far each has travelled. */
void vidcomic_bomb_streak_update(VidcomicBombSegmentParticle *particle, VidcomicBombParticleData *params) {
    u8 *owner;
    u8 *system;
    void *pvars;
    f32 progress;
    f32 head;
    f32 tail;
    f32 start_radius;

    if (params == 0) {
        return;
    }
    owner = params->moby;
    pvars = *(void **)(owner + 0x68);
    system = vidcomic_bomb_streak_emitter;
    if (owner == 0 || pvars == 0 || system == 0) {
        return;
    }
    if (params->b9 & 1) {
        params->fC = angle_wrap_front(rand_range(0.0f, 6.2831855f));
    }
    progress = 1.0f - particle->hA * 0.25f / params->b8;
    head = (vidcomic_bomb_streak_tail_span + 1.0f) * progress;
    if (1.0f < head) {
        head = 1.0f;
    }
    tail = (vidcomic_bomb_streak_tail_span + 1.0f) * progress - vidcomic_bomb_streak_tail_span;
    if (tail < 0.0f) {
        tail = 0.0f;
    }
    start_radius = vidcomic_bomb_streak_start_radius * params->bA * 0.00390625f;
    particle->v10.x = fast_cos(params->fC) * (vidcomic_bomb_streak_length * head + start_radius);
    particle->v10.z = fast_sin(params->fC) * (vidcomic_bomb_streak_length * head + start_radius);
    particle->v10.y = 0.0f;
    vec_add_ba(&particle->v10, &particle->v10, owner + 0x10);
    particle->v20.x = fast_cos(params->fC) * (vidcomic_bomb_streak_length * tail + start_radius);
    particle->v20.z = fast_sin(params->fC) * (vidcomic_bomb_streak_length * tail + start_radius);
    particle->v20.y = 0.0f;
    vec_add_ba(&particle->v20, &particle->v20, owner + 0x10);
    particle->v10.w = D_L30_001DD6E4;
    particle->v20.w = D_L30_001DD6C4;
    particle->w4 = colour_lerp(vidcomic_bomb_streak_color_near, vidcomic_bomb_streak_color_far, head);
    particle->wC = colour_lerp(vidcomic_bomb_streak_color_near, vidcomic_bomb_streak_color_far, tail);
}
/* localdecomp:end func_L30_0034FE30 */
