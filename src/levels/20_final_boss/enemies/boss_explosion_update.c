#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/20_final_boss/enemies/boss_explosion_update.h"

/* declared by functions of L20_003EE688.c, which this file was cut from */
extern void moby_remove(void *);

/* localdecomp:start func_L20_003EEB40 */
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
extern BossExplosionBurstCameraUs final_boss_game_camera[];
extern u8 final_boss_coll_hit_point[];
extern f32 random_offset_table_final_boss[];
extern u8 final_boss_particle_texture_lists[];
extern s32 random_offset_index_final_boss;
__asm__(".extern D_L20_001DF338, 4");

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
extern void boss_explosion_draw(u8 *);
extern void moby_remove(void *);

/* Update of the boss explosion: rides its carrier, spawns further glare, smoke, debris and
   sprite bursts at set values of its countdown, registers the draw callback and removes the moby
   when the countdown ends. */
void boss_explosion_update(u8 *moby) {
    vu0_v4 carry_delta;
    vu0_v4 v1;
    vu0_v4 v2;
    vu0_v4 v3;
    vu0_v4 v4;
    vu0_v4 v5;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 view_yaw;
    f32 a;
    f32 b;

    if (*(s32 *)(pvars + 0x38) != 0) {
        moby_carry_pose(moby, *(s32 *)(pvars + 0x38), moby + 0x10, moby + 0xF0, moby + 0x10, moby + 0xF0);
    }
    if (timer_tick_short(pvars + 0x10) == 0) {
        view_yaw = fast_atan2(final_boss_game_camera[current_view_index].pos.x - ((vu0_v4 *)(moby + 0x10))->x,
                            final_boss_game_camera[current_view_index].pos.y - ((vu0_v4 *)(moby + 0x10))->y);
        qzero(&carry_delta);
        if (*(s32 *)(pvars + 0x38) != 0) {
            moby_carry_delta(moby, *(s32 *)(pvars + 0x38), moby + 0x10, &carry_delta);
        }
        /* The counter values tested below are above the 50 that `boss_explosion_spawn` sets, so these
           bursts probably never fire; they look like 60 Hz frame numbers. */
        if (*(s16 *)(pvars + 0x10) == 0x3A) {
            s32 i;
            for (i = 0; i < *(s16 *)(pvars + 0x32); i++) {
                rand_direction(&v1, *(f32 *)(pvars + 0xC) * 0.3f, *(f32 *)(pvars + 0xC) * 0.40000004f);
                vec_add_ab(&v1, &v1, &carry_delta);
                particle_spawn_glare(moby + 0x10, &v1, (rand_int(0x19, 0x28) * 5 + 2) / 6, 0.00584f);
            }
        }
        if (*(s16 *)(pvars + 0x10) == 0x39) {
            s32 i;
            s32 k;
            s32 spin_sign = 1;
            for (i = 0; i < *(s32 *)(pvars + 0x2C); i++) {
                BossExplosionSmokeParticle *q;
                spin_sign = -spin_sign;
                k = (random_offset_index_final_boss + 1) % 44;
                v1.x = ((vu0_v4 *)(moby + 0x10))->x + random_offset_table_final_boss[k] * *(f32 *)(pvars + 0xC);
                random_offset_index_final_boss = k;
                k = (random_offset_index_final_boss + 1) % 44;
                v1.y = ((vu0_v4 *)(moby + 0x10))->y + random_offset_table_final_boss[k] * *(f32 *)(pvars + 0xC);
                random_offset_index_final_boss = k;
                k = (random_offset_index_final_boss + 1) % 44;
                v1.z = ((vu0_v4 *)(moby + 0x10))->z + random_offset_table_final_boss[k] * *(f32 *)(pvars + 0xC);
                random_offset_index_final_boss = k;
                a = rand_range(0.020000001f, 0.040000003f) * *(f32 *)(pvars + 0xC);
                b = rand_range_signed(0.0f, 1.3962634f);
                dir_from_angles(&v2, a, angle_add(view_yaw, rand_range_signed(0.0f, 1.5707964f)), b);
                vec_add_ab(&v2, &v2, &carry_delta);
                q = particle_spawn_smoke(&v1, 0.0f, 1.0f, 1.01f, *(f32 *)(pvars + 0xC) * 1.5f * 210000.0f, spin_sign, &v2,
                                      *(s32 *)(pvars + 0x58), 0);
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
        if (*(s16 *)(pvars + 0x10) == 0x38) {
            s32 i;
            for (i = 0; i < *(s16 *)(pvars + 0x30); i++) {
                a = rand_range(0.43633232f, 0.7853982f);
                b = rand_angle();
                dir_from_angles(&v1, rand_range(10.0f, 20.0f) * 0.020000001f * *(f32 *)(pvars + 0xC), b, a);
                vec_add_ab(&v1, &v1, &carry_delta);
                debris_piece_spawn(moby + 0x10, &v1, rand_int(100, 125), 2, 0, 1);
            }
        }
        if (*(s16 *)(pvars + 0x10) == 0x37 && *(s16 *)(pvars + 0x3C) != 0) {
            u8 *g;
            s32 i;
            a = rand_angle();
            rand_direction(&v1, 1.0f, 1.0f);
            vec_sub_ba(&v2, &final_boss_game_camera[current_view_index].pos, moby + 0x10);
            vec3_cross(&v3, &v2, &v1);
            vec_set_length(&v3, &v3, 1.0f);
            g = final_boss_particle_texture_lists;
            for (i = 0; i < 100; i++) {
                s32 n;
                u8 *e;
                n = rand_range_signed(2.0f, 5.0f);
                vec_rotate_axis(&v4, &v3, &v1, a);
                vec_set_length(&v4, &v4, *(f32 *)(pvars + 0xC) * 0.3f);
                e = particle_spawn_sprite(moby + 0x10, &v4, (rand_int(0x14, 0x1B) * 5 + 2) / 6,
                                      *(s32 *)(pvars + 0x60), n, 0x4F, 0, *(f32 *)(pvars + 0xC) * 231000.0f,
                                              *(f32 *)(pvars + 0xC) * 252000.02f, 0.0f, 1);
                if (e != 0) {
                    e[2] = **(u8 **)(g + 0x170);
                }
                a = angle_add(a, 0.06346652f);
            }
        }
        if (*(s16 *)(pvars + 0x10) == 0x36 && *(s16 *)(pvars + 0x16) != 0) {
            a = rand_angle();
            if (coll_sphere_push(moby + 0x10, 1.0f, 0x14, (u8 *)hero_moby) != 0) {
                v1 = *(vu0_v4 *)(final_boss_coll_hit_point + 0x20);
                v2 = *(vu0_v4 *)final_boss_coll_hit_point;
            } else {
                rand_direction(&v1, 1.0f, 1.0f);
                v2 = *(vu0_v4 *)(moby + 0x10);
            }
            vec_set_length(&v1, &v1, 0.05f);
            vec_add_ba(&v2, &v2, &v1);
            vec_set_length(&v1, &v1, 1.0f);
            vec_sub_ba(&v3, &final_boss_game_camera[current_view_index].pos, moby + 0x10);
            vec3_cross(&v4, &v3, &v1);
            vec_set_length(&v4, &v4, 1.0f);
            if (*(s16 *)(pvars + 0x36) != 0) {
                u8 *g = final_boss_particle_texture_lists;
                s32 i;
                for (i = 0; i < 100; i++) {
                    s32 n;
                    u8 *e;
                    n = rand_range_signed(2.0f, 5.0f);
                    vec_rotate_axis(&v5, &v4, &v1, a);
                    vec_set_length(&v5, &v5, rand_range(5.0f, 9.0f) * 0.020000001f * *(f32 *)(pvars + 0xC));
                    if (i % 3 == 0) {
                        e = particle_spawn_sprite(&v2, &v5, (rand_int(0x14, 0x1B) * 5 + 2) / 6,
                                              *(s32 *)(pvars + 0x60), n, 0x4F, 0, *(f32 *)(pvars + 0xC) * 231000.0f,
                                              *(f32 *)(pvars + 0xC) * 252000.02f, 0.0f, 1);
                        if (e != 0) {
                            e[2] = **(u8 **)(g + 0x170);
                        }
                    }
                    a = angle_add(a, 0.06346652f);
                }
            } else {
                u8 *g = final_boss_particle_texture_lists;
                s32 i;
                for (i = 0; i < 100; i++) {
                    s32 n;
                    u8 *e;
                    n = rand_range_signed(2.0f, 5.0f);
                    vec_rotate_axis(&v5, &v4, &v1, a);
                    vec_set_length(&v5, &v5, *(f32 *)(pvars + 0xC) * 0.3f);
                    e = particle_spawn_sprite(&v2, &v5, (rand_int(0x14, 0x1B) * 5 + 2) / 6,
                                          *(s32 *)(pvars + 0x60), n, 0x4F, 0, *(f32 *)(pvars + 0xC) * 231000.0f,
                                              *(f32 *)(pvars + 0xC) * 252000.02f, 0.0f, 1);
                    if (e != 0) {
                        e[2] = **(u8 **)(g + 0x170);
                    }
                    a = angle_add(a, 0.06346652f);
                }
            }
        }
        timer_tick_short(pvars + 0x14);
        draw_callback_add(boss_explosion_draw, moby);
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L20_003EEB40 */

/* localdecomp:start func_L20_003EF550 */
#include "vu0.h"

__asm__(".extern D_L20_001DF338, 4");
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 sphere_in_view(void *, s32, f32);
extern void light_moby_spawn(u8 *, u8 *, s32, s32);
extern void boss_explosion_damage(u8 *, f32);
extern u8 boss_explosion_light_template[];

typedef struct {
    u8 pad0[0xC];
    f32 scale;
    u8 pad10[0x20 - 0x10];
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
    u8 pad58[0x6C - 0x58];
    f32 f6C;
} BossExplosionBurstVarsUs;

typedef struct {
    u8 pad0[0x20];
    vu0_v4 v20;
} BossExplosionLightTemplate;

/* The explosion's first burst: flame particles at the center, then the fire, smoke and spark
   sprites counted in the pvars, an effect of size `effect_scale` if it is in view, and area
   damage if the damage is above 0. */
void boss_explosion_burst(u8 *moby, void *up, vu0_v4 *base_velocity, f32 effect_scale) {
    vu0_v4 position;
    vu0_v4 velocity;
    BossExplosionBurstVarsUs *pvars = *(BossExplosionBurstVarsUs **)(moby + 0x68);
    u8 *particle;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 t;
    f32 view_yaw;
    f32 size;
    f32 speed;
    f32 yaw;
    f32 sx;
    f32 sy;

    sx = pvars->scale * 3.0f * 210000.0f;
    sy = pvars->scale * 4.5f * 210000.0f;
    particle = particle_spawn_flame(moby + 0x10, base_velocity, 0x19, pvars->w40, 0, 0x64, 0,
                          sx, sy, 0, 0.0f);
    if (particle != 0) {
        particle[2] = **(u8 **)(final_boss_particle_texture_lists + 0x170);
    }
    particle = particle_spawn_flame(moby + 0x10, base_velocity, 0x19, pvars->w44, 0, 0x64, 0,
                          sx, sy, 0, 0.0f);
    if (particle != 0) {
        particle[3] = 0x44;
        particle[2] = **(u8 **)(final_boss_particle_texture_lists + 0x170);
    }
    for (i = 0; i < 2; i++) {
        u8 *g = final_boss_particle_texture_lists;
        particle = particle_spawn_flame(moby + 0x10, base_velocity, 0x19, pvars->w40, 0, 0x7F, 0,
                              sx, sy, 0, 0.0f);
        if (particle != 0) {
            particle[2] = (*(u8 **)(g + 0x170))[5];
        }
    }
    for (j = 0; j < 2; j++) {
        u8 *g = final_boss_particle_texture_lists;
        particle = particle_spawn_flame(moby + 0x10, base_velocity, 0x19, pvars->w40, 0, 0x7F, 0,
                              sx, sy, 0, 0.0f);
        if (particle != 0) {
            particle[2] = (*(u8 **)(g + 0x170))[6];
        }
    }
    view_yaw = fast_atan2(final_boss_game_camera[current_view_index].pos.x - ((vu0_v4 *)(moby + 0x10))->x,
                        final_boss_game_camera[current_view_index].pos.y - ((vu0_v4 *)(moby + 0x10))->y);
    for (k = 0; k < pvars->n20; k++) {
        s32 n;
        u8 *q;

        n = rand_range_signed(2.0f, 5.0f);
        random_offset_index_final_boss = (random_offset_index_final_boss + 1) % 44;
        position.x = ((vu0_v4 *)(moby + 0x10))->x + random_offset_table_final_boss[random_offset_index_final_boss] * 0.1f * pvars->scale;
        random_offset_index_final_boss = (random_offset_index_final_boss + 1) % 44;
        position.y = ((vu0_v4 *)(moby + 0x10))->y + random_offset_table_final_boss[random_offset_index_final_boss] * 0.1f * pvars->scale;
        random_offset_index_final_boss = (random_offset_index_final_boss + 1) % 44;
        position.z = ((vu0_v4 *)(moby + 0x10))->z + random_offset_table_final_boss[random_offset_index_final_boss] * 0.1f * pvars->scale;
        size = rand_range(0.6f, 1.0f) * pvars->scale;
        speed = rand_range(9.0f, 12.0f) * pvars->scale;
        yaw = angle_add(view_yaw, rand_range_signed(0.0f, 1.3962634f));
        speed *= 0.020000001f;
        velocity.x = fast_cos(yaw) * speed;
        velocity.y = fast_sin(yaw) * speed;
        velocity.z = 0.0f;
        speed = rand_range(0.0f, 12.0f) * pvars->scale;
        velocity.z = speed * 0.020000001f;
        vec_add_ba(&velocity, &velocity, base_velocity);
        q = particle_spawn_sprite(&position, &velocity, (rand_int(30, 50) * 5 + 2) / 6, pvars->w48, n, 0x7F,
                              0x7F, size * 210000.0f, pvars->scale * 0.01f * 210000.0f, 0.00584f, 1);
        if (q != 0) {
            u8 *g = final_boss_particle_texture_lists;
            q[3] = 0x44;
            q[2] = **(u8 **)(g + 0xD4);
        }
        n *= -2;
        q = particle_spawn_sprite(&position, &velocity, (rand_int(30, 50) * 5 + 2) / 6, pvars->w4C, n, 0x30,
                              0x30, size * 6.0f * 210000.0f, pvars->scale * 0.02f * 210000.0f, 0.00584f, 0);
        if (q != 0) {
            u8 *g = final_boss_particle_texture_lists;
            q[3] = 0x44;
            q[2] = **(u8 **)(g + 0xD4);
        }
    }
    for (m = 0; m < pvars->n24; m++) {
        s32 n;

        n = rand_range_signed(2.0f, 5.0f);
        random_offset_index_final_boss = (random_offset_index_final_boss + 1) % 44;
        position.x = ((vu0_v4 *)(moby + 0x10))->x + random_offset_table_final_boss[random_offset_index_final_boss] * 0.1f * pvars->scale;
        random_offset_index_final_boss = (random_offset_index_final_boss + 1) % 44;
        position.y = ((vu0_v4 *)(moby + 0x10))->y + random_offset_table_final_boss[random_offset_index_final_boss] * 0.1f * pvars->scale;
        random_offset_index_final_boss = (random_offset_index_final_boss + 1) % 44;
        position.z = ((vu0_v4 *)(moby + 0x10))->z + random_offset_table_final_boss[random_offset_index_final_boss] * 0.1f * pvars->scale;
        size = rand_range(0.75f, 1.5f) * pvars->scale;
        speed = rand_range(9.0f, 12.0f) * pvars->scale;
        yaw = angle_add(view_yaw, rand_range_signed(0.0f, 1.3962634f));
        speed *= 0.020000001f;
        velocity.x = fast_cos(yaw) * speed;
        velocity.y = fast_sin(yaw) * speed;
        velocity.z = 0.0f;
        speed = rand_range(0.0f, 12.0f) * pvars->scale;
        velocity.z = speed * 0.020000001f;
        vec_add_ba(&velocity, &velocity, base_velocity);
        particle_spawn_sprite(&position, &velocity, (rand_int(30, 50) * 5 + 2) / 6, pvars->w50, n, 0x7F,
                          0x7F, size * 210000.0f, pvars->scale * 0.01f * 210000.0f, 0.00584f, 5);
    }
    for (t = 0; t < pvars->n28; t++) {
        s32 n;

        n = rand_range_signed(2.0f, 5.0f);
        random_offset_index_final_boss = (random_offset_index_final_boss + 1) % 44;
        position.x = ((vu0_v4 *)(moby + 0x10))->x + random_offset_table_final_boss[random_offset_index_final_boss] * 0.1f * pvars->scale;
        random_offset_index_final_boss = (random_offset_index_final_boss + 1) % 44;
        position.y = ((vu0_v4 *)(moby + 0x10))->y + random_offset_table_final_boss[random_offset_index_final_boss] * 0.1f * pvars->scale;
        random_offset_index_final_boss = (random_offset_index_final_boss + 1) % 44;
        position.z = ((vu0_v4 *)(moby + 0x10))->z + random_offset_table_final_boss[random_offset_index_final_boss] * 0.1f * pvars->scale;
        size = rand_range(0.6f, 1.0f) * pvars->scale;
        speed = rand_range(9.0f, 12.0f) * pvars->scale;
        yaw = angle_add(view_yaw, rand_range_signed(0.0f, 1.3962634f));
        speed *= 0.020000001f;
        velocity.x = fast_cos(yaw) * speed;
        velocity.y = fast_sin(yaw) * speed;
        velocity.z = 0.0f;
        speed = rand_range(0.0f, 12.0f) * pvars->scale;
        velocity.z = speed * 0.020000001f;
        vec_add_ba(&velocity, &velocity, base_velocity);
        particle_spawn_sprite(&position, &velocity, (rand_int(30, 50) * 5 + 2) / 6, pvars->w54, n, 0x7F,
                          0x7F, size * 210000.0f, pvars->scale * 2100.0f, 0.00584f, 3);
    }
    if (0.0f < effect_scale) {
        position = *(vu0_v4 *)(moby + 0x10);
        position.w = pvars->scale * 3.0f;
        if (sphere_in_view(&position, 0, 96.0f) > 0) {
            BossExplosionLightTemplate *p = (BossExplosionLightTemplate *)boss_explosion_light_template;
            p->v20.y = effect_scale;
            p->v20.z = effect_scale;
            p->v20.x = effect_scale;
            light_moby_spawn((u8 *)p, moby + 0x10, 0, 0);
        }
    }
    if (0.0f < pvars->f6C) {
        boss_explosion_damage(moby, pvars->f6C);
    }
}
/* localdecomp:end func_L20_003EF550 */

/* localdecomp:start func_L20_003EFFE0 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z, w;
    u8 *obj;
    s32 f14;
    u8 b18, b19;
    u16 h1A;
    f32 f1C;
    s32 w20;
} BossExplosionDamageInfo;

extern u128_t final_boss_zero_vector __attribute__((section(".sdata")));
extern void vec_set_length(void *, void *, f32);
extern void ball_damage(void *, s32, void *, void *, f32);

/* Damages what is within the explosion's damage radius (pvars +0x68) with the given damage and
   the flags at pvars +0x64. */
void boss_explosion_damage(u8 *moby, f32 damage) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    BossExplosionDamageInfo damage_info;

    damage_info.obj = moby;
    damage_info.f14 = *(s32 *)(pvars + 0x64);
    damage_info.f1C = damage;
    damage_info.w20 = 1;
    *(u128_t *)&damage_info = final_boss_zero_vector;
    vec_set_length(&damage_info, &damage_info, 1.0f);
    {
    s32 mode = 2;
    damage_info.w = 5627.9248046875f;
    damage_info.b18 = 3;
    damage_info.b19 = mode;
    }
    damage_info.h1A = *(u16 *)(moby + 0xAA);
    ball_damage(moby + 0x10, 0, 0, &damage_info, *(f32 *)(pvars + 0x68));
}
/* localdecomp:end func_L20_003EFFE0 */

/* localdecomp:start func_L20_003F0088 */
typedef struct { f32 inner, outer, brightness; u8 p0C[4]; s16 frame, duration, alpha, p16, ring, flash, p1C, glow; } BossExplosionDrawPvars;
extern s16 screen_state_l01[];
extern void packet_set_gs_register(long, long);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
extern void screen_warp_billboard_draw_003F0088(vu0_v4 *, s32, f32, f32, f32, f32, f32, s32);
extern void gravity_direction(void *, void *, s32);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void fx_quad_draw(void *, s32, s32);

/* Draw callback of the boss explosion: a full-screen flash, a warping shock ring and a fading
   glow quad facing the camera, each as enabled in the pvars. */
void boss_explosion_draw(u8 *moby) {
    u8 quad[0x90] __attribute__((aligned(16)));
    vu0_v4 level_up, from_camera, near_offset, center, side, up, temp;
    BossExplosionDrawPvars *pvars = *(BossExplosionDrawPvars **)(moby + 0x68);
    f32 scale;
    u32 color;
    if (pvars->flash != 0 && pvars->duration - pvars->frame < 2) {
        if (pvars->alpha != 0) {
            packet_set_gs_register(0x42, 0x48);
            fx_screen_rect(0, screen_state_l01[0xA9], 0, screen_state_l01[0xA8], (s32)0x80808080);
        }
    }
    if (pvars->ring != 0) {
        s32 remaining = pvars->duration - pvars->frame;
        if (remaining < 10) {
            screen_warp_billboard_draw_003F0088((vu0_v4 *)(moby + 0x10), 0x3B,
                pvars->inner + (pvars->outer - pvars->inner) * ((f32)remaining / 10.0f), 0.5f, 0.0f, 0.0f, 0.0f, 0);
        } else if ((u16)(pvars->frame - 46) < 4) {
            screen_warp_billboard_draw_003F0088((vu0_v4 *)(moby + 0x10), 0x3B,
                pvars->inner + (pvars->outer - pvars->inner) * ((f32)(pvars->frame - 45) / 10.0f), 0.5f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
    if (pvars->glow != 0 && pvars->alpha != 0) {
        gravity_direction(moby + 0x10, &level_up, 1);
        scale = (f32)pvars->alpha * pvars->brightness;
        fx_quad_setup(quad, 11, 4, 128);
        color = ((s32)(scale * 255.0f) << 24) | 0xFFFFFF;
        *(u32 *)(quad + 0x40) = *(u32 *)(quad + 0x44) = *(u32 *)(quad + 0x48) = *(u32 *)(quad + 0x4C) = color;
        *(f32 *)(quad + 0x50) = 0.0f;
        *(f32 *)(quad + 0x54) = 0.0f;
        *(f32 *)(quad + 0x58) = 0.0f;
        *(f32 *)(quad + 0x5C) = 1.0f;
        *(f32 *)(quad + 0x60) = 1.0f;
        *(f32 *)(quad + 0x64) = 0.0f;
        *(f32 *)(quad + 0x68) = 1.0f;
        *(f32 *)(quad + 0x6C) = 1.0f;
        vec_sub_ab(&from_camera, moby + 0x10, &final_boss_game_camera[current_view_index].pos);
        vec_set_length(&near_offset, &from_camera, 0.1f);
        vec_add_ba(&center, &final_boss_game_camera[current_view_index].pos, &near_offset);
        vec3_cross(&side, &from_camera, &level_up);
        vec_set_length(&side, &side, 0.075f);
        vec3_cross(&up, &side, &from_camera);
        vec_set_length(&up, &up, 0.075f);
        vec_add_ba(&temp, &center, &up);
        vec_add_ab(quad + 0x00, &temp, &side);
        vec_sub_ab(quad + 0x10, &temp, &side);
        vec_sub_ab(&temp, &center, &up);
        vec_add_ba(quad + 0x20, &temp, &side);
        vec_sub_ab(quad + 0x30, &temp, &side);
        fx_quad_draw(quad, 0, 0);
    }
}
/* localdecomp:end func_L20_003F0088 */

/* localdecomp:start func_L20_003F0418 */
#include "vu0.h"
typedef struct { f32 x, y; } ScreenWarpQuadUv;
typedef struct {
    vu0_v4 pos[4];
    u32 col[4];
    ScreenWarpQuadUv uv[4];
    u8 pad70[0x18];
    unsigned long tag;
} ScreenWarpQuadPacket;
typedef struct { vu0_v4 pos; u8 pad10[0x1D0 - 0x10]; vu0_v4 v1D0; u8 pad1E0[0x460 - 0x1E0]; } ScreenWarpCamera;
extern s32 current_view_index;
extern vu0_v4 billboard_quad_corners[];
extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void packet_set_gs_register(long, long);
extern void fx_quad_draw(void *, s32, s32);
extern void world_to_screen_uv(void *, f32 *, f32 *);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);

/* Draws a camera-facing quad of the given size at a world point, moved `toward_camera` units and
   rolled by `roll`, then draws it again textured with the screen behind it, which warps the
   view. With `magnify` the screen is sampled from 80% of the way out from the center; `jitter`
   randomly shifts the sample points. */
void screen_warp_billboard_draw(vu0_v4 *position, s32 texture, s32 magnify, f32 size, f32 toward_camera, f32 roll, f32 f15, f32 jitter)
{
    ScreenWarpQuadPacket quad;
    vu0_v4 axis_forward, axis_side, axis_up, center, offset, vE0, corner;
    s32 i, j, k, m;
    char buf[16];
    ScreenWarpCamera *camera;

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
    center = *position;
    vec_sub_ab(&axis_forward, &final_boss_game_camera[current_view_index].pos, &center);
    vec_set_length(&axis_forward, &axis_forward, 1.0f);
    camera = (ScreenWarpCamera *)&final_boss_game_camera[current_view_index];
    vec3_cross(&axis_side, &axis_forward, &camera->v1D0);
    vec_set_length(&axis_side, &axis_side, 1.0f);
    vec3_cross(&axis_up, &axis_side, &axis_forward);
    if (roll != 0.0f) {
        *(vu0_q *)&offset = 0;
        offset.x = roll;
        /* vE0 first holds the roll matrix and is later reused as the quad's centroid. */
        mat3_from_euler_vu0(&vE0, &offset);
        matrix_multiply(&axis_forward, &axis_forward, &vE0);
    }
    vec_scale(&offset, &axis_forward, toward_camera);
    vec_add_ab(&center, &center, &offset);
    for (i = 0; i < 4; i++) {
        vec_scale(&quad.pos[i], &billboard_quad_corners[i], size);
        vec4_transform(&quad.pos[i], &quad.pos[i], &axis_forward);
    }
    packet_set_gs_register(0x47, 0x31001);
    fx_quad_draw(&quad, 0, 0);
    if (magnify) {
        vE0 = quad.pos[0];
        for (j = 1; j < 4; j++) {
            vec_add_ba(&vE0, &vE0, &quad.pos[j]);
        }
        vec_scale(&vE0, &vE0, 0.25f);
        for (k = 0; k < 4; k++) {
            vec_sub_ba(&corner, &quad.pos[k], &vE0);
            vec_scale(&corner, &corner, 0.8f);
            vec_add_ab(&corner, &vE0, &corner);
            world_to_screen_uv(&corner, &quad.uv[k].x, &quad.uv[k].y);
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
/* localdecomp:end func_L20_003F0418 */

/* localdecomp:start func_L20_003F0960 */
extern s32 timer_tick(void *);
extern void moby_remove(void *);

/* Removes the moby when the timer in its first pvars word runs out; until then copies the
   timer's low byte to moby +0x23, probably its opacity, so it fades. */
void moby_fade_timer_update(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (timer_tick(pvars) != 0) {
        moby_remove(moby);
        return;
    }
    moby[0x23] = pvars[0];
}
/* localdecomp:end func_L20_003F0960 */
