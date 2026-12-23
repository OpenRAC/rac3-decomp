#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_36.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L36_003A7F38 */
__asm__(".extern D_L36_001DEA9C, 4");
__asm__(".extern D_L36_001DEA4C, 4");
__asm__(".extern D_L36_001DEA54, 4");
__asm__(".extern D_L36_001DEA80, 4");
__asm__(".extern D_L36_001DEA50, 4");
__asm__(".extern D_L36_001DEAA8, 4");
__asm__(".extern D_L36_001DEA64, 4");
__asm__(".extern D_L36_001DEA58, 4");
__asm__(".extern D_L36_001DEAAC, 4");
__asm__(".extern D_L36_001DEA60, 4");
__asm__(".extern D_L36_001DEAA0, 4");
__asm__(".extern D_L36_001DEA6C, 4");
__asm__(".extern D_L36_001DEA74, 4");
__asm__(".extern D_L36_001DEA70, 4");
__asm__(".extern D_L36_001DEA78, 4");
__asm__(".extern D_L36_001DEA7C, 4");
__asm__(".extern D_L36_001DEAA4, 4");
__asm__(".extern D_L36_001DEA5C, 4");
__asm__(".extern D_L36_001DEAB0, 4");
__asm__(".extern D_L36_001DEA68, 4");
__asm__(".extern D_L36_001DEA94, 4");
__asm__(".extern D_L36_001DEA90, 4");
__asm__(".extern D_L36_001DEA88, 4");
__asm__(".extern D_L36_001DEA84, 4");
__asm__(".extern D_L36_001DEA8C, 4");
extern s32 vidcomic_charger_wait_frames_l36;
extern f32 vidcomic_charger_turn_step_l36;
extern s32 vidcomic_charger_bob_period_l36;
extern f32 vidcomic_charger_rest_pitch_l36;
extern f32 vidcomic_charger_wait_accel_l36;
extern f32 D_L36_001DEAA8;
extern f32 vidcomic_charger_overshoot_distance_l36;
extern f32 vidcomic_charger_charge_accel_l36;
extern f32 D_L36_001DEAAC;
extern f32 vidcomic_charger_stun_hit_ratio_l36;
extern s32 vidcomic_charger_stun_frames_l36;
extern s32 vidcomic_charger_shake_period_l36;
extern s32 vidcomic_charger_shake_frames_l36;
extern f32 vidcomic_charger_shake_pitch_step_l36;
extern f32 vidcomic_charger_shake_pitch_max_l36;
extern f32 vidcomic_charger_shake_pitch_min_l36;
extern s32 vidcomic_charger_recover_frames_l36;
extern f32 vidcomic_charger_patrol_accel_l36;
extern f32 D_L36_001DEAB0;
extern s32 vidcomic_charger_bounce_frames_l36;
extern f32 vidcomic_charger_patrol_spin_step_l36;
extern f32 vidcomic_charger_arrive_distance_l36;
extern s32 vidcomic_charger_patrol_timeout_l36;
extern f32 D_L36_001DEA84;
extern f32 D_L36_001DEA8C;
extern s32 frame_counter;
extern u8 coll_contact_point_vidcomic_l36[];
extern u8 hero_position[];
extern void moby_point_position(void *, s32, void *);
extern s32 moby_state_entered(u8 *);
extern s32 moby_is_triggered(u8 *);
extern void moby_set_triggered(u8 *, s32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_lerp(f32, f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 lerp(f32, f32, f32);
extern s32 timer_tick(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_play_sound(s32, s32, u8 *);
extern f32 vec_length(void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 vec_distance(u8 *, u8 *);
extern void moby_sounds_stop(u8 *, s32);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern void vidcomic_move_with_gravity(u8 *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern void vidcomic_flying_charger_post_update(u8 *);
/* Updates a flying vid-comic enemy (probably): it waits to be triggered, patrols between random
   points, pauses facing the hero, charges past him, and is stunned when it hits something; after
   its last stun it goes back to waiting. */
void vidcomic_flying_charger_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 point0, point1, delta, back;
    f32 scale, k;
    s32 hit;
    u8 state;
    moby_point_position(moby, 0, &point0);
    moby_point_position(moby, 1, &point1);
    switch (*(u8 *)(moby + 0x20)) {
    case 1: {
        f32 ratchet_yaw, yaw_gap, phase;
        if (moby_state_entered(moby) != 0) {
            *(s32 *)(pvars + 0x7C) = vidcomic_charger_wait_frames_l36;
        }
        vec_sub_ba(&delta, hero_position, moby + 0x10);
        vec_set_length(&delta, &delta, 1.0f);
        ratchet_yaw = fast_atan2(delta.x, -delta.z);
        yaw_gap = fabs_asm(angle_sub(ratchet_yaw, *(f32 *)(pvars + 0x70)));
        if (yaw_gap < vidcomic_charger_turn_step_l36) {
            *(f32 *)(pvars + 0x70) = ratchet_yaw;
        } else {
            *(f32 *)(pvars + 0x70) = angle_lerp(*(f32 *)(pvars + 0x70), ratchet_yaw, vidcomic_charger_turn_step_l36 / yaw_gap);
        }
        phase = (f32)(frame_counter % vidcomic_charger_bob_period_l36) / (f32)vidcomic_charger_bob_period_l36;
        *(f32 *)(pvars + 0x74) = vidcomic_charger_rest_pitch_l36;
        scale = lerp(vidcomic_charger_wait_accel_l36, vidcomic_charger_wait_accel_l36, fast_cos(angle_wrap_front(phase)) * 0.5f + 0.5f);
        k = D_L36_001DEAA8;
        if (timer_tick(pvars + 0x7C) != 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    /* Charge: the target is set beyond the hero; hitting something between the two model points
       stuns it. */
    case 2:
        if (moby_state_entered(moby) != 0) {
            moby_play_sound(1, 0, moby);
            *(s32 *)(pvars + 0x7C) = 0;
            vec_sub_ba(&delta, hero_position, moby + 0x10);
            vec_set_length(&delta, &delta, vec_length(&delta) + vidcomic_charger_overshoot_distance_l36);
            vec_add_ab(pvars + 0x60, &delta, moby + 0x10);
        }
        scale = vidcomic_charger_charge_accel_l36;
        k = D_L36_001DEAAC;
        *(f32 *)(pvars + 0x74) = vidcomic_charger_rest_pitch_l36;
        if (coll_line(&point0, &point1, 2, moby, 0) == 0) {
            break;
        }
        if (*(s32 *)(pvars + 0x7C) == 0) {
            *(s32 *)(pvars + 0x7C) = 1;
            moby_play_sound(2, 0, moby);
        }
        if (vidcomic_charger_stun_hit_ratio_l36 < vec_distance(coll_contact_point_vidcomic_l36, (u8 *)&point1) / vec_distance((u8 *)&point0, (u8 *)&point1)) {
            qzero(pvars + 0x50);
            moby_set_state(moby, 3, -1);
        }
        break;
    /* Stunned: shakes by pitching back and forth and counts down the stuns left. */
    case 3:
        if (moby_state_entered(moby) != 0) {
            s32 hits_left;
            *(s32 *)(pvars + 0x7C) = vidcomic_charger_stun_frames_l36;
            hits_left = *(s32 *)(pvars + 0x78) - 1;
            *(s32 *)(pvars + 0x78) = hits_left;
            if (hits_left <= 0) {
                moby_set_state(moby, 4, -1);
            }
        }
        k = 0.0f;
        scale = k;
        if (*(s32 *)(pvars + 0x7C) % vidcomic_charger_shake_period_l36 < vidcomic_charger_shake_frames_l36) {
            f32 lim = vidcomic_charger_shake_pitch_max_l36;
            f32 y = *(f32 *)(pvars + 0x74) + vidcomic_charger_shake_pitch_step_l36;
            *(f32 *)(pvars + 0x74) = y;
            if (lim < y) {
                *(f32 *)(pvars + 0x74) = y + (vidcomic_charger_shake_pitch_min_l36 - lim);
            }
        } else {
            *(f32 *)(pvars + 0x74) = vidcomic_charger_rest_pitch_l36;
        }
        if (timer_tick(pvars + 0x7C) != 0) {
            moby_set_state(moby, 5, -1);
        }
        break;
    case 0x42:
        moby_state_entered(moby);
        if (moby_is_triggered(moby) != 0) {
            moby_set_triggered(moby, 0);
            moby_set_state(moby, 5, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            *(s32 *)(pvars + 0x7C) = vidcomic_charger_recover_frames_l36;
        }
        k = 0.0f;
        scale = k;
        if (timer_tick(pvars + 0x7C) != 0) {
            moby_set_state(moby, 0x42, -1);
        }
        break;
    case 0:
        qzero(pvars + 0x50);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
        moby_sounds_stop(moby, 1);
        moby_set_state(moby, 0x42, -1);
        break;
    /* Patrol: flies to random points in the hero's plane, bouncing off what it hits. */
    case 5:
        if (moby_state_entered(moby) != 0) {
            *(s32 *)(pvars + 0x7C) = 0;
            moby_play_sound(1, 0, moby);
            *(u16 *)(moby + 0x96) = 0;
        }
        scale = vidcomic_charger_patrol_accel_l36;
        k = D_L36_001DEAB0;
        timer_tick(pvars + 0x90);
        hit = coll_line(&point0, &point1, 2, moby, 0);
        if (hit != 0 || *(s32 *)(pvars + 0x90) != 0) {
            vec_sub_ba(&back, &point0, &point1);
            vec_add_ab(pvars + 0x60, &point0, &back);
            vec_scale(pvars + 0x50, &back, vec3_dot(&back, pvars + 0x50) / vec3_dot(&back, &back));
            *(s32 *)(pvars + 0x7C) = 0;
            if (hit != 0) {
                *(s32 *)(pvars + 0x90) = vidcomic_charger_bounce_frames_l36;
            }
            *(f32 *)(pvars + 0x74) = vidcomic_charger_rest_pitch_l36;
        } else {
            if (*(s32 *)(pvars + 0x7C) == 0) {
                *(f32 *)(pvars + 0x60) = rand_range(*(f32 *)(pvars + 0x80), *(f32 *)(pvars + 0x84));
                *(f32 *)(pvars + 0x64) = *(f32 *)(hero_position + 4);
                *(f32 *)(pvars + 0x68) = *(f32 *)(pvars + 0x88);
                *(s32 *)(pvars + 0x7C) = 1;
            }
            if (fast_cos(*(f32 *)(pvars + 0x70)) < 0.0f) {
                if (0.0f < fast_cos(angle_wrap_front(*(f32 *)(pvars + 0x70) + vidcomic_charger_patrol_spin_step_l36))) {
                    if ((*(u8 *)(moby + 0x34) ^ 1) & 1) {
                        moby_play_sound(0, 0, moby);
                    }
                }
            }
            if (vec_distance(moby + 0x10, pvars + 0x60) < vidcomic_charger_arrive_distance_l36 || vidcomic_charger_patrol_timeout_l36 < *(u16 *)(moby + 0x96)) {
                moby_set_state(moby, 1, -1);
            }
            {
                f32 ratchet_yaw = angle_wrap_front(*(f32 *)(pvars + 0x70) + vidcomic_charger_patrol_spin_step_l36);
                *(f32 *)(pvars + 0x74) = vidcomic_charger_rest_pitch_l36;
                *(f32 *)(pvars + 0x70) = ratchet_yaw;
            }
        }
        *(u16 *)(moby + 0x96) += 1;
        break;
    }
    state = *(u8 *)(moby + 0x20);
    if (state != 0x42 && state != 4 && (*(u8 *)(moby + 0x94) != 0x42 || *(u16 *)(moby + 0x96) >= 2)) {
        vec_sub_ba(&delta, pvars + 0x60, moby + 0x10);
        vec_set_length(&delta, &delta, scale);
        vec_add_ab(pvars + 0x50, pvars + 0x50, &delta);
        vidcomic_move_with_gravity(moby, moby + 0x10, pvars + 0x50, 0.0f, D_L36_001DEA84, k, k, k, D_L36_001DEA8C, 0.0f, 0);
    }
    vidcomic_flying_charger_post_update(moby);
}
/* localdecomp:end func_L36_003A7F38 */

/* localdecomp:start func_L36_003A85A8 */
extern u8 hero[];
extern u8 *cuboid_table;
extern void vec_set_length(void *, void *, f32);
extern void vidcomic_hero_segment_damage(u8 *, void *, f32, f32, s32, s32, s32, s32, s32);
extern s32 point_in_cuboid(u8 *, s32, s32);
__asm__(".extern D_L36_001DEA98, 4");
extern f32 vidcomic_charger_hit_radius_l36;
/* Common end of that enemy's update: keeps it in the hero's plane, applies its yaw and pitch,
   lets it affect the hero in most states, and puts it back at the center of its cuboid if it
   leaves it. */
void vidcomic_flying_charger_post_update(u8 *moby) {
    u8 *hero_base = hero;
    u8 *pvars;
    u8 state;
    vu0_v4 to_hero;
    *(f32 *)(moby + 0x14) = *(f32 *)(hero_base + 0x84);
    pvars = *(u8 **)(moby + 0x68);
    *(f32 *)(moby + 0xF4) = *(f32 *)(pvars + 0x70);
    *(f32 *)(moby + 0xF0) = *(f32 *)(pvars + 0x74);
    *(u16 *)(moby + 0x96) += 1;
    state = *(u8 *)(moby + 0x20);
    if (state != 0x42 && state != 4 && state != 0 && state != 5) {
        vec_sub_ba(&to_hero, hero_base + 0x80, moby + 0x10);
        vec_set_length(&to_hero, &to_hero, 1.0f);
        vidcomic_hero_segment_damage(moby, &to_hero, (f32)*(u8 *)(pvars + 0x14), vidcomic_charger_hit_radius_l36, 0, 1, 0, 0, 0);
    }
    if (point_in_cuboid(moby + 0x10, *(s32 *)(pvars + 0x8C), 0) == 0) {
        *(u128_t *)(moby + 0x10) = *(u128_t *)(cuboid_table + *(s32 *)(pvars + 0x8C) * 0x80 + 0x30);
    }
}
/* localdecomp:end func_L36_003A85A8 */

/* localdecomp:start func_L36_003A86B8 */
extern s32 vidcomic_jet_winddown_frames_l36;
extern s32 moby_is_triggered(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern void vidcomic_particle_jet_emit(u8 *);
extern s32 timer_tick(u8 *);
/* Updates a particle jet that can be switched off by triggering it: it emits, and while
   triggered it has no collision and winds down over its timer. */
void vidcomic_particle_jet_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        *(s32 *)(pvars + 0x10) = vidcomic_jet_winddown_frames_l36;
        *(s32 *)(pvars + 0xC) = 0;
        *(u8 *)(moby + 0x31) = 0;
        *(u16 *)(moby + 0x34) |= 1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_is_triggered(moby) != 0) {
            *(s32 *)(moby + 0x98) = 0;
            moby_set_state(moby, 2, -1);
        }
        vidcomic_particle_jet_emit(moby);
        break;
    case 2:
        if (moby_is_triggered(moby) == 0) {
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            moby_set_state(moby, 1, -1);
        }
        if (timer_tick(pvars + 0x10) == 0) {
            vidcomic_particle_jet_emit(moby);
        }
        break;
    }
}
/* localdecomp:end func_L36_003A86B8 */

/* localdecomp:start func_L36_003A87C0 */
__asm__(".extern D_L36_001DEAC8, 4");
__asm__(".extern D_L36_001DEAD4, 4");
__asm__(".extern D_L36_001DEAB8, 4");
__asm__(".extern D_L36_001DEAC0, 4");
__asm__(".extern D_L36_001DEAD0, 4");
__asm__(".extern D_L36_001DEAC4, 4");
__asm__(".extern D_L36_001DEAB4, 4");
__asm__(".extern D_L36_001DEABC, 4");
__asm__(".extern D_L36_001DEACC, 4");
extern f32 vidcomic_jet_emit_rate_l36;
extern s32 vidcomic_jet_winddown_frames_l36;
extern f32 vidcomic_jet_spawn_spread_l36;
extern f32 vidcomic_jet_sprite_size_min_l36;
extern f32 vidcomic_jet_rise_speed_l36;
extern f32 vidcomic_jet_sprite_size_max_l36;
extern f32 D_L36_001DEAB4;
extern s32 D_L36_001DEABC;
extern s32 D_L36_001DEACC;
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
/* Emits the jet's particles: a rate scaled by the remaining timer builds up, and each whole unit
   spawns one rising sprite near the moby in the color held in its pvars. */
void vidcomic_particle_jet_emit(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 velocity, position;
    s32 color;
    f32 size;
    *(f32 *)(pvars + 0xC) = *(f32 *)(pvars + 0xC) + vidcomic_jet_emit_rate_l36 * (f32)*(s32 *)(pvars + 0x10) / (f32)vidcomic_jet_winddown_frames_l36;
    if (1.0f < *(f32 *)(pvars + 0xC)) {
        do {
            f32 spread = vidcomic_jet_spawn_spread_l36;
            *(f32 *)(pvars + 0xC) = *(f32 *)(pvars + 0xC) - 1.0f;
            *(u128_t *)&position = *(u128_t *)(moby + 0x10);
            position.x = position.x + rand_range(-spread, spread);
            position.z = position.z + rand_range(-vidcomic_jet_spawn_spread_l36, vidcomic_jet_spawn_spread_l36);
            qzero(&velocity);
            velocity.z = vidcomic_jet_rise_speed_l36;
            color = (*(s32 *)(pvars + 8) << 16) | (*(s32 *)(pvars + 4) << 8) | *(s32 *)pvars;
            size = rand_range(vidcomic_jet_sprite_size_min_l36, vidcomic_jet_sprite_size_max_l36);
            particle_spawn_sprite(&position, &velocity, D_L36_001DEABC, color, rand_int(-4, 4), 0x80, 0, size,
                              0.0f, D_L36_001DEAB4, D_L36_001DEACC);
        } while (1.0f < *(f32 *)(pvars + 0xC));
    }
}
/* localdecomp:end func_L36_003A87C0 */

/* localdecomp:start func_L36_003A8920 */
__asm__(".extern D_L36_001DEADC, 4");
__asm__(".extern D_L36_001DEAE0, 4");
__asm__(".extern D_L36_001DEAE4, 4");
__asm__(".extern D_L36_001DEAE8, 4");
__asm__(".extern D_L36_001DEAD8, 4");
extern s32 vidcomic_emitter_ready_l36;
extern f32 vidcomic_emitter_start_rate_l36;
extern f32 vidcomic_emitter_end_rate_l36;
extern s32 vidcomic_emitter_texture_l36;
extern f32 vidcomic_emitter_spin_step_l36;
__asm__(".extern D_L36_001E1FB0, 16");
extern u8 vidcomic_emitter_record_l36;
extern f32 vidcomic_emitter_record_rate_l36;
extern void particle_emitter_init(f32, u8 *, s32, s32, s32, void *);
extern void vidcomic_destructible_emitter_particle_update(u8 *, u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern s32 moby_play_sound(s32, s32, u8 *);
extern s32 timer_tick(u8 *);
extern f32 lerp(f32, f32, f32);
extern void particle_emitter_update(u8 *, u8 *);
extern void moby_set_colour_packed(u8 *, s32);
extern f32 angle_add(f32, f32);
extern void vidcomic_destructible_emitter_take_damage(u8 *);
/* Updates a destructible spinning particle source (probably): sets up the shared emitter once,
   spins, and when destroyed (state 0x42) emits for 67 frames while fading out. */
void vidcomic_destructible_emitter_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 emitter_ready;
    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        emitter_ready = vidcomic_emitter_ready_l36;
        *(s32 *)(pvars + 0x50) = 0;
        if (emitter_ready == 0) {
            vidcomic_emitter_ready_l36 = 1;
            particle_emitter_init(vidcomic_emitter_start_rate_l36, &vidcomic_emitter_record_l36, 0x11, 8, vidcomic_emitter_texture_l36, (void *)vidcomic_destructible_emitter_particle_update);
        }
        moby_set_state(moby, 1, -1);
        break;
    case 0x42:
        if (moby_state_entered(moby) != 0) {
            moby_play_sound(1, 0, moby);
            *(s32 *)(pvars + 0x54) = 0x43;
        }
        if (timer_tick(pvars + 0x54) == 0) {
            if (*(s32 *)(pvars + 0x54) == 0x32) {
                moby_play_sound(0, 0, moby);
            }
            *(u8 *)(moby + 0x23) = (s32)((f32)*(s32 *)(pvars + 0x54) * 128.0f / 80.0f);
            vidcomic_emitter_record_rate_l36 = lerp(vidcomic_emitter_end_rate_l36, vidcomic_emitter_start_rate_l36, (f32)*(s32 *)(pvars + 0x54) / 80.0f);
            particle_emitter_update(&vidcomic_emitter_record_l36, moby);
        }
        break;
    case 1:
        if (*(s32 *)(pvars + 0x58) != 0) {
            moby_set_colour_packed(moby, 0x80000080);
        }
        *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), vidcomic_emitter_spin_step_l36);
        break;
    }
    vidcomic_destructible_emitter_take_damage(moby);
}
/* localdecomp:end func_L36_003A8920 */

/* localdecomp:start func_L36_003A8AB0 */
extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_int(s32, s32);
extern f32 lerp(f32, f32, f32);
/* Particle update for that emitter: places a particle at random in a disc above the owner, lets
   it rise, and sets its color (alpha from its remaining life) and size. */
void vidcomic_destructible_emitter_particle_update(u8 *particle, u8 *info) {
    u8 *owner;
    u8 *pvars;
    f32 angle;
    f32 radius;
    vu0_v4 offset;
    s32 n;
    if (info == 0) {
        return;
    }
    owner = *(u8 **)info;
    n = *(s32 *)(info + 4);
    pvars = *(u8 **)(owner + 0x68);
    if (owner == 0 || n == 0) {
        return;
    }
    if (*(u16 *)(info + 0xA) & 1) {
        angle = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        radius = rand_range(0.0f, 1.5f);
        *(u128_t *)(particle + 0x10) = *(u128_t *)(owner + 0x10);
        *(f32 *)(particle + 0x18) = *(f32 *)(particle + 0x18) + 2.0f;
        offset.x = fast_cos(angle) * radius;
        offset.z = fast_sin(angle) * radius;
        offset.y = 0.0f;
        vec_add_ab(particle + 0x10, particle + 0x10, &offset);
    }
    *(f32 *)(particle + 0x18) = *(f32 *)(particle + 0x18) + 0.015f;
    if (*(u16 *)(info + 0xA) & 1) {
        if (*(s32 *)(pvars + 0x58) != 0) {
            s32 blue, green, red;
            blue = rand_int(0, 0x40);
            green = rand_int(0, 0x40);
            red = rand_int(0x40, 0x80);
            *(s32 *)(particle + 4) = ((s32)((f32)*(s16 *)(particle + 0xA) * 128.0f / (f32)*(s16 *)(info + 8)) << 24) | (blue << 16) | (green << 8) | red;
        } else {
            s32 blue, green, red;
            blue = rand_int(0, 0x40);
            green = rand_int(0x60, 0x80);
            red = rand_int(0, 0x40);
            *(s32 *)(particle + 4) = ((s32)((f32)*(s16 *)(particle + 0xA) * 128.0f / (f32)*(s16 *)(info + 8)) << 24) | (blue << 16) | (green << 8) | red;
        }
    }
    *(u8 *)(particle + 8) = (s32)(f32)*(u8 *)(info + 0xE);
    *(f32 *)(particle + 0xC) = lerp(315000.0f, 42000.0f, (f32)*(s16 *)(particle + 0xA) / (f32)*(s16 *)(info + 8));
}
/* localdecomp:end func_L36_003A8AB0 */

/* localdecomp:start func_L36_003A8CF8 */
/* Ps2EeAs only uses $gp for this if it knows the size before the use. */
__asm__(".extern D_L36_001DEAEC, 4");
extern f32 vidcomic_emitter_trigger_distance_l36;
extern u8 hero_position[];
extern u8 *damage_queue_get(u8 *, s32, s32);
extern void moby_hit_flash_start_front(u8 *, u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern f32 vec_distance(u8 *, u8 *);
/* Applies pending damage to the moby's health (with a hit flash and cooldown) and switches it to
   state 0x42 when health runs out or the hero comes within `vidcomic_emitter_trigger_distance_l36`. */
void vidcomic_destructible_emitter_take_damage(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit = damage_queue_get(moby, 0x10000, 0);
    f32 damage;
    if (hit != 0) {
        *(u8 *)(moby + 0xA8) = 0xFF;
        damage = *(f32 *)(hit + 0x2C);
        if (0.0f < damage) {
            if (*(u8 *)(moby + 0x20) != 0x42) {
                if (*(s32 *)(pvars + 0x50) <= 0) {
                    *(s32 *)(pvars + 0x50) = 0xC;
                    *(u8 *)(pvars + 0x47) = 0xFF;
                    *(f32 *)pvars = *(f32 *)pvars - damage;
                    moby_hit_flash_start_front(moby, pvars + 0x40);
                    if (*(f32 *)pvars <= 0.0f) {
                        moby_set_state(moby, 0x42, -1);
                    }
                }
            }
        }
    }
    if (vec_distance(hero_position, moby + 0x10) < vidcomic_emitter_trigger_distance_l36) {
        if (*(u8 *)(moby + 0x20) != 0x42) {
            moby_set_state(moby, 0x42, -1);
        }
    }
}
/* localdecomp:end func_L36_003A8CF8 */
