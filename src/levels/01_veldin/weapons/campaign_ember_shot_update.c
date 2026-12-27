#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_00221098.h"
#include "structs/veldin_records.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L01_0035B710 */
#include "vu0.h"
extern struct CollResult coll_result;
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
    s32 state = moby->state;
    CampaignEmberShotVars *pvars = (CampaignEmberShotVars *)moby->pvars;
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
        pvars->counter++;
        /* The shooter's collision is switched off so the line test cannot hit it. */
        saved_collision = pvars->unk_1C->unk_98;
        pvars->unk_1C->unk_98 = 0;
        moby_list_coll_on();
        if (coll_line(old_pos, &moby->pos, 0, moby, 0)) {
            struct CollResult *hit = &coll_result;
            if (hit->moby == 0 || (CampaignEmberShooter *)hit->moby != pvars->unk_1C) {
                vu0_v4 *hit_point;
                hit_point = &hit->pos;
                moby->pos = *hit_point;
                moby->state = 2;
                scratch = pvars->vel;
                vec_scale(&scratch, &scratch, 3.0f);
                scratch.w = 5627.925f;
                damage_info_fill(&damage, moby, pvars->flags, pvars->damage, &scratch);
                damage.state = state;
                damage.unk_1A = moby->unk_AA;
                damage.unk_18 = 0;
                if (hit->moby != 0) {
                    if ((CampaignEmberShooter *)hit->moby != pvars->unk_1C) ball_damage(hit_point, 0, moby, &damage, 1.0f);
                } else {
                    ball_damage(hit_point, 0, moby, &damage, 0.6f);
                }
            }
        }
        moby_list_coll_off();
        pvars->unk_1C->unk_98 = saved_collision;
        if (pvars->counter < 0x97) break;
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
            moby->unk_98 = 0;
            moby->unk_34 |= 1;
            moby->unk_31 = 0;
        }
        if (moby->counter >= 9) {
        kill:
            moby_remove(moby);
            return;
        }
        moby->counter++;
        break;
    }
    scratch = moby->pos;
    scratch.w = 0.5f;
    if (sphere_in_view(&scratch, 0, 96.0f) > 0) {
        draw_callback_add(campaign_ember_shot_draw, moby);
        damage.pos = moby->pos;
        campaign_ember_shot_trail_emit(moby, &damage.pos, &previous_pos);
    }
}
/* localdecomp:end func_L01_0035B710 */

/* localdecomp:start func_L01_0035BB00 */
typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ f32 x;
} S;
typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ char unk_10[0x10];
    /* 0x20 */ u8 kind;
    /* 0x21 */ char unk_21[0x47];
    /* 0x68 */ S *pvars;
} H;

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
        pvars = moby->pvars;
        angle = func_0040F3F8(pvars->x, D_001DD6B4_sda * 0.01745329238474369f);
        pvars->x = angle;
        angle = func_0040F3F8(-angle * 1.5f, 0.0f);
        func_0040A6C0(moby->unk_10, D_001DD6AC_sda, D_001DD6B0_sda, 1, D_001DD6BC_sda, 0.0799999982118f, angle);
        func_0040A6C0(moby->unk_10, 0x31, 0x10007FFF, 1, 0.36000001430511475f, 0.0799999982118f, pvars->x * 0.5f);
        angle = func_00443A78();
        func_0040A6C0(moby->unk_10, 0x2F, 0x507F7F7F, 1, D_001DD6B8_sda, 0.0799999982118f, angle);
    }
}
/* localdecomp:end func_L01_0035BB00 */

/* localdecomp:start func_L01_0035BC18 */
#include "vu0.h"
extern u8 *particle_type_textures[];
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void gravity_direction(void *, void *, s32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 random_next(void);
extern struct CampaignEmberShotParticle *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 rand_below(s32);
extern void vec_jitter(f32 *, f32);
extern struct CampaignEmberShotParticle *particle_spawn_fire_puff(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
/* Leaves the fiery shot's trail between its previous and current positions: ember particles
   spaced along the segment and, at random, a smoke puff. */
void campaign_ember_shot_trail_emit(struct Moby *moby, vu0_v4 *to_pos, vu0_v4 *from_pos) {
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
    velocity = moby->pvar;
    from = *from_pos;
    speed = vec_length(velocity);
    segments = (s32)(speed / 0.1f);
    spawn_pos = from;
    vec_sub_ab(&step, &to, &from);
    vec_set_length(&step, &step, speed / (f32)segments);
    gravity_direction(&moby->position, &gravity, 1);
    for (i = 0; i < segments / 2; i++) {
        s32 life = (s32)rand_range_signed(1.0f, 3.0f);
        s32 r;
        s32 size;
        s32 color;
        struct CampaignEmberShotParticle *particle;
        f32 drift_speed = rand_range(0.1f, 0.2f) * 0.020000001f;
        vec_scale(&drift, &gravity, -drift_speed);
        r = rand_int(3, 6);
        if (random_next() & 2) {
            size = 0x40;
            color = 0x407FFF;
        } else {
            size = 0x60;
            color = 0x4040FF;
        }
        particle = particle_spawn_ember(&spawn_pos, &drift, (r * 5 + 2) / 6, size, color, life, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&spawn_pos, &spawn_pos, &step);
        if (particle != 0) {
            particle->unk_02 = *particle_type_textures[0x5C / 4];
            particle->unk_03 = (size == 0x40) ? 0x48 : 0x44;
        }
    }
    if (rand_below(2)) {
        s32 color;
        s32 x;
        struct CampaignEmberShotParticle *particle;
        vec_scale(&smoke_velocity, velocity, -0.040000003f);
        color = 0x7F80DFFF;
        vec_jitter(&smoke_velocity.x, 0.120000005f);
        smoke_velocity.z += 0.060000002f;
        if (rand_below(2)) color = 0x7F407FFF;
        x = rand_int(8, 0x11);
        particle = particle_spawn_fire_puff(&moby->position, &smoke_velocity, color, 0xFF, x, 0, -1, -1, 0, 94500.0f);
        if (particle != 0) {
            particle->unk_2C = 0.0024f;
            particle->unk_02 = *particle_type_textures[0xD4 / 4];
        }
    }
}
/* localdecomp:end func_L01_0035BC18 */
