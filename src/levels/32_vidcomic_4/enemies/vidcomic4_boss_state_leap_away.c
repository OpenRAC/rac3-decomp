#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_32.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_4.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/vidcomic_4_records.h"

/* declared by functions of L32_003A0BB8.c, which this file was cut from */
void moby_set_state(s32, s32, s32);
s32 moby_state_entered(void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern void moby_set_triggered(void *, s32);
extern u8 *moby_array;

/* declared by functions of L32_003A44A8.c, which this file was cut from */
extern u8 *vidcomic4_boss_projectiles[];
extern s32 vidcomic4_boss_top_section_health;
extern s32 vidcomic4_boss_emitter;
extern u8 player_bolts[];
extern void moby_sounds_stop(void *, s32);
extern u8 vidcomic4_boss_melee_hit_hero;
extern f32 rand_range(f32, f32);
void vidcomic4_boss_set_state(void *, s32);
extern f32 vidcomic4_boss_collision_radius;
extern f32 vidcomic4_boss_max_fall_speed;
extern f32 vidcomic4_boss_ground_braking;
extern s32 moby_state_entered(void *);
extern s32 sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void vidcomic4_boss_set_state(void *, s32);
extern s32 vidcomic4_boss_leap_flinch_cooldown;
extern s32 timer_tick(void *);
extern void vidcomic4_boss_choose_attack(void *arg0);

/* localdecomp:start func_L32_003A5E48 */
extern f32 vidcomic4_boss_yaw_facing_pos_x;
extern f32 vidcomic4_boss_yaw_facing_neg_x;
extern f32 vidcomic4_boss_leap_braking;
extern s32 vidcomic4_boss_leap_fade_frames;
extern f32 vidcomic4_boss_airborne_anim_frame;
extern f32 vidcomic4_boss_recover_end_frame;
extern f32 vidcomic4_boss_arrive_distance;
extern f32 vidcomic4_boss_facing_tolerance;
__asm__(".extern D_L32_001DE8E8, 4");
__asm__(".extern D_L32_001DE8E4, 4");
__asm__(".extern D_L32_001DEA44, 4");
__asm__(".extern D_L32_001DE9BC, 4");
__asm__(".extern D_L32_001DEAD8, 4");
__asm__(".extern D_L32_001DE944, 4");
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DE940, 4");
__asm__(".extern D_L32_001DE8F4, 4");
__asm__(".extern D_L32_001DE934, 4");
extern u8 vidcomic4_boss_volume_table[];
__asm__(".extern D_L32_001E2320, 16");
extern f32 moby_anim_frame_number(void *);
extern void moby_volume_table_build(void *, void *);
extern void particle_emitter_update(void *, void *);
s32 moby_anim_reach_frame(struct Moby *, s32, f32);
extern void vidcomic4_boss_pick_retreat_target(void *);
extern f32 angle_sub(f32, f32);

/* Boss state 4: a long leap to the far end of the arena, fading out on the way up and back in on
   the way down, with particles. On landing it picks a retreat spot and turns to face or walks
   there. */
void vidcomic4_boss_state_leap_away(struct Moby *moby) {
    struct Vidcomic4BossVars *pvars = moby->pvar;
    f32 frame;
    f32 distance;
    f32 gravity;
    f32 x;
    f32 k;
    s32 air_frames;
    s32 half_frames;
    s32 frames_left;
    s32 lim;
    s32 alpha;
    s32 alpha_step;
    s32 was_opaque;
    s8 old_alpha;

    frame = moby_anim_frame_number(moby);
    if (moby_state_entered(moby) != 0) {
        x = moby->position.x;
        if (moby->rotation.z == vidcomic4_boss_yaw_facing_pos_x) {
            distance = pvars->x_min - x;
        } else {
            distance = pvars->x_max - x;
        }
        gravity = vidcomic4_boss_leap_braking;
        if (!(distance < 0.0f)) {
            gravity = -gravity;
        }
        lim = vidcomic4_boss_leap_fade_frames;
        pvars->cooldown = vidcomic4_boss_leap_flinch_cooldown;
        air_frames = (s32)sqrt_asm(distance * -2.0f / gravity);
        half_frames = air_frames / 2;
        pvars->timer_A8 = air_frames;
        if (lim < half_frames) {
            half_frames = lim;
        }
        pvars->half_frames = half_frames;
        pvars->velocity_90 = -gravity * (f32)air_frames;
        moby_volume_table_build(moby, vidcomic4_boss_volume_table);
        particle_emitter_update(&vidcomic4_boss_emitter, moby);
    }
    if (pvars->half_frames >= 0) {
        alpha_step = (s32)((pvars->half_frames < pvars->timer_A8 ? -127.0f : 127.0f) / (f32)vidcomic4_boss_leap_fade_frames);
        alpha = moby->opacity;
        old_alpha = alpha;
        alpha += alpha_step;
        was_opaque = (u8)old_alpha >= 0x7F;
        if (alpha < 0) {
            alpha = 0;
        }
        if (alpha >= 0x80) {
            alpha = 0x7F;
        }
        moby->opacity = alpha;
        if ((u8)alpha < 0x7F) {
            moby->mode_flags |= 8;
        } else {
            moby->mode_flags &= ~8;
            if (!was_opaque) {
                moby_volume_table_build(moby, vidcomic4_boss_volume_table);
        particle_emitter_update(&vidcomic4_boss_emitter, moby);
            }
        }
    }
    frames_left = pvars->timer_A8;
    if (frames_left != 0) {
        k = vidcomic4_boss_airborne_anim_frame;
        frames_left--;
        pvars->timer_A8 = frames_left;
        moby_anim_reach_frame(moby, frames_left, k);
    } else {
        moby->anim_speed = 1.0f;
    }
    pvars->collision = sphere_move_collide(moby, &moby->position, &pvars->velocity_90, &pvars->gravity,
        vidcomic4_boss_collision_radius, vidcomic4_boss_collision_radius, vidcomic4_boss_max_fall_speed, 0.0f, 0.0f, vidcomic4_boss_leap_braking, 1, 1, 1, 0);
    if ((moby->anim_flags & 2) || vidcomic4_boss_recover_end_frame <= frame) {
        pvars->half_frames = -1;
        moby->opacity = 0x7F;
        moby->mode_flags &= ~8;
        pvars->state = -1;
        vidcomic4_boss_pick_retreat_target(moby);
        x = moby->position.x;
        if (fabs_asm(pvars->unk_E0 - x) < vidcomic4_boss_arrive_distance) {
            if (fabs_asm(angle_sub(x < pvars->unk_17C ? vidcomic4_boss_yaw_facing_pos_x : vidcomic4_boss_yaw_facing_neg_x, moby->rotation.z)) <= vidcomic4_boss_facing_tolerance) {
                vidcomic4_boss_set_state(moby, 1);
            } else {
                vidcomic4_boss_set_state(moby, 0x12);
            }
        } else {
            vidcomic4_boss_set_state(moby, 0xD);
        }
    }
}
/* localdecomp:end func_L32_003A5E48 */

/* localdecomp:start func_L32_003A6168 */
extern f32 vidcomic4_boss_knockback_speed;
extern f32 vidcomic4_boss_knockback_braking;
extern s32 vidcomic4_boss_flinch_cooldown;
extern f32 vidcomic4_boss_knockback_swing_frame;
__asm__(".extern D_L32_001DE8E8, 4");
__asm__(".extern D_L32_001DE934, 4");
__asm__(".extern D_L32_001DE914, 4");
__asm__(".extern D_L32_001DEA48, 4");
__asm__(".extern D_L32_001DE9C8, 4");
__asm__(".extern D_L32_001DE944, 4");
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DE940, 4");
__asm__(".extern D_L32_001DEB34, 4");
s32 moby_anim_reach_frame(struct Moby *, s32, f32);
s32 sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
void vidcomic4_boss_set_state(void *, s32);


/* Boss state 5, knocked back: slides away for a time set by the speed, then goes into a melee
   swing, early if the hero is already in range. */
void vidcomic4_boss_state_knockback(struct Moby *moby) {
    struct Vidcomic4BossVars *pvars = moby->pvar;
    f32 frame;
    f32 speed;
    s32 frames_left;

    frame = moby_anim_frame_number(moby);
    if (moby_state_entered(moby) != 0) {
        if (fabs_asm(moby->rotation.z - vidcomic4_boss_yaw_facing_pos_x) < vidcomic4_boss_facing_tolerance) {
            speed = -vidcomic4_boss_knockback_speed;
        } else {
            speed = vidcomic4_boss_knockback_speed;
        }
        pvars->timer_A8 = fabs_asm(speed) / vidcomic4_boss_knockback_braking;
        pvars->velocity_90 = speed;
        if (pvars->cooldown < vidcomic4_boss_flinch_cooldown) {
            pvars->cooldown = vidcomic4_boss_flinch_cooldown;
        }
    }
    frames_left = pvars->timer_A8;
    if (frames_left != 0) {
        frames_left--;
        pvars->timer_A8 = frames_left;
        moby_anim_reach_frame(moby, frames_left, vidcomic4_boss_airborne_anim_frame);
    } else {
        moby->anim_speed = 1.0f;
    }
    pvars->collision = sphere_move_collide(moby, &moby->position, &pvars->velocity_90, &pvars->gravity,
        vidcomic4_boss_collision_radius, vidcomic4_boss_collision_radius, vidcomic4_boss_max_fall_speed, 0.0f, 0.0f, vidcomic4_boss_knockback_braking, 1, 1, 1, 0);
    if ((moby->anim_flags & 2) || vidcomic4_boss_recover_end_frame <= frame) {
        vidcomic4_boss_set_state(moby, pvars->facing != 0 ? 16 : 15);
    }
    if (vidcomic4_boss_knockback_swing_frame <= frame && pvars->hero_near_x != 0 && pvars->hero_near_z != 0) {
        vidcomic4_boss_set_state(moby, pvars->facing != 0 ? 16 : 15);
    }
}
/* localdecomp:end func_L32_003A6168 */

/* localdecomp:start func_L32_003A6308 */
extern s32 vidcomic4_boss_wait_frames;
extern s32 vidcomic4_boss_anim_blend_ticks;
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DEA50, 4");
__asm__(".extern D_L32_001DE990, 4");
__asm__(".extern D_L32_001DEA74, 4");
__asm__(".extern D_L32_001DE964, 1");

/* Boss state 6: waits for its timer while moving with collision. If a melee swing hit earlier
   and the hero is in front it goes to state 0x11; otherwise it chooses the next attack when the
   timer ends. */
void vidcomic4_boss_state_recover(struct Moby *moby) {
    struct Vidcomic4BossVars *pvars = moby->pvar;
    s32 collision, a, b;
    if (moby_state_entered(moby)) {
        pvars->timer_A8 = vidcomic4_boss_wait_frames;
    }
    collision = sphere_move_collide(moby, &moby->position, &pvars->velocity_90, &pvars->gravity, vidcomic4_boss_collision_radius, vidcomic4_boss_collision_radius, vidcomic4_boss_max_fall_speed, 0.0f, 0.0f, vidcomic4_boss_ground_braking, 1, 1, 1, 0);
    a = vidcomic4_boss_wait_frames;
    b = vidcomic4_boss_anim_blend_ticks;
    pvars->collision = collision;
    if (pvars->timer_A8 < a - b && vidcomic4_boss_melee_hit_hero && pvars->unk_FC) {
        vidcomic4_boss_set_state(moby, 0x11);
    } else if (timer_tick(&pvars->timer_A8)) {
        vidcomic4_boss_choose_attack(moby);
    }
}
/* localdecomp:end func_L32_003A6308 */

/* localdecomp:start func_L32_003A63E0 */
extern f32 vidcomic4_boss_jump_takeoff_frame;
extern f32 vidcomic4_boss_jump_gravity;
extern f32 vidcomic4_boss_jump_distance_min;
extern f32 vidcomic4_boss_jump_height_per_distance;
extern f32 vidcomic4_boss_jump_height_max;
extern f32 vidcomic4_boss_jump_height_min;
extern f32 vidcomic4_boss_jump_speed_max;
__asm__(".extern D_L32_001DE994, 4");
__asm__(".extern D_L32_001DE950, 4");
__asm__(".extern D_L32_001DE998, 4");
__asm__(".extern D_L32_001DE9B0, 4");
__asm__(".extern D_L32_001DE9A8, 4");
__asm__(".extern D_L32_001DE9AC, 4");
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DEA80, 4");
__asm__(".extern D_L32_001DEA50, 4");
extern void vidcomic4_boss_pick_jump_target(void *);

/* Boss state 7, jump take-off: at a set animation frame it computes the vertical and horizontal
   speeds needed to reach the target x. It goes to state 8 when the animation ends, or 9 if
   already falling. */
void vidcomic4_boss_state_jump(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    struct Vidcomic4BossStateJumpVars *pvars = moby->pvar;
    f32 gravity_vec[4] __attribute__((aligned(16)));
    f32 frame;
    f32 distance;
    f32 height;
    f32 negative_min;
    f32 gravity;
    f32 z_speed;
    s32 air_frames;

    frame = moby_anim_frame_number(moby);
    if (moby_state_entered(moby) != 0) {
        vidcomic4_boss_pick_jump_target(moby);
        pvars->unk_120 = 0;
        pvars->velocity_x = 0.0f;
    }
    if (vidcomic4_boss_jump_takeoff_frame <= frame && pvars->unk_120 == 0 && moby->prev_seq == moby->cur_seq) {
        *(s32 *)&pvars->unk_120 = 1;
        negative_min = -vidcomic4_boss_jump_distance_min;
        distance = pvars->unk_E0 - moby->position.x;
        if (negative_min < distance && distance <= 0.0f) {
            distance = negative_min;
        }
        if (0.0f <= distance && distance < vidcomic4_boss_jump_distance_min) {
            distance = vidcomic4_boss_jump_distance_min;
        }
        height = vidcomic4_boss_jump_height_per_distance * fabs_asm(distance);
        if (vidcomic4_boss_jump_height_max < height) {
            height = vidcomic4_boss_jump_height_max;
        } else if (height < vidcomic4_boss_jump_height_min) {
            height = vidcomic4_boss_jump_height_min;
        }
        gravity = vidcomic4_boss_jump_gravity;
        z_speed = sqrt_asm(gravity * -2.0f * height);
        pvars->z_speed = z_speed;
        air_frames = (s32)fabs_asm((z_speed + z_speed) / gravity);
        if (air_frames <= 0) {
            air_frames = 1;
        }
        pvars->velocity_x = distance / (f32)air_frames;
    }
    qzero(gravity_vec);
    gravity_vec[2] = vidcomic4_boss_jump_gravity;
    pvars->unk_110 = sphere_move_collide(moby, &moby->position, &pvars->velocity_x, gravity_vec, vidcomic4_boss_collision_radius, vidcomic4_boss_collision_radius,
                          vidcomic4_boss_max_fall_speed, vidcomic4_boss_jump_speed_max, 0.0f, vidcomic4_boss_ground_braking, 1, 1, 1, 0);
    if (moby->anim_flags & 2) {
        vidcomic4_boss_set_state(moby, 8);
    }
    if (pvars->unk_120 == 1 && pvars->z_speed <= 0.0f) {
        vidcomic4_boss_set_state(moby, 9);
    }
}
/* localdecomp:end func_L32_003A63E0 */

/* localdecomp:start func_L32_003A6608 */
__asm__(".extern D_L32_001DE950, 4");
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DEA80, 4");
__asm__(".extern D_L32_001DEA50, 4");

/* Boss state 8, rising: moves under gravity and goes to state 9 at the top of the jump or on a
   collision. */
void vidcomic4_boss_state_rise(struct Moby *moby) {
    struct Vidcomic4BossVars *pvars = moby->pvar;
    f32 gravity_vec[4] __attribute__((aligned(16)));
    s32 collision;

    qzero(gravity_vec);
    gravity_vec[2] = vidcomic4_boss_jump_gravity;
    collision = sphere_move_collide(moby, &moby->position, &pvars->velocity_90, gravity_vec, vidcomic4_boss_collision_radius, vidcomic4_boss_collision_radius,
                          vidcomic4_boss_max_fall_speed, vidcomic4_boss_jump_speed_max, 0.0f, vidcomic4_boss_ground_braking, 1, 1, 1, 0);
    pvars->collision = collision;
    if (pvars->z_speed <= 0.0f || collision != 0) {
        vidcomic4_boss_set_state(moby, 9);
    }
}
/* localdecomp:end func_L32_003A6608 */

/* localdecomp:start func_L32_003A66B0 */
extern f32 vidcomic4_boss_landing_early_frame;
extern f32 vidcomic4_boss_landing_end_frame;
extern f32 vidcomic4_boss_fall_braking;
extern f32 D_L32_001DE9B4;
extern f32 D_L32_001DE9A4;
extern f32 D_L32_001DE938;
__asm__(".extern D_L32_001DE9A0, 4");
__asm__(".extern D_L32_001DE99C, 4");
__asm__(".extern D_L32_001DE950, 4");
__asm__(".extern D_L32_001DEA80, 4");
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DEA4C, 4");
__asm__(".extern D_L32_001DE9B4, 4");
__asm__(".extern D_L32_001DE9A4, 4");
__asm__(".extern D_L32_001DE938, 4");
extern f32 moby_anim_frame_position(struct Moby *);
extern s32 moby_jump_anim_update(void *, void *, f32, f32, f32, f32, f32, f32, f32);
extern void vidcomic_ball_damage(void *, void *, s32, s32, void *, s32, f32, f32);

/* Boss state 9, falling and landing: falls with the animation matched to the height, damaging
   what it hits on the way. Once landed, the next state depends on the attack mode and where the
   hero is. */
void vidcomic4_boss_state_fall(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    struct Vidcomic4BossStateFallVars *pvars = moby->pvar;
    f32 gravity_vec[4] __attribute__((aligned(16)));
    f32 frame;
    s32 past_early_frame;
    s32 anim_done;
    s32 mode;

    frame = moby_anim_frame_position(moby);
    past_early_frame = 1;
    if (!(vidcomic4_boss_landing_early_frame <= frame)) {
        past_early_frame = 0;
    }
    anim_done = 0;
    if ((moby->anim_flags & 2) || vidcomic4_boss_landing_end_frame <= frame) {
        anim_done = 1;
    }
    qzero(gravity_vec);
    gravity_vec[2] = vidcomic4_boss_jump_gravity;
    pvars->unk_110 = sphere_move_collide(moby, &moby->position, &pvars->velocity, gravity_vec, vidcomic4_boss_collision_radius, vidcomic4_boss_collision_radius,
                          vidcomic4_boss_max_fall_speed, pvars->unk_110 == 0 ? vidcomic4_boss_jump_speed_max : 0.0f, 0.0f,
                          vidcomic4_boss_fall_braking, 1, 1, 1, 0);
    if (pvars->unk_110 == 0) {
        moby_jump_anim_update(moby, &moby->position, vidcomic4_boss_collision_radius, pvars->z_speed, vidcomic4_boss_jump_gravity,
                          D_L32_001DE9B4, D_L32_001DE9A4, vidcomic4_boss_jump_gravity, vidcomic4_boss_collision_radius);
        vidcomic_ball_damage(moby, gravity_vec, 1, -1, &moby->position, 0, (f32)pvars->damage_record.damage, D_L32_001DE938);
    } else {
        moby->anim_speed = 1.0f;
        pvars->velocity = 0.0f;
    }
    mode = pvars->mode;
    if (mode == -3 && anim_done) {
        vidcomic4_boss_set_state(moby, 0x11);
    } else if (mode == -1 || mode == 0 || mode == 2) {
        if (pvars->unk_100 != 0 ? moby->position.x < pvars->unk_17C
                                      : pvars->unk_17C < moby->position.x) {
            if (past_early_frame) {
                vidcomic4_boss_set_state(moby, 0x12);
            }
        } else if (anim_done) {
            vidcomic4_boss_set_state(moby, mode == -1 ? 1 : (mode == 0 ? 10 : 0x14));
        }
    } else if (mode == 1) {
        if (pvars->unk_FC != 0) {
            if (anim_done) {
                vidcomic4_boss_set_state(moby, 0xE);
            }
        } else if (past_early_frame) {
            vidcomic4_boss_set_state(moby, 0x12);
        }
    }
}
/* localdecomp:end func_L32_003A66B0 */

/* localdecomp:start func_L32_003A6920 */
__asm__(".extern D_L32_001DEACC, 4");
__asm__(".extern D_L32_001DEAC8, 4");
__asm__(".extern D_L32_001DEAB8, 4");
__asm__(".extern D_L32_001DEAB4, 4");
__asm__(".extern D_L32_001DEABC, 4");
__asm__(".extern D_L32_001DEAD4, 4");
__asm__(".extern D_L32_001DEAC4, 4");
__asm__(".extern D_L32_001DE9CC, 4");
__asm__(".extern D_L32_001DEB38, 4");
__asm__(".extern D_L32_001DEAD0, 4");
extern f32 vidcomic4_boss_launcher_side_offset;
extern f32 vidcomic4_boss_launcher_height;
extern s32 vidcomic4_boss_launcher_fade_frames;
extern s32 vidcomic4_boss_bomb_sweep_frames;
extern f32 vidcomic4_boss_bomb_sweep_margin;
extern s32 vidcomic4_boss_bomb_interval;
extern f32 vidcomic4_boss_bomb_target_height;
extern f32 vidcomic4_boss_bomb_target_jitter;
extern f32 vidcomic4_boss_bomb_origin_spread;
extern f32 vidcomic4_boss_bomb_arc_height;
extern s32 ring_boss_frame_counter;
extern u8 hero_position[];


extern f32 cycle_phase_curve(f32, f32, f32, s32, s32, s32);
extern void moby_point_position(void *, s32, void *);
extern f32 lerp(f32, f32, f32);
extern void vec_jitter_disc_xz(vu0_v4 *, f32);
extern u8 *lobbed_l32_bomb_spawn(void *, void *, f32);

/* Boss state 11: fades in two mobys either side of it, then lobs projectiles from one of them in
   a sweep across the arena, fades them out and goes to state 12. */
void vidcomic4_boss_state_projectile_sweep(struct Moby *moby) {
    struct Vidcomic4BossVars *pvars = moby->pvar;
    f32 near_x;
    f32 far_x;
    f32 progress;
    f32 fade;
    f32 x;
    f32 offset;
    s32 i;
    s32 placed;
    u8 *projectile;
    vu0_v4 origin;
    vu0_v4 target;

    if (moby_state_entered(moby) != 0) {
        pvars->owner_16C->mode_flags &= ~0x41;
        pvars->owner_16C->mode_flags |= pvars->owner_16C->pclass->mode_flags & 0x1000;
        pvars->owner_16C->collision = pvars->owner_16C->pclass->collision;
        pvars->owner_170->mode_flags &= ~0x41;
        pvars->owner_170->mode_flags |= pvars->owner_170->pclass->mode_flags & 0x1000;
        pvars->owner_170->collision = pvars->owner_170->pclass->collision;
        pvars->owner_16C->position.x = pvars->owner_170->position.x = moby->position.x;
        pvars->owner_16C->position.y = moby->position.y - vidcomic4_boss_launcher_side_offset;
        pvars->owner_170->position.y = moby->position.y + vidcomic4_boss_launcher_side_offset;
        pvars->owner_16C->position.z = pvars->owner_170->position.z = moby->position.z + vidcomic4_boss_launcher_height;
        pvars->owner_16C->rotation.z = pvars->owner_170->rotation.z = moby->rotation.z;
        pvars->owner_16C->opacity = pvars->owner_170->opacity = 0;
        pvars->counter2 = 0;
        pvars->timer_A8 = vidcomic4_boss_launcher_fade_frames - 1;
    }
    if (pvars->counter2 == 0) {
        fade = cycle_phase_curve((f32)pvars->timer_A8, (f32)vidcomic4_boss_launcher_fade_frames, 1.0f, 1, 0, 0);
        pvars->owner_16C->opacity = pvars->owner_170->opacity = (s32)(fade * 127.0f);
        if (timer_tick(&pvars->timer_A8) != 0) {
            pvars->timer_A8 = vidcomic4_boss_bomb_sweep_frames - 1;
            pvars->counter2 = 1;
            pvars->owner_16C->opacity = pvars->owner_170->opacity = 0x7F;
        }
    }
    if (pvars->counter2 == 1) {
        x = moby->position.x;
        if (pvars->facing != 0) {
            offset = -vidcomic4_boss_bomb_sweep_margin;
            near_x = x + offset;
        } else {
            near_x = x + vidcomic4_boss_bomb_sweep_margin;
        }
        if (pvars->facing == 0) {
            far_x = pvars->x_max - vidcomic4_boss_bomb_sweep_margin;
        } else {
            far_x = pvars->x_min + vidcomic4_boss_bomb_sweep_margin;
        }
        progress = cycle_phase_curve((f32)pvars->timer_A8, (f32)vidcomic4_boss_bomb_sweep_frames, 1.0f, 1, 0, 0);
        if (ring_boss_frame_counter % vidcomic4_boss_bomb_interval == 0) {
            placed = 0;
            moby_point_position(&pvars->owner_170->bsphere, 0, &origin);
            target = *(vu0_v4 *)hero_position;
            target.x = lerp(far_x, near_x, progress);
            target.z = pvars->unk_174 + vidcomic4_boss_bomb_target_height;
            vec_jitter_disc_xz(&target, vidcomic4_boss_bomb_target_jitter);
            origin.y += vidcomic4_boss_bomb_origin_spread * (1.0f - progress);
            projectile = lobbed_l32_bomb_spawn(&origin, &target, vidcomic4_boss_bomb_arc_height);
            for (i = 0; i < 32 && !placed; i++) {
                if (vidcomic4_boss_projectiles[i] == 0) {
                    vidcomic4_boss_projectiles[i] = projectile;
                    placed = 1;
                }
            }
        }
        if (timer_tick(&pvars->timer_A8) != 0) {
            pvars->timer_A8 = vidcomic4_boss_launcher_fade_frames;
            pvars->counter2 = 2;
        }
    }
    if (pvars->counter2 == 2) {
        fade = cycle_phase_curve((f32)pvars->timer_A8, (f32)vidcomic4_boss_launcher_fade_frames, 1.0f, 0, 0, 0);
        pvars->owner_16C->opacity = pvars->owner_170->opacity = (s32)(fade * 127.0f);
        if (timer_tick(&pvars->timer_A8) != 0) {
            pvars->owner_16C->mode_flags |= 0x41;
            pvars->owner_16C->mode_flags &= ~0x1000;
            pvars->owner_16C->collision = 0;
            moby_sounds_stop(&pvars->owner_16C->bsphere, 1);
            pvars->owner_170->mode_flags |= 0x41;
            pvars->owner_170->mode_flags &= ~0x1000;
            pvars->owner_170->collision = 0;
            moby_sounds_stop(&pvars->owner_170->bsphere, 1);
            vidcomic4_boss_set_state(moby, 0xC);
        }
    }
}
/* localdecomp:end func_L32_003A6920 */

/* localdecomp:start func_L32_003A6D70 */
__asm__(".extern D_L32_001DEA74, 4");
__asm__(".extern D_L32_001DE8F0, 4");
__asm__(".extern D_L32_001DE8EC, 4");
__asm__(".extern D_L32_001DEA84, 4");
__asm__(".extern D_L32_001DE8DC, 4");
__asm__(".extern D_L32_001DE8F4, 4");
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DEA50, 4");
__asm__(".extern D_L32_001DE9D8, 4");
extern f32 vidcomic4_boss_backward_walk_anim_rate;
extern f32 vidcomic4_boss_forward_walk_anim_rate;
extern f32 vidcomic4_boss_walk_speed_max;
extern f32 vidcomic4_boss_walk_acceleration;
extern f32 vidcomic4_boss_swing_range;
extern struct Hero hero;
extern void moby_anim_blend(void *, s32, s32, s32);
extern void vidcomic_steer_towards_x(void *, void *, f32, f32, f32, f32, f32);
extern f32 vec_distance(void *, void *);

/* Boss state 13: walks to its target x, playing one of two walk animations by direction at a
   matching speed, and switches to the current attack's next state when the hero crosses over,
   comes into range or the target is reached. */
void vidcomic4_boss_state_walk(struct Moby *moby) {
    struct Vidcomic4BossVars *pvars = moby->pvar;
    f32 anim_speed;
    f32 x;

    if (moby_state_entered(moby) != 0) {
        vidcomic4_boss_pick_retreat_target(moby);
    }
    if (pvars->facing != 0 ? pvars->velocity_90 > 0.0f : pvars->velocity_90 < 0.0f) {
        if (moby->cur_seq != 4) {
            moby_anim_blend(moby, 4, 0, vidcomic4_boss_anim_blend_ticks);
        }
        moby->anim_speed = vidcomic4_boss_backward_walk_anim_rate * fabs_asm(pvars->velocity_90) / vidcomic4_boss_walk_speed_max;
    } else {
        if (moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, vidcomic4_boss_anim_blend_ticks);
        }
        moby->anim_speed = vidcomic4_boss_forward_walk_anim_rate * fabs_asm(pvars->velocity_90) / vidcomic4_boss_walk_speed_max;
    }
    vidcomic_steer_towards_x(moby, &pvars->velocity_90, pvars->unk_E0, vidcomic4_boss_arrive_distance, vidcomic4_boss_walk_speed_max, vidcomic4_boss_walk_acceleration, vidcomic4_boss_walk_acceleration);
    pvars->collision = sphere_move_collide(moby, &moby->position, &pvars->velocity_90, &pvars->gravity, vidcomic4_boss_collision_radius, vidcomic4_boss_collision_radius,
                                            vidcomic4_boss_max_fall_speed, vidcomic4_boss_walk_speed_max, 0.0f, vidcomic4_boss_ground_braking, 1, 1, 1, 0);
    anim_speed = moby->anim_speed;
    if (anim_speed > 5.0f) {
        moby->anim_speed = 5.0f;
    } else if (anim_speed < 0.5f) {
        moby->anim_speed = 0.5f;
    }
    /* hero pos.x (struct Hero +0x80) */
    if ((hero.pos.x - moby->position.x) * (pvars->unk_E0 - moby->position.x) > 0.0f) {
        if (pvars->state == 1) {
            vidcomic4_boss_set_state(moby, 0x12);
        }
        if (pvars->state == 2 || pvars->state == 0) {
            vidcomic4_boss_set_state(moby, 7);
        }
    }
    if (vec_distance(&moby->position, hero_position) < vidcomic4_boss_swing_range && pvars->unk_FC != 0 && pvars->unk_F0 != 0) {
        vidcomic4_boss_set_state(moby, pvars->facing != 0 ? 0x10 : 0xF);
        return;
    }
    if (fabs_asm(pvars->unk_E0 - moby->position.x) < vidcomic4_boss_arrive_distance) {
        x = moby->position.x;
        if (pvars->state == 1) {
            vidcomic4_boss_set_state(moby, pvars->unk_FC != 0 ? 7 : 0x12);
        } else if (pvars->state == 0 || pvars->state == 2) {
            if (pvars->facing != 0 ? x < pvars->unk_17C : pvars->unk_17C < x) {
                vidcomic4_boss_set_state(moby, 0x12);
            } else {
                vidcomic4_boss_set_state(moby, pvars->state == 0 ? 0xA : 0x14);
            }
        } else if (pvars->state == -1) {
            vidcomic4_boss_set_state(moby, 0x12);
        }
    }
}
/* localdecomp:end func_L32_003A6D70 */

/* localdecomp:start func_L32_003A70A0 */
__asm__(".extern D_L32_001DE8DC, 4");
__asm__(".extern D_L32_001DE8F4, 4");
__asm__(".extern D_L32_001DEA84, 4");
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DEA50, 4");
__asm__(".extern D_L32_001DE8EC, 4");
__asm__(".extern D_L32_001DE93C, 4");
extern s32 vidcomic4_boss_swing_delay_frames;

/* Boss state 14: runs at the hero. If it loses him it turns (state 0x12); once he has been
   within melee range for long enough it swings. */
void vidcomic4_boss_state_chase(struct Moby *moby) {
    struct Vidcomic4BossVars *pvars = moby->pvar;
    f32 anim_speed;
    s32 collision;

    vidcomic_steer_towards_x(moby, &pvars->velocity_90, *(f32 *)hero_position, vidcomic4_boss_arrive_distance, vidcomic4_boss_walk_speed_max, vidcomic4_boss_walk_acceleration, vidcomic4_boss_walk_acceleration);
    collision = sphere_move_collide(moby, &moby->position, &pvars->velocity_90, &pvars->gravity, vidcomic4_boss_collision_radius, vidcomic4_boss_collision_radius,
                                            vidcomic4_boss_max_fall_speed, vidcomic4_boss_walk_speed_max, 0.0f, vidcomic4_boss_ground_braking, 1, 1, 1, 0);
    anim_speed = vidcomic4_boss_forward_walk_anim_rate * fabs_asm(pvars->velocity_90) / vidcomic4_boss_walk_speed_max;
    pvars->collision = collision;
    moby->anim_speed = anim_speed;
    if (anim_speed > 5.0f) {
        moby->anim_speed = 5.0f;
    } else if (anim_speed < 0.5f) {
        moby->anim_speed = 0.5f;
    }
    if (pvars->unk_FC == 0 || pvars->unk_12C == 0) {
        vidcomic4_boss_set_state(moby, 0x12);
    } else if (pvars->hero_near_x != 0 && pvars->hero_near_z != 0 && pvars->unk_F0 != 0) {
        s32 delay = vidcomic4_boss_swing_delay_frames;
        if (delay < ++pvars->counter) {
            vidcomic4_boss_set_state(moby, pvars->facing != 0 ? 0x10 : 0xF);
        }
    }
}
/* localdecomp:end func_L32_003A70A0 */

/* localdecomp:start func_L32_003A7210 */
__asm__(".extern D_L32_001DE9E0, 4");
__asm__(".extern D_L32_001DEA08, 4");
__asm__(".extern D_L32_001DEA04, 4");
__asm__(".extern D_L32_001DEA34, 4");
__asm__(".extern D_L32_001DEA30, 4");
__asm__(".extern D_L32_001DEA38, 4");
__asm__(".extern D_L32_001DEA8C, 4");
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DEA54, 4");
__asm__(".extern D_L32_001DE9F8, 4");
__asm__(".extern D_L32_001DE9F4, 4");
__asm__(".extern D_L32_001DEA24, 4");
__asm__(".extern D_L32_001DEA20, 4");
__asm__(".extern D_L32_001DE90C, 4");
__asm__(".extern D_L32_001DE910, 4");
__asm__(".extern D_L32_001DE9EC, 4");
__asm__(".extern D_L32_001DE9FC, 4");
__asm__(".extern D_L32_001DEA18, 4");
__asm__(".extern D_L32_001DEA28, 4");
__asm__(".extern D_L32_001DE9C4, 4");
__asm__(".extern D_L32_001DE930, 4");
__asm__(".extern D_L32_001DE9B8, 4");
__asm__(".extern D_L32_001DEA3C, 4");
__asm__(".extern D_L32_001DE964, 1");
extern f32 D_L32_001DE9E0;
extern f32 vidcomic4_boss_swing1_lunge_start_frame;
extern f32 vidcomic4_boss_swing1_lunge_end_frame;
extern f32 vidcomic4_boss_swing2_lunge_start_frame;
extern f32 vidcomic4_boss_swing2_lunge_end_frame;
extern f32 vidcomic4_boss_lunge_acceleration;
extern f32 vidcomic4_boss_lunge_speed_max;
extern f32 vidcomic4_boss_swing_damping;
extern f32 vidcomic4_boss_swing1_hit_start_frame;
extern f32 vidcomic4_boss_swing1_hit_end_frame;
extern f32 vidcomic4_boss_swing2_hit_start_frame;
extern f32 vidcomic4_boss_swing2_hit_end_frame;
extern f32 vidcomic4_boss_melee_reach_offset;
extern f32 D_L32_001DE910;
extern f32 vidcomic4_boss_swing1_chain_frame;
extern f32 vidcomic4_boss_swing1_end_frame;
extern f32 vidcomic4_boss_swing2_chain_frame;
extern f32 vidcomic4_boss_swing2_end_frame;
extern f32 vidcomic4_boss_edge_margin;
extern f32 vidcomic4_boss_edge_turn_distance;
extern f32 vidcomic4_boss_jump_back_width_fraction;
extern s32 vidcomic4_boss_combo_finisher_odds;
extern struct Moby *D_001E9998 __attribute__((section(".data")));
extern s32 rand_int(s32, s32);
extern f32 moby_target_size(u8 *);
extern void vidcomic_hero_segment_damage(struct Moby *, void *, f32, f32, s32, s32, s32, s32, s32);


/* Boss states 15 and 16, the two melee swings: the entry state decides how many swings follow.
   The boss lunges and damages the hero during set animation frames, alternates swings while any
   remain, then chooses what to do next. */
void vidcomic4_boss_state_melee(struct Moby *moby) {
    struct Vidcomic4BossVars *pvars = moby->pvar;
    f32 frame;
    f32 move_speed;

    frame = moby_anim_frame_number(moby);
    if (moby_state_entered(moby) != 0) {
        if (moby->prev_state == 0xD) {
            pvars->timer = 1;
        } else if (moby->prev_state == 4) {
            pvars->timer = 2;
        } else if (moby->prev_state == 0xF || moby->prev_state == 0x10) {
            moby->anim_speed = D_L32_001DE9E0;
            if (pvars->timer <= 0) {
                pvars->timer = 1;
            }
        } else if (moby->prev_state == 0xE) {
            s32 swings = rand_int(2, 3);
            pvars->timer = swings;
            pvars->counter2 = swings == 3 && rand_int(0, vidcomic4_boss_combo_finisher_odds) == 0;
        } else {
            pvars->timer = 2;
        }
        pvars->velocity_90 = 0.0f;
    }
    if ((moby->state == 0xF && vidcomic4_boss_swing1_lunge_start_frame < frame && frame < vidcomic4_boss_swing1_lunge_end_frame)
        || (moby->state == 0x10 && vidcomic4_boss_swing2_lunge_start_frame < frame && frame < vidcomic4_boss_swing2_lunge_end_frame)) {
        f32 o = pvars->velocity_90;
        f32 k;
        f32 swings;

        if (pvars->facing != 0) {
            k = -vidcomic4_boss_lunge_acceleration;
            swings = o + k;
        } else {
            k = vidcomic4_boss_lunge_acceleration;
            swings = o + k;
        }
        pvars->velocity_90 = swings;
        move_speed = vidcomic4_boss_lunge_speed_max;
    } else {
        move_speed = 0.0f;
    }
    pvars->collision = sphere_move_collide(moby, &moby->position, &pvars->velocity_90, &pvars->gravity, vidcomic4_boss_collision_radius, vidcomic4_boss_collision_radius,
                                            vidcomic4_boss_max_fall_speed, move_speed, vidcomic4_boss_swing_damping, 0.0f, 1, 1, 1, 0);
    if ((moby->state == 0xF && vidcomic4_boss_swing1_hit_start_frame < frame && frame < vidcomic4_boss_swing1_hit_end_frame)
        || (moby->state == 0x10 && vidcomic4_boss_swing2_hit_start_frame < frame && frame < vidcomic4_boss_swing2_hit_end_frame && pvars->unk_FC != 0)) {
        vu0_v4 a;
        vu0_v4 b;
        vu0_v4 d;
        f32 s;
        f32 o;
        f32 k;
        f32 swings;

        qzero(&a);
        s = 1.0f;
        if (pvars->facing != 0) {
            s = -1.0f;
        }
        b.x = moby->position.x;
        a.x = s;
        b.y = hero.pos.y;
        b.z = moby->position.z + moby_target_size((u8 *)hero.body_moby);
        moby_point_position(moby, moby->state != 0xF, &d);
        o = d.x;
        if (b.x < o) {
            k = -vidcomic4_boss_melee_reach_offset;
            swings = o + k;
        } else {
            k = vidcomic4_boss_melee_reach_offset;
            swings = o + k;
        }
        d.x = swings;
        vidcomic_hero_segment_damage(moby, &a, pvars->damage_record.damage, D_L32_001DE910, -1, -1, (s32)&d, (s32)&b, 1);
        if (D_001E9998 != 0 && D_001E9998->oclass == hero.body_moby->oclass) {
            vidcomic4_boss_melee_hit_hero = 1;
        }
    }
    if ((moby->anim_flags & 2)
        || (moby->state == 0xF && moby->prev_seq == 8
            && ((pvars->timer >= 2 && vidcomic4_boss_swing1_chain_frame < frame) || vidcomic4_boss_swing1_end_frame <= frame))
        || (moby->state == 0x10 && moby->cur_seq == 9
            && ((pvars->timer >= 2 && vidcomic4_boss_swing2_chain_frame < frame) || vidcomic4_boss_swing2_end_frame <= frame))) {
        if (--pvars->timer != 0) {
            vidcomic4_boss_set_state(moby, moby->state == 0xF ? 0x10 : 0xF);
        } else {
            vidcomic4_boss_choose_attack(moby);
            if (pvars->state == 1) {
                if (pvars->counter2 != 0) {
                    vidcomic4_boss_set_state(moby, 2);
                } else if (vidcomic4_boss_melee_hit_hero != 0 && pvars->unk_FC != 0) {
                    vidcomic4_boss_set_state(moby, 0x11);
                } else if (pvars->unk_FC != 0) {
                    f32 d = pvars->facing != 0 ? fabs_asm(moby->position.x - (pvars->x_max - vidcomic4_boss_edge_margin))
                                                     : fabs_asm(moby->position.x - (pvars->x_min + vidcomic4_boss_edge_margin));

                    if (pvars->hero_near_x != 0 && pvars->hero_near_z != 0 && pvars->unk_F0 != 0) {
                        vidcomic4_boss_set_state(moby, pvars->facing != 0 ? 0x10 : 0xF);
                    } else if (d < vidcomic4_boss_edge_turn_distance) {
                        vidcomic4_boss_set_state(moby, 0x12);
                    } else if (d < fabs_asm(*(f32 *)hero_position - moby->position.x)) {
                        vidcomic4_boss_set_state(moby, 0xE);
                    } else {
                        vidcomic4_boss_set_state(moby, 0xD);
                    }
                } else {
                    f32 d = pvars->facing == 0 ? fabs_asm(moby->position.x - (pvars->x_max - vidcomic4_boss_edge_margin))
                                                     : fabs_asm(moby->position.x - (pvars->x_min + vidcomic4_boss_edge_margin));

                    if (fabs_asm(vidcomic4_boss_jump_back_width_fraction * (pvars->x_max - pvars->x_min)) < d) {
                        vidcomic4_boss_set_state(moby, 7);
                    } else {
                        vidcomic4_boss_set_state(moby, 0x12);
                    }
                }
            }
        }
        vidcomic4_boss_melee_hit_hero = 0;
    }
}
/* localdecomp:end func_L32_003A7210 */

/* localdecomp:start func_L32_003A77D8 */
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DEA50, 4");
__asm__(".extern D_L32_001DEB3C, 4");
extern f32 vidcomic4_boss_taunt_line_chance;
extern void voice_line_controller_request(s32, s32);

/* Boss state 17, taunt: on entry it flags lines on the moby at pvars +0x184 (always the first
   time, later by chance), then waits out the animation, swinging if the hero comes into range. */
void vidcomic4_boss_state_taunt(struct Moby *moby) {
    struct Vidcomic4BossVars *pvars = moby->pvar;
    s32 mode;

    if (moby_state_entered(moby) != 0) {
        mode = pvars->state;
        if (mode == -3 && !(hero.vidcomic_flags & 4)) {
            hero.vidcomic_flags |= 4; /* byte 0x1B38 */
            player_bolts[0x77] |= 4;
            voice_line_controller_request(pvars->moby, 1);
            voice_line_controller_request(pvars->moby, 6);
        } else if (mode == 0 || mode == 2) {
            if (rand_range(0.0f, 1.0f) < vidcomic4_boss_taunt_line_chance) {
                voice_line_controller_request(pvars->moby, rand_int(0, 1) ? 0 : 2);
            }
        }
    }
    pvars->collision = sphere_move_collide(moby, &moby->position, &pvars->velocity_90, &pvars->gravity, vidcomic4_boss_collision_radius, vidcomic4_boss_collision_radius,
                                            vidcomic4_boss_max_fall_speed, 0.0f, 0.0f, vidcomic4_boss_ground_braking, 1, 1, 1, 0);
    if (pvars->hero_near_x != 0 && pvars->hero_near_z != 0 && pvars->unk_F0 != 0) {
        vidcomic4_boss_set_state(moby, pvars->facing != 0 ? 0x10 : 0xF);
    }
    if (moby->anim_flags & 2) {
        vidcomic4_boss_choose_attack(moby);
    }
}
/* localdecomp:end func_L32_003A77D8 */

/* localdecomp:start func_L32_003A7948 */
__asm__(".extern D_L32_001DE8E8, 4");
__asm__(".extern D_L32_001DE8E4, 4");
__asm__(".extern D_L32_001DEA78, 4");
__asm__(".extern D_L32_001DEA7C, 4");
__asm__(".extern D_L32_001DEA84, 4");
__asm__(".extern D_L32_001DE8DC, 4");
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DEA50, 4");
__asm__(".extern D_L32_001DE8EC, 4");
__asm__(".extern D_L32_001DE934, 4");
__asm__(".extern D_L32_001DE9C4, 4");
__asm__(".extern D_L32_001DE8F4, 4");
__asm__(".extern D_L32_001DE9E8, 4");
__asm__(".extern D_L32_001DEA0C, 4");
extern f32 vidcomic4_boss_turn_acceleration;
extern f32 vidcomic4_boss_turn_speed_max;
extern f32 vidcomic4_boss_jump_attack_chance;
extern f32 vidcomic4_boss_jump_attack_distance_min;
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);

/* Boss state 18: turns towards the hero or the arena's middle, braking as it goes, and once
   facing that way picks the state the current attack continues with. */
void vidcomic4_boss_state_turn(struct Moby *moby) {
    struct Vidcomic4BossVars *pvars = moby->pvar;
    f32 target_yaw;
    f32 yaw_error;
    f32 forward_speed;
    f32 abs_error;
    f32 accel;
    f32 velocity;
    f32 lim;
    f32 k;
    f32 turn_fraction;
    f32 rate;
    f32 anim;
    s32 collision;
    s32 near_end;

    if (moby_state_entered(moby) != 0) {
        pvars->rate = 0;
        pvars->velocity_90 = 0.0f;
    }
    if (pvars->state == 1) {
        target_yaw = moby->position.x < *(f32 *)hero_position ? vidcomic4_boss_yaw_facing_pos_x : vidcomic4_boss_yaw_facing_neg_x;
    } else if (pvars->state == 0 || pvars->state == 2 || pvars->state == -1) {
        target_yaw = moby->position.x < pvars->unk_17C ? vidcomic4_boss_yaw_facing_pos_x : vidcomic4_boss_yaw_facing_neg_x;
    }
    angle_approach(&moby->rotation.z, &pvars->rate, target_yaw == vidcomic4_boss_yaw_facing_neg_x ? -1 : 1, target_yaw, vidcomic4_boss_turn_acceleration, vidcomic4_boss_turn_acceleration, vidcomic4_boss_turn_speed_max);
    yaw_error = angle_sub(target_yaw, moby->rotation.z);
    forward_speed = fast_cos(angle_wrap_front(yaw_error));
    if (forward_speed < 0.0f) {
        forward_speed = 0.0f;
    }
    forward_speed = vidcomic4_boss_walk_speed_max * fabs_asm(forward_speed);
    if (forward_speed > 0.0f && pvars->state != 2 && pvars->state != -1 && pvars->state != 0) {
        velocity = pvars->velocity_90;
#ifdef VERSION_KR
        if (target_yaw != vidcomic4_boss_yaw_facing_pos_x) {
            pvars->velocity_90 = velocity - vidcomic4_boss_walk_acceleration;
        } else {
            pvars->velocity_90 = velocity + vidcomic4_boss_walk_acceleration;
        }
#else
        if (target_yaw != vidcomic4_boss_yaw_facing_pos_x) {
            accel = -vidcomic4_boss_walk_acceleration;
        } else {
            accel = vidcomic4_boss_walk_acceleration;
        }
        pvars->velocity_90 = velocity + accel;
#endif
    }
    abs_error = fabs_asm(yaw_error);
    collision = sphere_move_collide(moby, &moby->position, &pvars->velocity_90, &pvars->gravity, vidcomic4_boss_collision_radius, vidcomic4_boss_collision_radius,
                          vidcomic4_boss_max_fall_speed, forward_speed, 0.0f, vidcomic4_boss_ground_braking, 1, 1, 1, 0);
    k = vidcomic4_boss_forward_walk_anim_rate;
    rate = k * fabs_asm(pvars->velocity_90) / vidcomic4_boss_walk_speed_max;
    turn_fraction = abs_error / DEG_TO_RAD(120.0f);
    pvars->collision = collision;
    anim = lerp(rate, k, turn_fraction);
    lim = vidcomic4_boss_facing_tolerance;
    moby->anim_speed = anim;
    if (abs_error <= lim) {
        near_end = 0;
        if (moby->position.x <= pvars->x_min + vidcomic4_boss_edge_margin + vidcomic4_boss_arrive_distance ||
            pvars->x_max - vidcomic4_boss_edge_margin - vidcomic4_boss_arrive_distance <= moby->position.x) {
            near_end = 1;
        }
        if (pvars->state == -1) {
            vidcomic4_boss_set_state(moby, near_end ? 1 : 0xD);
        }
        if (pvars->state == 0) {
            vidcomic4_boss_set_state(moby, near_end ? 0xA : 0xD);
        }
        if (pvars->state == 1) {
            if (rand_range(0.0f, 1.0f) < vidcomic4_boss_jump_attack_chance &&
                vidcomic4_boss_jump_attack_distance_min <= fabs_asm(*(f32 *)hero_position - moby->position.x)) {
                vidcomic4_boss_set_state(moby, 7);
            } else {
                vidcomic4_boss_set_state(moby, 0xE);
            }
        }
        if (pvars->state == 2) {
            vidcomic4_boss_set_state(moby, near_end ? 0x14 : 0xD);
        }
    }
}
/* localdecomp:end func_L32_003A7948 */

/* The pvars of the camera moby: 0x20 bytes for each of its cameras. */
struct Vidcomic4CameraVars {
    /* 0x00 */ u8 unk_00[0x4C];
    /* 0x4C */ f32 weights[1];         /* every eighth one */
};

/* localdecomp:start func_L32_003A7C88 */
__asm__(".extern D_L32_001DEC54, 4");
__asm__(".extern D_L32_001DE980, 4");
__asm__(".extern D_L32_001DE8E0, 4");
extern s32 D_L32_001DEC54;
extern s32 vidcomic4_boss_middle_section_health;
extern s32 vidcomic4_boss_bottom_section_health;
extern s32 vidcomic4_boss_intro_delay_frames;
extern f32 D_L32_001E1AF0;
extern f32 D_L32_001E1AF4;
extern f32 D_L32_001E1AF8;
extern f32 D_L32_001E1AFC;
extern f32 D_L32_001E1B00;
extern f32 D_L32_001E1B04;
extern void hero_change_state_vidcomic(s32, s32);
extern void music_request_track(s32, s32);

/* Boss state 19, the intro: once the hero enters the cuboid at pvars +0xD8 it switches the
   camera weights, puts the hero in state 0x74, resets the health bar, starts the music and,
   after a delay, drops in (state 9). */
void vidcomic4_boss_state_intro(struct Moby *moby) {
    struct Vidcomic4BossVars *pvars = moby->pvar;
    u8 *weights;
    struct Moby *camera;
    f32 top, middle, bottom;
    s32 track;

    if (moby_state_entered(moby) != 0) {
        pvars->timer = -1;
    }
    if (point_in_cuboid(hero_position, pvars->cuboid_index, 0) != 0) {
        camera = pvars->camera;
        if (camera != 0) {
            camera = camera->pvar;
            if (camera != 0 && pvars->unk_D4 != 0 && pvars->unk_C0 != -1 && pvars->unk_D0 != -1
                && pvars->timer == -1) {
                weights = (u8 *)((struct Vidcomic4CameraVars *)camera)->weights;
                *(f32 *)(weights + (pvars->unk_C0 << 5)) = 1.0f;
                *(s32 *)(weights + (pvars->unk_D0 << 5)) = 0;
                D_L32_001DEC54 = 0;
                hero_change_state_vidcomic(0x74, 1);
                pvars->counter2 = 0;
                if (pvars->moby_index != -1) {
                    moby_set_triggered(moby_array + (pvars->moby_index << 8), 1);
                }
                track = pvars->track;
                top = vidcomic4_boss_top_section_health;
                middle = vidcomic4_boss_middle_section_health;
                bottom = vidcomic4_boss_bottom_section_health;
                D_L32_001E1AF4 = top;
                D_L32_001E1AFC = middle;
                D_L32_001E1B04 = bottom;
                D_L32_001E1AF0 = top;
                D_L32_001E1AF8 = middle;
                D_L32_001E1B00 = bottom;
                pvars->timer = vidcomic4_boss_intro_delay_frames;
                music_request_track(track, -1);
            }
        }
    }
    if (pvars->timer >= 0) {
        if (timer_tick(&pvars->timer) != 0) {
            vidcomic4_boss_set_state(moby, 9);
        }
    }
}
/* localdecomp:end func_L32_003A7C88 */

/* localdecomp:start func_L32_003A7E18 */
extern s32 vidcomic4_boss_flame_jet_interval;
extern s32 vidcomic4_boss_flame_jet_delay_period;
extern s32 vidcomic4_boss_flame_jet_count;
extern f32 vidcomic4_boss_flame_jet_start_offset;
extern f32 vidcomic4_boss_flame_jet_jitter;
extern f32 vidcomic4_boss_flame_jet_spacing;
__asm__(".extern D_L32_001DEA68, 4");
__asm__(".extern D_L32_001DEA64, 4");
__asm__(".extern D_L32_001DE9D0, 4");
__asm__(".extern D_L32_001DEA98, 4");
__asm__(".extern D_L32_001DEA9C, 4");
__asm__(".extern D_L32_001DEAA0, 4");
extern void flame_jet_spawn(void *, s32);

/* Boss state 21: spawns a row of class 0x1D82 mobys (probably delayed explosions) stepping
   across the arena, then goes to state 0x11 or chooses the next attack. */
void vidcomic4_boss_state_bomb_row(struct Moby *moby) {
    struct Vidcomic4BossVars *pvars = moby->pvar;
    vu0_v4 pos;
    f32 x, start_x, jitter;
    if (moby_state_entered(moby)) {
        s32 e = vidcomic4_boss_flame_jet_interval;
        pvars->timer_A8 = 0;
        pvars->timer = e;
        x = moby->position.x;
        pvars->start_x = x;
        if (pvars->facing) {
            start_x = x - vidcomic4_boss_flame_jet_start_offset;
        } else {
            start_x = x + vidcomic4_boss_flame_jet_start_offset;
        }
        jitter = vidcomic4_boss_flame_jet_jitter;
        pvars->start_x = start_x;
        pvars->start_x += rand_range(-jitter, jitter);
    }
    if (timer_tick(&pvars->timer)) {
        s32 t;
        s32 interval = vidcomic4_boss_flame_jet_interval;
        s32 u = vidcomic4_boss_flame_jet_delay_period;
        pvars->timer_A8 += 1;
        pvars->timer = interval;
        t = u - interval;
        pos = moby->position;
        pos.x = pvars->start_x;
        pos.z = pvars->unk_174;
        flame_jet_spawn(&pos, pvars->timer_A8 * t);
        x = pvars->start_x;
        if (pvars->facing) {
            pvars->start_x = x - vidcomic4_boss_flame_jet_spacing;
        } else {
            pvars->start_x = x + vidcomic4_boss_flame_jet_spacing;
        }
    }
    if (pvars->timer_A8 >= vidcomic4_boss_flame_jet_count) {
        if (pvars->unk_FC) {
            vidcomic4_boss_set_state(moby, 0x11);
        } else {
            vidcomic4_boss_choose_attack(moby);
        }
    }
}
/* localdecomp:end func_L32_003A7E18 */

/* localdecomp:start func_L32_003A7F48 */
extern f32 vidcomic4_boss_particle_y_offset;
extern f32 vidcomic4_boss_particle_velocity_scale;
extern f32 vidcomic4_boss_particle_size_min;
extern f32 vidcomic4_boss_particle_size_max;
extern s32 vidcomic4_boss_particle_color_a;
extern s32 vidcomic4_boss_particle_color_b;
extern f32 vidcomic4_boss_particle_acceleration;
extern f32 vidcomic4_boss_particle_fade_fraction;
extern f32 D_L32_001DE8D8_003A7F48;
__asm__(".extern D_L32_001DE8C0, 4");
__asm__(".extern D_L32_001DE8D4, 4");
__asm__(".extern D_L32_001DE8C8, 4");
__asm__(".extern D_L32_001DE8C4, 4");
__asm__(".extern D_L32_001DE8A8, 4");
__asm__(".extern D_L32_001DE8AC, 4");
__asm__(".extern D_L32_001DE8B0, 4");
__asm__(".extern D_L32_001DE8D0, 4");
__asm__(".extern D_L32_001DE8D8_003A7F48, 4");
extern void moby_random_volume_point(void *, void *, void *, void *, f32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 progress_ease_in(s32, s32, f32);

typedef struct {
    struct Moby *owner;
    void *system;
    s16 life;
    u16 flags;
    s16 threshold;
    u16 color;
    f32 speedY, speedX, speedX2, speedZ;
} VidcomicBossParticleParams;
typedef struct {
    u8 pad00[4];
    u32 color;
    u8 alpha;
    u8 pad09;
    s16 age;
    f32 size, x, y, z;
} VidcomicBossParticle;

/* Update callback for the boss's particle emitter: on the first frame it places the particle at
   a random point on the boss's body with a random color and size, then drifts it with the boss's
   velocity, fades it out near the end of its life and pulses its alpha byte. */
void vidcomic4_boss_particle_update(VidcomicBossParticle *particle, VidcomicBossParticleParams *params) {
    struct Moby *owner;
    struct Vidcomic4BossVars *pvars;
    void *volumes;
    f32 y;
    f32 age_curve, fade, lo, x;
    s32 al;
    if (params != 0) {
        owner = params->owner;
        pvars = *(u8 **)&owner->pvar;
        volumes = params->system;
        if (owner != 0) {
            if (pvars != 0 && volumes != 0) {
                if (params->flags & 1) {
                    moby_random_volume_point(owner, vidcomic4_boss_volume_table, &particle->x, &params->speedX, 0.0f);
                    particle->y = particle->y + vidcomic4_boss_particle_y_offset;
                    params->speedY = 0.0f;
                    params->speedX2 = vidcomic4_boss_particle_velocity_scale * pvars->velocity_90;
                    params->speedZ = vidcomic4_boss_particle_velocity_scale * pvars->z_speed;
                    particle->color = colour_lerp(vidcomic4_boss_particle_color_a, vidcomic4_boss_particle_color_b, rand_range(0.0f, 1.0f));
                    y = rand_range(vidcomic4_boss_particle_size_min, vidcomic4_boss_particle_size_max);
                    particle->size = y;
                    params->threshold = rand_int(0, params->life);
                }
                age_curve = cycle_phase_curve((f32)particle->age, (f32)params->life, 1.0f, 1, 0, 0);
                if (particle->age < params->threshold) {
                    params->speedY = params->speedY + vidcomic4_boss_particle_acceleration;
                    particle->z = particle->z + params->speedY;
                    particle->x = particle->x + params->speedX2;
                    particle->z = particle->z + params->speedZ;
                }
                fade = (1.0f - age_curve) / vidcomic4_boss_particle_fade_fraction;
                al = particle->color & 0xFFFFFF;
                if (1.0f < fade) {
                    al |= 128 << 24;
                    particle->color = al;
                } else {
                    al |= (s32)(fade * 128.0f) << 24;
                    particle->color = al;
                }
                lo = params->color & 0xFF;
                x = lo + (lo + D_L32_001DE8D8_003A7F48 * params->life * (params->color >> 8) * 0.00390625f);
                particle->alpha = (s32)lerp(lo, x, progress_ease_in(particle->age, params->life, 0.0f)) % 256;
            }
        }
    }
}
/* localdecomp:end func_L32_003A7F48 */
