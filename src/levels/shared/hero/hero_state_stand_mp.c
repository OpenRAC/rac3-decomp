#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/globals_movie.h"
#include "structs/hero_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_0064AA70 */
#include "vu0.h"


extern struct MpPlayerSettings mp_player_settings;
extern u8 hero_value_decode_table[];
extern u8 hero_weapon_bits_decode_table[];
extern s32 hero_walk_anim_start_keyframes;

extern s32 hero_stop_at_ledge_mp(void *, f32, f32, f32);
extern s32 hero_stand_fire_anim_start_mp(void *);
extern void hero_stick_move_mp(void *, s32, f32);
extern void hero_turn_towards_mp(void *, s32, f32, f32, f32);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern void hero_anim_speed_to_frame_mp(void *, f32, f32, f32, f32);
extern void hero_approach_speed_mp(void *, f32, f32);
extern void hero_decay_momentum_mp(void *, f32);
extern void hero_apply_gravity_mp(void *, void *, void *, f32);
extern void hero_wall_collide_mp(void *, s32);
extern void hero_slide_off_steep_mp(void *);

/* Decodes the protected 32-bit value whose one-byte handle is at handle: gathers eight bytes
   from the table and removes the XOR mask made from the handle's address. An empty handle gives
   0. */
static inline u32 Dec_0064AA70(u8 *handle) {
    HeroStateStandHeroValueDecodeBuffer buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Returns whether the protected value at handle equals value. */
static inline s32 DecEq_0064AA70(u8 *handle, s32 value) {
    return Dec_0064AA70(handle) == value;
}

/* Returns whether the hero is in state 1 or 0x1D, or either flag is set. */
static inline s32 Busy_0064AA70(struct MpHero *ratchet) {
    return DecEq_0064AA70(&ratchet->state, 1) || DecEq_0064AA70(&ratchet->state, 0x1D) ||
           ratchet->unk_24FE != 0 || ratchet->unk_2500 != 0;
}

/* Decodes the protected float whose one-byte handle is at handle; an empty handle gives 0. */
static inline f32 DecF_0064AA70(u8 *handle) {
    HeroStateStandHeroValueDecodeBuffer buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0.0f;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return buf.f[1];
}

/* Returns whether the protected float at handle equals value. */
static inline s32 DecFEq_0064AA70(u8 *handle, f32 value) {
    return DecF_0064AA70(handle) == value;
}

/* Decodes the protected 16-bit value whose one-byte handle is at handle (from the second,
   smaller table); an empty handle gives 0. */
static inline u16 Dec2_0064AA70(u8 *handle) {
    HeroStateStandHeroValueDecodeBuffer buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_weapon_bits_decode_table[((k + i) & 7) * 209 + m];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* State handler for the standing and crouching states: faces the hero along the camera or stick,
   plays the turn-on-the-spot or idle animation, brakes to a stop (or accelerates in state 3) and
   moves the hero. */
void hero_state_stand_mp(struct MpHero *ratchet) {
    f32 turn_rate;
    f32 deceleration;
    s32 sequence;
    s32 blend_frames;
    u8 busy;

    if (DecEq_0064AA70(ratchet->prev_state, 0x76) && DecEq_0064AA70(&ratchet->state, 0x90)) {
        ((HeroStateStandHeroVtable *)ratchet->vtable)->fn30(ratchet);
        return;
    }
    hero_stop_at_ledge_mp(ratchet, 3.7f, 0.0f, 0.35f);
    if (mp_player_settings.time[ratchet->player_index] != 0 ||
        ((busy = Busy_0064AA70(ratchet)) != 0 && (ratchet->can_look != 0 || ratchet->is_local == 0))) {
        ratchet->move_dir = ratchet->look_cam_matrix;
        ratchet->move_yaw = ratchet->look_cam_yaw;
    } else if (ratchet->lockon_strafing != 0) {
        ratchet->move_dir = ratchet->forward_23C0;
        ratchet->move_yaw = ratchet->look_angles.z;
    } else {
        hero_stick_move_mp(ratchet, 0, 1.0f);
    }
    if (DecEq_0064AA70(&ratchet->state, 3)) {
        if (hero_stand_fire_anim_start_mp(ratchet) != 0) {
            return;
        }
    }
    if (ratchet->unk_24FE == 0 && ratchet->timer_320 == 0) {
        if (DecEq_0064AA70(&ratchet->state, 4) || DecEq_0064AA70(&ratchet->state, 1) ||
            DecEq_0064AA70(&ratchet->state, 0x1D) || ratchet->unk_24FD != 0) {
            if (DecEq_0064AA70(&ratchet->state, 4)) {
                hero_turn_towards_mp(ratchet, 0, 0.00288000028f, 0.100800008f, 0.139626354f);
            } else {
                hero_turn_towards_mp(ratchet, 0, 0.0532800034f, 0.187199995f, 0.244346097f);
            }
            turn_rate = ratchet->yaw_rate;
            if (0.00698131742f < fabs_asm(turn_rate)) {
                sequence = turn_rate < 0.0f;
                if (DecEq_0064AA70(&ratchet->state, 4) || ratchet->unk_24FD != 0) {
                    sequence += 14;
                } else {
                    sequence = 3;
                }
                if (((struct Moby *)ratchet->body_moby)->cur_seq != sequence &&
                    (((struct Moby *)ratchet->body_moby)->cur_seq != 40 || 21.0f <= ratchet->anim_frame)) {
                    blend_frames = 7;
                    if (DecFEq_0064AA70(ratchet->health, 1.0f)) {
                        blend_frames = 10;
                    }
                    if (DecEq_0064AA70(ratchet->prev_state2, 0x22) || DecEq_0064AA70(ratchet->prev_state, 0x22)) {
                        blend_frames = 12;
                    }
                    if (DecEq_0064AA70(ratchet->prev_state2, 0x85) || DecEq_0064AA70(ratchet->prev_state, 0x85)) {
                        blend_frames = 12;
                    }
                    if (DecEq_0064AA70(ratchet->prev_state, 0x13)) {
                        blend_frames = 11;
                    }
                    if (DecEq_0064AA70(ratchet->prev_state2, 6) || DecEq_0064AA70(ratchet->prev_state2, 0x2C)) {
                        blend_frames = 15;
                    }
                    if (DecEq_0064AA70(ratchet->prev_state_type2, 4) && ratchet->landed_frames >= 5) {
                        blend_frames = 11;
                    }
                    if (sequence == 3) {
                        hero_anim_set_mp(ratchet, 3, hero_walk_anim_start_keyframes, 0, blend_frames);
                    } else {
                        hero_anim_set_mp(ratchet, sequence, 0, 0, blend_frames);
                    }
                    ratchet->anim_speed = fabs_asm(ratchet->yaw_rate) * 5.0f / 6.0f / 0.0663225204f;
                    if (ratchet->anim_speed < 0.55f) {
                        ratchet->anim_speed = 0.55f;
                    }
                    if (2.5f < ratchet->anim_speed) {
                        ratchet->anim_speed = 2.5f;
                    }
                }
            } else if (turn_rate == 0.0f && ratchet->firing == 0) {
                if (DecEq_0064AA70(&ratchet->state, 4) || ratchet->unk_24FD != 0) {
                    sequence = 13;
                } else {
                    sequence = 0;
                }
                if (((struct Moby *)ratchet->body_moby)->cur_seq != sequence) {
                    hero_anim_set_mp(ratchet, sequence, 0, 0, 6.0f);
                }
            }
        }
    }
    *(s32 *)&ratchet->target_speed = 0;
    if (DecEq_0064AA70(&ratchet->state, 3)) {
        f32 t = ratchet->unk_1AC + 1.0f;
        struct Moby *an;
        if (1.0f < t) {
            t = 1.0f;
        }
        deceleration = t * 0.0108000003f;
        ratchet->deceleration = deceleration;
        an = (struct Moby *)ratchet->body_moby;
        if (an->prev_seq == an->cur_seq) {
            f32 q = ratchet->flat_speed / deceleration;
            if (4.0f < q && (f32)an->cur_key < 5.5f) {
                hero_anim_speed_to_frame_mp(ratchet, 13.0f, q, 0.5f, -1.0f);
                if (1.1f < ratchet->anim_speed) {
                    ratchet->anim_speed = 1.1f;
                }
            } else if (6.5f < (f32)((struct Moby *)ratchet->body_moby)->cur_key) {
                ratchet->anim_speed = 1.0f;
            }
        }
    } else if (DecEq_0064AA70(&ratchet->state, 4) || ratchet->unk_24FD != 0) {
        deceleration = 0.0108000003f;
    } else {
        deceleration = 0.00708000083f;
    }
    hero_approach_speed_mp(ratchet, 0.0f, deceleration);
    qzero(&ratchet->velocity);
    hero_decay_momentum_mp(ratchet, deceleration);
    if (ratchet->on_magnet_ground != 0 && (Dec2_0064AA70(ratchet->owned_items) >> 14) & 1) {
        if (0.2f < ratchet->ground_distance) {
            hero_apply_gravity_mp(ratchet, &ratchet->velocity, &ratchet->resolved_velocity, 0.00879999995f);
            return;
        }
        hero_apply_gravity_mp(ratchet, &ratchet->velocity, &ratchet->velocity, 0.0216000006f);
        if (ratchet->unk_2CC != 0) {
            ratchet->position = ratchet->ground_point;
            ratchet->ground_distance = 0.0f;
            ratchet->air_frames = 0;
        }
        return;
    }
    hero_wall_collide_mp(ratchet, 0);
    if (ratchet->air_frames != 0) {
        hero_apply_gravity_mp(ratchet, &ratchet->velocity, &ratchet->vertical_velocity, 0.0100000007f);
        hero_slide_off_steep_mp(ratchet);
    } else {
        hero_apply_gravity_mp(ratchet, &ratchet->velocity, &ratchet->velocity, 0.0216000006f);
    }
}
/* localdecomp:end func_L39_0064AA70 */

/* localdecomp:start func_L39_0064BC28 */
#include "vu0.h"


extern void hero_water_wake_mp(u8 *state, s32 period, s32 threshold);
extern void hero_water_drips_mp(u8 *state, s32 period, s32 threshold);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_held_item_mp(void *);
extern f32 pad_stick_angle_back(s32, s32);
extern f32 angle_between(f32, f32);
extern void hero_stick_move_scaled_mp(void *);
extern void func_L31_004F3CA0_0064BC28(void *, f32, f32);
extern f32 hero_forward_component_mp(void *, void *);
extern void hero_strafe_update_mp(u8 *g);
extern void hero_turn_mp(void *);
extern void hero_joint_lean_mp(void *);
extern void func_L30_004F4800_0064BC28(void *);
extern void hero_set_velocity_mp(u8 *self, f32 angle);
extern void hero_set_velocity_along_mp(void *, void *);

/* reads a protected 32-bit value stored as an index byte at q */
static __inline__ u32 get_state_0064BC28(u8 *q) {
    u32 dec;

    if (*q == 0) {
        dec = 0;
    } else {
        HeroWalkDecodeBuffer buf;
        u32 a;
        u32 b;
        s32 n;
        s32 k;
        s32 m;
        s32 i;
        u8 *d;

        n = *q;
        k = ((u32)q - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        a = buf.w[0] ^ (u32)q;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = b;
        dec = b;
    }
    return dec;
}

/* State handler for walking: makes water effects, detects a sharp turn-around, turns and
   accelerates the hero according to the stick and camera mode, and moves him. */
void hero_state_walk_mp(HeroWalkView *ratchet) {
    s32 wet;
    f32 water_depth;
    f32 accel_scale;
    f32 accel;
    f32 decel;
    f32 turn;

    wet = 0;
    water_depth = ratchet->ground_z_2C0 - ratchet->unk_A8;
    if (ratchet->in_water_frames != 0 && water_depth < 0.25f) {
        wet = 1;
    }
    if (water_depth < 0.5f || wet != 0) {
        if (0.020000001f < ratchet->flat_speed) {
            hero_water_wake_mp((u8 *)ratchet, 0, 2);
        }
        if (0.010000001f < ratchet->flat_speed) {
            hero_water_drips_mp((u8 *)ratchet, 2, 4);
        }
    }
    if (!((ratchet->lockon_strafing != 0 ||
         (ratchet->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, ratchet->unk_2534) != 0 &&
          hero_held_item_mp(ratchet) != 10)) &&
        (get_state_0064BC28(&ratchet->state) ^ 0x10) != 0)) {
        f32 x;

        if (ratchet->flat_speed < 0.034f) {
            ratchet->run_turning = 1;
            if (2.0943952f < fabs_asm(ratchet->yaw_error) && ratchet->stick_mag == 1.0f) {
                ratchet->skid = 1;
            }
        }
        x = pad_stick_angle_back(1, ratchet->unk_2534);
        if (1.9198622f < angle_between(x, pad_stick_angle_back(7, ratchet->unk_2534)) &&
            1.2217305f < fabs_asm(ratchet->yaw_error) && ratchet->stick_mag == 1.0f) {
            ratchet->skid = 1;
            ratchet->run_turning = 1;
        }
        if (fabs_asm(ratchet->yaw_error) < 0.08726646f) {
            ratchet->run_turning = 0;
        }
    }
    if (ratchet->unk_324 < 2 && 1.5707964f < fabs_asm(ratchet->yaw_error) && ratchet->lockon_strafe_back != 0) {
        ratchet->skid = 1;
        ratchet->run_turning = 1;
    }
    if (ratchet->skid != 0 && fabs_asm(ratchet->yaw_error) < 0.06981317f) {
        ratchet->skid = 0;
    }
    if (ratchet->stick_mag < 0.2f) {
        if (ratchet->release_flag != 0) {
            ratchet->skid = 1;
        }
        ratchet->move_dir = ratchet->run_dir;
        ratchet->move_yaw = ratchet->run_yaw;
        ratchet->target_speed = 0.0f;
    } else {
        s32 v;

        hero_stick_move_scaled_mp(ratchet);
        v = -1;
        if (ratchet->unk_474 == 2) {
            v = ratchet->item_in_hand;
        }
        if (v == 10 && (ratchet->unk_248C == 1.0f || ratchet->release_flag != 0) && ratchet->unk_1A05 == 0) {
            ratchet->run_dir = ratchet->move_dir;
            ratchet->run_yaw = ratchet->move_yaw;
            ratchet->release_flag = 1;
        } else {
            ratchet->run_dir = ratchet->matrix_x;
            ratchet->run_yaw = ratchet->unk_B8;
        }
    }
    if (0.0f < ratchet->unk_15B0) {
        func_L31_004F3CA0_0064BC28(ratchet, 0.7f, 0.0f);
        {
            vu0_v4 tmp;

            tmp = ratchet->unk_15A0;
            ratchet->target_speed = ratchet->target_speed + hero_forward_component_mp(ratchet, &tmp);
        }
        if (ratchet->target_speed < 0.014f) {
            ratchet->target_speed = 0.014f;
        }
        qzero(&ratchet->unk_15A0);
    }
    accel_scale = 1.0f;
    if (((ratchet->lockon_strafing != 0 ||
         (ratchet->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, ratchet->unk_2534) != 0 &&
          hero_held_item_mp(ratchet) != 10)) &&
        (get_state_0064BC28(&ratchet->state) ^ 0x10) != 0)) {
        hero_strafe_update_mp((u8 *)ratchet);
    } else {
        ratchet->lockon_strafe_heading = ratchet->unk_B8;
        ratchet->unk_3D0 = ratchet->matrix_x;
        if ((get_state_0064BC28(&ratchet->unk_19E5) ^ 1) == 0 && ratchet->skid == 0 && ratchet->unk_1A05 == 0) {
            hero_turn_towards_mp(ratchet, 0, 0.053280003f, 0.1872f, 0.2443461f);
        } else {
            f32 a = fabs_asm(ratchet->yaw_error);

            if (ratchet->stick_mag < 0.9f || (ratchet->unk_1A05 != 0 && ratchet->skid == 0)) {
                if (0.7853982f < a) {
                    accel_scale = 0.0f;
                }
            }
            hero_turn_mp(ratchet);
        }
    }
    hero_joint_lean_mp(ratchet);
    func_L30_004F4800_0064BC28(ratchet);
    if (ratchet->skid != 0) {
        f32 lim = 0.14500001f - fabs_asm(ratchet->yaw_error) * 0.11000001f / 3.1415927f;

        if (lim < 0.0f) {
            lim = 0.0f;
        }
        if (lim < ratchet->target_speed) {
            ratchet->target_speed = lim;
        }
    }
    accel = accel_scale * 0.014800001f;
    decel = 0.012f;
    if (ratchet->skid != 0) {
        f32 k = 2.6179938f - ratchet->yaw_error;

        if (1.0f < k) {
            k = 1.0f;
        }
        if (k < 0.2f) {
            k = 0.2f;
        }
        ratchet->target_speed = ratchet->target_speed * k;
        decel = 0.0068000006f;
    }
    turn = fabs_asm(ratchet->yaw_error);
    if (ratchet->stick_mag < 0.75f && 0.61086524f < turn) {
        f32 k = 1.0f - turn * 0.4f;

        if (k < 0.0f) {
            k = 0.0f;
        }
        ratchet->target_speed = ratchet->target_speed * k;
    }
    hero_approach_speed_mp((u8 *)ratchet, accel, decel);
    if (ratchet->run_turning != 0 || ((ratchet->lockon_strafing != 0 ||
         (ratchet->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, ratchet->unk_2534) != 0 &&
          hero_held_item_mp(ratchet) != 10)) &&
        (get_state_0064BC28(&ratchet->state) ^ 0x10) != 0)) {
        if (ratchet->gravity_mode == 0) {
            hero_set_velocity_mp((u8 *)ratchet, ((ratchet->lockon_strafing != 0 ||
         (ratchet->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, ratchet->unk_2534) != 0 &&
          hero_held_item_mp(ratchet) != 10)) &&
        (get_state_0064BC28(&ratchet->state) ^ 0x10) != 0) ? ratchet->lockon_strafe_heading : ratchet->move_yaw);
        } else if (((ratchet->lockon_strafing != 0 ||
         (ratchet->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, ratchet->unk_2534) != 0 &&
          hero_held_item_mp(ratchet) != 10)) &&
        (get_state_0064BC28(&ratchet->state) ^ 0x10) != 0)) {
            hero_set_velocity_along_mp(ratchet, &ratchet->unk_3D0);
        } else {
            hero_set_velocity_along_mp(ratchet, &ratchet->move_dir);
        }
    } else {
        hero_set_velocity_mp((u8 *)ratchet, 99999.0f);
    }
    hero_wall_collide_mp(ratchet, 0);
    if (ratchet->unk_33A != 0) {
        hero_stop_at_ledge_mp(ratchet, 5.0f, 0.2f, 0.35f);
    }
    if (ratchet->air_frames != 0) {
        hero_apply_gravity_mp(ratchet, &ratchet->unk_120, &ratchet->unk_160, 0.010000001f);
        hero_slide_off_steep_mp(ratchet);
    } else {
        hero_apply_gravity_mp(ratchet, &ratchet->unk_120, &ratchet->unk_120, 0.0216f);
    }
}
/* localdecomp:end func_L39_0064BC28 */
