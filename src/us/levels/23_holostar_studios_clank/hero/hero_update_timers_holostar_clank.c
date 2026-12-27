#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/hero_types.h"
#include "structs/globals_gameplay.h"
/* localdecomp:start func_L23_004DDAA0 */
#include "vu0.h"


extern struct Hero hero_us;
extern struct Pad *hero_pad_us;
extern s32 level_current_us;
extern s32 game_mode_current_holostar_us;
extern s32 frame_counter_holostar;
extern f32 giant_clank_size_scale_us;
extern f32 fight_fade_out_level_holostar_us;
extern f32 D_L23_001DEAD8;
extern struct PlayerBolts player_bolts_us;
extern u8 camera_setting_us[];
extern u8 bolt_grabber_v2_owned_us[];
extern u8 *targetable_moby_list_holostar_us[];
extern HeroUpdateTimersView D_L23_002F5410[];

void hero_update_tilt_us(void);
s32 timer_tick_short_us(s16 *);
s32 timer_tick_us(s32 *);
s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
void class_sound_play(s32, s32, void *, s32);
void hero_mesh_swap(s32);
s32 game_mode_in_cutscene(void);
s32 challenge_mode_active(void);
void hud_bolts_show_us(s32);
s32 pad_button_for_us(s32, s32);
void hero_queue_glow_draw(void);
void hero_leave_body(s32);
s32 pad_pressed_within(s32, s32, s32, s32);
void hero_guise_spawn(void);
s32 moby_is_class_500_to_540_us(void *);
s32 rand_below_us(s32);
f32 vec_distance_squared(void *, void *);
void vec_set_length_us(void *, void *, f32);
void damage_queue_add(void *, void *, s32, void *, void *, f32);
f32 hero_up_component(void *);
void vec_scale_us(void *, void *, f32);
f32 vec_length_us(void *);
void hero_death_done_us(void);
void hero_push_off_point_us(void);
void hero_point_local_us(void *, s32, f32, f32, f32);
void hero_raise_along_up(void *, void *, f32);

/* The hero's per-frame upkeep: advances his frame counters, counts down his timers (Inferno Mode
   and the bolt multiplier among them, with warning beeps), and watches for a few conditions such
   as getting stuck or sinking out of the level. */
void hero_update_timers_holostar_clank_us(void) {
    vu0_v4 v;
    vu0_v4 d;
    struct Moby *m;
    s32 t;
    s32 i;
    s32 n;

    if (hero_us.tilt_disabled == 0) {
        hero_update_tilt_us();
    }
    (hero_us.state_timer)++;
    (hero_us.state_type_frames)++;
    (hero_us.substate_frames)++;
    (hero_us.anim_frames_played)++;
    timer_tick_short_us(&hero_us.land_lockout);
    timer_tick_short_us(&hero_us.invulnerable_frames);
    timer_tick_short_us(&hero_us.item_unlock_timer);
    timer_tick_short_us(&hero_us.thruster_wait);
    timer_tick_short_us(&hero_us.jump_lockout_timer);
    timer_tick_short_us(&hero_us.no_dive_timer);
    timer_tick_us(&(*(HeroUpdateTimersHolostarClankView *)&hero_us).wall_window);
    timer_tick_short_us(&hero_us.unk_210);
    timer_tick_short_us(&hero_us.no_grab_timer);
    timer_tick_short_us(&hero_us.unk_1F4);
    timer_tick_short_us(&hero_us.unk_1F6);
    timer_tick_short_us(&hero_us.zipline_lockout);
    timer_tick_short_us(&hero_us.grapple_lockout_timer);
    timer_tick_short_us(&hero_us.no_cap_timer);
    timer_tick_short_us(&hero_us.idle_anim_delay);
    timer_tick_short_us(&hero_us.walk_jump_window);
    timer_tick_short_us(&hero_us.fidget_cooldown);
    timer_tick_short_us(&hero_us.unk_200);
    timer_tick_short_us(&hero_us.unk_20E);
    timer_tick_short_us(&hero_us.timer);
    timer_tick_short_us(&hero_us.unk_214);
    timer_tick_short_us(&hero_us.unk_212);
    timer_tick_short_us(&hero_us.unk_1FC);
    timer_tick_short_us(&hero_us.unk_216);
    timer_tick_short_us(&hero_us.rumble_timer);
    timer_tick_short_us(&hero_us.unk_218);
    timer_tick_short_us(&hero_us.unk_1F2);
    timer_tick_short_us(&hero_us.unk_21A);
    timer_tick_short_us(&hero_us.unk_21C);
    timer_tick_short_us(&hero_us.unk_1DE);
    timer_tick_short_us(&hero_us.unk_1E6);
    timer_tick_short_us(&hero_us.unk_222);
    timer_tick_short_us(&hero_us.unk_224);
    timer_tick_short_us(&hero_us.unk_226);
    timer_tick_short_us(&hero_us.unk_22C);
    timer_tick_us(&hero_us.giant_clank);
    timer_tick_us(&hero_us.look_lockout);

    if (level_current_us == 2 || level_current_us == 4) {
        hero_us.no_dive_timer = 10;
    }
    if (hero_us.health <= 0 && hero_us.giant_clank >= 2) {
        hero_us.giant_clank = 1;
    }
    if (hero_us.giant_clank >= 2) {
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        hero_us.unk_25E6 = 1;
        hero_us.unk_28C9 = 1;
    }
    t = hero_us.giant_clank;
    if (t == 300 || t == 240 || t == 180 || t == 120 || t == 60 || t == 1) {
        class_sound_play(1, 0, hero_us.body_moby, 0x1F8);
        if (hero_us.giant_clank == 1) {
            player_bolts_us.worn_armor = player_bolts_us.kept_armor;
            hero_mesh_swap(0);
            hero_us.unk_28C9 = 0;
        }
    }
    if (game_mode_in_cutscene() != 0 && hero_us.giant_clank != 0) {
        player_bolts_us.worn_armor = player_bolts_us.kept_armor;
        hero_mesh_swap(0);
        hero_us.unk_28C9 = 0;
        hero_us.giant_clank = 1;
    }
    t = hero_us.bolt_mult_timer;
    if (t == 300 || t == 240 || t == 180 || t == 120 || t == 60 || t == 1) {
        if (challenge_mode_active() == 0) {
            class_sound_play(1, 0, hero_us.body_moby, 0x1F7);
        }
    }
    if (game_mode_current_holostar_us != 4) {
        timer_tick_us(&hero_us.bolt_mult_timer);
    }
    if (hero_us.bolt_mult_timer == 0) {
        hero_us.bolt_mult_exp = 0;
    } else {
        hud_bolts_show_us(0xB4);
    }
    if (!(hero_pad_us->held & pad_button_for_us(4, 0))) {
        hero_us.unk_20C = 0;
    }
    if (hero_us.unk_21C != 0) {
        hero_queue_glow_draw();
    }
    if (hero_us.firing != 0) {
        ((*(HeroUpdateTimersHolostarClankView *)&hero_us).counter)++;
    } else {
        (*(HeroUpdateTimersHolostarClankView *)&hero_us).counter = 0;
    }
    if (camera_setting_us[0] != 0 && (hero_us.item_slots[0].fire_button & 0x20)) {
        hero_us.item_slots[0].fire_button |= 8;
    } else {
        hero_us.item_slots[0].fire_button &= ~8;
    }
    if (hero_us.guise_timer != 0 && timer_tick_short_us(&hero_us.guise_timer) != 0
        && hero_us.health != 0 && game_mode_current_holostar_us == 0 && hero_us.gravity_boots_on == 0) {
        if (hero_us.body_kind == 3) {
            hero_leave_body(0);
            if (pad_pressed_within(0x80, 0x12, 0, 0) != 0) {
                hero_us.unk_25E6 = 1;
            }
        } else {
            hero_guise_spawn();
        }
    }
    if (hero_pad_us->hands_off_stick != 0) {
        hero_us.stick_held_frames = 0;
        (hero_us.stick_idle_frames)++;
    } else {
        (hero_us.stick_held_frames)++;
        hero_us.stick_idle_frames = 0;
    }
    if (hero_us.gravity_mode != 0 && hero_us.state_type == 0 && hero_us.ground_frames != 0
        && hero_us.speed_own_a < 0.0016666668f && hero_us.carried_distance < 0.0016666668f) {
        hero_us.pos = hero_us.saved_pos;
    }
    if (hero_us.lockon_strafing != 0) {
        hero_us.idle_time = 0;
    } else if (hero_us.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0) {
        hero_us.idle_time = 0;
    } else {
        (hero_us.idle_time)++;
    }
    if (game_mode_current_holostar_us == 0) {
        if (fight_fade_out_level_holostar_us > 0.0f) {
            (hero_us.unk_22A)++;
        } else {
            hero_us.unk_22A = 0;
        }
        if (hero_us.unk_22A > 120) {
            fight_fade_out_level_holostar_us = 0.0f;
            hero_us.unk_22A = 0;
        }
        if (D_L23_001DEAD8 > 0.0f) {
            (hero_us.unk_228)++;
        } else {
            hero_us.unk_228 = 0;
        }
        if (hero_us.unk_228 > 120) {
            hero_us.unk_228 = 0;
            D_L23_001DEAD8 = 0.0f;
        }
    }
    if (hero_us.unk_224 != 0 && hero_us.item_slots[0].item == 9) {
        for (i = 0; (m = targetable_moby_list_holostar_us[i]) != 0; i++) {
            if (moby_is_class_500_to_540_us(m) != 0
                || (m != 0 && m->pclass != 0 && m->pclass->kind == 0x16)) {
                if (m->oclass != 0x1F8) {
                    if ((frame_counter_holostar & 7) == (((s32)m >> 8) & 7) || rand_below_us(4) == 0) {
                        if (vec_distance_squared(&*(vu0_q *)&hero_us.pos, &m->position) < 236.23689f) {
                            vec_sub_ab(&v, &m->position, &*(vu0_q *)&hero_us.pos);
                            vec_set_length_us(&v, &v, 1.7f);
                            damage_queue_add(m, hero_us.body_moby, 0x8000000, &*(vu0_q *)&hero_us.pos, &v, 1.0f);
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        timer_tick_us((s32 *)&D_L23_002F5410[i]);
    }
    hero_us.unk_2864 = 9999.0f;
    if (hero_us.state != 0x31 && hero_us.air_frames != 0
        && hero_up_component(&*(vu0_q *)&hero_us.intended_vel) < -0.0001f) {
        if (hero_us.pos_history_count == 0x20) {
            n = 8;
            qzero(&v);
            for (i = 0; i < n; i++) {
                s32 a = (hero_us.pos_history_next - i + 31) % 32;
                s32 b = (hero_us.pos_history_next - i + 30) % 32;
                vec_sub_ab(&d, &(*(HeroUpdateTimersHolostarClankView *)&hero_us).unk_2040[a], &(*(HeroUpdateTimersHolostarClankView *)&hero_us).unk_2040[b]);

                vec_add_ab(&v, &v, &d);
            }
            vec_scale_us(&v, &v, 1.0f / n);
            if (vec_length_us(&v) < 0.016666668f) {
                (hero_us.stuck_frames)++;
            } else {
                hero_us.stuck_frames = 0;
            }
        }
    } else {
        hero_us.stuck_frames = 0;
    }
    if (hero_us.state == 0x7B || hero_us.state_type == 2 || hero_us.state_type == 4) {
        if (hero_us.stuck_frames > 240) {
            hero_death_done_us();
        }
    }
    hero_push_off_point_us();
    switch (hero_us.body_kind) {
    case 1:
        hero_point_local_us(&*(vu0_q *)&hero_us.pickup_point, 1, 0.0f, 0.0f, 0.4f);
        break;
    case 2:
        hero_point_local_us(&*(vu0_q *)&hero_us.pickup_point, 1, 0.0f, 0.0f, giant_clank_size_scale_us * 4.0f);
        break;
    default:
        hero_point_local_us(&*(vu0_q *)&hero_us.pickup_point, 1, 0.0f, 0.0f, 0.7f);
        break;
    }
    if ((frame_counter_holostar & 3) == 0) {
        switch (hero_us.body_kind) {
        case 1:
            hero_us.pickup_reach = 2.125f;
            hero_us.pickup_reach_up = 1.25f;
            break;
        case 2:
            hero_us.pickup_reach = 15.0f;
            hero_us.pickup_reach_up = 3.0f;
            break;
        default:
            if (bolt_grabber_v2_owned_us[0] != 0) {
                hero_us.pickup_reach = 17.0f;
                hero_us.pickup_reach_up = 4.5f;
            } else {
                hero_us.pickup_reach = 8.7f;
                hero_us.pickup_reach_up = 3.0f;
            }
            break;
        }
    }
    if (hero_us.vehicle_moby == 0) {
        if (hero_us.ground_clearance < 4.0f) {
            hero_us.body_center = hero_us.ground_point;
            hero_raise_along_up(&*(vu0_q *)&hero_us.body_center, &*(vu0_q *)&hero_us.body_center, 0.5f);
        } else {
            hero_us.body_center = hero_us.pickup_point;
        }
    }
    if (hero_us.pos.z < 1.0f) {
        hero_death_done_us();
    }
}
/* localdecomp:end func_L23_004DDAA0 */
