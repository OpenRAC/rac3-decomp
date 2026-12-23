#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_08.h"
#include "names/levels/level_30.h"
#include "names/levels/qualified.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001df950.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e1090.h"
#include "names/levels/single/d_l01_001e1098.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_002f6460.h"
#include "names/levels/single/d_l30_001dbba8.h"
#include "names/levels/single/d_l30_001dbcc0.h"
#include "names/levels/single/d_l30_001dbcc8.h"
#include "names/variants/levels/shared/hero/hero_probe_wall_and_drop.h"

typedef struct {
    u8 pad0[152];
    float f98;
    u8 pad1[400 - 156];
    u8 sub190[16];
    float f1A0;
    u8 pad2[5172 - 420];
    s16 h1434;
    u8 pad3;
    u8 b1437;
    u8 pad4[5808 - 5176];
    s32 mode;
    u8 pad5[9716 - 5812];
    u8 b25F4;
} HeroStrafeView;
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec_4FB8C8;
typedef union {
    s128 q;
    Vec_4FB8C8 v;
} Q_4FB8C8;
typedef struct {
    u8 pad0[28];
    s32 cuboid;
    f32 range;
} SwingNodePvars;
typedef struct {
    u8 pad0[16];
    s128 pos;
    u8 pad32[17];
    u8 b49;
    u8 pad50[2];
    u16 h52;
    u8 pad54[50];
    SwingNodePvars *pv;
} SwingNodeMoby;
typedef struct {
    u8 pad0[128];
    s128 v128;
    u8 pad144[8];
    f32 f152;
    u8 pad156[374];
    s16 h530;
    u8 pad532[2108];
    SwingNodeMoby *target;
    u8 pad2644[4];
    f32 node_score;
    u8 pad2652[2];
    s16 node_found;
    u8 pad2656[7012];
    s32 state;
} HeroSwingNodeView;
typedef struct {
    u8 p0[16];
    s128 pos;
    u8 p20[17];
    u8 b49;
    u8 p50;
    u16 h52;
    u8 p54[116];
    s16 h170;
} SwingTargetMoby;
typedef struct {
    u8 p0[128];
    s128 v128;
    u8 p90[8];
    float f152;
    u8 p9C[1360];
    float f1516;
    u8 p5F0[1184];
    SwingTargetMoby *target;
    s32 found;
    u8 pA98[6964];
    s32 state_type;
} HeroSwingTargetView;
typedef struct {
    u8 p0[9540];
    s32 state;
} HeroPositionView;
typedef struct {
    u8 pad0[0x1B8];
    s32 state_timer;
    u8 pad1BC[0x23D4 - 0x1BC];
    s32 history_states[16];
    s32 history_types[16];
    s32 history_lengths[16];
    s32 history_count;
    u8 pad2498[0x25C4 - 0x2498];
    s32 state;
    s32 x25C8;
    s32 state_type;
    s32 prev_state;
    s32 prev_state_type;
    s32 prev_state_length;
    s32 earlier_state;
    s32 earlier_state_type;
} HeroStateHistoryView;
typedef struct {
    u8 pad0[440];
    s32 state_timer;
    u8 pad1[9172 - 444];
    s32 history_states[32];
    s32 history_lengths[16];
    s32 count;
} HeroStateAgeView;
typedef struct {
    u8 p0[0x1A0];
    s32 w1A0;
} S_00502368;
typedef struct {
    u8 p0[0x1434];
    s16 h1434;
    u8 p1436[0x16B0 - 0x1436];
    s32 w16B0;
    u8 p16B4[0x2838 - 0x16B4];
    f32 f2838;
} G_00502368;

typedef struct {
    u8 pad0[0x284];
    f32 radius;
    u8 pad288[0x298 - 0x288];
    f32 wall_distance;
    u8 pad29C[4];
    f32 wall_slope;
    u8 first_flag;
    u8 wall_is_moby;
    u8 pad2A6[2];
    f32 drop_depth;
    f32 clearance;
    s32 drop_ahead;
    u8 pad2B4[0x360 - 0x2B4];
    s32 enabled;
    u8 pad364[0x25C0 - 0x364];
    s32 body_moby;
    u8 pad25C4[0x25EE - 0x25C4];
    u8 gate;
} HeroWallDropView;
typedef struct {
    u8 pad0[0x18];
    s32 hit_moby;
    u8 pad1C[4];
    f32 hit_position[4];
    u8 pad30[0x10];
    f32 hit_normal[4];
} CollLineResult;

/* localdecomp:start func_L01_004FE668 */
extern HeroWallDropView hero_short;
extern CollLineResult coll_result;
extern s32 frame_counter;

extern void hero_move_step(void);
extern s32 hero_wall_probe(f32 *, f32, f32);
extern f32 vec_length_xy(f32 *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance(void *, void *);
extern s32 moby_is_class_500_to_540(s32);
extern void hero_point_local(f32 *, f32, f32, f32, s32);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern s32 coll_sphere_push(f32 *, s32, s32, f32);

/* Probes the surroundings ahead of the hero. Every third frame it looks for a wall at 0.7 height
   within 4 units and records its distance, slope and whether it is a moby; every fifth frame it
   looks for a drop ahead (more than 3 units, or no ground) with room to reach over the edge, and
   records the depth. */
void hero_probe_wall_and_drop(void)
{
    f32 ray_top[4], ray_bottom[4], probe[4];
    if (hero_short.gate != 0) return;
    hero_move_step();
    if (frame_counter % 3 == 0) {
        hero_short.wall_distance = 4.0f;
        hero_short.first_flag = 0;
        hero_short.wall_is_moby = 0;
        if (hero_wall_probe(&hero_short.wall_distance, 0.7f, 4.0f)) {
            hero_short.wall_slope = fast_atan2(coll_result.hit_normal[2], vec_length_xy(coll_result.hit_normal));
            if (coll_result.hit_moby) {
                hero_short.wall_is_moby = 1;
                if (moby_is_class_500_to_540(coll_result.hit_moby)) hero_short.first_flag = 1;
            }
        }
    }
    if (frame_counter % 5 == 0) {
        s32 hit;
        f32 distance, forward_offset;
        hero_short.drop_ahead = 0;
        hero_short.drop_depth = 0.0f;
        if (hero_short.enabled == 0) return;
        hero_point_local(ray_top, 1.1f, 0.0f, 1.0f, 1);
        hero_point_local(ray_bottom, 1.1f, 0.0f, -20.0f, 1);
        if (ray_bottom[2] < 0.5f) ray_bottom[2] = 0.5f;
        distance = 20.0f;
        hit = coll_line(ray_top, ray_bottom, 2, hero_short.body_moby, 0);
        if (hit) distance = vec_distance(ray_top, coll_result.hit_position);
        if (!hit || 3.0f < distance) {
            forward_offset = -0.4f;
            do {
                hero_point_local(probe, forward_offset + 1.1f, 0.0f, 0.0f, 1);
                if (!coll_sphere_push(probe, 2, 0, hero_short.radius)) {
                    hero_short.drop_ahead = 1;
                    if (!hit) hero_short.drop_depth = 20.0f;
                    else hero_short.drop_depth = distance;
                    hero_short.clearance = hero_short.radius + forward_offset;
                    if (hero_short.clearance < 0.0f) hero_short.clearance = 0.0f;
                    return;
                }
                forward_offset += 0.1f;
            } while (forward_offset < 0.5f);
        }
    }
}
/* localdecomp:end func_L01_004FE668 */

/* localdecomp:start func_L01_004FE920 */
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
    s32 w2850;
    u8 pad2854[0x10];
    f32 f2864;
    u8 pad2868[0x24];
    s16 h288C;
    u8 pad288E[0x3A];
    u8 b28C8;
    u8 b28C9;
} S_004CD998;
extern S_004CD998 hero_004FE920;
extern u8 *hero_pad_004FE920;
extern s32 level_current;
extern s32 game_mode_current;
extern s32 frame_counter;
extern f32 screen_fade_level;
extern f32 D_L01_001DF958;
typedef struct {
    u8 pad0[0x40];
    u16 h40;
    u8 pad42[0x36];
    u16 h78;
} U_004CD998;
extern U_004CD998 player_bolts;
extern u8 camera_setting[];
extern u8 bolt_grabber_v2_owned[];
extern u8 *target_mobys[];
typedef struct {
    s32 w0;
    u8 pad4[0x6C];
} T_004CD998;
extern T_004CD998 D_L01_002F4390[];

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
s32 rand_below(s32);
f32 vec_distance_squared(void *, void *);
void vec_set_length(void *, void *, f32);
void damage_queue_add(void *, void *, s32, void *, void *, f32);
f32 hero_up_component(void *);
void vec_scale(void *, void *, f32);
f32 vec_length(void *);
void hero_death_done(void);
void hero_push_off_point(void);
void hero_raise_along_up(void *, void *, f32);

/* The hero's per-frame upkeep: runs down his many timers, ends timed effects (sooner when his
   health is gone), damages some mobys near him, detects that he is stuck while falling and ends
   that as a death, and refreshes a few points and values that depend on which body he has. */
void hero_timers_update(void) {
    vu0_v4 motion;
    vu0_v4 step;
    u8 *moby;
    s32 timer;
    s32 i;
    s32 sample_count;

    if (hero_004FE920.b25EE == 0) {
        hero_update_tilt();
    }
    (hero_004FE920.state_timer)++;
    (hero_004FE920.w1BC)++;
    (hero_004FE920.w1C0)++;
    (hero_004FE920.w1C4)++;
    timer_tick_short(&hero_004FE920.h1E0);
    timer_tick_short(&hero_004FE920.h1DC);
    timer_tick_short(&hero_004FE920.h1D2);
    timer_tick_short(&hero_004FE920.h1E4);
    timer_tick_short(&hero_004FE920.h1F8);
    timer_tick_short(&hero_004FE920.h1FE);
    timer_tick(&hero_004FE920.w1D4);
    timer_tick_short(&hero_004FE920.h210);
    timer_tick_short(&hero_004FE920.h1D0);
    timer_tick_short(&hero_004FE920.h1F4);
    timer_tick_short(&hero_004FE920.h1F6);
    timer_tick_short(&hero_004FE920.h204);
    timer_tick_short(&hero_004FE920.h206);
    timer_tick_short(&hero_004FE920.h1F0);
    timer_tick_short(&hero_004FE920.h1EC);
    timer_tick_short(&hero_004FE920.h1EE);
    timer_tick_short(&hero_004FE920.h208);
    timer_tick_short(&hero_004FE920.h200);
    timer_tick_short(&hero_004FE920.h20E);
    timer_tick_short(&hero_004FE920.h20A);
    timer_tick_short(&hero_004FE920.h214);
    timer_tick_short(&hero_004FE920.h212);
    timer_tick_short(&hero_004FE920.h1FC);
    timer_tick_short(&hero_004FE920.h216);
    timer_tick_short(&hero_004FE920.h1FA);
    timer_tick_short(&hero_004FE920.h218);
    timer_tick_short(&hero_004FE920.h1F2);
    timer_tick_short(&hero_004FE920.h21A);
    timer_tick_short(&hero_004FE920.h21C);
    timer_tick_short(&hero_004FE920.h1DE);
    timer_tick_short(&hero_004FE920.h1E6);
    timer_tick_short(&hero_004FE920.h222);
    timer_tick_short(&hero_004FE920.h224);
    timer_tick_short(&hero_004FE920.h226);
    timer_tick_short(&hero_004FE920.h22C);
    timer_tick(&hero_004FE920.w234);
    timer_tick(&hero_004FE920.w238);

    if (level_current == 2 || level_current == 4) {
        hero_004FE920.h1FE = 8;
    }
    if (hero_004FE920.w2850 <= 0 && hero_004FE920.w234 >= 2) {
        hero_004FE920.w234 = 1;
    }
    if (hero_004FE920.w234 >= 2) {
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        hero_004FE920.b25E6 = 1;
        hero_004FE920.b28C9 = 1;
    }
    timer = hero_004FE920.w234;
    if (timer == 250 || timer == 200 || timer == 150 || timer == 100 || timer == 50 || timer == 1) {
        class_sound_play(1, 0, hero_004FE920.body_moby, 0x1F8);
        if (hero_004FE920.w234 == 1) {
            player_bolts.h40 = player_bolts.h78;
            hero_mesh_swap(0);
            hero_004FE920.b28C9 = 0;
        }
    }
    if (game_mode_in_cutscene() != 0 && hero_004FE920.w234 != 0) {
        player_bolts.h40 = player_bolts.h78;
        hero_mesh_swap(0);
        hero_004FE920.b28C9 = 0;
        hero_004FE920.w234 = 1;
    }
    timer = hero_004FE920.w230;
    if (timer == 250 || timer == 200 || timer == 150 || timer == 100 || timer == 50 || timer == 1) {
        if (challenge_mode_active() == 0) {
            class_sound_play(1, 0, hero_004FE920.body_moby, 0x1F7);
        }
    }
    if (game_mode_current != 4) {
        timer_tick(&hero_004FE920.w230);
    }
    if (hero_004FE920.w230 == 0) {
        hero_004FE920.b28C8 = 0;
    } else {
        hud_bolts_show(0x96);
    }
    if (!(*(s32 *)(hero_pad_004FE920 + 0x1A0) & pad_button_for(4, 0))) {
        hero_004FE920.h20C = 0;
    }
    if (hero_004FE920.h21C != 0) {
        hero_queue_glow_draw();
    }
    if (hero_004FE920.b25E9 != 0) {
        (hero_004FE920.w1D8)++;
    } else {
        hero_004FE920.w1D8 = 0;
    }
    if (camera_setting[0] != 0 && (hero_004FE920.w1210 & 0x20)) {
        hero_004FE920.w1210 |= 8;
    } else {
        hero_004FE920.w1210 &= ~8;
    }
    if (hero_004FE920.h288C != 0 && timer_tick_short(&hero_004FE920.h288C) != 0
        && hero_004FE920.w2850 != 0 && game_mode_current == 0 && hero_004FE920.h368 == 0) {
        if (hero_004FE920.b25E4 == 3) {
            hero_restore_character(0);
            if (pad_pressed_within(0x80, 0xF, 0, 0) != 0) {
                hero_004FE920.b25E6 = 1;
            }
        } else {
            hero_guise_spawn();
        }
    }
    if (*(s32 *)(hero_pad_004FE920 + 0x1D4) != 0) {
        hero_004FE920.w1C8 = 0;
        (hero_004FE920.w1CC)++;
    } else {
        (hero_004FE920.w1C8)++;
        hero_004FE920.w1CC = 0;
    }
    if (hero_004FE920.b25F4 != 0 && hero_004FE920.state_type == 0 && hero_004FE920.w360 != 0
        && hero_004FE920.f170 < 0.002f && hero_004FE920.f184 < 0.002f) {
        hero_004FE920.u80.q = hero_004FE920.q22E0;
    }
    if (hero_004FE920.h1434 != 0) {
        hero_004FE920.w1E8 = 0;
    } else if (hero_004FE920.w16B0 == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0) {
        hero_004FE920.w1E8 = 0;
    } else {
        (hero_004FE920.w1E8)++;
    }
    if (game_mode_current == 0) {
        if (screen_fade_level > 0.0f) {
            (hero_004FE920.h22A)++;
        } else {
            hero_004FE920.h22A = 0;
        }
        if (hero_004FE920.h22A > 100) {
            screen_fade_level = 0.0f;
            hero_004FE920.h22A = 0;
        }
        if (D_L01_001DF958 > 0.0f) {
            (hero_004FE920.h228)++;
        } else {
            hero_004FE920.h228 = 0;
        }
        if (hero_004FE920.h228 > 100) {
            hero_004FE920.h228 = 0;
            D_L01_001DF958 = 0.0f;
        }
    }
    if (hero_004FE920.h224 != 0 && hero_004FE920.item_in_hand == 9) {
        /* Held item 9 is the wrench. Qualifying mobys within about 15 units get a damage entry,
           pushed away from the hero; they are checked on staggered frames. */
        for (i = 0; (moby = target_mobys[i]) != 0; i++) {
            if (moby_is_class_500_to_540((s32)moby) != 0
                || (moby != 0 && *(u8 **)(moby + 0x24) != 0 && (*(u8 **)(moby + 0x24))[0x46] == 0x16)) {
                if (*(s16 *)(moby + 0xAA) != 0x1F8) {
                    if ((frame_counter & 7) == (((s32)moby >> 8) & 7) || rand_below(4) == 0) {
                        if (vec_distance_squared(&hero_004FE920.u80.q, moby + 0x10) < 236.23689f) {
                            vec_sub_ab(&motion, moby + 0x10, &hero_004FE920.u80.q);
                            vec_set_length(&motion, &motion, 1.7f);
                            damage_queue_add(moby, hero_004FE920.body_moby, 0x8000000, &hero_004FE920.u80.q, &motion, 1.0f);
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        timer_tick((s32 *)&D_L01_002F4390[i]);
    }
    hero_004FE920.f2864 = 9999.0f;
    if (hero_004FE920.state != 0x31 && hero_004FE920.h36E != 0
        && hero_up_component(&hero_004FE920.intended_velocity) < -0.0001f) {
        /* With a full history, average the last 8 steps: barely moving while the intended motion
           points down counts as stuck. */
        if (hero_004FE920.history_count == 0x20) {
            sample_count = 8;
            qzero(&motion);
            for (i = 0; i < sample_count; i++) {
                s32 newer = (hero_004FE920.history_index - i + 31) % 32;
                s32 older = (hero_004FE920.history_index - i + 30) % 32;
                vec_sub_ab(&step, &hero_004FE920.position_history[newer], &hero_004FE920.position_history[older]);

                vec_add_ab(&motion, &motion, &step);
            }
            vec_scale(&motion, &motion, 1.0f / sample_count);
            if (vec_length(&motion) < 0.020000001f) {
                (hero_004FE920.stuck_frames)++;
            } else {
                hero_004FE920.stuck_frames = 0;
            }
        }
    } else {
        hero_004FE920.stuck_frames = 0;
    }
    if (hero_004FE920.state == 0x7B || hero_004FE920.state_type == 2 || hero_004FE920.state_type == 4) {
        if (hero_004FE920.stuck_frames > 200) {
            hero_death_done();
        }
    }
    hero_push_off_point();
    if (hero_004FE920.b25E4 == 1) {
        hero_point_local((f32 *)&hero_004FE920.qE0, 0.0f, 0.0f, 0.4f, 1);
    } else {
        hero_point_local((f32 *)&hero_004FE920.qE0, 0.0f, 0.0f, 0.7f, 1);
    }
    if ((frame_counter & 3) == 0) {
        if (hero_004FE920.b25E4 == 1) {
            hero_004FE920.f2824 = 2.125f;
            hero_004FE920.f2828 = 1.25f;
        } else if (bolt_grabber_v2_owned[0] != 0) {
            hero_004FE920.f2824 = 17.0f;
            hero_004FE920.f2828 = 4.5f;
        } else {
            hero_004FE920.f2824 = 8.7f;
            hero_004FE920.f2828 = 3.0f;
        }
    }
    if (hero_004FE920.w19E0 == 0) {
        if (hero_004FE920.f33C < 4.0f) {
            hero_004FE920.qD0 = hero_004FE920.q2F0;
            hero_raise_along_up(&hero_004FE920.qD0, &hero_004FE920.qD0, 0.5f);
        } else {
            hero_004FE920.qD0 = hero_004FE920.qE0;
        }
    }
    if (hero_004FE920.u80.f[2] < 1.0f) {
        hero_death_done();
    }
}
/* localdecomp:end func_L01_004FE920 */

/* localdecomp:start func_L01_004FF3D0 */
extern f32 vec_length(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void game_spring(f32 *value, f32 target, f32 *rate, f32 gain, f32 damping, f32 cap);

/* Eases the hero away from the point at +0x260 while he is nearly still: when he is closer to it
   horizontally than 0.9 of his radius, a spring pushes him out along the line from that point
   (along his facing when he is right on it). */
void hero_push_off_point(void)
{
    u8 *ratchet = (u8 *)&hero_short;
    f32 overlap;
    f32 dist, min_distance, push_yaw;

    if (*(u8 *)(ratchet + 0x2A7) != 0) {
        if (0.0f < *(f32 *)(ratchet + 0x33C)) {
            if (*(f32 *)(ratchet + 0x170) < 0.060000002f) {
                dist = vec_length(ratchet + 0xF0);
                if (dist < 0.060000002f) {
                    if (*(f32 *)(ratchet + 0x2838) < 0.2f) {
                        int state_type = *(int *)(ratchet + 0x25CC);

                        if (state_type == 0 || state_type == 2 || state_type == 4 || state_type == 10
                            || state_type == 1) {
                            u8 *hero_base = (u8 *)&hero_short;

                            *(short *)(hero_base + 0x20A) = 4;
                        }
                    }
                }
            }
        }
    }
    ratchet = (u8 *)&hero_short;
    if (*(short *)(ratchet + 0x20A) != 0) {
        dist = vec_distance_xy(ratchet + 0x80, ratchet + 0x260);
        min_distance = *(f32 *)(ratchet + 0x284) * 0.9f;
        if (dist < min_distance) {
            f32 dx = *(f32 *)(ratchet + 0x80) - *(f32 *)(ratchet + 0x260);
            f32 dy = *(f32 *)(ratchet + 0x84) - *(f32 *)(ratchet + 0x264);

            push_yaw = fast_atan2(dx, dy);
            if (dist < *(f32 *)(ratchet + 0x284) * 0.05f)
                push_yaw = *(f32 *)(ratchet + 0x98);
            overlap = dist - min_distance;
            game_spring(&overlap, 0.0f, (f32 *)(ratchet + 0x294), 0.0432f, 0.43200003f, 0.056f);
            *(f32 *)(ratchet + 0x100) = fast_cos(push_yaw) * *(f32 *)(ratchet + 0x294);
            *(f32 *)(ratchet + 0x104) = fast_sin(push_yaw) * *(f32 *)(ratchet + 0x294);
            *(f32 *)(ratchet + 0x108) = 0.0f;
        }
    } else {
        *(int *)(ratchet + 0x294) = 0;
    }
}
/* localdecomp:end func_L01_004FF3D0 */

/* localdecomp:start func_L01_004FF5D8 */
extern s32 hero_strafe_side(void);

/* Returns how many frames of leeway the jump check gives for a flip: 0 when the strafe side is 2
   (no left, right or back input), otherwise 10. */
s32 hero_flip_window(void) {
    s32 window = 10;
    s32 side = hero_strafe_side();

    goto test;
zero:
    window = 0;
    goto done;
test:
    if (side == 2)
        goto zero;
done:
    return window;
}
/* localdecomp:end func_L01_004FF5D8 */

/* localdecomp:start func_L01_004FF610 */

extern HeroStrafeView hero;
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void hero_stick_move(s32, float);
extern float hero_frame_yaw(void *, s32);
extern float angle_sub(float, float);
extern float angle_between(float, float);
/* Returns which way the stick points relative to the hero: 0 probably left, 1 probably right, 2
   forward or none, 3 back. While he is strafe-locked it returns the side already stored at
   +0x1437. */
s32 hero_strafe_side(void) {
    s32 side = 2;
    s32 locked_side;
    float stick_angle;
    float quarter_pi;

    if (hero.h1434 != 0 || (hero.mode == 1 && pad_pressed_within(40, 2, 0, 0) != 0)) {
        locked_side = hero.b1437;
        if (locked_side == 0) {
            side = 0;
        } else if (locked_side == 3) {
            side = 3;
        } else if (locked_side == 2) {
            side = 2;
        } else {
            side = 1;
        }
    } else {
        hero_stick_move(0, 1.0f);
        if (hero.b25F4 != 0) {
            stick_angle = hero_frame_yaw(hero.sub190, 0);
        } else {
            stick_angle = angle_sub(hero.f1A0, hero.f98);
        }
        quarter_pi = 0.7853982f;
        if (angle_between(stick_angle, 3.1415927f) < quarter_pi) {
            side = 3;
        } else if (angle_between(stick_angle, -1.5707964f) < quarter_pi) {
            side = 1;
        } else if (angle_between(stick_angle, 1.5707964f) < quarter_pi) {
            side = 0;
        }
    }
    return side;
}
/* localdecomp:end func_L01_004FF610 */

/* localdecomp:start func_L01_004FF780 */
extern HeroStrafeView hero;






extern SwingNodeMoby *swing_node_mobys[];
extern f32 vec_distance(void *a, void *b);
extern f32 target_score(f32 a, f32 b, f32 c, f32 d, SwingNodeMoby *m, s32 *out);
extern s32 point_in_cuboid(void *v, s32 a, s32 b);
extern s32 coll_line(void *a, void *b, s32 c, s32 d, s32 e);

/* Picks the best swingshot node of the first kind (class 0x323) in front of the hero, within 16
   units or the node's own range, and stores it with its score; the found flag is set only when
   the line to it is clear. */
void hero_find_swingshot_node(void) {
    HeroSwingNodeView *ratchet;
    HeroSwingNodeView *hero_result;
    HeroSwingNodeView *hero_info;
    SwingNodeMoby *moby;
    SwingNodeMoby *best_moby;
    SwingNodePvars *pv;
    f32 best_score;
    f32 distance;
    f32 range;
    f32 own_range;
    f32 aim_yaw;
    f32 cone;
    f32 rise;
    f32 score;
    s32 i;
    Q_4FB8C8 from;
    Q_4FB8C8 to;

    ((HeroSwingNodeView *)&hero)[0].node_found = 0;
    if (((HeroSwingNodeView *)&hero)[0].h530 != 0) {
        return;
    }
    best_score = 100000000.0f;
    best_moby = 0;
    for (i = 0; i < 32; i++) {
        s32 rejected;

        moby = swing_node_mobys[i];
        if (moby == 0) {
            break;
        }
        pv = moby->pv;
        if (moby->h52 & 1) {
            continue;
        }
        if (!(moby->h52 & 0x1000)) {
            continue;
        }
        ratchet = ((HeroSwingNodeView *)&hero);
        if (3.0f < ((Vec_4FB8C8 *)&ratchet->v128)->z - ((Vec_4FB8C8 *)&moby->pos)->z) {
            continue;
        }
        distance = vec_distance(&ratchet->v128, &moby->pos);
        if (pv->range != 0.0f && pv->range < distance) {
            continue;
        }
        if (16.0f < distance) {
            continue;
        }
        cone = 1.2217305f;
        if (ratchet->state == 44) {
            cone = 1.5707964f;
        }
        rise = 1.3962634f;
        if (ratchet->state == 1 || ratchet->state == 29) {
            rise = 0.08726646f;
            cone = rise;
        }
        own_range = pv->range;
        hero_info = ((HeroSwingNodeView *)&hero);
        aim_yaw = hero_info->f152;
        range = 16.0f;
        if (own_range != 0.0f) {
            range = own_range;
        }
        score = target_score(aim_yaw, range, cone, rise, moby, &rejected);
        if (rejected != 0) {
            continue;
        }
        if (moby->b49 == 0) {
            score += 10.0f;
        }
        if (pv->cuboid >= 0 && point_in_cuboid(&hero_info->v128, pv->cuboid, 0)) {
            continue;
        }
        if (score < best_score) {
            best_score = score;
            best_moby = moby;
        }
    }
    hero_result = ((HeroSwingNodeView *)&hero);
    hero_result->target = best_moby;
    if (best_moby != 0) {
        from.q = hero_result->v128;
        from.v.z += 0.5f;
        to.q = best_moby->pos;
        if (coll_line(&from, &to, 2, 0, 0) == 0) {
            hero_result->node_score = best_score;
            hero_result->node_found = 1;
        }
    }
}
/* localdecomp:end func_L01_004FF780 */

/* localdecomp:start func_L01_004FFA10 */
typedef struct {
    s32 x0;
    f32 f4;
    s32 x8;
    u8 pad0C[0x1C - 0xC];
    s32 cuboid;
    f32 range;
} SwingNodeAltPvars;
typedef struct {
    u8 p0[16];
    s128 pos;
    u8 p20[17];
    u8 b49;
    u8 p50[2];
    u16 h52;
    u8 p54[50];
    SwingNodeAltPvars *pv;
} SwingNodeAltMoby;
typedef struct {
    u8 p0[0x80];
    s128 v128;
    u8 p90[8];
    f32 f152;
    u8 p9C[0x212 - 0x9C];
    s16 h530;
    u8 p214[0x5EC - 0x214];
    f32 f1516;
    u8 p5F0[0xA24 - 0x5F0];
    SwingNodeAltMoby *target;
    s32 found;
    u8 pA2C[0xA38 - 0xA2C];
    s32 xA38;
    u8 pA3C[4];
    f32 fA40;
    f32 fA44;
    u8 pA48[0x25CC - 0xA48];
    s32 mode;
} HeroSwingNodeAltView;

extern HeroStrafeView hero;
extern HeroPositionView hero_position;
extern SwingNodeAltMoby *swing_node_alt_mobys[];
extern f32 target_score(f32 a, f32 b, f32 c, f32 d, SwingNodeMoby *m, s32 *out);
extern float vec_distance(void *, void *);
extern float vec_distance_xy(void *, void *);
extern s32 point_in_cuboid(void *v, s32 a, s32 b);
extern s32 coll_line(void *, void *, s32, s32, s32);

/* Picks the best swingshot node of the second kind (class 0x2F6) for the hero, at least 4 units
   away horizontally, stores it with two of its settings and its score, and returns 1 when the
   line to it is clear. In state type 13 it keeps and returns the previous answer. */
s32 hero_find_active_swingshot_node(void) {
    SwingNodeAltMoby *moby;
    SwingNodeAltPvars *pv;
    float best_score, distance, aim_yaw, cone, rise, range, score;
    s32 rejected;
    s128 ray[2];
    SwingNodeAltMoby *best_moby;
    s32 i;

    if ((*(HeroSwingNodeAltView *)&hero).mode == 13) return (*(HeroSwingNodeAltView *)&hero).found;
    (*(HeroSwingNodeAltView *)&hero).found = 0;
    if ((*(HeroSwingNodeAltView *)&hero).h530 != 0) return 0;
    best_score = 100000000.0f;
    best_moby = 0;
    for (i = 0; i < 32; i++) {
        moby = swing_node_alt_mobys[i];
        if (moby == 0) break;
        if (moby->h52 & 1) continue;
        if (!(moby->h52 & 0x1000)) continue;
        pv = moby->pv;
        if (pv->x0 != 0) continue;
        distance = vec_distance(&hero_position, &moby->pos);
        if (pv->range != 0.0f && pv->range < distance) continue;
        if (30.0f < distance) continue;
        cone = 0.52359879f;
        rise = -1.0f;
        if (hero_position.state == 1 || hero_position.state == 29) {
            cone = rise = 0.08726646f;
        }
        aim_yaw = (*(HeroSwingNodeAltView *)&hero).f152;
        if ((*(HeroSwingNodeAltView *)&hero).mode == 15) aim_yaw = (*(HeroSwingNodeAltView *)&hero).f1516;
        range = 30.0f;
        if (pv->range != 0.0f) range = pv->range;
        score = target_score(aim_yaw, range, cone, rise, (SwingNodeMoby *)moby, &rejected);
        if (rejected != 0) continue;
        if (vec_distance_xy(&(*(HeroSwingNodeAltView *)&hero).v128, &moby->pos) < 4.0f) continue;
        if (moby->b49 == 0) score += 10.0f;
        if (pv->cuboid >= 0 && point_in_cuboid(&(*(HeroSwingNodeAltView *)&hero).v128, pv->cuboid, 0)) continue;
        if (score < best_score) {
            best_score = score;
            best_moby = moby;
        }
    }
    if (best_moby) {
        SwingNodeAltPvars *best_pvars;

        ray[0] = (*(HeroSwingNodeAltView *)&hero).v128;
        (*(HeroSwingNodeAltView *)&hero).target = best_moby;
        ((float *)&ray[0])[2] += 0.5f;
        ray[1] = best_moby->pos;
        best_pvars = best_moby->pv;
        (*(HeroSwingNodeAltView *)&hero).xA38 = best_pvars->x8;
        (*(HeroSwingNodeAltView *)&hero).fA40 = best_pvars->f4;
        (*(HeroSwingNodeAltView *)&hero).fA44 = best_score;
        if (coll_line(&ray[0], &ray[1], 2, 0, 0) == 0) (*(HeroSwingNodeAltView *)&hero).found = 1;
    }
    return (*(HeroSwingNodeAltView *)&hero).found;
}
/* localdecomp:end func_L01_004FFA10 */

/* localdecomp:start func_L01_004FFD00 */
extern f32 target_score(f32 a, f32 b, f32 c, f32 d, SwingNodeMoby *m, s32 *out);
extern HeroStrafeView hero;




extern HeroPositionView hero_position;
extern SwingTargetMoby *swing_target_mobys[];
extern s32 moby_is_triggered(SwingTargetMoby *);
extern float vec_distance(void *, void *);
extern float vec_distance_xy(void *, void *);
extern s32 coll_line(void *, void *, s32, s32, s32);

/* Picks the best swingshot target of class 0x99D that has not been triggered, within 30 units
   and at least 4 units away horizontally, and returns 1 when the line to it is clear. In state
   type 33 it keeps and returns the previous answer. */
s32 hero_find_blue_swingshot_target(void) {
    SwingTargetMoby *best_moby;
    SwingTargetMoby *moby;
    s32 i;
    float best_score, score, aim_yaw, cone, rise;
    s32 rejected;
    s128 ray[2];

    if ((*(HeroSwingTargetView *)&hero).state_type == 33) return (*(HeroSwingTargetView *)&hero).found;
    (*(HeroSwingTargetView *)&hero).found = 0;
    best_moby = 0;
    best_score = 100000000.0f;
    for (i = 0; i < 32; i++) {
        moby = swing_target_mobys[i];
        if (moby == 0) break;
        if (moby->h170 != 2461) continue;
        if (moby->h52 & 1) continue;
        if (moby_is_triggered(moby)) continue;
        if (vec_distance(&hero_position, &moby->pos) > 30.0f) continue;
        cone = 0.52359879f;
        rise = -1.0f;
        if (hero_position.state == 1 || hero_position.state == 29) {
            cone = rise = 0.08726646f;
        }
        aim_yaw = (*(HeroSwingTargetView *)&hero).f152;
        if ((*(HeroSwingTargetView *)&hero).state_type == 15) aim_yaw = (*(HeroSwingTargetView *)&hero).f1516;
        score = ((float (*)(float, float, float, float, SwingTargetMoby *, s32 *))target_score)(aim_yaw, 30.0f, cone, rise, moby, &rejected);
        if (rejected != 0) continue;
        if (vec_distance_xy(&(*(HeroSwingTargetView *)&hero).v128, &moby->pos) < 4.0f) continue;
        if (moby->b49 == 0) score += 10.0f;
        if (score < best_score) {
            best_score = score;
            best_moby = moby;
        }
    }
    if (best_moby) {
        ray[0] = (*(HeroSwingTargetView *)&hero).v128;
        (*(HeroSwingTargetView *)&hero).target = best_moby;
        ((float *)&ray[0])[2] += 0.5f;
        ray[1] = best_moby->pos;
        if (coll_line(&ray[0], &ray[1], 2, 0, 0) == 0) (*(HeroSwingTargetView *)&hero).found = 1;
    }
    return (*(HeroSwingTargetView *)&hero).found;
}
/* localdecomp:end func_L01_004FFD00 */

/* localdecomp:start func_L01_004FFF58 */
typedef struct {
    u8 pad0[0x10]; s128 pos; u8 state; u8 pad21[0x10]; u8 active;
    u8 pad32[2]; u16 flags; u8 pad36[0x32]; u8 *pvar;
    u8 pad6C[0x3E]; s16 class_id;
} LockTargetMoby;
typedef struct {
    u8 pad0[0xAC0]; LockTargetMoby *target; s32 valid; f32 distance;
    u8 padACC[0x25C0-0xACC]; LockTargetMoby *object;
} HeroLockTargetView;
typedef union { s128 q; f32 v[4]; } TargetSphere;
extern HeroStrafeView hero;
extern LockTargetMoby *lock_candidate_mobys[];
extern const f32 lock_target_max_distance[];
extern s32 level_current;
extern CollLineResult coll_result;
extern u8 camera_transform[];
/* Finds the nearest on-screen target (mobys of class type 23) that the line from the point at
   `camera_transform` can reach, stores it with its distance from the hero, and returns 1 when there
   is one. */
s32 hero_find_visible_target(void) {
    extern u8 *moby_damage_record(void *);
    extern s32 sphere_frustum_classify(void *, f32);
    extern s32 coll_line(void *, void *, s32, s32, s32);
    extern f32 vec_distance_004FFF58(void *, void *);
    LockTargetMoby *best;
    LockTargetMoby *moby;
    s32 i;
    f32 best_distance;
    f32 screen_radius;
    f32 distance;
    u8 *damage_record;
    TargetSphere sphere;
    best=0;
    best_distance=lock_target_max_distance[0];
    ((HeroLockTargetView *)&hero)->valid = 0;
    for (i=0; i<32; i++) {
        s32 reachable;
        moby=lock_candidate_mobys[i];
        if (moby==0) break;
        if (moby->flags & 1) continue;
        if (moby->active==0) continue;
        if (moby->state==2 || moby->state==3) continue;
        sphere.q=moby->pos;
        sphere.v[3]=0.5f;
        screen_radius=32.0f;
        if (moby->class_id==0xCB5 || moby->class_id==0x952) {
            screen_radius=*(f32 *)(moby->pvar+0x78);
        } else {
            damage_record=moby_damage_record(moby);
            if (damage_record) screen_radius=damage_record[0xA]*0.125f;
        }
        if (level_current!=11 && sphere_frustum_classify(&sphere,screen_radius)==-1) continue;
        reachable=1;
        if (coll_line(camera_transform,&moby->pos,6,(s32)moby,0)) {
            if (coll_result.hit_moby==0 || (s32)((HeroLockTargetView *)&hero)->object!=coll_result.hit_moby)
                reachable=0;
        }
        if (!reachable) continue;
        distance=vec_distance_004FFF58(&moby->pos,(u8 *)((HeroLockTargetView *)&hero)->object+0x10);
        if (distance<best_distance) { best=moby; best_distance=distance; }
    }
    if (best) {
        ((HeroLockTargetView *)&hero)->target=best;
        ((HeroLockTargetView *)&hero)->distance=best_distance;
        ((HeroLockTargetView *)&hero)->valid=1;
    } else {
        ((HeroLockTargetView *)&hero)->target=0;
        ((HeroLockTargetView *)&hero)->distance=lock_target_max_distance[0];
        ((HeroLockTargetView *)&hero)->valid=0;
    }
    return ((HeroLockTargetView *)&hero)->valid;
}
/* localdecomp:end func_L01_004FFF58 */

/* localdecomp:start func_L01_00500188 */
extern HeroStrafeView hero;
/* Pushes the hero's current state, state type and time in it onto his 16-deep state history, and
   shifts the previous-state fields along by one. */
void hero_state_history_push(void) {
    s32 count = (*(HeroStateHistoryView *)&hero).history_count;
    s32 i;
    if (count >= 16) {
        count = 15;
    }
    for (i = count - 1; i >= 0; i--) {
        (*(HeroStateHistoryView *)&hero).history_states[i + 1] = (*(HeroStateHistoryView *)&hero).history_states[i];
        (*(HeroStateHistoryView *)&hero).history_types[i + 1] = (*(HeroStateHistoryView *)&hero).history_types[i];
        (*(HeroStateHistoryView *)&hero).history_lengths[i + 1] = (*(HeroStateHistoryView *)&hero).history_lengths[i];
    }
    (*(HeroStateHistoryView *)&hero).history_states[0] = (*(HeroStateHistoryView *)&hero).state;
    (*(HeroStateHistoryView *)&hero).history_types[0] = (*(HeroStateHistoryView *)&hero).state_type;
    (*(HeroStateHistoryView *)&hero).history_lengths[0] = (*(HeroStateHistoryView *)&hero).state_timer;
    (*(HeroStateHistoryView *)&hero).history_count++;
    if ((*(HeroStateHistoryView *)&hero).history_count > 16) {
        (*(HeroStateHistoryView *)&hero).history_count = 16;
    }
    (*(HeroStateHistoryView *)&hero).earlier_state = (*(HeroStateHistoryView *)&hero).prev_state;
    (*(HeroStateHistoryView *)&hero).earlier_state_type = (*(HeroStateHistoryView *)&hero).prev_state_type;
    (*(HeroStateHistoryView *)&hero).prev_state_length = (*(HeroStateHistoryView *)&hero).state_timer;
    (*(HeroStateHistoryView *)&hero).prev_state = (*(HeroStateHistoryView *)&hero).state;
    (*(HeroStateHistoryView *)&hero).prev_state_type = (*(HeroStateHistoryView *)&hero).state_type;
}
/* localdecomp:end func_L01_00500188 */

/* localdecomp:start func_L01_00500240 */
extern HeroStrafeView hero;
/* Returns 1 when the hero left the given state no more than the given number of frames ago,
   judged from his state history; otherwise 0. */
s32 hero_was_in_state_within(s32 state, s32 frames) {
    s32 i;
    s32 age = (*(HeroStateAgeView *)&hero).state_timer;
    for (i = 0; i < (*(HeroStateAgeView *)&hero).count; i++) {
        if (frames < age) return 0;
        if ((*(HeroStateAgeView *)&hero).history_states[i] == state) return 1;
        age += (*(HeroStateAgeView *)&hero).history_lengths[i];
    }
    return 0;
}
/* localdecomp:end func_L01_00500240 */

/* localdecomp:start func_L01_005002B8 */
extern s32 game_mode_current;

typedef struct {
    u8 pad0[0x25CC];
    s32 state;
    u8 pad25D0[0x2850 - 0x25D0];
    s32 w2850;
} HeroStateChangeView;

/* Says whether the hero may change to a state. Mode 3 always may; otherwise state type 20, game
   modes 2 and 6, and having no health in state types 2 and 7 each allow only certain states or
   mode 2. */
s32 hero_can_change_state(s32 new_state, s32 mode) {
    s32 state_type;

    if (mode == 3) {
        return 1;
    }
    if ((*(HeroStateChangeView *)&hero).state == 20) {
        if (new_state != 0x65 || mode != 2) {
            return 0;
        }
    }
    if (game_mode_current == 2 || game_mode_current == 6) {
        if (mode != 2) {
            return 0;
        }
    }
    if ((*(HeroStateChangeView *)&hero).w2850 == 0) {
        state_type = (*(HeroStateChangeView *)&hero).state;
        if (state_type == 2 || state_type == 7) {
            if (new_state != 6 && new_state != 0x39 && new_state != 0x43 && new_state != 0x56 && new_state != 0x63 && new_state != 0x9F && new_state != 0xA0
                && new_state != 0x79 && new_state != 0x7D && new_state != 0x7E && new_state != 0x81 && new_state != 0x50 && new_state != 0x6C
                && new_state != 0x82 && new_state != 0x84) {
                return 0;
            }
        }
    }
    return 1;
}
/* localdecomp:end func_L01_005002B8 */

/* localdecomp:start func_L01_005003D0 */
/* `hero_change_state`: hero state entry, Holostar Studios (Clank)'s copy (family C, docs/prep/FAMILIES.md; root
   `hero_change_state_aquatos`, src/levels/08_aquatos/L08_004DD0C0.c). Opus family C, 2026-11-08: the root's C with
   this level's data, callee names and jump-table order, corrected case by case against retail.
   Build needs, as the root: "-mvu0-use-vf0-vf2 ... @ps2as" on this file, its config/levels/divs_nops.txt
   row, include/vu0.h (vec_add_ab, qzero, fabs_asm) and the two .data core externs (docs/GLOBALS.md).
   The root's last fixes carry over (`hero_yaw_back` takes one argument; the 7-group's parameter-block
   order; the head's zero stores before f[0x135]; 0x11's 7.0 limit as a local).
   Corrected from retail as in L19, plus 0x61's frame count as an int chosen before the stores (retail
   converts it at the call) and 0x5A's store order.
*/
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));



typedef u128_t HeroVecQword;
typedef struct {
    char pad0[35];        /* 0   */
    unsigned char f35;    /* 35  */
    char pad36[8];        /* 36  */
    float f44;            /* 44  */
    unsigned char f48;    /* 48  */
    unsigned char f49;    /* 49  */
    unsigned short f50;   /* 50  */
    unsigned short f52;   /* 52  */
    char pad54[2];        /* 54  */
    long long f56;        /* 56  */
    char pad64[34];       /* 64  */
    unsigned char f98;    /* 98  */
    char pad99[21];       /* 99  */
    int f120;             /* 120 */
    unsigned short f124;  /* 124 */
    char pad126[26];      /* 126 */
    int f152;             /* 152 */
    char pad156[14];      /* 156 */
    short f170;           /* 170 */
} TrailMoby;

typedef struct {
    char pad0[256];       /* 0   */
    int a[4];             /* 256 */
    int b[4];             /* 272 */
    TrailMoby *c[4];            /* 288 */
    float d[4];           /* 304 */
    int pad320;           /* 320 */
    TrailMoby *src;             /* 324 */
    int count;            /* 328 */
} MobyTransformTrail;
extern char D_00189F30[];
extern s32 moby_play_sound(s32, s32, u8 *);
extern void fill_words(unsigned int *, unsigned int, int);
extern u8 hero_jump_sequence_by_frame[8];
extern u8 D_L30_001DBCE8[8];
extern s32 hero_melee_attack_table[][11];
extern s32 D_L22_001A9010;
extern s32 gravity_cylinder_mode_vidcomic_unnamed;
extern f32 hero_state86_jump_height;
extern f32 hero_state86_jump_gravity_vidcomic_unnamed;
extern f32 hero_anim_blend_curves[][25];
extern s32 hero_melee_attack_table[][11];
extern f32 func_00282C48(f32);
extern void spline_advance(s32, f32 *, s32 *, f32 *, s32, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range_signed(f32, f32);
extern void *damage_queue_get(void *, u32, s32);
extern void vec_clamp_length(float *, float);
extern s32 hero_sequence_passthrough(s32);
extern void hero_glance_reset(void);
extern u32 hero_item_moby_in_slot(s32);
extern s32 hero_hand_blocks_firing(void);
extern f32 hero_yaw_back(s32);
extern void hero_fire_stop(void);
extern s32 moby_is_wrench(u8 *);
extern void hero_scale_velocity(f32);
extern void hero_stop_motion(void);
extern void func_L01_004F4EF8(void);
extern void hero_eye_update(void);
extern f32 hero_frame_yaw(void *, int);
extern int hero_play_sound(int, int);
extern int hero_strafe_side(void);
extern void hero_queue_sequence(s32, s32);
extern f32 hero_frame_length_xy(char *);
extern void hero_set_up_component(HeroVecQword *, HeroVecQword *, float);
extern int rumble_start_id(unsigned int, int);
extern void hero_guise_end(void);
extern void initialize_moby_transform_history(void *, char *);
extern void moby_trail_add(MobyTransformTrail *, int, int, float);
extern void clear_moby_transform_history(void *);
extern int func_L00_0035F5A0(int, int, int);
extern void hero_change_to_idle(int);
extern void vec_scale(void *, void *, f32);
extern f32 vec_distance(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_between(f32, f32);
extern void moby_anim_blend(void *, int, int, int);
/* These calls use side effects only; their original scalar return contracts remain unqualified. */
extern void water_grid_disturb(void *, s32, u32, f32, f32, f32, f32);
extern void hero_damage(int);
extern void hero_footstep_sound(int, int, int, int);
extern void hero_sounds_stop(void);
extern void hero_water_splash(int, int, int);
extern void hero_fire_layers_resume(int, int);
extern void hero_stick_move(int, f32);
extern void hero_auto_aim(f32, f32, f32);
extern s32 ammo_get(s32);
extern int func_L01_00507268(void);
extern void hero_anim_set(int, int, f32);
extern void func_L00_0041E958(f32, f32, f32);
extern s32 hero_idle_sequence(int);
extern s32 play_time_ticks;
extern s32 D_001A7B90;
extern u8 D_001D5464[8];
extern u8 *water_tiles;
extern s32 water_tile_count;
extern u32 level_current_005003D0;
typedef struct { u16 count; u16 pad; u32 maximum; u32 levels; } Statistics;
extern Statistics usage_records[];
extern s32 hero_walk_start_keyframes[2];
extern f32 hero_anim_blend_curves[][25];
extern u8 D_L22_0025FD30[];
typedef struct { u8 pad0[8]; f32 f8; u8 padC[0x450 - 0xC]; s32 i450; } L19State_1B9900;
extern s32 hero_can_change_state(s32, s32);
extern void hero_state_history_push(void);
extern void rumble_stop_all(s32);
extern L19State_1B9900 camera_transform_005003D0;



/* All resident fields below are views of the single player-state object. */
typedef union { u8 b[0x2A00]; s16 h[0x1500]; u16 uh[0x1500]; s32 i[0xA80]; u32 u[0xA80]; f32 f[0xA80]; u8 *ptr[0xA80]; u128_t q[0x2A0]; } Hero;
extern Hero hero_005003D0;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
extern f32 first_level_jump_apex, D_L01_001DBCF4, first_level_jump_gravity, hero_state86_jump_apex, hero_state86_jump_gravity_veldin;
__asm__(".extern D_L01_001DBCF0, 4");
__asm__(".extern D_L01_001DBCF4, 4");
__asm__(".extern D_L01_001DBCF8, 4");
__asm__(".extern D_L01_001DBD28, 4");
__asm__(".extern D_L01_001DBD2C, 4");
extern u8 D_L01_001DBE38[8];
__asm__(".extern D_L01_001DBE38, 8");
extern u8 D_L01_001DBE58[8];
__asm__(".extern D_L01_001DBE58, 8");
extern s32 gravity_cylinder_mode_veldin;
__asm__(".extern D_L01_001D6740, 4");
extern u8 camera_setting_005003D0 __attribute__((section(".data")));
extern s32 display_is_50hz __attribute__((section(".data")));
extern u8 level_current_b[] __attribute__((section(".sdata")));
extern void pad_history_clear(s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 D_L01_001DD67C;
extern void ammo_use(s32, s32);
extern void whip_throw(void);
extern void wrench_throw(void);
extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern f32 D_L01_001DBD0C;
__asm__(".extern D_L01_001DBD0C, 4");
extern s32 hero_was_in_state_within(s32, s32);
extern s32 vidcomic_armed_sequence(s32);
extern s32 hero_run_start_keyframes[2];
__asm__(".extern D_L01_001DBE30, 8");
extern s32 hero_low_health(void);
extern void fps_cam_init(void *, V4 *, f32, u8 *, f32);
extern void fps_cam_reset(void *, V4 *, f32, f32);



extern u8 player_bolts_005003D0[];
/* Changes the player's action, initializes its movement parameters and selects animation. */
s32 hero_change_state(s32 action, s32 animate) {
    f32 dir[4];
    f32 pos[4];
    u8 *ratchet_moby;
    u8 *damage_hurt, *damage_knock, *hit_44, *hit_45, *damage_launch;
    s32 old_state_type;
    u8 wasGliding;
    u8 oldWeapon;
    s32 current, mode, index;
    f32 angle_13;
    u32 animation_13;
    u32 animation_14;
    s32 selected_13;
    s32 selected_14;
    s32 selected_15;
    s32 selected_83;
    s32 blend_frames, splash_drops, selected_18, selected_21, selected_22, selected_52;
    u32 idle_sequence, animation_21, animation_22, animation_41, animation_43, animation_53;
    f32 frames;
    f32 knock_yaw;
    f32 value_18, value_21, value_22, value_37;
    u8 wasFlag;
    if (!hero_can_change_state(action, animate)) return 0;
    ratchet_moby = hero_005003D0.ptr[0x970];
    hero_state_history_push();
    old_state_type = hero_005003D0.i[0x972];
    wasGliding = hero_005003D0.b[0x25e8];
    wasFlag = hero_005003D0.b[0x25e7];
    hero_005003D0.i[0x971] = action;
    hero_005003D0.i[0x972] = 0;
    if (hero_005003D0.b[0x25e5] == 1) hero_005003D0.b[0x25e5] = 0;
    hero_005003D0.b[0x25ed] = 0;
    if (hero_005003D0.b[0x25e4] == 0) {
        *(s32 *)(hero_005003D0.ptr[0x970] + 0x9C) = 0;
        hero_005003D0.b[0x25ee] = 0;
        hero_005003D0.b[0x25e8] = 0;
        hero_005003D0.b[0x25f3] = 0;
        hero_005003D0.b[0x25f0] = 0;
        if (hero_005003D0.i[0xd8]) hero_005003D0.b[0x25e7] = 0;
        clear_moby_transform_history((void *)(hero_005003D0.b + 0x1b90));
    }
    if (hero_005003D0.h[0xfd] == 0) rumble_stop_all(0);
    if (hero_005003D0.b[0x25e4] == 3 && (u32)(hero_005003D0.i[0x971] - 0x51) >= 9 && (u32)(hero_005003D0.i[0x971] - 0x66) >= 4 &&
        hero_005003D0.i[0x971] != 0 && hero_005003D0.i[0x971] != 1) { hero_guise_end(); hero_005003D0.i[0x971] = action; }
    hero_fire_layers_resume(hero_005003D0.i[0x974], hero_005003D0.i[0x971]);
    hero_005003D0.i[0x45a] = 0;
    switch (action) {
    case 0xaf:
        hero_005003D0.b[0x25e4] = 0;
        goto finish;
    case 0x0:
        hero_005003D0.i[0x973] = 0;
        hero_005003D0.u[0xa03] = 0;
        if (hero_005003D0.i[0x48a] == 0x27) hero_fire_stop();
        hero_005003D0.b[0x2877] = 0;
        hero_005003D0.i[0x460] = rand_int(0x2a, 0x53);
        hero_glance_reset();
        if (hero_005003D0.b[0x25e4]) { hero_change_to_idle(0); return 1; }
        (*(u128_t *)(hero_005003D0.b + 0x160) = *(u128_t *)(hero_005003D0.b + 0x120));
        if (hero_005003D0.b[0x1474] && vec_length_xy(hero_005003D0.b + 0x160) > 0.010000001f) { hero_change_state(0x2e, 1); return 0; }
        if (hero_005003D0.b[0x147c] && hero_005003D0.h[0x1b6] == 0) { hero_change_state(0x7b, 1); return 0; }
        hero_005003D0.i[0x45a] = 0x68;
        if (!animate) goto finish;
        if (hero_idle_sequence(0) == 0x4a) hero_anim_set(hero_idle_sequence(0), 0, 15.0f); else hero_anim_set(hero_idle_sequence(0), 0, -1.0f);
        goto finish;
    case 0x68:
        hero_005003D0.i[0x973] = 0;
        qzero(hero_005003D0.b + 0x160);
        hero_005003D0.u[0xa03] = 0;
        hero_scale_velocity(0.0f);
        hero_005003D0.i[0x45a] = 0x68;
        if (!animate) goto finish;
        if (hero_idle_sequence(0) == 0x4a) hero_anim_set(hero_idle_sequence(0), 0, 15.0f); else hero_anim_set(hero_idle_sequence(0), 0, -1.0f);
        goto finish;
    case 0x3d:
        hero_anim_set(hero_idle_sequence(0), 0, 7.0f);
        if (hero_005003D0.ptr[0x681]) moby_anim_blend(hero_005003D0.ptr[0x681], 0, 0, 7);
        goto finish;
    case 0x39:
        hero_005003D0.i[0x973] = 20; (*(u128_t *)(hero_005003D0.b + 0x160) = *(u128_t *)(hero_005003D0.b + 0x120)); hero_005003D0.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x40, 0, 10.0f); goto finish;
    case 0x82:
        hero_guise_end();
        hero_005003D0.i[0x973] = 20; hero_005003D0.u[0xa03] = 0; hero_005003D0.i[0xa14] = 0; (*(u128_t *)(hero_005003D0.b + 0x160) = *(u128_t *)(hero_005003D0.b + 0x120));
        vec_clamp_length((f32 *)(hero_005003D0.b + 0x160), 0.07000001f);
        if (!animate) goto finish;
        hero_anim_set(0x63, 0, 10.0f); goto finish;
    case 0xb1:
        hero_005003D0.i[0x973] = 7; hero_005003D0.u[0xa03] = 0;
        hero_stop_motion();
        func_L01_004F4EF8();
        if (!animate) goto finish;
        hero_anim_set(0x63, 0, 10.0f); goto finish;
    case 0x81:
        hero_005003D0.i[0x973] = 20; hero_005003D0.u[0xa03] = 0;
        hero_005003D0.f[0x1cb] = hero_005003D0.f[0xd4] - 0.37f; hero_005003D0.i[0xa14] = 0;
        hero_005003D0.f[0x1c9] = hero_005003D0.f[0x46] * 0.2f;
        if (hero_005003D0.f[0x1c9] < -0.14000002f) hero_005003D0.f[0x1c9] = -0.14000002f;
        hero_005003D0.b[0x25e8] = 1; hero_005003D0.f[0x1c8] = hero_005003D0.f[0x22] - hero_005003D0.f[0x1cb]; hero_005003D0.u[0x1cc] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x5b, 0, 9.0f); goto finish;
    case 0x50:
        hero_005003D0.i[0x973] = 20; hero_005003D0.uh[0xf8] = 10000; hero_005003D0.u[0xa03] = 0;
        hero_005003D0.f[0x1cb] = hero_005003D0.f[0xd4] - 0.15f; hero_005003D0.i[0xa14] = 0;
        hero_005003D0.f[0x1c9] = hero_005003D0.f[0x46] * 0.2f;
        if (hero_005003D0.f[0x1c9] < -0.14000002f) hero_005003D0.f[0x1c9] = -0.14000002f;
        hero_005003D0.u[0x1cc] = 0; hero_005003D0.f[0x1c8] = hero_005003D0.f[0x22] - hero_005003D0.f[0x1cb];
        if (!animate) goto finish;
        hero_anim_set(0x23, 0, 9.0f); goto finish;
    case 0x32: {
        s32 n;
        hero_005003D0.i[0x973] = 17; hero_005003D0.u[0xa03] = 11; hero_005003D0.b[0x25e8] = 1; hero_005003D0.u[0x26f] = 0;
        if (hero_005003D0.i[0x975] == 0x12) { hero_play_sound(3, 0); hero_005003D0.i[0x972] = 1; }
        else hero_005003D0.i[0x26d] = 37;
        hero_005003D0.i[0x45a] = 0x68; hero_005003D0.u[0x268] = 0;
        n = 10;
        if (!animate) goto finish;
        hero_anim_set(0x36, 0, n); goto finish; }
    case 0x34: {
        s32 f;
        hero_005003D0.i[0x973] = 17; hero_005003D0.u[0xa03] = 11; hero_005003D0.b[0x25e8] = 1; hero_005003D0.i[0x26d] = 50;
        if (hero_005003D0.i[0x975] == 0x12) { hero_play_sound(3, 0); hero_005003D0.i[0x972] = 1; }
        hero_005003D0.i[0x45a] = 0x68; hero_005003D0.u[0x268] = 0;
        f = hero_005003D0.i[0x974] == 0x32 ? 12 : 9;
        if (animate) hero_anim_set(0x38, 0, f);
        goto finish;
    }
    case 0x33:
        hero_005003D0.i[0x973] = 17; hero_005003D0.u[0xa03] = 11; hero_005003D0.b[0x25e8] = 1;
        (*(u128_t *)(hero_005003D0.b + 0x160) = *(u128_t *)(hero_005003D0.b + 0x120)); hero_005003D0.i[0x45a] = 0x68;
        blend_frames = hero_005003D0.i[0x974] == 0x34 ? -2 : 29;
        if (!animate) goto finish;
        hero_anim_set(0x37, 0, (f32)blend_frames); goto finish;
    case 0x36:
        hero_005003D0.i[0x973] = 18; hero_005003D0.b[0x25e8] = 1; hero_005003D0.u[0xa03] = 0; hero_005003D0.uh[0x4e5] = 0;
        if (hero_005003D0.i[0x975] == 0x11) {
            hero_water_splash(3, 10, 0);
            if (water_tiles) water_grid_disturb(water_tiles, water_tile_count, 0, hero_005003D0.f[0x20], hero_005003D0.f[0x21], 0.4f, 0.3f);
        } else if (hero_005003D0.f[0x46] < -0.010000001f) {
            splash_drops = (s32)(fabs_asm(hero_005003D0.f[0x46]) * 300.0f);
            if (splash_drops > 40) splash_drops = 40;
            hero_water_splash(3, splash_drops, 1);
            if (water_tiles) water_grid_disturb(water_tiles, water_tile_count, 0, hero_005003D0.f[0x20], hero_005003D0.f[0x21], 0.5f, -0.4f);
            hero_005003D0.uh[0x4e5] = 62;
        }
        hero_005003D0.f[0x1c9] = hero_005003D0.f[0x46] * 0.37f; hero_005003D0.i[0x1ca] = 0;
        if (hero_005003D0.f[0x1c9] < -0.14000002f) hero_005003D0.f[0x1c9] = -0.14000002f;
        hero_005003D0.f[0x1cb] = hero_005003D0.f[0xd4]; hero_005003D0.u[0x1cc] = 0;
        hero_005003D0.f[0x1c8] = (hero_005003D0.f[0x22] - hero_005003D0.f[0xd4]) - -0.12f;
        (*(u128_t *)(hero_005003D0.b + 0x160) = *(u128_t *)(hero_005003D0.b + 0x120)); hero_005003D0.f[0x5a] = 0;
        vec_clamp_length((f32 *)(hero_005003D0.b + 0x160), 0.11000001f);
        hero_005003D0.i[0x45a] = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x35, 0, 18.0f); goto finish;
    case 0x77: case 0x78:
        hero_005003D0.i[0x973] = 7; hero_005003D0.u[0xa03] = 0;
        hero_scale_velocity(0.5f); hero_005003D0.b[0x25e8] = 1; (*(u128_t *)(hero_005003D0.b + 0xf0) = *(u128_t *)(hero_005003D0.b + 0x110));
        damage_hurt = damage_queue_get(hero_005003D0.ptr[0x970], 1, 0);
        if (damage_hurt) hero_damage((s32)(*(f32 *)(damage_hurt + 0x2C)));
        else hero_damage(1);
        hero_005003D0.uh[0xee] = 64;
        if (animate) {
            if (hero_005003D0.i[0x971] == 0x77) hero_anim_set(0x57, 3, -3.0f);
            else hero_anim_set(0x56, 3, -3.0f);
            *(f32 *)(hero_005003D0.ptr[0x970] + 0x44) = hero_anim_blend_curves[hero_005003D0.i[0x304]][hero_005003D0.i[0x305]++];
            goto finish;
        }
        goto finish;
    case 0x35:
        hero_005003D0.i[0x973] = 18; hero_005003D0.u[0xa03] = 0; hero_005003D0.u[0x26f] = 0;
        hero_005003D0.b[0x25e8] = 1; hero_005003D0.i[0x1ca] = 37; hero_005003D0.i[0x45a] = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x52, 0, 14.0f); goto finish;
    case 0x6c:
        hero_005003D0.i[0x973] = 20; hero_005003D0.b[0x25e8] = 1; hero_005003D0.u[0xa03] = 0;
        if (hero_005003D0.h[0x4e7] > 42 && usage_records[12].count < 0xFFFF) usage_records[12].count++;
        if (usage_records[12].maximum < (play_time_ticks * 5 + 2) / 6) usage_records[12].maximum = (play_time_ticks * 5 + 2) / 6;
        usage_records[12].levels = (usage_records[12].levels | (1u << level_current_005003D0)) | 0x80000000u;
        if (hero_005003D0.i[0x274] > 2 && usage_records[29].count < 0xFFFF) usage_records[29].count++;
        if (usage_records[29].maximum < (play_time_ticks * 5 + 2) / 6) usage_records[29].maximum = (play_time_ticks * 5 + 2) / 6;
        usage_records[29].levels = (usage_records[29].levels | (1u << level_current_005003D0)) | 0x80000000u;
        (*(u128_t *)(hero_005003D0.b + 0x160) = *(u128_t *)(hero_005003D0.b + 0x120));
        if (!animate) goto finish;
        hero_anim_set(0x4f, 0, 8.0f); goto finish;
    case 0x84:
        hero_005003D0.i[0x973] = 20; (*(u128_t *)(hero_005003D0.b + 0x160) = *(u128_t *)(hero_005003D0.b + 0x120)); hero_005003D0.b[0x25e8] = 1; hero_005003D0.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x64, 0, 8.0f); goto finish;
    case 0x1:
        hero_005003D0.u[0xa03] = 4;
        hero_005003D0.i[0x973] = 0;
        if (hero_005003D0.b[0x25e4]) {
            vec_set_length(dir, hero_005003D0.b + 0x20, hero_005003D0.f[0x5b3]);
            vec_add_ab(dir, dir, hero_005003D0.b + 0x80);
            fps_cam_init(hero_005003D0.b + 0x1540, (V4 *)dir, hero_005003D0.f[0x26], hero_005003D0.ptr[0x970], 0.0f);
            fps_cam_reset(hero_005003D0.b + 0x1540, (V4 *)dir, hero_005003D0.f[0x26], 0.0f);
            hero_eye_update();
        }
        if (hero_005003D0.b[0x25eb]) goto finish;
        idle_sequence = hero_idle_sequence(1);
        if (hero_005003D0.ptr[0x970][0x43] == idle_sequence || !animate) goto finish;
        hero_anim_set(idle_sequence, 0, 15.0f); goto finish;
    case 0x2f:
        hero_005003D0.i[0x973] = 8; (*(u128_t *)(hero_005003D0.b + 0x160) = *(u128_t *)(hero_005003D0.b + 0x110)); hero_005003D0.u[0xa03] = 0;
        hero_anim_set(hero_idle_sequence(0), 0, 4.0f); hero_005003D0.uh[0xf6] = 6;
        goto finish;
    case 0x2: case 0x2e: case 0x75:
        hero_005003D0.i[0x973] = 1;
        hero_005003D0.u[0xa03] = 0;
        if (hero_005003D0.i[0x975] != 0x4 && hero_005003D0.i[0x978] != 0x4) hero_005003D0.f[0x6d] = hero_frame_length_xy((char *)(hero_005003D0.b + 0x120));
        (*(u128_t *)(hero_005003D0.b + 0x3d0) = *(u128_t *)(hero_005003D0.b + 0x0));
        hero_005003D0.u[0xfc] = 0;
        hero_005003D0.f[0xfa] = hero_005003D0.f[0x26];
        if (hero_005003D0.f[0x6d] > 0.14000002f) hero_005003D0.f[0x6d] = 0.14000002f;
        hero_005003D0.b[0x3ef] = 0;
        hero_stick_move(0, 1.0f);
        value_18 = angle_between(hero_005003D0.f[0x26], hero_005003D0.f[0x68]);
        if (value_18 > 1.5707964f &&
            (hero_005003D0.i[0x975] == 0x4 || hero_005003D0.i[0x974] == 0x3 || hero_005003D0.i[0x977] == 0x3)) hero_005003D0.f[0x6d] = 0;
        hero_005003D0.i[0x45a] = 0x68;
        if (hero_005003D0.b[0x147c]) {
            if (hero_005003D0.h[0x1b6] == 0 || hero_005003D0.f[0xcf] < 0.3f) { hero_change_state(0x7b, 1); return 0; }
        }
        if (hero_005003D0.b[0x1474] || hero_005003D0.i[0x971] == 0x2e) {
            if (hero_005003D0.f[0x6d] > 0.15400001f) hero_005003D0.f[0x6d] = 0.15400001f;
            hero_005003D0.u[0x3e] = 0;
            vec_clamp_length((f32 *)(hero_005003D0.b + 0xf0), 0.15400001f);
            hero_005003D0.i[0x971] = 0x2e; hero_005003D0.u[0xf9] = 0;
            if ((hero_005003D0.h[0xa1a] || (hero_005003D0.i[0x5ac] == 1 && pad_pressed_within(0x28, 2, 0, 0))) && hero_005003D0.b[0x1436]) hero_anim_set(0x7b, 0, 7.0f);
            else hero_anim_set(0x32, 0, 7.0f);
            goto finish;
        }
        if (hero_005003D0.b[0x25ea] || hero_005003D0.i[0x971] == 0x75) {
            hero_005003D0.i[0x971] = 0x75;
            hero_anim_set(!*(s32 *)(*(u8 **)(hero_005003D0.ptr[0x970] + 0x24) + 0x188) ? 3 : 0x50, 0, 7.0f); goto finish;
        }
        hero_005003D0.i[0x972] = 0;
        hero_005003D0.b[0x3ec] = 0; hero_005003D0.b[0x3ee] = 0;
        if (!animate) goto finish;
        selected_18 = 7;
        if (hero_low_health()) selected_18 = 10;
        if (hero_005003D0.i[0x977] == 0x22 || hero_005003D0.i[0x974] == 0x22) selected_18 = 12;
        if (hero_005003D0.i[0x977] == 0x88 || hero_005003D0.i[0x974] == 0x88) selected_18 = 12;
        if (hero_005003D0.i[0x974] == 0x13) selected_18 = 11;
        if (hero_005003D0.i[0x977] == 0x6 || hero_005003D0.i[0x977] == 0x2c) selected_18 = 15;
        if (hero_005003D0.i[0x978] == 0x4 && hero_005003D0.b[0x46c] > 4) selected_18 = 11;
        hero_anim_set(hero_005003D0.i[0x972] + 3, hero_run_start_keyframes[hero_005003D0.i[0x972]], (f32)selected_18); goto finish;
    case 0x80: {
        s32 n;
        hero_005003D0.i[0x973] = 28; hero_005003D0.i[0x45a] = 0x68; (*(u128_t *)(hero_005003D0.b + 0xf0) = *(u128_t *)(hero_005003D0.b + 0x110)); hero_005003D0.u[0xa03] = 0;
        hero_005003D0.i[0x261] = 0;
        if (hero_005003D0.i[0x49e] != 0x1d) { hero_005003D0.i[0x98d] = hero_005003D0.i[0x49e]; hero_005003D0.i[0x97f] = 0x1d; }
        n = -2;
        if (!animate) goto finish;
        hero_anim_set(0x69, 0, n); goto finish; }
    case 0x66:
        hero_005003D0.i[0x973] = 1; hero_005003D0.u[0xa03] = 0; hero_005003D0.f[0x6d] = vec_length_xy((hero_005003D0.b + 0x120));
        hero_005003D0.b[0x25ed] = 1;
        if (!hero_005003D0.b[0x25e4]) hero_fire_stop();
        if (!animate) goto finish;
        if (hero_005003D0.b[0x25e4] == 3) { hero_anim_set(5, 0, 7.0f); goto finish; }
        if (hero_005003D0.b[0x25e4] == 1) { hero_anim_set(0x19, 0, 7.0f); goto finish; }
        if (hero_005003D0.b[0x25e4] != 0) goto finish;
        hero_anim_set(hero_005003D0.i[0x972] + 3, hero_run_start_keyframes[hero_005003D0.i[0x972]], 7.0f); goto finish;
    case 0x30:
        hero_005003D0.i[0x973] = 16; hero_005003D0.u[0xa03] = 3; hero_005003D0.b[0x25e8] = 1;
        fill_words((unsigned int *)(hero_005003D0.b + 0xb20), 0, 0x20);
        (*(u128_t *)(hero_005003D0.b + 0x160) = *(u128_t *)(hero_005003D0.b + 0x110));
        if (!animate) goto finish;
        hero_anim_set(0x51, 0, 12.0f); goto finish;
    case 0x3:
        hero_005003D0.i[0x973] = 1; hero_005003D0.u[0xa03] = 0;
        (*(u128_t *)(hero_005003D0.b + 0x160) = *(u128_t *)(hero_005003D0.b + 0x120));
        if (hero_005003D0.b[0x1474]) { hero_change_state(0x2e, 1); return 0; }
        if (hero_005003D0.b[0x147c] && hero_005003D0.h[0x1b6] == 0) { hero_change_state(0x7b, 1); return 0; }
        if (func_L01_00507268()) return 0;
        if (hero_idle_sequence(0) == 0x4a) {
            if (!animate) goto finish;
            if (hero_change_state(0x0, 0)) hero_anim_set(hero_idle_sequence(0), 0, 15.0f);
            return 0;
        }
        if (!animate) goto finish;
        animation_21 = ratchet_moby[0x42];
        {
            value_21 = hero_005003D0.f[0x306]; selected_21 = 6;
            if (hero_sequence_passthrough(animation_21) == 4 && value_21 > 3.0f && value_21 < 16.0f) selected_21 = 5;
            hero_anim_set(selected_21, 4, 7.0f);
            goto finish;
        }
    case 0x67:
        hero_005003D0.i[0x973] = 1; hero_005003D0.u[0xa03] = 0;
        hero_005003D0.f[0x6d] = hero_frame_length_xy((char *)(hero_005003D0.b + 0x120)); (*(u128_t *)(hero_005003D0.b + 0x160) = *(u128_t *)(hero_005003D0.b + 0x120));
        if (!animate) goto finish;
        animation_22 = ratchet_moby[0x42]; {
            value_22 = hero_005003D0.f[0x306]; selected_22 = 6;
            if (hero_sequence_passthrough(animation_22) == 4 && value_22 > 3.0f && value_22 < 16.0f) selected_22 = 5;
            hero_anim_set(selected_22, 4, 7.0f);
            goto finish;
        }
    case 0x4:
        hero_005003D0.i[0x973] = 12; hero_005003D0.u[0xa03] = 0;
        hero_005003D0.f[0x6d] = vec_length_xy((hero_005003D0.b + 0x120));
        if (hero_005003D0.f[0x6d] > 0.14000002f) hero_005003D0.f[0x6d] = 0.14000002f;
        if (hero_005003D0.b[0x147c] && hero_005003D0.h[0x1b6] == 0) { hero_change_state(0x7b, 1); return 0; }
        hero_005003D0.i[0x45a] = 0x68;
        (*(u128_t *)(hero_005003D0.b + 0x160) = *(u128_t *)(hero_005003D0.b + 0x120));
        vec_clamp_length((float *)(hero_005003D0.b + 0x160), 0.14000002f);
        if (hero_005003D0.f[0x5e] > 0.07000001f) hero_play_sound(9, 0);
        if (animate) {
            if (hero_005003D0.ptr[0x970][0x42] == hero_idle_sequence(0)) hero_anim_set(13, 2, 7.0f);
            else hero_anim_set(13, 2, 12.0f);
            hero_queue_sequence(3, 18);
        }
        goto finish;
    case 0x8f:
        hero_005003D0.i[0x973] = 33; hero_005003D0.u[0xa03] = 0;
        
        hero_005003D0.f[0x68] = fast_atan2(*(f32 *)(hero_005003D0.ptr[0x2a4] + 0x10) - hero_005003D0.f[0x20],
                                    *(f32 *)(hero_005003D0.ptr[0x2a4] + 0x14) - hero_005003D0.f[0x21]);
        hero_005003D0.u[0x2a7] = 0; { if (animate) { hero_anim_set(0x2a, 2, 4.0f); hero_queue_sequence(10, 14); } goto finish; }
    case 0x90:
        hero_005003D0.i[0x973] = 33; hero_005003D0.b[0x25ed] = 1; hero_005003D0.u[0xa03] = 0;
        goto finish;
    case 0x23:
        hero_005003D0.i[0x973] = 13; hero_005003D0.u[0xa03] = 7;
        
        hero_005003D0.f[0x68] = fast_atan2(*(f32 *)(hero_005003D0.ptr[0x289] + 0x10) - hero_005003D0.f[0x20],
                                    *(f32 *)(hero_005003D0.ptr[0x289] + 0x14) - hero_005003D0.f[0x21]);
        if (hero_005003D0.i[0x974] == 0x28) (*(u128_t *)(hero_005003D0.b + 0x160) = *(u128_t *)(hero_005003D0.b + 0xf0));
        { if (animate) { hero_anim_set(0x2a, 2, 4.0f); hero_queue_sequence(10, 14); } goto finish; }
    case 0x24:
        hero_005003D0.i[0x973] = 13;
        hero_005003D0.u[0xa03] = 7;
        hero_005003D0.i[0x288] = 0;
        hero_005003D0.i[0x28d] = 0;
        hero_005003D0.b[0x25ed] = 1;
        if (!animate) goto finish;
        hero_anim_set(0x2b, 0, 8.0f); goto finish;
    case 0x25:
        hero_005003D0.i[0x973] = 13; hero_005003D0.u[0xa03] = 7; hero_005003D0.b[0x25ed] = 1; hero_005003D0.i[0x288] = 0; hero_005003D0.i[0x28d] = 0;
        hero_005003D0.f[0x28f] = vec_distance(hero_005003D0.b + 0x80, hero_005003D0.ptr[0x289] + 0x10);
        if (!animate) goto finish;
        hero_anim_set(0x2b, 1, 4.0f); goto finish;
    case 0x2b: {
        u8 *p = hero_005003D0.ptr[0x294], *q; f32 t;
        hero_005003D0.u[0x29a] = 0; hero_005003D0.i[0x973] = 14; hero_005003D0.u[0xa03] = 7; hero_005003D0.ptr[0x295] = p; hero_005003D0.uh[0x52e] = 0;
        hero_005003D0.uh[0x53e] = 0; hero_005003D0.uh[0x53f] = 1; hero_005003D0.b[0x25ed] = 1; hero_005003D0.u[0x29d] = 0; hero_005003D0.u[0x29e] = 0;
        q = *(u8 **)(p + 0x68);
        hero_005003D0.f[0x298] = *(f32 *)(q + 4);
        if (*(f32 *)(q + 0x10) == hero_005003D0.f[0x29a]) *(f32 *)(q + 0x14) = *(f32 *)(q + 0xc); else *(f32 *)(q + 0x14) = *(f32 *)(q + 0x10);
        hero_005003D0.f[0x2a1] = 0.036000002f; hero_005003D0.f[0x2a2] = 0.47520003f; qzero(hero_005003D0.b + 0xa0); hero_005003D0.f[0x2a3] = 0.22000001f;
        hero_005003D0.uh[0x103] = 0x21;
        if (*(f32 *)(q + 0x24) != 0.0f) hero_005003D0.f[0x2a1] = *(f32 *)(q + 0x24);
        if (*(f32 *)(q + 0x28) != 0.0f) hero_005003D0.f[0x2a2] = *(f32 *)(q + 0x28);
        if (*(f32 *)(q + 0x2c) != 0.0f) hero_005003D0.f[0x2a3] = *(f32 *)(q + 0x2c);
        hero_005003D0.f[0x29b] = fast_atan2(*(f32 *)(hero_005003D0.ptr[0x295] + 0x10) - hero_005003D0.f[0x20], *(f32 *)(hero_005003D0.ptr[0x295] + 0x14) - hero_005003D0.f[0x21]);
        hero_005003D0.f[0x299] = vec_distance(hero_005003D0.b + 0x80, hero_005003D0.ptr[0x295] + 0x10);
        hero_005003D0.f[0x29c] = 0.0108f;
        if (hero_005003D0.i[0x975] == 4) hero_005003D0.f[0x29c] = hero_005003D0.f[0x13c];
        else if (hero_005003D0.i[0x975] == 2) hero_005003D0.f[0x29c] = hero_005003D0.f[0x280];
        if (!animate) goto finish;
        hero_anim_set(0x2f, 0, 9.0f); hero_005003D0.f[0x300] = 0.7f;
        goto finish; }
    case 0x2c:
        hero_005003D0.i[0x973] = 2; qzero(hero_005003D0.b + 0xa0); hero_005003D0.u[0xa03] = 7; (*(u128_t *)(hero_005003D0.b + 0xf0) = *(u128_t *)(hero_005003D0.b + 0x120));
        if (!animate) goto finish;
        hero_anim_set(0xb, 0, 12.0f); goto finish;
    case 0x27: {
        s32 count;
        f32 value;
        f32 start;
        hero_005003D0.i[0x973] = 15; hero_005003D0.u[0xa03] = 3; hero_005003D0.i[0x45a] = 0x68; hero_005003D0.i[0x17a] = 1; hero_005003D0.f[0x17e] = -1.5707964f; hero_005003D0.i[0x178] = 0; hero_005003D0.i[0x19a] = 0; hero_005003D0.i[0x17f] = 0;
        if (hero_005003D0.i[0x975] != 0xf) { hero_005003D0.i[0x185] = 0; hero_005003D0.i[0x187] = -1; hero_005003D0.f[0x188] = 0.0f; }
        start = hero_005003D0.f[0x176]; hero_005003D0.i[0x194] = 0; hero_005003D0.i[0x195] = 0; hero_005003D0.uh[0x32f] = 0; hero_005003D0.i[0x189] = 0; hero_005003D0.i[0x18a] = 0; hero_005003D0.uh[0x316] = 0; hero_005003D0.i[0x18c] = 0; count = hero_005003D0.i[0x175]; value = start;
        spline_advance(hero_005003D0.i[0x174], pos, &count, &value, hero_005003D0.i[0x17d], 1.0f);
        vec_sub_ab(dir, pos, hero_005003D0.b + 0x80);
        if (vec_length(dir) > 0.001f) {
            vec_set_length(dir, dir, 1.0f);
            if (hero_005003D0.i[0x975] != 0xf) hero_005003D0.f[0x188] = vec3_dot((hero_005003D0.b + 0x110), dir);
        }
        if (hero_005003D0.ptr[0x192]) {
            f32 toward = fast_atan2(*(f32 *)(hero_005003D0.ptr[0x192] + 0x10) - hero_005003D0.f[0x20], *(f32 *)(hero_005003D0.ptr[0x192] + 0x14) - hero_005003D0.f[0x21]);
            if (angle_between(toward, angle_add(hero_005003D0.f[0x17e], fast_atan2(dir[0], dir[1]))) > 1.5707964f) {
                hero_005003D0.f[0x17e] = 1.5707964f; hero_005003D0.i[0x17f] = 1;
            }
        }
        if (!animate) goto finish;
        hero_anim_set(hero_005003D0.i[0x17f] + 0x2c, 0, 5.0f); goto finish; }
    case 0x76: {
        s32 count;
        f32 value;
        f32 start;
        hero_005003D0.i[0x973] = 26; hero_005003D0.u[0xa03] = 3; hero_005003D0.b[0x25e8] = 1; hero_005003D0.i[0x45a] = 0x68; hero_005003D0.i[0x1a8] = 0; hero_005003D0.i[0x1ae] = 0;
        start = hero_005003D0.f[0x1a6]; count = hero_005003D0.i[0x1a5]; value = start;
        spline_advance(hero_005003D0.i[0x1a4], pos, &count, &value, hero_005003D0.i[0x1ab], 1.0f);
        vec_sub_ab(dir, pos, hero_005003D0.b + 0x80);
        if (vec_length(dir) > 0.001f) {
            vec_set_length(dir, dir, 1.0f);
            hero_005003D0.f[0x1a9] = vec3_dot((hero_005003D0.b + 0x110), dir);
        }
        hero_005003D0.f[0x1a9] = hero_005003D0.f[0x1a9] * 0.5f;
        if (hero_005003D0.f[0x1a9] < 0.0f) hero_005003D0.f[0x1a9] = 0.0f;
        hero_anim_set(0x5a, 0, 7.0f); goto finish; }
    case 0x17:
        hero_005003D0.i[0x973] = 3; hero_005003D0.u[0xa03] = 13;
        hero_005003D0.f[0x14b] = 0.0088f; hero_005003D0.f[0x14c] = hero_005003D0.f[0x22];
        if (hero_005003D0.i[0x975] == 0x4) { hero_005003D0.f[0x14b] = hero_005003D0.f[0x13c]; hero_005003D0.f[0x14c] = hero_005003D0.f[0x118]; }
        hero_005003D0.b[0x25f0] = 1; hero_005003D0.b[0x25ed] = 1;
        if (!animate) goto finish;
        if (hero_005003D0.f[0x5d] > 0.07000001f) hero_anim_set(0x20, 0, 7.0f);
        else hero_anim_set(0x20, 1, 9.0f);
        goto finish;
    case 0x18:
        hero_005003D0.i[0x973] = 3; hero_005003D0.b[0x25f0] = 1; hero_005003D0.u[0xa03] = 13;
        hero_005003D0.b[0x25ed] = 1; hero_005003D0.i[0x45a] = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x21, 0, 5.0f); goto finish;
    case 0x19:
        hero_005003D0.i[0x973] = 3; hero_005003D0.u[0xa03] = 13; hero_005003D0.b[0x25f0] = 1; hero_005003D0.b[0x25ed] = 1;
        if (!animate) goto finish;
        hero_anim_set(0x24, 0, 5.0f); goto finish;
    case 0x1a:
        hero_005003D0.i[0x973] = 3; hero_005003D0.u[0xa03] = 13; hero_005003D0.b[0x25f0] = 1; hero_005003D0.b[0x25ed] = 1;
        if (!animate) goto finish;
        hero_anim_set(0x25, 0, 5.0f); goto finish;
    case 0x7b:
        hero_005003D0.i[0x973] = 2; (*(u128_t *)(hero_005003D0.b + 0xf0) = *(u128_t *)(hero_005003D0.b + 0x120)); hero_005003D0.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(11, 0, 10.0f); goto finish;
    case 0x6: case 0x79:
        hero_005003D0.i[0x973] = 2; hero_005003D0.u[0xa03] = 0;
        if (hero_005003D0.i[0x971] == 0x79) hero_005003D0.i[0x973] = 0x14;
        hero_005003D0.f[0x280] = 0.0088f;
        hero_005003D0.f[0x281] = 0.0028000001f;
        if (hero_005003D0.i[0x971] == 0x79) {
            if (!hero_005003D0.b[0x25e4]) hero_005003D0.uh[0x142d] = hero_play_sound(14, 0x20);
            hero_005003D0.f[0x284] = rand_range_signed(0.06283186f, 0.08726647f);
            hero_005003D0.f[0x285] = rand_range_signed(0.06283186f, 0.08726647f);
        }
        hero_005003D0.i[0x45a] = 0x68; hero_005003D0.i[0x972] = 0;
        (*(u128_t *)(hero_005003D0.b + 0xf0) = *(u128_t *)(hero_005003D0.b + 0x120));
        if (!animate) goto finish;
        if (hero_005003D0.b[0x25e4] == 1) { hero_anim_set(4, 0, 7.0f); return 1; }
        if (hero_005003D0.b[0x25e4] == 3) { hero_anim_set(0x15, 0, 7.0f); return 1; }
        if (hero_005003D0.f[0xcf] > 1.75f) { hero_anim_set(11, 0, 10.0f); hero_005003D0.i[0x972] = 1; goto finish; }
        hero_anim_set(10, 0, 8.0f); goto finish;
    case 0xb0:
        hero_005003D0.i[0x973] = 0x25; qzero(hero_005003D0.b + 0xf0); hero_005003D0.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x7a, 0, 6.0f); goto finish;
    case 0x8: {
        s32 n = -2;
        hero_005003D0.i[0x973] = 5; hero_005003D0.i[0x45a] = 0x68; hero_005003D0.u[0xa03] = 0;
        if (hero_005003D0.f[0x5c] > 0.09f) hero_scale_velocity(0.09f / hero_005003D0.f[0x5c]);
        hero_005003D0.i[0xa13] = 0; (*(u128_t *)(hero_005003D0.b + 0xf0) = *(u128_t *)(hero_005003D0.b + 0x110));
        if (!animate) goto finish;
        hero_anim_set(0x13, 0, n); goto finish; }
    case 0x7: case 0x9: case 0xa: case 0xb: case 0xc: case 0xd: case 0xe: case 0xf: case 0x10: case 0x11: case 0x12: case 0x1b: case 0x28: case 0x29: case 0x38: case 0x45: case 0x48: case 0x54: case 0x5f: case 0x69: case 0x6b: case 0x73: case 0x86: case 0xa2: case 0xa7: case 0xac:
        if (hero_005003D0.i[0x971] != 0x86 && hero_005003D0.ptr[0xd7] &&
            (*(s16 *)(hero_005003D0.ptr[0xd7] + 0xAA) == 0x9B9 || *(s16 *)(hero_005003D0.ptr[0xd7] + 0xAA) == 0xF05)) {
            hero_change_state(0x86, 1); return 0;
        }
        if (hero_005003D0.b[0x147c] && hero_005003D0.h[0x101] < 12) {
            if (hero_005003D0.h[0x1b6] == 0 || hero_005003D0.f[0xcf] < 1.0f) { hero_change_state(0x7b, 1); return 0; }
        }
        if (hero_005003D0.i[0x971] != 0x73 && hero_005003D0.h[0x1b4] == 1 && action != 0xe &&
            action != 0x38 && !gravity_cylinder_mode_veldin) { hero_change_state(0x73, 1); return 0; }
        if (hero_005003D0.i[0x974] == 0x11 && !hero_005003D0.b[0x285e]) hero_005003D0.b[0x285f]++;
        else hero_005003D0.b[0x285f] = 0;
        if (hero_005003D0.h[0x109]) {
            hero_005003D0.i[0x971] = hero_005003D0.i[0x974]; hero_005003D0.i[0x972] = old_state_type; hero_005003D0.i[0x6e] = hero_005003D0.i[0x976];
            return 0;
        }
        hero_005003D0.i[0x973] = 4;
        if ((u32)(action - 0x28) < 2) hero_005003D0.u[0xa03] = 3; else hero_005003D0.u[0xa03] = 0x50;
        if (hero_005003D0.i[0x971] == 0x7 || hero_005003D0.i[0x971] == 0xf || hero_005003D0.i[0x971] == 0xd ||
            (hero_005003D0.i[0x971] == 0xb && hero_005003D0.i[0x975] != 0x4) || hero_005003D0.i[0x971] == 0x69) {
            oldWeapon = hero_005003D0.b[0x147f];
            hero_footstep_sound(oldWeapon, 0, 0, 30);
            hero_footstep_sound(oldWeapon, 1, 0, 30);
        }
        (*(u128_t *)(hero_005003D0.b + 0xf0) = *(u128_t *)(hero_005003D0.b + 0x120));
        if (hero_005003D0.i[0x971] != 0x12 && hero_005003D0.b[0x1476] && hero_005003D0.f[0x22] < hero_005003D0.f[0xd4] + 0.5f)
            hero_water_splash(3, 0x10, 0);
        if (hero_005003D0.i[0x971] == 0x6b) hero_play_sound(8, 0);
        hero_005003D0.f[0x118] = hero_005003D0.f[0x22]; hero_005003D0.f[0x13c] = 0.011880001f; hero_005003D0.i[0x106] = -1; hero_005003D0.f[0x134] = 0.008f; hero_005003D0.b[0x46e] = 0; hero_005003D0.b[0x46c] = 0; hero_005003D0.u[0x120] = 0; hero_005003D0.u[0x121] = 0; hero_005003D0.b[0x46d] = 0; hero_005003D0.f[0x135] = 0.0044f; hero_005003D0.f[0x138] = 2.5f; hero_005003D0.uh[0x27c] = hero_005003D0.b[0x1474]; hero_005003D0.uh[0x275] = 0x43; hero_005003D0.uh[0x27a] = 0; hero_005003D0.b[0x4fc] = 0; hero_005003D0.b[0x4fe] = 0; hero_005003D0.b[0x4ff] = 0; hero_005003D0.uh[0x27d] = 0x3a; hero_005003D0.uh[0x27b] = 0; hero_005003D0.f[0x139] = 0.5f; hero_005003D0.f[0x11d] = 0.12340001f; hero_005003D0.f[0x119] = 0.30019665f; hero_005003D0.f[0x11c] = 1.0000001f; hero_005003D0.f[0x10a] = 0.0f; hero_005003D0.b[0x46f] = 0; hero_005003D0.uh[0x142e] = 0;
        if (hero_005003D0.i[0x971] == 0x7 || hero_005003D0.i[0x971] == 0x69) {
            hero_005003D0.f[0x11e] = 1.42f; hero_005003D0.f[0x122] = 0.6f; hero_005003D0.f[0x126] = 18.0f; hero_005003D0.f[0x127] = 30.0f;
            hero_005003D0.f[0x128] = 12.0f; hero_005003D0.f[0x137] = 2.7f; hero_005003D0.f[0x136] = 1.42f; hero_005003D0.uh[0x274] = 14; hero_005003D0.h[0x23e] = 1;
            hero_005003D0.b[0x4fc] = 1; hero_005003D0.b[0x4fe] = 1; hero_005003D0.b[0x4ff] = 1;
            if (level_current_005003D0 == 0) {
                hero_005003D0.f[0x136] = first_level_jump_apex; hero_005003D0.uh[0x27b] = 0x8e; hero_005003D0.uh[0x27d] = 0x8e; hero_005003D0.f[0x137] = D_L01_001DBCF4;
                hero_005003D0.f[0x11e] = first_level_jump_apex; hero_005003D0.f[0x13c] = first_level_jump_gravity * 0.00040000002f; hero_005003D0.u[0xa03] = 0;
            }
            hero_005003D0.f[0x10a] = hero_005003D0.f[0x13c] * 1.17f;
        }
        else if (hero_005003D0.i[0x971] == 0x86) {
            hero_005003D0.f[0x11e] = hero_state86_jump_apex; hero_005003D0.h[0x23e] = 1; hero_005003D0.f[0x122] = 0.6f; hero_005003D0.f[0x126] = 18.0f;
            hero_005003D0.f[0x127] = 30.0f; hero_005003D0.f[0x128] = 12.0f; hero_005003D0.f[0x137] = hero_state86_jump_apex + 0.5f;
            hero_005003D0.f[0x136] = hero_state86_jump_apex; hero_005003D0.uh[0x274] = 14; hero_005003D0.uh[0x275] = 333; hero_005003D0.f[0x138] = 300.0f;
            hero_005003D0.f[0x13c] = hero_state86_jump_gravity_veldin * 0.00040000002f; hero_005003D0.uh[0x27b] = 1000; hero_005003D0.uh[0x27d] = 1000;
            hero_005003D0.f[0x11d] = 0.14000002f;
            if (camera_setting_005003D0 != 2) {
                initialize_moby_transform_history(hero_005003D0.ptr[0x970], (char *)(hero_005003D0.b + 0x1b90));
                moby_trail_add((MobyTransformTrail *)(hero_005003D0.b + 0x1b90), 70, 2, 0.0f);
                moby_trail_add((MobyTransformTrail *)(hero_005003D0.b + 0x1b90), 35, 4, 0.0f);
                moby_trail_add((MobyTransformTrail *)(hero_005003D0.b + 0x1b90), 17, 6, 0.0f);
            }
        }
        else if (hero_005003D0.i[0x971] == 0x12) {
            hero_005003D0.f[0x11e] = 0.1f; hero_005003D0.h[0x23e] = 2; hero_005003D0.f[0x122] = 0.6f; hero_005003D0.f[0x126] = 18.0f; hero_005003D0.f[0x127] = 28.0f;
            hero_005003D0.f[0x128] = 14.0f; hero_005003D0.f[0x137] = 0.2f; hero_005003D0.f[0x136] = 0.1f; hero_005003D0.uh[0x274] = 8; hero_005003D0.b[0x4ff] = 1;
            if (hero_005003D0.f[0xa12] < 1.25f) {
                hero_005003D0.f[0x136] = 1.95f; hero_005003D0.h[0x23e] = 4; hero_005003D0.f[0x137] = 1.98f; hero_005003D0.f[0x11e] = hero_005003D0.f[0x136];
            } else {
                hero_set_up_component((HeroVecQword *)(hero_005003D0.b + 0xf0), (HeroVecQword *)(hero_005003D0.b + 0xf0), hero_005003D0.f[0x120]);
                hero_005003D0.f[0x136] = 1.95f; hero_005003D0.h[0x23e] = 4; hero_005003D0.f[0x137] = 1.98f; hero_005003D0.f[0x11e] = hero_005003D0.f[0x136];
            }
            hero_005003D0.b[0x25e8] = 1;
        }
        else if (hero_005003D0.i[0x971] == 0x38) {
            hero_005003D0.f[0x11e] = 5.5f; hero_005003D0.h[0x23e] = 4; hero_005003D0.f[0x122] = 0.6f; hero_005003D0.f[0x126] = 18.0f;
            hero_005003D0.f[0x127] = 26.0f; hero_005003D0.f[0x128] = 13.0f; hero_005003D0.f[0x137] = 5.55f; hero_005003D0.f[0x136] = 5.5f;
            hero_005003D0.uh[0x274] = 2; hero_005003D0.uh[0x275] = 100; hero_005003D0.b[0x46f] = 1;
            hero_damage(1);
            player_bolts_005003D0[0x5a] = 0; player_bolts_005003D0[0x5b] = 0;
            if (hero_was_in_state_within(0x38, 100) || hero_005003D0.i[0xa14] == 0) {
                hero_005003D0.i[0x6dc]++;
                if (hero_005003D0.i[0x6dc] > 2 || hero_005003D0.i[0xa14] == 0) {
                    if (*(s32 *)(*(u8 **)(hero_005003D0.ptr[0x970] + 0x24) + 0x1A8)) hero_change_state(0x7e, 1);
                    else hero_change_state(0x39, 1);
                    return 0;
                }
            } else hero_005003D0.i[0x6dc] = 0;
            hero_005003D0.uh[0x27d] = 125; hero_005003D0.f[0x13c] = 0.006f; hero_005003D0.uh[0x276] = 4; hero_005003D0.uh[0x277] = 3;
        }
        else if (hero_005003D0.i[0x971] == 0x6b) {
            f32 height;
            hero_005003D0.i[0x973] = 25;
            if (hero_005003D0.f[0x22] < hero_005003D0.f[0xd5]) height = hero_005003D0.f[0xd5] - hero_005003D0.f[0x22]; else height = hero_005003D0.f[0x120];
            hero_005003D0.f[0x11e] = height + 1.7f; hero_005003D0.h[0x23e] = 4; hero_005003D0.f[0x122] = 0.6f; hero_005003D0.f[0x126] = 18.0f; hero_005003D0.f[0x127] = 30.0f;
            hero_005003D0.f[0x128] = 12.0f; hero_005003D0.f[0x137] = height + 1.75f; hero_005003D0.f[0x136] = height + 1.7f; hero_005003D0.uh[0x274] = 16; hero_005003D0.b[0x46f] = 1;
        }
        else if (hero_005003D0.i[0x971] == 0x28) {
            hero_005003D0.f[0x11e] = 2.4f; hero_005003D0.h[0x23e] = 4; hero_005003D0.f[0x122] = 0.8f; hero_005003D0.f[0x126] = 18.0f;
            hero_005003D0.f[0x127] = 28.0f; hero_005003D0.f[0x128] = 14.0f; hero_005003D0.f[0x137] = 2.45f; hero_005003D0.f[0x136] = 2.4f;
            hero_005003D0.uh[0x274] = 14; hero_005003D0.i[0x973] = 15; hero_005003D0.f[0x13c] = 0.0108f; hero_005003D0.i[0x18d] = 0;
        }
        else if (hero_005003D0.i[0x971] == 0x29) {
            hero_005003D0.f[0x11e] = 2.5f; hero_005003D0.h[0x23e] = 2; hero_005003D0.f[0x122] = 0.8f; hero_005003D0.f[0x126] = 18.0f;
            hero_005003D0.f[0x127] = 31.0f; hero_005003D0.f[0x128] = 14.0f; hero_005003D0.f[0x137] = 2.55f; hero_005003D0.f[0x136] = 2.5f;
            hero_005003D0.uh[0x274] = 8; hero_005003D0.i[0x973] = 15; hero_005003D0.f[0x13c] = 0.0096f; hero_005003D0.i[0x18d] = 0;
        }
        else if (hero_005003D0.i[0x971] == 0x9) {
            hero_005003D0.f[0x11e] = 1.42f; hero_005003D0.h[0x23e] = 1; hero_005003D0.f[0x122] = 0.6f; hero_005003D0.f[0x126] = 18.0f;
            hero_005003D0.f[0x127] = 29.0f; hero_005003D0.f[0x128] = 11.0f; hero_005003D0.f[0x137] = 2.7f; hero_005003D0.f[0x136] = 1.42f;
            hero_005003D0.uh[0x274] = 14; hero_005003D0.f[0x11d] = 0.12340001f;
            if (level_current_005003D0 == 0) {
                hero_005003D0.f[0x136] = first_level_jump_apex; hero_005003D0.uh[0x27b] = 0x8e; hero_005003D0.uh[0x27d] = 0x8e; hero_005003D0.f[0x137] = D_L01_001DBCF4;
                hero_005003D0.f[0x11e] = first_level_jump_apex; hero_005003D0.f[0x13c] = first_level_jump_gravity * 0.00040000002f;
            }
            hero_005003D0.b[0x4fc] = 1;
            hero_005003D0.b[0x4fe] = 1;
            hero_005003D0.b[0x4ff] = 1;
        }
        else if (hero_005003D0.i[0x971] == 0x73) {
            hero_005003D0.f[0x122] = 0.6f; hero_005003D0.f[0x126] = 18.0f; hero_005003D0.f[0x127] = 30.0f; hero_005003D0.f[0x128] = 12.0f; hero_005003D0.f[0x137] = 2.75f; hero_005003D0.f[0x11e] = 2.7f; hero_005003D0.h[0x23e] = 4; hero_005003D0.f[0x136] = 2.7f; hero_005003D0.uh[0x274] = 4; hero_005003D0.b[0x4fc] = 1; hero_005003D0.b[0x46f] = 1; hero_005003D0.b[0x4fe] = 0; hero_005003D0.b[0x4ff] = 0;
            if (level_current_005003D0 == 0x15) {
                hero_005003D0.f[0x11d] = 0.070338f;
                if (hero_005003D0.f[0x6d] > 0.070338f) hero_005003D0.f[0x6d] = 0.070338f;
            }
        }
        else if (hero_005003D0.i[0x971] == 0x45) {
            hero_005003D0.f[0x11e] = 1.8f; hero_005003D0.h[0x23e] = 1; hero_005003D0.f[0x122] = 0.6f; hero_005003D0.f[0x126] = 15.0f; hero_005003D0.f[0x127] = 22.0f;
            hero_005003D0.f[0x128] = 12.0f; hero_005003D0.f[0x137] = 1.85f; hero_005003D0.f[0x136] = 1.8f; hero_005003D0.uh[0x274] = 12;
            hero_005003D0.f[0x13c] = 0.0076f;
            pad_history_clear(0);
            hero_005003D0.f[0x135] = 0.020000001f; hero_005003D0.f[0x11d] = 0.06600001f;
        }
        else if (hero_005003D0.i[0x971] == 0x54) {
            hero_005003D0.f[0x11e] = 2.7f; hero_005003D0.f[0x127] = 20.0f; hero_005003D0.h[0x23e] = 1; hero_005003D0.f[0x122] = 0.5f; hero_005003D0.f[0x126] = 15.5f;
            hero_005003D0.f[0x128] = 20.0f; hero_005003D0.f[0x137] = 2.75f; hero_005003D0.f[0x136] = 2.7f; hero_005003D0.uh[0x274] = 8;
            hero_005003D0.f[0x13c] = 0.010000001f; hero_005003D0.f[0x139] = 1.0f; hero_005003D0.f[0x135] = 0.020000001f; hero_005003D0.f[0x11d] = 0.10000001f;
        }
        else if (hero_005003D0.i[0x971] == 0xa) {
            hero_005003D0.f[0x11e] = 1.9f; hero_005003D0.h[0x23e] = 4; hero_005003D0.f[0x122] = 0.6f; hero_005003D0.f[0x126] = 18.0f; hero_005003D0.f[0x127] = 29.0f;
            hero_005003D0.f[0x128] = 10.0f; hero_005003D0.f[0x137] = 1.95f; hero_005003D0.f[0x136] = 1.9f; hero_005003D0.uh[0x274] = 12;
            hero_005003D0.f[0x13c] = 0.0044f; hero_005003D0.b[0x4fe] = 1; hero_005003D0.uh[0x275] = 100; hero_005003D0.uh[0x27d] = 75;
            hero_005003D0.uh[0x27b] = 0x3a;
        }
        else if (hero_005003D0.i[0x971] == 0x10) {
            hero_005003D0.h[0x23e] = 4; hero_005003D0.f[0x11e] = 1.5f; hero_005003D0.f[0x122] = 0.8f; hero_005003D0.f[0x126] = 18.0f; hero_005003D0.f[0x127] = 30.0f;
            hero_005003D0.f[0x128] = 11.0f; hero_005003D0.f[0x137] = 1.55f; hero_005003D0.f[0x136] = 1.5f; hero_005003D0.uh[0x274] = 1;
            rumble_start_id(20, 0);
            hero_005003D0.f[0x137] = 0.9f; hero_005003D0.f[0x11e] = 0.4f; hero_005003D0.f[0x136] = 0.4f;
            if (hero_005003D0.f[0x61] < 0.40000004f && camera_setting_005003D0 != 2) {
                initialize_moby_transform_history(hero_005003D0.ptr[0x970], (char *)(hero_005003D0.b + 0x1b90));
                moby_trail_add((MobyTransformTrail *)(hero_005003D0.b + 0x1b90), 40, 2, 0.0f);
                moby_trail_add((MobyTransformTrail *)(hero_005003D0.b + 0x1b90), 20, 4, 0.0f);
                moby_trail_add((MobyTransformTrail *)(hero_005003D0.b + 0x1b90), 10, 6, 0.0f);
            }
            hero_005003D0.b[0x4fe] = 1; hero_005003D0.f[0x109] = 0.23000002f; hero_005003D0.f[0x13c] = 0.0034000003f; hero_005003D0.f[0x134] = 0.0176f;
            hero_005003D0.f[0x135] = 0.020000001f;
        }
        else if (hero_005003D0.i[0x971] == 0x1b) {
            hero_005003D0.f[0x11e] = 2.0f; hero_005003D0.h[0x23e] = 3; hero_005003D0.f[0x122] = 0.85f; hero_005003D0.f[0x126] = 20.0f;
            hero_005003D0.f[0x127] = 29.0f; hero_005003D0.f[0x128] = 19.0f; hero_005003D0.f[0x137] = 2.05f; hero_005003D0.f[0x136] = 2.0f;
            hero_005003D0.f[0x139] = 1.0f; hero_005003D0.f[0x13c] = 0.010000001f; hero_005003D0.uh[0x274] = 1; hero_005003D0.i[0x123] = 0;
            hero_005003D0.b[0x46f] = 1; hero_005003D0.b[0x25f0] = 1; hero_005003D0.b[0x25ed] = 1; hero_005003D0.b[0x4fe] = 1;
        }
        else if (hero_005003D0.i[0x971] == 0x48) {
            hero_005003D0.f[0x11e] = 1.55f; hero_005003D0.f[0x127] = 14.0f; hero_005003D0.h[0x23e] = 11; hero_005003D0.f[0x122] = 0.85f;
            hero_005003D0.f[0x126] = 8.0f; hero_005003D0.f[0x128] = 14.0f; hero_005003D0.f[0x137] = 1.59f; hero_005003D0.f[0x136] = 1.55f;
            hero_005003D0.uh[0x274] = 1; hero_005003D0.i[0x123] = 0; hero_005003D0.f[0x13c] = 0.0112000005f;
        }
        else if (hero_005003D0.i[0x971] == 0x11) {
            hero_005003D0.h[0x23e] = 7; hero_005003D0.f[0x122] = 0.6f; hero_005003D0.f[0x126] = 12.0f; hero_005003D0.f[0x127] = 20.0f;
            hero_005003D0.f[0x128] = 10.0f; hero_005003D0.uh[0x274] = 10;
            if (hero_005003D0.b[0x285e]) {
                f32 lim = 7.0f, w = hero_005003D0.f[0xa18];
                hero_005003D0.f[0x11a] = 0.09800001f; hero_005003D0.f[0x137] = 3.35f; hero_005003D0.f[0x136] = 3.3f;
                if (w > lim) {
                    f32 t = (w - lim) / 4.2f;
                    if (t > 0.7f) t = 0.7f;
                    t += 1.0f;
                    hero_005003D0.f[0x11a] = t * 0.09800001f;
                }
            } else {
                hero_005003D0.f[0x11a] = 0.034f; hero_005003D0.f[0x137] = 1.85f; hero_005003D0.f[0x136] = 1.8f;
            }
            hero_005003D0.b[0x46f] = 1; hero_005003D0.f[0x11e] = hero_005003D0.f[0x136];
            rumble_start_id(0x1b, 0);
            hero_005003D0.uh[0x27d] = 0x43; hero_005003D0.f[0x13c] = 0.011600001f; (*(u128_t *)(hero_005003D0.b + 0x4c0) = *(u128_t *)(hero_005003D0.b + 0x4b0));
            hero_005003D0.uh[0x142e] = 1; hero_005003D0.b[0x25e8] = 1; hero_005003D0.b[0x4fc] = 1;
        }
        else if (hero_005003D0.i[0x971] == 0xd) {
            hero_005003D0.h[0x23e] = 7; hero_005003D0.f[0x122] = 0.6f; hero_005003D0.f[0x126] = 26.0f; hero_005003D0.f[0x127] = 38.0f;
            hero_005003D0.f[0x128] = 18.0f; hero_005003D0.f[0x137] = 4.07f; hero_005003D0.uh[0x274] = 12; hero_005003D0.f[0x11e] = 4.0f;
            hero_005003D0.f[0x136] = 4.0f;
            rumble_start_id(20, 0);
            hero_005003D0.f[0x138] = 4.5f; hero_005003D0.uh[0x275] = 100; hero_005003D0.f[0x11d] = 0.038000003f; hero_005003D0.uh[0x27b] = 31;
            if (hero_005003D0.f[0x61] < 0.40000004f && camera_setting_005003D0 != 2) {
                initialize_moby_transform_history(hero_005003D0.ptr[0x970], (char *)(hero_005003D0.b + 0x1b90));
                moby_trail_add((MobyTransformTrail *)(hero_005003D0.b + 0x1b90), 40, 3, 0.0f);
                moby_trail_add((MobyTransformTrail *)(hero_005003D0.b + 0x1b90), 20, 5, 0.0f);
            }
            hero_005003D0.b[0x4fe] = 1;
        }
        else if (hero_005003D0.i[0x971] == 0xf) {
            hero_005003D0.f[0x11e] = 1.65f; hero_005003D0.h[0x23e] = 7; hero_005003D0.f[0x122] = 0.6f; hero_005003D0.f[0x126] = 50.0f;
            hero_005003D0.f[0x127] = 64.0f; hero_005003D0.f[0x128] = 28.0f; hero_005003D0.f[0x137] = 1.7f; hero_005003D0.f[0x136] = 1.65f;
            hero_005003D0.uh[0x274] = 4; hero_005003D0.f[0x138] = 4.5f; hero_005003D0.uh[0x275] = 0x6c; hero_005003D0.f[0x11d] = 0.06600001f;
            hero_005003D0.uh[0x27b] = 0x47; hero_005003D0.uh[0xe8] = 0x3a; hero_005003D0.b[0x46d] = 1;
            if (display_is_50hz) hero_005003D0.i[0x100] = 0x1c; else hero_005003D0.i[0x100] = 0x1d;
            hero_005003D0.i[0x101] = hero_005003D0.i[0x100] + 0x1e;
            hero_005003D0.f[0x102] = 29.0f;
            hero_005003D0.f[0x103] = 50.0f;
            hero_005003D0.u[0x104] = 0x48;
            hero_005003D0.ptr[0x105] = D_L01_001DBE58;
            hero_005003D0.b[0x4fe] = 1;

        }
        else if (hero_005003D0.i[0x971] == 0xe) {
            f32 h = hero_005003D0.f[0xcf], v = 0.7f;
            if (h < 2.0f) v = (2.5f - h) * 0.5f + v;
            hero_005003D0.f[0x11e] = v; hero_005003D0.h[0x23e] = -1; hero_005003D0.f[0x122] = 0.6f; hero_005003D0.f[0x126] = 32.0f; hero_005003D0.f[0x127] = 43.0f; hero_005003D0.f[0x128] = 19.0f; hero_005003D0.f[0x137] = v + 0.05f; hero_005003D0.f[0x136] = v; hero_005003D0.uh[0x274] = 12; hero_005003D0.f[0x139] = 1.0f; hero_005003D0.f[0x11d] = 0.095000006f; hero_005003D0.uh[0x27b] = 0x19;
        }
        else if (hero_005003D0.i[0x971] == 0xb) {
            hero_005003D0.f[0x11e] = 3.2f; hero_005003D0.h[0x23e] = 1; hero_005003D0.f[0x122] = 0.6f; hero_005003D0.f[0x126] = 18.0f; hero_005003D0.f[0x127] = 31.0f; hero_005003D0.f[0x128] = 24.0f; hero_005003D0.f[0x137] = 3.25f; hero_005003D0.f[0x136] = 3.2f; hero_005003D0.uh[0x274] = 12; hero_005003D0.f[0x138] = 4.5f; hero_005003D0.uh[0x27d] = 0x2a; hero_005003D0.f[0x139] = 1.0f; hero_005003D0.b[0x46f] = 1;
            hero_005003D0.f[0x125] = hero_yaw_back(8);
            (*(u128_t *)(hero_005003D0.b + 0x450) = *(u128_t *)(hero_005003D0.b + 0x0));
            hero_005003D0.i[0x129] = hero_strafe_side();
            hero_005003D0.f[0x124] = hero_005003D0.f[0x68];
            (*(u128_t *)(hero_005003D0.b + 0x440) = *(u128_t *)(hero_005003D0.b + 0x190));
            if (hero_005003D0.f[0x5d] > 0.030000001f) hero_005003D0.f[0x12a] = hero_005003D0.f[0x5d];
            else hero_005003D0.f[0x12a] = 0.0f;
            hero_005003D0.u[0x12b] = 0;
            hero_005003D0.b[0x4fc] = 1;
            if ((hero_005003D0.h[0xa1a] || (hero_005003D0.i[0x5ac] == 1 && pad_pressed_within(0x28, 2, 0, 0))) && hero_005003D0.f[0xa0e] > 0.3f) {
                hero_stick_move(0, hero_005003D0.f[0x6c]);

                hero_005003D0.f[0x124] = hero_005003D0.f[0x68];
                (*(u128_t *)(hero_005003D0.b + 0x440) = *(u128_t *)(hero_005003D0.b + 0x1420));
                hero_005003D0.f[0x12b] = 0.10000001f;
                hero_005003D0.b[0x4fd] = 1;
            } else hero_005003D0.b[0x4fd] = 0;
            hero_005003D0.b[0x4fe] = 1;
        }
        if (hero_005003D0.f[0x138] == 0.0f) hero_005003D0.f[0x138] = hero_005003D0.f[0x11e] * 1.5f;
        if (!animate) goto finish;
        if (hero_005003D0.i[0x971] == 0x7 || hero_005003D0.i[0x971] == 0x69) hero_anim_set(7, 1, -4.0f);
        else if (hero_005003D0.i[0x971] == 0x73) hero_anim_set(7, 0, 4.0f);
        else if (hero_005003D0.i[0x971] == 0x86) hero_anim_set(7, 0, 4.0f);
        else if (hero_005003D0.i[0x971] == 0x12) hero_anim_set(0x59, 1, -4.0f);
        else if (hero_005003D0.i[0x971] == 0x38) hero_anim_set(0x3e, 0, 3.0f);
        else if (hero_005003D0.i[0x971] == 0x6b) hero_anim_set(7, 0, 4.0f);
        else if (hero_005003D0.i[0x971] == 0x28) hero_anim_set(0x48, 4, 4.0f);
        else if (hero_005003D0.i[0x971] == 0x29) {
            s32 turn = 0x1e;
            if (angle_between(hero_005003D0.f[0x26], fast_atan2(hero_005003D0.f[0x15c] - hero_005003D0.f[0x16c], hero_005003D0.f[0x15d] - hero_005003D0.f[0x16d])) > 1.5707964f) turn = 0x1f;
            hero_anim_set(turn, 0, 4.0f);
        }
        else if (hero_005003D0.i[0x971] == 0x9) {
            index = (s32)hero_005003D0.f[0x306];
            animation_41 = 8;
            if (hero_sequence_passthrough(ratchet_moby[0x42]) == 4) animation_41 = D_L01_001DBE38[index];
            hero_anim_set(animation_41, 0, 4.0f);
        }
        else if (hero_005003D0.i[0x971] == 0x45) hero_anim_set(0x16, 5, 4.0f);
        else if (hero_005003D0.i[0x971] == 0x54) hero_anim_set(3, 5, 2.0f);
        else if (hero_005003D0.i[0x971] == 0xa) hero_anim_set(0x12, 0, 4.0f);
        else if (hero_005003D0.i[0x971] == 0x10) {
            if (hero_005003D0.i[0x975] == 4 || (hero_005003D0.i[0x974] == 4 && hero_005003D0.i[0x6e] < 6)) {
                hero_anim_set(0x26, 0, 7.0f);
                hero_005003D0.uh[0x23e] += 2;
            } else hero_anim_set(0x26, 0, 4.0f);
        }
        else if (hero_005003D0.i[0x971] == 0x1b) hero_anim_set(0x22, 2, 2.0f);
        else if (hero_005003D0.i[0x971] == 0x48) hero_anim_set(9, 0, 3.0f);
        else if (hero_005003D0.i[0x971] == 0x11) hero_anim_set(0x23, 2, 6.0f);
        else if (hero_005003D0.i[0x971] == 0xd) hero_anim_set(0x11, 0, 4.0f);
        else if (hero_005003D0.i[0x971] == 0xe) { hero_anim_set(0x16, 3, 6.0f); hero_005003D0.f[0x300] = 0.96000004f; }
        else if (hero_005003D0.i[0x971] == 0xf) hero_anim_set(0x15, 0, 4.0f);
        else if (hero_005003D0.i[0x971] == 0xb) {
            s32 a = hero_005003D0.i[0x129] + 0x1c;
            if (level_current_b[0xd]) {
                if (a == 0x1c) a = 0x1d;
                else if (a == 0x1d) a = 0x1c;
            }
            if (hero_005003D0.i[0x975] == 4) { hero_anim_set(a, 1, 3.0f); hero_005003D0.h[0x23e] = 1; }
            else hero_anim_set(a, 0, 4.0f);
        }
        goto finish;
    case 0x13: case 0x14: case 0x15: case 0x22: case 0x4d: case 0x88:
        if (hero_005003D0.h[0x1445] && hero_005003D0.i[0x971] == 0x15) {
            hero_005003D0.i[0x971] = hero_005003D0.i[0x974]; hero_005003D0.i[0x972] = old_state_type; hero_005003D0.i[0x6e] = hero_005003D0.i[0x976];
            return 0;
        }
        hero_005003D0.i[0x973] = 6;
        if (hero_005003D0.i[0x5ac] == 2 && (u32)(hero_005003D0.i[0x971] - 0x13) < 3) {
            if (usage_records[1].count < 0xFFFF) usage_records[1].count++;
            if (usage_records[1].maximum < (play_time_ticks * 5 + 2) / 6) usage_records[1].maximum = (play_time_ticks * 5 + 2) / 6;
            usage_records[1].levels = (usage_records[1].levels | (1u << level_current_005003D0)) | 0x80000000u;
            if (hero_005003D0.i[0x48a] == 0x7f && ammo_get(-1)) whip_throw();
            else wrench_throw();
            hero_005003D0.i[0x971] = hero_005003D0.i[0x974]; hero_005003D0.i[0x973] = hero_005003D0.i[0x975];
            return 0;
        }
        if (hero_005003D0.i[0x48a] == 0x7f && !ammo_get(-1)) {
            hero_005003D0.i[0x971] = hero_005003D0.i[0x974]; hero_005003D0.i[0x973] = hero_005003D0.i[0x975];
            return 0;
        }
        if (action != 0x88) hero_005003D0.u[0xa03] = 0;
        hero_005003D0.f[0x2f5] = 1.0f; hero_005003D0.i[0x2f2] = 0; hero_005003D0.u[0x2f1] = 0; hero_005003D0.uh[0x5ef] = 0;
        switch (hero_005003D0.i[0x971]) {
        case 0x14:
            if (usage_records[0].count < 0xFFFF) usage_records[0].count++;
            if (usage_records[0].maximum < (play_time_ticks * 5 + 2) / 6) usage_records[0].maximum = (play_time_ticks * 5 + 2) / 6;
            usage_records[0].levels = (usage_records[0].levels | (1u << level_current_005003D0)) | 0x80000000u;
            hero_005003D0.u[0xa03] = 0x50; hero_005003D0.h[0x5ee] = 4; hero_005003D0.i[0x98c] = 0;
            hero_auto_aim(8.0f, 1.0471976f, -1.0f); hero_005003D0.u[0x2f8] = 0;
            if (animate) {
                selected_14 = hero_005003D0.i[0x974] == 0xb && hero_005003D0.i[0x976] < 35 ? 14 : 9;
                ammo_use(-1, 1);
                D_L01_001DD67C = 1;
                hero_anim_set(0x28, 4, (f32)selected_14);
                animation_14 = hero_item_moby_in_slot(0);
                if (moby_is_wrench((u8 *)animation_14)) moby_anim_blend((u8 *)animation_14, 10, 4, selected_14 + 2);
            }
            goto finish;
        case 0x15:
            if (usage_records[1].count < 0xFFFF) usage_records[1].count++;
            if (usage_records[1].maximum < (play_time_ticks * 5 + 2) / 6) usage_records[1].maximum = (play_time_ticks * 5 + 2) / 6;
            usage_records[1].levels = (usage_records[1].levels | (1u << level_current_005003D0)) | 0x80000000u;
            hero_005003D0.h[0x5ee] = 3; hero_005003D0.i[0x98c] = 0;
            hero_auto_aim(14.0f, 0.5235988f, -1.0f);
            hero_005003D0.u[0x2fb] = hero_005003D0.u[0x2fb] == 0;
            if (hero_005003D0.h[0xa1a] || (hero_005003D0.i[0x5ac] == 1 && pad_pressed_within(0x28, 2, 0, 0))) {
                hero_005003D0.i[0x2f2] = 1; hero_005003D0.f[0x2f3] = hero_005003D0.f[0x26];
            }
            if (animate) {
                selected_15 = hero_005003D0.ptr[0x970][0x43] == 0x1A ? 2 : 4;
                if (hero_005003D0.i[0x974] == 0x1) selected_15 = 14;
                hero_anim_set(0x1A, 0, (f32)selected_15); hero_queue_sequence(6, 21);
            }
            goto finish;
        case 0x88:
            hero_005003D0.h[0x5ee] = 3;
            if (animate) {
                selected_83 = hero_005003D0.ptr[0x970][0x43] == 0x1A ? 2 : 8;
                if (hero_005003D0.i[0x974] == 0x1) selected_83 = 14;
                hero_anim_set(0x1A, 0, (f32)selected_83);
            }
            goto finish;
        case 0x13:
        {
        s32 *entry = hero_melee_attack_table[hero_005003D0.h[0x5ee]];
        hero_005003D0.i[0x98c] = 0; mode = 0;
        if ((hero_005003D0.i[0x974] == 0x13 && (f32)entry[2] > hero_005003D0.f[0x306]) ||
            (hero_005003D0.i[0x977] == 0x13 && hero_005003D0.i[0x6e] + hero_005003D0.i[0x976] < 22)) mode = (entry[1] + 1) % 3;
        }
        hero_005003D0.h[0x5ee] = mode;
        hero_auto_aim(5.0f, 0.7853982f, 0.7853982f);
        if (animate) {
            current = 0;
            if (mode == 0) { ammo_use(-1, 1); selected_13 = 4; D_L01_001DD67C = 1; }
            else if (mode == 1) { ammo_use(-1, 1); current = 2; D_L01_001DD67C = 1; selected_13 = 6; }
            else { ammo_use(-1, 1); current = 4; D_L01_001DD67C = 1; selected_13 = 6; }
            if (hero_005003D0.i[0x2f2] && mode < 2) {
                if (hero_005003D0.b[0x25f4]) angle_13 = hero_frame_yaw((hero_005003D0.b + 0xba0), 0);
                else angle_13 = angle_between(hero_005003D0.f[0x2f3], hero_005003D0.f[0x26]);
                selected_13 += (s32)(angle_13 * 1.5f);
            }
            current /= 2;
            hero_anim_set(mode + 0x17, current, (f32)selected_13);
            animation_13 = hero_item_moby_in_slot(0);
            if (moby_is_wrench((u8 *)animation_13)) moby_anim_blend_flags((u8 *)animation_13, mode + 3, current, selected_13, 0x10);
        }
        goto finish;
        case 0x4d: {
            s32 m4d;
            s32 *row = hero_melee_attack_table[hero_005003D0.h[0x5ee]];
            m4d = 0;
            if ((hero_005003D0.i[0x975] == 0x6 || (hero_005003D0.i[0x978] == 0x6 && (u32)(hero_005003D0.ptr[0x970][0x43] - 15) < 2)) &&
                row[0] == 0 && (f32)row[2] > hero_005003D0.f[0x306]) m4d = (row[1] + 1) % 2;
            hero_005003D0.h[0x5ee] = m4d + 7;
            hero_auto_aim(5.0f, 0.7853982f, 0.7853982f);
            if (animate) hero_anim_set(m4d + 0xF, 2, 3.0f);
            goto finish; }
        case 0x22:
            if (animate) hero_anim_set(0x29, 7, 7.0f);
            goto finish;
        }
        goto finish;
    case 0x72:
        hero_005003D0.i[0x973] = 6; hero_005003D0.uh[0x5ef] = 0;
        if (hero_005003D0.i[0x974] == 0x72) hero_005003D0.h[0x5ee] = hero_melee_attack_table[hero_005003D0.h[0x5ee]][1] == 0 ? 6 : 5;
        else hero_005003D0.h[0x5ee] = 5;
        {
            s32 kind = hero_melee_attack_table[hero_005003D0.h[0x5ee]][1];
            s32 still;
            u32 object;
            if (!animate) goto finish;
            still = kind == 0;
            hero_anim_set(kind + 0x17, still, 4.0f);
            object = hero_item_moby_in_slot(0);
            if (moby_is_wrench((u8 *)object)) moby_anim_blend((u8 *)object, kind + 0xC, still, 4);
        }
        goto finish;
    case 0x2a:
        hero_005003D0.i[0x973] = 15; hero_005003D0.uh[0x5ef] = 0;
        if (hero_005003D0.i[0x974] == 0x2a) hero_005003D0.h[0x5ee] = hero_005003D0.h[0x5ee] == 0; else hero_005003D0.h[0x5ee] = 0;
        if (!animate) goto finish;
        hero_anim_set(hero_005003D0.h[0x5ee] + 0x46, 0, 3.0f);
        {
            u32 object = hero_item_moby_in_slot(0);
            if (moby_is_wrench((u8 *)object)) moby_anim_blend((u8 *)object, hero_005003D0.h[0x5ee] + 0xC, 0, 3);
        }
        goto finish;
    case 0x7c:
        hero_005003D0.i[0x973] = 10; hero_005003D0.u[0xa03] = 0;
        hero_005003D0.f[0x2f4] = angle_add(hero_005003D0.f[0x26], 3.1415927f);
        vec_scale((hero_005003D0.b + 0xbb0), (hero_005003D0.b + 0x0), -1.0f); hero_005003D0.f[0x6d] = 0.18f;
        if (!animate) goto finish;
        hero_anim_set(0x27, 5, 7.0f); goto finish;
    case 0x16:
        hero_005003D0.u[0xa03] = 0; hero_005003D0.i[0x973] = 7;
        hero_scale_velocity(0.5f); rumble_start_id(18, 0);
        hero_005003D0.uh[0x107] = 0x25; (*(u128_t *)(hero_005003D0.b + 0xf0) = *(u128_t *)(hero_005003D0.b + 0x120)); vec_clamp_length((f32 *)(hero_005003D0.b + 0xf0), 0.14000002f);
        hit_44 = damage_queue_get(hero_005003D0.ptr[0x970], 1, 0);
        if (hit_44) hero_damage((s32)(*(f32 *)(hit_44 + 0x2C)));
        else hero_damage(1);
        hero_005003D0.uh[0xee] = 64;
        if (!animate) goto finish;
        hero_anim_set(0x10, 3, -3.0f);
        *(f32 *)(hero_005003D0.ptr[0x970] + 0x44) = hero_anim_blend_curves[hero_005003D0.i[0x304]][hero_005003D0.i[0x305]++];
        goto finish;
    case 0x91:
        hero_005003D0.i[0x973] = 7; hero_005003D0.u[0xa03] = 0; hero_scale_velocity(0.5f);
        hero_005003D0.b[0x25ed] = 1; rumble_start_id(18, 0);
        hit_45 = damage_queue_get(hero_005003D0.ptr[0x970], 8, 0);
        if (hit_45) hero_damage((s32)(*(f32 *)(hit_45 + 0x2C)));
        else hero_damage(1);
        hero_005003D0.uh[0xee] = 64;
        if (!animate) goto finish;
        hero_anim_set(0x74, 1, -3.0f);
        *(f32 *)(hero_005003D0.ptr[0x970] + 0x44) = hero_anim_blend_curves[hero_005003D0.i[0x304]][hero_005003D0.i[0x305]++];
        goto finish;
    case 0x6a:
        hero_005003D0.i[0x973] = 0x19; hero_005003D0.u[0xa03] = 0; hero_005003D0.i[0x6dc]++;
        hero_play_sound(7, 0);
        hero_005003D0.i[0xf0] = 0; hero_005003D0.u[0x6c] = 0; hero_005003D0.u[0x6d] = 0; hero_005003D0.i[0x45a] = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x58, 0, 7.0f); goto finish;
    case 0x7d:
        hero_005003D0.i[0x973] = 0x19; hero_005003D0.uh[0xf8] = 10000; hero_005003D0.u[0xa03] = 0;
        hero_play_sound(7, 0);
        hero_005003D0.i[0x45a] = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x58, 0, 7.0f); goto finish;
    case 0x7e:
        hero_005003D0.i[0x973] = 20; hero_005003D0.f[0xd5] = hero_005003D0.f[0xce]; hero_005003D0.uh[0xf8] = 10000;
        hero_005003D0.i[0xa14] = 0; hero_005003D0.u[0xa03] = 0; hero_play_sound(7, 0);
        if (!animate) goto finish;
        hero_anim_set(0x58, 0, 7.0f); goto finish;
    case 0x7f:
        hero_005003D0.i[0x973] = 20; hero_005003D0.uh[0xf8] = 10000; hero_005003D0.f[0xd5] = hero_005003D0.f[0xce];
        hero_005003D0.u[0xa03] = 0; hero_005003D0.i[0xa14] = 0;
        *(u128_t *)(hero_005003D0.ptr[0x2fe] + 0x10) = *(u128_t *)(hero_005003D0.b + 0x80);
        moby_play_sound(7, 0, hero_005003D0.ptr[0x2fe]);
        if (!animate) goto finish;
        hero_anim_set(0x11, 0, 7.0f); goto finish;
    case 0x3f:
        hero_005003D0.i[0x973] = 0; hero_005003D0.u[0xa03] = 0;
        if (hero_005003D0.b[0x147c] && hero_005003D0.h[0x1b6] == 0) { hero_change_state(0x4e, 1); return 0; }
        if (!animate) goto finish;
        hero_anim_set(hero_idle_sequence(0), 0, 7.0f); goto finish;
    case 0x4b:
        hero_005003D0.i[0x973] = 5; hero_005003D0.u[0xa03] = 0;
        if (hero_005003D0.f[0x5c] > 0.09f) hero_scale_velocity(0.09f / hero_005003D0.f[0x5c]);
        (*(u128_t *)(hero_005003D0.b + 0xf0) = *(u128_t *)(hero_005003D0.b + 0x110));
        if (!animate) goto finish;
        hero_anim_set(14, 0, 10.0f); goto finish;
    case 0x4f:
        hero_005003D0.i[0x973] = 0; hero_005003D0.u[0xa03] = 0; qzero(hero_005003D0.b + 0xf0);
        if (!animate) goto finish;
        hero_anim_set(0x20, 2, 3.0f); goto finish;
    case 0x41:
        hero_005003D0.i[0x973] = 2; (*(u128_t *)(hero_005003D0.b + 0xf0) = *(u128_t *)(hero_005003D0.b + 0x120)); hero_005003D0.f[0x281] = 0.0028000001f; hero_005003D0.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(4, 0, 7.0f); goto finish;
    case 0x44:
        hero_005003D0.i[0x973] = 2; hero_005003D0.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(4, 0, 7.0f); goto finish;
    case 0x4e:
        hero_005003D0.i[0x973] = 2; (*(u128_t *)(hero_005003D0.b + 0xf0) = *(u128_t *)(hero_005003D0.b + 0x120)); hero_005003D0.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(4, 0, 10.0f); goto finish;
    case 0x42:
        hero_005003D0.i[0x973] = 7; hero_005003D0.u[0xa03] = 0;
        hero_scale_velocity(0.5f);
        (*(u128_t *)(hero_005003D0.b + 0xf0) = *(u128_t *)(hero_005003D0.b + 0x120)); vec_clamp_length((f32 *)(hero_005003D0.b + 0xf0), 0.10000001f);
        damage_launch = damage_queue_get(hero_005003D0.ptr[0x970], 1, 0);
        if (damage_launch) hero_damage((s32)(*(f32 *)(damage_launch + 0x2C)));
        else hero_damage(1);
        hero_005003D0.uh[0x107] = 0x25;
        if (hero_005003D0.i[0xa14] <= 0) { hero_change_state(0x43, 1); rumble_start_id(18, 0); return 0; }
        rumble_start_id(18, 0);
        hero_005003D0.uh[0xee] = 0x2a;
        if (!animate) goto finish;
        hero_anim_set(6, 3, -3.0f);
        *(f32 *)(hero_005003D0.ptr[0x970] + 0x44) = hero_anim_blend_curves[hero_005003D0.i[0x304]][hero_005003D0.i[0x305]++];
        goto finish;
    case 0x40:
        if (hero_005003D0.b[0x147c] && hero_005003D0.h[0x1b6] == 0) { hero_change_state(0x4e, 1); return 0; }
        hero_005003D0.i[0x973] = 1; hero_005003D0.u[0xa03] = 0;
        hero_005003D0.f[0x6d] = vec_length_xy((hero_005003D0.b + 0x120));
        if (hero_005003D0.i[0x974] == 0x3) hero_005003D0.u[0x6d] = 0;
        if (hero_005003D0.i[0x975] == 0x0) hero_005003D0.f[0x6d] = vec_length_xy((hero_005003D0.b + 0x160));
        hero_005003D0.b[0x3ec] = 0; hero_005003D0.b[0x3ef] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x19, 0, 7.0f); goto finish;
    case 0x43:
        hero_005003D0.i[0x973] = 20; (*(u128_t *)(hero_005003D0.b + 0x160) = *(u128_t *)(hero_005003D0.b + 0x120)); hero_005003D0.i[0xa14] = 0; hero_005003D0.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(5, 2, 3.0f); goto finish;
    case 0x46:
        hero_005003D0.i[0x973] = 3; hero_005003D0.u[0xa03] = 13;
        hero_005003D0.f[0x14b] = 0.0048f; hero_005003D0.f[0x14c] = hero_005003D0.f[0x22];
        if (hero_005003D0.i[0x975] == 0x4) { hero_005003D0.f[0x14b] = hero_005003D0.f[0x13c]; hero_005003D0.f[0x14c] = hero_005003D0.f[0x118]; }
        if (!animate) goto finish;
        hero_anim_set(8, 14, 6.0f); goto finish;
    case 0x47:
        hero_005003D0.i[0x973] = 3; hero_005003D0.u[0xa03] = 13;
        if (!animate) goto finish;
        hero_anim_set(10, 0, 5.0f); goto finish;
    case 0x49:
        hero_005003D0.i[0x973] = 3; hero_005003D0.u[0xa03] = 13;
        if (!animate) goto finish;
        hero_anim_set(11, 0, 5.0f); goto finish;
    case 0x4a:
        hero_005003D0.i[0x973] = 3; hero_005003D0.u[0xa03] = 13;
        if (!animate) goto finish;
        hero_anim_set(12, 0, 5.0f); goto finish;
    case 0x51:
        hero_005003D0.i[0x973] = 0; hero_005003D0.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(1, 0, 12.0f); goto finish;
    case 0x59:
        hero_005003D0.i[0x973] = 0; hero_005003D0.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x12, 0, 6.0f); hero_queue_sequence(12, 19); goto finish;
    case 0x57:
        hero_005003D0.i[0x973] = 2; (*(u128_t *)(hero_005003D0.b + 0xf0) = *(u128_t *)(hero_005003D0.b + 0x120)); hero_005003D0.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x15, 0, 10.0f); goto finish;
    case 0x58:
        hero_005003D0.i[0x973] = 9; qzero(hero_005003D0.b + 0xf0); hero_005003D0.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(1, 0, 6.0f); goto finish;
    case 0x53:
        hero_005003D0.i[0x973] = 2; hero_005003D0.u[0xa03] = 0; hero_005003D0.f[0x280] = 0.0088f; hero_005003D0.f[0x281] = 0.0028000001f;
        (*(u128_t *)(hero_005003D0.b + 0xf0) = *(u128_t *)(hero_005003D0.b + 0x120));
        if (!animate) goto finish;
        hero_anim_set(0x15, 0, 6.0f); goto finish;
    case 0x52:
        hero_005003D0.i[0x973] = 1; hero_005003D0.u[0xa03] = 0;
        hero_005003D0.f[0x6d] = vec_length_xy((hero_005003D0.b + 0x120));
        if (hero_005003D0.f[0x6d] > 0.10000001f) hero_005003D0.f[0x6d] = 0.10000001f;
        hero_005003D0.b[0x3ec] = 0;
        if (!animate) goto finish;
        hero_anim_set(5, 0, 7.0f); goto finish;
    case 0x56:
        hero_005003D0.i[0x973] = 20; (*(u128_t *)(hero_005003D0.b + 0x160) = *(u128_t *)(hero_005003D0.b + 0x120)); hero_005003D0.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x14, 0, 10.0f); goto finish;
    case 0x55:
        hero_005003D0.i[0x973] = 7; hero_005003D0.u[0xa03] = 0;
        hero_scale_velocity(0.5f);
        (*(u128_t *)(hero_005003D0.b + 0xf0) = *(u128_t *)(hero_005003D0.b + 0x120)); vec_clamp_length((f32 *)(hero_005003D0.b + 0xf0), 0.10000001f);
        damage_knock = damage_queue_get(hero_005003D0.ptr[0x970], 1, 0);
        if (damage_knock) hero_damage((s32)(*(f32 *)(damage_knock + 0x2C)));
        else hero_damage(1);
        hero_005003D0.uh[0xee] = 64;
        if (!animate) goto finish;
        hero_anim_set(0x13, 3, -3.0f);
        *(f32 *)(hero_005003D0.ptr[0x970] + 0x44) = hero_anim_blend_curves[hero_005003D0.i[0x304]][hero_005003D0.i[0x305]++];
        goto finish;
    case 0x3e:
        hero_005003D0.i[0x973] = 15; hero_005003D0.u[0xa03] = 0;
        if (!hero_005003D0.i[0x178]) {
            if (hero_005003D0.ptr[0x199]) { hero_damage((s32)(*(f32 *)(hero_005003D0.ptr[0x199] + 0x2C))); hero_005003D0.ptr[0x199] = 0; }
            else hero_damage(1);
        }
        hero_play_sound(20, 0);
        if (hero_005003D0.i[0xa14] < 1) {
            knock_yaw = angle_add(fast_atan2(hero_005003D0.f[0x3c], hero_005003D0.f[0x3d]), 3.1415927f);
            knock_yaw = angle_add(knock_yaw, rand_range_signed(0.5235988f, 0.61086524f));
            hero_005003D0.f[0x48] = fast_cos(knock_yaw) * (hero_005003D0.f[0x179] * 0.7f);
            hero_005003D0.f[0x49] = fast_sin(knock_yaw) * (hero_005003D0.f[0x179] * 0.7f); hero_005003D0.f[0x4a] = 0.09f;
            if (hero_005003D0.i[0x178] > 12 && hero_005003D0.i[0xa14] < 2) hero_005003D0.i[0xa14] = 2;
            hero_005003D0.ptr[0x970][0xA8] = 255; hero_change_state(0x16, 1); hero_005003D0.uh[0xfa] = 0x7d; hero_005003D0.uh[0xe8] = 0x3a;
            return 0;
        }
        hero_005003D0.uh[0xee] = 64; hero_005003D0.f[0x18f] = 0.050000004f;
        if (hero_005003D0.f[0x188] > 0.050000004f) hero_005003D0.f[0x188] = 0.050000004f;
        qzero(hero_005003D0.b + 0xf0); hero_005003D0.u[0x185] = 0; qzero(hero_005003D0.b + 0x110);
        hero_005003D0.f[0x3e] = 0.22000001f; hero_005003D0.f[0x4a] = 0.22000001f;
        if (!animate) goto finish;
        hero_anim_set(0x10, 2, -3.0f); goto finish;
    case 0x1c:
        hero_005003D0.i[0x973] = 9; hero_005003D0.b[0x25ed] = 1; hero_005003D0.u[0xa03] = 0;
        hero_anim_set(hero_idle_sequence(0), 0, 8.0f); goto finish;
    case 0x1d:
        hero_005003D0.u[0xa03] = 0x51; hero_005003D0.i[0x973] = 0;
        if (hero_sequence_passthrough(hero_005003D0.ptr[0x970][0x42]) == hero_idle_sequence(0)) goto finish;
        hero_anim_set(hero_idle_sequence(0), 0, 4.0f); goto finish;
    case 0x1e:
        hero_005003D0.i[0x973] = 9; hero_005003D0.u[0xa03] = 0;
        hero_anim_set(hero_idle_sequence(0), 0, 8.0f); goto finish;
    case 0x74:
        hero_005003D0.i[0x973] = 9; hero_005003D0.b[0x25ed] = 1; hero_005003D0.u[0xa03] = 0;
        hero_fire_stop();
        if (!animate) goto finish;
        hero_anim_set(hero_idle_sequence(0), 0, 8.0f); goto finish;
    case 0x31:
        hero_005003D0.i[0x973] = 9; hero_005003D0.u[0xa03] = 0; hero_005003D0.b[0x25e8] = 1;
        hero_005003D0.b[0x25ee] = 1; hero_005003D0.b[0x25ed] = 1; clear_moby_transform_history((void *)(hero_005003D0.b + 0x1ce0));
        if (!animate) goto finish;
        hero_anim_set(hero_idle_sequence(0), 0, -1.0f); goto finish;
    case 0x7a:
        hero_005003D0.i[0x973] = 9; hero_005003D0.u[0xa03] = 0; hero_005003D0.b[0x25e8] = 1; hero_005003D0.b[0x25ed] = 1; qzero(hero_005003D0.b + 0xf0);
        if (!animate) goto finish;
        hero_anim_set(11, 0, -1.0f); goto finish;
    case 0x37:
        hero_005003D0.i[0x973] = 9; hero_005003D0.b[0x25e8] = 1; hero_005003D0.b[0x25ed] = 1;
        hero_anim_set(0x3f, 2, 7.0f);
        { u8 *a = hero_005003D0.ptr[0x480]; if (moby_is_wrench(a)) moby_anim_blend(a, 11, 2, 11); }
        goto finish;
    case 0x64: case 0x65:
        hero_005003D0.i[0x973] = 24; hero_005003D0.b[0x25ed] = 1;
        clear_moby_transform_history((void *)(hero_005003D0.b + 0x1ce0)); hero_fire_stop();
        if (animate) hero_anim_set(hero_idle_sequence(0), 0, -1.0f);
        goto finish;
    default:
        goto finish;
    }
finish:
    if (wasGliding && !hero_005003D0.b[0x25e8]) hero_005003D0.i[0x993] = 1;
    if (wasFlag && !hero_005003D0.b[0x25e7]) hero_005003D0.i[0x993] = 1;
    if (hero_005003D0.i[0x975] == 0x1A && hero_005003D0.i[0x973] != hero_005003D0.i[0x975] && hero_005003D0.i[0x98d]) hero_005003D0.i[0x993] = 1;
    if (hero_005003D0.h[0x1b4] == 0 && hero_005003D0.i[0x49e] == 0xD && hero_005003D0.i[0x98d]) hero_005003D0.i[0x994] = 1;
    if ((u32)(hero_005003D0.i[0x973] - 13) > 2 && (hero_005003D0.i[0x971] != 6 || hero_005003D0.i[0x974] != 0x24) &&
        hero_005003D0.i[0x49e] == 0xE && hero_005003D0.i[0x98d]) hero_005003D0.i[0x994] = 1;
    if (hero_005003D0.i[0x973] == 20) { hero_fire_stop(); hero_005003D0.b[0x25ed] = 1; }
    if ((!hero_hand_blocks_firing() || hero_005003D0.i[0x973] == 18) &&
        (hero_005003D0.f[0xd4] < camera_transform_005003D0.f8 || hero_005003D0.i[0x973] == 0)) camera_transform_005003D0.i450 = 0;
    if (hero_005003D0.i[0x973] != hero_005003D0.i[0x975]) hero_sounds_stop();
    hero_005003D0.i[0x6e] = 0;
    hero_005003D0.u[0x70] = 0;
    if (hero_005003D0.i[0x973] != hero_005003D0.i[0x975]) hero_005003D0.u[0x6f] = 0;
    hero_005003D0.u[0x71] = 0;
    return 1;
}
/* localdecomp:end func_L01_005003D0 */

/* localdecomp:start func_L01_00504E38 */
extern u8 hero_body_kind[];
extern void hero_change_state_00504E38(s32, s32);

/* Changes the hero to the idle state of his current body: 0 for Ratchet, 63 for Clank, 81 for
   the disguise; other bodies are left alone. A non-zero flag passes change mode 2 instead of 1. */
void hero_change_to_idle(s32 override)
{
    s32 mode;

    mode = 1;
    if (override != 0) {
        mode = 2;
    }
    switch (hero_body_kind[0]) {
    case 0:
        hero_change_state_00504E38(0, mode);
        break;
    case 3:
        hero_change_state_00504E38(81, mode);
        break;
    case 1:
        hero_change_state_00504E38(63, mode);
        break;
    }
}
/* localdecomp:end func_L01_00504E38 */

/* localdecomp:start func_L01_00504EC0 */
extern void hero_fire_stop(void);

/* From state types 0, 2 and 3, with the stick below 0.7 and the flag at +0x25E9 freshly set,
   stops firing and changes the hero to state 0x22 (the glove throw). Returns 1 when it did. */
s32 hero_glove_throw_check(void) {
    u8 *ratchet = ((u8 *)&hero);
    s32 state_type = *(s32 *)(ratchet + 0x25C4);

    if (state_type != 2 && state_type != 3 && state_type != 0) {
        return 0;
    }
    if (ratchet[0x25E9] == 0) {
        return 0;
    }
    if (*(s32 *)(ratchet + 0x1D8) >= 5) {
        return 0;
    }
    if (*(f32 *)(ratchet + 0x2838) < 0.7f) {
        if (ratchet[0x25EC] != 0) {
            return 0;
        }
        hero_fire_stop();
        *(s32 *)(ratchet + 0xE84) = 2;
        hero_change_state_00504E38(0x22, 1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00504EC0 */

/* localdecomp:start func_L01_00504F70 */
extern HeroStrafeView hero;
extern s32 underwater_loop_sound_on[];
extern void hero_change_state_00504E38(s32 a0, s32 a1);

/* When the hero is in the underwater state type (17) but more than 0.4 above the water surface,
   changes him to state 6 and returns 1. */
s32 hero_leave_water(void) {
    u8 *ratchet = ((u8 *)&hero);
    if (*(s32 *)(ratchet + 9676) != 17) {
        return 0;
    }
    if (!(*(f32 *)(ratchet + 848) + 0.4f < *(f32 *)(ratchet + 136))) {
        return 0;
    }
    underwater_loop_sound_on[0] = 0;
    hero_change_state_00504E38(6, 1);
    return 1;
}
/* localdecomp:end func_L01_00504F70 */

/* localdecomp:start func_L01_00504FE0 */
typedef struct {
    u8 pad0[0x88];
    f32 feet;              /* 0x88: pos.z, the height of his feet */
    u8 pad8C[0xF8 - 0x8C];
    f32 intended_vel_z;    /* 0xF8 */
    u8 padFC[0x118 - 0xFC];
    f32 vel_z;             /* 0x118 */
    u8 pad11C[0x23C - 0x11C];
    s32 drown_counter;     /* 0x23C */
    u8 pad240[0x350 - 0x240];
    f32 surface;           /* 0x350: the water's surface under him */
    u8 pad354[0x46E - 0x354];
    u8 past_apex;          /* 0x46E: the jump is on its way down */
    u8 pad46F[0x1476 - 0x46F];
    u8 water;              /* 0x1476: water under him */
    u8 pad1477[0x25C0 - 0x1477];
    s32 body_moby;         /* 0x25C0 */
    s32 state;             /* 0x25C4 */
    s32 substate;          /* 0x25C8 */
    s32 state_type;        /* 0x25CC */
    u8 pad25D0[0x2848 - 0x25D0];
    f32 depth;             /* 0x2848: the surface less the floor */
    u8 pad284C[0x2850 - 0x284C];
    s32 health;            /* 0x2850 */
} HeroWaterEntryView;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} V_504FE0;
extern s32 frame_counter; /* the frame counter */
extern f32 coll_hit_point_l01[]; /* the last probe's hit point */
extern void hero_vertical_probe_points(V_504FE0 *from, V_504FE0 *to, s32 a2, f32 length, f32 height);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern s32 collision_hit_material(void);
extern s32 hero_play_sound(s32 a0, s32 a1);
extern s32 hero_change_state(s32, s32);

/* from rac2-decomp's func_L00_002C8E10 */
/* hero_enter_water: puts a hero in water into surface idle (54), or surfaces one rising under
   it; every 16 frames, a hero over ground he can't stand on under the water sinks (51). */
s32 hero_enter_water(void) {
    s32 gets_in;
    f32 slack;
    V_504FE0 from;
    V_504FE0 to;
    f32 length;

    if ((*(HeroWaterEntryView *)&hero).state == 121 || (*(HeroWaterEntryView *)&hero).state == 108) {
        return 0;
    }
    gets_in = 0;
    if ((*(HeroWaterEntryView *)&hero).water != 0) {
        if ((*(HeroWaterEntryView *)&hero).state_type == 17) {
            /* under water: surfaces rising within 0.4 u of the top */
            if ((*(HeroWaterEntryView *)&hero).substate != 1 && (*(HeroWaterEntryView *)&hero).vel_z > 0.0f &&
                (*(HeroWaterEntryView *)&hero).surface - 0.4f < (*(HeroWaterEntryView *)&hero).feet) {
                gets_in = 1;
            }
        } else if ((*(HeroWaterEntryView *)&hero).state_type != 18 && (*(HeroWaterEntryView *)&hero).state_type != 3) {
            /* 0.2 u of slack, or this frame's fall and 0.07 u */
            slack = 0.2f;
            if (slack < __builtin_fabsf((*(HeroWaterEntryView *)&hero).intended_vel_z) + 0.07f) {
                slack = __builtin_fabsf((*(HeroWaterEntryView *)&hero).intended_vel_z) + 0.07f;
            }
            /* falling with his feet about 0.45 u under in water over 0.8 u deep */
            if (__builtin_fabsf((*(HeroWaterEntryView *)&hero).surface - ((*(HeroWaterEntryView *)&hero).feet + 0.45f)) < slack &&
                ((*(HeroWaterEntryView *)&hero).state_type != 4 || (*(HeroWaterEntryView *)&hero).past_apex != 0) &&
                (*(HeroWaterEntryView *)&hero).depth > 0.8f && (*(HeroWaterEntryView *)&hero).vel_z < 0.0f) {
                gets_in = 1;
            }
            /* or more than 0.8 u under */
            if ((*(HeroWaterEntryView *)&hero).feet < (*(HeroWaterEntryView *)&hero).surface - 0.8f &&
                ((*(HeroWaterEntryView *)&hero).state_type != 4 || (*(HeroWaterEntryView *)&hero).past_apex != 0)) {
                gets_in = 1;
            }
        }
    }
    /* a clamp whose result nothing reads (rac2's func_L00_002C8E10 has it too, with a call) */
    slack = 0.27f;
    if (slack < __builtin_fabsf((*(HeroWaterEntryView *)&hero).intended_vel_z) + 0.07f) {
        slack = __builtin_fabsf((*(HeroWaterEntryView *)&hero).intended_vel_z) + 0.07f;
    }
    /* a water jump back down, 0.7 u under */
    if ((*(HeroWaterEntryView *)&hero).state == 18 && (*(HeroWaterEntryView *)&hero).past_apex != 0 &&
        (*(HeroWaterEntryView *)&hero).feet < (*(HeroWaterEntryView *)&hero).surface - 0.7f) {
        gets_in = 1;
    }
    if ((*(HeroWaterEntryView *)&hero).state_type != 17 && (*(HeroWaterEntryView *)&hero).state_type != 18 &&
        (*(HeroWaterEntryView *)&hero).state_type != 7 && (*(HeroWaterEntryView *)&hero).state != 18 &&
        (frame_counter & 0xF) == 0) {
        length = 4.0f;
        if (frame_counter % 63 == 0) {
            length = 16.0f;
        }
        hero_vertical_probe_points(&from, &to, 0, length, 1.3f);
        if (coll_line(&from, &to, 2, (*(HeroWaterEntryView *)&hero).body_moby, 0) != 0 && collision_hit_material() == 0) {
            from.z = coll_hit_point_l01[2] - 0.01f;
            if (coll_line(&from, &to, 2, (*(HeroWaterEntryView *)&hero).body_moby, 0) == 0) {
                if ((*(HeroWaterEntryView *)&hero).state_type == 20 || (*(HeroWaterEntryView *)&hero).health == 0) {
                    hero_change_state_00504E38(108, 1);
                } else {
                    hero_change_state_00504E38(51, 1);
                }
                return 1;
            }
        }
    }
    if (gets_in != 0) {
        if ((*(HeroWaterEntryView *)&hero).state_type == 20 || (*(HeroWaterEntryView *)&hero).health == 0) {
            if (((s32 (*)(s32, s32))hero_change_state)(108, 3) != 0) {
                (*(HeroWaterEntryView *)&hero).drown_counter = 58;
            }
        } else {
            hero_change_state_00504E38(54, 1);
        }
        hero_play_sound(3, 0);
    }
    return gets_in;
}
/* localdecomp:end func_L01_00504FE0 */

/* localdecomp:start func_L01_00505380 */
/* The bob's fabs is the game's fabs_asm (include/vu0.h). */
#include "vu0.h"
typedef struct {
    u8 pad0[0x88];
    f32 pos_z;
    u8 pad8C[0x1B8 - 0x8C];
    s32 state_timer;
    u8 pad1BC[0x350 - 0x1BC];
    f32 water_height;
    u8 pad354[0x720 - 0x354];
    f32 bob;
    f32 bob_rate;
    u8 pad728[0x72C - 0x728];
    f32 float_height;
    f32 float_rate;
    u8 pad734[0x9BC - 0x734];
    f32 bob_spring_rate;
    u8 pad9C0[0x25C4 - 0x9C0];
    s32 state;
    u8 pad25C8[0x25D4 - 0x25C8];
    s32 prev_state_type;
    u8 pad25D8[0x25E0 - 0x25D8];
    s32 prev_state_type_b;
    u8 critter_mode;
} HeroSurfaceFloatView;
extern f32 approach_float(f32 *value, f32 target, f32 step);

/* hero_surface_float: sets the hero's height on the surface: a tracked surface height
   (spring 0.0389, 0.432) less 0.12, plus a bobbing offset with its own rate. */
void hero_surface_float(void) {
    if ((*(HeroSurfaceFloatView *)&hero).state_timer > 8 || (*(HeroSurfaceFloatView *)&hero).bob < 0.0f ||
        (*(HeroSurfaceFloatView *)&hero).prev_state_type == 17 || (*(HeroSurfaceFloatView *)&hero).prev_state_type_b == 17) {
        if ((*(HeroSurfaceFloatView *)&hero).state == 53) {
            /* the surface swim springs the bob to 0 */
            game_spring(&(*(HeroSurfaceFloatView *)&hero).bob, 0.0f, &(*(HeroSurfaceFloatView *)&hero).bob_spring_rate,
                              0.0432000011f, 0.432000041f, 0.0300000012f);
            (*(HeroSurfaceFloatView *)&hero).bob_rate = 0.0f;
        } else {
            /* a damped spring: stiffness 0.0072, damping 0.054 */
            f32 rate = (*(HeroSurfaceFloatView *)&hero).bob_rate;
            f32 bob = (*(HeroSurfaceFloatView *)&hero).bob;
            rate -= bob * 0.00720000034f + rate * 0.0540000051f;
            (*(HeroSurfaceFloatView *)&hero).bob_rate = rate;
            if (fabs_asm(bob) < 0.00100000005f && rate < 9.99999975e-05f) {
                (*(HeroSurfaceFloatView *)&hero).bob_rate = 0.0f;
            }
        }
    }
    (*(HeroSurfaceFloatView *)&hero).bob += (*(HeroSurfaceFloatView *)&hero).bob_rate;
    if ((*(HeroSurfaceFloatView *)&hero).state == 53 && (*(HeroSurfaceFloatView *)&hero).bob > 0.0f) {
        if ((*(HeroSurfaceFloatView *)&hero).bob_rate > 0.0f) {
            (*(HeroSurfaceFloatView *)&hero).bob_rate = 0.0f;
        }
        approach_float(&(*(HeroSurfaceFloatView *)&hero).bob, 0.0f, 0.0140000004f); /* sinks 0.014 a tick */
    }
    if ((*(HeroSurfaceFloatView *)&hero).state != 0x81 && (*(HeroSurfaceFloatView *)&hero).state != 0x50) {
        game_spring(&(*(HeroSurfaceFloatView *)&hero).float_height, (*(HeroSurfaceFloatView *)&hero).water_height,
                          &(*(HeroSurfaceFloatView *)&hero).float_rate, 0.0388800018f, 0.432000041f, 0.0f);
    }
    /* the feet rest 0.12 u under the surface (0.05 as Clank) */
    if ((*(HeroSurfaceFloatView *)&hero).critter_mode == 0) {
        (*(HeroSurfaceFloatView *)&hero).pos_z = (*(HeroSurfaceFloatView *)&hero).float_height + -0.119999997f + (*(HeroSurfaceFloatView *)&hero).bob;
    } else {
        (*(HeroSurfaceFloatView *)&hero).pos_z = (*(HeroSurfaceFloatView *)&hero).float_height + -0.0500000007f + (*(HeroSurfaceFloatView *)&hero).bob;
    }
}
/* localdecomp:end func_L01_00505380 */

/* localdecomp:start func_L01_005055A0 */
/* Hero button checks for the aquatos levels (08, 27). `equipped_gun` is a two-word pair: [1] is read through the
 * symbol+4 macro load (lui form). The `hero_005055A0`.234 test's empty-looking else (k = 0, dead) is what keeps cse's path from
 * running past it into the switch, so the hero base is rebuilt before `old` as in retail. */
extern char hero_005055A0[];
extern u8 *hero_pad_005055A0;
extern s32 equipped_gun[2];
extern s32 hero_attack_buffer_ticks;
__asm__(".extern D_L01_001DBCFC, 4");
extern u8 item_owned_1d[];
extern u8 camera_setting[];
extern u8 hero_melee_attack_table_005055A0[];

s32 pad_button_for(s32 a0, s32 a1);
s32 moby_is_wrench(u8 *object);
void wrench_throw(void);
void whip_throw(void);
s32 func_L01_004EC598(void);


extern void hero_fire_anim(s32);

/* Checks the attack button against the held item and starts the matching attack state or throw:
   the wrench (9), the Plasma Whip (0x7F), items 0xB and 0x1E. Returns 1 when the state timer
   dropped, which means a new state began. */
s32 hero_attack_start(void) {
    s32 sp0;
    s32 sp4;
    s32 item_in_hand;
    s32 attack_button;
    s32 old_state_timer;
    u8 *weapon_moby;
    u8 *attack_data;
    u8 *whip_attack_data;
    s32 whip_press_window;
    s32 whip_clamped_window;
    s32 press_window;
    s32 held_buttons;
    s32 clamped_window;
    s32 z;
    s32 z2;
    s32 k;
    f32 lim;

    if ((((struct { u8 pad[0x25ED]; u8 v; } *)(hero_005055A0))->v) != 0) {
        if ((((struct { u8 pad[0x1228]; s32 v; } *)(hero_005055A0))->v) != 9) {
            return 0;
        }
        if ((((struct { u8 pad[0x368]; s16 v; } *)(hero_005055A0))->v) != 1) {
            return 0;
        }
    }
    if ((((struct { u8 pad[0x25E4]; u8 v; } *)(hero_005055A0))->v) != 0) {
        return 0;
    }
    if ((((struct { u8 pad[0x1200]; u8 * v; } *)(hero_005055A0))->v) == 0) {
        return 0;
    }
    if ((((struct { u8 pad[0x121A]; u8 v; } *)(hero_005055A0))->v) != 0) {
        return 0;
    }
    if ((((struct { u8 pad[0x1224]; s32 v; } *)(hero_005055A0))->v) != 2) {
        return 0;
    }
    item_in_hand = (((struct { u8 pad[0x1228]; s32 v; } *)(hero_005055A0))->v);
    attack_button = (((struct { u8 pad[0x1210]; s32 v; } *)(hero_005055A0))->v);
    if (camera_setting[0] != 0 && (attack_button & 0x20)) {
        attack_button |= 8;
    }
    if ((((struct { u8 pad[0x234]; s32 v; } *)(hero_005055A0))->v) != 0) {
        if (attack_button & 0x80) {
            attack_button |= 0x20;
        }
    } else {
        k = 0;
    }
    old_state_timer = (((struct { u8 pad[0x1B8]; s32 v; } *)(hero_005055A0))->v);
    switch (item_in_hand) {
    case 9:
        if ((((struct { u8 pad[0x147C]; u8 v; } *)(hero_005055A0))->v) != 0) {
            break;
        }
        if ((((struct { u8 pad[0x1E0]; s16 v; } *)(hero_005055A0))->v) != 0) {
            break;
        }
        if ((u32)(((struct { u8 pad[0x25CC]; s32 v; } *)(hero_005055A0))->v) < 2 || ((((struct { u8 pad[0x25CC]; s32 v; } *)(hero_005055A0))->v) == 4 && (((struct { u8 pad[0x46C]; u8 v; } *)(hero_005055A0))->v) != 0)) {
            if (pad_pressed_within(attack_button, 8, (s32)&sp0, 0) == 0) {
                break;
            }
            weapon_moby = (((struct { u8 pad[0x1200]; u8 * v; } *)(hero_005055A0))->v);
            if (weapon_moby == 0) {
                break;
            }
            if (moby_is_wrench(weapon_moby) == 0) {
                break;
            }
            if (weapon_moby[0x20] != 0) {
                break;
            }
            if ((held_buttons = (((struct { u8 pad[0x1A0]; s32 v; } *)(hero_pad_005055A0))->v), (((struct { u8 pad[0x16B0]; s32 v; } *)(hero_005055A0))->v) == 0 ? held_buttons & pad_button_for(8, 0) : held_buttons & 0xA) == 0) {
                if (((((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) != 1 && (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) != 0x1D) || (((struct { u8 pad[0x1B8]; s32 v; } *)(hero_005055A0))->v) < 0x12) {
                    hero_change_state(0x13, 1);
                    break;
                }
            }
            if (((((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) != 1 && (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) != 0x1D) || (((struct { u8 pad[0x1B8]; s32 v; } *)(hero_005055A0))->v) < 0x12) {
                hero_change_state(0x15, 1);
                break;
            }
            wrench_throw();
            break;
        }
        if (((((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 7 || (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 9 || (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 0xF || (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 0xA
             || (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 0xD || (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 8 || (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 6
             || ((((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 0xE && 32.0f < (((struct { u8 pad[0xC18]; f32 v; } *)(hero_005055A0))->v))
             || ((((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 0xB && (((((struct { u8 pad[0x4A4]; s32 v; } *)(hero_005055A0))->v) != 3 && 18.0f < (((struct { u8 pad[0xC18]; f32 v; } *)(hero_005055A0))->v))
                                             || (*(s32 *)(hero_005055A0 + 0x4A4) == 3 && 20.0f < (((struct { u8 pad[0xC18]; f32 v; } *)(hero_005055A0))->v))))
             || (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 0x2C || (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 0x11)
            && (((struct { u8 pad[0x1B8]; s32 v; } *)(hero_005055A0))->v) >= 9) {
            k = 0xC;
            if ((((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 0xB || (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 0xE) {
                k = 0xF;
            }
            if (pad_pressed_within(attack_button, k, 0, 0) == 0) {
                break;
            }
            if (((((struct { u8 pad[0x46E]; u8 v; } *)(hero_005055A0))->v) == 0 ? 0.1f < (((struct { u8 pad[0x33C]; f32 v; } *)(hero_005055A0))->v) : 0.57f < (((struct { u8 pad[0x33C]; f32 v; } *)(hero_005055A0))->v))
                || ((((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 8 && 0.57f < (((struct { u8 pad[0x33C]; f32 v; } *)(hero_005055A0))->v))) {
                if ((((struct { u8 pad[0x69C]; s32 v; } *)(hero_005055A0))->v) == 0) {
                    hero_change_state(0x14, 1);
                }
            } else {
                hero_change_state(0x13, 1);
            }
            break;
        }
        if ((((struct { u8 pad[0x25CC]; s32 v; } *)(hero_005055A0))->v) != 6) {
            break;
        }
        attack_data = hero_melee_attack_table_005055A0 + (((struct { u8 pad[0xBDC]; s16 v; } *)(hero_005055A0))->v) * 0x2C;
        if ((((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 0x15 && (((struct { u8 pad[0x1B8]; s32 v; } *)(hero_005055A0))->v) >= 0x1A && (((struct { u8 pad[0x121A]; u8 v; } *)(hero_005055A0))->v) == 0) {
            if ((((struct { u8 pad[0xC0C]; s32 v; } *)(hero_005055A0))->v) != 0) {
                break;
            }
            if ((f32)(((struct { u8 pad[0x10]; s32 v; } *)(attack_data))->v) <= (((struct { u8 pad[0xC18]; f32 v; } *)(hero_005055A0))->v)
                && (held_buttons = (((struct { u8 pad[0x1A0]; s32 v; } *)(hero_pad_005055A0))->v), (((struct { u8 pad[0x16B0]; s32 v; } *)(hero_005055A0))->v) == 0 ? held_buttons & pad_button_for(8, 0) : held_buttons & 0xA)
                && pad_pressed_within(attack_button, 0xC, 0, 0) != 0) {
                hero_change_state(0x15, 1);
                break;
            }
        }
        if ((((struct { u8 pad[0xC0C]; s32 v; } *)(hero_005055A0))->v) != 0) {
            break;
        }
        if ((z = (((struct { u8 pad[0x121A]; u8 v; } *)(hero_005055A0))->v)) != 0) {
            break;
        }
        if (!((f32)(((struct { u8 pad[0x10]; s32 v; } *)(attack_data))->v) <= (((struct { u8 pad[0xC18]; f32 v; } *)(hero_005055A0))->v))) {
            break;
        }
        press_window = ((s32)(((struct { u8 pad[0xC18]; f32 v; } *)(hero_005055A0))->v) - (((struct { u8 pad[0xC]; s32 v; } *)(attack_data))->v)) * 2;
        clamped_window = 1;
        if (press_window > z) {
            clamped_window = press_window;
        }
        if (clamped_window > 12) {
            clamped_window = 12;
        }
        if (pad_pressed_within(attack_button, clamped_window, 0, 0) == 0) {
            break;
        }
        hero_change_state((held_buttons = (((struct { u8 pad[0x1A0]; s32 v; } *)(hero_pad_005055A0))->v), (((struct { u8 pad[0x16B0]; s32 v; } *)(hero_005055A0))->v) == 0 ? held_buttons & pad_button_for(8, 0) : held_buttons & 0xA) ? 0x15 : 0x13, 1);
        break;
    case 0x7F:
        if ((((struct { u8 pad[0x147C]; u8 v; } *)(hero_005055A0))->v) != 0) {
            break;
        }
        if ((u32)(((struct { u8 pad[0x25CC]; s32 v; } *)(hero_005055A0))->v) < 2 || ((((struct { u8 pad[0x25CC]; s32 v; } *)(hero_005055A0))->v) == 4 && (((struct { u8 pad[0x46C]; u8 v; } *)(hero_005055A0))->v) != 0)) {
            if (pad_pressed_within(attack_button, 8, (s32)&sp4, 0) == 0) {
                break;
            }
            weapon_moby = (((struct { u8 pad[0x1200]; u8 * v; } *)(hero_005055A0))->v);
            if (weapon_moby == 0) {
                break;
            }
            if (moby_is_wrench(weapon_moby) == 0) {
                break;
            }
            if (weapon_moby[0x20] != 0) {
                break;
            }
            if (((((struct { u8 pad[0x1A0]; s32 v; } *)(hero_pad_005055A0))->v) & pad_button_for(8, 0)) == 0) {
                if (((((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) != 1 && (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) != 0x1D) || (((struct { u8 pad[0x1B8]; s32 v; } *)(hero_005055A0))->v) < 0x12) {
                    hero_change_state(0x13, 1);
                    break;
                }
            }
            if (((((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) != 1 && (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) != 0x1D) || (((struct { u8 pad[0x1B8]; s32 v; } *)(hero_005055A0))->v) < 0x12) {
                hero_change_state(0x15, 1);
                break;
            }
            whip_throw();
            break;
        }
        if (((((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 7 || (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 9 || (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 8 || (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 6
             || ((((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 0xE && 32.0f < (((struct { u8 pad[0xC18]; f32 v; } *)(hero_005055A0))->v))
             || ((((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 0xB && (((((struct { u8 pad[0x4A4]; s32 v; } *)(hero_005055A0))->v) != 3 && 18.0f < (((struct { u8 pad[0xC18]; f32 v; } *)(hero_005055A0))->v))
                                             || (*(s32 *)(hero_005055A0 + 0x4A4) == 3 && 20.0f < (((struct { u8 pad[0xC18]; f32 v; } *)(hero_005055A0))->v))))
             || (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 0x2C || (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 0x11)
            && (((struct { u8 pad[0x1B8]; s32 v; } *)(hero_005055A0))->v) >= 9) {
            k = 0xC;
            if ((((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 0xB || (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 0xE) {
                k = 0xF;
            }
            if (pad_pressed_within(attack_button, k, 0, 0) == 0) {
                break;
            }
            if (((((struct { u8 pad[0x46E]; u8 v; } *)(hero_005055A0))->v) == 0 ? 0.1f < (((struct { u8 pad[0x33C]; f32 v; } *)(hero_005055A0))->v) : 0.57f < (((struct { u8 pad[0x33C]; f32 v; } *)(hero_005055A0))->v))
                || ((((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 8 && 0.57f < (((struct { u8 pad[0x33C]; f32 v; } *)(hero_005055A0))->v))) {
                if ((((struct { u8 pad[0x69C]; s32 v; } *)(hero_005055A0))->v) == 0) {
                    hero_change_state(0x14, 1);
                }
            } else {
                hero_change_state(0x13, 1);
            }
            break;
        }
        if ((((struct { u8 pad[0x25CC]; s32 v; } *)(hero_005055A0))->v) != 6) {
            break;
        }
        whip_attack_data = hero_melee_attack_table_005055A0 + (((struct { u8 pad[0xBDC]; s16 v; } *)(hero_005055A0))->v) * 0x2C;
        if ((((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 0x15 && (((struct { u8 pad[0x1B8]; s32 v; } *)(hero_005055A0))->v) >= 0x1A && (((struct { u8 pad[0x121A]; u8 v; } *)(hero_005055A0))->v) == 0) {
            if ((((struct { u8 pad[0xC0C]; s32 v; } *)(hero_005055A0))->v) != 0) {
                break;
            }
            if ((f32)(((struct { u8 pad[0x10]; s32 v; } *)(whip_attack_data))->v) <= (((struct { u8 pad[0xC18]; f32 v; } *)(hero_005055A0))->v)
                && ((((struct { u8 pad[0x1A0]; s32 v; } *)(hero_pad_005055A0))->v) & pad_button_for(8, 0))
                && pad_pressed_within(attack_button, 0xC, 0, 0) != 0) {
                hero_change_state(0x15, 1);
                break;
            }
        }
        if ((((struct { u8 pad[0xC0C]; s32 v; } *)(hero_005055A0))->v) != 0) {
            break;
        }
        if ((z2 = (((struct { u8 pad[0x121A]; u8 v; } *)(hero_005055A0))->v)) != 0) {
            break;
        }
        if (!((f32)(((struct { u8 pad[0x10]; s32 v; } *)(whip_attack_data))->v) <= (((struct { u8 pad[0xC18]; f32 v; } *)(hero_005055A0))->v))) {
            break;
        }
        whip_press_window = ((s32)(((struct { u8 pad[0xC18]; f32 v; } *)(hero_005055A0))->v) - (((struct { u8 pad[0xC]; s32 v; } *)(whip_attack_data))->v)) * 2;
        whip_clamped_window = 1;
        if (whip_press_window > z2) {
            whip_clamped_window = whip_press_window;
        }
        if (whip_clamped_window > 12) {
            whip_clamped_window = 12;
        }
        if (pad_pressed_within(attack_button, whip_clamped_window, 0, 0) == 0) {
            break;
        }
        if ((((struct { u8 pad[0x1A0]; s32 v; } *)(hero_pad_005055A0))->v) & pad_button_for(8, 0)) {
            hero_change_state(0x15, 1);
        } else {
            hero_change_state(0x13, 1);
        }
        break;
    case 0xB: {
        s32 state_type;
        s32 press_frames;
        if (attack_button != 0) {
            press_frames = 0xE;
        } else {
            press_frames = 0xE;
        }
        if ((((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 0x27 && ((((struct { u8 pad[0xA5E]; s16 v; } *)(hero_005055A0))->v) != 0 || (((struct { u8 pad[0xA28]; s32 v; } *)(hero_005055A0))->v) != 0)) {
            if (pad_pressed_within(attack_button, press_frames, 0, 0) != 0 || (((((struct { u8 pad[0x1A0]; s32 v; } *)(hero_pad_005055A0))->v) & attack_button) && (((struct { u8 pad[0x1220]; s32 v; } *)(hero_005055A0))->v) >= 0xD)) {
                hero_change_state(0x28, 1);
                break;
            }
        }
        state_type = (((struct { u8 pad[0x25CC]; s32 v; } *)(hero_005055A0))->v);
        if ((u32)state_type < 2 || state_type == 0xC || state_type == 4 || state_type == 2 || state_type == 0x1E || state_type == 5
            || ((((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 0x28 && (((struct { u8 pad[0x1B8]; s32 v; } *)(hero_005055A0))->v) >= 5) || (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) == 0x1D) {
            if (pad_pressed_within(attack_button, press_frames, 0, 0) == 0 && (((((struct { u8 pad[0x1A4]; s32 v; } *)(hero_pad_005055A0))->v) & attack_button) == 0 || (((struct { u8 pad[0x1220]; s32 v; } *)(hero_005055A0))->v) < 0xD)) {
                break;
            }
            if ((((struct { u8 pad[0xA5E]; s16 v; } *)(hero_005055A0))->v) != 0) {
                if ((((struct { u8 pad[0xA28]; s32 v; } *)(hero_005055A0))->v) != 0) {
                    if ((((struct { u8 pad[0xA58]; f32 v; } *)(hero_005055A0))->v) < (((struct { u8 pad[0xA44]; f32 v; } *)(hero_005055A0))->v)) {
                        (((struct { u8 pad[0xA28]; s32 v; } *)(hero_005055A0))->v) = 0;
                    } else {
                        (((struct { u8 pad[0xA5E]; s16 v; } *)(hero_005055A0))->v) = 0;
                    }
                }
                if ((((struct { u8 pad[0xA5E]; s16 v; } *)(hero_005055A0))->v) != 0 && (((struct { u8 pad[0x206]; s16 v; } *)(hero_005055A0))->v) == 0 && (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) != 0x2B) {
                    hero_change_state(0x2B, 1);
                    break;
                }
            }
            if ((((struct { u8 pad[0xA28]; s32 v; } *)(hero_005055A0))->v) != 0 && (((struct { u8 pad[0x206]; s16 v; } *)(hero_005055A0))->v) == 0) {
                hero_change_state(0x23, 1);
                break;
            }
            if ((((struct { u8 pad[0xA94]; s32 v; } *)(hero_005055A0))->v) != 0) {
                hero_change_state(0x8F, 1);
                break;
            }
            if ((((struct { u8 pad[0xAC4]; s32 v; } *)(hero_005055A0))->v) != 0) {
                (((struct { u8 pad[0xACC]; s32 v; } *)(hero_005055A0))->v) = 1;
                hero_fire_anim(0x12);
            }
        }
        break;
    }
    case 0x1E:
        if ((((struct { u8 pad[0x25E4]; u8 v; } *)(hero_005055A0))->v) != 0) {
            break;
        }
        if (func_L01_004EC598() == 0) {
            break;
        }
        if (pad_pressed_within(attack_button, 6, 0, 0) == 0) {
            break;
        }
        if (equipped_gun[0] != 0x1E) {
            break;
        }
        if ((((struct { u8 pad[0xAA]; s16 v; } *)((((struct { u8 pad[0x1200]; u8 * v; } *)(hero_005055A0))->v)))->v) != 0x1D7E) {
            break;
        }
        if ((((struct { u8 pad[0x288C]; s16 v; } *)(hero_005055A0))->v) != 0) {
            break;
        }
        (((struct { u8 pad[0x2888]; s16 v; } *)(hero_005055A0))->v) = 1;
        (((struct { u8 pad[0x288C]; s16 v; } *)(hero_005055A0))->v) = 0x12;
        (((struct { u8 pad[0x288A]; s16 v; } *)(hero_005055A0))->v) = 1;
        break;
    }
    if ((((struct { u8 pad[0x1B8]; s32 v; } *)(hero_005055A0))->v) == old_state_timer && item_owned_1d[0] != 0 && equipped_gun[1] == 0x1D
        && (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) != 0x1D && (((struct { u8 pad[0x25C4]; s32 v; } *)(hero_005055A0))->v) != 1
        && ((((struct { u8 pad[0x210]; unsigned long v; } *)(hero_005055A0))->v) & 0xFFFFFFFF00000000UL) == 0) {
        timer_tick(&hero_attack_buffer_ticks);
        if (hero_attack_buffer_ticks != 0) {
            if ((u32)(((struct { u8 pad[0x25CC]; s32 v; } *)(hero_005055A0))->v) < 2 || (((struct { u8 pad[0x25CC]; s32 v; } *)(hero_005055A0))->v) == 0xC
                || (((((struct { u8 pad[0x25CC]; s32 v; } *)(hero_005055A0))->v) == 2 || (((struct { u8 pad[0x25CC]; s32 v; } *)(hero_005055A0))->v) == 4) && (((struct { u8 pad[0x360]; s32 v; } *)(hero_005055A0))->v) != 0)) {
                if (((((struct { u8 pad[0x1A0]; s32 v; } *)(hero_pad_005055A0))->v) & pad_button_for(8, 0)) && ((((struct { u8 pad[0x1A4]; s32 v; } *)(hero_pad_005055A0))->v) & pad_button_for(8, 0))) {
                    hero_change_state(0x80, 1);
                }
            }
        }
        if ((((struct { u8 pad[0x1A4]; s32 v; } *)(hero_pad_005055A0))->v) & pad_button_for(8, 0)) {
            hero_attack_buffer_ticks = 0xC;
        }
    }
    return (((struct { u8 pad[0x1B8]; s32 v; } *)(hero_005055A0))->v) < old_state_timer;
}
/* localdecomp:end func_L01_005055A0 */

/* localdecomp:start func_L01_00506298 */
extern HeroStrafeView hero;
extern s32 pad_pressed_within(s32, s32, s32, s32);


extern s32 pad_button_for(s32, s32);
extern s32 hero_flip_window(void);
extern s32 pad_pressed_together(s32, s32, s32, s32, s32);
extern s32 hero_strafe_side(void);
extern void hero_change_state_00504E38(s32, s32);
extern S_00502368 *hero_pad;

/* Starts a jump if the jump button was pressed within the given number of frames: state 11
   (probably a flip) when crouching (probably with a stick direction) or strafing hard sideways
   or back, otherwise the plain jump, state 7, unless flips_only is set. Returns 1 when a state
   was started. */
s32 hero_walk_jump(s32 press_frames, s32 flips_only) {
    u8 press_info[16];
    s32 flip_window;
    if (((s32 (*)(s32, s32, void *, s32))pad_pressed_within)(pad_button_for(64, 0), press_frames, press_info, 0) == 0) {
        return 0;
    }
    flip_window = hero_flip_window();
    if ((hero_pad->w1A0 & pad_button_for(8, 0)) && flip_window > 0
        && pad_pressed_together(pad_button_for(64, 0), 0x1F000, press_frames + flip_window, flip_window, 0) != 0) {
        hero_change_state_00504E38(11, 1);
        return 1;
    }
    if (((*(G_00502368 *)&hero).h1434 != 0 || ((*(G_00502368 *)&hero).w16B0 == 1 && ((s32 (*)(s32, s32, void *, s32))pad_pressed_within)(40, 2, 0, 0) != 0))
        && (*(G_00502368 *)&hero).f2838 > 0.9f && hero_strafe_side() != 2) {
        hero_change_state_00504E38(11, 1);
        return 1;
    }
    if (flips_only != 0) {
        return 0;
    }
    hero_change_state_00504E38(7, 1);
    return 1;
}
/* localdecomp:end func_L01_00506298 */
