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
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/shared_effects_records.h"
#include "structs/aquatos_records.h"
#include "structs/enemies_types.h"
#include "structs/effects_types.h"
#include "structs/globals_camera.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_00330820 */
#include "vu0.h"


extern s32 current_view_index;
extern s32 hero_moby __attribute__((section(".data")));
extern struct CameraTransform camera_transform_00330820[];
extern u8 coll_hit_point_l01[];
extern f32 explosion_jitter_offsets[];
extern u8 particle_type_textures[];
extern s32 explosion_jitter_index;
__asm__(".extern D_L01_001DCF00, 4");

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
extern void explosion_flash_draw(struct Moby *);
extern void moby_remove(void *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x170];
    /* 0x170 */ u8 *unk_170;
} ExplosionUpdateData;


/* Update of the explosion moby: while its frame timer runs it follows its platform, spawns
   further bursts (glare, smoke, debris, sparks) at set timer counts and queues the flash
   drawing; then it removes itself. */
void explosion_update(struct Moby *moby) {
    vu0_v4 v0;
    vu0_v4 v1;
    vu0_v4 v2;
    vu0_v4 v3;
    vu0_v4 v4;
    vu0_v4 v5;
    struct Explosion2Vars *vars = moby->pvar;
    f32 view_yaw;
    f32 a;
    f32 b;

    if (vars->platform != 0) {
        moby_carry_pose(moby, vars->platform, &moby->position, &moby->rotation, &moby->position, &moby->rotation);
    }
    if (timer_tick_short(&vars->timer) == 0) {
        view_yaw = fast_atan2(camera_transform_00330820[current_view_index].pos - moby->position.x,
                            camera_transform_00330820[current_view_index].y - moby->position.y);
        qzero(&v0);
        if (vars->platform != 0) {
            moby_carry_delta(moby, vars->platform, &moby->position, &v0);
        }
        /* BUG: explosion_spawn starts the timer at 50, so on PAL counts 54 to 58 never come and
           this part of the explosion is missing. */
        if (vars->timer == 0x3A) {
            s32 i;
            for (i = 0; i < vars->unk_32; i++) {
                rand_direction(&v1, vars->unk_0C * 0.3f, vars->unk_0C * 0.40000004f);
                vec_add_ab(&v1, &v1, &v0);
                particle_spawn_glare(&moby->position, &v1, (rand_int(0x19, 0x28) * 5 + 2) / 6, 0.00584f);
            }
        }
        if (vars->timer == 0x39) {
            s32 i;
            s32 k;
            s32 sign = 1;
            for (i = 0; i < vars->unk_2C; i++) {
                BossExplosionSmokeParticle *q;
                sign = -sign;
                k = (explosion_jitter_index + 1) % 44;
                v1.x = moby->position.x + explosion_jitter_offsets[k] * vars->unk_0C;
                explosion_jitter_index = k;
                k = (explosion_jitter_index + 1) % 44;
                v1.y = moby->position.y + explosion_jitter_offsets[k] * vars->unk_0C;
                explosion_jitter_index = k;
                k = (explosion_jitter_index + 1) % 44;
                v1.z = moby->position.z + explosion_jitter_offsets[k] * vars->unk_0C;
                explosion_jitter_index = k;
                a = rand_range(0.020000001f, 0.040000003f) * vars->unk_0C;
                b = rand_range_signed(0.0f, 1.3962634f);
                dir_from_angles(&v2, a, angle_add(view_yaw, rand_range_signed(0.0f, 1.5707964f)), b);
                vec_add_ab(&v2, &v2, &v0);
                q = particle_spawn_smoke(&v1, 0.0f, 1.0f, 1.01f, vars->unk_0C * 1.5f * 210000.0f, sign, &v2,
                                      vars->grow_max, 0);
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
        if (vars->timer == 0x38) {
            s32 i;
            for (i = 0; i < vars->unk_30; i++) {
                a = rand_range(0.43633232f, 0.7853982f);
                b = rand_angle();
                dir_from_angles(&v1, rand_range(10.0f, 20.0f) * 0.020000001f * vars->unk_0C, b, a);
                vec_add_ab(&v1, &v1, &v0);
                debris_piece_spawn(&moby->position, &v1, rand_int(100, 125), 2, 0, 1);
            }
        }
        if (vars->timer == 0x37 && vars->unk_3C != 0) {
            u8 *g;
            s32 i;
            a = rand_angle();
            rand_direction(&v1, 1.0f, 1.0f);
            vec_sub_ba(&v2, &*(vu0_v4 *)&camera_transform_00330820[current_view_index].pos, &moby->position);
            vec3_cross(&v3, &v2, &v1);
            vec_set_length(&v3, &v3, 1.0f);
            g = particle_type_textures;
            for (i = 0; i < 100; i++) {
                s32 n;
                struct Particle *e;
                n = rand_range_signed(2.0f, 5.0f);
                vec_rotate_axis(&v4, &v3, &v1, a);
                vec_set_length(&v4, &v4, vars->unk_0C * 0.3f);
                e = particle_spawn_sprite(&moby->position, &v4, (rand_int(0x14, 0x1B) * 5 + 2) / 6,
                                      vars->color, n, 0x4F, 0, vars->unk_0C * 231000.0f,
                                              vars->unk_0C * 252000.02f, 0.0f, 1);
                if (e != 0) {
                    e->texture = *((ExplosionUpdateData *)g)->unk_170;
                }
                a = angle_add(a, 0.06346652f);
            }
        }
        if (vars->timer == 0x36 && vars->unk_16 != 0) {
            a = rand_angle();
            if (coll_sphere_push(&moby->position, 1.0f, 0x14, (u8 *)hero_moby) != 0) {
                v1 = *(vu0_v4 *)&((CollHitPointL01Data *)coll_hit_point_l01)->unk_20;
                v2 = *(vu0_v4 *)coll_hit_point_l01;
            } else {
                rand_direction(&v1, 1.0f, 1.0f);
                v2 = moby->position;
            }
            vec_set_length(&v1, &v1, 0.05f);
            vec_add_ba(&v2, &v2, &v1);
            vec_set_length(&v1, &v1, 1.0f);
            vec_sub_ba(&v3, &*(vu0_v4 *)&camera_transform_00330820[current_view_index].pos, &moby->position);
            vec3_cross(&v4, &v3, &v1);
            vec_set_length(&v4, &v4, 1.0f);
            if (vars->unk_36 != 0) {
                u8 *g = particle_type_textures;
                s32 i;
                for (i = 0; i < 100; i++) {
                    s32 n;
                    struct Particle *e;
                    n = rand_range_signed(2.0f, 5.0f);
                    vec_rotate_axis(&v5, &v4, &v1, a);
                    vec_set_length(&v5, &v5, rand_range(5.0f, 9.0f) * 0.020000001f * vars->unk_0C);
                    if (i % 3 == 0) {
                        e = particle_spawn_sprite(&v2, &v5, (rand_int(0x14, 0x1B) * 5 + 2) / 6,
                                              vars->color, n, 0x4F, 0, vars->unk_0C * 231000.0f,
                                              vars->unk_0C * 252000.02f, 0.0f, 1);
                        if (e != 0) {
                            e->texture = *((ExplosionUpdateData *)g)->unk_170;
                        }
                    }
                    a = angle_add(a, 0.06346652f);
                }
            } else {
                u8 *g = particle_type_textures;
                s32 i;
                for (i = 0; i < 100; i++) {
                    s32 n;
                    struct Particle *e;
                    n = rand_range_signed(2.0f, 5.0f);
                    vec_rotate_axis(&v5, &v4, &v1, a);
                    vec_set_length(&v5, &v5, vars->unk_0C * 0.3f);
                    e = particle_spawn_sprite(&v2, &v5, (rand_int(0x14, 0x1B) * 5 + 2) / 6,
                                          vars->color, n, 0x4F, 0, vars->unk_0C * 231000.0f,
                                              vars->unk_0C * 252000.02f, 0.0f, 1);
                    if (e != 0) {
                        e->texture = *((ExplosionUpdateData *)g)->unk_170;
                    }
                    a = angle_add(a, 0.06346652f);
                }
            }
        }
        timer_tick_short(vars->unk_14);
        draw_callback_add(explosion_flash_draw, moby);
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_00330820 */

/* localdecomp:start func_L01_00331230 */
__asm__(".extern D_L01_001DCF00, 4");

extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 sphere_in_view(void *, s32, f32);
extern void light_moby_spawn(u8 *, u8 *, s32, s32);
extern void explosion_damage_00331230(struct Moby *, f32);
extern void explosion_dome_spawn(f32, void *, void *, void *, s32, u8, u8, u8, u8);
extern u8 explosion_light_template[];
extern s32 camera_active_index;


/* Spawns an explosion's first effects from its settings: flame and spark particles, an optional
   shockwave dome, a light when it is in view, and area damage. */
void explosion_burst_spawn(struct Moby *moby, void *up, vu0_v4 *drift, f32 light_size) {
    vu0_v4 spark_pos;
    vu0_v4 spark_velocity;
    struct ExplosionBurstVars *vars = moby->pvar;
    struct Particle *particle;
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
    particle = particle_spawn_flame(&moby->position, drift, 0x19, vars->color_40, 0, 0x64, 0,
                          size_small, size_large, 0, 0.0f);
    if (particle != 0) {
        particle->texture = *((ParticleTypeTexturesData *)particle_type_textures)->unk_170;
    }
    particle = particle_spawn_flame(&moby->position, drift, 0x19, vars->color_44, 0, 0x64, 0,
                          size_small, size_large, 0, 0.0f);
    if (particle != 0) {
        particle->texture = **(u8 **)&((ParticleTypeTexturesData *)particle_type_textures)->unk_170;
    }
    for (i = 0; i < 2; i++) {
        struct ExplosionBurstSpawnParticleTypeTextures *g = (struct ExplosionBurstSpawnParticleTypeTextures *)particle_type_textures;
        particle = particle_spawn_flame(&moby->position, drift, 0x19, vars->color_40, 0, 0x7F, 0,
                              size_small, size_large, 0, 0.0f);
        if (particle != 0) {
            particle->texture = (((u8 *)g->unk_170))[5];
        }
    }
    for (j = 0; j < 2; j++) {
        struct ExplosionBurstSpawnParticleTypeTextures *g = (struct ExplosionBurstSpawnParticleTypeTextures *)particle_type_textures;
        particle = particle_spawn_flame(&moby->position, drift, 0x19, vars->color_40, 0, 0x7F, 0,
                              size_small, size_large, 0, 0.0f);
        if (particle != 0) {
            particle->texture = (((u8 *)g->unk_170))[6];
        }
    }
    view_yaw = fast_atan2(camera_transform_00330820[camera_active_index].pos - moby->position.x,
                        camera_transform_00330820[camera_active_index].y - moby->position.y);
    for (k = 0; k < vars->unk_20; k++) {
        s32 n;
        struct Particle *q;
        struct ExplosionBurstSpawnParticleTypeTextures *g;

        n = rand_range_signed(2.0f, 5.0f);
        explosion_jitter_index = (explosion_jitter_index + 1) % 44;
        spark_pos.x = moby->position.x + explosion_jitter_offsets[explosion_jitter_index] * 0.1f * vars->scale;
        explosion_jitter_index = (explosion_jitter_index + 1) % 44;
        spark_pos.y = moby->position.y + explosion_jitter_offsets[explosion_jitter_index] * 0.1f * vars->scale;
        explosion_jitter_index = (explosion_jitter_index + 1) % 44;
        spark_pos.z = moby->position.z + explosion_jitter_offsets[explosion_jitter_index] * 0.1f * vars->scale;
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
        particle_spawn_sprite(&spark_pos, &spark_velocity, (rand_int(30, 50) * 5 + 2) / 6, vars->color_48, n, 0x7F,
                          0x7F, a * 210000.0f, vars->scale * 0.01f * 210000.0f, 0.00584f, 1);
        g = (struct ExplosionBurstSpawnParticleTypeTextures *)particle_type_textures;
        n *= -2;
        q = particle_spawn_sprite(&spark_pos, &spark_velocity, (rand_int(30, 50) * 5 + 2) / 6, vars->color_4C, n, 0x30,
                              0x30, (a *= 6.0f) * 210000.0f, vars->scale * 0.02f * 210000.0f, 0.00584f, 0);
        if (q != 0) {
            q->texture = *(u8 *)g->unk_D4;
        }
    }
    for (m = 0; m < vars->unk_24; m++) {
        s32 n;

        n = rand_range_signed(2.0f, 5.0f);
        explosion_jitter_index = (explosion_jitter_index + 1) % 44;
        spark_pos.x = moby->position.x + explosion_jitter_offsets[explosion_jitter_index] * 0.1f * vars->scale;
        explosion_jitter_index = (explosion_jitter_index + 1) % 44;
        spark_pos.y = moby->position.y + explosion_jitter_offsets[explosion_jitter_index] * 0.1f * vars->scale;
        explosion_jitter_index = (explosion_jitter_index + 1) % 44;
        spark_pos.z = moby->position.z + explosion_jitter_offsets[explosion_jitter_index] * 0.1f * vars->scale;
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
        particle_spawn_sprite(&spark_pos, &spark_velocity, (rand_int(30, 50) * 5 + 2) / 6, vars->color_50, n, 0x7F,
                          0x7F, a * 210000.0f, vars->scale * 0.01f * 210000.0f, 0.00584f, 5);
    }
    for (t = 0; t < vars->unk_28; t++) {
        s32 n;

        n = rand_range_signed(2.0f, 5.0f);
        explosion_jitter_index = (explosion_jitter_index + 1) % 44;
        spark_pos.x = moby->position.x + explosion_jitter_offsets[explosion_jitter_index] * 0.1f * vars->scale;
        explosion_jitter_index = (explosion_jitter_index + 1) % 44;
        spark_pos.y = moby->position.y + explosion_jitter_offsets[explosion_jitter_index] * 0.1f * vars->scale;
        explosion_jitter_index = (explosion_jitter_index + 1) % 44;
        spark_pos.z = moby->position.z + explosion_jitter_offsets[explosion_jitter_index] * 0.1f * vars->scale;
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
        particle_spawn_sprite(&spark_pos, &spark_velocity, (rand_int(30, 50) * 5 + 2) / 6, vars->color_54, n, 0x7F,
                          0x7F, a * 210000.0f, vars->scale * 2100.0f, 0.00584f, 3);
    }
    if (vars->unk_1C != 0) {
        s32 color;
        s32 c1;
        s32 c2;
        s32 c3;
        *(vu0_q *)&spark_velocity = 0;
        spark_velocity.z = vars->scale * 8.0f * 0.020000001f;
        spark_pos = spark_velocity;
        vec_add_ba(&spark_pos, &spark_pos, drift);
        color = vars->color_5C;
        c2 = color >> 16;
        c1 = color >> 8;
        c3 = color >> 24;
        explosion_dome_spawn(vars->scale * 3.5f, moby, &moby->position, &spark_pos, 0xD, color & 0xFF, c1 & 0xFF, c2 & 0xFF, c3 & 0xFF);
    }
    if (0.0f < light_size) {
        spark_pos = moby->position;
        spark_pos.w = vars->scale * 3.0f;
        if (sphere_in_view(&spark_pos, 0, 96.0f) > 0) {
            ExplosionLightTemplate *p = (ExplosionLightTemplate *)explosion_light_template;
            p->unk_20.y = light_size;
            p->unk_20.z = light_size;
            p->unk_20.x = light_size;
            light_moby_spawn((u8 *)p, &moby->position, 0, 0);
        }
    }
    if (0.0f < vars->damage) {
        explosion_damage_00331230(moby, vars->damage);
    }
}
/* localdecomp:end func_L01_00331230 */

/* localdecomp:start func_L01_00331D28 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ vu0_v4 v;
    /* 0x10 */ void *moby;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ f32 damage;
    /* 0x20 */ s32 unk_20;
} ExplosionUpdateExplosionDamageRecord;
typedef struct {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ f32 unk_68;
} ExplosionDamageVars;
extern u8 zero_vector;
extern void ball_damage(void *, s32, s32, void *, f32);
/* Damages the mobys within the explosion's radius (pvars +0x68) by the given amount. */
void explosion_damage(struct Moby *moby, f32 damage) {
    ExplosionUpdateExplosionDamageRecord info;
    ExplosionDamageVars *vars;
    vars = moby->pvar;
    info.moby = moby;
    info.unk_14 = vars->unk_64;
    info.damage = damage;
    info.unk_20 = 1;
    info.v = *(vu0_v4 *)&zero_vector;
    vec_set_length(&info, &info, 1.0f);
    info.v.w = 5627.9248046875f;
    { u8 b = 2; info.unk_18 = 3; info.unk_19 = b; }
    info.unk_1A = moby->oclass;
    ball_damage(&moby->position, 0, 0, &info, vars->unk_68);
}

/* localdecomp:end func_L01_00331D28 */

/* localdecomp:start func_L01_00331DD0 */
#include "vu0.h"
extern s16 screen_state_l01[];
extern struct CameraTransform camera_transform[];
extern void packet_set_gs_register(long, long);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
extern void distortion_l01_quad_draw(vu0_v4 *, s32, f32, f32, f32, f32, f32, s32);
extern void gravity_direction(void *, void *, s32);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(void *, void *, s32);

/* Draw callback of an explosion: a full-screen flash in the first two frames, a
   screen-distorting ring in the first ten frames, and a flare quad in front of the camera, each
   only if the explosion asks for it. */
void explosion_flash_draw(struct Moby *moby) {
    u8 packet[0x90] __attribute__((aligned(16)));
    vu0_v4 world_up, from_camera, rotated, center, side, up, temp;
    struct ExplosionFlash2Vars *vars = moby->pvar;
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
#ifdef VERSION_KR
            f32 part = (f32)remaining / 10.0f;
            distortion_l01_quad_draw(&moby->position, 0x3B,
                vars->inner + (vars->outer - vars->inner) * part, 0.5f, 0.0f, 0.0f, 0.0f, 0);
#else
            distortion_l01_quad_draw(&moby->position, 0x3B,
                vars->inner + (vars->outer - vars->inner) * ((f32)remaining / 10.0f), 0.5f, 0.0f, 0.0f, 0.0f, 0);
#endif
        } else if ((u16)(vars->frame - 46) < 4) {
#ifdef VERSION_KR
            f32 part = (f32)(vars->frame - 45) / 10.0f;
            distortion_l01_quad_draw(&moby->position, 0x3B,
                vars->inner + (vars->outer - vars->inner) * part, 0.5f, 0.0f, 0.0f, 0.0f, 0);
#else
            distortion_l01_quad_draw(&moby->position, 0x3B,
                vars->inner + (vars->outer - vars->inner) * ((f32)(vars->frame - 45) / 10.0f), 0.5f, 0.0f, 0.0f, 0.0f, 0);
#endif
        }
    }
    if (vars->beam != 0 && vars->alpha != 0) {
        gravity_direction(&moby->position, &world_up, 1);
        scale = (f32)vars->alpha * vars->brightness;
        fx_quad_setup(packet, 11, 4, 128);
        color = ((s32)(scale * 255.0f) << 24) | 0xFFFFFF;
        ((struct FxL08BillboardQuad *)packet)->rgba = ((struct FxL08BillboardQuad *)packet)->rgba2 = ((struct FxL08BillboardQuad *)packet)->rgba3 = ((struct FxL08BillboardQuad *)packet)->color = color;
        ((struct FxL08BillboardQuad *)packet)->unk_50 = 0.0f;
        ((struct FxL08BillboardQuad *)packet)->unk_54 = 0.0f;
        ((struct FxL08BillboardQuad *)packet)->unk_58 = 0.0f;
        ((struct FxL08BillboardQuad *)packet)->unk_5C = 1.0f;
        ((struct FxL08BillboardQuad *)packet)->unk_60 = 1.0f;
        ((struct FxL08BillboardQuad *)packet)->unk_64 = 0.0f;
        ((struct FxL08BillboardQuad *)packet)->unk_68 = 1.0f;
        ((struct FxL08BillboardQuad *)packet)->unk_6C = 1.0f;
        vec_sub_ab(&from_camera, &moby->position, &camera_transform[camera_active_index].pos);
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
typedef struct {
    vu0_v4 pos[4];
    u32 col[4];
    Vec2f uv[4];
    u8 pad70[0x18];
    unsigned long tag;
} DistortionQuadPacket;
extern vu0_v4 billboard_quad_corners[];
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void world_to_screen_uv(void *, f32 *, f32 *);
extern s32 rand_below(s32);

/* Draws a camera-facing quad textured with what is behind it on screen, which distorts the view.
   The floats give its size, shift towards the camera, roll and random texture jitter; the flag
   samples from 0.8 of the quad's area around its center. */
void distortion_l01_quad_draw(vu0_v4 *point, s32 texture, f32 size, f32 camera_shift, f32 roll, f32 f15, f32 jitter, s32 shrink)
{
    DistortionQuadPacket quad;
    vu0_v4 to_camera, right, up, center, vD0, vE0, vF0;
    s32 i, j, k, m;
    char buf[16];
    struct CameraTransform *camera;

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
    camera = &camera_transform[camera_active_index];
    vec3_cross(&right, &to_camera, &camera->unk_1D0);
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
/* localdecomp:end func_L01_00332160 */
