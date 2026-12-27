#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/levels_records.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/globals_movie.h"
#include "structs/hero_types.h"
#include "structs/hero.h"

/* localdecomp:start func_L39_00648C20 */
#include "vu0.h"


extern u8 hero_value_decode_table[];
extern u8 hero_value_spare_handle[];
extern u32 mp_menu_frame_count;
extern struct MpPlayerSettings mp_player_settings;
extern u8 *coll_query_moby_list[];
__asm__(".extern D_L39_00242930, 16");
extern vu0_v4 zero_vector __attribute__((section(".sdata")));
extern const f32 hero_gait_speeds_mp[][4] __attribute__((section(".sdata")));
extern f32 hero_ledge_shimmy_frame_speeds[] __attribute__((section(".sdata")));
extern struct HeroAttackRow hero_attack_table[];

/* Decodes the protected 32-bit value whose one-byte handle is at handle: gathers eight bytes
   from the table and removes the XOR mask made from the handle's address. An empty handle gives
   0. */
static inline u32 Dec_00648C20(u8 *handle) {
    HeroUpdateStateHeroValueDecodeBuffer buf;
    u8 *d;
    s32 n;
    s32 k;
    s32 m;
    s32 i;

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
    buf.w[0] ^= (u32)handle;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Returns whether the protected value at handle equals value. */
static inline s32 DecEq_00648C20(u8 *handle, u32 value) {
    return Dec_00648C20(handle) == value;
}

/* Returns whether the protected value at handle is greater than limit, compared as signed. */
static inline s32 DecGt_00648C20(u8 *handle, s32 limit) {
    return (s32)Dec_00648C20(handle) > limit;
}

/* Gives an empty handle the next table column, or swaps a used handle for the spare column, so
   each write of the value moves it. */
static inline void Prep_00648C20(u8 *handle) {
    s32 t;
    if (*handle == 0) {
        *handle = ++hero_value_decode_table[0];
    } else {
        t = *handle;
        *handle = hero_value_spare_handle[0];
        hero_value_spare_handle[0] = t;
    }
}

/* Writes a protected 16-bit value through the handle at handle: moves the handle, masks the
   value with a key picked from the table and scatters the bytes back into it. */
static inline void Set16_00648C20(u8 *handle, s16 value) {
    u8 *hk = handle;
    HeroUpdateStateHeroValueDecodeBuffer buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_00648C20(handle);
    buf.h[2] = value;
    key = ((u32 *)hero_value_decode_table)[((u32)hk * mp_menu_frame_count) % 510];
    k = ((u32)handle - *handle) & 7;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    buf.w[0] = (u32)handle ^ key;
    m = *handle + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value_decode_table[m + ((k + i) & 7) * 255] = *d++;
    }
}

/* Writes a protected 32-bit value through the handle at handle: moves the handle, masks the
   value with a key picked from the table and scatters the bytes back into it. */
static inline void Set32_00648C20(u8 *handle, u32 value) {
    u8 *hk = handle;
    HeroUpdateStateHeroValueDecodeBuffer buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_00648C20(handle);
    key = ((u32 *)hero_value_decode_table)[((u32)hk * mp_menu_frame_count) % 510];
    k = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = value;
    buf.w[1] ^= key;
    m = *handle + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table[m + ((k + i) & 7) * 255] = *d++;
    }
}

extern s32 rumble_start_id(s32, s32);
extern s32 ball_damage(void *, s32, f32, void *, void *);
extern void vec_scale(f32 *, f32 *, f32);
extern f32 vec3_dot(void *, void *);
extern void vec3_cross(void *, void *, void *);
extern f32 vec_length_xy(f32 *);
extern void vec_set_length(void *, void *, f32);
extern void func_L01_0040E728(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void damage_queue_add(void *, u8 *, s32, void *, void *, f32);
extern f32 approach_float(f32 *, f32, f32);
extern f32 game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_sub_directed(s32, f32, f32);
extern void StepAngleTowardTarget(void *, s32, f32, f32);
extern f32 angle_spring(f32 *, f32, f32 *, f32, f32, f32, s32);
extern s32 moby_is_class_type_9_mp(u8 *);
extern void vec_clamp_length(f32 *, f32);
extern void class_sound_play_mp(s32, s32, s32, s32);
extern s32 hero_ledge_search_mp(struct MpHero *, vu0_v4 *, void *, HeroLedgeGrabMp *);
extern void hero_decay_momentum_mp(struct MpHero *, f32);
extern void hero_steer_velocity_mp(struct MpHero *, f32);
extern void hero_state_move_mp(struct MpHero *);
extern void hero_auto_aim_mp(struct MpHero *, f32, f32, f32);
extern void hero_wall_collide_mp(struct MpHero *, s32);
extern void hero_set_flat_length_mp(void *, void *, void *, f32);
extern void hero_set_up_component_mp(void *, void *, void *, f32);
extern f32 hero_flat_length_mp(struct MpHero *, void *);
extern f32 hero_up_component_mp(struct MpHero *, void *);
extern void hero_apply_gravity_mp(struct MpHero *, void *, void *, f32);
extern s32 hero_anim_passed_frame_mp(struct MpHero *, f32);
extern void hero_smooth_stick_mp(struct MpHero *, void *, void *, f32);
extern void hero_stick_move_mp(struct MpHero *, s32, f32);
extern void hero_stick_move_scaled_mp(struct MpHero *);
extern void hero_rotate_mp(struct MpHero *, f32, f32, f32);
extern void hero_turn_towards_mp(struct MpHero *, s32, f32, f32, f32);
extern void hero_approach_speed_mp(struct MpHero *, f32, f32);
extern void hero_set_velocity_mp(struct MpHero *, f32);
extern void hero_slide_off_steep_mp(struct MpHero *);
extern void hero_rotate_about_center_mp(struct MpHero *, f32, f32, f32);
extern f32 hero_local_heading_mp(struct MpHero *, void *, s32);
extern void hero_joint_lean_mp(struct MpHero *);
extern void hero_root_spring_set_gains_mp(struct MpHero *, f32, f32);
extern void hero_chest_spring_set_gains_mp(struct MpHero *, f32, f32);
extern void hero_neck_spring_set_gains_mp(struct MpHero *, f32, f32);
extern void func_L31_004F3CA0_00648C20(struct MpHero *, f32, f32);
extern void hero_place_mp(void *, void *, void *, s32, s32, s32, s32);
extern void hero_stop_at_ledge_mp(struct MpHero *, f32, f32, f32);
extern void hero_loop_sound_mp(struct MpHero *, s32, s32, s32);
extern void hero_throw_item_mp(struct MpHero *);
extern void hero_teleport_particles_mp(void *, void *);
extern void hero_state_stand_mp(struct MpHero *);
extern void hero_state_walk_mp(struct MpHero *);
extern void mp_hero_state_jump(struct MpHero *);
extern void hero_state_swing_mp(struct MpHero *);
extern void hero_state_jump_attack_mp(struct MpHero *);
extern void hero_state_attack_mp(struct MpHero *);
extern void hero_state_float_mp(struct MpHero *);

/*
 * Multiplayer hero state update: switches on the hero state and runs its movement, directly or
 * through the state's handler. Afterwards it restarts the timers when the value or the moby's
 * animation changed.
 */
void hero_update_state_mp(void *hero_data) {
    struct MpHero *ratchet = hero_data;
    struct Moby *ratchet_moby;
    u32 old_substate;
    u32 old_sequence;
    u32 x;
    u8 ok;

    ratchet_moby = (struct Moby *)ratchet->body_moby;
    old_substate = Dec_00648C20(ratchet->substate);
    old_sequence = ratchet_moby->cur_seq;
    switch (Dec_00648C20(&ratchet->state)) {
    case 0x90: {
        x = Dec_00648C20(ratchet->prev_state);
        if ((x ^ 0x7E) == 0) {
            hero_state_float_mp(ratchet);
            break;
        }
        Set16_00648C20(ratchet->unk_313, 2);
        x = Dec_00648C20(ratchet->prev_state);
        if ((x ^ 0x76) == 0) {
            ((HeroUpdateStateHeroVtable *)ratchet->vtable)->unk_30(ratchet);
            break;
        }
        x = Dec_00648C20(ratchet->prev_state);
        if ((x ^ 0x7A) == 0) {
            ((HeroUpdateStateHeroVtable *)ratchet->vtable)->unk_30(ratchet);
            break;
        }
    }
    case 0: case 1: case 3: case 4: case 0x1C: case 0x1D: case 0x1E: case 0x39:
    case 0x6F: case 0x71: case 0x7F:
        hero_state_stand_mp(ratchet);
        break;
    case 0x7E:
        hero_state_float_mp(ratchet);
        break;
    case 2: case 0x72:
        hero_state_walk_mp(ratchet);
        break;
    case 7: case 9: case 0xA: case 0xB: case 0xC: case 0xD: case 0xE: case 0xF:
    case 0x10: case 0x11: case 0x12: case 0x1B: case 0x38: case 0x68: case 0x70: case 0x83:
        mp_hero_state_jump(ratchet);
        break;
    case 0x13:
        hero_state_attack_mp(ratchet);
        break;
    case 0x22:
        if (mp_player_settings.time[ratchet->player_index] != 0
            || ((ok = DecEq_00648C20(&ratchet->state, 1) || DecEq_00648C20(&ratchet->state, 0x1D) || ratchet->unk_24FE != 0 || ratchet->unk_2500 != 0)
                && (ratchet->can_look != 0 || ratchet->is_local == 0))) {
            ratchet->move_dir = ratchet->look_cam_matrix;
            ratchet->move_yaw = ratchet->look_cam_yaw;
        } else if (ratchet->lockon_strafing != 0) {
            ratchet->move_dir = ratchet->forward_23C0;
            ratchet->move_yaw = ratchet->look_angles.z;
        }
        hero_turn_towards_mp(ratchet, 0, 0.053280003f, 0.1872f, 0.2443461f);
        break;
    case 0x7D: {
        vu0_v4 vloc;
        vu0_v4 vloc2;
        f32 f21;
        f32 roll;
        s32 lim;
        s32 n;
        s32 i;
        {
            hero_loop_sound_mp(ratchet, 4, (s32)ratchet->body_moby, 0xD);
            rumble_start_id(0x16, (s32)ratchet->pad);
            hero_stick_move_mp(ratchet, 0, 1.0f);
            ratchet->target_speed = 0.23000002f;
            hero_smooth_stick_mp(ratchet, &vloc, ratchet->unk_1580, 0.24480002f);
            f21 = ratchet->stick_mag * 0.024434611f * vloc.x;
            if (ratchet->state_timer < 0x32) {
                ratchet->target_speed = 0.6f;
            }
            lim = 0x2A;
            if (ratchet->state_timer < lim) {
                f21 = f21 * ((f32)ratchet->state_timer / (f32)lim);
            }
            if (0.2f < ratchet->stick_mag) {
                hero_rotate_mp(ratchet, 0.0f, 0.0f, f21);
            }
            hero_approach_speed_mp(ratchet, 0.040000003f, 0.006f);
            hero_set_velocity_mp(ratchet, 99999.0f);
            game_spring(&ratchet->position.z, (f32 *)ratchet->unk_1590, ratchet->ground_z + 0.17f, 0.057600003f, 0.43200004f, 0.15f);
            vec_scale((f32 *)&vloc2, &ratchet->outside_push.x, 3.0f);
            vec_add_ab(&vloc2, &vloc2, &ratchet->body_center);
            n = ball_damage(&vloc2, 0, 0.57f, (void *)ratchet->body_moby, 0);
            if (n != 0) {
                vu0_v4 vloc3;
                vec_scale((f32 *)&vloc3, &ratchet->outside_push.x, 7.0f);
                for (i = 0; i < n; i++) {
                    if (moby_is_class_type_9_mp(coll_query_moby_list[i]) != 0
                        || ((struct Moby *)coll_query_moby_list[i])->oclass == 0x1080
                        || ((struct Moby *)coll_query_moby_list[i])->oclass == 0x10AA
                        || ((struct Moby *)coll_query_moby_list[i])->oclass == 0x10AD
                        || ((struct Moby *)coll_query_moby_list[i])->oclass == 0x10AE) {
                        damage_queue_add(coll_query_moby_list[i], (u8 *)ratchet->body_moby, 0x10000, &ratchet->position, &vloc3, 1.0f);
                    }
                }
            }
            if (ratchet->look_cam_mode == 1) {
                ratchet->timer_35C = 2;
            }
            hero_root_spring_set_gains_mp(ratchet, 0.024480002f, 0.43200004f);
            hero_chest_spring_set_gains_mp(ratchet, 0.036000002f, 0.43200004f);
            hero_neck_spring_set_gains_mp(ratchet, 0.0432f, 0.38880002f);
            roll = f21 * 27.0f;
            if (1.7f < roll) {
                roll = 1.7f;
            } else if (roll < -1.7f) {
                roll = -1.7f;
            }
            ratchet->lean = -roll;
            ratchet->unk_9D8 = roll * 0.5f;
            ratchet->yaw = roll * 0.5f;
            break;
        }
    }
    case 0x78:
        ratchet->move_yaw = ratchet->move_yaw2;
        ratchet->target_speed = 0.11000001f;
        hero_steer_velocity_mp(ratchet, 0.010000001f);
        hero_apply_gravity_mp(ratchet, &ratchet->velocity, &ratchet->vertical_velocity, 0.0072000003f);
        break;
    case 6: case 0x2C: {
        f32 fa;
        x = Dec_00648C20(&ratchet->state);
        if ((x ^ 0x2C) == 0) {
            vu0_v4 vloc;
            {
                fa = 0.0f;
                if (4.0f < ratchet->ground_distance) {
                    fa = 0.43633232f;
                }
                vloc = ratchet->rotation;
                angle_spring(&vloc.y, fa, &ratchet->direction_C0.y, 0.028800001f, 0.43200004f, 0.05235988f, 0);
                angle_spring(&vloc.x, 0.0f, &ratchet->direction_C0.x, 0.028800001f, 0.43200004f, 0.05235988f, 0);
                hero_rotate_about_center_mp(ratchet, ratchet->direction_C0.x, ratchet->direction_C0.y, 0.0f);
                if (1.0f < ratchet->ground_distance) {
                    Set32_00648C20(ratchet->substate, 1);
                }
            }
        }
        hero_stick_move_scaled_mp(ratchet);
        if (ratchet->timer_320 == 0) {
            hero_state_move_mp(ratchet);
        }
        hero_joint_lean_mp(ratchet);
        func_L31_004F3CA0_00648C20(ratchet, 0.7f, 0.0f);
        hero_apply_gravity_mp(ratchet, &ratchet->velocity, &ratchet->velocity, ratchet->gravity_15C0);
        if (hero_up_component_mp(ratchet, &ratchet->velocity) < -1.0000001f) {
            hero_set_up_component_mp(ratchet, &ratchet->velocity, &ratchet->velocity, -1.0000001f);
        }
        break;
    }
    case 0x76:
        x = Dec_00648C20(ratchet->substate);
        if ((x ^ 8) != 0) {
            u8 *v;
            f32 fa;
            fa = 0.0034906587f;
            ratchet->tilt_disabled = 1;
            approach_float(&ratchet->unk_15C8, ratchet->unk_15D0, fa);
            v = &ratchet->velocity;
            approach_float(&ratchet->unk_15CC, ratchet->unk_15D4, fa);
            hero_rotate_about_center_mp(ratchet, ratchet->unk_15C8, ratchet->unk_15CC, 0.0f);
            func_L01_0040E728(v, v, vec_length_xy((f32 *)v) * 0.88f);
            hero_apply_gravity_mp(ratchet, v, v, ratchet->gravity_15C0);
            if (hero_up_component_mp(ratchet, v) < -1.0000001f) {
                hero_set_up_component_mp(ratchet, v, v, -1.0000001f);
            }
        }
        break;
    case 0x16: {
        f32 f20;
        f32 d;
        f20 = hero_flat_length_mp(ratchet, &ratchet->velocity);
        d = 0.0016000001f;
        if (ratchet->air_frames == 0 && ratchet->state_timer >= 9) {
            d = 0.004f;
        }
        f20 -= d;
        if (f20 < 0.0f) {
            f20 = 0.0f;
        }
        if (ratchet->on_magnet_ground != 0) {
            hero_stop_at_ledge_mp(ratchet, 3.7f, 0.0f, 0.35f);
        }
        hero_set_flat_length_mp(ratchet, &ratchet->velocity, &ratchet->velocity, f20);
        hero_apply_gravity_mp(ratchet, &ratchet->velocity, &ratchet->velocity, 0.004f);
        break;
    }
    case 0x8E:
        qzero(&ratchet->velocity);
        break;
    case 0x64: {
        vu0_v4 vloc;
        vu0_v4 vloc2;
        f32 f20;
        s32 n;
        s32 i;
        {
            vec_sub_ab(&vloc, &ratchet->target_pose, &ratchet->position);
            ratchet->move_yaw = fast_atan2(vloc.x, vloc.y);
            f20 = vec_length_xy((f32 *)&vloc);
            if (0.2f < f20) {
                ratchet->stick_mag = 1.0f;
                ratchet->move_yaw = fast_atan2(vloc.x, vloc.y);
                ratchet->target_speed = f20;
                ratchet->target_speed = (f20 < hero_gait_speeds_mp[0][2] ? hero_gait_speeds_mp[0][1] : hero_gait_speeds_mp[1][1]) * 0.020000001f;
            } else {
                ratchet->stick_mag = 1.0f;
                ratchet->move_yaw = ratchet->target_pose.w;
                *(s32 *)&ratchet->target_speed = 0;
            }
            hero_turn_towards_mp(ratchet, 0, 0.0432f, 0.43200004f, 0.15707964f);
            hero_joint_lean_mp(ratchet);
            hero_approach_speed_mp(ratchet, 0.014800001f, 0.012f);
            hero_set_velocity_mp(ratchet, 99999.0f);
            hero_wall_collide_mp(ratchet, 0);
            if (ratchet->air_frames != 0) {
                hero_apply_gravity_mp(ratchet, &ratchet->velocity, &ratchet->outside_push, 0.010000001f);
                hero_slide_off_steep_mp(ratchet);
            } else {
                hero_apply_gravity_mp(ratchet, &ratchet->velocity, &ratchet->velocity, 0.0216f);
            }
            vloc2 = ratchet->body_center;
            n = ball_damage(&vloc2, 0, ratchet->radius + 0.2f, (void *)ratchet->body_moby, 0);
            for (i = 0; i < n; i++) {
                struct Moby *p = coll_query_moby_list[i];
                if (p != 0 && p->oclass == 0xCB) {
                    damage_queue_add(p, (u8 *)ratchet->body_moby, 0x10000, &ratchet->body_center, &zero_vector, 100.0f);
                }
            }
            break;
        }
    }
    case 0x65: {
        vu0_v4 vloc;
        u8 *v;
        {
            vec_sub_ab(&vloc, &ratchet->target_pose, &ratchet->position);
            if (vec3_dot(&vloc, &ratchet->momentum) < 0.0f) {
                qzero(&ratchet->momentum);
            }
            v = &ratchet->velocity;
            qzero(v);
            hero_decay_momentum_mp(ratchet, 0.0108f);
            hero_wall_collide_mp(ratchet, 0);
            if (ratchet->air_frames != 0) {
                hero_apply_gravity_mp(ratchet, v, &ratchet->outside_push, 0.010000001f);
                hero_slide_off_steep_mp(ratchet);
            } else {
                hero_apply_gravity_mp(ratchet, v, v, 0.0216f);
            }
            break;
        }
    }
    case 0x66: {
        vu0_v4 vloc;
        vu0_v4 vloc2;
        s32 i;
        {
            qzero(&ratchet->velocity);
            if (ratchet->unk_13D4 == 0) {
                break;
            }
            if (ratchet->unk_13D8 > 0) {
                if (ratchet->state_timer == 1) {
                    hero_teleport_particles_mp(ratchet, &ratchet->body_moby->position);
                    class_sound_play_mp(0, 0, (s32)ratchet->body_moby, 0x10C3);
                }
                approach_float(&ratchet->unk_F0.x, 0.0f, 0.16000001f);
                approach_float(&ratchet->unk_F0.y, 0.0f, 0.16000001f);
                approach_float(&ratchet->unk_F0.z, 2.0f, 0.16000001f);
                ratchet->unk_2488 = 1;
                ratchet->unk_13D8 = ratchet->unk_13D8 - 1;
            }
            if (ratchet->unk_13D4 == 0) {
                break;
            }
            if (ratchet->unk_13D8 != 0) {
                break;
            }
            ratchet->unk_F0.x = -0.32000002f;
            ratchet->unk_F0.y = -0.32000002f;
            vec_sub_ba(&vloc, &ratchet->target_pose, &ratchet->body_moby->position);
            vloc.z = 0.0f;
            vec_set_length(&vloc2, &vloc, 0.3f);
            vec_add_ab(&vloc, &vloc, (u8 *)ratchet->unk_13DC + 0x10);
            vloc.z = vloc.z + 0.2f;
            if (ball_damage(&vloc, 1, 0.5f, ratchet->unk_13DC, 0) != 0) {
                for (i = 0; i < 8; i++) {
                    vec_add_ab(&vloc, &vloc, &vloc2);
                    if (ball_damage(&vloc, 1, 0.5f, ratchet->unk_13DC, 0) == 0) {
                        break;
                    }
                }
            }
            ratchet->unk_13D4 = 0;
            hero_place_mp(ratchet, &vloc, (u8 *)ratchet->unk_13DC + 0xF0, 0, 1, 1, 0);
            hero_teleport_particles_mp(ratchet, &vloc);
            class_sound_play_mp(1, 0, (s32)ratchet->body_moby, 0x10C3);
            Set16_00648C20(ratchet->unk_311, 0x4B);
            break;
        }
    }
    case 0x2B:
        hero_state_swing_mp(ratchet);
        break;
    case 0x14:
        hero_state_jump_attack_mp(ratchet);
        break;
    case 0x15: case 0x85: {
        s32 hit;
        u32 z;
        s32 flag;
        f32 f20;
        f32 f1;
        *(s32 *)&ratchet->target_speed = 0;
        if (ratchet->anim_changing != 0
            || ratchet->anim_frame < (f32)hero_attack_table[ratchet->attack_record].end) {
            ratchet->unk_469 = 2;
        }
        hit = 0;
        if ((DecEq_00648C20(ratchet->prev_state, 1) && DecGt_00648C20(ratchet->prev_state_timer, 0x11)) || ratchet->unk_24FE != 0) {
            hit = 1;
        }
        if (hit == 0) {
            if (ratchet->heading_locked != 0 || ratchet->melee_target != 0) {
                flag = 0;
                if (ratchet->gravity_mode != 0) {
                    f20 = hero_local_heading_mp(ratchet, &ratchet->attack_dir, 0);
                    f1 = hero_local_heading_mp(ratchet, &ratchet->attack_dir, 1);
                } else {
                    f20 = angle_sub(ratchet->attack_target_yaw, ratchet->rotation.z);
                    f1 = angle_sub_directed(1, ratchet->attack_target_yaw, ratchet->rotation.z);
                }
                if (f1 < 4.363323f) {
                    flag = 1;
                }
                if (0.0f < f20) {
                    ratchet->anim_speed = 1.0f / (f1 + 1.0f);
                }
                ratchet->move_yaw = ratchet->attack_target_yaw;
                ratchet->move_dir = ratchet->attack_dir;
                if (flag != 0) {
                    hero_turn_towards_mp(ratchet, 1, 0.08208001f, 0.28800002f, 0.3385939f);
                } else {
                    hero_turn_towards_mp(ratchet, 0, 0.08208001f, 0.28800002f, 0.3385939f);
                }
            } else {
                s32 g = 1;
                z = Dec_00648C20(&ratchet->state);
                if ((z ^ 0x85) == 0 && ratchet->state_timer >= 10) {
                    g = 0;
                } else if (ratchet->anim_changing == 0 && 6.0f < ratchet->anim_frame) {
                    g = 0;
                }
                if (g != 0) {
                    z = Dec_00648C20(&ratchet->state);
                    if ((z ^ 0x15) == 0) {
                        hero_auto_aim_mp(ratchet, 14.0f, 0.5235988f, 0.7853982f);
                    }
                }
            }
        }
        if ((ratchet->anim_changing == 0 || ratchet->unk_24FE != 0) && ratchet->body_moby->cur_seq == 0x1A) {
            f32 fz = 33.0f;
            if (ratchet->unk_24FE != 0) {
                fz = 32.0f;
            }
            if (hero_anim_passed_frame_mp(ratchet, fz) != 0) {
                z = Dec_00648C20(&ratchet->state);
                if ((z ^ 0x15) == 0) {
                    hero_throw_item_mp(ratchet);
                }
            }
        }
        hero_approach_speed_mp(ratchet, 0.014800001f, 0.0112000005f);
        hero_set_velocity_mp(ratchet, 99999.0f);
        if (ratchet->air_frames != 0) {
            hero_apply_gravity_mp(ratchet, &ratchet->velocity, &ratchet->vertical_velocity, 0.010000001f);
        } else {
            hero_apply_gravity_mp(ratchet, &ratchet->velocity, &ratchet->velocity, 0.0216f);
        }
        break;
    }
    case 0x17: case 0x18:
        vec_sub_ba(&ratchet->move_dir, &ratchet->ledge_lip, &ratchet->ledge_hang);
        ratchet->move_yaw = fast_atan2(ratchet->move_dir.x, ratchet->move_dir.y);
        hero_turn_towards_mp(ratchet, 0, 0.057600003f, 0.28800002f, 0.12566371f);
        if (ratchet->gravity_mode != 2) {
            StepAngleTowardTarget(&ratchet->rotation.y, 0, 0.0f, 0.09424779f);
        }
        vec_sub_ab(&ratchet->velocity, &ratchet->ledge_hang, &ratchet->position);
        vec_clamp_length(&ratchet->velocity.x, 0.080000006f);
        approach_float(&ratchet->ledge_smoothed_z, ratchet->position.z, 0.060000002f);
        break;
    case 0x19: case 0x1A: {
        vu0_v4 side;
        vu0_v4 pos;
        vu0_v4 dir;
        HeroLedgeGrabMp hit;
        {
            vec_sub_ba(&ratchet->move_dir, &ratchet->ledge_lip, &ratchet->ledge_hang);
            ratchet->move_yaw = fast_atan2(ratchet->move_dir.x, ratchet->move_dir.y);
            hero_turn_towards_mp(ratchet, 0, 0.028800001f, 0.28800002f, 0.09424779f);
            vec_sub_ab(&dir, &ratchet->ledge_lip, &ratchet->ledge_hang);
            qzero(&ratchet->velocity);
            x = Dec_00648C20(&ratchet->state);
            if ((x ^ 0x19) == 0) {
                vec3_cross(&side, &ratchet->gravity_dir, &dir);
            } else {
                vec3_cross(&side, &dir, &ratchet->gravity_dir);
            }
            vec_set_length(&side, &side, 0.2f);
            vec_add_ba(&pos, &ratchet->position, &side);
            if (hero_ledge_search_mp(ratchet, &ratchet->position, &ratchet->rotation, 0) == 0) {
                break;
            }
            if (hero_ledge_search_mp(ratchet, &pos, &ratchet->rotation, &hit) == 0) {
                break;
            }
            vec_sub_ba(&ratchet->velocity, &hit.hang_pos, &ratchet->position);
            vec_set_length(&ratchet->velocity, &ratchet->velocity, hero_ledge_shimmy_frame_speeds[(s32)ratchet->anim_frame] * 0.5f);
            break;
        }
    }
    case 0x79: {
        f32 f20 = 0.0f;
        approach_float(&ratchet->ground_speed, f20, 0.0096f);
        ratchet->velocity.x = fast_cos(ratchet->pushback_yaw) * ratchet->ground_speed;
        ratchet->velocity.y = fast_sin(ratchet->pushback_yaw) * ratchet->ground_speed;
        if (0.0f < ratchet->ground_distance) {
            ratchet->velocity.z = ratchet->resolved_velocity.z - 0.010000001f;
        } else {
            ratchet->velocity.z = f20;
        }
        ratchet->move_yaw = angle_add(ratchet->pushback_yaw, 3.1415927f);
        hero_turn_towards_mp(ratchet, 0, 0.072000004f, 0.28800002f, 0.3385939f);
        break;
    }
    case 0x7A:
        qzero(&ratchet->velocity);
        ratchet->velocity.z = -0.020000001f;
        break;
    case 0x37:
        if (ratchet->body_moby->cur_seq == 0x33) {
            hero_turn_towards_mp(ratchet, 0, 0.19728f, 0.36f, 0.2443461f);
        } else {
            hero_turn_towards_mp(ratchet, 0, 1.44f, 0.14400001f, 0.4886922f);
        }
        break;
    case 0x62: case 0x63:
        qzero(&ratchet->velocity);
        break;
    }
    x = Dec_00648C20(ratchet->substate);
    if (old_substate != x) {
        ratchet->substate_frames = 0;
    }
    if (old_sequence != ratchet_moby->cur_seq) {
        ratchet->anim_frames_played = 0;
    }
}
/* localdecomp:end func_L39_00648C20 */
