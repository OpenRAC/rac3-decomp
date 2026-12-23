#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d7c50.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/effects/explosion_update.h"
#include "vu0.h"

/* localdecomp:start func_L01_00330820 */
#include "vu0.h"

typedef struct {
    vu0_v4 pos;
    u8 pad10[0x450];
} BossExplosionBurstCameraUs;
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[2];
    u8 bA;
    u8 bB;
    u8 padC[0x1C - 0xC];
    f32 f1C;
} BossExplosionSmokeState;
typedef struct {
    u8 pad0[9];
    u8 b9;
    s16 hA;
    u8 padC[0x20 - 0xC];
    BossExplosionSmokeState sub;
} BossExplosionSmokeParticle;

extern s32 current_view_index;
extern s32 hero_moby __attribute__((section(".data")));
extern BossExplosionBurstCameraUs camera_transform_00330820[];
extern u8 coll_hit_point_l01[];
extern f32 explosion_jitter_offsets[];
extern u8 particle_type_textures[];
extern s32 explosion_jitter_index;
__asm__(".extern D_L01_001DCF00, 4");

extern s32 moby_carry_pose(u8 *, s32, u8 *, u8 *, u8 *, u8 *);
extern s32 timer_tick_short(void *);
extern f32 fast_atan2(f32, f32);
extern void moby_carry_delta(u8 *, s32, u8 *, void *);
extern void rand_direction(void *, f32, f32);
extern s32 rand_int(s32, s32);
extern void *particle_spawn_glare(void *, void *, s32, f32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern BossExplosionSmokeParticle *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, s32, s32);
extern f32 rand_angle(void);
extern void *debris_piece_spawn(void *, void *, s32, s32, s32, s32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 coll_sphere_push(void *, f32, s32, u8 *);
extern void draw_callback_add(void *, void *);
extern void explosion_flash_draw(u8 *);
extern void moby_remove(void *);

/* Update of the explosion moby: while its frame timer runs it follows its platform, spawns
   further bursts (glare, smoke, debris, sparks) at set timer counts and queues the flash
   drawing; then it removes itself. */
void explosion_update(u8 *moby) {
    vu0_v4 v0;
    vu0_v4 v1;
    vu0_v4 v2;
    vu0_v4 v3;
    vu0_v4 v4;
    vu0_v4 v5;
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 view_yaw;
    f32 a;
    f32 b;

    if (*(s32 *)(vars + 0x38) != 0) {
        moby_carry_pose(moby, *(s32 *)(vars + 0x38), moby + 0x10, moby + 0xF0, moby + 0x10, moby + 0xF0);
    }
    if (timer_tick_short(vars + 0x10) == 0) {
        view_yaw = fast_atan2(camera_transform_00330820[current_view_index].pos.x - ((vu0_v4 *)(moby + 0x10))->x,
                            camera_transform_00330820[current_view_index].pos.y - ((vu0_v4 *)(moby + 0x10))->y);
        qzero(&v0);
        if (*(s32 *)(vars + 0x38) != 0) {
            moby_carry_delta(moby, *(s32 *)(vars + 0x38), moby + 0x10, &v0);
        }
        /* explosion_spawn starts the timer at 50 here, so counts 54 to 58 are probably left from
           60 Hz timing and never reached. */
        if (*(s16 *)(vars + 0x10) == 0x3A) {
            s32 i;
            for (i = 0; i < *(s16 *)(vars + 0x32); i++) {
                rand_direction(&v1, *(f32 *)(vars + 0xC) * 0.3f, *(f32 *)(vars + 0xC) * 0.40000004f);
                vec_add_ab(&v1, &v1, &v0);
                particle_spawn_glare(moby + 0x10, &v1, (rand_int(0x19, 0x28) * 5 + 2) / 6, 0.00584f);
            }
        }
        if (*(s16 *)(vars + 0x10) == 0x39) {
            s32 i;
            s32 k;
            s32 sign = 1;
            for (i = 0; i < *(s32 *)(vars + 0x2C); i++) {
                BossExplosionSmokeParticle *q;
                sign = -sign;
                k = (explosion_jitter_index + 1) % 44;
                v1.x = ((vu0_v4 *)(moby + 0x10))->x + explosion_jitter_offsets[k] * *(f32 *)(vars + 0xC);
                explosion_jitter_index = k;
                k = (explosion_jitter_index + 1) % 44;
                v1.y = ((vu0_v4 *)(moby + 0x10))->y + explosion_jitter_offsets[k] * *(f32 *)(vars + 0xC);
                explosion_jitter_index = k;
                k = (explosion_jitter_index + 1) % 44;
                v1.z = ((vu0_v4 *)(moby + 0x10))->z + explosion_jitter_offsets[k] * *(f32 *)(vars + 0xC);
                explosion_jitter_index = k;
                a = rand_range(0.020000001f, 0.040000003f) * *(f32 *)(vars + 0xC);
                b = rand_range_signed(0.0f, 1.3962634f);
                dir_from_angles(&v2, a, angle_add(view_yaw, rand_range_signed(0.0f, 1.5707964f)), b);
                vec_add_ab(&v2, &v2, &v0);
                q = particle_spawn_smoke(&v1, 0.0f, 1.0f, 1.01f, *(f32 *)(vars + 0xC) * 1.5f * 210000.0f, sign, &v2,
                                      *(s32 *)(vars + 0x58), 0);
                if (q != 0) {
                    BossExplosionSmokeState *p;
                    q->hA = (rand_int(0x28, 0x46) * 5 + 2) / 6;
                    q->b9 = 0x44;
                    p = &q->sub;
                    p->w4 = 3;
                    p->f1C = (rand_int(1, 10) * 5 + 2) / 6;
                    p->bA = 0x40;
                    p->bB = q->hA;
                }
            }
        }
        if (*(s16 *)(vars + 0x10) == 0x38) {
            s32 i;
            for (i = 0; i < *(s16 *)(vars + 0x30); i++) {
                a = rand_range(0.43633232f, 0.7853982f);
                b = rand_angle();
                dir_from_angles(&v1, rand_range(10.0f, 20.0f) * 0.020000001f * *(f32 *)(vars + 0xC), b, a);
                vec_add_ab(&v1, &v1, &v0);
                debris_piece_spawn(moby + 0x10, &v1, rand_int(100, 125), 2, 0, 1);
            }
        }
        if (*(s16 *)(vars + 0x10) == 0x37 && *(s16 *)(vars + 0x3C) != 0) {
            u8 *g;
            s32 i;
            a = rand_angle();
            rand_direction(&v1, 1.0f, 1.0f);
            vec_sub_ba(&v2, &camera_transform_00330820[current_view_index].pos, moby + 0x10);
            vec3_cross(&v3, &v2, &v1);
            vec_set_length(&v3, &v3, 1.0f);
            g = particle_type_textures;
            for (i = 0; i < 100; i++) {
                s32 n;
                u8 *e;
                n = rand_range_signed(2.0f, 5.0f);
                vec_rotate_axis(&v4, &v3, &v1, a);
                vec_set_length(&v4, &v4, *(f32 *)(vars + 0xC) * 0.3f);
                e = particle_spawn_sprite(moby + 0x10, &v4, (rand_int(0x14, 0x1B) * 5 + 2) / 6,
                                      *(s32 *)(vars + 0x60), n, 0x4F, 0, *(f32 *)(vars + 0xC) * 231000.0f,
                                              *(f32 *)(vars + 0xC) * 252000.02f, 0.0f, 1);
                if (e != 0) {
                    e[2] = **(u8 **)(g + 0x170);
                }
                a = angle_add(a, 0.06346652f);
            }
        }
        if (*(s16 *)(vars + 0x10) == 0x36 && *(s16 *)(vars + 0x16) != 0) {
            a = rand_angle();
            if (coll_sphere_push(moby + 0x10, 1.0f, 0x14, (u8 *)hero_moby) != 0) {
                v1 = *(vu0_v4 *)(coll_hit_point_l01 + 0x20);
                v2 = *(vu0_v4 *)coll_hit_point_l01;
            } else {
                rand_direction(&v1, 1.0f, 1.0f);
                v2 = *(vu0_v4 *)(moby + 0x10);
            }
            vec_set_length(&v1, &v1, 0.05f);
            vec_add_ba(&v2, &v2, &v1);
            vec_set_length(&v1, &v1, 1.0f);
            vec_sub_ba(&v3, &camera_transform_00330820[current_view_index].pos, moby + 0x10);
            vec3_cross(&v4, &v3, &v1);
            vec_set_length(&v4, &v4, 1.0f);
            if (*(s16 *)(vars + 0x36) != 0) {
                u8 *g = particle_type_textures;
                s32 i;
                for (i = 0; i < 100; i++) {
                    s32 n;
                    u8 *e;
                    n = rand_range_signed(2.0f, 5.0f);
                    vec_rotate_axis(&v5, &v4, &v1, a);
                    vec_set_length(&v5, &v5, rand_range(5.0f, 9.0f) * 0.020000001f * *(f32 *)(vars + 0xC));
                    if (i % 3 == 0) {
                        e = particle_spawn_sprite(&v2, &v5, (rand_int(0x14, 0x1B) * 5 + 2) / 6,
                                              *(s32 *)(vars + 0x60), n, 0x4F, 0, *(f32 *)(vars + 0xC) * 231000.0f,
                                              *(f32 *)(vars + 0xC) * 252000.02f, 0.0f, 1);
                        if (e != 0) {
                            e[2] = **(u8 **)(g + 0x170);
                        }
                    }
                    a = angle_add(a, 0.06346652f);
                }
            } else {
                u8 *g = particle_type_textures;
                s32 i;
                for (i = 0; i < 100; i++) {
                    s32 n;
                    u8 *e;
                    n = rand_range_signed(2.0f, 5.0f);
                    vec_rotate_axis(&v5, &v4, &v1, a);
                    vec_set_length(&v5, &v5, *(f32 *)(vars + 0xC) * 0.3f);
                    e = particle_spawn_sprite(&v2, &v5, (rand_int(0x14, 0x1B) * 5 + 2) / 6,
                                          *(s32 *)(vars + 0x60), n, 0x4F, 0, *(f32 *)(vars + 0xC) * 231000.0f,
                                              *(f32 *)(vars + 0xC) * 252000.02f, 0.0f, 1);
                    if (e != 0) {
                        e[2] = **(u8 **)(g + 0x170);
                    }
                    a = angle_add(a, 0.06346652f);
                }
            }
        }
        timer_tick_short(vars + 0x14);
        draw_callback_add(explosion_flash_draw, moby);
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_00330820 */

/* localdecomp:start func_L01_00331230 */
__asm__(".extern D_L01_001DCF00, 4");

extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 sphere_in_view(void *, s32, f32);
extern void light_moby_spawn(u8 *, u8 *, s32, s32);
extern void explosion_damage_00331230(u8 *, f32);
extern void explosion_dome_spawn(f32, void *, void *, void *, s32, u8, u8, u8, u8);
extern u8 explosion_light_template[];
extern s32 camera_active_index;

typedef struct {
    u8 pad0[0xC];
    f32 scale;
    u8 pad10[0xC];
    s16 h1C;
    u8 pad1E[2];
    s32 n20;
    s32 n24;
    s32 n28;
    u8 pad2C[0x40 - 0x2C];
    s32 w40;
    s32 w44;
    s32 w48;
    s32 w4C;
    s32 w50;
    s32 w54;
    u8 pad58[4];
    s32 w5C;
    u8 pad60[0x6C - 0x60];
    f32 f6C;
} ExplosionBurstVars;

typedef struct {
    u8 pad0[0x20];
    vu0_v4 v20;
} ExplosionLightTemplate;

/* Spawns an explosion's first effects from its settings: flame and spark particles, an optional
   shockwave dome, a light when it is in view, and area damage. */
void explosion_burst_spawn(u8 *moby, void *up, vu0_v4 *drift, f32 light_size) {
    vu0_v4 spark_pos;
    vu0_v4 spark_velocity;
    ExplosionBurstVars *vars = *(ExplosionBurstVars **)(moby + 0x68);
    u8 *particle;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 t;
    f32 view_yaw;
    f32 a;
    f32 b;
    f32 c;
    f32 size_small;
    f32 size_large;

    size_small = vars->scale * 3.0f * 210000.0f;
    size_large = vars->scale * 4.5f * 210000.0f;
    particle = particle_spawn_flame(moby + 0x10, drift, 0x19, vars->w40, 0, 0x64, 0,
                          size_small, size_large, 0, 0.0f);
    if (particle != 0) {
        particle[2] = **(u8 **)(particle_type_textures + 0x170);
    }
    particle = particle_spawn_flame(moby + 0x10, drift, 0x19, vars->w44, 0, 0x64, 0,
                          size_small, size_large, 0, 0.0f);
    if (particle != 0) {
        particle[2] = **(u8 **)(particle_type_textures + 0x170);
    }
    for (i = 0; i < 2; i++) {
        u8 *g = particle_type_textures;
        particle = particle_spawn_flame(moby + 0x10, drift, 0x19, vars->w40, 0, 0x7F, 0,
                              size_small, size_large, 0, 0.0f);
        if (particle != 0) {
            particle[2] = (*(u8 **)(g + 0x170))[5];
        }
    }
    for (j = 0; j < 2; j++) {
        u8 *g = particle_type_textures;
        particle = particle_spawn_flame(moby + 0x10, drift, 0x19, vars->w40, 0, 0x7F, 0,
                              size_small, size_large, 0, 0.0f);
        if (particle != 0) {
            particle[2] = (*(u8 **)(g + 0x170))[6];
        }
    }
    view_yaw = fast_atan2(camera_transform_00330820[camera_active_index].pos.x - ((vu0_v4 *)(moby + 0x10))->x,
                        camera_transform_00330820[camera_active_index].pos.y - ((vu0_v4 *)(moby + 0x10))->y);
    for (k = 0; k < vars->n20; k++) {
        s32 n;
        u8 *q;
        u8 *g;

        n = rand_range_signed(2.0f, 5.0f);
        explosion_jitter_index = (explosion_jitter_index + 1) % 44;
        spark_pos.x = ((vu0_v4 *)(moby + 0x10))->x + explosion_jitter_offsets[explosion_jitter_index] * 0.1f * vars->scale;
        explosion_jitter_index = (explosion_jitter_index + 1) % 44;
        spark_pos.y = ((vu0_v4 *)(moby + 0x10))->y + explosion_jitter_offsets[explosion_jitter_index] * 0.1f * vars->scale;
        explosion_jitter_index = (explosion_jitter_index + 1) % 44;
        spark_pos.z = ((vu0_v4 *)(moby + 0x10))->z + explosion_jitter_offsets[explosion_jitter_index] * 0.1f * vars->scale;
        a = rand_range(0.6f, 1.0f) * vars->scale;
        b = rand_range(9.0f, 12.0f) * vars->scale;
        c = angle_add(view_yaw, rand_range_signed(0.0f, 1.3962634f));
        b *= 0.020000001f;
        spark_velocity.x = fast_cos(c) * b;
        spark_velocity.y = fast_sin(c) * b;
        spark_velocity.z = 0.0f;
        b = rand_range(0.0f, 12.0f) * vars->scale;
        spark_velocity.z = b * 0.020000001f;
        vec_add_ba(&spark_velocity, &spark_velocity, drift);
        particle_spawn_sprite(&spark_pos, &spark_velocity, (rand_int(30, 50) * 5 + 2) / 6, vars->w48, n, 0x7F,
                          0x7F, a * 210000.0f, vars->scale * 0.01f * 210000.0f, 0.00584f, 1);
        g = particle_type_textures;
        n *= -2;
        q = particle_spawn_sprite(&spark_pos, &spark_velocity, (rand_int(30, 50) * 5 + 2) / 6, vars->w4C, n, 0x30,
                              0x30, (a *= 6.0f) * 210000.0f, vars->scale * 0.02f * 210000.0f, 0.00584f, 0);
        if (q != 0) {
            q[2] = **(u8 **)(g + 0xD4);
        }
    }
    for (m = 0; m < vars->n24; m++) {
        s32 n;

        n = rand_range_signed(2.0f, 5.0f);
        explosion_jitter_index = (explosion_jitter_index + 1) % 44;
        spark_pos.x = ((vu0_v4 *)(moby + 0x10))->x + explosion_jitter_offsets[explosion_jitter_index] * 0.1f * vars->scale;
        explosion_jitter_index = (explosion_jitter_index + 1) % 44;
        spark_pos.y = ((vu0_v4 *)(moby + 0x10))->y + explosion_jitter_offsets[explosion_jitter_index] * 0.1f * vars->scale;
        explosion_jitter_index = (explosion_jitter_index + 1) % 44;
        spark_pos.z = ((vu0_v4 *)(moby + 0x10))->z + explosion_jitter_offsets[explosion_jitter_index] * 0.1f * vars->scale;
        a = rand_range(0.75f, 1.5f) * vars->scale;
        b = rand_range(9.0f, 12.0f) * vars->scale;
        c = angle_add(view_yaw, rand_range_signed(0.0f, 1.3962634f));
        b *= 0.020000001f;
        spark_velocity.x = fast_cos(c) * b;
        spark_velocity.y = fast_sin(c) * b;
        spark_velocity.z = 0.0f;
        b = rand_range(0.0f, 12.0f) * vars->scale;
        spark_velocity.z = b * 0.020000001f;
        vec_add_ba(&spark_velocity, &spark_velocity, drift);
        particle_spawn_sprite(&spark_pos, &spark_velocity, (rand_int(30, 50) * 5 + 2) / 6, vars->w50, n, 0x7F,
                          0x7F, a * 210000.0f, vars->scale * 0.01f * 210000.0f, 0.00584f, 5);
    }
    for (t = 0; t < vars->n28; t++) {
        s32 n;

        n = rand_range_signed(2.0f, 5.0f);
        explosion_jitter_index = (explosion_jitter_index + 1) % 44;
        spark_pos.x = ((vu0_v4 *)(moby + 0x10))->x + explosion_jitter_offsets[explosion_jitter_index] * 0.1f * vars->scale;
        explosion_jitter_index = (explosion_jitter_index + 1) % 44;
        spark_pos.y = ((vu0_v4 *)(moby + 0x10))->y + explosion_jitter_offsets[explosion_jitter_index] * 0.1f * vars->scale;
        explosion_jitter_index = (explosion_jitter_index + 1) % 44;
        spark_pos.z = ((vu0_v4 *)(moby + 0x10))->z + explosion_jitter_offsets[explosion_jitter_index] * 0.1f * vars->scale;
        a = rand_range(0.6f, 1.0f) * vars->scale;
        b = rand_range(9.0f, 12.0f) * vars->scale;
        c = angle_add(view_yaw, rand_range_signed(0.0f, 1.3962634f));
        b *= 0.020000001f;
        spark_velocity.x = fast_cos(c) * b;
        spark_velocity.y = fast_sin(c) * b;
        spark_velocity.z = 0.0f;
        b = rand_range(0.0f, 12.0f) * vars->scale;
        spark_velocity.z = b * 0.020000001f;
        vec_add_ba(&spark_velocity, &spark_velocity, drift);
        particle_spawn_sprite(&spark_pos, &spark_velocity, (rand_int(30, 50) * 5 + 2) / 6, vars->w54, n, 0x7F,
                          0x7F, a * 210000.0f, vars->scale * 2100.0f, 0.00584f, 3);
    }
    if (vars->h1C != 0) {
        s32 color;
        s32 c1;
        s32 c2;
        s32 c3;
        *(vu0_q *)&spark_velocity = 0;
        spark_velocity.z = vars->scale * 8.0f * 0.020000001f;
        *(vu0_q *)&spark_pos = *(vu0_q *)&spark_velocity;
        vec_add_ba(&spark_pos, &spark_pos, drift);
        color = vars->w5C;
        c2 = color >> 16;
        c1 = color >> 8;
        c3 = color >> 24;
        explosion_dome_spawn(vars->scale * 3.5f, moby, moby + 0x10, &spark_pos, 0xD, color & 0xFF, c1 & 0xFF, c2 & 0xFF, c3 & 0xFF);
    }
    if (0.0f < light_size) {
        spark_pos = *(vu0_v4 *)(moby + 0x10);
        spark_pos.w = vars->scale * 3.0f;
        if (sphere_in_view(&spark_pos, 0, 96.0f) > 0) {
            ExplosionLightTemplate *p = (ExplosionLightTemplate *)explosion_light_template;
            p->v20.y = light_size;
            p->v20.z = light_size;
            p->v20.x = light_size;
            light_moby_spawn((u8 *)p, moby + 0x10, 0, 0);
        }
    }
    if (0.0f < vars->f6C) {
        explosion_damage_00331230(moby, vars->f6C);
    }
}
/* localdecomp:end func_L01_00331230 */

/* localdecomp:start func_L01_00331D28 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_331D28;
typedef struct { V4_331D28 v; void *f10; s32 f14; u8 f18, f19; u16 f1A; f32 f1C; s32 f20; } ExplosionDamageRecord;
typedef struct { u8 p0[0x64]; s32 f64; f32 f68; } ExplosionDamageVars;
typedef struct { u8 p0[0x10]; u8 f10[0x58]; ExplosionDamageVars *f68; u8 p6C[0xAA - 0x6C]; u16 fAA; } ExplosionDamageMoby;
extern u8 zero_vector;
extern void vec_set_length(void *, void *, f32);
extern void ball_damage(void *, s32, s32, void *, f32);
/* Damages the mobys within the explosion's radius (pvars +0x68) by the given amount. */
void explosion_damage(ExplosionDamageMoby *moby, f32 damage) {
    ExplosionDamageRecord info;
    ExplosionDamageVars *vars;
    vars = moby->f68;
    info.f10 = moby;
    info.f14 = vars->f64;
    info.f1C = damage;
    info.f20 = 1;
    info.v = *(V4_331D28 *)&zero_vector;
    vec_set_length(&info, &info, 1.0f);
    info.v.w = 5627.9248046875f;
    { u8 b = 2; info.f18 = 3; info.f19 = b; }
    info.f1A = moby->fAA;
    ball_damage(moby->f10, 0, 0, &info, vars->f68);
}

/* localdecomp:end func_L01_00331D28 */

/* localdecomp:start func_L01_00331DD0 */
#include "vu0.h"
typedef struct { f32 inner, outer, brightness; u8 p0C[4]; s16 frame, duration, alpha, p16, ring, flash, p1C, beam; } ExplosionFlashVars;
typedef struct { vu0_v4 pos; u8 pad10[0x1D0 - 0x10]; vu0_v4 v1D0; u8 pad1E0[0x460 - 0x1E0]; } ExplosionViewCamera;
extern s16 screen_state_l01[];
extern s32 camera_active_index;
extern ExplosionViewCamera camera_transform[];
extern void packet_set_gs_register(long, long);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
extern void distortion_l01_quad_draw(vu0_v4 *, s32, f32, f32, f32, f32, f32, s32);
extern void gravity_direction(void *, void *, s32);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void fx_quad_draw(void *, void *, s32);

/* Draw callback of an explosion: a full-screen flash in the first two frames, a
   screen-distorting ring in the first ten frames, and a flare quad in front of the camera, each
   only if the explosion asks for it. */
void explosion_flash_draw(u8 *moby) {
    u8 packet[0x90] __attribute__((aligned(16)));
    vu0_v4 world_up, from_camera, rotated, center, side, up, temp;
    ExplosionFlashVars *vars = *(ExplosionFlashVars **)(moby + 0x68);
    f32 scale;
    u32 color;
    if (vars->flash != 0 && vars->duration - vars->frame < 2) {
        if (vars->alpha != 0) {
            packet_set_gs_register(0x42, 0x48);
            fx_screen_rect(0, screen_state_l01[0xA9], 0, screen_state_l01[0xA8], (s32)0x80808080);
        }
    }
    if (vars->ring != 0) {
        s32 remaining = vars->duration - vars->frame;
        if (remaining < 10) {
            distortion_l01_quad_draw((vu0_v4 *)(moby + 0x10), 0x3B,
                vars->inner + (vars->outer - vars->inner) * ((f32)remaining / 10.0f), 0.5f, 0.0f, 0.0f, 0.0f, 0);
        } else if ((u16)(vars->frame - 46) < 4) {
            distortion_l01_quad_draw((vu0_v4 *)(moby + 0x10), 0x3B,
                vars->inner + (vars->outer - vars->inner) * ((f32)(vars->frame - 45) / 10.0f), 0.5f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
    if (vars->beam != 0 && vars->alpha != 0) {
        gravity_direction(moby + 0x10, &world_up, 1);
        scale = (f32)vars->alpha * vars->brightness;
        fx_quad_setup(packet, 11, 4, 128);
        color = ((s32)(scale * 255.0f) << 24) | 0xFFFFFF;
        *(u32 *)(packet + 0x40) = *(u32 *)(packet + 0x44) = *(u32 *)(packet + 0x48) = *(u32 *)(packet + 0x4C) = color;
        *(f32 *)(packet + 0x50) = 0.0f;
        *(f32 *)(packet + 0x54) = 0.0f;
        *(f32 *)(packet + 0x58) = 0.0f;
        *(f32 *)(packet + 0x5C) = 1.0f;
        *(f32 *)(packet + 0x60) = 1.0f;
        *(f32 *)(packet + 0x64) = 0.0f;
        *(f32 *)(packet + 0x68) = 1.0f;
        *(f32 *)(packet + 0x6C) = 1.0f;
        vec_sub_ab(&from_camera, moby + 0x10, &camera_transform[camera_active_index].pos);
        vec_set_length(&rotated, &from_camera, 0.1f);
        vec_add_ba(&center, &camera_transform[camera_active_index].pos, &rotated);
        vec3_cross(&side, &from_camera, &world_up);
        vec_set_length(&side, &side, 0.075f);
        vec3_cross(&up, &side, &from_camera);
        vec_set_length(&up, &up, 0.075f);
        vec_add_ba(&temp, &center, &up);
        vec_add_ab(packet + 0x00, &temp, &side);
        vec_sub_ab(packet + 0x10, &temp, &side);
        vec_sub_ab(&temp, &center, &up);
        vec_add_ba(packet + 0x20, &temp, &side);
        vec_sub_ab(packet + 0x30, &temp, &side);
        fx_quad_draw(packet, 0, 0);
    }
}
/* localdecomp:end func_L01_00331DD0 */

/* localdecomp:start func_L01_00332160 */
typedef struct { f32 x, y; } DistortionQuadUv;
typedef struct {
    vu0_v4 pos[4];
    u32 col[4];
    DistortionQuadUv uv[4];
    u8 pad70[0x18];
    unsigned long tag;
} DistortionQuadPacket;
extern vu0_v4 billboard_quad_corners[];
extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void packet_set_gs_register(long, long);
extern void fx_quad_draw(void *, void *, s32);
extern void world_to_screen_uv(void *, f32 *, f32 *);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);

/* Draws a camera-facing quad textured with what is behind it on screen, which distorts the view.
   The floats give its size, shift towards the camera, roll and random texture jitter; the flag
   samples from 0.8 of the quad's area around its center. */
void distortion_l01_quad_draw(vu0_v4 *point, s32 texture, f32 size, f32 camera_shift, f32 roll, f32 f15, f32 jitter, s32 shrink)
{
    DistortionQuadPacket quad;
    vu0_v4 to_camera, right, up, center, vD0, vE0, vF0;
    s32 i, j, k, m;
    char buf[16];
    ExplosionViewCamera *camera;

    fx_quad_setup(&quad, texture, 1, 0x80);
    quad.tag = 0x800000004AUL;
    quad.col[3] = 0x80808080;
    quad.col[2] = 0x80808080;
    quad.col[1] = 0x80808080;
    quad.col[0] = 0x80808080;
    quad.uv[0].x = 0; quad.uv[0].y = 0;
    quad.uv[1].x = 0; quad.uv[1].y = 1.0f;
    quad.uv[2].x = 1.0f; quad.uv[2].y = 0;
    quad.uv[3].x = 1.0f; quad.uv[3].y = 1.0f;
    center = *point;
    vec_sub_ab(&to_camera, &camera_transform[camera_active_index].pos, &center);
    vec_set_length(&to_camera, &to_camera, 1.0f);
    camera = (ExplosionViewCamera *)&camera_transform[camera_active_index];
    vec3_cross(&right, &to_camera, &camera->v1D0);
    vec_set_length(&right, &right, 1.0f);
    vec3_cross(&up, &right, &to_camera);
    if (roll != 0.0f) {
        *(vu0_q *)&vD0 = 0;
        vD0.x = roll;
        mat3_from_euler_vu0(&vE0, &vD0);
        matrix_multiply(&to_camera, &to_camera, &vE0);
    }
    vec_scale(&vD0, &to_camera, camera_shift);
    vec_add_ab(&center, &center, &vD0);
    for (i = 0; i < 4; i++) {
        vec_scale(&quad.pos[i], &billboard_quad_corners[i], size);
        vec4_transform(&quad.pos[i], &quad.pos[i], &to_camera);
    }
    packet_set_gs_register(0x47, 0x31001);
    fx_quad_draw(&quad, 0, 0);
    if (shrink) {
        vE0 = quad.pos[0];
        for (j = 1; j < 4; j++) {
            vec_add_ba(&vE0, &vE0, &quad.pos[j]);
        }
        vec_scale(&vE0, &vE0, 0.25f);
        for (k = 0; k < 4; k++) {
            vec_sub_ba(&vF0, &quad.pos[k], &vE0);
            vec_scale(&vF0, &vF0, 0.8f);
            vec_add_ab(&vF0, &vE0, &vF0);
            world_to_screen_uv(&vF0, &quad.uv[k].x, &quad.uv[k].y);
            if (0.0f < jitter && rand_below(1) == 0) {
                f32 n = -jitter;
                quad.uv[k].x += rand_range(n, jitter);
                quad.uv[k].y += rand_range(n, jitter);
            }
            if (quad.uv[k].x > 1.0f) quad.uv[k].x = 1.0f; else if (quad.uv[k].x < 0.0f) quad.uv[k].x = 0.0f;
            if (quad.uv[k].y > 1.0f) quad.uv[k].y = 1.0f; else if (quad.uv[k].y < 0.0f) quad.uv[k].y = 0.0f;
        }
    } else {
        for (m = 0; m < 4; m++) {
            world_to_screen_uv(&quad.pos[m], &quad.uv[m].x, &quad.uv[m].y);
            if (rand_below(1) == 0) {
                f32 n = -jitter;
                quad.uv[m].x += rand_range(n, jitter);
                quad.uv[m].y += rand_range(n, jitter);
            }
            if (quad.uv[m].x > 1.0f) quad.uv[m].x = 1.0f; else if (quad.uv[m].x < 0.0f) quad.uv[m].x = 0.0f;
            if (quad.uv[m].y > 1.0f) quad.uv[m].y = 1.0f; else if (quad.uv[m].y < 0.0f) quad.uv[m].y = 0.0f;
        }
    }
    fx_quad_setup(&quad, -1, 1, 0x80);
    quad.tag = 0x8000000054UL;
    packet_set_gs_register(0x47, 0x53001);
    fx_quad_draw(&quad, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L01_00332160 */
