#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_004CD998 */
#include "vu0.h"

typedef int s128_004CD998 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x80];
    union { s128_004CD998 q; f32 f[4]; } u80;
    u8 pad90[0x40];
    s128_004CD998 qD0;
    s128_004CD998 qE0;
    s128_004CD998 intended_velocity;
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
    s32 w230;
    s32 w234;
    s32 w238;
    u8 pad23C[0xB4];
    s128_004CD998 q2F0;
    u8 pad300[0x3C];
    f32 f33C;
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
    s16 h1434;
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
    f32 f2824;
    f32 f2828;
    u8 pad282C[0x24];
    s32 health;
    u8 pad2854[0x10];
    f32 f2864;
    u8 pad2868[0x24];
    s16 h288C;
    u8 pad288E[0x3A];
    u8 b28C8;
    u8 b28C9;
} S_004CD998;
extern S_004CD998 hero;
extern u8 *hero_pad;
extern s32 level_current;
extern s32 game_mode_current;
extern s32 frame_counter;
extern f32 D_L30_001DF0D0;
extern f32 vidcomic_leaping_boss_hit_flag;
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
extern T_004CD998 D_L30_002F2A90[];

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
void hero_restore_character(s32);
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

/* The hero's per-frame upkeep in the vid-comic levels (30 on): runs down his timers, ends timed
   effects (sooner when his health is gone), damages some mobys near him, detects that he is
   stuck while falling and ends that as a death, and refreshes a few points and values that
   depend on which body he has. */
void hero_timers_update_vidcomic(void) {
    vu0_v4 motion;
    vu0_v4 step;
    u8 *moby;
    s32 timer;
    s32 i;
    s32 sample_count;

    if (hero.b25E4 != 5 && hero.b25EE == 0) {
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
    timer_tick(&hero.w234);
    timer_tick(&hero.w238);

    if (level_current == 2 || level_current == 4) {
        hero.h1FE = 8;
    }
    if (hero.health <= 0 && hero.w234 >= 2) {
        hero.w234 = 1;
    }
    if (hero.w234 >= 2) {
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        hero.b25E6 = 1;
        hero.b28C9 = 1;
    }
    timer = hero.w234;
    if (timer == 250 || timer == 200 || timer == 150 || timer == 100 || timer == 50 || timer == 1) {
        class_sound_play(1, 0, hero.body_moby, 0x1F8);
        if (hero.w234 == 1) {
            player_bolts.h40 = player_bolts.h78;
            hero_mesh_swap(0);
            hero.b28C9 = 0;
        }
    }
    if (game_mode_in_cutscene() != 0 && hero.w234 != 0) {
        player_bolts.h40 = player_bolts.h78;
        hero_mesh_swap(0);
        hero.b28C9 = 0;
        hero.w234 = 1;
    }
    timer = hero.w230;
    if (timer == 250 || timer == 200 || timer == 150 || timer == 100 || timer == 50 || timer == 1) {
        if (challenge_mode_active() == 0) {
            class_sound_play(1, 0, hero.body_moby, 0x1F7);
        }
    }
    if (game_mode_current != 4) {
        timer_tick(&hero.w230);
    }
    if (hero.w230 == 0) {
        hero.b28C8 = 0;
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
    if (hero.h288C != 0 && timer_tick_short(&hero.h288C) != 0
        && hero.health != 0 && game_mode_current == 0 && hero.h368 == 0) {
        if (hero.b25E4 == 3) {
            hero_restore_character(0);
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
    if (hero.h1434 != 0) {
        hero.w1E8 = 0;
    } else if (hero.w16B0 == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0) {
        hero.w1E8 = 0;
    } else {
        (hero.w1E8)++;
    }
    if (game_mode_current == 0) {
        if (D_L30_001DF0D0 > 0.0f) {
            (hero.h22A)++;
        } else {
            hero.h22A = 0;
        }
        if (hero.h22A > 100) {
            D_L30_001DF0D0 = 0.0f;
            hero.h22A = 0;
        }
        if (vidcomic_leaping_boss_hit_flag > 0.0f) {
            (hero.h228)++;
        } else {
            hero.h228 = 0;
        }
        if (hero.h228 > 100) {
            hero.h228 = 0;
            vidcomic_leaping_boss_hit_flag = 0.0f;
        }
    }
    if (hero.h224 != 0 && hero.item_in_hand == 9) {
        /* Held item 9 is the wrench. Qualifying mobys within about 15 units get a damage entry,
           pushed away from the hero; they are checked on staggered frames. */
        for (i = 0; (moby = aim_search_mobys[i]) != 0; i++) {
            if (moby_is_class_500_to_540(moby) != 0
                || (moby != 0 && *(u8 **)(moby + 0x24) != 0 && (*(u8 **)(moby + 0x24))[0x46] == 0x16)) {
                if (*(s16 *)(moby + 0xAA) != 0x1F8) {
                    if ((frame_counter & 7) == (((s32)moby >> 8) & 7) || rand_below(4) == 0) {
                        if (vec_distance_squared(&hero.u80.q, moby + 0x10) < 236.23689f) {
                            vec_sub_ab(&motion, moby + 0x10, &hero.u80.q);
                            vec_set_length(&motion, &motion, 1.7f);
                            damage_queue_add(moby, hero.body_moby, 0x8000000, &hero.u80.q, &motion, 1.0f);
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        timer_tick((s32 *)&D_L30_002F2A90[i]);
    }
    hero.f2864 = 9999.0f;
    if (hero.state != 0x31 && hero.h36E != 0
        && hero_up_component(&hero.intended_velocity) < -0.0001f) {
        /* With a full history, average the last 8 steps: barely moving while the intended motion
           points down counts as stuck. */
        if (hero.history_count == 0x20) {
            sample_count = 8;
            qzero(&motion);
            for (i = 0; i < sample_count; i++) {
                s32 newer = (hero.history_index - i + 31) % 32;
                s32 older = (hero.history_index - i + 30) % 32;
                vec_sub_ab(&step, &hero.position_history[newer], &hero.position_history[older]);

                vec_add_ab(&motion, &motion, &step);
            }
            vec_scale(&motion, &motion, 1.0f / sample_count);
            if (vec_length(&motion) < 0.020000001f) {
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
    case 5:
        hero_point_local(&hero.qE0, 1, 0.0f, 0.0f, 0.7f);
        break;
    default:
        hero_point_local(&hero.qE0, 1, 0.0f, 0.0f, 0.7f);
        break;
    }
    if ((frame_counter & 3) == 0) {
        if (hero.b25E4 == 1) {
            hero.f2824 = 2.125f;
            hero.f2828 = 1.25f;
        } else if (bolt_grabber_v2_owned[0] != 0) {
            hero.f2824 = 17.0f;
            hero.f2828 = 4.5f;
        } else {
            hero.f2824 = 8.7f;
            hero.f2828 = 3.0f;
        }
    }
    if (hero.w19E0 == 0) {
        if (hero.f33C < 4.0f) {
            hero.qD0 = hero.q2F0;
            hero_raise_along_up(&hero.qD0, &hero.qD0, 0.5f);
        } else {
            hero.qD0 = hero.qE0;
        }
    }
    if (hero.state == 0xA1 && hero.state_timer >= 0x33) {
        hero_death_done();
    }
    if (hero.u80.f[2] < 1.0f) {
        hero_death_done();
    }
}
/* localdecomp:end func_L30_004CD998 */
