#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/cuboid.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L33_00350818 */
typedef struct {
    u8 pad0[0x14];
    u8 damage;
    u8 pad15[0x3B];
    vu0_v4 position;
    vu0_v4 velocity;
    u8 pad70[8];
    s32 timer;
    u8 pad7C[4];
    vu0_v4 target_position;
    f32 target_yaw;
    s32 turn_speed;
    s32 trigger_moby_index;
    s32 jump_cuboid;
    s32 wake_cuboid;
    u8 padA4[8];
    s32 alt_wake_cuboid;
    s32 ledge_cooldown;
    f32 accel;
    f32 max_speed;
    f32 turn_accel;
    f32 max_turn_speed;
} VidcomicBlobVars;

typedef struct {
    u8 pad0[0x10];
    s32 collision;
    u8 pad14[0x30];
    u16 mode_bits;
} VidcomicBlobClass;


extern struct Hero hero;
extern struct HeroPosition hero_position;
extern u8 *cuboid_table_base;
extern u8 *moby_table_base;
extern u8 *cuboid_table_base_vidcomic;
__asm__(".extern D_L33_001DFC00, 4");
extern u8 *moby_table_base_vidcomic;
__asm__(".extern D_L33_001DFB1C, 4");
extern u8 vidcomic_blob_droplet_emitter[] __attribute__((section(".sdata")));
extern u8 vidcomic_blob_goo_emitter[] __attribute__((section(".sdata")));
extern u8 vidcomic_blob_trail_emitter[] __attribute__((section(".sdata")));
extern vu0_v4 vidcomic_blob_coll_hit_point;

extern f32 vidcomic_blob_hop_end_frame[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD888, 4");
extern f32 vidcomic_blob_hop_damage_start_frame[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD8A8, 4");
extern f32 vidcomic_blob_hop_damage_end_frame[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD8B8, 4");
extern f32 vidcomic_blob_hop_damage_radius[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD8C8, 4");
extern f32 vidcomic_blob_near_distance[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD8D8, 4");
extern f32 D_L33_001DD900[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD900, 4");
extern f32 D_L33_001DD938[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD938, 4");
extern f32 D_L33_001DD948[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD948, 4");
extern f32 vidcomic_blob_gravity[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD998, 4");
extern f32 D_L33_001DD9E0[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD9E0, 4");
extern f32 D_L33_001DDA10[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDA10, 4");
extern f32 D_L33_001DDA50[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDA50, 4");
extern f32 vidcomic_blob_walk_anim_speed_divisor[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDAC0, 4");
extern s32 vidcomic_blob_effect_frames[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDAD0, 4");
extern f32 vidcomic_blob_radius[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDAF8, 4");

extern u8 D_L33_001DCFDC;
__asm__(".extern D_L33_001DCFDC, 1");
extern s32 D_L33_001DD85C;
__asm__(".extern D_L33_001DD85C, 4");
extern f32 vidcomic_blob_hero_height_range;
__asm__(".extern D_L33_001DD8E4, 4");
extern f32 D_L33_001DD968;
__asm__(".extern D_L33_001DD968, 4");
extern f32 vidcomic_blob_arrive_distance;
__asm__(".extern D_L33_001DD970, 4");
extern f32 vidcomic_blob_stop_speed;
__asm__(".extern D_L33_001DD974, 4");
extern f32 vidcomic_blob_yaw_tolerance;
__asm__(".extern D_L33_001DD978, 4");
extern f32 vidcomic_blob_yaw_neg_x;
__asm__(".extern D_L33_001DD97C, 4");
extern f32 vidcomic_blob_yaw_pos_x;
__asm__(".extern D_L33_001DD980, 4");
extern f32 vidcomic_blob_drop_gravity;
__asm__(".extern D_L33_001DD9A4, 4");
extern s32 vidcomic_blob_ledge_cooldown_frames;
__asm__(".extern D_L33_001DD9A8, 4");
extern f32 vidcomic_blob_walk_anim_rate;
__asm__(".extern D_L33_001DDA3C, 4");
extern f32 D_L33_001DDA74;
__asm__(".extern D_L33_001DDA74, 4");
extern f32 D_L33_001DDA78;
__asm__(".extern D_L33_001DDA78, 4");
extern f32 D_L33_001DDA7C;
__asm__(".extern D_L33_001DDA7C, 4");
extern f32 vidcomic_blob_drop_end_frame;
__asm__(".extern D_L33_001DDA80, 4");
extern f32 vidcomic_blob_drop_apex_offset;
__asm__(".extern D_L33_001DDA88, 4");
extern f32 vidcomic_blob_chase_boost;
__asm__(".extern D_L33_001DDAAC, 4");
extern f32 vidcomic_blob_ledge_jump_end_frame;
__asm__(".extern D_L33_001DDAEC, 4");
extern f32 vidcomic_blob_ledge_jump_start_frame;
__asm__(".extern D_L33_001DDAF0, 4");
extern f32 vidcomic_blob_split_rise_speed;
__asm__(".extern D_L33_001DDB38, 4");
extern f32 D_L33_001DDB40;
__asm__(".extern D_L33_001DDB40, 4");
extern s32 vidcomic_blob_anim_blend_frames;
__asm__(".extern D_L33_001DDB48, 4");
extern f32 vidcomic_blob_near_turn_scale;
__asm__(".extern D_L33_001DDB70, 4");
extern f32 vidcomic_blob_idle_chance;
__asm__(".extern D_L33_001DDB74, 4");
extern s32 vidcomic_blob_trail_interval_frames;
__asm__(".extern D_L33_001DDC90, 4");

extern s32 vidcomic_is_facing_hero(void *, f32, f32, f32);
extern void vidcomic_steer_towards_x(void *, void *, f32, f32, f32, f32, f32);
extern s32 sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void particle_emitter_update(void *, void *);
extern void vidcomic_ball_damage(void *, void *, s32, s32, s32, s32, f32, f32);
extern void vidcomic_view_bounds(f32, f32 *, f32 *, f32 *, f32 *);
extern s32 vidcomic_point_in_view(void *, f32);
extern s32 moby_jump_anim_update(void *, void *, f32, f32, f32, f32, f32, f32, f32);
extern void particle_l03_emitter_update(void *, void *);
extern s32 vidcomic_blob_budget_change(s32, s32, s32);
extern f32 vidcomic_blob_goal_x(void *);
extern void vidcomic_blob_pick_wander_target(void *);
extern void vidcomic_blob_common_update(void *);
extern s32 vidcomic_blob_ledge_ahead(void *, s32, s32, s32);
extern void vidcomic_blob_set_state(void *, s32);
extern void vidcomic_blob_init(void *);
s32 vidcomic_faces_left(u8 *);
extern void vidcomic_blob_spawn(void *, void *, s32, s32, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern f32 moby_anim_frame_number(void *);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern void moby_set_triggered(void *, s32);
extern s32 moby_is_triggered(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 timer_tick(void *);
extern f32 vec_length(void *);
extern f32 vec_distance(void *, void *);
extern f32 fast_cos(f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_wrap_front(f32);
extern void moby_remove(void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 lerp(f32, f32, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern s32 moby_play_sound(s32, s32, void *);

/* Update for the vid-comic splitting blob in its three sizes (classes 0x1761 large, 0x1760,
   0x175F small; probably the comic's amoeboids): waits to be woken, emerges or drops in,
   wanders, chases and hops at the hero, takes hits, and on death splits into two of the next
   size down. */
void vidcomic_blob_update(struct Moby *moby) {
    vu0_v4 gravity;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    f32 top;
    VidcomicBlobVars *pvars = moby->pvar;
    s32 size_index = 0x1761 - moby->oclass;
    s32 facing = vidcomic_is_facing_hero(moby, vidcomic_blob_yaw_neg_x, vidcomic_blob_yaw_pos_x, vidcomic_blob_yaw_tolerance) != 0;
    s32 hero_level;
    s32 hero_near;
    s32 hero_in_zone;
    s32 faces_left;
    s32 is_small;
    s32 landed;
    s32 child_size_index;
    f32 anim_frame;
    f32 yaw_gap;
    f32 speed_limit;
    f32 move_speed;
    f32 yaw_diff;
    f32 max_turn;
    f32 turn_accel;
    f32 walk_anim_speed;
    f32 facing_factor;
    f32 chase_speed;
    f32 chase_accel;
    f32 jump_x;
    f32 jump_y;
    struct Moby *ratchet_moby;

    hero_level = 0;
    if (hero.pos.z < vidcomic_blob_hero_height_range + moby->position.z) {
        if (moby->position.z - vidcomic_blob_hero_height_range < hero.pos.z) {
            hero_level = 1;
        }
    }
    hero_near = fabs_asm(hero.pos.x - moby->position.x) < vidcomic_blob_near_distance[size_index];
    hero_in_zone = 0;
    if (pvars->wake_cuboid == -1 || point_in_cuboid(&hero.pos, pvars->wake_cuboid, 0) != 0) {
        hero_in_zone = pvars->ledge_cooldown == 0;
    }
    yaw_gap = fabs_asm(angle_sub(vidcomic_blob_yaw_neg_x, moby->rotation.z));
    faces_left = 1;
    if (!(yaw_gap < fabs_asm(angle_sub(vidcomic_blob_yaw_pos_x, moby->rotation.z)))) {
        faces_left = 0;
    }
    anim_frame = moby_anim_frame_number(moby);
    qzero(&gravity);
    gravity.z = vidcomic_blob_gravity[size_index];
    is_small = moby->oclass == 0x175F;

    if (moby->state == 0) {
        vidcomic_blob_init(moby);
        if (pvars->jump_cuboid != -1) {
            vidcomic_blob_set_state(moby, 15);
        } else {
            vidcomic_blob_set_state(moby, 5);
        }
    }
    vidcomic_blob_common_update(moby);

    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby)) {
            pvars->target_position = *(vu0_v4 *)&hero_position.pos;
            pvars->velocity.x = 0.0f;
            moby->state_time = 0;
        }
        landed = sphere_move_collide(moby, &moby->position, &pvars->velocity, &gravity, vidcomic_blob_radius[size_index], vidcomic_blob_radius[size_index], 100.0f,
                                0.0f, 0.0f, D_L33_001DD968, 1, 1, 1, 0);
        if (vidcomic_blob_hop_damage_start_frame[size_index] <= anim_frame && anim_frame <= vidcomic_blob_hop_damage_end_frame[size_index]) {
            vidcomic_ball_damage(moby, &pvars->velocity, 1, 1, 0, 0, pvars->damage, vidcomic_blob_hop_damage_radius[size_index]);
        }
        if (++moby->state_time <= 20) {
            break;
        }
        if (!(moby->anim_flags & 2) && !(vidcomic_blob_hop_end_frame[size_index] <= anim_frame)) {
            break;
        }
        if (!landed) {
            vidcomic_blob_set_state(moby, 3);
        } else if (facing && hero_near && hero_level) {
            vidcomic_blob_set_state(moby, 1);
        } else if (!rand_int(0, 1)) {
            vidcomic_blob_set_state(moby, 13);
        } else if (hero_in_zone && hero_level) {
            if (facing) {
                vidcomic_blob_set_state(moby, 12);
            } else {
                pvars->target_position = *(vu0_v4 *)&hero_position.pos;
                vidcomic_blob_set_state(moby, 14);
            }
        } else {
            vidcomic_blob_set_state(moby, 5);
        }
        break;
    /* Burst: fades for a while, then spawns two smaller blobs thrown left and right (none for
       the smallest). */
    case 0x42:
        if (moby_state_entered(moby)) {
            pvars->timer = vidcomic_blob_effect_frames[size_index];
            D_L33_001DD85C += 3 - size_index;
        }
        if (!timer_tick(&pvars->timer)) {
            particle_emitter_update(vidcomic_blob_droplet_emitter, moby);
            particle_emitter_update(vidcomic_blob_goo_emitter, moby);
            moby->opacity = (f32)pvars->timer * 128.0f / (f32)vidcomic_blob_effect_frames[size_index];
            sphere_move_collide(moby, &moby->position, &pvars->velocity, &gravity, vidcomic_blob_radius[size_index], vidcomic_blob_radius[size_index], 100.0f, 0.0f,
                              0.0f, D_L33_001DD900[size_index], 1, 1, 1, 0);
            break;
        }
        v10.z = vidcomic_blob_split_rise_speed;
        v10.x = vidcomic_blob_gravity[size_index] * 5.0f / (2.0f * vidcomic_blob_split_rise_speed);
        child_size_index = moby->oclass == 0x1761 ? 1 : 2;
        if (hero.pos.x < moby->position.x) {
            v10.x = -v10.x;
        }
        if (moby->oclass != 0x175F) {
            if (moby->oclass == 0x1760) {
                moby_play_sound(6, 0, moby);
            } else {
                moby_play_sound(7, 0, moby);
            }
            v10.x *= rand_range(0.8f, 1.2f);
            vidcomic_blob_spawn(&moby->position, &v10, child_size_index, -1, -1, -1, 1);
            v10.x *= rand_range(0.4f, 0.6f);
            vidcomic_blob_spawn(&moby->position, &v10, child_size_index, -1, -1, -1, 1);
        }
        qzero(&pvars->velocity);
        vidcomic_blob_budget_change(0, moby->oclass, 0);
        moby_remove(moby);
        break;
    case 2:
        if (moby_state_entered(moby)) {
            pvars->timer = vidcomic_blob_effect_frames[size_index];
            moby_play_sound(is_small + 5, 0, moby);
            sphere_move_collide(moby, &moby->position, &pvars->velocity, &gravity, vidcomic_blob_radius[size_index], vidcomic_blob_radius[size_index], 100.0f, 0.0f,
                              0.0f, D_L33_001DD900[size_index], 1, 1, 1, 1);
        }
        if (moby->prev_seq == moby->cur_seq) {
            moby_jump_anim_update(moby, &moby->position, vidcomic_blob_radius[size_index], pvars->velocity.z, vidcomic_blob_gravity[size_index], D_L33_001DD948[size_index],
                              D_L33_001DD938[size_index], 0.0f, -1.0f);
        } else {
            moby->anim_speed = 1.0f;
        }
        if (!timer_tick(&pvars->timer)) {
            particle_emitter_update(vidcomic_blob_droplet_emitter, moby);
            particle_emitter_update(vidcomic_blob_goo_emitter, moby);
        }
        landed = sphere_move_collide(moby, &moby->position, &pvars->velocity, &gravity, vidcomic_blob_radius[size_index], vidcomic_blob_radius[size_index], 100.0f, 0.0f,
                                0.0f, D_L33_001DD900[size_index], 1, 1, 1, 1);
        if ((moby->anim_flags & 2) || (size_index == 2 && pvars->velocity.z <= 0.0f && D_L33_001DD948[size_index] <= anim_frame) ||
            (size_index < 2 && pvars->velocity.z <= 0.0f && D_L33_001DD948[size_index] <= anim_frame && landed)) {
            vidcomic_blob_set_state(moby, 0x42);
        }
        break;
    case 3:
        if (sphere_move_collide(moby, &moby->position, &pvars->velocity, &gravity, vidcomic_blob_radius[size_index], vidcomic_blob_radius[size_index], 100.0f, 100.0f,
                              0.0f, D_L33_001DD968, 1, 1, 1, 0)) {
            vidcomic_blob_set_state(moby, 11);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            pvars->timer = vidcomic_blob_effect_frames[size_index];
            moby_play_sound(is_small + 3, 0, moby);
            moby_play_sound(is_small | 4, 0, moby);
            sphere_move_collide(moby, &moby->position, &pvars->velocity, &gravity, vidcomic_blob_radius[size_index], vidcomic_blob_radius[size_index], 100.0f, 0.0f,
                              0.0f, D_L33_001DD9E0[size_index], 1, 1, 1, 0);
        }
        if (!timer_tick(&pvars->timer)) {
            particle_emitter_update(vidcomic_blob_droplet_emitter, moby);
        }
        landed = sphere_move_collide(moby, &moby->position, &pvars->velocity, &gravity, vidcomic_blob_radius[size_index], vidcomic_blob_radius[size_index], 100.0f, 0.0f,
                                0.0f, D_L33_001DD9E0[size_index], 1, 1, 1, 0);
        if (!(moby->anim_flags & 2) && !(D_L33_001DDA10[size_index] < anim_frame && moby->prev_seq == moby->cur_seq)) {
            break;
        }
        if (!landed) {
            vidcomic_blob_set_state(moby, 3);
        } else if (facing && hero_near && hero_level) {
            vidcomic_blob_set_state(moby, 1);
        } else if (!hero_in_zone) {
            vidcomic_blob_set_state(moby, 5);
        } else if (!hero_level) {
            vidcomic_blob_set_state(moby, 6);
        } else if (facing) {
            vidcomic_blob_set_state(moby, 12);
        } else {
            pvars->target_position = *(vu0_v4 *)&hero_position.pos;
            vidcomic_blob_set_state(moby, 14);
        }
        break;
    case 5:
        if (!sphere_move_collide(moby, &moby->position, &pvars->velocity, &gravity, vidcomic_blob_radius[size_index], vidcomic_blob_radius[size_index], 100.0f, 0.0f,
                               D_L33_001DDB40, pvars->accel, 1, 1, 1, 0)) {
            vidcomic_blob_set_state(moby, 3);
        } else if (facing && hero_near && hero_level) {
            vidcomic_blob_set_state(moby, 1);
        } else if (hero_in_zone && hero_level) {
            if (facing) {
                vidcomic_blob_set_state(moby, 12);
            } else {
                pvars->target_position = *(vu0_v4 *)&hero_position.pos;
                vidcomic_blob_set_state(moby, 14);
            }
        } else if (moby->anim_flags & 2) {
            pvars->target_position = moby->position;
            pvars->target_position.x += vidcomic_faces_left((u8 *)moby) ? 4.0f : -4.0f;
            vidcomic_blob_set_state(moby, 14);
        }
        break;
    case 6:
        if (moby_state_entered(moby)) {
            vidcomic_blob_pick_wander_target(moby);
            pvars->timer = 0;
        }
        v10 = pvars->target_position;
        v10.x = vidcomic_blob_goal_x(moby);
        vidcomic_steer_towards_x(moby, &pvars->velocity, v10.x, vidcomic_blob_arrive_distance, pvars->max_speed, pvars->accel, pvars->accel);
        landed = sphere_move_collide(moby, &moby->position, &pvars->velocity, &gravity, vidcomic_blob_radius[size_index], vidcomic_blob_radius[size_index], 100.0f, pvars->max_speed,
                                D_L33_001DDB40, 0.0f, 1, 1, 1, 0);
        {
            f32 spd = vidcomic_blob_walk_anim_rate * vec_length(&pvars->velocity) / vidcomic_blob_walk_anim_speed_divisor[size_index];
            moby->anim_speed = spd;
            if (spd > 5.0f) {
                moby->anim_speed = 5.0f;
            } else if (spd < 0.5f) {
                moby->anim_speed = 0.5f;
            }
        }
        if (timer_tick(&pvars->timer)) {
            if (!D_L33_001DCFDC) {
                particle_l03_emitter_update(vidcomic_blob_trail_emitter, moby);
            }
            pvars->timer = vidcomic_blob_trail_interval_frames;
        }
        if (!landed) {
            vidcomic_blob_set_state(moby, 3);
        } else if (facing && hero_near && hero_level) {
            vidcomic_blob_set_state(moby, 1);
        } else if (hero_in_zone && hero_level) {
            if (facing) {
                vidcomic_blob_set_state(moby, 12);
            } else {
                pvars->target_position = *(vu0_v4 *)&hero_position.pos;
                vidcomic_blob_set_state(moby, 14);
            }
        } else if (vec_distance(&pvars->target_position, &moby->position) < vidcomic_blob_arrive_distance || vidcomic_blob_ledge_ahead(moby, faces_left, facing, 0)) {
            vidcomic_blob_set_state(moby, 5);
        }
        break;
    case 7:
        if (moby_state_entered(moby)) {
            qzero(&pvars->velocity);
        }
        if (vidcomic_blob_ledge_jump_start_frame < anim_frame && anim_frame < vidcomic_blob_ledge_jump_end_frame) {
            v10 = pvars->position;
            v20 = ((Cuboid *)cuboid_table_base_vidcomic)[pvars->jump_cuboid].position;
            math_lerp_vec4(&moby->position, &v10, &v20, (anim_frame - vidcomic_blob_ledge_jump_start_frame) / (vidcomic_blob_ledge_jump_end_frame - vidcomic_blob_ledge_jump_start_frame));
            if (vidcomic_blob_ledge_jump_start_frame + vidcomic_blob_ledge_jump_end_frame < 2.0f * anim_frame && pvars->trigger_moby_index != -1) {
                moby_set_triggered(moby_table_base_vidcomic + pvars->trigger_moby_index * 256, 1);
            }
        } else if (vidcomic_blob_ledge_jump_end_frame < anim_frame) {
            sphere_move_collide(moby, &moby->position, &pvars->velocity, &gravity, vidcomic_blob_radius[size_index], vidcomic_blob_radius[size_index], 100.0f, 0.0f,
                              D_L33_001DDB40, 0.0f, 1, 1, 1, 0);
        }
        if (moby->anim_flags & 2) {
            pvars->target_position = *(vu0_v4 *)&hero_position.pos;
            vidcomic_blob_set_state(moby, 14);
        }
        break;
    case 8:
        if (moby_state_entered(moby)) {
            vidcomic_view_bounds(1.0f, 0, 0, 0, &top);
            v20 = moby->position;
            v30 = moby->position;
            jump_y = hero.pos.y;
            jump_x = ((Cuboid *)cuboid_table_base)[pvars->jump_cuboid].position.x;
            v30.x = jump_x;
            v30.y = jump_y;
            v20.y = jump_y;
            v20.x = jump_x;
            v20.z = top;
            if (!coll_line(&v20, &v30, 2, 0, 0)) {
                vidcomic_blob_set_state(moby, 0x42);
                break;
            }
            top = vidcomic_blob_coll_hit_point.z + vidcomic_blob_drop_apex_offset;
            qzero(&pvars->velocity);
            pvars->velocity.z = sqrt_asm(fabs_asm(2.0f * vidcomic_blob_drop_gravity * (top - moby->position.z)));
            moby->state_time = sqrt_asm(fabs_asm((top - moby->position.z) * 2.0f / vidcomic_blob_drop_gravity));
            pvars->timer = moby->state_time;
            pvars->velocity.x = (((Cuboid *)cuboid_table_base)[pvars->jump_cuboid].position.x - pvars->position.x) / moby->state_time;
            pvars->turn_speed = 0;
            moby->rotation.z = angle_wrap_front(moby->position.x < hero.body_moby->position.x ? vidcomic_blob_yaw_pos_x : vidcomic_blob_yaw_neg_x);
        }
        {
            s32 cnt = moby->state_time - 1;
            if (cnt < 0) {
                cnt = 0;
            }
            moby->state_time = cnt;
        }
        moby->position.y = lerp(pvars->position.y, hero.pos.y, 1.0f - (f32)moby->state_time / (f32)pvars->timer);
        if (pvars->velocity.z < 0.0f) {
            moby->collision = ((VidcomicBlobClass *)moby->pclass)->collision;
        }
        moby_jump_anim_update(moby, &moby->position, vidcomic_blob_radius[size_index], pvars->velocity.z, vidcomic_blob_drop_gravity, D_L33_001DDA78, D_L33_001DDA7C,
                          0.0f, -1.0f);
        qzero(&v10);
        v10.z = vidcomic_blob_drop_gravity;
        if (D_L33_001DDA7C <= anim_frame) {
            pvars->target_yaw = moby->position.x < hero.pos.x ? vidcomic_blob_yaw_pos_x : vidcomic_blob_yaw_neg_x;
            if (vidcomic_blob_yaw_tolerance < fabs_asm(angle_sub(pvars->target_yaw, moby->rotation.z))) {
                {
                    f32 q2 = pvars->turn_accel * vidcomic_blob_near_turn_scale;
                    f32 r2 = pvars->max_turn_speed * vidcomic_blob_near_turn_scale;
                    angle_approach(&moby->rotation.z, &pvars->turn_speed, pvars->target_yaw == 0.0f ? -1 : 1, pvars->target_yaw, q2, q2, r2);
                }
            }
            move_speed = 0.0f;
        } else {
            move_speed = 100.0f;
        }
        sphere_move_collide(moby, &moby->position, &pvars->velocity, &v10, vidcomic_blob_radius[size_index], vidcomic_blob_radius[size_index], 100.0f, move_speed,
                          D_L33_001DDB40, 0.0f, 1, 1, 1, 0);
        if (vidcomic_blob_drop_end_frame <= anim_frame || (moby->anim_flags & 2)) {
            pvars->target_position = *(vu0_v4 *)&hero_position.pos;
            vidcomic_blob_set_state(moby, 14);
        }
        break;
    case 9:
        moby_state_entered(moby);
        if (sphere_move_collide(moby, &moby->position, &pvars->velocity, &gravity, vidcomic_blob_radius[size_index], vidcomic_blob_radius[size_index], 100.0f, pvars->max_speed,
                              D_L33_001DDB40, 0.0f, 1, 1, 1, 0)) {
            vidcomic_blob_set_state(moby, 10);
        }
        break;
    case 10:
    case 11:
        if (moby_state_entered(moby)) {
            pvars->turn_speed = 0;
        }
        landed = sphere_move_collide(moby, &moby->position, &pvars->velocity, &gravity, vidcomic_blob_radius[size_index], vidcomic_blob_radius[size_index], 100.0f, 0.0f,
                                D_L33_001DDB40, 0.0f, 1, 1, 1, 0);
        {
            f32 tgt;
            if (moby->position.x < hero.pos.x) {
                tgt = vidcomic_blob_yaw_pos_x;
            } else {
                tgt = vidcomic_blob_yaw_neg_x;
            }
            pvars->target_yaw = tgt;
        }
        if (vidcomic_blob_yaw_tolerance < fabs_asm(angle_sub(pvars->target_yaw, moby->rotation.z))) {
            {
                f32 q2 = pvars->turn_accel * vidcomic_blob_near_turn_scale;
                f32 r2 = pvars->max_turn_speed * vidcomic_blob_near_turn_scale;
                angle_approach(&moby->rotation.z, &pvars->turn_speed, pvars->target_yaw == 0.0f ? -1 : 1, pvars->target_yaw, q2, q2, r2);
            }
        }
        if (!landed) {
            vidcomic_blob_set_state(moby, 3);
        }
        if ((moby->anim_flags & 2) || (moby->state == 11 && D_L33_001DDA50[size_index] <= anim_frame) ||
            (moby->state == 10 && D_L33_001DDA74 <= anim_frame)) {
            if (facing && hero_near && hero_level) {
                vidcomic_blob_set_state(moby, 1);
            } else if (hero_in_zone && hero_level) {
                if (facing) {
                    vidcomic_blob_set_state(moby, 12);
                } else {
                    pvars->target_position = *(vu0_v4 *)&hero_position.pos;
                    vidcomic_blob_set_state(moby, 14);
                }
            } else {
                vidcomic_blob_set_state(moby, 5);
            }
        }
        break;
    case 12:
        if (moby_state_entered(moby)) {
            pvars->timer = 0;
        }
        pvars->target_position = *(vu0_v4 *)&hero_position.pos;
        v10 = pvars->target_position;
        v10.x = vidcomic_blob_goal_x(moby);
        ratchet_moby = hero_position.moby;
        chase_speed = pvars->max_speed;
        chase_accel = pvars->accel;
        if ((ratchet_moby->rotation.z < 1.5707964f && moby->position.x < ratchet_moby->position.x) || (1.5707964f <= ratchet_moby->rotation.z && ratchet_moby->position.x < moby->position.x)) {
            chase_speed *= vidcomic_blob_chase_boost;
            chase_accel *= vidcomic_blob_chase_boost;
        }
        vidcomic_steer_towards_x(moby, &pvars->velocity, v10.x, vidcomic_blob_arrive_distance, chase_speed, chase_accel, chase_accel);
        landed = sphere_move_collide(moby, &moby->position, &pvars->velocity, &gravity, vidcomic_blob_radius[size_index], vidcomic_blob_radius[size_index], 100.0f, chase_speed,
                                D_L33_001DDB40, 0.0f, 1, 1, 1, 0);
        if (vec_length(&pvars->velocity) < vidcomic_blob_stop_speed && fabs_asm(v10.x - moby->position.x) < vidcomic_blob_radius[size_index]) {
            if (!(moby->cur_seq == 1 || moby->cur_seq == 2 || moby->cur_seq == 9) || (moby->anim_flags & 2)) {
                if (!rand_int(0, 2)) {
                    if (moby->cur_seq != 1) {
                        moby_anim_blend(moby, 1, rand_range(0.0f, 4.0f), vidcomic_blob_anim_blend_frames);
                    }
                } else if (!rand_int(0, 1)) {
                    if (moby->cur_seq != 2) {
                        moby_anim_blend(moby, 2, rand_range(0.0f, 4.0f), vidcomic_blob_anim_blend_frames);
                    }
                } else {
                    if (moby->cur_seq != 9) {
                        moby_anim_blend(moby, 9, rand_range(0.0f, 4.0f), vidcomic_blob_anim_blend_frames);
                    }
                }
                moby->anim_speed = 1.0f;
            }
        } else {
            f32 spd;
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, (vidcomic_blob_anim_blend_frames * 5 + 2) / 6);
            }
            spd = vidcomic_blob_walk_anim_rate * vec_length(&pvars->velocity) / vidcomic_blob_walk_anim_speed_divisor[size_index];
            moby->anim_speed = spd;
            if (spd > 5.0f) {
                moby->anim_speed = 5.0f;
            } else if (spd < 0.5f) {
                moby->anim_speed = 0.5f;
            }
        }
        if (timer_tick(&pvars->timer)) {
            if (!D_L33_001DCFDC) {
                particle_l03_emitter_update(vidcomic_blob_trail_emitter, moby);
            }
            pvars->timer = vidcomic_blob_trail_interval_frames;
        }
        if (vidcomic_blob_ledge_ahead(moby, faces_left, facing, 1)) {
            pvars->ledge_cooldown = vidcomic_blob_ledge_cooldown_frames;
        }
        if (!landed) {
            vidcomic_blob_set_state(moby, 3);
        } else if (facing && hero_near && hero_level) {
            vidcomic_blob_set_state(moby, 1);
        } else if (!hero_in_zone || (hero_near && !hero_level)) {
            vidcomic_blob_set_state(moby, 5);
        } else if (!facing) {
            vidcomic_blob_set_state(moby, 14);
        }
        break;
    case 13:
        if (!sphere_move_collide(moby, &moby->position, &pvars->velocity, &gravity, vidcomic_blob_radius[size_index], vidcomic_blob_radius[size_index], 100.0f, 0.0f,
                               D_L33_001DDB40, 0.0f, 1, 1, 1, 0)) {
            vidcomic_blob_set_state(moby, 3);
        } else if (facing && hero_near && hero_level) {
            vidcomic_blob_set_state(moby, 1);
        } else if (moby->anim_flags & 2) {
            if (hero_in_zone && hero_level) {
                if (facing) {
                    vidcomic_blob_set_state(moby, 12);
                } else {
                    pvars->target_position = *(vu0_v4 *)&hero_position.pos;
                    vidcomic_blob_set_state(moby, 14);
                }
            } else {
                vidcomic_blob_set_state(moby, 5);
            }
        }
        break;
    case 14:
        if (moby_state_entered(moby)) {
            pvars->target_yaw = moby->position.x < pvars->target_position.x ? vidcomic_blob_yaw_pos_x : vidcomic_blob_yaw_neg_x;
            pvars->velocity.x = 0.0f;
            pvars->turn_speed = 0;
        }
        yaw_diff = angle_sub(pvars->target_yaw, moby->rotation.z);
        max_turn = pvars->max_turn_speed;
        if (hero_near) {
            max_turn *= vidcomic_blob_near_turn_scale;
        }
        turn_accel = pvars->turn_accel;
        if (hero_near) {
            turn_accel *= vidcomic_blob_near_turn_scale;
        }
        if (vidcomic_blob_yaw_tolerance < fabs_asm(yaw_diff)) {
            angle_approach(&moby->rotation.z, &pvars->turn_speed, pvars->target_yaw == 0.0f ? -1 : 1, pvars->target_yaw, turn_accel, turn_accel, max_turn);
            if (yaw_diff > 2.0943952f) {
                yaw_diff = 2.0943952f;
            } else if (yaw_diff < -2.0943952f) {
                yaw_diff = -2.0943952f;
            }
            walk_anim_speed = vec_length(&pvars->velocity) / vidcomic_blob_walk_anim_speed_divisor[size_index];
            facing_factor = fast_cos(angle_wrap_front(yaw_diff));
            if (facing_factor < 0.0f) {
                facing_factor = 0.0f;
            }
            moby->anim_speed = lerp(walk_anim_speed, vidcomic_blob_near_turn_scale, fabs_asm(yaw_diff) / 2.0943952f);
            speed_limit = pvars->max_speed * fabs_asm(facing_factor);
            if (vidcomic_blob_ledge_ahead(moby, faces_left, facing, 0)) {
                speed_limit = 0.0f;
            }
            v10 = pvars->target_position;
            v10.x = vidcomic_blob_goal_x(moby);
            vidcomic_steer_towards_x(moby, &pvars->velocity, v10.x, vidcomic_blob_near_distance[size_index], pvars->max_speed, pvars->accel, pvars->accel);
            if (speed_limit < pvars->velocity.x) {
                pvars->velocity.x = speed_limit;
            } else if (pvars->velocity.x < -speed_limit) {
                pvars->velocity.x = -speed_limit;
            }
            if (!sphere_move_collide(moby, &moby->position, &pvars->velocity, &gravity, vidcomic_blob_radius[size_index], vidcomic_blob_radius[size_index], 100.0f, speed_limit,
                                   D_L33_001DDB40, pvars->accel, 1, 1, 1, 0)) {
                vidcomic_blob_set_state(moby, 3);
            }
        } else if (facing && hero_near && hero_level) {
            vidcomic_blob_set_state(moby, 1);
        } else if (rand_range(0.0f, 1.0f) < vidcomic_blob_idle_chance) {
            vidcomic_blob_set_state(moby, 13);
        } else if (hero_in_zone && hero_level) {
            if (facing) {
                vidcomic_blob_set_state(moby, 12);
            } else {
                pvars->target_position = *(vu0_v4 *)&hero_position.pos;
                vidcomic_blob_set_state(moby, 14);
            }
        } else if (!hero_in_zone) {
            vidcomic_blob_set_state(moby, 5);
        } else {
            vidcomic_blob_set_state(moby, 6);
        }
        break;
    /* Dormant: once triggered or the hero enters the wake cuboid, restores collision and enters
       according to its size. */
    case 15:
        if (!sphere_move_collide(moby, &moby->position, &pvars->velocity, &gravity, vidcomic_blob_radius[size_index], vidcomic_blob_radius[size_index], 100.0f, pvars->max_speed,
                               D_L33_001DDB40, 0.0f, 0, 0, 0, 0)) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
        }
        if (moby_is_triggered(moby) || (pvars->alt_wake_cuboid != -1 && point_in_cuboid(&hero_position, pvars->alt_wake_cuboid, 0)) ||
            (pvars->alt_wake_cuboid == -1 && pvars->wake_cuboid != -1 && point_in_cuboid(&hero_position, pvars->wake_cuboid, 0)) ||
            (pvars->alt_wake_cuboid == -1 && pvars->wake_cuboid == -1 && vidcomic_point_in_view(&hero_position, 1.5f))) {
            VidcomicBlobClass *ref;
            moby->mode_flags &= 0xFFBE;
            ref = moby->pclass;
            moby->mode_flags |= ref->mode_bits & 0x1000;
            moby->collision = ref->collision;
            if (moby->oclass == 0x1761) {
                if (pvars->trigger_moby_index != -1) {
                    vidcomic_blob_set_state(moby, 7);
                } else {
                    vidcomic_blob_set_state(moby, 3);
                }
            } else if (moby->oclass == 0x1760) {
                vidcomic_blob_set_state(moby, 8);
            } else {
                if (moby->position.x < hero.body_moby->position.x) {
                    moby->rotation.z = angle_wrap_front(vidcomic_blob_yaw_pos_x);
                } else {
                    moby->rotation.z = angle_wrap_front(vidcomic_blob_yaw_neg_x);
                }
                moby_set_triggered(moby_table_base + pvars->trigger_moby_index * 256, 1);
                vidcomic_blob_set_state(moby, 9);
            }
        }
        break;
    }
}
/* localdecomp:end func_L33_00350818 */
