#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/levels_records.h"
#include "structs/mp_hero.h"
#include "structs/moby.h"
#include "structs/globals_movie.h"
#include "structs/hero_types.h"
#include "structs/hero.h"

/* localdecomp:start func_L39_006463A8 */
#include "vu0.h"


extern u8 hero_value_decode_table_us[];
extern u8 hero_value_spare_handle_us[];
extern u32 mp_menu_frame_count_us;
extern struct MpPlayerSettings mp_player_settings_us;
extern u8 *coll_query_moby_list_us[];
__asm__(".extern D_L39_00242AB0, 16");
extern vu0_v4 zero_vector_mp_us __attribute__((section(".sdata")));
extern const f32 hero_gait_speeds_mp_us[][4] __attribute__((section(".sdata")));
extern f32 hero_ledge_shimmy_frame_speeds_us[] __attribute__((section(".sdata")));
extern struct HeroAttackRow hero_attack_table_l39_us[];

static inline u32 Dec_00648C20(u8 *q) {
    HeroUpdateStateHeroValueDecodeBuffer buf;
    u8 *d;
    s32 n;
    s32 k;
    s32 m;
    s32 i;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)q;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

static inline s32 DecEq_00648C20(u8 *q, u32 v) {
    return Dec_00648C20(q) == v;
}

static inline s32 DecGt_00648C20(u8 *q, s32 v) {
    return (s32)Dec_00648C20(q) > v;
}

static inline void Prep_00648C20(u8 *q) {
    s32 t;
    if (*q == 0) {
        *q = ++hero_value_decode_table_us[0];
    } else {
        t = *q;
        *q = hero_value_spare_handle_us[0];
        hero_value_spare_handle_us[0] = t;
    }
}

static inline void Set16_00648C20(u8 *q, s16 v) {
    u8 *hk = q;
    HeroUpdateStateHeroValueDecodeBuffer buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_00648C20(q);
    buf.h[2] = v;
    key = ((u32 *)hero_value_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 510];
    k = ((u32)q - *q) & 7;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    buf.w[0] = (u32)q ^ key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value_decode_table_us[m + ((k + i) & 7) * 255] = *d++;
    }
}

static inline void Set32_00648C20(u8 *q, u32 v) {
    u8 *hk = q;
    HeroUpdateStateHeroValueDecodeBuffer buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_00648C20(q);
    key = ((u32 *)hero_value_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 510];
    k = ((u32)q - *q) & 7;
    buf.w[0] = (u32)q ^ key;
    buf.w[1] = v;
    buf.w[1] ^= key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table_us[m + ((k + i) & 7) * 255] = *d++;
    }
}

extern s32 rumble_start_id(s32, s32);
extern s32 ball_damage_us(void *, s32, f32, void *, void *);
extern void vec_scale_us(f32 *, f32 *, f32);
extern f32 vec3_dot_us(void *, void *);
extern void vec3_cross_us(void *, void *, void *);
extern f32 vec_length_xy_us(f32 *);
extern void vec_set_length_us(void *, void *, f32);
extern void func_L01_0040C1F8(void *, void *, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern void damage_queue_add(u8 *, u8 *, s32, void *, void *, f32);
extern f32 approach_float_us(f32 *, f32, f32);
extern f32 game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_sub_directed(s32, f32, f32);
extern void StepAngleTowardTarget(void *, s32, f32, f32);
extern f32 angle_spring(f32 *, f32, f32 *, f32, f32, f32, s32);
extern s32 moby_is_class_type_9_mp(u8 *);
extern void vec_clamp_length_us(f32 *, f32);
extern void class_sound_play_mp(s32, s32, s32, s32);
extern s32 hero_ledge_search_mp_us(struct MpHero *, vu0_v4 *, void *, HeroLedgeGrabMp *);
extern void hero_decay_momentum_mp(struct MpHero *, f32);
extern void hero_steer_velocity_mp_us(struct MpHero *, f32);
extern void hero_state_move_mp_us(struct MpHero *);
extern void hero_auto_aim_mp(struct MpHero *, f32, f32, f32);
extern void hero_wall_collide_mp_us(struct MpHero *, s32);
extern void hero_set_flat_length_mp(void *, void *, void *, f32);
extern void hero_set_up_component_mp(void *, void *, void *, f32);
extern f32 hero_flat_length_mp(struct MpHero *, void *);
extern f32 hero_up_component_mp(struct MpHero *, void *);
extern void hero_apply_gravity_mp(struct MpHero *, void *, void *, f32);
extern s32 hero_anim_passed_frame_mp(struct MpHero *, f32);
extern void hero_smooth_stick_mp(struct MpHero *, void *, void *, f32);
extern void hero_stick_move_mp(struct MpHero *, s32, f32);
extern void hero_stick_move_scaled_mp_us(struct MpHero *);
extern void hero_rotate_mp(struct MpHero *, f32, f32, f32);
extern void hero_turn_towards_mp_us(struct MpHero *, s32, f32, f32, f32);
extern void hero_approach_speed_mp(struct MpHero *, f32, f32);
extern void hero_set_velocity_mp(struct MpHero *, f32);
extern void hero_slide_off_steep_mp_us(struct MpHero *);
extern void hero_rotate_about_center_mp(struct MpHero *, f32, f32, f32);
extern f32 hero_local_heading_mp(struct MpHero *, void *, s32);
extern void hero_joint_lean_mp_us(struct MpHero *);
extern void hero_root_spring_set_gains_mp(struct MpHero *, f32, f32);
extern void hero_chest_spring_set_gains_mp(struct MpHero *, f32, f32);
extern void hero_neck_spring_set_gains_mp(struct MpHero *, f32, f32);
extern void func_L31_004F0040_006463A8(struct MpHero *, f32, f32);
extern void hero_place_mp_us(void *, void *, void *, s32, s32, s32, s32);
extern void hero_stop_at_ledge_mp(struct MpHero *, f32, f32, f32);
extern void hero_loop_sound_mp(struct MpHero *, s32, s32, s32);
extern void hero_throw_item_mp_us(struct MpHero *);
extern void hero_teleport_particles_mp_us(void *, void *);
extern void hero_state_stand_mp_us(struct MpHero *);
extern void hero_state_walk_mp_us(struct MpHero *);
extern void mp_hero_state_jump_us(struct MpHero *);
extern void hero_state_swing_mp_us(struct MpHero *);
extern void hero_state_jump_attack_mp_us(struct MpHero *);
extern void hero_state_attack_mp_us(struct MpHero *);
extern void hero_state_float_mp_us(struct MpHero *);

/*
 * Multiplayer hero state update: switches on the hero state and runs its movement, directly or
 * through the state's handler. Afterwards it restarts the timers when the value or the moby's
 * animation changed.
 */
void hero_update_state_mp_us(void *arg) {
    struct MpHero *o = arg;
    struct CameraVehicleRecord *q;
    u32 a;
    u32 qb;
    u32 x;
    u8 ok;

    q = (struct CameraVehicleRecord *)o->body_moby;
    a = Dec_00648C20(o->substate);
    qb = q->sequence;
    switch (Dec_00648C20(&o->state)) {
    case 0x90: {
        x = Dec_00648C20(o->prev_state);
        if ((x ^ 0x7E) == 0) {
            hero_state_float_mp_us(o);
            break;
        }
        Set16_00648C20(o->unk_313, 2);
        x = Dec_00648C20(o->prev_state);
        if ((x ^ 0x76) == 0) {
            ((HeroUpdateStateHeroVtable *)o->vtable)->unk_30(o);
            break;
        }
        x = Dec_00648C20(o->prev_state);
        if ((x ^ 0x7A) == 0) {
            ((HeroUpdateStateHeroVtable *)o->vtable)->unk_30(o);
            break;
        }
    }
    case 0: case 1: case 3: case 4: case 0x1C: case 0x1D: case 0x1E: case 0x39:
    case 0x6F: case 0x71: case 0x7F:
        hero_state_stand_mp_us(o);
        break;
    case 0x7E:
        hero_state_float_mp_us(o);
        break;
    case 2: case 0x72:
        hero_state_walk_mp_us(o);
        break;
    case 7: case 9: case 0xA: case 0xB: case 0xC: case 0xD: case 0xE: case 0xF:
    case 0x10: case 0x11: case 0x12: case 0x1B: case 0x38: case 0x68: case 0x70: case 0x83:
        mp_hero_state_jump_us(o);
        break;
    case 0x13:
        hero_state_attack_mp_us(o);
        break;
    case 0x22:
        if (mp_player_settings_us.time[o->player_index] != 0
            || ((ok = DecEq_00648C20(&o->state, 1) || DecEq_00648C20(&o->state, 0x1D) || o->unk_24FE != 0 || o->unk_2500 != 0)
                && (o->can_look != 0 || o->is_local == 0))) {
            o->move_dir = o->look_cam_matrix;
            o->move_yaw = o->look_cam_yaw;
        } else if (o->lockon_strafing != 0) {
            o->move_dir = o->forward_23C0;
            o->move_yaw = o->look_angles.z;
        }
        hero_turn_towards_mp_us(o, 0, 0.037f, 0.13f, DEG_TO_RAD(700.0f) * NTSC_FRAME_TIME);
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
            hero_loop_sound_mp(o, 4, (s32)o->body_moby, 0xD);
            rumble_start_id(0x16, (s32)o->pad);
            hero_stick_move_mp(o, 0, 1.0f);
            o->target_speed = 0.19166668f;
            hero_smooth_stick_mp(o, &vloc, o->unk_1580, 0.17f);
            f21 = o->stick_mag * (DEG_TO_RAD(70.0f) * NTSC_FRAME_TIME) * vloc.x;
            if (o->state_timer < 0x3c) {
                o->target_speed = 0.5f;
            }
            lim = 0x32;
            if (o->state_timer < lim) {
                f21 = f21 * ((f32)o->state_timer / (f32)lim);
            }
            if (0.2f < o->stick_mag) {
                hero_rotate_mp(o, 0.0f, 0.0f, f21);
            }
            hero_approach_speed_mp(o, 0.027777778f, 0.004166667f);
            hero_set_velocity_mp(o, 99999.0f);
            game_spring(&o->position.z, (f32 *)o->unk_1590, o->ground_z + 0.17f, 0.04f, 0.3f, 0.125f);
            vec_scale_us((f32 *)&vloc2, &o->outside_push.x, 3.0f);
            vec_add_ab(&vloc2, &vloc2, &o->body_center);
            n = ball_damage_us(&vloc2, 0, 0.57f, (void *)o->body_moby, 0);
            if (n != 0) {
                vu0_v4 vloc3;
                vec_scale_us((f32 *)&vloc3, &o->outside_push.x, 7.0f);
                for (i = 0; i < n; i++) {
                    if (moby_is_class_type_9_mp(coll_query_moby_list_us[i]) != 0
                        || ((struct Moby *)coll_query_moby_list_us[i])->oclass == 0x1080
                        || ((struct Moby *)coll_query_moby_list_us[i])->oclass == 0x10AA
                        || ((struct Moby *)coll_query_moby_list_us[i])->oclass == 0x10AD
                        || ((struct Moby *)coll_query_moby_list_us[i])->oclass == 0x10AE) {
                        damage_queue_add(coll_query_moby_list_us[i], (u8 *)o->body_moby, 0x10000, &o->position, &vloc3, 1.0f);
                    }
                }
            }
            if (o->look_cam_mode == 1) {
                o->timer_35C = 2;
            }
            hero_root_spring_set_gains_mp(o, 0.017f, 0.3f);
            hero_chest_spring_set_gains_mp(o, 0.025f, 0.3f);
            hero_neck_spring_set_gains_mp(o, 0.03f, 0.27f);
            roll = f21 * 27.0f;
            if (1.7f < roll) {
                roll = 1.7f;
            } else if (roll < -1.7f) {
                roll = -1.7f;
            }
            o->lean = -roll;
            o->unk_9D8 = roll * 0.5f;
            o->yaw = roll * 0.5f;
            break;
        }
    }
    case 0x78:
        o->move_yaw = o->move_yaw2;
        o->target_speed = 0.09166667f;
        hero_steer_velocity_mp_us(o, 0.0069444445f);
        hero_apply_gravity_mp(o, &o->velocity, &o->vertical_velocity, 0.005f);
        break;
    case 6: case 0x2C: {
        f32 fa;
        x = Dec_00648C20(&o->state);
        if ((x ^ 0x2C) == 0) {
            vu0_v4 vloc;
            {
                fa = 0.0f;
                if (4.0f < o->ground_distance) {
                    fa = DEG_TO_RAD(25.0f);
                }
                vloc = o->rotation;
                angle_spring(&vloc.y, fa, &o->direction_C0.y, 0.02f, 0.3f, DEG_TO_RAD(150.0f) * NTSC_FRAME_TIME, 0);
                angle_spring(&vloc.x, 0.0f, &o->direction_C0.x, 0.02f, 0.3f, DEG_TO_RAD(150.0f) * NTSC_FRAME_TIME, 0);
                hero_rotate_about_center_mp(o, o->direction_C0.x, o->direction_C0.y, 0.0f);
                if (1.0f < o->ground_distance) {
                    Set32_00648C20(o->substate, 1);
                }
            }
        }
        hero_stick_move_scaled_mp_us(o);
        if (o->timer_320 == 0) {
            hero_state_move_mp_us(o);
        }
        hero_joint_lean_mp_us(o);
        func_L31_004F0040_006463A8(o, 0.7f, 0.0f);
        hero_apply_gravity_mp(o, &o->velocity, &o->velocity, o->gravity_15C0);
        if (hero_up_component_mp(o, &o->velocity) < -0.8333334f) {
            hero_set_up_component_mp(o, &o->velocity, &o->velocity, -0.8333334f);
        }
        break;
    }
    case 0x76:
        x = Dec_00648C20(o->substate);
        if ((x ^ 8) != 0) {
            u8 *v;
            f32 fa;
            fa = (DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME_SQUARED);
            o->tilt_disabled = 1;
            approach_float_us(&o->unk_15C8, o->unk_15D0, fa);
            v = &o->velocity;
            approach_float_us(&o->unk_15CC, o->unk_15D4, fa);
            hero_rotate_about_center_mp(o, o->unk_15C8, o->unk_15CC, 0.0f);
            func_L01_0040C1F8(v, v, vec_length_xy_us((f32 *)v) * 0.9f);
            hero_apply_gravity_mp(o, v, v, o->gravity_15C0);
            if (hero_up_component_mp(o, v) < -0.8333334f) {
                hero_set_up_component_mp(o, v, v, -0.8333334f);
            }
        }
        break;
    case 0x16: {
        f32 f20;
        f32 d;
        f20 = hero_flat_length_mp(o, &o->velocity);
        d = 0.0011111111f;
        if (o->air_frames == 0 && o->state_timer >= 11) {
            d = 0.0027777778f;
        }
        f20 -= d;
        if (f20 < 0.0f) {
            f20 = 0.0f;
        }
        if (o->on_magnet_ground != 0) {
            hero_stop_at_ledge_mp(o, 3.7f, 0.0f, 0.35f);
        }
        hero_set_flat_length_mp(o, &o->velocity, &o->velocity, f20);
        hero_apply_gravity_mp(o, &o->velocity, &o->velocity, 0.004f);
        break;
    }
    case 0x8E:
        qzero(&o->velocity);
        break;
    case 0x64: {
        vu0_v4 vloc;
        vu0_v4 vloc2;
        f32 f20;
        s32 n;
        s32 i;
        {
            vec_sub_ab(&vloc, &o->target_pose, &o->position);
            o->move_yaw = fast_atan2_us(vloc.x, vloc.y);
            f20 = vec_length_xy_us((f32 *)&vloc);
            if (0.2f < f20) {
                o->stick_mag = 1.0f;
                o->move_yaw = fast_atan2_us(vloc.x, vloc.y);
                o->target_speed = f20;
                o->target_speed = (f20 < hero_gait_speeds_mp_us[0][2] ? hero_gait_speeds_mp_us[0][1] : hero_gait_speeds_mp_us[1][1]) * NTSC_FRAME_TIME;
            } else {
                o->stick_mag = 1.0f;
                o->move_yaw = o->target_pose.w;
                *(s32 *)&o->target_speed = 0;
            }
            hero_turn_towards_mp_us(o, 0, 0.03f, 0.3f, DEG_TO_RAD(7.5f));
            hero_joint_lean_mp_us(o);
            hero_approach_speed_mp(o, 0.010277778f, 0.008333334f);
            hero_set_velocity_mp(o, 99999.0f);
            hero_wall_collide_mp_us(o, 0);
            if (o->air_frames != 0) {
                hero_apply_gravity_mp(o, &o->velocity, &o->outside_push, 0.0069444445f);
                hero_slide_off_steep_mp_us(o);
            } else {
                hero_apply_gravity_mp(o, &o->velocity, &o->velocity, 0.015000001f);
            }
            vloc2 = o->body_center;
            n = ball_damage_us(&vloc2, 0, o->radius + 0.2f, (void *)o->body_moby, 0);
            for (i = 0; i < n; i++) {
                struct Moby *p = coll_query_moby_list_us[i];
                if (p != 0 && p->oclass == 0xCB) {
                    damage_queue_add(p, (u8 *)o->body_moby, 0x10000, &o->body_center, &zero_vector_mp_us, 100.0f);
                }
            }
            break;
        }
    }
    case 0x65: {
        vu0_v4 vloc;
        u8 *v;
        {
            vec_sub_ab(&vloc, &o->target_pose, &o->position);
            if (vec3_dot_us(&vloc, &o->momentum) < 0.0f) {
                qzero(&o->momentum);
            }
            v = &o->velocity;
            qzero(v);
            hero_decay_momentum_mp(o, 0.0075000003f);
            hero_wall_collide_mp_us(o, 0);
            if (o->air_frames != 0) {
                hero_apply_gravity_mp(o, v, &o->outside_push, 0.0069444445f);
                hero_slide_off_steep_mp_us(o);
            } else {
                hero_apply_gravity_mp(o, v, v, 0.015000001f);
            }
            break;
        }
    }
    case 0x66: {
        vu0_v4 vloc;
        vu0_v4 vloc2;
        s32 i;
        {
            qzero(&o->velocity);
            if (o->unk_13D4 == 0) {
                break;
            }
            if (o->unk_13D8 > 0) {
                if (o->state_timer == 1) {
                    hero_teleport_particles_mp_us(o, &o->body_moby->position);
                    class_sound_play_mp(0, 0, (s32)o->body_moby, 0x10C3);
                }
                approach_float_us(&o->unk_F0.x, 0.0f, 0.13333334f);
                approach_float_us(&o->unk_F0.y, 0.0f, 0.13333334f);
                approach_float_us(&o->unk_F0.z, 2.0f, 0.13333334f);
                o->unk_2488 = 1;
                o->unk_13D8 = o->unk_13D8 - 1;
            }
            if (o->unk_13D4 == 0) {
                break;
            }
            if (o->unk_13D8 != 0) {
                break;
            }
            o->unk_F0.x = -0.26666668f;
            o->unk_F0.y = -0.26666668f;
            vec_sub_ba(&vloc, &o->target_pose, &o->body_moby->position);
            vloc.z = 0.0f;
            vec_set_length_us(&vloc2, &vloc, 0.3f);
            vec_add_ab(&vloc, &vloc, (u8 *)o->unk_13DC + 0x10);
            vloc.z = vloc.z + 0.2f;
            if (ball_damage_us(&vloc, 1, 0.5f, o->unk_13DC, 0) != 0) {
                for (i = 0; i < 8; i++) {
                    vec_add_ab(&vloc, &vloc, &vloc2);
                    if (ball_damage_us(&vloc, 1, 0.5f, o->unk_13DC, 0) == 0) {
                        break;
                    }
                }
            }
            o->unk_13D4 = 0;
            hero_place_mp_us(o, &vloc, (u8 *)o->unk_13DC + 0xF0, 0, 1, 1, 0);
            hero_teleport_particles_mp_us(o, &vloc);
            class_sound_play_mp(1, 0, (s32)o->body_moby, 0x10C3);
            Set16_00648C20(o->unk_311, 0x5A);
            break;
        }
    }
    case 0x2B:
        hero_state_swing_mp_us(o);
        break;
    case 0x14:
        hero_state_jump_attack_mp_us(o);
        break;
    case 0x15: case 0x85: {
        s32 hit;
        u32 z;
        s32 flag;
        f32 f20;
        f32 f1;
        *(s32 *)&o->target_speed = 0;
        if (o->anim_changing != 0
            || o->anim_frame < (f32)hero_attack_table_l39_us[o->attack_record].end) {
            o->unk_469 = 2;
        }
        hit = 0;
        if ((DecEq_00648C20(o->prev_state, 1) && DecGt_00648C20(o->prev_state_timer, 0x14)) || o->unk_24FE != 0) {
            hit = 1;
        }
        if (hit == 0) {
            if (o->heading_locked != 0 || o->melee_target != 0) {
                flag = 0;
                if (o->gravity_mode != 0) {
                    f20 = hero_local_heading_mp(o, &o->attack_dir, 0);
                    f1 = hero_local_heading_mp(o, &o->attack_dir, 1);
                } else {
                    f20 = angle_sub_us(o->attack_target_yaw, o->rotation.z);
                    f1 = angle_sub_directed(1, o->attack_target_yaw, o->rotation.z);
                }
                if (f1 < DEG_TO_RAD(250.0f)) {
                    flag = 1;
                }
                if (0.0f < f20) {
                    o->anim_speed = 1.0f / (f1 + 1.0f);
                }
                o->move_yaw = o->attack_target_yaw;
                o->move_dir = o->attack_dir;
                if (flag != 0) {
                    hero_turn_towards_mp_us(o, 1, 0.057f, 0.2f, DEG_TO_RAD(970.0f) * NTSC_FRAME_TIME);
                } else {
                    hero_turn_towards_mp_us(o, 0, 0.057f, 0.2f, DEG_TO_RAD(970.0f) * NTSC_FRAME_TIME);
                }
            } else {
                s32 g = 1;
                z = Dec_00648C20(&o->state);
                if ((z ^ 0x85) == 0 && o->state_timer >= 12) {
                    g = 0;
                } else if (o->anim_changing == 0 && 6.0f < o->anim_frame) {
                    g = 0;
                }
                if (g != 0) {
                    z = Dec_00648C20(&o->state);
                    if ((z ^ 0x15) == 0) {
                        hero_auto_aim_mp(o, 14.0f, DEG_TO_RAD(30.0f), DEG_TO_RAD(45.0f));
                    }
                }
            }
        }
        if ((o->anim_changing == 0 || o->unk_24FE != 0) && o->body_moby->cur_seq == 0x1A) {
            f32 fz = 33.0f;
            if (o->unk_24FE != 0) {
                fz = 32.0f;
            }
            if (hero_anim_passed_frame_mp(o, fz) != 0) {
                z = Dec_00648C20(&o->state);
                if ((z ^ 0x15) == 0) {
                    hero_throw_item_mp_us(o);
                }
            }
        }
        hero_approach_speed_mp(o, 0.010277778f, 0.007777778f);
        hero_set_velocity_mp(o, 99999.0f);
        if (o->air_frames != 0) {
            hero_apply_gravity_mp(o, &o->velocity, &o->vertical_velocity, 0.0069444445f);
        } else {
            hero_apply_gravity_mp(o, &o->velocity, &o->velocity, 0.015000001f);
        }
        break;
    }
    case 0x17: case 0x18:
        vec_sub_ba(&o->move_dir, &o->ledge_lip, &o->ledge_hang);
        o->move_yaw = fast_atan2_us(o->move_dir.x, o->move_dir.y);
        hero_turn_towards_mp_us(o, 0, 0.04f, 0.2f, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        if (o->gravity_mode != 2) {
            StepAngleTowardTarget(&o->rotation.y, 0, 0.0f, DEG_TO_RAD(4.5f));
        }
        vec_sub_ab(&o->velocity, &o->ledge_hang, &o->position);
        vec_clamp_length_us(&o->velocity.x, 0.06666667f);
        approach_float_us(&o->ledge_smoothed_z, o->position.z, 0.050000004f);
        break;
    case 0x19: case 0x1A: {
        vu0_v4 side;
        vu0_v4 pos;
        vu0_v4 dir;
        HeroLedgeGrabMp hit;
        {
            vec_sub_ba(&o->move_dir, &o->ledge_lip, &o->ledge_hang);
            o->move_yaw = fast_atan2_us(o->move_dir.x, o->move_dir.y);
            hero_turn_towards_mp_us(o, 0, 0.02f, 0.2f, DEG_TO_RAD(4.5f));
            vec_sub_ab(&dir, &o->ledge_lip, &o->ledge_hang);
            qzero(&o->velocity);
            x = Dec_00648C20(&o->state);
            if ((x ^ 0x19) == 0) {
                vec3_cross_us(&side, &o->gravity_dir, &dir);
            } else {
                vec3_cross_us(&side, &dir, &o->gravity_dir);
            }
            vec_set_length_us(&side, &side, 0.2f);
            vec_add_ba(&pos, &o->position, &side);
            if (hero_ledge_search_mp_us(o, &o->position, &o->rotation, 0) == 0) {
                break;
            }
            if (hero_ledge_search_mp_us(o, &pos, &o->rotation, &hit) == 0) {
                break;
            }
            vec_sub_ba(&o->velocity, &hit.hang_pos, &o->position);
            vec_set_length_us(&o->velocity, &o->velocity, hero_ledge_shimmy_frame_speeds_us[(s32)o->anim_frame] * 0.5f);
            break;
        }
    }
    case 0x79: {
        f32 f20 = 0.0f;
        approach_float_us(&o->ground_speed, f20, 0.006666667f);
        o->velocity.x = fast_cos_us(o->pushback_yaw) * o->ground_speed;
        o->velocity.y = fast_sin_us(o->pushback_yaw) * o->ground_speed;
        if (0.0f < o->ground_distance) {
            o->velocity.z = o->resolved_velocity.z - 0.0069444445f;
        } else {
            o->velocity.z = f20;
        }
        o->move_yaw = angle_add_us(o->pushback_yaw, 3.1415927f);
        hero_turn_towards_mp_us(o, 0, 0.05f, 0.2f, DEG_TO_RAD(970.0f) * NTSC_FRAME_TIME);
        break;
    }
    case 0x7A:
        qzero(&o->velocity);
        o->velocity.z = -NTSC_FRAME_TIME;
        break;
    case 0x37:
        if (o->body_moby->cur_seq == 0x33) {
            hero_turn_towards_mp_us(o, 0, 0.137f, 0.25f, DEG_TO_RAD(700.0f) * NTSC_FRAME_TIME);
        } else {
            hero_turn_towards_mp_us(o, 0, 1.0f, 0.1f, DEG_TO_RAD(1400.0f) * NTSC_FRAME_TIME);
        }
        break;
    case 0x62: case 0x63:
        qzero(&o->velocity);
        break;
    }
    x = Dec_00648C20(o->substate);
    if (a != x) {
        o->substate_frames = 0;
    }
    if (qb != q->sequence) {
        o->anim_frames_played = 0;
    }
}
/* localdecomp:end func_L39_006463A8 */
