#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/shared_audio_records.h"


/* localdecomp:start func_L39_0064C7E0 */
extern u8 scramble_table[];
extern s32 coll_sphere_hit_mobys_mp[];

extern s32 hero_anim_passed_frame_mp(f32, struct MpHero *);
extern void hero_play_sound_mp(struct MpHero *, s32, s32);
extern void hero_stick_move_mp(f32, struct MpHero *, s32);
extern void hero_turn_towards_mp(f32, f32, f32, struct MpHero *, s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_held_item_mp(struct MpHero *);
extern void hero_set_velocity_mp(f32, struct MpHero *);
extern void hero_approach_speed_mp(f32, f32, struct MpHero *);
extern void hero_decay_momentum_mp(f32, struct MpHero *);
extern void func_L40_00509C28(f32, f32, struct MpHero *);
extern void hero_add_forward_mp(f32, struct MpHero *, void *, void *);
extern void hero_add_up_mp(f32, struct MpHero *, void *, void *);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern f32 hero_up_component_mp(struct MpHero *, void *);
extern void update_moby_transform_history(u8 *, s32);
extern void hero_point_local_mp(f32, f32, f32, struct MpHero *, void *, s32);
extern s32 ball_damage(f32, void *, s32, s32, s32);
extern void vec_scale(void *, void *, f32);
extern s32 moby_is_class_type_9_mp(s32);
extern void damage_queue_add(s32, s32, s32, void *, void *, f32);
extern void hero_vertical_velocity_mp(struct MpHero *);
extern void func_L40_004FF6B8(struct MpHero *);
extern void hero_state_move_mp(struct MpHero *);
extern void hero_joint_lean_mp(struct MpHero *);

/* Reads a value kept scrambled behind a byte (here the hero's state at +0x19E4): the byte
   selects eight entries of `scramble_table`, XORed with the byte's address. A zero byte means 0. */
static inline u32 dec_51E8E0(u8 *scrambled) {
    u32 value;
    if (*scrambled == 0) {
        value = 0;
    } else {
        u32 buf[2];
        u8 *b;
        s32 i;
        s32 n = *scrambled;
        s32 m = n + 1;
        s32 k = ((s32)scrambled - n) & 7;
        b = (u8 *)buf;
        for (i = 0; i < 40; i += 5) {
            *b++ = scramble_table[m + ((k + i) & 7) * 255];
        }
        buf[0] ^= (u32)scrambled;
        buf[1] ^= buf[0];
        value = buf[1];
    }
    return value;
}


/* State handler for the multiplayer hero's jump states: turns and moves him with the stick,
   applies the jump's forward step and height tracking, marks when he starts to fall, records the
   afterimage history for some states and, in state 0x10, damages what is in front of him. */
void mp_hero_state_jump(struct MpHero *ratchet) {
    if ((dec_51E8E0(&ratchet->state) ^ 0x1B) == 0 && ratchet->unk_2480 == 0 && ratchet->unk_568 == 3 && hero_anim_passed_frame_mp(10.0f, ratchet) != 0) {
        hero_play_sound_mp(ratchet, 4, 0);
    }
    if (ratchet->strafe_flag_wade2 != 0 && ratchet->on_ice_ground != 0) {
        ratchet->target_speed = ratchet->ground_speed;
    } else {
        if (ratchet->landed_frames != 0) {
            hero_stick_move_mp(0.14500001f, ratchet, 0);
        }
        hero_stick_move_mp(ratchet->jump_air_max, ratchet, 0);
    }
    if (ratchet->state_timer == ratchet->jump_push_frames) {
        ratchet->takeoff_pos = ratchet->position;
    }
    if (ratchet->landed_frames != 0 || (ratchet->state_timer < ratchet->jump_push_frames && (dec_51E8E0(&ratchet->state) ^ 0xB) != 0 && (dec_51E8E0(&ratchet->state) ^ 0x10) != 0 &&
                            (dec_51E8E0(&ratchet->state) ^ 0xC) != 0 && (dec_51E8E0(&ratchet->state) ^ 0x11) != 0 && (dec_51E8E0(&ratchet->state) ^ 0x1B) != 0)) {
        f32 saved_fb4;
        hero_turn_towards_mp(0.021600001f, 0.28800002f, 0.30019665f, ratchet, 0);
        saved_fb4 = ratchet->ground_speed;
        if (ratchet->landed_frames >= 2) {
            ratchet->ground_speed = saved_fb4 * 0.4f;
        }
        if ((ratchet->lockon_strafing != 0 || (ratchet->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, (s32)ratchet->pad) != 0 && hero_held_item_mp(ratchet) != 0xA)) &&
            (dec_51E8E0(&ratchet->state) ^ 0x10) != 0) {
            hero_set_velocity_mp(ratchet->lockon_strafe_heading, ratchet);
        } else {
            hero_set_velocity_mp(99999.0f, ratchet);
        }
        ratchet->ground_speed = saved_fb4;
        if (ratchet->landed_frames != 1) {
            hero_approach_speed_mp(ratchet->jump_air_accel, ratchet->jump_air_decel, ratchet);
        }
        if (ratchet->landed_frames != 0) {
            if (((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1D4 != 0 && ratchet->on_no_walk_moby != 0) {
                ratchet->ground_speed = 0.0f;
            }
            if (ratchet->landed_frames != 0) {
                hero_decay_momentum_mp(ratchet->jump_air_decel, ratchet);
            }
        }
        func_L40_00509C28(0.5f, 0.040000003f, ratchet);
        if ((dec_51E8E0(&ratchet->state) ^ 9) == 0) {
            s32 t = ratchet->state_timer;
            if (t < ratchet->jump_push_frames + 3) {
                hero_add_forward_mp((f32)t * 0.0064000003f, ratchet, &ratchet->velocity, &ratchet->velocity);
            }
        }
        if ((dec_51E8E0(&ratchet->state) ^ 0xA) == 0) {
            s32 t = ratchet->state_timer;
            if (t < 0x1C) {
                hero_add_forward_mp((f32)t * 0.021200001f, ratchet, &ratchet->velocity, &ratchet->velocity);
            }
        }
        if (ratchet->state_timer < 8 && ratchet->stick_mag > 0.2f) {
            Vec4f a;
            Vec4f b;
            *(vu0_q *)&a = *(vu0_q *)&ratchet->position;
            hero_add_up_mp(0.5f, ratchet, &a, &a);
            hero_add_forward_mp(0.95f, ratchet, &b, &a);
            if (coll_line(&a, &b, 4, (s32)ratchet->body_moby, 0) != 0) {
                ratchet->jump_blocked_ahead = 1;
            }
        }
    } else {
        hero_state_move_mp(ratchet);
    }
    if (ratchet->ground_z > ratchet->smoothed_ground_z) {
        ratchet->smoothed_ground_z = ratchet->smoothed_ground_z + 0.120000005f;
        if (ratchet->smoothed_ground_z > ratchet->ground_z) {
            ratchet->smoothed_ground_z = ratchet->ground_z;
        }
    }
    if (ratchet->position.z < ratchet->smoothed_ground_z) {
        ratchet->smoothed_ground_z = ratchet->position.z;
    }
    if (ratchet->jump_push_frames < ratchet->state_timer && hero_up_component_mp(ratchet, &ratchet->velocity) < 0.001f && (ratchet->velocity_keys_active == 0 || ratchet->state_timer > ratchet->velocity_keys_end_frame)) {
        if ((dec_51E8E0(&ratchet->state) ^ 0xE) != 0 || ratchet->state_timer >= 0xF) {
            ratchet->past_jump_apex = 1;
            if (ratchet->jump_apex_gravity != 0.0f) {
                ratchet->air_gravity = ratchet->jump_apex_gravity;
            }
        }
    }
    hero_joint_lean_mp(ratchet);
    if (ratchet->is_local == 0 || ratchet->look_cam_mode != 2) {
        if ((dec_51E8E0(&ratchet->state) ^ 0x10) == 0 || (dec_51E8E0(&ratchet->state) ^ 0xD) == 0) {
            update_moby_transform_history(ratchet->hero_trail, ratchet->state_timer < 0xB ? 0 : 2);
        }
    }
    if (ratchet->is_local == 0 || ratchet->look_cam_mode != 2) {
        if ((dec_51E8E0(&ratchet->state) ^ 0x83) == 0) {
            update_moby_transform_history(ratchet->hero_trail, ratchet->state_timer < 0xC ? 0 : 2);
        }
    }
    if ((dec_51E8E0(&ratchet->state) ^ 0x10) == 0 && ratchet->state_timer >= 8 && ratchet->anim_frame < 28.0f) {
        Vec4f a;
        Vec4f b;
        s32 hit_count;
        hero_point_local_mp(0.8f, 0.0f, 0.3f, ratchet, &a, 1);
        hit_count = ball_damage(0.9f, &a, 0, (s32)ratchet->body_moby, 0);
        if (hit_count != 0) {
            s32 i;
            vec_scale(&b, &ratchet->outside_push, 7.0f);
            for (i = 0; i < hit_count; i++) {
                if (moby_is_class_type_9_mp(coll_sphere_hit_mobys_mp[i]) != 0) {
                    damage_queue_add(coll_sphere_hit_mobys_mp[i], (s32)ratchet->body_moby, 0x10000, &ratchet->position, &b, 1.0f);
                }
            }
        }
    }
    hero_vertical_velocity_mp(ratchet);
    func_L40_004FF6B8(ratchet);
}
/* localdecomp:end func_L39_0064C7E0 */
