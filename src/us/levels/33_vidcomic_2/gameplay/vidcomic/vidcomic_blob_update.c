#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_33.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/cuboid.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L33_0034FBF8 */
typedef struct {
    u8 pad0[0x14];
    u8 damage;
    u8 pad15[0x3B];
    vu0_v4 position;
    vu0_v4 velocity;
    u8 pad70[8];
    s32 state_time;
    u8 pad7C[4];
    vu0_v4 pos;
    f32 target_yaw;
    s32 rate;
    s32 trigger_moby_index;
    s32 cuboid_table_base_index;
    s32 wake_cuboid;
    u8 padA4[8];
    s32 alt_wake_cuboid;
    s32 ledge_cooldown;
    f32 drop_height;
    f32 sphere;
    f32 turn_accel;
    f32 max_turn_speed;
} VidcomicBlobVars;

typedef struct {
    u8 pad0[0x10];
    s32 collision;
    u8 pad14[0x30];
    u16 mode_bits;
} VidcomicBlobClass;


extern struct Hero hero_us;
extern struct HeroPosition hero_position_us;
extern u8 *cuboid_table_base_us;
extern u8 *moby_table_base_us;
extern u8 *D_L33_001DFC80_2;
__asm__(".extern D_L33_001DFC80_2, 4");
extern u8 *D_L33_001DFB9C_2;
__asm__(".extern D_L33_001DFB9C_2, 4");
extern u8 vidcomic_blob_droplet_emitter_us[] __attribute__((section(".sdata")));
extern u8 vidcomic_blob_goo_emitter_us[] __attribute__((section(".sdata")));
extern u8 vidcomic_blob_trail_emitter_us[] __attribute__((section(".sdata")));
extern vu0_v4 vidcomic_blob_coll_hit_point_us;

extern f32 D_L33_001DD8C8_0034FBF8[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD8C8_0034FBF8, 4");
extern f32 D_L33_001DD8E8_0034FBF8[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD8E8_0034FBF8, 4");
extern f32 vidcomic_blob_hop_damage_end_frame_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD8F8, 4");
extern f32 vidcomic_blob_hop_damage_radius_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD908, 4");
extern f32 vidcomic_blob_near_distance_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD918, 4");
extern f32 D_L33_001DD940[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD940, 4");
extern f32 D_L33_001DD978_0034FBF8[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD978_0034FBF8, 4");
extern f32 D_L33_001DD988_0034FBF8[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD988_0034FBF8, 4");
extern f32 vidcomic_blob_gravity_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD9D8, 4");
extern f32 D_L33_001DDA20[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDA20, 4");
extern f32 D_L33_001DDA50_0034FBF8[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDA50_0034FBF8, 4");
extern f32 D_L33_001DDA90_0034FBF8[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDA90_0034FBF8, 4");
extern f32 D_L33_001DDB00_0034FBF8[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDB00_0034FBF8, 4");
extern s32 vidcomic_blob_effect_frames_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDB10, 4");
extern f32 D_L33_001DDB38_0034FBF8[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDB38_0034FBF8, 4");

extern u8 D_L33_001DD01C;
__asm__(".extern D_L33_001DD01C, 1");
extern s32 D_L33_001DD89C;
__asm__(".extern D_L33_001DD89C, 4");
extern f32 vidcomic_blob_hero_height_range_us;
__asm__(".extern D_L33_001DD924, 4");
extern f32 D_L33_001DD9A8_0034FBF8;
__asm__(".extern D_L33_001DD9A8_0034FBF8, 4");
extern f32 D_L33_001DD9B0_0034FBF8;
__asm__(".extern D_L33_001DD9B0_0034FBF8, 4");
extern f32 vidcomic_blob_stop_speed_us;
__asm__(".extern D_L33_001DD9B4, 4");
extern f32 vidcomic_blob_yaw_tolerance_us;
__asm__(".extern D_L33_001DD9B8, 4");
extern f32 vidcomic_blob_yaw_neg_x_us;
__asm__(".extern D_L33_001DD9BC, 4");
extern f32 D_L33_001DD9C0_0034FBF8;
__asm__(".extern D_L33_001DD9C0_0034FBF8, 4");
extern f32 vidcomic_blob_drop_gravity_us;
__asm__(".extern D_L33_001DD9E4, 4");
extern s32 vidcomic_blob_ledge_cooldown_frames_us;
__asm__(".extern D_L33_001DD9E8, 4");
extern f32 D_L33_001DDA7C_0034FBF8;
__asm__(".extern D_L33_001DDA7C_0034FBF8, 4");
extern f32 D_L33_001DDAB4;
__asm__(".extern D_L33_001DDAB4, 4");
extern f32 D_L33_001DDAB8;
__asm__(".extern D_L33_001DDAB8, 4");
extern f32 D_L33_001DDABC;
__asm__(".extern D_L33_001DDABC, 4");
extern f32 D_L33_001DDAC0_0034FBF8;
__asm__(".extern D_L33_001DDAC0_0034FBF8, 4");
extern f32 vidcomic_blob_drop_apex_offset_us;
__asm__(".extern D_L33_001DDAC8, 4");
extern f32 D_L33_001DDAEC_0034FBF8;
__asm__(".extern D_L33_001DDAEC_0034FBF8, 4");
extern f32 vidcomic_blob_ledge_jump_end_frame_us;
__asm__(".extern D_L33_001DDB2C, 4");
extern f32 vidcomic_blob_ledge_jump_start_frame_us;
__asm__(".extern D_L33_001DDB30, 4");
extern f32 D_L33_001DDB78_0034FBF8;
__asm__(".extern D_L33_001DDB78_0034FBF8, 4");
extern f32 D_L33_001DDB80;
__asm__(".extern D_L33_001DDB80, 4");
extern s32 D_L33_001DDB88_0034FBF8;
__asm__(".extern D_L33_001DDB88_0034FBF8, 4");
extern f32 vidcomic_blob_near_turn_scale_us;
__asm__(".extern D_L33_001DDBB0, 4");
extern f32 D_L33_001DDBB4_0034FBF8;
__asm__(".extern D_L33_001DDBB4_0034FBF8, 4");
extern s32 vidcomic_blob_trail_interval_frames_us;
__asm__(".extern D_L33_001DDCD0, 4");

extern s32 vidcomic_is_facing_hero(void *, f32, f32, f32);
extern void vidcomic_steer_towards_x(void *, void *, f32, f32, f32, f32, f32);
extern s32 sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void particle_emitter_update(void *, void *);
extern void vidcomic_ball_damage(void *, void *, s32, s32, s32, s32, f32, f32);
extern void vidcomic_view_bounds(f32, f32 *, f32 *, f32 *, f32 *);
extern s32 func_L30_0034C9F8_0034FBF8(void *, f32);
extern s32 moby_jump_anim_update(void *, void *, f32, f32, f32, f32, f32, f32, f32);
extern void particle_l03_emitter_update(void *, void *);
extern s32 vidcomic_blob_budget_change(s32, s32, s32);
extern f32 vidcomic_blob_goal_x(void *);
extern void vidcomic_blob_pick_wander_target(void *);
extern void vidcomic_blob_common_update(void *);
extern s32 vidcomic_blob_ledge_ahead(void *, s32, s32, s32);
extern void vidcomic_blob_set_state_us(void *, s32);
extern void vidcomic_blob_init(void *);
s32 vidcomic_faces_left(u8 *);
extern void vidcomic_blob_spawn(void *, void *, s32, s32, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern f32 moby_anim_frame_number(void *);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern void moby_set_triggered(void *, s32);
extern s32 moby_is_triggered(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 timer_tick_us(void *);
extern f32 vec_length_us(void *);
extern f32 vec_distance_us(void *, void *);
extern f32 fast_cos_us(f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_wrap_us(f32);
extern void moby_remove_us(void *);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 lerp_us(f32, f32, f32);
extern void math_lerp_vec4_us(void *, void *, void *, f32);
extern s32 moby_play_sound_us(s32, s32, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 pad_40[0x40];
} VidcomicBlobUpdateDataEntry;


/* Update for the vid-comic splitting blob in its three sizes (classes 0x1761 large, 0x1760,
   0x175F small; probably the comic's amoeboids): waits to be woken, emerges or drops in, wanders,
   chases and hops at the hero, takes hits, and on death splits into two of the next size down. */
void vidcomic_blob_update_us(struct Moby *p) {
    vu0_v4 grav;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    f32 top;
    VidcomicBlobVars *s = p->pvar;
    s32 idx = 0x1761 - p->oclass;
    s32 facing = vidcomic_is_facing_hero(p, vidcomic_blob_yaw_neg_x_us, D_L33_001DD9C0_0034FBF8, vidcomic_blob_yaw_tolerance_us) != 0;
    s32 inZ;
    s32 inX;
    s32 seen;
    s32 left;
    s32 snd;
    s32 ret;
    s32 n;
    f32 frame;
    f32 a;
    f32 sp;
    f32 m;
    f32 d;
    f32 r;
    f32 q;
    f32 k;
    f32 c;
    f32 z;
    f32 w;
    f32 x;
    f32 y;
    struct Moby *h;

    inZ = 0;
    if (hero_us.pos.z < vidcomic_blob_hero_height_range_us + p->position.z) {
        if (p->position.z - vidcomic_blob_hero_height_range_us < hero_us.pos.z) {
            inZ = 1;
        }
    }
    inX = fabs_asm(hero_us.pos.x - p->position.x) < vidcomic_blob_near_distance_us[idx];
    seen = 0;
    if (s->wake_cuboid == -1 || point_in_cuboid_us(&hero_us.pos, s->wake_cuboid, 0) != 0) {
        seen = s->ledge_cooldown == 0;
    }
    a = fabs_asm(angle_sub_us(vidcomic_blob_yaw_neg_x_us, p->rotation.z));
    left = 1;
    if (a < fabs_asm(angle_sub_us(D_L33_001DD9C0_0034FBF8, p->rotation.z))) {
    } else {
        left = 0;
    }
    frame = moby_anim_frame_number(p);
    qzero(&grav);
    grav.z = vidcomic_blob_gravity_us[idx];
    snd = p->oclass == 0x175F;

    if (p->state == 0) {
        vidcomic_blob_init(p);
        if (s->cuboid_table_base_index != -1) {
            vidcomic_blob_set_state_us(p, 15);
        } else {
            vidcomic_blob_set_state_us(p, 5);
        }
    }
    vidcomic_blob_common_update(p);

    switch (p->state) {
    case 1:
        if (moby_state_entered(p)) {
            s->pos = *(vu0_v4 *)&hero_position_us.pos;
            s->velocity.x = 0.0f;
            p->state_time = 0;
        }
        ret = sphere_move_collide(p, &p->position, &s->velocity, &grav, D_L33_001DDB38_0034FBF8[idx], D_L33_001DDB38_0034FBF8[idx], 100.0f,
                                0.0f, 0.0f, D_L33_001DD9A8_0034FBF8, 1, 1, 1, 0);
        if (D_L33_001DD8E8_0034FBF8[idx] <= frame && frame <= vidcomic_blob_hop_damage_end_frame_us[idx]) {
            vidcomic_ball_damage(p, &s->velocity, 1, 1, 0, 0, s->damage, vidcomic_blob_hop_damage_radius_us[idx]);
        }
        if (++p->state_time <= 20) {
            break;
        }
        if (p->anim_flags & 2 || D_L33_001DD8C8_0034FBF8[idx] <= frame) {
        } else {
            break;
        }
        if (!ret) {
            vidcomic_blob_set_state_us(p, 3);
        } else if (facing && inX && inZ) {
            vidcomic_blob_set_state_us(p, 1);
        } else if (!rand_int_us(0, 1)) {
            vidcomic_blob_set_state_us(p, 13);
        } else if (seen && inZ) {
            if (facing) {
                vidcomic_blob_set_state_us(p, 12);
            } else {
                s->pos = *(vu0_v4 *)&hero_position_us.pos;
                vidcomic_blob_set_state_us(p, 14);
            }
        } else {
            vidcomic_blob_set_state_us(p, 5);
        }
        break;
    case 0x42:
        if (moby_state_entered(p)) {
            s->state_time = vidcomic_blob_effect_frames_us[idx];
            D_L33_001DD89C += 3 - idx;
        }
        if (!timer_tick_us(&s->state_time)) {
            particle_emitter_update(vidcomic_blob_droplet_emitter_us, p);
            particle_emitter_update(vidcomic_blob_goo_emitter_us, p);
            p->opacity = (f32)s->state_time * 128.0f / (f32)vidcomic_blob_effect_frames_us[idx];
            sphere_move_collide(p, &p->position, &s->velocity, &grav, D_L33_001DDB38_0034FBF8[idx], D_L33_001DDB38_0034FBF8[idx], 100.0f, 0.0f,
                              0.0f, D_L33_001DD940[idx], 1, 1, 1, 0);
            break;
        }
        v10.z = D_L33_001DDB78_0034FBF8;
        v10.x = vidcomic_blob_gravity_us[idx] * 5.0f / (2.0f * D_L33_001DDB78_0034FBF8);
        n = p->oclass == 0x1761 ? 1 : 2;
        if (hero_us.pos.x < p->position.x) {
            v10.x = -v10.x;
        }
        if (p->oclass != 0x175F) {
            if (p->oclass == 0x1760) {
                moby_play_sound_us(6, 0, p);
            } else {
                moby_play_sound_us(7, 0, p);
            }
            v10.x *= rand_range_us(0.8f, 1.2f);
            vidcomic_blob_spawn(&p->position, &v10, n, -1, -1, -1, 1);
            v10.x *= rand_range_us(0.4f, 0.6f);
            vidcomic_blob_spawn(&p->position, &v10, n, -1, -1, -1, 1);
        }
        qzero(&s->velocity);
        vidcomic_blob_budget_change(0, p->oclass, 0);
        moby_remove_us(p);
        break;
    case 2:
        if (moby_state_entered(p)) {
            s->state_time = vidcomic_blob_effect_frames_us[idx];
            moby_play_sound_us(snd + 5, 0, p);
            sphere_move_collide(p, &p->position, &s->velocity, &grav, D_L33_001DDB38_0034FBF8[idx], D_L33_001DDB38_0034FBF8[idx], 100.0f, 0.0f,
                              0.0f, D_L33_001DD940[idx], 1, 1, 1, 1);
        }
        if (p->prev_seq == p->cur_seq) {
            moby_jump_anim_update(p, &p->position, D_L33_001DDB38_0034FBF8[idx], s->velocity.z, vidcomic_blob_gravity_us[idx], D_L33_001DD988_0034FBF8[idx],
                              D_L33_001DD978_0034FBF8[idx], 0.0f, -1.0f);
        } else {
            p->anim_speed = 1.0f;
        }
        if (!timer_tick_us(&s->state_time)) {
            particle_emitter_update(vidcomic_blob_droplet_emitter_us, p);
            particle_emitter_update(vidcomic_blob_goo_emitter_us, p);
        }
        ret = sphere_move_collide(p, &p->position, &s->velocity, &grav, D_L33_001DDB38_0034FBF8[idx], D_L33_001DDB38_0034FBF8[idx], 100.0f, 0.0f,
                                0.0f, D_L33_001DD940[idx], 1, 1, 1, 1);
        if ((p->anim_flags & 2) || (idx == 2 && s->velocity.z <= 0.0f && D_L33_001DD988_0034FBF8[idx] <= frame) ||
            (idx < 2 && s->velocity.z <= 0.0f && D_L33_001DD988_0034FBF8[idx] <= frame && ret)) {
            vidcomic_blob_set_state_us(p, 0x42);
        }
        break;
    case 3:
        if (sphere_move_collide(p, &p->position, &s->velocity, &grav, D_L33_001DDB38_0034FBF8[idx], D_L33_001DDB38_0034FBF8[idx], 100.0f, 100.0f,
                              0.0f, D_L33_001DD9A8_0034FBF8, 1, 1, 1, 0)) {
            vidcomic_blob_set_state_us(p, 11);
        }
        break;
    case 4:
        if (moby_state_entered(p)) {
            s->state_time = vidcomic_blob_effect_frames_us[idx];
            moby_play_sound_us(snd + 3, 0, p);
            moby_play_sound_us(snd | 4, 0, p);
            sphere_move_collide(p, &p->position, &s->velocity, &grav, D_L33_001DDB38_0034FBF8[idx], D_L33_001DDB38_0034FBF8[idx], 100.0f, 0.0f,
                              0.0f, D_L33_001DDA20[idx], 1, 1, 1, 0);
        }
        if (!timer_tick_us(&s->state_time)) {
            particle_emitter_update(vidcomic_blob_droplet_emitter_us, p);
        }
        ret = sphere_move_collide(p, &p->position, &s->velocity, &grav, D_L33_001DDB38_0034FBF8[idx], D_L33_001DDB38_0034FBF8[idx], 100.0f, 0.0f,
                                0.0f, D_L33_001DDA20[idx], 1, 1, 1, 0);
        if (p->anim_flags & 2 || (D_L33_001DDA50_0034FBF8[idx] < frame && p->prev_seq == p->cur_seq)) {
        } else {
            break;
        }
        if (!ret) {
            vidcomic_blob_set_state_us(p, 3);
        } else if (facing && inX && inZ) {
            vidcomic_blob_set_state_us(p, 1);
        } else if (!seen) {
            vidcomic_blob_set_state_us(p, 5);
        } else if (!inZ) {
            vidcomic_blob_set_state_us(p, 6);
        } else if (facing) {
            vidcomic_blob_set_state_us(p, 12);
        } else {
            s->pos = *(vu0_v4 *)&hero_position_us.pos;
            vidcomic_blob_set_state_us(p, 14);
        }
        break;
    case 5:
        if (!sphere_move_collide(p, &p->position, &s->velocity, &grav, D_L33_001DDB38_0034FBF8[idx], D_L33_001DDB38_0034FBF8[idx], 100.0f, 0.0f,
                               D_L33_001DDB80, s->drop_height, 1, 1, 1, 0)) {
            vidcomic_blob_set_state_us(p, 3);
        } else if (facing && inX && inZ) {
            vidcomic_blob_set_state_us(p, 1);
        } else if (seen && inZ) {
            if (facing) {
                vidcomic_blob_set_state_us(p, 12);
            } else {
                s->pos = *(vu0_v4 *)&hero_position_us.pos;
                vidcomic_blob_set_state_us(p, 14);
            }
        } else if (p->anim_flags & 2) {
            s->pos = p->position;
            s->pos.x += vidcomic_faces_left((u8 *)p) ? 4.0f : -4.0f;
            vidcomic_blob_set_state_us(p, 14);
        }
        break;
    case 6:
        if (moby_state_entered(p)) {
            vidcomic_blob_pick_wander_target(p);
            s->state_time = 0;
        }
        v10 = s->pos;
        v10.x = vidcomic_blob_goal_x(p);
        vidcomic_steer_towards_x(p, &s->velocity, v10.x, D_L33_001DD9B0_0034FBF8, s->sphere, s->drop_height, s->drop_height);
        ret = sphere_move_collide(p, &p->position, &s->velocity, &grav, D_L33_001DDB38_0034FBF8[idx], D_L33_001DDB38_0034FBF8[idx], 100.0f, s->sphere,
                                D_L33_001DDB80, 0.0f, 1, 1, 1, 0);
        {
            f32 spd = D_L33_001DDA7C_0034FBF8 * vec_length_us(&s->velocity) / D_L33_001DDB00_0034FBF8[idx];
            p->anim_speed = spd;
            if (spd > 5.0f) {
                p->anim_speed = 5.0f;
            } else if (spd < 0.5f) {
                p->anim_speed = 0.5f;
            }
        }
        if (timer_tick_us(&s->state_time)) {
            if (!D_L33_001DD01C) {
                particle_l03_emitter_update(vidcomic_blob_trail_emitter_us, p);
            }
            s->state_time = vidcomic_blob_trail_interval_frames_us;
        }
        if (!ret) {
            vidcomic_blob_set_state_us(p, 3);
        } else if (facing && inX && inZ) {
            vidcomic_blob_set_state_us(p, 1);
        } else if (seen && inZ) {
            if (facing) {
                vidcomic_blob_set_state_us(p, 12);
            } else {
                s->pos = *(vu0_v4 *)&hero_position_us.pos;
                vidcomic_blob_set_state_us(p, 14);
            }
        } else if (vec_distance_us(&s->pos, &p->position) < D_L33_001DD9B0_0034FBF8 || vidcomic_blob_ledge_ahead(p, left, facing, 0)) {
            vidcomic_blob_set_state_us(p, 5);
        }
        break;
    case 7:
        if (moby_state_entered(p)) {
            qzero(&s->velocity);
        }
        if (vidcomic_blob_ledge_jump_start_frame_us < frame && frame < vidcomic_blob_ledge_jump_end_frame_us) {
            v10 = s->position;
            v20 = ((VidcomicBlobUpdateDataEntry *)D_L33_001DFC80_2)[s->cuboid_table_base_index].unk_30;
            math_lerp_vec4_us(&p->position, &v10, &v20, (frame - vidcomic_blob_ledge_jump_start_frame_us) / (vidcomic_blob_ledge_jump_end_frame_us - vidcomic_blob_ledge_jump_start_frame_us));
            if (vidcomic_blob_ledge_jump_start_frame_us + vidcomic_blob_ledge_jump_end_frame_us < 2.0f * frame && s->trigger_moby_index != -1) {
                moby_set_triggered(D_L33_001DFB9C_2 + s->trigger_moby_index * 256, 1);
            }
        } else if (vidcomic_blob_ledge_jump_end_frame_us < frame) {
            sphere_move_collide(p, &p->position, &s->velocity, &grav, D_L33_001DDB38_0034FBF8[idx], D_L33_001DDB38_0034FBF8[idx], 100.0f, 0.0f,
                              D_L33_001DDB80, 0.0f, 1, 1, 1, 0);
        }
        if (p->anim_flags & 2) {
            s->pos = *(vu0_v4 *)&hero_position_us.pos;
            vidcomic_blob_set_state_us(p, 14);
        }
        break;
    case 8:
        if (moby_state_entered(p)) {
            vidcomic_view_bounds(1.0f, 0, 0, 0, &top);
            v20 = p->position;
            v30 = p->position;
            y = hero_us.pos.y;
            x = ((Cuboid *)cuboid_table_base_us)[s->cuboid_table_base_index].position.x;
            v30.x = x;
            v30.y = y;
            v20.y = y;
            v20.x = x;
            v20.z = top;
            if (!coll_line_us(&v20, &v30, 2, 0, 0)) {
                vidcomic_blob_set_state_us(p, 0x42);
                break;
            }
            top = vidcomic_blob_coll_hit_point_us.z + vidcomic_blob_drop_apex_offset_us;
            qzero(&s->velocity);
            s->velocity.z = sqrt_asm(fabs_asm(2.0f * vidcomic_blob_drop_gravity_us * (top - p->position.z)));
            p->state_time = sqrt_asm(fabs_asm((top - p->position.z) * 2.0f / vidcomic_blob_drop_gravity_us));
            s->state_time = p->state_time;
            s->velocity.x = (((Cuboid *)cuboid_table_base_us)[s->cuboid_table_base_index].position.x - s->position.x) / p->state_time;
            s->rate = 0;
            p->rotation.z = angle_wrap_us(p->position.x < hero_us.body_moby->position.x ? D_L33_001DD9C0_0034FBF8 : vidcomic_blob_yaw_neg_x_us);
        }
        {
            s32 cnt = p->state_time - 1;
            if (cnt < 0) {
                cnt = 0;
            }
            p->state_time = cnt;
        }
        p->position.y = lerp_us(s->position.y, hero_us.pos.y, 1.0f - (f32)p->state_time / (f32)s->state_time);
        if (s->velocity.z < 0.0f) {
            p->collision = ((VidcomicBlobClass *)p->pclass)->collision;
        }
        moby_jump_anim_update(p, &p->position, D_L33_001DDB38_0034FBF8[idx], s->velocity.z, vidcomic_blob_drop_gravity_us, D_L33_001DDAB8, D_L33_001DDABC,
                          0.0f, -1.0f);
        qzero(&v10);
        v10.z = vidcomic_blob_drop_gravity_us;
        if (D_L33_001DDABC <= frame) {
            s->target_yaw = p->position.x < hero_us.pos.x ? D_L33_001DD9C0_0034FBF8 : vidcomic_blob_yaw_neg_x_us;
            if (vidcomic_blob_yaw_tolerance_us < fabs_asm(angle_sub_us(s->target_yaw, p->rotation.z))) {
                {
                    f32 q2 = s->turn_accel * vidcomic_blob_near_turn_scale_us;
                    f32 r2 = s->max_turn_speed * vidcomic_blob_near_turn_scale_us;
                    angle_approach(&p->rotation.z, &s->rate, s->target_yaw == 0.0f ? -1 : 1, s->target_yaw, q2, q2, r2);
                }
            }
            m = 0.0f;
        } else {
            m = 100.0f;
        }
        sphere_move_collide(p, &p->position, &s->velocity, &v10, D_L33_001DDB38_0034FBF8[idx], D_L33_001DDB38_0034FBF8[idx], 100.0f, m,
                          D_L33_001DDB80, 0.0f, 1, 1, 1, 0);
        if (D_L33_001DDAC0_0034FBF8 <= frame || (p->anim_flags & 2)) {
            s->pos = *(vu0_v4 *)&hero_position_us.pos;
            vidcomic_blob_set_state_us(p, 14);
        }
        break;
    case 9:
        moby_state_entered(p);
        if (sphere_move_collide(p, &p->position, &s->velocity, &grav, D_L33_001DDB38_0034FBF8[idx], D_L33_001DDB38_0034FBF8[idx], 100.0f, s->sphere,
                              D_L33_001DDB80, 0.0f, 1, 1, 1, 0)) {
            vidcomic_blob_set_state_us(p, 10);
        }
        break;
    case 10:
    case 11:
        if (moby_state_entered(p)) {
            s->rate = 0;
        }
        ret = sphere_move_collide(p, &p->position, &s->velocity, &grav, D_L33_001DDB38_0034FBF8[idx], D_L33_001DDB38_0034FBF8[idx], 100.0f, 0.0f,
                                D_L33_001DDB80, 0.0f, 1, 1, 1, 0);
        {
            f32 tgt;
            if (p->position.x < hero_us.pos.x) {
                tgt = D_L33_001DD9C0_0034FBF8;
            } else {
                tgt = vidcomic_blob_yaw_neg_x_us;
            }
            s->target_yaw = tgt;
        }
        if (vidcomic_blob_yaw_tolerance_us < fabs_asm(angle_sub_us(s->target_yaw, p->rotation.z))) {
            {
                f32 q2 = s->turn_accel * vidcomic_blob_near_turn_scale_us;
                f32 r2 = s->max_turn_speed * vidcomic_blob_near_turn_scale_us;
                angle_approach(&p->rotation.z, &s->rate, s->target_yaw == 0.0f ? -1 : 1, s->target_yaw, q2, q2, r2);
            }
        }
        if (!ret) {
            vidcomic_blob_set_state_us(p, 3);
        }
        if ((p->anim_flags & 2) || (p->state == 11 && D_L33_001DDA90_0034FBF8[idx] <= frame) ||
            (p->state == 10 && D_L33_001DDAB4 <= frame)) {
            if (facing && inX && inZ) {
                vidcomic_blob_set_state_us(p, 1);
            } else if (seen && inZ) {
                if (facing) {
                    vidcomic_blob_set_state_us(p, 12);
                } else {
                    s->pos = *(vu0_v4 *)&hero_position_us.pos;
                    vidcomic_blob_set_state_us(p, 14);
                }
            } else {
                vidcomic_blob_set_state_us(p, 5);
            }
        }
        break;
    case 12:
        if (moby_state_entered(p)) {
            s->state_time = 0;
        }
        s->pos = *(vu0_v4 *)&hero_position_us.pos;
        v10 = s->pos;
        v10.x = vidcomic_blob_goal_x(p);
        h = hero_position_us.moby;
        z = s->sphere;
        w = s->drop_height;
        if ((h->rotation.z < 1.5707964f && p->position.x < h->position.x) || (1.5707964f <= h->rotation.z && h->position.x < p->position.x)) {
            z *= D_L33_001DDAEC_0034FBF8;
            w *= D_L33_001DDAEC_0034FBF8;
        }
        vidcomic_steer_towards_x(p, &s->velocity, v10.x, D_L33_001DD9B0_0034FBF8, z, w, w);
        ret = sphere_move_collide(p, &p->position, &s->velocity, &grav, D_L33_001DDB38_0034FBF8[idx], D_L33_001DDB38_0034FBF8[idx], 100.0f, z,
                                D_L33_001DDB80, 0.0f, 1, 1, 1, 0);
        if (vec_length_us(&s->velocity) < vidcomic_blob_stop_speed_us && fabs_asm(v10.x - p->position.x) < D_L33_001DDB38_0034FBF8[idx]) {
            if (!(p->cur_seq == 1 || p->cur_seq == 2 || p->cur_seq == 9) || (p->anim_flags & 2)) {
                if (!rand_int_us(0, 2)) {
                    if (p->cur_seq != 1) {
                        moby_anim_blend_us(p, 1, rand_range_us(0.0f, 4.0f), D_L33_001DDB88_0034FBF8);
                    }
                } else if (!rand_int_us(0, 1)) {
                    if (p->cur_seq != 2) {
                        moby_anim_blend_us(p, 2, rand_range_us(0.0f, 4.0f), D_L33_001DDB88_0034FBF8);
                    }
                } else {
                    if (p->cur_seq != 9) {
                        moby_anim_blend_us(p, 9, rand_range_us(0.0f, 4.0f), D_L33_001DDB88_0034FBF8);
                    }
                }
                p->anim_speed = 1.0f;
            }
        } else {
            f32 spd;
            if (p->cur_seq != 3) {
                moby_anim_blend_us(p, 3, 0, D_L33_001DDB88_0034FBF8);
            }
            spd = D_L33_001DDA7C_0034FBF8 * vec_length_us(&s->velocity) / D_L33_001DDB00_0034FBF8[idx];
            p->anim_speed = spd;
            if (spd > 5.0f) {
                p->anim_speed = 5.0f;
            } else if (spd < 0.5f) {
                p->anim_speed = 0.5f;
            }
        }
        if (timer_tick_us(&s->state_time)) {
            if (!D_L33_001DD01C) {
                particle_l03_emitter_update(vidcomic_blob_trail_emitter_us, p);
            }
            s->state_time = vidcomic_blob_trail_interval_frames_us;
        }
        if (vidcomic_blob_ledge_ahead(p, left, facing, 1)) {
            s->ledge_cooldown = vidcomic_blob_ledge_cooldown_frames_us;
        }
        if (!ret) {
            vidcomic_blob_set_state_us(p, 3);
        } else if (facing && inX && inZ) {
            vidcomic_blob_set_state_us(p, 1);
        } else if (!seen || (inX && !inZ)) {
            vidcomic_blob_set_state_us(p, 5);
        } else if (!facing) {
            vidcomic_blob_set_state_us(p, 14);
        }
        break;
    case 13:
        if (!sphere_move_collide(p, &p->position, &s->velocity, &grav, D_L33_001DDB38_0034FBF8[idx], D_L33_001DDB38_0034FBF8[idx], 100.0f, 0.0f,
                               D_L33_001DDB80, 0.0f, 1, 1, 1, 0)) {
            vidcomic_blob_set_state_us(p, 3);
        } else if (facing && inX && inZ) {
            vidcomic_blob_set_state_us(p, 1);
        } else if (p->anim_flags & 2) {
            if (seen && inZ) {
                if (facing) {
                    vidcomic_blob_set_state_us(p, 12);
                } else {
                    s->pos = *(vu0_v4 *)&hero_position_us.pos;
                    vidcomic_blob_set_state_us(p, 14);
                }
            } else {
                vidcomic_blob_set_state_us(p, 5);
            }
        }
        break;
    case 14:
        if (moby_state_entered(p)) {
            s->target_yaw = p->position.x < s->pos.x ? D_L33_001DD9C0_0034FBF8 : vidcomic_blob_yaw_neg_x_us;
            s->velocity.x = 0.0f;
            s->rate = 0;
        }
        d = angle_sub_us(s->target_yaw, p->rotation.z);
        r = s->max_turn_speed;
        if (inX) {
            r *= vidcomic_blob_near_turn_scale_us;
        }
        q = s->turn_accel;
        if (inX) {
            q *= vidcomic_blob_near_turn_scale_us;
        }
        if (vidcomic_blob_yaw_tolerance_us < fabs_asm(d)) {
            angle_approach(&p->rotation.z, &s->rate, s->target_yaw == 0.0f ? -1 : 1, s->target_yaw, q, q, r);
            if (d > DEG_TO_RAD(120.0f)) {
                d = DEG_TO_RAD(120.0f);
            } else if (d < -DEG_TO_RAD(120.0f)) {
                d = -DEG_TO_RAD(120.0f);
            }
            k = vec_length_us(&s->velocity) / D_L33_001DDB00_0034FBF8[idx];
            c = fast_cos_us(angle_wrap_us(d));
            if (c < 0.0f) {
                c = 0.0f;
            }
            p->anim_speed = lerp_us(k, vidcomic_blob_near_turn_scale_us, fabs_asm(d) / DEG_TO_RAD(120.0f));
            sp = s->sphere * fabs_asm(c);
            if (vidcomic_blob_ledge_ahead(p, left, facing, 0)) {
                sp = 0.0f;
            }
            v10 = s->pos;
            v10.x = vidcomic_blob_goal_x(p);
            vidcomic_steer_towards_x(p, &s->velocity, v10.x, vidcomic_blob_near_distance_us[idx], s->sphere, s->drop_height, s->drop_height);
            if (sp < s->velocity.x) {
                s->velocity.x = sp;
            } else if (s->velocity.x < -sp) {
                s->velocity.x = -sp;
            }
            if (!sphere_move_collide(p, &p->position, &s->velocity, &grav, D_L33_001DDB38_0034FBF8[idx], D_L33_001DDB38_0034FBF8[idx], 100.0f, sp,
                                   D_L33_001DDB80, s->drop_height, 1, 1, 1, 0)) {
                vidcomic_blob_set_state_us(p, 3);
            }
        } else if (facing && inX && inZ) {
            vidcomic_blob_set_state_us(p, 1);
        } else if (rand_range_us(0.0f, 1.0f) < D_L33_001DDBB4_0034FBF8) {
            vidcomic_blob_set_state_us(p, 13);
        } else if (seen && inZ) {
            if (facing) {
                vidcomic_blob_set_state_us(p, 12);
            } else {
                s->pos = *(vu0_v4 *)&hero_position_us.pos;
                vidcomic_blob_set_state_us(p, 14);
            }
        } else if (!seen) {
            vidcomic_blob_set_state_us(p, 5);
        } else {
            vidcomic_blob_set_state_us(p, 6);
        }
        break;
    case 15:
        if (!sphere_move_collide(p, &p->position, &s->velocity, &grav, D_L33_001DDB38_0034FBF8[idx], D_L33_001DDB38_0034FBF8[idx], 100.0f, s->sphere,
                               D_L33_001DDB80, 0.0f, 0, 0, 0, 0)) {
            p->collision = 0;
            p->mode_flags = (p->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(p, 1);
        }
        if (moby_is_triggered(p) || (s->alt_wake_cuboid != -1 && point_in_cuboid_us(&hero_position_us, s->alt_wake_cuboid, 0)) ||
            (s->alt_wake_cuboid == -1 && s->wake_cuboid != -1 && point_in_cuboid_us(&hero_position_us, s->wake_cuboid, 0)) ||
            (s->alt_wake_cuboid == -1 && s->wake_cuboid == -1 && func_L30_0034C9F8_0034FBF8(&hero_position_us, 1.5f))) {
            VidcomicBlobClass *ref;
            p->mode_flags &= 0xFFBE;
            ref = p->pclass;
            p->mode_flags |= ref->mode_bits & 0x1000;
            p->collision = ref->collision;
            if (p->oclass == 0x1761) {
                if (s->trigger_moby_index != -1) {
                    vidcomic_blob_set_state_us(p, 7);
                } else {
                    vidcomic_blob_set_state_us(p, 3);
                }
            } else if (p->oclass == 0x1760) {
                vidcomic_blob_set_state_us(p, 8);
            } else {
                if (p->position.x < hero_us.body_moby->position.x) {
                    p->rotation.z = angle_wrap_us(D_L33_001DD9C0_0034FBF8);
                } else {
                    p->rotation.z = angle_wrap_us(vidcomic_blob_yaw_neg_x_us);
                }
                moby_set_triggered(moby_table_base_us + s->trigger_moby_index * 256, 1);
                vidcomic_blob_set_state_us(p, 9);
            }
        }
        break;
    }
}
/* localdecomp:end func_L33_0034FBF8 */
