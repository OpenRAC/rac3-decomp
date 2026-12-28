#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/camera.h"
#include "structs/weapons_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_00534030 */
#include "vu0.h"

typedef struct {
    f32 u;
    f32 v;
} ProjectileStreakUv;
typedef struct {
    vu0_v4 p[4];
    s32 c[4];
    ProjectileStreakUv uv[4];
    unsigned long unk_70;
    unsigned long unk_78;
    unsigned long unk_80;
    unsigned long gif;
} ProjectileStreakQuad;
__asm__(".extern D_L39_0024AD50, 4");
extern f32 projectile_streak_forward_offset;
/* no size hint: retail reaches it through lui (Ps2EeAs expands the unsized small-data load) */
extern s32 split_screen_view_index;
extern struct GameCamera mp_game_cameras[];
extern f32 rand_range_mp(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(void *, void *, s32);

/* Draws one short-lived flare streak on the projectile moby: a textured quad along its velocity
   (random length 4 to 4.5), turned to face the current view's camera (random half-width 0.45 to
   0.7). */
void projectile_streak_draw(struct Moby *moby) {
    vu0_v4 axes[4];
    ProjectileStreakQuad quad;
    vu0_v4 offset;
    struct ProjectileVars *pvars = moby->pvar;
    f32 half_width;
    f32 length;
    s32 i;

    half_width = rand_range_mp(0.45f, 0.7f);
    length = rand_range_mp(4.0f, 4.5f);
    vec_set_length(&axes[0], pvars, 1.0f);
    vec_sub_ba(&axes[1], &mp_game_cameras[split_screen_view_index].position, &moby->position);
    vec3_cross(&axes[2], &axes[1], &axes[0]);
    vec_set_length(&axes[2], &axes[2], half_width);
    vec_set_length(&axes[0], &axes[0], length);
    axes[0].w = 0.0f;
    axes[1].w = 0.0f;
    axes[2].w = 0.0f;
    fx_quad_setup(&quad, 0x3F, 0, 0x80);
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    for (i = 0; i < 4; i++) {
        qzero(&quad.p[i]);
        quad.p[i].x = i < 2 ? 0.0f : 1.0f;
        quad.p[i].y = 0.0f;
        quad.p[i].z = (i & 1) ? 1.0f : -1.0f;
        quad.p[i].w = 1.0f;
        quad.c[i] = 0x7FFFFFFF;
    }
    vec_set_length(&offset, pvars, projectile_streak_forward_offset);
    vec_add_ba(&axes[3], &offset, &moby->position);
    axes[3].w = 1.0f;
    fx_quad_draw(&quad, axes, 0);
}
/* localdecomp:end func_L39_00534030 */

/* localdecomp:start func_L39_00534220 */
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00241120, 16");
extern f32 projectile_streak_start_distance __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AD54, 4");
extern f32 angle_add(f32, f32);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
extern s32 sphere_in_view_mp(f32, void *, s32);
extern f32 rand_angle_mp(void);
extern f32 vec_length(ProjectileGlowPvars *);

/* Draw callback for a flying projectile: spins a phase angle by one degree and stacks several
   billboards on the moby, more of them when there is a single local player and the sphere is in
   view. When +0x20 of the pvars is set, adds up the speed each draw and, past `projectile_streak_start_distance`,
   also draws the flare streak. Does nothing for a removed moby. */
void projectile_glow_draw(struct Moby *moby) {
    struct ProjectileVars *pvars;
    u8 *pos;
    f32 sphere[4];

    if (moby == 0 || moby->state == 0xFE || moby->state == 0xFD) {
        return;
    }
    pos = &moby->position;
    pvars = moby->pvar;
    pvars->angle = angle_add(pvars->angle, DEG_TO_RAD(1.0f));
    *(vu0_q *)sphere = *(vu0_q *)pos;
    sphere[3] = 0.5f;
    if (*mp_local_player_count == 1 && sphere_in_view_mp(12.0f, sphere, 0) != -1) {
        fx_billboard(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, angle_add(-pvars->angle * 1.5f, 0.0f));
        fx_billboard(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, pvars->angle * 0.5f);
        fx_billboard(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, angle_add(pvars->angle * 2.5f, 0.0f));
        fx_billboard(pos, 0x31, 0x10007FFF, 1, 0.5f, 0.08f, pvars->angle * 0.5f);
        fx_billboard(pos, 0x31, 0x10007FFF, 1, 0.5f, 0.08f, pvars->angle * -0.5f);
        fx_billboard(pos, 0x2F, 0x507F7F7F, 1, 0.2f, 0.08f, rand_angle_mp());
        if (pvars->unk_20 != 0) {
            pvars->unk_24 += vec_length(pvars);
            if (projectile_streak_start_distance < pvars->unk_24) {
                projectile_streak_draw(moby);
            }
        }
        return;
    }
    fx_billboard(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, angle_add(-pvars->angle * 1.5f, 0.0f));
    fx_billboard(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, pvars->angle * 0.5f);
    if (pvars->unk_20 != 0) {
        pvars->unk_24 += vec_length(pvars);
        if (projectile_streak_start_distance < pvars->unk_24) {
            projectile_streak_draw(moby);
        }
    }
}
/* localdecomp:end func_L39_00534220 */

/* localdecomp:start func_L39_00534530 */
#include "vu0.h"
extern void vec_scale(void *, void *, f32);
extern void vec_jitter(void *, f32);
extern s32 mp_rand(void);
extern f32 rand_range_signed_mp(f32, f32);
extern s32 rand_int_mp(s32, s32);
extern s32 rand_below_mp(s32);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern struct Particle *particle_spawn_with_velocity_mp(void *, void *, u32, s32, s32, s32, s32, s32, f32, s32);
extern u8 particle_texture_table[];
extern u8 *sparkle_textures[];

typedef struct {
    /* 0x000 */ u8 pad_00[0x184];
    /* 0x184 */ u8 *unk_184;
} ProjectileStreakDrawData;


/*
 * Lays the spark trail of a projectile: spawns 10 sprite particles from the previous position
 * (prev_pos) toward the current one (cur_pos), drifting along the firing player's vector, then one
 * shrinking particle thrown back against the velocity. Does nothing for a removed moby.
 */
void projectile_spark_trail(void *moby_ptr, void *cur_pos, void *prev_pos) {
    struct Moby *moby = moby_ptr;
    vu0_v4 cur = *(vu0_v4 *)cur_pos;
    vu0_v4 prev = *(vu0_v4 *)prev_pos;
    vu0_v4 vel;
    vu0_v4 pos;
    vu0_v4 step;
    vu0_v4 spot;
    struct ProjectileSparkTrailVars *pvars;
    u8 *player;
    f32 speed_length;
    f32 size;
    s32 i;
    u32 colour;
    struct Deployable10a9TrailParticle *e;
    ProjectileStreakDrawData *g;

    if (moby == 0 || moby->state == 0xFE || moby->state == 0xFD) {
        return;
    }
    pvars = moby->pvar;
    size = 63000.004f;
    player = pvars->player;
    speed_length = vec_length((ProjectileGlowPvars *)pvars);
    pos = prev;
    {
        vu0_q qa, qb;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(cur));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(prev));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(step) : "j"(qa));
    }
    vec_set_length(&step, &step, speed_length / (f32)(s32)(speed_length / 0.1f));
    g = particle_texture_table;
    for (i = 9; i >= 0; i--) {
        s32 life;
        s32 n;
        s32 alpha;
        u32 c;
        struct Particle *r;

        life = rand_range_signed_mp(1.0f, 3.0f);
        vec_scale(&vel, player + 0x250, -(rand_range_mp(0.1f, 0.3f) * 0.020000001f));
        n = rand_int_mp(6, 12);
        if (mp_rand() & 2) {
            alpha = 0x40;
            c = 0x306FFF;
        } else {
            c = 0x2020FF;
            alpha = 0x60;
        }
        r = particle_spawn_sprite(&pos, &vel, (n * 5 + 2) / 6, c, life, alpha, 0, size, size * 0.05f, 0.0f, 0);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pos));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(step));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(pos) : "j"(qa));
        }
        if (r != 0) {
            if (rand_below_mp(2)) {
                r->texture = (g->unk_184)[4];
            } else {
                r->texture = (g->unk_184)[5];
            }
            if (alpha == 0x40) {
                r->blend = 0x48;
            } else {
                r->blend = 0x44;
            }
        }
    }
    vec_scale(&spot, pvars, -0.040000003f);
    colour = 0x7F80DFFF;
    vec_jitter(&spot, 0.120000005f);
    spot.z += 0.060000002f;
    if (rand_below_mp(2)) {
        colour = 0x7F407FFF;
    }
    e = particle_spawn_with_velocity_mp(&moby->position, &spot, colour, 0xFF, rand_int_mp(8, 17), 0, -1, -1, 94500.0f, 0);
    if (e != 0) {
        e->unk_2C = 0.0024f;
        e->texture = sparkle_textures[0][0];
    }
}
/* localdecomp:end func_L39_00534530 */

/* localdecomp:start func_L39_00534880 */
#include "vu0.h"
extern struct Particle *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* The other spark trail of the same projectile, used when its pvars word +0x20 is set (probably
   the upgraded shot): ember particles spaced about 0.1 apart from the previous position
   (prev_pos) to the current one (cur_pos), then one shrinking particle. Does nothing for a
   removed moby. */
void projectile_ember_trail(void *moby_ptr, void *cur_pos, void *prev_pos) {
    struct Moby *moby = moby_ptr;
    vu0_v4 cur = *(vu0_v4 *)cur_pos;
    vu0_v4 prev = *(vu0_v4 *)prev_pos;
    vu0_v4 vel;
    vu0_v4 pos;
    vu0_v4 step;
    vu0_v4 v;
    struct ProjectileEmberTrailVars *pvars;
    u8 *player;
    ProjectileStreakDrawData *g;
    struct Particle *r;
    struct Deployable10a9TrailParticle *q;
    f32 speed_length;
    f32 speed;
    s32 count;
    s32 i;
    s32 spin;
    s32 life;
    s32 alpha;
    s32 rgb;
    u32 colour;

    if (moby == 0 || moby->state == 0xFE || moby->state == 0xFD) {
        return;
    }
    pvars = moby->pvar;
    player = pvars->player;
    speed_length = vec_length((ProjectileGlowPvars *)pvars);
    count = (s32)(speed_length / 0.1f);
    pos = prev;
    vec_sub_ab(&step, &cur, &prev);
    vec_set_length(&step, &step, speed_length / (f32)count);
    for (i = 0; i < count; i++) {
        g = particle_texture_table;
        spin = (s32)rand_range_signed_mp(1.0f, 3.0f);
        speed = rand_range_mp(0.1f, 0.3f) * 0.0200000014f;
        vec_scale(&vel, player + 0x250, -speed);
        life = rand_int_mp(3, 6);
        if (mp_rand() & 2) {
            alpha = 0x40;
            rgb = 0x407FFF;
        } else {
            alpha = 0x60;
            rgb = 0x4040FF;
        }
        r = particle_spawn_ember(&pos, &vel, (life * 5 + 2) / 6, alpha, rgb, spin, 42000.0f, 1000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&pos, &pos, &step);
        if (r != 0) {
            if (rand_below_mp(2)) {
                r->texture = (g->unk_184)[4];
            } else {
                r->texture = (g->unk_184)[5];
            }
            r->blend = alpha == 0x40 ? 0x48 : 0x44;
        }
    }
    vec_scale(&v, pvars, -0.0400000028f);
    vec_jitter(&v, 0.120000005f);
    v.z += 0.0600000024f;
    colour = rand_below_mp(2) ? 0x7F407FFF : 0x7F80DFFF;
    q = particle_spawn_with_velocity_mp(&moby->position, &v, colour, 0xFF, rand_int_mp(8, 0x11), 0, -1, -1, 94500.0f, 0);
    if (q != 0) {
        q->unk_2C = 0.0024f;
        q->texture = *sparkle_textures[0];
    }
}
/* localdecomp:end func_L39_00534880 */
