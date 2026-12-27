#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/hero_types.h"
#include "structs/globals_gameplay.h"
/* localdecomp:start func_L23_004E1920 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x80];
    union { vu0_q q; f32 f[4]; } unk_80;
    u8 pad90[0x40];
    vu0_q unk_D0;
    vu0_q unk_E0;
    vu0_q unk_F0;
    u8 pad100[0x70];
    f32 unk_170;
    u8 pad174[0x10];
    f32 unk_184;
    u8 pad188[0x30];
    s32 state_timer;
    s32 unk_1BC;
    s32 unk_1C0;
    s32 unk_1C4;
    s32 unk_1C8;
    s32 unk_1CC;
    s16 unk_1D0;
    s16 unk_1D2;
    s32 unk_1D4;
    s32 counter;
    s16 unk_1DC;
    s16 unk_1DE;
    s16 unk_1E0;
    u8 pad1E2[0x2];
    s16 unk_1E4;
    s16 unk_1E6;
    s32 unk_1E8;
    s16 unk_1EC;
    s16 unk_1EE;
    s16 unk_1F0;
    s16 unk_1F2;
    s16 unk_1F4;
    s16 unk_1F6;
    s16 unk_1F8;
    s16 unk_1FA;
    s16 unk_1FC;
    s16 unk_1FE;
    s16 unk_200;
    s16 stuck_frames;
    s16 unk_204;
    s16 unk_206;
    s16 unk_208;
    s16 unk_20A;
    s16 unk_20C;
    s16 unk_20E;
    s16 unk_210;
    s16 unk_212;
    s16 unk_214;
    s16 unk_216;
    s16 unk_218;
    s16 unk_21A;
    s16 unk_21C;
    u8 pad21E[0x4];
    s16 unk_222;
    s16 unk_224;
    s16 unk_226;
    s16 unk_228;
    s16 unk_22A;
    s16 unk_22C;
    u8 pad22E[0x2];
    s32 bolt_mult_timer;
    s32 inferno_timer;
    s32 unk_238;
    u8 pad23C[0xB4];
    vu0_q unk_2F0;
    u8 pad300[0x3C];
    f32 ground_clearance;
    u8 pad340[0x20];
    s32 unk_360;
    u8 pad364[0x4];
    s16 unk_368;
    u8 pad36A[0x4];
    s16 unk_36E;
    u8 pad370[0xEA0];
    s32 unk_1210;
    u8 pad1214[0x14];
    s32 item_in_hand;
    u8 pad122C[0x208];
    s16 lockon_strafing;
    u8 pad1436[0x27A];
    s32 unk_16B0;
    u8 pad16B4[0x32C];
    s32 unk_19E0;
    u8 pad19E4[0x65C];
    vu0_q position_history[32];
    u8 pad2240[0xA0];
    vu0_q unk_22E0;
    u8 pad22F0[0x2D0];
    void *body_moby;
    s32 state;
    u8 pad25C8[0x4];
    s32 state_type;
    u8 pad25D0[0x14];
    u8 unk_25E4;
    u8 pad25E5[0x1];
    u8 unk_25E6;
    u8 pad25E7[0x2];
    u8 unk_25E9;
    u8 pad25EA[0x4];
    u8 unk_25EE;
    u8 pad25EF[0x5];
    u8 unk_25F4;
    u8 pad25F5[0xFF];
    s32 history_index;
    s32 history_count;
    u8 pad26FC[0x128];
    f32 grab_radius;
    f32 grab_height;
    u8 pad282C[0x24];
    s32 health;
    u8 pad2854[0x10];
    f32 unk_2864;
    u8 pad2868[0x24];
    s16 guise_timer;
    u8 pad288E[0x3A];
    u8 bolt_mult_exp;
    u8 unk_28C9;
} S_004CD998;
extern struct Hero hero;
extern struct Pad *hero_pad;
extern s32 level_current;
extern s32 game_mode_current;
extern s32 frame_counter;
extern f32 giant_clank_size_scale;
extern f32 fight_fade_out_level_holostar;
extern f32 D_L23_001DEA58;
extern struct PlayerBolts player_bolts;
extern u8 camera_setting[];
extern u8 bolt_grabber_v2_owned[];
extern u8 *aim_search_mobys[];
extern HeroUpdateTimersView D_L23_002F5390[];

void hero_update_tilt(void);
s32 timer_tick_short(s16 *);
s32 timer_tick(s32 *);
s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
void class_sound_play(s32, s32, void *, s32);
void hero_mesh_swap(s32);
s32 game_mode_in_cutscene(void);
s32 challenge_mode_active(void);
void hud_bolts_show(s32);
s32 pad_button_for(s32, s32);
void hero_queue_glow_draw(void);
void hero_leave_body(s32);
s32 pad_pressed_within(s32, s32, s32, s32);
void hero_guise_spawn(void);
s32 moby_is_class_500_to_540(void *);
s32 rand_below(s32);
f32 vec_distance_squared(void *, void *);
void vec_set_length(void *, void *, f32);
void damage_queue_add(void *, void *, s32, void *, void *, f32);
f32 hero_up_component(void *);
void vec_scale(void *, void *, f32);
f32 vec_length(void *);
void hero_death_done(void);
void hero_push_off_point(void);
void hero_point_local(void *, s32, f32, f32, f32);
void hero_raise_along_up(void *, void *, f32);

/* The hero's per-frame upkeep: advances his frame counters, counts down his timers (Inferno Mode
   and the bolt multiplier among them, with warning beeps), and watches for a few conditions such
   as getting stuck or sinking out of the level. */
void hero_update_timers_holostar_clank(void) {
    vu0_v4 movement_sum;
    vu0_v4 step;
    struct Moby *target;
    s32 frames_left;
    s32 i;
    s32 sample_count;

    if (hero.tilt_disabled == 0) {
        hero_update_tilt();
    }
    (hero.state_timer)++;
    (hero.state_type_frames)++;
    (hero.substate_frames)++;
    (hero.anim_frames_played)++;
    timer_tick_short(&hero.land_lockout);
    timer_tick_short(&hero.invulnerable_frames);
    timer_tick_short(&hero.item_unlock_timer);
    timer_tick_short(&hero.thruster_wait);
    timer_tick_short(&hero.jump_lockout_timer);
    timer_tick_short(&hero.no_dive_timer);
    timer_tick(&(*(S_004CD998 *)&hero).unk_1D4);
    timer_tick_short(&hero.unk_210);
    timer_tick_short(&hero.no_grab_timer);
    timer_tick_short(&hero.unk_1F4);
    timer_tick_short(&hero.unk_1F6);
    timer_tick_short(&hero.zipline_lockout);
    timer_tick_short(&hero.grapple_lockout_timer);
    timer_tick_short(&hero.no_cap_timer);
    timer_tick_short(&hero.idle_anim_delay);
    timer_tick_short(&hero.walk_jump_window);
    timer_tick_short(&hero.fidget_cooldown);
    timer_tick_short(&hero.unk_200);
    timer_tick_short(&hero.unk_20E);
    timer_tick_short(&hero.unk_20A);
    timer_tick_short(&hero.unk_214);
    timer_tick_short(&hero.unk_212);
    timer_tick_short(&hero.unk_1FC);
    timer_tick_short(&hero.unk_216);
    timer_tick_short(&hero.rumble_timer);
    timer_tick_short(&hero.unk_218);
    timer_tick_short(&hero.unk_1F2);
    timer_tick_short(&hero.unk_21A);
    timer_tick_short(&hero.unk_21C);
    timer_tick_short(&hero.unk_1DE);
    timer_tick_short(&hero.unk_1E6);
    timer_tick_short(&hero.unk_222);
    timer_tick_short(&hero.unk_224);
    timer_tick_short(&hero.unk_226);
    timer_tick_short(&hero.unk_22C);
    timer_tick(&hero.giant_clank);
    timer_tick(&hero.look_lockout);

    if (level_current == 2 || level_current == 4) {
        hero.no_dive_timer = 8;
    }
    if (hero.health <= 0 && hero.giant_clank >= 2) {
        hero.giant_clank = 1;
    }
    if (hero.giant_clank >= 2) {
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        hero.unk_25E6 = 1;
        hero.unk_28C9 = 1;
    }
    frames_left = hero.giant_clank;
    if (frames_left == 250 || frames_left == 200 || frames_left == 150 || frames_left == 100 || frames_left == 50 || frames_left == 1) {
        class_sound_play(1, 0, hero.body_moby, 0x1F8);
        if (hero.giant_clank == 1) {
            player_bolts.worn_armor = player_bolts.kept_armor;
            hero_mesh_swap(0);
            hero.unk_28C9 = 0;
        }
    }
    if (game_mode_in_cutscene() != 0 && hero.giant_clank != 0) {
        player_bolts.worn_armor = player_bolts.kept_armor;
        hero_mesh_swap(0);
        hero.unk_28C9 = 0;
        hero.giant_clank = 1;
    }
    frames_left = hero.bolt_mult_timer;
    if (frames_left == 250 || frames_left == 200 || frames_left == 150 || frames_left == 100 || frames_left == 50 || frames_left == 1) {
        if (challenge_mode_active() == 0) {
            class_sound_play(1, 0, hero.body_moby, 0x1F7);
        }
    }
    if (game_mode_current != 4) {
        timer_tick(&hero.bolt_mult_timer);
    }
    if (hero.bolt_mult_timer == 0) {
        hero.bolt_mult_exp = 0;
    } else {
        hud_bolts_show(0x96);
    }
    if (!(hero_pad->held & pad_button_for(4, 0))) {
        hero.unk_20C = 0;
    }
    if (hero.unk_21C != 0) {
        hero_queue_glow_draw();
    }
    if (hero.firing != 0) {
        ((*(S_004CD998 *)&hero).counter)++;
    } else {
        (*(S_004CD998 *)&hero).counter = 0;
    }
    if (camera_setting[0] != 0 && (hero.item_slots[0].fire_button & 0x20)) {
        hero.item_slots[0].fire_button |= 8;
    } else {
        hero.item_slots[0].fire_button &= ~8;
    }
    if (hero.guise_timer != 0 && timer_tick_short(&hero.guise_timer) != 0
        && hero.health != 0 && game_mode_current == 0 && hero.gravity_boots_on == 0) {
        if (hero.body_kind == 3) {
            hero_leave_body(0);
            if (pad_pressed_within(0x80, 0xF, 0, 0) != 0) {
                hero.unk_25E6 = 1;
            }
        } else {
            hero_guise_spawn();
        }
    }
    if (hero_pad->hands_off_stick != 0) {
        hero.stick_held_frames = 0;
        (hero.stick_idle_frames)++;
    } else {
        (hero.stick_held_frames)++;
        hero.stick_idle_frames = 0;
    }
    if (hero.gravity_mode != 0 && hero.state_type == 0 && hero.ground_frames != 0
        && hero.speed_own_a < 0.002f && hero.carried_distance < 0.002f) {
        hero.pos = hero.saved_pos;
    }
    if (hero.lockon_strafing != 0) {
        hero.idle_time = 0;
    } else if (hero.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0) {
        hero.idle_time = 0;
    } else {
        (hero.idle_time)++;
    }
    if (game_mode_current == 0) {
        if (fight_fade_out_level_holostar > 0.0f) {
            (hero.unk_22A)++;
        } else {
            hero.unk_22A = 0;
        }
        if (hero.unk_22A > 100) {
            fight_fade_out_level_holostar = 0.0f;
            hero.unk_22A = 0;
        }
        if (D_L23_001DEA58 > 0.0f) {
            (hero.unk_228)++;
        } else {
            hero.unk_228 = 0;
        }
        if (hero.unk_228 > 100) {
            hero.unk_228 = 0;
            D_L23_001DEA58 = 0.0f;
        }
    }
    /* With the wrench (item 9) out: mobys within about 15 units take a hit that pushes them
       away, probably a shockwave. */
    if (hero.unk_224 != 0 && hero.item_slots[0].item == 9) {
        for (i = 0; (target = aim_search_mobys[i]) != 0; i++) {
            if (moby_is_class_500_to_540(target) != 0
                || (target != 0 && target->pclass != 0 && target->pclass->kind == 0x16)) {
                if (target->oclass != 0x1F8) {
                    if ((frame_counter & 7) == (((s32)target >> 8) & 7) || rand_below(4) == 0) {
                        if (vec_distance_squared(&*(vu0_q *)&hero.pos, &target->position) < 236.23689f) {
                            vec_sub_ab(&movement_sum, &target->position, &*(vu0_q *)&hero.pos);
                            vec_set_length(&movement_sum, &movement_sum, 1.7f);
                            damage_queue_add(target, hero.body_moby, 0x8000000, &*(vu0_q *)&hero.pos, &movement_sum, 1.0f);
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        timer_tick((s32 *)&D_L23_002F5390[i]);
    }
    hero.unk_2864 = 9999.0f;
    if (hero.state != 0x31 && hero.air_frames != 0
        && hero_up_component(&*(vu0_q *)&hero.intended_vel) < -0.0001f) {
        if (hero.pos_history_count == 0x20) {
            /* Sums the last 8 frames of movement; a near-zero average counts toward being stuck. */
            sample_count = 8;
            qzero(&movement_sum);
            for (i = 0; i < sample_count; i++) {
                s32 newer = (hero.pos_history_next - i + 31) % 32;
                s32 older = (hero.pos_history_next - i + 30) % 32;
                vec_sub_ab(&step, &(*(S_004CD998 *)&hero).position_history[newer], &(*(S_004CD998 *)&hero).position_history[older]);

                vec_add_ab(&movement_sum, &movement_sum, &step);
            }
            vec_scale(&movement_sum, &movement_sum, 1.0f / sample_count);
            if (vec_length(&movement_sum) < 0.020000001f) {
                (hero.stuck_frames)++;
            } else {
                hero.stuck_frames = 0;
            }
        }
    } else {
        hero.stuck_frames = 0;
    }
    if (hero.state == 0x7B || hero.state_type == 2 || hero.state_type == 4) {
        if (hero.stuck_frames > 200) {
            hero_death_done();
        }
    }
    hero_push_off_point();
    switch (hero.body_kind) {
    case 1:
        hero_point_local(&*(vu0_q *)&hero.pickup_point, 1, 0.0f, 0.0f, 0.4f);
        break;
    case 2:
        hero_point_local(&*(vu0_q *)&hero.pickup_point, 1, 0.0f, 0.0f, giant_clank_size_scale * 4.0f);
        break;
    default:
        hero_point_local(&*(vu0_q *)&hero.pickup_point, 1, 0.0f, 0.0f, 0.7f);
        break;
    }
    if ((frame_counter & 3) == 0) {
        switch (hero.body_kind) {
        case 1:
            hero.pickup_reach = 2.125f;
            hero.pickup_reach_up = 1.25f;
            break;
        case 2:
            hero.pickup_reach = 15.0f;
            hero.pickup_reach_up = 3.0f;
            break;
        default:
            if (bolt_grabber_v2_owned[0] != 0) {
                hero.pickup_reach = 17.0f;
                hero.pickup_reach_up = 4.5f;
            } else {
                hero.pickup_reach = 8.7f;
                hero.pickup_reach_up = 3.0f;
            }
            break;
        }
    }
    if (hero.vehicle_moby == 0) {
        if (hero.ground_clearance < 4.0f) {
            hero.body_center = hero.ground_point;
            hero_raise_along_up(&*(vu0_q *)&hero.body_center, &*(vu0_q *)&hero.body_center, 0.5f);
        } else {
            hero.body_center = hero.pickup_point;
        }
    }
    if (hero.pos.z < 1.0f) {
        hero_death_done();
    }
}
/* localdecomp:end func_L23_004E1920 */
