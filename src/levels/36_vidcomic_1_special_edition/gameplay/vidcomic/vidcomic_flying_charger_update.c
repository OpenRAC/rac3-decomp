#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_36.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_1_special_edition.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vidcomic_1_special_edition_records.h"
#include "vu0.h"
#include "pvars/shared_weapons.h"
#include "structs/cuboid.h"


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
extern s32 moby_state_entered(struct Moby *);
extern s32 moby_is_triggered(struct Moby *);
extern void moby_set_triggered(struct Moby *, s32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_lerp(f32, f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 lerp(f32, f32, f32);
extern s32 timer_tick(u8 *);
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 moby_play_sound(s32, s32, struct Moby *);
extern f32 vec_length(void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 vec_distance(u8 *, u8 *);
extern void moby_sounds_stop(struct Moby *, s32);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern void vidcomic_move_with_gravity(struct Moby *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern void vidcomic_flying_charger_post_update(struct Moby *);
/* Updates a flying vid-comic enemy (probably): it waits to be triggered, patrols between random
   points, pauses facing the hero, charges past him, and is stunned when it hits something; after
   its last stun it goes back to waiting. */
void vidcomic_flying_charger_update(struct Moby *moby) {
    struct VidcomicFlyingChargerVars *pvars = moby->pvar;
    vu0_v4 point0, point1, delta, back;
    f32 scale, k;
    s32 hit;
    u8 state;
    moby_point_position(moby, 0, &point0);
    moby_point_position(moby, 1, &point1);
    switch (moby->state) {
    case 1: {
        f32 ratchet_yaw, yaw_gap, phase;
        if (moby_state_entered(moby) != 0) {
            pvars->unk_7C = vidcomic_charger_wait_frames_l36;
        }
        vec_sub_ba(&delta, hero_position, &moby->position);
        vec_set_length(&delta, &delta, 1.0f);
        ratchet_yaw = fast_atan2(delta.x, -delta.z);
        yaw_gap = fabs_asm(angle_sub(ratchet_yaw, pvars->ratchet_yaw));
        if (yaw_gap < vidcomic_charger_turn_step_l36) {
            pvars->ratchet_yaw = ratchet_yaw;
        } else {
            pvars->ratchet_yaw = angle_lerp(pvars->ratchet_yaw, ratchet_yaw, vidcomic_charger_turn_step_l36 / yaw_gap);
        }
        phase = (f32)(frame_counter % vidcomic_charger_bob_period_l36) / (f32)vidcomic_charger_bob_period_l36;
        pvars->rotation_x = vidcomic_charger_rest_pitch_l36;
        scale = lerp(vidcomic_charger_wait_accel_l36, vidcomic_charger_wait_accel_l36, fast_cos(angle_wrap_front(phase)) * 0.5f + 0.5f);
        k = D_L36_001DEAA8;
        if (timer_tick(&pvars->unk_7C) != 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    /* Charge: the target is set beyond the hero; hitting something between the two model points
       stuns it. */
    case 2:
        if (moby_state_entered(moby) != 0) {
            moby_play_sound(1, 0, moby);
            pvars->unk_7C = 0;
            vec_sub_ba(&delta, hero_position, &moby->position);
            vec_set_length(&delta, &delta, vec_length(&delta) + vidcomic_charger_overshoot_distance_l36);
            vec_add_ab(&pvars->unk_60, &delta, &moby->position);
        }
        scale = vidcomic_charger_charge_accel_l36;
        k = D_L36_001DEAAC;
        pvars->rotation_x = vidcomic_charger_rest_pitch_l36;
        if (coll_line(&point0, &point1, 2, moby, 0) == 0) {
            break;
        }
        if (pvars->unk_7C == 0) {
            pvars->unk_7C = 1;
            moby_play_sound(2, 0, moby);
        }
        if (vidcomic_charger_stun_hit_ratio_l36 < vec_distance(coll_contact_point_vidcomic_l36, (u8 *)&point1) / vec_distance((u8 *)&point0, (u8 *)&point1)) {
            qzero(&pvars->velocity);
            moby_set_state(moby, 3, -1);
        }
        break;
    /* Stunned: shakes by pitching back and forth and counts down the stuns left. */
    case 3:
        if (moby_state_entered(moby) != 0) {
            s32 hits_left;
            pvars->unk_7C = vidcomic_charger_stun_frames_l36;
            hits_left = pvars->hits_left - 1;
            pvars->hits_left = hits_left;
            if (hits_left <= 0) {
                moby_set_state(moby, 4, -1);
            }
        }
        k = 0.0f;
        scale = k;
        if (pvars->unk_7C % vidcomic_charger_shake_period_l36 < vidcomic_charger_shake_frames_l36) {
            f32 lim = vidcomic_charger_shake_pitch_max_l36;
            f32 y = pvars->rotation_x + vidcomic_charger_shake_pitch_step_l36;
            pvars->rotation_x = y;
            if (lim < y) {
                pvars->rotation_x = y + (vidcomic_charger_shake_pitch_min_l36 - lim);
            }
        } else {
            pvars->rotation_x = vidcomic_charger_rest_pitch_l36;
        }
        if (timer_tick(&pvars->unk_7C) != 0) {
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
            pvars->unk_7C = vidcomic_charger_recover_frames_l36;
        }
        k = 0.0f;
        scale = k;
        if (timer_tick(&pvars->unk_7C) != 0) {
            moby_set_state(moby, 0x42, -1);
        }
        break;
    case 0:
        qzero(&pvars->velocity);
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop(moby, 1);
        moby_set_state(moby, 0x42, -1);
        break;
    /* Patrol: flies to random points in the hero's plane, bouncing off what it hits. */
    case 5:
        if (moby_state_entered(moby) != 0) {
            pvars->unk_7C = 0;
            moby_play_sound(1, 0, moby);
            moby->state_time = 0;
        }
        scale = vidcomic_charger_patrol_accel_l36;
        k = D_L36_001DEAB0;
        timer_tick(&pvars->unk_90);
        hit = coll_line(&point0, &point1, 2, moby, 0);
        if (hit != 0 || pvars->unk_90 != 0) {
            vec_sub_ba(&back, &point0, &point1);
            vec_add_ab(&pvars->unk_60, &point0, &back);
            vec_scale(&pvars->velocity, &back, vec3_dot(&back, &pvars->velocity) / vec3_dot(&back, &back));
            pvars->unk_7C = 0;
            if (hit != 0) {
                pvars->unk_90 = vidcomic_charger_bounce_frames_l36;
            }
            pvars->rotation_x = vidcomic_charger_rest_pitch_l36;
        } else {
            if (pvars->unk_7C == 0) {
                pvars->unk_60.x = rand_range(pvars->unk_80, pvars->unk_84);
                pvars->unk_60.y = ((struct HoloPulseVars *)hero_position)->previous_pos_0.y;
                pvars->unk_60.z = pvars->unk_88;
                pvars->unk_7C = 1;
            }
            if (fast_cos(pvars->ratchet_yaw) < 0.0f) {
                if (0.0f < fast_cos(angle_wrap_front(pvars->ratchet_yaw + vidcomic_charger_patrol_spin_step_l36))) {
                    if (((u8)moby->mode_flags ^ 1) & 1) {
                        moby_play_sound(0, 0, moby);
                    }
                }
            }
            if (vec_distance(&moby->position, &pvars->unk_60) < vidcomic_charger_arrive_distance_l36 || vidcomic_charger_patrol_timeout_l36 < moby->state_time) {
                moby_set_state(moby, 1, -1);
            }
            {
                f32 ratchet_yaw = angle_wrap_front(pvars->ratchet_yaw + vidcomic_charger_patrol_spin_step_l36);
                pvars->rotation_x = vidcomic_charger_rest_pitch_l36;
                pvars->ratchet_yaw = ratchet_yaw;
            }
        }
        moby->state_time += 1;
        break;
    }
    state = moby->state;
    if (state != 0x42 && state != 4 && (moby->prev_state != 0x42 || moby->state_time >= 2)) {
        vec_sub_ba(&delta, &pvars->unk_60, &moby->position);
        vec_set_length(&delta, &delta, scale);
        vec_add_ab(&pvars->velocity, &pvars->velocity, &delta);
        vidcomic_move_with_gravity(moby, &moby->position, &pvars->velocity, 0.0f, D_L36_001DEA84, k, k, k, D_L36_001DEA8C, 0.0f, 0);
    }
    vidcomic_flying_charger_post_update(moby);
}
/* localdecomp:end func_L36_003A7F38 */

/* localdecomp:start func_L36_003A85A8 */
extern struct Hero hero;
extern u8 *cuboid_table;
extern void vidcomic_hero_segment_damage(struct Moby *, void *, f32, f32, s32, s32, s32, s32, s32);
extern s32 point_in_cuboid(u8 *, s32, s32);
__asm__(".extern D_L36_001DEA98, 4");
extern f32 vidcomic_charger_hit_radius_l36;
/* Common end of that enemy's update: keeps it in the hero's plane, applies its yaw and pitch,
   lets it affect the hero in most states, and puts it back at the center of its cuboid if it
   leaves it. */
void vidcomic_flying_charger_post_update(struct Moby *moby) {
    struct Hero *hero_base = &hero;
    struct VidcomicFlyingChargerVars *pvars;
    u8 state;
    vu0_v4 to_hero;
    moby->position.y = hero_base->pos.y;
    pvars = moby->pvar;
    moby->rotation.y = pvars->ratchet_yaw;
    moby->rotation.x = pvars->rotation_x;
    moby->state_time += 1;
    state = moby->state;
    if (state != 0x42 && state != 4 && state != 0 && state != 5) {
        vec_sub_ba(&to_hero, &hero_base->pos, &moby->position);
        vec_set_length(&to_hero, &to_hero, 1.0f);
        vidcomic_hero_segment_damage(moby, &to_hero, (f32)pvars->damage, vidcomic_charger_hit_radius_l36, 0, 1, 0, 0, 0);
    }
    if (point_in_cuboid(&moby->position, pvars->cuboid_index, 0) == 0) {
        *(vu0_q *)&moby->position = *(vu0_q *)&((Cuboid *)cuboid_table)[pvars->cuboid_index].position;
    }
}
/* localdecomp:end func_L36_003A85A8 */

/* localdecomp:start func_L36_003A86B8 */
extern s32 vidcomic_jet_winddown_frames_l36;
extern void vidcomic_particle_jet_emit(struct Moby *);
/* Updates a particle jet that can be switched off by triggering it: it emits, and while
   triggered it has no collision and winds down over its timer. */
void vidcomic_particle_jet_update(struct Moby *moby) {
    struct VidcomicParticleJetVars *pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        pvars->unk_10 = vidcomic_jet_winddown_frames_l36;
        pvars->unk_0C = 0;
        moby->in_view = 0;
        moby->mode_flags |= 1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_is_triggered(moby) != 0) {
            moby->collision = 0;
            moby_set_state(moby, 2, -1);
        }
        vidcomic_particle_jet_emit(moby);
        break;
    case 2:
        if (moby_is_triggered(moby) == 0) {
            moby->collision = moby->pclass->collision;
            moby_set_state(moby, 1, -1);
        }
        if (timer_tick(&pvars->unk_10) == 0) {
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
extern f32 vidcomic_jet_spawn_spread_l36;
extern f32 vidcomic_jet_sprite_size_min_l36;
extern f32 vidcomic_jet_rise_speed_l36;
extern f32 vidcomic_jet_sprite_size_max_l36;
extern f32 D_L36_001DEAB4;
extern s32 D_L36_001DEABC;
extern s32 D_L36_001DEACC;
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
/* Emits the jet's particles: a rate scaled by the remaining timer builds up, and each whole unit
   spawns one rising sprite near the moby in the color held in its pvars. */
void vidcomic_particle_jet_emit(struct Moby *moby) {
    struct VidcomicParticleJetEmitVars *pvars = moby->pvar;
    vu0_v4 velocity, position;
    s32 color;
    f32 size;
    pvars->unk_0C = pvars->unk_0C + vidcomic_jet_emit_rate_l36 * (f32)pvars->unk_10 / (f32)vidcomic_jet_winddown_frames_l36;
    if (1.0f < pvars->unk_0C) {
        do {
            f32 spread = vidcomic_jet_spawn_spread_l36;
            pvars->unk_0C = pvars->unk_0C - 1.0f;
            position = moby->position;
            position.x = position.x + rand_range(-spread, spread);
            position.z = position.z + rand_range(-vidcomic_jet_spawn_spread_l36, vidcomic_jet_spawn_spread_l36);
            qzero(&velocity);
            velocity.z = vidcomic_jet_rise_speed_l36;
            color = (pvars->unk_08 << 16) | (pvars->unk_04 << 8) | pvars->unk_00;
            size = rand_range(vidcomic_jet_sprite_size_min_l36, vidcomic_jet_sprite_size_max_l36);
            particle_spawn_sprite(&position, &velocity, D_L36_001DEABC, color, rand_int(-4, 4), 0x80, 0, size,
                              0.0f, D_L36_001DEAB4, D_L36_001DEACC);
        } while (1.0f < pvars->unk_0C);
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
extern void vidcomic_destructible_emitter_particle_update(struct VidcomicDestructibleEmitterRecord *, struct VidcomicDestructibleEmitterRecord2 *);
extern void particle_emitter_update(u8 *, struct Moby *);
extern void moby_set_colour_packed(struct Moby *, s32);
extern f32 angle_add(f32, f32);
extern void vidcomic_destructible_emitter_take_damage(struct Moby *);
/* Updates a destructible spinning particle source (probably): sets up the shared emitter once,
   spins, and when destroyed (state 0x42) emits for 67 frames while fading out. */
void vidcomic_destructible_emitter_update(struct Moby *moby) {
    struct VidcomicDestructibleEmitterVars *pvars = moby->pvar;
    s32 emitter_ready;
    switch (moby->state) {
    case 0:
        emitter_ready = vidcomic_emitter_ready_l36;
        pvars->unk_50 = 0;
        if (emitter_ready == 0) {
            vidcomic_emitter_ready_l36 = 1;
            particle_emitter_init(vidcomic_emitter_start_rate_l36, &vidcomic_emitter_record_l36, 0x11, 8, vidcomic_emitter_texture_l36, vidcomic_destructible_emitter_particle_update);
        }
        moby_set_state(moby, 1, -1);
        break;
    case 0x42:
        if (moby_state_entered(moby) != 0) {
            moby_play_sound(1, 0, moby);
            pvars->timer = 0x43;
        }
        if (timer_tick(&pvars->timer) == 0) {
            if (pvars->timer == 0x32) {
                moby_play_sound(0, 0, moby);
            }
            moby->opacity = (s32)((f32)pvars->timer * 128.0f / 80.0f);
            vidcomic_emitter_record_rate_l36 = lerp(vidcomic_emitter_end_rate_l36, vidcomic_emitter_start_rate_l36, (f32)pvars->timer / 80.0f);
            particle_emitter_update(&vidcomic_emitter_record_l36, moby);
        }
        break;
    case 1:
        if (pvars->unk_58 != 0) {
            moby_set_colour_packed(moby, 0x80000080);
        }
        moby->rotation.z = angle_add(moby->rotation.z, vidcomic_emitter_spin_step_l36);
        break;
    }
    vidcomic_destructible_emitter_take_damage(moby);
}
/* localdecomp:end func_L36_003A8920 */

/* localdecomp:start func_L36_003A8AB0 */
extern f32 fast_sin(f32);
/* Particle update for that emitter: places a particle at random in a disc above the owner, lets
   it rise, and sets its color (alpha from its remaining life) and size. */
void vidcomic_destructible_emitter_particle_update(struct VidcomicDestructibleEmitterRecord *particle, struct VidcomicDestructibleEmitterRecord2 *info) {
    struct Moby *owner;
    struct VidcomicDestructibleEmitterVars *pvars;
    f32 angle;
    f32 radius;
    vu0_v4 offset;
    s32 n;
    if (info == 0) {
        return;
    }
    owner = info->owner;
    n = info->unk_04;
    pvars = owner->pvar;
    if (owner == 0 || n == 0) {
        return;
    }
    if (info->unk_0A & 1) {
        angle = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        radius = rand_range(0.0f, 1.5f);
        particle->position = owner->position;
        particle->position.z = particle->position.z + 2.0f;
        offset.x = fast_cos(angle) * radius;
        offset.z = fast_sin(angle) * radius;
        offset.y = 0.0f;
        vec_add_ab(&particle->position, &particle->position, &offset);
    }
    particle->position.z = particle->position.z + 0.015f;
    if (info->unk_0A & 1) {
        if (pvars->unk_58 != 0) {
            s32 blue, green, red;
            blue = rand_int(0, 0x40);
            green = rand_int(0, 0x40);
            red = rand_int(0x40, 0x80);
            particle->unk_04 = ((s32)((f32)particle->unk_0A * 128.0f / (f32)info->unk_08) << 24) | (blue << 16) | (green << 8) | red;
        } else {
            s32 blue, green, red;
            blue = rand_int(0, 0x40);
            green = rand_int(0x60, 0x80);
            red = rand_int(0, 0x40);
            particle->unk_04 = ((s32)((f32)particle->unk_0A * 128.0f / (f32)info->unk_08) << 24) | (blue << 16) | (green << 8) | red;
        }
    }
    particle->unk_08 = (s32)(f32)info->unk_0E;
    particle->unk_0C = lerp(315000.0f, 42000.0f, (f32)particle->unk_0A / (f32)info->unk_08);
}
/* localdecomp:end func_L36_003A8AB0 */

/* localdecomp:start func_L36_003A8CF8 */
__asm__(".extern D_L36_001DEAEC, 4");
extern f32 vidcomic_emitter_trigger_distance_l36;
extern struct MobyHit *damage_queue_get(struct Moby *, s32, s32);
extern void moby_hit_flash_start_front(struct Moby *, u8 *);
/*
 * Applies pending damage to the moby's health (with a hit flash and cooldown) and switches it to
 * state 0x42 when health runs out or the hero comes within
 * `vidcomic_emitter_trigger_distance_l36`. Ps2EeAs only uses $gp for this if it knows the size
 * before the use.
 */
void vidcomic_destructible_emitter_take_damage(struct Moby *moby) {
    struct VidcomicDestructibleEmitterVars *pvars = moby->pvar;
    struct MobyHit *hit = damage_queue_get(moby, 0x10000, 0);
    f32 damage;
    if (hit != 0) {
        moby->hit = 0xFF;
        damage = hit->damage;
        if (0.0f < damage) {
            if (moby->state != 0x42) {
                if (pvars->unk_50 <= 0) {
                    pvars->unk_50 = 0xC;
                    pvars->pulse.to[0] = 0xFF;
                    pvars->unk_00 = pvars->unk_00 - damage;
                    moby_hit_flash_start_front(moby, &pvars->pulse);
                    if (pvars->unk_00 <= 0.0f) {
                        moby_set_state(moby, 0x42, -1);
                    }
                }
            }
        }
    }
    if (vec_distance(hero_position, &moby->position) < vidcomic_emitter_trigger_distance_l36) {
        if (moby->state != 0x42) {
            moby_set_state(moby, 0x42, -1);
        }
    }
}
/* localdecomp:end func_L36_003A8CF8 */
