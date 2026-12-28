#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/20_final_boss/enemies/boss_explosion_update.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/final_boss_records.h"
#include "structs/aquatos_records.h"
#include "structs/globals_enemies.h"
#include "structs/enemies_types.h"
#include "structs/particle.h"

/* declared by functions of L20_003EE688.c, which this file was cut from */
extern void moby_remove(void *);

/* localdecomp:start func_L20_003EEB40 */
#include "vu0.h"


extern s32 current_view_index;
extern s32 hero_moby __attribute__((section(".data")));
extern struct FinalBossGameCamera final_boss_game_camera[];
extern u8 final_boss_coll_hit_point[];
extern f32 random_offset_table_final_boss[];
extern u8 final_boss_particle_texture_lists[];
extern s32 random_offset_index_final_boss;
__asm__(".extern D_L20_001DF338, 4");

extern s32 moby_carry_pose(struct Moby *, s32, u8 *, u8 *, u8 *, u8 *);
extern s32 timer_tick_short(void *);
extern f32 fast_atan2(f32, f32);
extern void moby_carry_delta(struct Moby *, s32, u8 *, void *);
extern void rand_direction(void *, f32, f32);
extern s32 rand_int(s32, s32);
extern struct Particle *particle_spawn_glare(void *, void *, s32, f32);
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
extern struct Particle *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 coll_sphere_push(void *, f32, s32, u8 *);
extern void draw_callback_add(void *, void *);
extern void boss_explosion_draw(struct Moby *);


typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ vu0_v4 unk_20;
} FinalBossCollHitPointData;


/* Update of the boss explosion: rides its carrier, spawns further glare, smoke, debris and
   sprite bursts at set values of its countdown, registers the draw callback and removes the moby
   when the countdown ends. */
void boss_explosion_update(struct Moby *moby) {
    vu0_v4 carry_delta;
    vu0_v4 v1;
    vu0_v4 v2;
    vu0_v4 v3;
    vu0_v4 v4;
    vu0_v4 v5;
    struct BossExplosionVars *pvars = moby->pvar;
    f32 view_yaw;
    f32 a;
    f32 b;

    if (pvars->platform != 0) {
        moby_carry_pose(moby, pvars->platform, &moby->position, &moby->rotation, &moby->position, &moby->rotation);
    }
    if (timer_tick_short(&pvars->timer) == 0) {
        view_yaw = fast_atan2(final_boss_game_camera[current_view_index].pos.x - moby->position.x,
                            final_boss_game_camera[current_view_index].pos.y - moby->position.y);
        qzero(&carry_delta);
        if (pvars->platform != 0) {
            moby_carry_delta(moby, pvars->platform, &moby->position, &carry_delta);
        }
        /* The counter values tested below are above the 50 that `boss_explosion_spawn` sets, so these
           bursts probably never fire; they look like 60 Hz frame numbers. */
        if (pvars->timer == 0x3A) {
            s32 i;
            for (i = 0; i < pvars->unk_32; i++) {
                rand_direction(&v1, pvars->unk_0C * 0.3f, pvars->unk_0C * 0.40000004f);
                vec_add_ab(&v1, &v1, &carry_delta);
                particle_spawn_glare(&moby->position, &v1, (rand_int(0x19, 0x28) * 5 + 2) / 6, 0.00584f);
            }
        }
        if (pvars->timer == 0x39) {
            s32 i;
            s32 k;
            s32 spin_sign = 1;
            for (i = 0; i < pvars->unk_2C; i++) {
                BossExplosionSmokeParticle *q;
                spin_sign = -spin_sign;
                k = (random_offset_index_final_boss + 1) % 44;
                v1.x = moby->position.x + random_offset_table_final_boss[k] * pvars->unk_0C;
                random_offset_index_final_boss = k;
                k = (random_offset_index_final_boss + 1) % 44;
                v1.y = moby->position.y + random_offset_table_final_boss[k] * pvars->unk_0C;
                random_offset_index_final_boss = k;
                k = (random_offset_index_final_boss + 1) % 44;
                v1.z = moby->position.z + random_offset_table_final_boss[k] * pvars->unk_0C;
                random_offset_index_final_boss = k;
                a = rand_range(0.020000001f, 0.040000003f) * pvars->unk_0C;
                b = rand_range_signed(0.0f, 1.3962634f);
                dir_from_angles(&v2, a, angle_add(view_yaw, rand_range_signed(0.0f, 1.5707964f)), b);
                vec_add_ab(&v2, &v2, &carry_delta);
                q = particle_spawn_smoke(&v1, 0.0f, 1.0f, 1.01f, pvars->unk_0C * 1.5f * 210000.0f, spin_sign, &v2,
                                      pvars->grow_max, 0);
                if (q != 0) {
                    BossExplosionSmokeState *p;
                    q->unk_0A = (rand_int(0x28, 0x46) * 5 + 2) / 6;
                    q->unk_09 = 0x44;
                    p = &q->sub;
                    p->unk_04 = 3;
                    p->unk_1C = (rand_int(1, 10) * 5 + 2) / 6;
                    p->unk_0A = 0x40;
                    p->unk_0B = q->unk_0A;
                }
            }
        }
        if (pvars->timer == 0x38) {
            s32 i;
            for (i = 0; i < pvars->unk_30; i++) {
                a = rand_range(0.43633232f, 0.7853982f);
                b = rand_angle();
                dir_from_angles(&v1, rand_range(10.0f, 20.0f) * 0.020000001f * pvars->unk_0C, b, a);
                vec_add_ab(&v1, &v1, &carry_delta);
                debris_piece_spawn(&moby->position, &v1, rand_int(100, 125), 2, 0, 1);
            }
        }
        if (pvars->timer == 0x37 && pvars->unk_3C != 0) {
            u8 *g;
            s32 i;
            a = rand_angle();
            rand_direction(&v1, 1.0f, 1.0f);
            vec_sub_ba(&v2, &final_boss_game_camera[current_view_index].pos, &moby->position);
            vec3_cross(&v3, &v2, &v1);
            vec_set_length(&v3, &v3, 1.0f);
            g = final_boss_particle_texture_lists;
            for (i = 0; i < 100; i++) {
                s32 n;
                struct Particle *e;
                n = rand_range_signed(2.0f, 5.0f);
                vec_rotate_axis(&v4, &v3, &v1, a);
                vec_set_length(&v4, &v4, pvars->unk_0C * 0.3f);
                e = particle_spawn_sprite(&moby->position, &v4, (rand_int(0x14, 0x1B) * 5 + 2) / 6,
                                      pvars->color, n, 0x4F, 0, pvars->unk_0C * 231000.0f,
                                              pvars->unk_0C * 252000.02f, 0.0f, 1);
                if (e != 0) {
                    e->texture = *((BossExplosionUpdateData *)g)->unk_170;
                }
                a = angle_add(a, 0.06346652f);
            }
        }
        if (pvars->timer == 0x36 && pvars->unk_16 != 0) {
            a = rand_angle();
            if (coll_sphere_push(&moby->position, 1.0f, 0x14, (u8 *)hero_moby) != 0) {
                v1 = *(vu0_v4 *)&((FinalBossCollHitPointData *)final_boss_coll_hit_point)->unk_20;
                v2 = *(vu0_v4 *)final_boss_coll_hit_point;
            } else {
                rand_direction(&v1, 1.0f, 1.0f);
                v2 = moby->position;
            }
            vec_set_length(&v1, &v1, 0.05f);
            vec_add_ba(&v2, &v2, &v1);
            vec_set_length(&v1, &v1, 1.0f);
            vec_sub_ba(&v3, &final_boss_game_camera[current_view_index].pos, &moby->position);
            vec3_cross(&v4, &v3, &v1);
            vec_set_length(&v4, &v4, 1.0f);
            if (pvars->unk_36 != 0) {
                u8 *g = final_boss_particle_texture_lists;
                s32 i;
                for (i = 0; i < 100; i++) {
                    s32 n;
                    struct Particle *e;
                    n = rand_range_signed(2.0f, 5.0f);
                    vec_rotate_axis(&v5, &v4, &v1, a);
                    vec_set_length(&v5, &v5, rand_range(5.0f, 9.0f) * 0.020000001f * pvars->unk_0C);
                    if (i % 3 == 0) {
                        e = particle_spawn_sprite(&v2, &v5, (rand_int(0x14, 0x1B) * 5 + 2) / 6,
                                              pvars->color, n, 0x4F, 0, pvars->unk_0C * 231000.0f,
                                              pvars->unk_0C * 252000.02f, 0.0f, 1);
                        if (e != 0) {
                            e->texture = *((BossExplosionUpdateData *)g)->unk_170;
                        }
                    }
                    a = angle_add(a, 0.06346652f);
                }
            } else {
                u8 *g = final_boss_particle_texture_lists;
                s32 i;
                for (i = 0; i < 100; i++) {
                    s32 n;
                    struct Particle *e;
                    n = rand_range_signed(2.0f, 5.0f);
                    vec_rotate_axis(&v5, &v4, &v1, a);
                    vec_set_length(&v5, &v5, pvars->unk_0C * 0.3f);
                    e = particle_spawn_sprite(&v2, &v5, (rand_int(0x14, 0x1B) * 5 + 2) / 6,
                                          pvars->color, n, 0x4F, 0, pvars->unk_0C * 231000.0f,
                                              pvars->unk_0C * 252000.02f, 0.0f, 1);
                    if (e != 0) {
                        e->texture = *((BossExplosionUpdateData *)g)->unk_170;
                    }
                    a = angle_add(a, 0.06346652f);
                }
            }
        }
        timer_tick_short(pvars->unk_14);
        draw_callback_add(boss_explosion_draw, moby);
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L20_003EEB40 */

/* localdecomp:start func_L20_003EF550 */
#include "vu0.h"

__asm__(".extern D_L20_001DF338, 4");
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 sphere_in_view(void *, s32, f32);
extern void light_moby_spawn(u8 *, u8 *, s32, s32);
extern void boss_explosion_damage(struct Moby *, f32);
extern u8 boss_explosion_light_template[];


typedef struct {
    u8 pad0[0x20];
    vu0_v4 unk_20;
} BossExplosionLightTemplate;

typedef struct {
    /* 0x000 */ u8 pad_00[0x170];
    /* 0x170 */ u8 *unk_170;
} FinalBossParticleTextureListsData;


/* The explosion's first burst: flame particles at the center, then the fire, smoke and spark
   sprites counted in the pvars, an effect of size `effect_scale` if it is in view, and area
   damage if the damage is above 0. */
void boss_explosion_burst(struct Moby *moby, void *up, vu0_v4 *base_velocity, f32 effect_scale) {
    vu0_v4 position;
    vu0_v4 velocity;
    struct BossExplosionBurstVars *pvars = moby->pvar;
    struct Particle *particle;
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
    particle = particle_spawn_flame(&moby->position, base_velocity, 0x19, pvars->color_40, 0, 0x64, 0,
                          sx, sy, 0, 0.0f);
    if (particle != 0) {
        particle->texture = *((FinalBossParticleTextureListsData *)final_boss_particle_texture_lists)->unk_170;
    }
    particle = particle_spawn_flame(&moby->position, base_velocity, 0x19, pvars->color_44, 0, 0x64, 0,
                          sx, sy, 0, 0.0f);
    if (particle != 0) {
        particle->blend = 0x44;
        particle->texture = **(u8 **)&((FinalBossParticleTextureListsData *)final_boss_particle_texture_lists)->unk_170;
    }
    for (i = 0; i < 2; i++) {
        struct FinalBossParticleTextureLists *g = (struct FinalBossParticleTextureLists *)final_boss_particle_texture_lists;
        particle = particle_spawn_flame(&moby->position, base_velocity, 0x19, pvars->color_40, 0, 0x7F, 0,
                              sx, sy, 0, 0.0f);
        if (particle != 0) {
            particle->texture = (((u8 *)g->unk_170))[5];
        }
    }
    for (j = 0; j < 2; j++) {
        struct FinalBossParticleTextureLists *g = (struct FinalBossParticleTextureLists *)final_boss_particle_texture_lists;
        particle = particle_spawn_flame(&moby->position, base_velocity, 0x19, pvars->color_40, 0, 0x7F, 0,
                              sx, sy, 0, 0.0f);
        if (particle != 0) {
            particle->texture = (((u8 *)g->unk_170))[6];
        }
    }
    view_yaw = fast_atan2(final_boss_game_camera[current_view_index].pos.x - moby->position.x,
                        final_boss_game_camera[current_view_index].pos.y - moby->position.y);
    for (k = 0; k < pvars->unk_20; k++) {
        s32 n;
        struct Particle *q;

        n = rand_range_signed(2.0f, 5.0f);
        random_offset_index_final_boss = (random_offset_index_final_boss + 1) % 44;
        position.x = moby->position.x + random_offset_table_final_boss[random_offset_index_final_boss] * 0.1f * pvars->scale;
        random_offset_index_final_boss = (random_offset_index_final_boss + 1) % 44;
        position.y = moby->position.y + random_offset_table_final_boss[random_offset_index_final_boss] * 0.1f * pvars->scale;
        random_offset_index_final_boss = (random_offset_index_final_boss + 1) % 44;
        position.z = moby->position.z + random_offset_table_final_boss[random_offset_index_final_boss] * 0.1f * pvars->scale;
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
        q = particle_spawn_sprite(&position, &velocity, (rand_int(30, 50) * 5 + 2) / 6, pvars->color_48, n, 0x7F,
                              0x7F, size * 210000.0f, pvars->scale * 0.01f * 210000.0f, 0.00584f, 1);
        if (q != 0) {
            struct FinalBossParticleTextureLists *g = (struct FinalBossParticleTextureLists *)final_boss_particle_texture_lists;
            q->blend = 0x44;
            q->texture = *(u8 *)g->unk_D4;
        }
        n *= -2;
        q = particle_spawn_sprite(&position, &velocity, (rand_int(30, 50) * 5 + 2) / 6, pvars->color_4C, n, 0x30,
                              0x30, size * 6.0f * 210000.0f, pvars->scale * 0.02f * 210000.0f, 0.00584f, 0);
        if (q != 0) {
            struct FinalBossParticleTextureLists *g = (struct FinalBossParticleTextureLists *)final_boss_particle_texture_lists;
            q->blend = 0x44;
            q->texture = *(u8 *)g->unk_D4;
        }
    }
    for (m = 0; m < pvars->unk_24; m++) {
        s32 n;

        n = rand_range_signed(2.0f, 5.0f);
        random_offset_index_final_boss = (random_offset_index_final_boss + 1) % 44;
        position.x = moby->position.x + random_offset_table_final_boss[random_offset_index_final_boss] * 0.1f * pvars->scale;
        random_offset_index_final_boss = (random_offset_index_final_boss + 1) % 44;
        position.y = moby->position.y + random_offset_table_final_boss[random_offset_index_final_boss] * 0.1f * pvars->scale;
        random_offset_index_final_boss = (random_offset_index_final_boss + 1) % 44;
        position.z = moby->position.z + random_offset_table_final_boss[random_offset_index_final_boss] * 0.1f * pvars->scale;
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
        particle_spawn_sprite(&position, &velocity, (rand_int(30, 50) * 5 + 2) / 6, pvars->color_50, n, 0x7F,
                          0x7F, size * 210000.0f, pvars->scale * 0.01f * 210000.0f, 0.00584f, 5);
    }
    for (t = 0; t < pvars->unk_28; t++) {
        s32 n;

        n = rand_range_signed(2.0f, 5.0f);
        random_offset_index_final_boss = (random_offset_index_final_boss + 1) % 44;
        position.x = moby->position.x + random_offset_table_final_boss[random_offset_index_final_boss] * 0.1f * pvars->scale;
        random_offset_index_final_boss = (random_offset_index_final_boss + 1) % 44;
        position.y = moby->position.y + random_offset_table_final_boss[random_offset_index_final_boss] * 0.1f * pvars->scale;
        random_offset_index_final_boss = (random_offset_index_final_boss + 1) % 44;
        position.z = moby->position.z + random_offset_table_final_boss[random_offset_index_final_boss] * 0.1f * pvars->scale;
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
        particle_spawn_sprite(&position, &velocity, (rand_int(30, 50) * 5 + 2) / 6, pvars->color_54, n, 0x7F,
                          0x7F, size * 210000.0f, pvars->scale * 2100.0f, 0.00584f, 3);
    }
    if (0.0f < effect_scale) {
        position = moby->position;
        position.w = pvars->scale * 3.0f;
        if (sphere_in_view(&position, 0, 96.0f) > 0) {
            BossExplosionLightTemplate *p = (BossExplosionLightTemplate *)boss_explosion_light_template;
            p->unk_20.y = effect_scale;
            p->unk_20.z = effect_scale;
            p->unk_20.x = effect_scale;
            light_moby_spawn((u8 *)p, &moby->position, 0, 0);
        }
    }
    if (0.0f < pvars->damage) {
        boss_explosion_damage(moby, pvars->damage);
    }
}
/* localdecomp:end func_L20_003EF550 */

/* localdecomp:start func_L20_003EFFE0 */
typedef struct {
    f32 x, y, z, w;
    u8 *obj;
    s32 unk_14;
    u8 unk_18, mode;
    u16 oclass;
    f32 damage;
    s32 unk_20;
} BossExplosionDamageInfo;

extern vu0_q final_boss_zero_vector __attribute__((section(".sdata")));
extern void ball_damage(void *, s32, void *, void *, f32);

/* Damages what is within the explosion's damage radius (pvars +0x68) with the given damage and
   the flags at pvars +0x64. */
void boss_explosion_damage(struct Moby *moby, f32 damage) {
    struct BossExplosionBurstVars *pvars = moby->pvar;
    BossExplosionDamageInfo damage_info;

    damage_info.obj = moby;
    damage_info.unk_14 = pvars->unk_64;
    damage_info.damage = damage;
    damage_info.unk_20 = 1;
    *(vu0_q *)&damage_info = final_boss_zero_vector;
    vec_set_length(&damage_info, &damage_info, 1.0f);
    {
    s32 mode = 2;
    damage_info.w = 5627.9248046875f;
    damage_info.unk_18 = 3;
    damage_info.mode = mode;
    }
    damage_info.oclass = moby->oclass;
    ball_damage(&moby->position, 0, 0, &damage_info, pvars->unk_68);
}
/* localdecomp:end func_L20_003EFFE0 */

/* localdecomp:start func_L20_003F0088 */
extern s16 screen_state_l01[];
extern void packet_set_gs_register(long, long);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
extern void screen_warp_billboard_draw_003F0088(vu0_v4 *, s32, f32, f32, f32, f32, f32, s32);
extern void gravity_direction(void *, void *, s32);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(void *, s32, s32);

/* Draw callback of the boss explosion: a full-screen flash, a warping shock ring and a fading
   glow quad facing the camera, each as enabled in the pvars. */
void boss_explosion_draw(struct Moby *moby) {
    u8 quad[0x90] __attribute__((aligned(16)));
    vu0_v4 level_up, from_camera, near_offset, center, side, up, temp;
    struct BossExplosionL20Vars *pvars = moby->pvar;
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
#ifdef VERSION_KR
            f32 part = (f32)remaining / 10.0f;
            screen_warp_billboard_draw_003F0088(&moby->position, 0x3B,
                pvars->inner + (pvars->outer - pvars->inner) * part, 0.5f, 0.0f, 0.0f, 0.0f, 0);
#else
            screen_warp_billboard_draw_003F0088(&moby->position, 0x3B,
                pvars->inner + (pvars->outer - pvars->inner) * ((f32)remaining / 10.0f), 0.5f, 0.0f, 0.0f, 0.0f, 0);
#endif
        } else if ((u16)(pvars->frame - 46) < 4) {
#ifdef VERSION_KR
            f32 part = (f32)(pvars->frame - 45) / 10.0f;
            screen_warp_billboard_draw_003F0088(&moby->position, 0x3B,
                pvars->inner + (pvars->outer - pvars->inner) * part, 0.5f, 0.0f, 0.0f, 0.0f, 0);
#else
            screen_warp_billboard_draw_003F0088(&moby->position, 0x3B,
                pvars->inner + (pvars->outer - pvars->inner) * ((f32)(pvars->frame - 45) / 10.0f), 0.5f, 0.0f, 0.0f, 0.0f, 0);
#endif
        }
    }
    if (pvars->glow != 0 && pvars->alpha != 0) {
        gravity_direction(&moby->position, &level_up, 1);
        scale = (f32)pvars->alpha * pvars->brightness;
        fx_quad_setup(quad, 11, 4, 128);
        color = ((s32)(scale * 255.0f) << 24) | 0xFFFFFF;
        ((struct FxL08BillboardQuad *)quad)->rgba = ((struct FxL08BillboardQuad *)quad)->rgba2 = ((struct FxL08BillboardQuad *)quad)->rgba3 = ((struct FxL08BillboardQuad *)quad)->color = color;
        ((struct FxL08BillboardQuad *)quad)->unk_50 = 0.0f;
        ((struct FxL08BillboardQuad *)quad)->unk_54 = 0.0f;
        ((struct FxL08BillboardQuad *)quad)->unk_58 = 0.0f;
        ((struct FxL08BillboardQuad *)quad)->unk_5C = 1.0f;
        ((struct FxL08BillboardQuad *)quad)->unk_60 = 1.0f;
        ((struct FxL08BillboardQuad *)quad)->unk_64 = 0.0f;
        ((struct FxL08BillboardQuad *)quad)->unk_68 = 1.0f;
        ((struct FxL08BillboardQuad *)quad)->unk_6C = 1.0f;
        vec_sub_ab(&from_camera, &moby->position, &final_boss_game_camera[current_view_index].pos);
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
typedef struct {
    vu0_v4 pos[4];
    u32 col[4];
    Vec2f uv[4];
    u8 pad70[0x18];
    unsigned long tag;
} ScreenWarpQuadPacket;
typedef struct {
    /* 0x000 */ vu0_v4 pos;
    /* 0x010 */ u8 pad10[0x1D0 - 0x10];
    /* 0x1D0 */ vu0_v4 unk_1D0;
    /* 0x1E0 */ u8 pad1E0[0x460 - 0x1E0];
} ScreenWarpCamera;
extern vu0_v4 billboard_quad_corners[];
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void world_to_screen_uv(void *, f32 *, f32 *);
extern s32 rand_below(s32);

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
    vec3_cross(&axis_side, &axis_forward, &camera->unk_1D0);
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
            /* BUG: a random number below 1 is always 0, here and below. */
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

/* Removes the moby when the timer in its first pvars word runs out; until then copies the
   timer's low byte to moby +0x23, probably its opacity, so it fades. */
void moby_fade_timer_update(struct Moby *moby)
{
    struct MobyFadeTimerVars *pvars = moby->pvar;

    if (timer_tick(pvars) != 0) {
        moby_remove(moby);
        return;
    }
    moby->opacity = pvars->timer;
}
/* localdecomp:end func_L20_003F0960 */
