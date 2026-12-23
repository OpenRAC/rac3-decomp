#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_00221098.h"

/* localdecomp:start func_L01_0035B710 */
#include "vu0.h"
typedef struct {
    u8 p0[0x10]; vu0_v4 pos; u8 b20; u8 p21[0x10]; u8 b31; u8 p32[2]; u16 h34; u8 p36[0x32];
    u8 *p68; u8 p6C[0x2A]; u16 h96; s32 w98; u8 p9C[0xE]; u16 hAA;
} CampaignEmberShotMoby;
typedef struct { u8 p0[0x98]; s32 w98; } CampaignEmberShooter;
typedef struct { vu0_v4 vel; u8 p10[4]; s32 w14; u8 p18[4]; CampaignEmberShooter *q1C; u8 p20[4]; f32 f24; s32 w28; } CampaignEmberShotVars;
typedef struct { u8 p0[0x18]; CampaignEmberShooter *w18; u8 p1C[4]; vu0_v4 v20; } CampaignEmberCollResult;
typedef struct { vu0_v4 v; u8 p10[8]; u8 b18; u8 b19; u16 h1A; u8 p1C[0x14]; } CampaignEmberDamage;
extern CampaignEmberCollResult coll_result;
extern void explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec_scale(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void ball_damage(void *, s32, void *, void *, f32);
extern s32 moby_state_entered(void *);
extern void moby_remove(void *);
extern s32 sphere_in_view(void *, s32, f32);
extern void draw_callback_add(void *, void *);
extern void campaign_ember_shot_draw();
extern void campaign_ember_shot_trail_emit();
/* Update of a fiery shot moby: state 1 moves it by its velocity and frees it past the map edge
   or after 150 frames; on a hit it moves to the hit point and damages what it touched; state 2
   spawns the explosion; state 4 waits a few frames and removes it. While visible it also draws
   the shot and leaves embers. */
void campaign_ember_shot_update(CampaignEmberShotMoby *moby) {
    s32 state = moby->b20;
    CampaignEmberShotVars *pvars = (CampaignEmberShotVars *)moby->p68;
    vu0_v4 previous_pos;
    vu0_v4 scratch;
    CampaignEmberDamage damage;
    switch (state) {
    case 1: {
        s32 saved_collision;
        vu0_v4 *old_pos = &previous_pos;
        *old_pos = moby->pos;
        vec_add_ba(&moby->pos, &pvars->vel, &moby->pos);
        if (moby->pos.x < 2.0f || 1021.0f < moby->pos.x || moby->pos.y < 2.0f || 1021.0f < moby->pos.y ||
            moby->pos.z < 2.0f || 1021.0f < moby->pos.z) goto kill;
        pvars->w14++;
        /* The shooter's collision is switched off so the line test cannot hit it. */
        saved_collision = pvars->q1C->w98;
        pvars->q1C->w98 = 0;
        moby_list_coll_on();
        if (coll_line(old_pos, &moby->pos, 0, moby, 0)) {
            CampaignEmberCollResult *hit = &coll_result;
            if (hit->w18 == 0 || hit->w18 != pvars->q1C) {
                vu0_v4 *hit_point;
                hit_point = &hit->v20;
                moby->pos = *hit_point;
                moby->b20 = 2;
                scratch = pvars->vel;
                vec_scale(&scratch, &scratch, 3.0f);
                scratch.w = 5627.925f;
                damage_info_fill(&damage, moby, pvars->w28, pvars->f24, &scratch);
                damage.b19 = state;
                damage.h1A = moby->hAA;
                damage.b18 = 0;
                if (hit->w18 != 0) {
                    if (hit->w18 != pvars->q1C) ball_damage(hit_point, 0, moby, &damage, 1.0f);
                } else {
                    ball_damage(hit_point, 0, moby, &damage, 0.6f);
                }
            }
        }
        moby_list_coll_off();
        pvars->q1C->w98 = saved_collision;
        if (pvars->w14 < 0x97) break;
        goto kill;
    }
    case 2:
        explosion_spawn((u8 *)&moby->pos, 0, 5, 2, 2, 2, 0, 0, 0.25f, 1.0f, 0.0f, 2.0f, 0, 1, 0, 0, 1, 0,
                          0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                          0x280000FF, 0x3064FF, 0);
        moby_set_state(moby, 4, -1);
        break;
    case 4:
        if (moby_state_entered(moby)) {
            moby->w98 = 0;
            moby->h34 |= 1;
            moby->b31 = 0;
        }
        if (moby->h96 >= 9) {
        kill:
            moby_remove(moby);
            return;
        }
        moby->h96++;
        break;
    }
    scratch = moby->pos;
    scratch.w = 0.5f;
    if (sphere_in_view(&scratch, 0, 96.0f) > 0) {
        draw_callback_add(campaign_ember_shot_draw, moby);
        damage.v = moby->pos;
        campaign_ember_shot_trail_emit(moby, &damage.v, &previous_pos);
    }
}
/* localdecomp:end func_L01_0035B710 */

/* localdecomp:start func_L01_0035BB00 */
typedef struct { char p0[0x10]; f32 x; } S;
typedef struct { char p0[0x10]; char p10[0x10]; u8 kind; char p21[0x47]; S *s; } H;

extern s32 D_001DD6AC_sda;
__asm__(".extern D_001DD6AC_sda, 4");
extern s32 D_001DD6B0_sda;
__asm__(".extern D_001DD6B0_sda, 4");
extern f32 D_001DD6B4_sda;
__asm__(".extern D_001DD6B4_sda, 4");
extern f32 D_001DD6B8_sda;
__asm__(".extern D_001DD6B8_sda, 4");
extern f32 D_001DD6BC_sda;
__asm__(".extern D_001DD6BC_sda, 4");

extern f32 func_0040F3F8(f32 a, f32 b);
extern f32 func_00443A78(void);
extern void func_0040A6C0(void *p, s32 a, s32 b, s32 c, f32 d, f32 e, f32 f);

/* Draw callback of the fiery shot: advances its spin and draws three sprites at its position,
   one of them at a random angle. */
void campaign_ember_shot_draw(H *moby) {
    S *pvars;
    f32 angle;
    if (moby != 0 && moby->kind != 0xFE && moby->kind != 0xFD) {
        pvars = moby->s;
        angle = func_0040F3F8(pvars->x, D_001DD6B4_sda * 0.01745329238474369f);
        pvars->x = angle;
        angle = func_0040F3F8(-angle * 1.5f, 0.0f);
        func_0040A6C0(moby->p10, D_001DD6AC_sda, D_001DD6B0_sda, 1, D_001DD6BC_sda, 0.0799999982118f, angle);
        func_0040A6C0(moby->p10, 0x31, 0x10007FFF, 1, 0.36000001430511475f, 0.0799999982118f, pvars->x * 0.5f);
        angle = func_00443A78();
        func_0040A6C0(moby->p10, 0x2F, 0x507F7F7F, 1, D_001DD6B8_sda, 0.0799999982118f, angle);
    }
}
/* localdecomp:end func_L01_0035BB00 */

/* localdecomp:start func_L01_0035BC18 */
#include "vu0.h"
typedef struct { u8 p0[0x10]; vu0_v4 pos; u8 p20[0x48]; vu0_v4 *vel; } CampaignEmberTrailMoby;
extern u8 *particle_type_textures[];
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void gravity_direction(void *, void *, s32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern s32 func_0013D3E0(void);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 rand_below(s32);
extern void vec_jitter(f32 *, f32);
extern u8 *particle_spawn_fire_puff(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
/* Leaves the fiery shot's trail between its previous and current positions: ember particles
   spaced along the segment and, at random, a smoke puff. */
void campaign_ember_shot_trail_emit(CampaignEmberTrailMoby *moby, vu0_v4 *to_pos, vu0_v4 *from_pos) {
    vu0_v4 to;
    vu0_v4 from;
    vu0_v4 drift;
    vu0_v4 spawn_pos;
    vu0_v4 step;
    vu0_v4 gravity;
    vu0_v4 smoke_velocity;
    vu0_v4 *velocity;
    f32 speed;
    s32 segments;
    s32 i;
    to = *to_pos;
    velocity = moby->vel;
    from = *from_pos;
    speed = vec_length(velocity);
    segments = (s32)(speed / 0.1f);
    spawn_pos = from;
    vec_sub_ab(&step, &to, &from);
    vec_set_length(&step, &step, speed / (f32)segments);
    gravity_direction(&moby->pos, &gravity, 1);
    for (i = 0; i < segments / 2; i++) {
        s32 life = (s32)rand_range_signed(1.0f, 3.0f);
        s32 r;
        s32 size;
        s32 color;
        u8 *particle;
        f32 drift_speed = rand_range(0.1f, 0.2f) * 0.020000001f;
        vec_scale(&drift, &gravity, -drift_speed);
        r = rand_int(3, 6);
        if (func_0013D3E0() & 2) {
            size = 0x40;
            color = 0x407FFF;
        } else {
            size = 0x60;
            color = 0x4040FF;
        }
        particle = particle_spawn_ember(&spawn_pos, &drift, (r * 5 + 2) / 6, size, color, life, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&spawn_pos, &spawn_pos, &step);
        if (particle != 0) {
            particle[2] = *particle_type_textures[0x5C / 4];
            particle[3] = (size == 0x40) ? 0x48 : 0x44;
        }
    }
    if (rand_below(2)) {
        s32 color;
        s32 x;
        u8 *particle;
        vec_scale(&smoke_velocity, velocity, -0.040000003f);
        color = 0x7F80DFFF;
        vec_jitter(&smoke_velocity.x, 0.120000005f);
        smoke_velocity.z += 0.060000002f;
        if (rand_below(2)) color = 0x7F407FFF;
        x = rand_int(8, 0x11);
        particle = particle_spawn_fire_puff(&moby->pos, &smoke_velocity, color, 0xFF, x, 0, -1, -1, 0, 94500.0f);
        if (particle != 0) {
            *(f32 *)(particle + 0x2C) = 0.0024f;
            particle[2] = *particle_type_textures[0xD4 / 4];
        }
    }
}
/* localdecomp:end func_L01_0035BC18 */
