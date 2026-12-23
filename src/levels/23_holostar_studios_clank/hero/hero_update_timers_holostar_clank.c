#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
/* localdecomp:start func_L23_004E1920 */
#include "vu0.h"

typedef int s128_004CD998 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x80];
    union { s128_004CD998 q; f32 f[4]; } u80;
    u8 pad90[0x40];
    s128_004CD998 qD0;
    s128_004CD998 qE0;
    s128_004CD998 qF0;
    u8 pad100[0x70];
    f32 f170;
    u8 pad174[0x10];
    f32 f184;
    u8 pad188[0x30];
    s32 state_timer;
    s32 w1BC;
    s32 w1C0;
    s32 w1C4;
    s32 w1C8;
    s32 w1CC;
    s16 h1D0;
    s16 h1D2;
    s32 w1D4;
    s32 w1D8;
    s16 h1DC;
    s16 h1DE;
    s16 h1E0;
    u8 pad1E2[0x2];
    s16 h1E4;
    s16 h1E6;
    s32 w1E8;
    s16 h1EC;
    s16 h1EE;
    s16 h1F0;
    s16 h1F2;
    s16 h1F4;
    s16 h1F6;
    s16 h1F8;
    s16 h1FA;
    s16 h1FC;
    s16 h1FE;
    s16 h200;
    s16 stuck_frames;
    s16 h204;
    s16 h206;
    s16 h208;
    s16 h20A;
    s16 h20C;
    s16 h20E;
    s16 h210;
    s16 h212;
    s16 h214;
    s16 h216;
    s16 h218;
    s16 h21A;
    s16 h21C;
    u8 pad21E[0x4];
    s16 h222;
    s16 h224;
    s16 h226;
    s16 h228;
    s16 h22A;
    s16 h22C;
    u8 pad22E[0x2];
    s32 bolt_mult_timer;
    s32 inferno_timer;
    s32 w238;
    u8 pad23C[0xB4];
    s128_004CD998 q2F0;
    u8 pad300[0x3C];
    f32 ground_clearance;
    u8 pad340[0x20];
    s32 w360;
    u8 pad364[0x4];
    s16 h368;
    u8 pad36A[0x4];
    s16 h36E;
    u8 pad370[0xEA0];
    s32 w1210;
    u8 pad1214[0x14];
    s32 item_in_hand;
    u8 pad122C[0x208];
    s16 lockon_strafing;
    u8 pad1436[0x27A];
    s32 w16B0;
    u8 pad16B4[0x32C];
    s32 w19E0;
    u8 pad19E4[0x65C];
    s128_004CD998 position_history[32];
    u8 pad2240[0xA0];
    s128_004CD998 q22E0;
    u8 pad22F0[0x2D0];
    void *body_moby;
    s32 state;
    u8 pad25C8[0x4];
    s32 state_type;
    u8 pad25D0[0x14];
    u8 b25E4;
    u8 pad25E5[0x1];
    u8 b25E6;
    u8 pad25E7[0x2];
    u8 b25E9;
    u8 pad25EA[0x4];
    u8 b25EE;
    u8 pad25EF[0x5];
    u8 b25F4;
    u8 pad25F5[0xFF];
    s32 history_index;
    s32 history_count;
    u8 pad26FC[0x128];
    f32 grab_radius;
    f32 grab_height;
    u8 pad282C[0x24];
    s32 health;
    u8 pad2854[0x10];
    f32 f2864;
    u8 pad2868[0x24];
    s16 guise_timer;
    u8 pad288E[0x3A];
    u8 bolt_mult_exp;
    u8 b28C9;
} S_004CD998;
extern S_004CD998 hero;
extern u8 *hero_pad;
extern s32 level_current;
extern s32 game_mode_current;
extern s32 frame_counter;
extern f32 giant_clank_size_scale;
extern f32 fight_fade_out_level_holostar;
extern f32 D_L23_001DEA58;
typedef struct {
    u8 pad0[0x40];
    u16 h40;
    u8 pad42[0x36];
    u16 h78;
} U_004CD998;
extern U_004CD998 player_bolts;
extern u8 camera_setting[];
extern u8 bolt_grabber_v2_owned[];
extern u8 *aim_search_mobys[];
typedef struct {
    s32 w0;
    u8 pad4[0x6C];
} T_004CD998;
extern T_004CD998 D_L23_002F5390[];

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
    u8 *target;
    s32 frames_left;
    s32 i;
    s32 sample_count;

    if (hero.b25EE == 0) {
        hero_update_tilt();
    }
    (hero.state_timer)++;
    (hero.w1BC)++;
    (hero.w1C0)++;
    (hero.w1C4)++;
    timer_tick_short(&hero.h1E0);
    timer_tick_short(&hero.h1DC);
    timer_tick_short(&hero.h1D2);
    timer_tick_short(&hero.h1E4);
    timer_tick_short(&hero.h1F8);
    timer_tick_short(&hero.h1FE);
    timer_tick(&hero.w1D4);
    timer_tick_short(&hero.h210);
    timer_tick_short(&hero.h1D0);
    timer_tick_short(&hero.h1F4);
    timer_tick_short(&hero.h1F6);
    timer_tick_short(&hero.h204);
    timer_tick_short(&hero.h206);
    timer_tick_short(&hero.h1F0);
    timer_tick_short(&hero.h1EC);
    timer_tick_short(&hero.h1EE);
    timer_tick_short(&hero.h208);
    timer_tick_short(&hero.h200);
    timer_tick_short(&hero.h20E);
    timer_tick_short(&hero.h20A);
    timer_tick_short(&hero.h214);
    timer_tick_short(&hero.h212);
    timer_tick_short(&hero.h1FC);
    timer_tick_short(&hero.h216);
    timer_tick_short(&hero.h1FA);
    timer_tick_short(&hero.h218);
    timer_tick_short(&hero.h1F2);
    timer_tick_short(&hero.h21A);
    timer_tick_short(&hero.h21C);
    timer_tick_short(&hero.h1DE);
    timer_tick_short(&hero.h1E6);
    timer_tick_short(&hero.h222);
    timer_tick_short(&hero.h224);
    timer_tick_short(&hero.h226);
    timer_tick_short(&hero.h22C);
    timer_tick(&hero.inferno_timer);
    timer_tick(&hero.w238);

    if (level_current == 2 || level_current == 4) {
        hero.h1FE = 8;
    }
    if (hero.health <= 0 && hero.inferno_timer >= 2) {
        hero.inferno_timer = 1;
    }
    if (hero.inferno_timer >= 2) {
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        hero.b25E6 = 1;
        hero.b28C9 = 1;
    }
    frames_left = hero.inferno_timer;
    if (frames_left == 250 || frames_left == 200 || frames_left == 150 || frames_left == 100 || frames_left == 50 || frames_left == 1) {
        class_sound_play(1, 0, hero.body_moby, 0x1F8);
        if (hero.inferno_timer == 1) {
            player_bolts.h40 = player_bolts.h78;
            hero_mesh_swap(0);
            hero.b28C9 = 0;
        }
    }
    if (game_mode_in_cutscene() != 0 && hero.inferno_timer != 0) {
        player_bolts.h40 = player_bolts.h78;
        hero_mesh_swap(0);
        hero.b28C9 = 0;
        hero.inferno_timer = 1;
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
    if (!(*(s32 *)(hero_pad + 0x1A0) & pad_button_for(4, 0))) {
        hero.h20C = 0;
    }
    if (hero.h21C != 0) {
        hero_queue_glow_draw();
    }
    if (hero.b25E9 != 0) {
        (hero.w1D8)++;
    } else {
        hero.w1D8 = 0;
    }
    if (camera_setting[0] != 0 && (hero.w1210 & 0x20)) {
        hero.w1210 |= 8;
    } else {
        hero.w1210 &= ~8;
    }
    if (hero.guise_timer != 0 && timer_tick_short(&hero.guise_timer) != 0
        && hero.health != 0 && game_mode_current == 0 && hero.h368 == 0) {
        if (hero.b25E4 == 3) {
            hero_leave_body(0);
            if (pad_pressed_within(0x80, 0xF, 0, 0) != 0) {
                hero.b25E6 = 1;
            }
        } else {
            hero_guise_spawn();
        }
    }
    if (*(s32 *)(hero_pad + 0x1D4) != 0) {
        hero.w1C8 = 0;
        (hero.w1CC)++;
    } else {
        (hero.w1C8)++;
        hero.w1CC = 0;
    }
    if (hero.b25F4 != 0 && hero.state_type == 0 && hero.w360 != 0
        && hero.f170 < 0.002f && hero.f184 < 0.002f) {
        hero.u80.q = hero.q22E0;
    }
    if (hero.lockon_strafing != 0) {
        hero.w1E8 = 0;
    } else if (hero.w16B0 == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0) {
        hero.w1E8 = 0;
    } else {
        (hero.w1E8)++;
    }
    if (game_mode_current == 0) {
        if (fight_fade_out_level_holostar > 0.0f) {
            (hero.h22A)++;
        } else {
            hero.h22A = 0;
        }
        if (hero.h22A > 100) {
            fight_fade_out_level_holostar = 0.0f;
            hero.h22A = 0;
        }
        if (D_L23_001DEA58 > 0.0f) {
            (hero.h228)++;
        } else {
            hero.h228 = 0;
        }
        if (hero.h228 > 100) {
            hero.h228 = 0;
            D_L23_001DEA58 = 0.0f;
        }
    }
    /* With the wrench (item 9) out: mobys within about 15 units take a hit that pushes them
       away, probably a shockwave. */
    if (hero.h224 != 0 && hero.item_in_hand == 9) {
        for (i = 0; (target = aim_search_mobys[i]) != 0; i++) {
            if (moby_is_class_500_to_540(target) != 0
                || (target != 0 && *(u8 **)(target + 0x24) != 0 && (*(u8 **)(target + 0x24))[0x46] == 0x16)) {
                if (*(s16 *)(target + 0xAA) != 0x1F8) {
                    if ((frame_counter & 7) == (((s32)target >> 8) & 7) || rand_below(4) == 0) {
                        if (vec_distance_squared(&hero.u80.q, target + 0x10) < 236.23689f) {
                            vec_sub_ab(&movement_sum, target + 0x10, &hero.u80.q);
                            vec_set_length(&movement_sum, &movement_sum, 1.7f);
                            damage_queue_add(target, hero.body_moby, 0x8000000, &hero.u80.q, &movement_sum, 1.0f);
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        timer_tick((s32 *)&D_L23_002F5390[i]);
    }
    hero.f2864 = 9999.0f;
    if (hero.state != 0x31 && hero.h36E != 0
        && hero_up_component(&hero.qF0) < -0.0001f) {
        if (hero.history_count == 0x20) {
            /* Sums the last 8 frames of movement; a near-zero average counts toward being stuck. */
            sample_count = 8;
            qzero(&movement_sum);
            for (i = 0; i < sample_count; i++) {
                s32 newer = (hero.history_index - i + 31) % 32;
                s32 older = (hero.history_index - i + 30) % 32;
                vec_sub_ab(&step, &hero.position_history[newer], &hero.position_history[older]);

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
    switch (hero.b25E4) {
    case 1:
        hero_point_local(&hero.qE0, 1, 0.0f, 0.0f, 0.4f);
        break;
    case 2:
        hero_point_local(&hero.qE0, 1, 0.0f, 0.0f, giant_clank_size_scale * 4.0f);
        break;
    default:
        hero_point_local(&hero.qE0, 1, 0.0f, 0.0f, 0.7f);
        break;
    }
    if ((frame_counter & 3) == 0) {
        switch (hero.b25E4) {
        case 1:
            hero.grab_radius = 2.125f;
            hero.grab_height = 1.25f;
            break;
        case 2:
            hero.grab_radius = 15.0f;
            hero.grab_height = 3.0f;
            break;
        default:
            if (bolt_grabber_v2_owned[0] != 0) {
                hero.grab_radius = 17.0f;
                hero.grab_height = 4.5f;
            } else {
                hero.grab_radius = 8.7f;
                hero.grab_height = 3.0f;
            }
            break;
        }
    }
    if (hero.w19E0 == 0) {
        if (hero.ground_clearance < 4.0f) {
            hero.qD0 = hero.q2F0;
            hero_raise_along_up(&hero.qD0, &hero.qD0, 0.5f);
        } else {
            hero.qD0 = hero.qE0;
        }
    }
    if (hero.u80.f[2] < 1.0f) {
        hero_death_done();
    }
}
/* localdecomp:end func_L23_004E1920 */
