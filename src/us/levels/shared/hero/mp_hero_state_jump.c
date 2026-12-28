#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/shared_audio_records.h"

/* localdecomp:start func_L39_00649F38 */
extern u8 hero_value_decode_table_us[];
extern s32 coll_query_moby_list_us[];

extern s32 hero_anim_passed_frame_mp(f32, struct MpHero *);
extern void hero_play_sound_mp(struct MpHero *, s32, s32);
extern void hero_stick_move_mp(f32, struct MpHero *, s32);
extern void hero_turn_towards_mp_us(f32, f32, f32, struct MpHero *, s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_held_item_mp(struct MpHero *);
extern void hero_set_velocity_mp(f32, struct MpHero *);
extern void hero_approach_speed_mp(f32, f32, struct MpHero *);
extern void hero_decay_momentum_mp(f32, struct MpHero *);
extern void func_L31_004F0040_00649F38(f32, f32, struct MpHero *);
extern void hero_add_forward_mp(f32, struct MpHero *, void *, void *);
extern void hero_add_up_mp(f32, struct MpHero *, void *, void *);
extern s32 coll_line_us(void *, void *, s32, s32, s32);
extern f32 hero_up_component_mp(struct MpHero *, void *);
extern void update_moby_transform_history(u8 *, s32);
extern void hero_point_local_mp(f32, f32, f32, struct MpHero *, void *, s32);
extern s32 ball_damage_us(f32, void *, s32, s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern s32 moby_is_class_type_9_mp(s32);
extern void damage_queue_add(s32, s32, s32, void *, void *, f32);
extern void hero_vertical_velocity_mp_us(struct MpHero *);
extern void func_L30_004EC258_00649F38(struct MpHero *);
extern void hero_state_move_mp_us(struct MpHero *);
extern void hero_joint_lean_mp_us(struct MpHero *);

static inline u32 dec_51E8E0(u8 *p) {
    u32 x;
    if (*p == 0) {
        x = 0;
    } else {
        u32 buf[2];
        u8 *b;
        s32 i;
        s32 n = *p;
        s32 m = n + 1;
        s32 k = ((s32)p - n) & 7;
        b = (u8 *)buf;
        for (i = 0; i < 40; i += 5) {
            *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        buf[0] ^= (u32)p;
        buf[1] ^= buf[0];
        x = buf[1];
    }
    return x;
}


/* State handler for the multiplayer hero's jump states: turns and moves him with the stick,
   applies the jump's forward step and height tracking, marks when he starts to fall, records the
   afterimage history for some states and, in state 0x10, damages what is in front of him. */
void mp_hero_state_jump_us(struct MpHero *g) {
    if ((dec_51E8E0(&g->state) ^ 0x1B) == 0 && g->unk_2480 == 0 && g->unk_568 == 3 && hero_anim_passed_frame_mp(10.0f, g) != 0) {
        hero_play_sound_mp(g, 4, 0);
    }
    if (g->strafe_flag_wade2 != 0 && g->on_ice_ground != 0) {
        g->target_speed = g->ground_speed;
    } else {
        if (g->landed_frames != 0) {
            hero_stick_move_mp(0.120833337307f, g, 0);
        }
        hero_stick_move_mp(g->jump_air_max, g, 0);
    }
    if (g->state_timer == g->jump_push_frames) {
        g->takeoff_pos = g->position;
    }
    if (g->landed_frames != 0 || (g->state_timer < g->jump_push_frames && (dec_51E8E0(&g->state) ^ 0xB) != 0 && (dec_51E8E0(&g->state) ^ 0x10) != 0 &&
                            (dec_51E8E0(&g->state) ^ 0xC) != 0 && (dec_51E8E0(&g->state) ^ 0x11) != 0 && (dec_51E8E0(&g->state) ^ 0x1B) != 0)) {
        f32 save;
        hero_turn_towards_mp_us(0.0149999996647f, 0.20000000298f, DEG_TO_RAD(860.0f) * NTSC_FRAME_TIME, g, 0);
        save = g->ground_speed;
        if (g->landed_frames >= 2) {
            g->ground_speed = save * 0.4f;
        }
        if ((g->lockon_strafing != 0 || (g->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, (s32)g->pad) != 0 && hero_held_item_mp(g) != 0xA)) &&
            (dec_51E8E0(&g->state) ^ 0x10) != 0) {
            hero_set_velocity_mp(g->lockon_strafe_heading, g);
        } else {
            hero_set_velocity_mp(99999.0f, g);
        }
        g->ground_speed = save;
        if (g->landed_frames != 1) {
            hero_approach_speed_mp(g->jump_air_accel, g->jump_air_decel, g);
        }
        if (g->landed_frames != 0) {
            if (((struct MenuReadButtonsRepeatRecord *)g->pad)->unk_1D4 != 0 && g->on_no_walk_moby != 0) {
                g->ground_speed = 0.0f;
            }
            if (g->landed_frames != 0) {
                hero_decay_momentum_mp(g->jump_air_decel, g);
            }
        }
        func_L31_004F0040_00649F38(0.5f, 0.0333333350718f, g);
        if ((dec_51E8E0(&g->state) ^ 9) == 0) {
            s32 t = g->state_timer;
            if (t < g->jump_push_frames + 4) {
                hero_add_forward_mp((f32)t * 0.00444444455206f, g, &g->velocity, &g->velocity);
            }
        }
        if ((dec_51E8E0(&g->state) ^ 0xA) == 0) {
            s32 t = g->state_timer;
            if (t < 0x22) {
                hero_add_forward_mp((f32)t * 0.0147222224623f, g, &g->velocity, &g->velocity);
            }
        }
        if (g->state_timer < 10 && g->stick_mag > 0.2f) {
            Vec4f a;
            Vec4f b;
            *(vu0_q *)&a = *(vu0_q *)&g->position;
            hero_add_up_mp(0.5f, g, &a, &a);
            hero_add_forward_mp(0.95f, g, &b, &a);
            if (coll_line_us(&a, &b, 4, (s32)g->body_moby, 0) != 0) {
                g->jump_blocked_ahead = 1;
            }
        }
    } else {
        hero_state_move_mp_us(g);
    }
    if (g->ground_z > g->smoothed_ground_z) {
        g->smoothed_ground_z = g->smoothed_ground_z + 0.100000008941f;
        if (g->smoothed_ground_z > g->ground_z) {
            g->smoothed_ground_z = g->ground_z;
        }
    }
    if (g->position.z < g->smoothed_ground_z) {
        g->smoothed_ground_z = g->position.z;
    }
    if (g->jump_push_frames < g->state_timer && hero_up_component_mp(g, &g->velocity) < 0.001f && (g->velocity_keys_active == 0 || g->state_timer > g->velocity_keys_end_frame)) {
        if ((dec_51E8E0(&g->state) ^ 0xE) != 0 || g->state_timer >= 0x12) {
            g->past_jump_apex = 1;
            if (g->jump_apex_gravity != 0.0f) {
                g->air_gravity = g->jump_apex_gravity;
            }
        }
    }
    hero_joint_lean_mp_us(g);
    if (g->is_local == 0 || g->look_cam_mode != 2) {
        if ((dec_51E8E0(&g->state) ^ 0x10) == 0 || (dec_51E8E0(&g->state) ^ 0xD) == 0) {
            update_moby_transform_history(g->hero_trail, g->state_timer < 0xD ? 0 : 2);
        }
    }
    if (g->is_local == 0 || g->look_cam_mode != 2) {
        if ((dec_51E8E0(&g->state) ^ 0x83) == 0) {
            update_moby_transform_history(g->hero_trail, g->state_timer < 0xE ? 0 : 2);
        }
    }
    if ((dec_51E8E0(&g->state) ^ 0x10) == 0 && g->state_timer >= 9 && g->anim_frame < 28.0f) {
        Vec4f a;
        Vec4f b;
        s32 n;
        hero_point_local_mp(0.8f, 0.0f, 0.3f, g, &a, 1);
        n = ball_damage_us(0.9f, &a, 0, (s32)g->body_moby, 0);
        if (n != 0) {
            s32 i;
            vec_scale_us(&b, &g->outside_push, 7.0f);
            for (i = 0; i < n; i++) {
                if (moby_is_class_type_9_mp(coll_query_moby_list_us[i]) != 0) {
                    damage_queue_add(coll_query_moby_list_us[i], (s32)g->body_moby, 0x10000, &g->position, &b, 1.0f);
                }
            }
        }
    }
    hero_vertical_velocity_mp_us(g);
    func_L30_004EC258_00649F38(g);
}
/* localdecomp:end func_L39_00649F38 */
