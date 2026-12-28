#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/variants/levels/shared/hero/hero_probe_wall_and_drop.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "structs/aquatos_records.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/globals_camera.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_hero.h"
#include "structs/hero_types.h"

typedef union {
    vu0_q pos;
    Vec4f v;
} Q_4FB8C8;
typedef struct {
    u8 pad0[28];
    s32 cuboid;
    f32 range;
} SwingNodePvars;
typedef struct {
    u8 unk_00[16];
    vu0_q pos;
    u8 unk_20[17];
    u8 b49;
    u8 p50;
    u16 h52;
    u8 p54[116];
    s16 h170;
} SwingTargetMoby;
typedef struct {
    u8 unk_00[128];
    vu0_q v128;
    u8 unk_90[8];
    float f152;
    u8 unk_9C[1360];
    float f1516;
    u8 unk_5F0[1184];
    SwingTargetMoby *target;
    s32 found;
    u8 unk_A98[6964];
    s32 state_type;
} HeroSwingTargetView;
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
    s32 substate;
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


/* localdecomp:start func_L01_004FE668 */
extern struct Hero hero_short;
extern struct CollResult coll_result;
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
    if (hero_short.tilt_disabled != 0) return;
    hero_move_step();
    if (frame_counter % 3 == 0) {
        hero_short.wall_height = 4.0f;
        hero_short.unk_2A4[0] = 0;
        hero_short.unk_2A4[1] = 0;
        if (hero_wall_probe(&hero_short.wall_height, 0.7f, 4.0f)) {
            hero_short.wall_normal_pitch = fast_atan2(coll_result.normal.z, vec_length_xy(((f32 *)&coll_result.normal)));
            if ((s32)coll_result.moby) {
                hero_short.unk_2A4[1] = 1;
                if (moby_is_class_500_to_540((s32)coll_result.moby)) hero_short.unk_2A4[0] = 1;
            }
        }
    }
    if (frame_counter % 5 == 0) {
        s32 hit;
        f32 distance, forward_offset;
        hero_short.wall_valid = 0;
        hero_short.wall_distance = 0.0f;
        if (hero_short.ground_frames == 0) return;
        hero_point_local(ray_top, 1.1f, 0.0f, 1.0f, 1);
        hero_point_local(ray_bottom, 1.1f, 0.0f, -20.0f, 1);
        if (ray_bottom[2] < 0.5f) ray_bottom[2] = 0.5f;
        distance = 20.0f;
        hit = coll_line(ray_top, ray_bottom, 2, (s32)hero_short.body_moby, 0);
        if (hit) distance = vec_distance(ray_top, ((f32 *)&coll_result.pos));
        if (!hit || 3.0f < distance) {
            forward_offset = -0.4f;
            do {
                hero_point_local(probe, forward_offset + 1.1f, 0.0f, 0.0f, 1);
                if (!coll_sphere_push(probe, 2, 0, hero_short.radius)) {
                    hero_short.wall_valid = 1;
                    if (!hit) hero_short.wall_distance = 20.0f;
                    else hero_short.wall_distance = distance;
                    hero_short.wall_clearance = hero_short.radius + forward_offset;
                    if (hero_short.wall_clearance < 0.0f) hero_short.wall_clearance = 0.0f;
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


typedef struct {
    u8 pad0[0x80];
    union { vu0_q q; f32 f[4]; } unk_80;
    u8 pad90[0x40];
    vu0_q unk_D0;
    vu0_q unk_E0;
    vu0_q intended_velocity;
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
    s32 unk_230;
    s32 unk_234;
    s32 unk_238;
    u8 pad23C[0xB4];
    vu0_q unk_2F0;
    u8 pad300[0x3C];
    f32 unk_33C;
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
    s16 unk_1434;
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
    f32 unk_2824;
    f32 unk_2828;
    u8 pad282C[0x24];
    s32 unk_2850;
    u8 pad2854[0x10];
    f32 unk_2864;
    u8 pad2868[0x24];
    s16 unk_288C;
    u8 pad288E[0x3A];
    u8 unk_28C8;
    u8 unk_28C9;
} S_004CD998;
extern struct Hero hero_004FE920;
extern struct Pad *hero_pad_004FE920;
extern s32 level_current;
extern s32 game_mode_current;
extern f32 screen_fade_level;
extern f32 D_L01_001DF958;
extern HeroTimersUpdateVidcomicView player_bolts;
extern u8 camera_setting[];
extern u8 bolt_grabber_v2_owned[];
extern u8 *target_mobys[];
extern HeroUpdateTimersView D_L01_002F4390[];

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
    struct Moby *moby;
    s32 timer;
    s32 i;
    s32 sample_count;

    if (hero_004FE920.tilt_disabled == 0) {
        hero_update_tilt();
    }
    (hero_004FE920.state_timer)++;
    (hero_004FE920.state_type_frames)++;
    (hero_004FE920.substate_frames)++;
    (hero_004FE920.anim_frames_played)++;
    timer_tick_short(&hero_004FE920.land_lockout);
    timer_tick_short(&hero_004FE920.invulnerable_frames);
    timer_tick_short(&hero_004FE920.item_unlock_timer);
    timer_tick_short(&hero_004FE920.thruster_wait);
    timer_tick_short(&hero_004FE920.jump_lockout_timer);
    timer_tick_short(&hero_004FE920.no_dive_timer);
    timer_tick(&(*(S_004CD998 *)&hero_004FE920).unk_1D4);
    timer_tick_short(&hero_004FE920.unk_210);
    timer_tick_short(&hero_004FE920.no_grab_timer);
    timer_tick_short(&hero_004FE920.unk_1F4);
    timer_tick_short(&hero_004FE920.unk_1F6);
    timer_tick_short(&hero_004FE920.zipline_lockout);
    timer_tick_short(&hero_004FE920.grapple_lockout_timer);
    timer_tick_short(&hero_004FE920.no_cap_timer);
    timer_tick_short(&hero_004FE920.idle_anim_delay);
    timer_tick_short(&hero_004FE920.walk_jump_window);
    timer_tick_short(&hero_004FE920.fidget_cooldown);
    timer_tick_short(&hero_004FE920.unk_200);
    timer_tick_short(&hero_004FE920.unk_20E);
    timer_tick_short(&hero_004FE920.timer);
    timer_tick_short(&hero_004FE920.unk_214);
    timer_tick_short(&hero_004FE920.unk_212);
    timer_tick_short(&hero_004FE920.unk_1FC);
    timer_tick_short(&hero_004FE920.unk_216);
    timer_tick_short(&hero_004FE920.rumble_timer);
    timer_tick_short(&hero_004FE920.unk_218);
    timer_tick_short(&hero_004FE920.unk_1F2);
    timer_tick_short(&hero_004FE920.unk_21A);
    timer_tick_short(&hero_004FE920.unk_21C);
    timer_tick_short(&hero_004FE920.unk_1DE);
    timer_tick_short(&hero_004FE920.unk_1E6);
    timer_tick_short(&hero_004FE920.unk_222);
    timer_tick_short(&hero_004FE920.unk_224);
    timer_tick_short(&hero_004FE920.unk_226);
    timer_tick_short(&hero_004FE920.unk_22C);
    timer_tick(&hero_004FE920.giant_clank);
    timer_tick(&hero_004FE920.look_lockout);

    if (level_current == 2 || level_current == 4) {
        hero_004FE920.no_dive_timer = 8;
    }
    if (hero_004FE920.health <= 0 && hero_004FE920.giant_clank >= 2) {
        hero_004FE920.giant_clank = 1;
    }
    if (hero_004FE920.giant_clank >= 2) {
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        hero_004FE920.unk_25E6 = 1;
        hero_004FE920.unk_28C9 = 1;
    }
    timer = hero_004FE920.giant_clank;
    if (timer == 250 || timer == 200 || timer == 150 || timer == 100 || timer == 50 || timer == 1) {
        class_sound_play(1, 0, hero_004FE920.body_moby, 0x1F8);
        if (hero_004FE920.giant_clank == 1) {
            player_bolts.unk_40 = player_bolts.unk_78;
            hero_mesh_swap(0);
            hero_004FE920.unk_28C9 = 0;
        }
    }
    if (game_mode_in_cutscene() != 0 && hero_004FE920.giant_clank != 0) {
        player_bolts.unk_40 = player_bolts.unk_78;
        hero_mesh_swap(0);
        hero_004FE920.unk_28C9 = 0;
        hero_004FE920.giant_clank = 1;
    }
    timer = hero_004FE920.bolt_mult_timer;
    if (timer == 250 || timer == 200 || timer == 150 || timer == 100 || timer == 50 || timer == 1) {
        if (challenge_mode_active() == 0) {
            class_sound_play(1, 0, hero_004FE920.body_moby, 0x1F7);
        }
    }
    if (game_mode_current != 4) {
        timer_tick(&hero_004FE920.bolt_mult_timer);
    }
    if (hero_004FE920.bolt_mult_timer == 0) {
        hero_004FE920.bolt_mult_exp = 0;
    } else {
        hud_bolts_show(0x96);
    }
    if (!(hero_pad_004FE920->held & pad_button_for(4, 0))) {
        hero_004FE920.unk_20C = 0;
    }
    if (hero_004FE920.unk_21C != 0) {
        hero_queue_glow_draw();
    }
    if (hero_004FE920.firing != 0) {
        ((*(S_004CD998 *)&hero_004FE920).counter)++;
    } else {
        (*(S_004CD998 *)&hero_004FE920).counter = 0;
    }
    if (camera_setting[0] != 0 && (hero_004FE920.item_slots[0].fire_button & 0x20)) {
        hero_004FE920.item_slots[0].fire_button |= 8;
    } else {
        hero_004FE920.item_slots[0].fire_button &= ~8;
    }
    if (hero_004FE920.guise_timer != 0 && timer_tick_short(&hero_004FE920.guise_timer) != 0
        && hero_004FE920.health != 0 && game_mode_current == 0 && hero_004FE920.gravity_boots_on == 0) {
        if (hero_004FE920.body_kind == 3) {
            hero_restore_character(0);
            if (pad_pressed_within(0x80, 0xF, 0, 0) != 0) {
                hero_004FE920.unk_25E6 = 1;
            }
        } else {
            hero_guise_spawn();
        }
    }
    if (hero_pad_004FE920->hands_off_stick != 0) {
        hero_004FE920.stick_held_frames = 0;
        (hero_004FE920.stick_idle_frames)++;
    } else {
        (hero_004FE920.stick_held_frames)++;
        hero_004FE920.stick_idle_frames = 0;
    }
    if (hero_004FE920.gravity_mode != 0 && hero_004FE920.state_type == 0 && hero_004FE920.ground_frames != 0
        && hero_004FE920.speed_own_a < 0.002f && hero_004FE920.carried_distance < 0.002f) {
        *(vu0_q *)&hero_004FE920.pos = *(vu0_q *)&hero_004FE920.saved_pos;
    }
    if (hero_004FE920.lockon_strafing != 0) {
        hero_004FE920.idle_time = 0;
    } else if (hero_004FE920.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0) {
        hero_004FE920.idle_time = 0;
    } else {
        (hero_004FE920.idle_time)++;
    }
    if (game_mode_current == 0) {
        if (screen_fade_level > 0.0f) {
            (hero_004FE920.unk_22A)++;
        } else {
            hero_004FE920.unk_22A = 0;
        }
        if (hero_004FE920.unk_22A > 100) {
            screen_fade_level = 0.0f;
            hero_004FE920.unk_22A = 0;
        }
        if (D_L01_001DF958 > 0.0f) {
            (hero_004FE920.unk_228)++;
        } else {
            hero_004FE920.unk_228 = 0;
        }
        if (hero_004FE920.unk_228 > 100) {
            hero_004FE920.unk_228 = 0;
            D_L01_001DF958 = 0.0f;
        }
    }
    if (hero_004FE920.unk_224 != 0 && hero_004FE920.item_slots[0].item == 9) {
        /* Held item 9 is the wrench. Qualifying mobys within about 15 units get a damage entry,
           pushed away from the hero; they are checked on staggered frames. */
        for (i = 0; (moby = target_mobys[i]) != 0; i++) {
            if (moby_is_class_500_to_540((s32)moby) != 0
                || (moby != 0 && (u8 *)moby->pclass != 0 && moby->pclass->kind == 0x16)) {
                if (moby->oclass != 0x1F8) {
                    if ((frame_counter & 7) == (((s32)moby >> 8) & 7) || rand_below(4) == 0) {
                        if (vec_distance_squared(&*(vu0_q *)&hero_004FE920.pos, &moby->position) < 236.23689f) {
                            vec_sub_ab(&motion, &moby->position, &*(vu0_q *)&hero_004FE920.pos);
                            vec_set_length(&motion, &motion, 1.7f);
                            damage_queue_add(moby, hero_004FE920.body_moby, 0x8000000, &*(vu0_q *)&hero_004FE920.pos, &motion, 1.0f);
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        timer_tick((s32 *)&D_L01_002F4390[i]);
    }
    hero_004FE920.unk_2864 = 9999.0f;
    if (hero_004FE920.state != 0x31 && hero_004FE920.air_frames != 0
        && hero_up_component(&*(vu0_q *)&hero_004FE920.intended_vel) < -0.0001f) {
        /* With a full history, average the last 8 steps: barely moving while the intended motion
           points down counts as stuck. */
        if (hero_004FE920.pos_history_count == 0x20) {
            sample_count = 8;
            qzero(&motion);
            for (i = 0; i < sample_count; i++) {
                s32 newer = (hero_004FE920.pos_history_next - i + 31) % 32;
                s32 older = (hero_004FE920.pos_history_next - i + 30) % 32;
                vec_sub_ab(&step, &(*(S_004CD998 *)&hero_004FE920).position_history[newer], &(*(S_004CD998 *)&hero_004FE920).position_history[older]);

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
    if (hero_004FE920.body_kind == 1) {
        hero_point_local((f32 *)&*(vu0_q *)&hero_004FE920.pickup_point, 0.0f, 0.0f, 0.4f, 1);
    } else {
        hero_point_local((f32 *)&*(vu0_q *)&hero_004FE920.pickup_point, 0.0f, 0.0f, 0.7f, 1);
    }
    if ((frame_counter & 3) == 0) {
        if (hero_004FE920.body_kind == 1) {
            hero_004FE920.pickup_reach = 2.125f;
            hero_004FE920.pickup_reach_up = 1.25f;
        } else if (bolt_grabber_v2_owned[0] != 0) {
            hero_004FE920.pickup_reach = 17.0f;
            hero_004FE920.pickup_reach_up = 4.5f;
        } else {
            hero_004FE920.pickup_reach = 8.7f;
            hero_004FE920.pickup_reach_up = 3.0f;
        }
    }
    if (hero_004FE920.vehicle_moby == 0) {
        if (hero_004FE920.ground_clearance < 4.0f) {
            *(vu0_q *)&hero_004FE920.body_center = *(vu0_q *)&hero_004FE920.ground_point;
            hero_raise_along_up(&*(vu0_q *)&hero_004FE920.body_center, &*(vu0_q *)&hero_004FE920.body_center, 0.5f);
        } else {
            *(vu0_q *)&hero_004FE920.body_center = *(vu0_q *)&hero_004FE920.pickup_point;
        }
    }
    if (hero_004FE920.pos.z < 1.0f) {
        hero_death_done();
    }
}
/* localdecomp:end func_L01_004FE920 */

/* localdecomp:start func_L01_004FF3D0 */
extern f32 vec_length(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void game_spring(f32 *value, f32 target, f32 *rate, f32 gain, f32 damping, f32 cap);


/*
 * Eases the hero away from the point while he is nearly still: when he is closer to it
 * horizontally than 0.9 of his radius, a spring pushes him out along the line from that point
 * (along his facing when he is right on it).
 */
void hero_push_off_point(void)
{
    struct Hero *ratchet = (struct Hero *)&hero_short;
    f32 overlap;
    f32 dist, min_distance, push_yaw;

    if (ratchet->wall_hit != 0) {
        if (0.0f < ratchet->ground_clearance) {
            if (ratchet->speed_own_a < 0.060000002f) {
                dist = vec_length(&ratchet->intended_vel);
                if (dist < 0.060000002f) {
                    if (ratchet->stick_mag < 0.2f) {
                        int state_type = ratchet->state_type;

                        if (state_type == 0 || state_type == 2 || state_type == 4 || state_type == 10
                            || state_type == 1) {
                            struct Hero *hero_base = (u8 *)&hero_short;

                            hero_base->timer = 4;
                        }
                    }
                }
            }
        }
    }
    ratchet = (struct Hero *)&hero_short;
    if (ratchet->timer != 0) {
        dist = vec_distance_xy(&ratchet->pos, &ratchet->wall_contact_point);
        min_distance = ratchet->radius * 0.9f;
        if (dist < min_distance) {
            f32 dx = ratchet->pos.x - ratchet->wall_contact_point.x;
            f32 dy = ratchet->pos.y - ratchet->wall_contact_point.y;

            push_yaw = fast_atan2(dx, dy);
            if (dist < ratchet->radius * 0.05f)
                push_yaw = ratchet->rot.z;
            overlap = dist - min_distance;
            game_spring(&overlap, 0.0f, &ratchet->push_distance, 0.0432f, 0.43200003f, 0.056f);
            ratchet->carry_accum.x = fast_cos(push_yaw) * ratchet->push_distance;
            ratchet->carry_accum.y = fast_sin(push_yaw) * ratchet->push_distance;
            ratchet->carry_accum.z = 0.0f;
        }
    } else {
        *(int *)&ratchet->push_distance = 0;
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

extern struct Hero hero;
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void hero_stick_move(s32, float);
extern float hero_frame_yaw(void *, s32);
extern float angle_sub(float, float);
extern float angle_between(float, float);
/*
 * Returns which way the stick points relative to the hero: 0 probably left, 1 probably right, 2
 * forward or none, 3 back. While he is strafe-locked it returns the side already stored.
 */
s32 hero_strafe_side(void) {
    s32 side = 2;
    s32 locked_side;
    float stick_angle;
    float quarter_pi;

    if (hero.lockon_strafing != 0 || (hero.look_cam_mode == 1 && pad_pressed_within(40, 2, 0, 0) != 0)) {
        locked_side = hero.lockon_strafe_dir;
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
        if (hero.gravity_mode != 0) {
            stick_angle = hero_frame_yaw(&hero.move_dir, 0);
        } else {
            stick_angle = angle_sub(hero.move_angle, hero.rot.z);
        }
        quarter_pi = DEG_TO_RAD(45.0f);
        if (angle_between(stick_angle, DEG_TO_RAD(180.0f)) < quarter_pi) {
            side = 3;
        } else if (angle_between(stick_angle, -DEG_TO_RAD(90.0f)) < quarter_pi) {
            side = 1;
        } else if (angle_between(stick_angle, DEG_TO_RAD(90.0f)) < quarter_pi) {
            side = 0;
        }
    }
    return side;
}
/* localdecomp:end func_L01_004FF610 */

/* localdecomp:start func_L01_004FF780 */


extern struct Moby *swing_node_mobys[];
extern f32 vec_distance(void *a, void *b);
extern f32 target_score(f32 a, f32 b, f32 c, f32 d, struct Moby *m, s32 *out);
extern s32 point_in_cuboid(void *v, s32 a, s32 b);
extern s32 coll_line(void *a, void *b, s32 c, s32 d, s32 e);

/* Picks the best swingshot node of the first kind (class 0x323) in front of the hero, within 16
   units or the node's own range, and stores it with its score; the found flag is set only when
   the line to it is clear. */
void hero_find_swingshot_node(void) {
    struct Hero *ratchet;
    struct Hero *hero_result;
    struct Hero *hero_info;
    struct Moby *moby;
    struct Moby *best_moby;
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

    hero.swing_target_in_sight = 0;
    if (hero.unk_212 != 0) {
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
        pv = *(SwingNodePvars **)&moby->pvar;
        if (moby->mode_flags & 1) {
            continue;
        }
        if (!(moby->mode_flags & 0x1000)) {
            continue;
        }
        ratchet = ((struct Hero *)&hero);
        if (3.0f < ((Vec4f *)&*(vu0_q *)&ratchet->pos)->z - ((Vec4f *)&*(vu0_q *)&moby->position)->z) {
            continue;
        }
        distance = vec_distance(&*(vu0_q *)&ratchet->pos, &*(vu0_q *)&moby->position);
        if (pv->range != 0.0f && pv->range < distance) {
            continue;
        }
        if (16.0f < distance) {
            continue;
        }
        cone = DEG_TO_RAD(70.0f);
        if (ratchet->state == 44) {
            cone = DEG_TO_RAD(90.0f);
        }
        rise = DEG_TO_RAD(80.0f);
        if (ratchet->state == 1 || ratchet->state == 29) {
            rise = DEG_TO_RAD(5.0f);
            cone = rise;
        }
        own_range = pv->range;
        hero_info = ((struct Hero *)&hero);
        aim_yaw = hero_info->rot.z;
        range = 16.0f;
        if (own_range != 0.0f) {
            range = own_range;
        }
        score = target_score(aim_yaw, range, cone, rise, moby, &rejected);
        if (rejected != 0) {
            continue;
        }
        if (moby->in_view == 0) {
            score += 10.0f;
        }
        if (pv->cuboid >= 0 && point_in_cuboid(&*(vu0_q *)&hero_info->pos, pv->cuboid, 0)) {
            continue;
        }
        if (score < best_score) {
            best_score = score;
            best_moby = moby;
        }
    }
    hero_result = ((struct Hero *)&hero);
    hero_result->swing_target = best_moby;
    if (best_moby != 0) {
        from.pos = *(vu0_q *)&hero_result->pos;
        from.v.z += 0.5f;
        to.pos = *(vu0_q *)&best_moby->position;
        if (coll_line(&from, &to, 2, 0, 0) == 0) {
            hero_result->swing_target_dist = best_score;
            hero_result->swing_target_in_sight = 1;
        }
    }
}
/* localdecomp:end func_L01_004FF780 */

/* localdecomp:start func_L01_004FFA10 */
typedef struct {
    s32 unk_00;
    f32 unk_04;
    s32 unk_08;
    u8 pad0C[0x1C - 0xC];
    s32 cuboid;
    f32 range;
} SwingNodeAltPvars;
typedef struct {
    u8 unk_00[16];
    vu0_q pos;
    u8 unk_20[17];
    u8 b49;
    u8 p50[2];
    u16 h52;
    u8 p54[50];
    SwingNodeAltPvars *best_pvars;
} SwingNodeAltMoby;
typedef struct {
    u8 unk_00[0x80];
    vu0_q v128;
    u8 unk_90[8];
    f32 f152;
    u8 unk_9C[0x212 - 0x9C];
    s16 h530;
    u8 unk_214[0x5EC - 0x214];
    f32 f1516;
    u8 unk_5F0[0xA24 - 0x5F0];
    SwingNodeAltMoby *target;
    s32 found;
    u8 unk_A2C[0xA38 - 0xA2C];
    s32 unk_A38;
    u8 unk_A3C[4];
    f32 unk_A40;
    f32 unk_A44;
    u8 unk_A48[0x25CC - 0xA48];
    s32 mode;
} HeroSwingNodeAltView;

extern struct HeroPosition hero_position;
extern SwingNodeAltMoby *swing_node_alt_mobys[];
extern float vec_distance(void *, void *);
extern float vec_distance_xy(void *, void *);

/* Picks the best swingshot node of the second kind (class 0x2F6) for the hero, at least 4 units
   away horizontally, stores it with two of its settings and its score, and returns 1 when the
   line to it is clear. In state type 13 it keeps and returns the previous answer. */
s32 hero_find_active_swingshot_node(void) {
    struct Moby *moby;
    SwingNodeAltPvars *pv;
    float best_score, distance, aim_yaw, cone, rise, range, score;
    s32 rejected;
    vu0_q ray[2];
    struct Moby *best_moby;
    s32 i;

    if ((*(HeroSwingNodeAltView *)&(*(struct Hero *)&hero)).mode == 13) return (*(HeroSwingNodeAltView *)&(*(struct Hero *)&hero)).found;
    (*(HeroSwingNodeAltView *)&(*(struct Hero *)&hero)).found = 0;
    if ((*(HeroSwingNodeAltView *)&(*(struct Hero *)&hero)).h530 != 0) return 0;
    best_score = 100000000.0f;
    best_moby = 0;
    for (i = 0; i < 32; i++) {
        moby = swing_node_alt_mobys[i];
        if (moby == 0) break;
        if (moby->mode_flags & 1) continue;
        if (!(moby->mode_flags & 0x1000)) continue;
        pv = moby->pvar;
        if (pv->unk_00 != 0) continue;
        distance = vec_distance(&hero_position, &moby->position);
        if (pv->range != 0.0f && pv->range < distance) continue;
        if (30.0f < distance) continue;
        cone = DEG_TO_RAD(30.0f);
        rise = -1.0f;
        if (hero_position.state == 1 || hero_position.state == 29) {
            cone = rise = DEG_TO_RAD(5.0f);
        }
        aim_yaw = (*(HeroSwingNodeAltView *)&(*(struct Hero *)&hero)).f152;
        if ((*(HeroSwingNodeAltView *)&(*(struct Hero *)&hero)).mode == 15) aim_yaw = (*(HeroSwingNodeAltView *)&(*(struct Hero *)&hero)).f1516;
        range = 30.0f;
        if (pv->range != 0.0f) range = pv->range;
        score = target_score(aim_yaw, range, cone, rise, (struct Moby *)moby, &rejected);
        if (rejected != 0) continue;
        if (vec_distance_xy(&(*(HeroSwingNodeAltView *)&(*(struct Hero *)&hero)).v128, &moby->position) < 4.0f) continue;
        if (moby->in_view == 0) score += 10.0f;
        if (pv->cuboid >= 0 && point_in_cuboid(&(*(HeroSwingNodeAltView *)&(*(struct Hero *)&hero)).v128, pv->cuboid, 0)) continue;
        if (score < best_score) {
            best_score = score;
            best_moby = moby;
        }
    }
    if (best_moby) {
        SwingNodeAltPvars *best_pvars;

        ray[0] = (*(HeroSwingNodeAltView *)&(*(struct Hero *)&hero)).v128;
        (*(HeroSwingNodeAltView *)&(*(struct Hero *)&hero)).target = best_moby;
        ((float *)&ray[0])[2] += 0.5f;
        ray[1] = *(vu0_q *)&best_moby->position;
        best_pvars = best_moby->pvar;
        (*(HeroSwingNodeAltView *)&(*(struct Hero *)&hero)).unk_A38 = best_pvars->unk_08;
        (*(HeroSwingNodeAltView *)&(*(struct Hero *)&hero)).unk_A40 = best_pvars->unk_04;
        (*(HeroSwingNodeAltView *)&(*(struct Hero *)&hero)).unk_A44 = best_score;
        if (coll_line(&ray[0], &ray[1], 2, 0, 0) == 0) (*(HeroSwingNodeAltView *)&(*(struct Hero *)&hero)).found = 1;
    }
    return (*(HeroSwingNodeAltView *)&(*(struct Hero *)&hero)).found;
}
/* localdecomp:end func_L01_004FFA10 */

/* localdecomp:start func_L01_004FFD00 */


extern SwingTargetMoby *swing_target_mobys[];
extern s32 moby_is_triggered(SwingTargetMoby *);

/* Picks the best swingshot target of class 0x99D that has not been triggered, within 30 units
   and at least 4 units away horizontally, and returns 1 when the line to it is clear. In state
   type 33 it keeps and returns the previous answer. */
s32 hero_find_blue_swingshot_target(void) {
    struct Moby *best_moby;
    struct Moby *moby;
    s32 i;
    float best_score, score, aim_yaw, cone, rise;
    s32 rejected;
    vu0_q ray[2];

    if ((*(HeroSwingTargetView *)&(*(struct Hero *)&hero)).state_type == 33) return (*(HeroSwingTargetView *)&(*(struct Hero *)&hero)).found;
    (*(HeroSwingTargetView *)&(*(struct Hero *)&hero)).found = 0;
    best_moby = 0;
    best_score = 100000000.0f;
    for (i = 0; i < 32; i++) {
        moby = swing_target_mobys[i];
        if (moby == 0) break;
        if (moby->oclass != 2461) continue;
        if (moby->mode_flags & 1) continue;
        if (moby_is_triggered(moby)) continue;
        if (vec_distance(&hero_position, &moby->position) > 30.0f) continue;
        cone = DEG_TO_RAD(30.0f);
        rise = -1.0f;
        if (hero_position.state == 1 || hero_position.state == 29) {
            cone = rise = DEG_TO_RAD(5.0f);
        }
        aim_yaw = (*(HeroSwingTargetView *)&(*(struct Hero *)&hero)).f152;
        if ((*(HeroSwingTargetView *)&(*(struct Hero *)&hero)).state_type == 15) aim_yaw = (*(HeroSwingTargetView *)&(*(struct Hero *)&hero)).f1516;
        score = ((float (*)(float, float, float, float, SwingTargetMoby *, s32 *))target_score)(aim_yaw, 30.0f, cone, rise, moby, &rejected);
        if (rejected != 0) continue;
        if (vec_distance_xy(&(*(HeroSwingTargetView *)&(*(struct Hero *)&hero)).v128, &moby->position) < 4.0f) continue;
        if (moby->in_view == 0) score += 10.0f;
        if (score < best_score) {
            best_score = score;
            best_moby = moby;
        }
    }
    if (best_moby) {
        ray[0] = (*(HeroSwingTargetView *)&(*(struct Hero *)&hero)).v128;
        (*(HeroSwingTargetView *)&(*(struct Hero *)&hero)).target = best_moby;
        ((float *)&ray[0])[2] += 0.5f;
        ray[1] = *(vu0_q *)&best_moby->position;
        if (coll_line(&ray[0], &ray[1], 2, 0, 0) == 0) (*(HeroSwingTargetView *)&(*(struct Hero *)&hero)).found = 1;
    }
    return (*(HeroSwingTargetView *)&(*(struct Hero *)&hero)).found;
}
/* localdecomp:end func_L01_004FFD00 */

/* localdecomp:start func_L01_004FFF58 */
typedef union {
    vu0_q pos;
    f32 v[4];
} TargetSphere;
extern struct Moby *lock_candidate_mobys[];
extern const f32 lock_target_max_distance[];
extern u8 camera_transform[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x78];
    /* 0x78 */ f32 screen_radius;
} LockTargetMobyPvar;

/* Finds the nearest on-screen target (mobys of class type 23) that the line from the point at
   `camera_transform` can reach, stores it with its distance from the hero, and returns 1 when there
   is one. */
s32 hero_find_visible_target(void) {
    extern u8 *moby_damage_record(void *);
    extern s32 sphere_frustum_classify(void *, f32);
    extern s32 coll_line(void *, void *, s32, s32, s32);
    extern f32 vec_distance_004FFF58(void *, void *);
    struct Moby *best;
    struct Moby *moby;
    s32 i;
    f32 best_distance;
    f32 screen_radius;
    f32 distance;
    u8 *damage_record;
    TargetSphere sphere;
    best=0;
    best_distance=lock_target_max_distance[0];
    ((struct Hero *)&(*(struct Hero *)&hero))->unk_AC4 = 0;
    for (i=0; i<32; i++) {
        s32 reachable;
        moby=lock_candidate_mobys[i];
        if (moby==0) break;
        if (moby->mode_flags & 1) continue;
        if (moby->in_view==0) continue;
        if (moby->state==2 || moby->state==3) continue;
        sphere.pos=*(vu0_q *)&moby->position;
        sphere.v[3]=0.5f;
        screen_radius=32.0f;
        if (moby->oclass==0xCB5 || moby->oclass==0x952) {
            screen_radius=((LockTargetMobyPvar *)*(u8 **)&moby->pvar)->screen_radius;
        } else {
            damage_record=moby_damage_record(moby);
            if (damage_record) screen_radius=damage_record[0xA]*0.125f;
        }
        if (level_current!=11 && sphere_frustum_classify(&sphere,screen_radius)==-1) continue;
        reachable=1;
        if (ASIA_ONLY((vec_distance_004FFF58(camera_transform, &*(vu0_q *)&moby->position) < 64.0f || level_current != 11) &&)
            coll_line(camera_transform,&*(vu0_q *)&moby->position,6,(s32)moby,0)) {
            if ((s32)coll_result.moby==0 || (s32)((struct Hero *)&hero)->body_moby!=(s32)coll_result.moby)
                reachable=0;
        }
        if (!reachable) continue;
        distance=vec_distance_004FFF58(&*(vu0_q *)&moby->position,&hero.body_moby->position);
        if (distance<best_distance) { best=moby; best_distance=distance; }
    }
    if (best) {
        ((struct Hero *)&(*(struct Hero *)&hero))->arc_target=best;
        ((struct Hero *)&(*(struct Hero *)&hero))->unk_AC8=best_distance;
        ((struct Hero *)&(*(struct Hero *)&hero))->unk_AC4=1;
    } else {
        ((struct Hero *)&(*(struct Hero *)&hero))->arc_target=0;
        ((struct Hero *)&(*(struct Hero *)&hero))->unk_AC8=lock_target_max_distance[0];
        ((struct Hero *)&(*(struct Hero *)&hero))->unk_AC4=0;
    }
    return ((struct Hero *)&(*(struct Hero *)&hero))->unk_AC4;
}
/* localdecomp:end func_L01_004FFF58 */

/* localdecomp:start func_L01_00500188 */
/* Pushes the hero's current state, state type and time in it onto his 16-deep state history, and
   shifts the previous-state fields along by one. */
void hero_state_history_push(void) {
    s32 count = (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).history_count;
    s32 i;
    if (count >= 16) {
        count = 15;
    }
    for (i = count - 1; i >= 0; i--) {
        (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).history_states[i + 1] = (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).history_states[i];
        (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).history_types[i + 1] = (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).history_types[i];
        (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).history_lengths[i + 1] = (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).history_lengths[i];
    }
    (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).history_states[0] = (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).state;
    (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).history_types[0] = (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).state_type;
    (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).history_lengths[0] = (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).state_timer;
    (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).history_count++;
    if ((*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).history_count > 16) {
        (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).history_count = 16;
    }
    (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).earlier_state = (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).prev_state;
    (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).earlier_state_type = (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).prev_state_type;
    (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).prev_state_length = (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).state_timer;
    (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).prev_state = (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).state;
    (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).prev_state_type = (*(HeroStateHistoryView *)&(*(struct Hero *)&hero)).state_type;
}
/* localdecomp:end func_L01_00500188 */

/* localdecomp:start func_L01_00500240 */
/* Returns 1 when the hero left the given state no more than the given number of frames ago,
   judged from his state history; otherwise 0. */
s32 hero_was_in_state_within(s32 state, s32 frames) {
    s32 i;
    s32 age = (*(HeroStateAgeView *)&(*(struct Hero *)&hero)).state_timer;
    for (i = 0; i < (*(HeroStateAgeView *)&(*(struct Hero *)&hero)).count; i++) {
        if (frames < age) return 0;
        if ((*(HeroStateAgeView *)&(*(struct Hero *)&hero)).history_states[i] == state) return 1;
        age += (*(HeroStateAgeView *)&(*(struct Hero *)&hero)).history_lengths[i];
    }
    return 0;
}
/* localdecomp:end func_L01_00500240 */

/* localdecomp:start func_L01_005002B8 */


/* Says whether the hero may change to a state. Mode 3 always may; otherwise state type 20, game
   modes 2 and 6, and having no health in state types 2 and 7 each allow only certain states or
   mode 2. */
s32 hero_can_change_state(s32 new_state, s32 mode) {
    s32 state_type;

    if (mode == 3) {
        return 1;
    }
    if (hero.state_type == 20) {
        if (new_state != 0x65 || mode != 2) {
            return 0;
        }
    }
    if (game_mode_current == 2 || game_mode_current == 6) {
        if (mode != 2) {
            return 0;
        }
    }
    if (hero.health == 0) {
        state_type = hero.state_type;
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
/*
 * The root's C with this level's data, callee names and jump-table order, corrected case by case
 * against retail. Build needs, as the root: "-mvu0-use-vf0-vf2 ... @ps2as" on this file, its
 * config/levels/divs_nops.txt row, include/vu0.h (vec_add_ab, qzero, fabs_asm) and the two .data
 * core externs (docs/GLOBALS.md). Corrected from retail as in L19, plus 0x61's frame count as an
 * int chosen before the stores (retail converts it at the call) and 0x5A's store order.
 */
#include "vu0.h"


typedef vu0_q HeroVecQword;

extern s32 moby_play_sound(s32, s32, u8 *);
extern void fill_words(unsigned int *, unsigned int, int);
extern s32 hero_melee_attack_table[][11];
extern f32 hero_anim_blend_curves[][25];
extern void spline_advance(s32, f32 *, s32 *, f32 *, s32, f32);
extern f32 vec3_dot(void *, void *);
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
extern s32 moby_is_wrench(void *);
extern void hero_scale_velocity(f32);
extern void hero_stop_motion(void);
extern void hero_wall_slide_sound_stop(void);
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
extern void hero_change_to_idle(int);
extern void vec_scale(void *, void *, f32);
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
extern int hero_skid_exit(void);
extern void hero_anim_set(int, int, f32);
extern s32 hero_idle_sequence(int);
extern s32 play_time_ticks;
extern u8 *water_tiles;
extern s32 water_tile_count;
extern u32 level_current_005003D0;
extern struct UsageRecords usage_records[];
extern s32 hero_can_change_state(s32, s32);
extern void hero_state_history_push(void);
extern void rumble_stop_all(s32);
extern struct CameraTransform camera_transform_005003D0;


extern struct Hero hero_005003D0;
extern f32 first_level_jump_apex, D_L01_001DBCF4, first_level_jump_gravity, hero_state86_jump_apex, hero_state86_jump_gravity;
__asm__(".extern D_L01_001DBCF0, 4");
__asm__(".extern D_L01_001DBCF4, 4");
__asm__(".extern D_L01_001DBCF8, 4");
__asm__(".extern D_L01_001DBD28, 4");
__asm__(".extern D_L01_001DBD2C, 4");
extern u8 D_L01_001DBE38[8];
__asm__(".extern D_L01_001DBE38, 8");
extern u8 D_L01_001DBE58[8];
__asm__(".extern D_L01_001DBE58, 8");
extern s32 gravity_cylinder_mode;
__asm__(".extern D_L01_001D6740, 4");
extern u8 camera_setting_005003D0 __attribute__((section(".data")));
extern s32 display_is_50hz __attribute__((section(".data")));
extern u8 level_current_b[] __attribute__((section(".sdata")));
extern void pad_history_clear(s32);
extern s32 D_L01_001DD67C;
extern void ammo_use(s32, s32);
extern void whip_throw(void);
extern void wrench_throw(void);
extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern f32 D_L01_001DBD0C;
__asm__(".extern D_L01_001DBD0C, 4");
extern s32 hero_was_in_state_within(s32, s32);
extern s32 hero_run_start_keyframes[2];
__asm__(".extern D_L01_001DBE30, 8");
extern s32 hero_low_health(void);
extern void fps_cam_init(void *, vu0_v4 *, f32, u8 *, f32);
extern void fps_cam_reset(void *, vu0_v4 *, f32, f32);


extern u8 player_bolts_005003D0[];
/*
 * Changes the player's action, initializes its movement parameters and selects animation. The
 * root's last fixes carry over (`hero_yaw_back` takes one argument; the 7-group's parameter-block
 * order; the head's zero stores before f[0x135]; 0x11's 7.0 limit as a local).
 */
s32 hero_change_state(s32 action, s32 animate) {
    f32 dir[4];
    f32 pos[4];
    u8 *ratchet_moby;
    struct Moby *damage_hurt, *damage_knock, *hit_44, *hit_45, *damage_launch;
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
    ratchet_moby = hero_005003D0.body_moby;
    hero_state_history_push();
    old_state_type = hero_005003D0.substate;
    wasGliding = hero_005003D0.item_select_blocked;
    wasFlag = hero_005003D0.was_flag;
    hero_005003D0.state = action;
    hero_005003D0.substate = 0;
    if (hero_005003D0.look_cam_ready == 1) hero_005003D0.look_cam_ready = 0;
    hero_005003D0.no_firing = 0;
    if (hero_005003D0.body_kind == 0) {
        hero_005003D0.body_moby->ray_coll = 0;
        hero_005003D0.tilt_disabled = 0;
        hero_005003D0.item_select_blocked = 0;
        hero_005003D0.pickup_instant = 0;
        hero_005003D0.no_hold = 0;
        if (hero_005003D0.ground_frames) hero_005003D0.was_flag = 0;
        clear_moby_transform_history((void *)&hero_005003D0.unk_1B74[28]);
    }
    if (hero_005003D0.rumble_timer == 0) rumble_stop_all(0);
    if (hero_005003D0.body_kind == 3 && (u32)(hero_005003D0.state - 0x51) >= 9 && (u32)(hero_005003D0.state - 0x66) >= 4 &&
        hero_005003D0.state != 0 && hero_005003D0.state != 1) { hero_guise_end(); hero_005003D0.state = action; }
    hero_fire_layers_resume(hero_005003D0.prev_state, hero_005003D0.state);
    hero_005003D0.blink_delay_range = 0;
    switch (action) {
    case 0xaf:
        hero_005003D0.body_kind = 0;
        goto finish;
    case 0x0:
        hero_005003D0.state_type = 0;
        hero_005003D0.camera_request = 0;
        if (hero_005003D0.item_slots[0].item == 0x27) hero_fire_stop();
        hero_005003D0.unk_2877 = 0;
        hero_005003D0.idle_timer = rand_int(0x2a, 0x53);
        hero_glance_reset();
        if (hero_005003D0.body_kind) { hero_change_to_idle(0); return 1; }
        (*(vu0_q *)&hero_005003D0.momentum = *(vu0_q *)&hero_005003D0.resolved_velocity);
        if (hero_005003D0.strafe_flag_wade && vec_length_xy(&hero_005003D0.momentum) > 0.010000001f) { hero_change_state(0x2e, 1); return 0; }
        if (hero_005003D0.on_no_jump_ground && hero_005003D0.frames_off_any == 0) { hero_change_state(0x7b, 1); return 0; }
        hero_005003D0.blink_delay_range = 0x68;
        if (!animate) goto finish;
        if (hero_idle_sequence(0) == 0x4a) hero_anim_set(hero_idle_sequence(0), 0, 15.0f); else hero_anim_set(hero_idle_sequence(0), 0, -1.0f);
        goto finish;
    case 0x68:
        hero_005003D0.state_type = 0;
        qzero(&hero_005003D0.momentum);
        hero_005003D0.camera_request = 0;
        hero_scale_velocity(0.0f);
        hero_005003D0.blink_delay_range = 0x68;
        if (!animate) goto finish;
        if (hero_idle_sequence(0) == 0x4a) hero_anim_set(hero_idle_sequence(0), 0, 15.0f); else hero_anim_set(hero_idle_sequence(0), 0, -1.0f);
        goto finish;
    case 0x3d:
        hero_anim_set(hero_idle_sequence(0), 0, 7.0f);
        if (hero_005003D0.prop_moby) moby_anim_blend(hero_005003D0.prop_moby, 0, 0, 7);
        goto finish;
    case 0x39:
        hero_005003D0.state_type = 20; (*(vu0_q *)&hero_005003D0.momentum = *(vu0_q *)&hero_005003D0.resolved_velocity); hero_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x40, 0, 10.0f); goto finish;
    case 0x82:
        hero_guise_end();
        hero_005003D0.state_type = 20; hero_005003D0.camera_request = 0; hero_005003D0.health = 0; (*(vu0_q *)&hero_005003D0.momentum = *(vu0_q *)&hero_005003D0.resolved_velocity);
        vec_clamp_length((f32 *)&hero_005003D0.momentum, 0.07000001f);
        if (!animate) goto finish;
        hero_anim_set(0x63, 0, 10.0f); goto finish;
    case 0xb1:
        hero_005003D0.state_type = 7; hero_005003D0.camera_request = 0;
        hero_stop_motion();
        hero_wall_slide_sound_stop();
        if (!animate) goto finish;
        hero_anim_set(0x63, 0, 10.0f); goto finish;
    case 0x81:
        hero_005003D0.state_type = 20; hero_005003D0.camera_request = 0;
        hero_005003D0.float_height = hero_005003D0.water_height - 0.37f; hero_005003D0.health = 0;
        hero_005003D0.surface_bob_rate = hero_005003D0.vel.z * 0.2f;
        if (hero_005003D0.surface_bob_rate < -0.14000002f) hero_005003D0.surface_bob_rate = -0.14000002f;
        hero_005003D0.item_select_blocked = 1; hero_005003D0.surface_bob = hero_005003D0.pos.z - hero_005003D0.float_height; *(u32 *)&hero_005003D0.float_rate = 0;
        if (!animate) goto finish;
        hero_anim_set(0x5b, 0, 9.0f); goto finish;
    case 0x50:
        hero_005003D0.state_type = 20; hero_005003D0.no_cap_timer = 10000; hero_005003D0.camera_request = 0;
        hero_005003D0.float_height = hero_005003D0.water_height - 0.15f; hero_005003D0.health = 0;
        hero_005003D0.surface_bob_rate = hero_005003D0.vel.z * 0.2f;
        if (hero_005003D0.surface_bob_rate < -0.14000002f) hero_005003D0.surface_bob_rate = -0.14000002f;
        *(u32 *)&hero_005003D0.float_rate = 0; hero_005003D0.surface_bob = hero_005003D0.pos.z - hero_005003D0.float_height;
        if (!animate) goto finish;
        hero_anim_set(0x23, 0, 9.0f); goto finish;
    case 0x32: {
        s32 n;
        hero_005003D0.state_type = 17; hero_005003D0.camera_request = 11; hero_005003D0.item_select_blocked = 1; *(u32 *)&hero_005003D0.swim_bob_rate = 0;
        if (hero_005003D0.prev_state_type == 0x12) { hero_play_sound(3, 0); hero_005003D0.substate = 1; }
        else hero_005003D0.swim_min_timer = 37;
        hero_005003D0.blink_delay_range = 0x68; hero_005003D0.swim_dive_time = 0;
        n = 10;
        if (!animate) goto finish;
        hero_anim_set(0x36, 0, n); goto finish; }
    case 0x34: {
        s32 f;
        hero_005003D0.state_type = 17; hero_005003D0.camera_request = 11; hero_005003D0.item_select_blocked = 1; hero_005003D0.swim_min_timer = 50;
        if (hero_005003D0.prev_state_type == 0x12) { hero_play_sound(3, 0); hero_005003D0.substate = 1; }
        hero_005003D0.blink_delay_range = 0x68; hero_005003D0.swim_dive_time = 0;
        f = hero_005003D0.prev_state == 0x32 ? 12 : 9;
        if (animate) hero_anim_set(0x38, 0, f);
        goto finish;
    }
    case 0x33:
        hero_005003D0.state_type = 17; hero_005003D0.camera_request = 11; hero_005003D0.item_select_blocked = 1;
        (*(vu0_q *)&hero_005003D0.momentum = *(vu0_q *)&hero_005003D0.resolved_velocity); hero_005003D0.blink_delay_range = 0x68;
        blend_frames = hero_005003D0.prev_state == 0x34 ? -2 : 29;
        if (!animate) goto finish;
        hero_anim_set(0x37, 0, (f32)blend_frames); goto finish;
    case 0x36:
        hero_005003D0.state_type = 18; hero_005003D0.item_select_blocked = 1; hero_005003D0.camera_request = 0; hero_005003D0.splash_effect_timer = 0;
        if (hero_005003D0.prev_state_type == 0x11) {
            hero_water_splash(3, 10, 0);
            if (water_tiles) water_grid_disturb(water_tiles, water_tile_count, 0, hero_005003D0.pos.x, hero_005003D0.pos.y, 0.4f, 0.3f);
        } else if (hero_005003D0.vel.z < -0.010000001f) {
            splash_drops = (s32)(fabs_asm(hero_005003D0.vel.z) * 300.0f);
            if (splash_drops > 40) splash_drops = 40;
            hero_water_splash(3, splash_drops, 1);
            if (water_tiles) water_grid_disturb(water_tiles, water_tile_count, 0, hero_005003D0.pos.x, hero_005003D0.pos.y, 0.5f, -0.4f);
            hero_005003D0.splash_effect_timer = 62;
        }
        hero_005003D0.surface_bob_rate = hero_005003D0.vel.z * 0.37f; hero_005003D0.surface_still_timer = 0;
        if (hero_005003D0.surface_bob_rate < -0.14000002f) hero_005003D0.surface_bob_rate = -0.14000002f;
        hero_005003D0.float_height = hero_005003D0.water_height; *(u32 *)&hero_005003D0.float_rate = 0;
        hero_005003D0.surface_bob = (hero_005003D0.pos.z - hero_005003D0.water_height) - -0.12f;
        (*(vu0_q *)&hero_005003D0.momentum = *(vu0_q *)&hero_005003D0.resolved_velocity); hero_005003D0.momentum.z = 0;
        vec_clamp_length((f32 *)&hero_005003D0.momentum, 0.11000001f);
        hero_005003D0.blink_delay_range = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x35, 0, 18.0f); goto finish;
    case 0x77: case 0x78:
        hero_005003D0.state_type = 7; hero_005003D0.camera_request = 0;
        hero_scale_velocity(0.5f); hero_005003D0.item_select_blocked = 1; (*(vu0_q *)&hero_005003D0.intended_vel = *(vu0_q *)&hero_005003D0.vel);
        damage_hurt = damage_queue_get(hero_005003D0.body_moby, 1, 0);
        if (damage_hurt) hero_damage((s32)(damage_hurt->scale));
        else hero_damage(1);
        hero_005003D0.invulnerable_frames = 64;
        if (animate) {
            if (hero_005003D0.state == 0x77) hero_anim_set(0x57, 3, -3.0f);
            else hero_anim_set(0x56, 3, -3.0f);
            hero_005003D0.body_moby->anim_time = hero_anim_blend_curves[hero_005003D0.anim_blend_curve][hero_005003D0.anim_blend_step++];
            goto finish;
        }
        goto finish;
    case 0x35:
        hero_005003D0.state_type = 18; hero_005003D0.camera_request = 0; *(u32 *)&hero_005003D0.swim_bob_rate = 0;
        hero_005003D0.item_select_blocked = 1; hero_005003D0.surface_still_timer = 37; hero_005003D0.blink_delay_range = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x52, 0, 14.0f); goto finish;
    case 0x6c:
        hero_005003D0.state_type = 20; hero_005003D0.item_select_blocked = 1; hero_005003D0.camera_request = 0;
        if (hero_005003D0.jump_button_frames > 42 && usage_records[12].count < 0xFFFF) usage_records[12].count++;
        if (usage_records[12].maximum < (play_time_ticks * 5 + 2) / 6) usage_records[12].maximum = (play_time_ticks * 5 + 2) / 6;
        usage_records[12].levels = (usage_records[12].levels | (1u << level_current_005003D0)) | 0x80000000u;
        if (hero_005003D0.swim_cross_tap_count > 2 && usage_records[29].count < 0xFFFF) usage_records[29].count++;
        if (usage_records[29].maximum < (play_time_ticks * 5 + 2) / 6) usage_records[29].maximum = (play_time_ticks * 5 + 2) / 6;
        usage_records[29].levels = (usage_records[29].levels | (1u << level_current_005003D0)) | 0x80000000u;
        (*(vu0_q *)&hero_005003D0.momentum = *(vu0_q *)&hero_005003D0.resolved_velocity);
        if (!animate) goto finish;
        hero_anim_set(0x4f, 0, 8.0f); goto finish;
    case 0x84:
        hero_005003D0.state_type = 20; (*(vu0_q *)&hero_005003D0.momentum = *(vu0_q *)&hero_005003D0.resolved_velocity); hero_005003D0.item_select_blocked = 1; hero_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x64, 0, 8.0f); goto finish;
    case 0x1:
        hero_005003D0.camera_request = 4;
        hero_005003D0.state_type = 0;
        if (hero_005003D0.body_kind) {
            vec_set_length(dir, &hero_005003D0.unk_10[16], hero_005003D0.look_eye_height);
            vec_add_ab(dir, dir, &hero_005003D0.pos);
            fps_cam_init(&hero_005003D0.look_cam_matrix[0], (vu0_v4 *)dir, hero_005003D0.rot.z, hero_005003D0.body_moby, 0.0f);
            fps_cam_reset(&hero_005003D0.look_cam_matrix[0], (vu0_v4 *)dir, hero_005003D0.rot.z, 0.0f);
            hero_eye_update();
        }
        if (hero_005003D0.firing_held) goto finish;
        idle_sequence = hero_idle_sequence(1);
        if (hero_005003D0.body_moby->cur_seq == idle_sequence || !animate) goto finish;
        hero_anim_set(idle_sequence, 0, 15.0f); goto finish;
    case 0x2f:
        hero_005003D0.state_type = 8; (*(vu0_q *)&hero_005003D0.momentum = *(vu0_q *)&hero_005003D0.vel); hero_005003D0.camera_request = 0;
        hero_anim_set(hero_idle_sequence(0), 0, 4.0f); hero_005003D0.idle_anim_delay = 6;
        goto finish;
    case 0x2: case 0x2e: case 0x75:
        hero_005003D0.state_type = 1;
        hero_005003D0.camera_request = 0;
        if (hero_005003D0.prev_state_type != 0x4 && hero_005003D0.prev_state_type2 != 0x4) hero_005003D0.speed = hero_frame_length_xy((char *)&hero_005003D0.resolved_velocity);
        (*(vu0_q *)&hero_005003D0.run_dir = *(vu0_q *)&hero_005003D0.facing_dir);
        hero_005003D0.release_flag = 0;
        hero_005003D0.run_yaw = hero_005003D0.rot.z;
        if (hero_005003D0.speed > 0.14000002f) hero_005003D0.speed = 0.14000002f;
        hero_005003D0.skid = 0;
        hero_stick_move(0, 1.0f);
        value_18 = angle_between(hero_005003D0.rot.z, hero_005003D0.move_angle);
        if (value_18 > 1.5707964f &&
            (hero_005003D0.prev_state_type == 0x4 || hero_005003D0.prev_state == 0x3 || hero_005003D0.prev_state2 == 0x3)) hero_005003D0.speed = 0;
        hero_005003D0.blink_delay_range = 0x68;
        if (hero_005003D0.on_no_jump_ground) {
            if (hero_005003D0.frames_off_any == 0 || hero_005003D0.ground_clearance < 0.3f) { hero_change_state(0x7b, 1); return 0; }
        }
        if (hero_005003D0.strafe_flag_wade || hero_005003D0.state == 0x2e) {
            if (hero_005003D0.speed > 0.15400001f) hero_005003D0.speed = 0.15400001f;
            *(u32 *)&hero_005003D0.intended_vel.z = 0;
            vec_clamp_length((f32 *)&hero_005003D0.intended_vel, 0.15400001f);
            hero_005003D0.state = 0x2e; *(u32 *)&hero_005003D0.last_slope = 0;
            if ((hero_005003D0.lockon_strafing || (hero_005003D0.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0))) && hero_005003D0.lockon_strafe_back) hero_anim_set(0x7b, 0, 7.0f);
            else hero_anim_set(0x32, 0, 7.0f);
            goto finish;
        }
        if (hero_005003D0.wading || hero_005003D0.state == 0x75) {
            hero_005003D0.state = 0x75;
            hero_anim_set(!(s32)hero_005003D0.body_moby->pclass->sequences[80] ? 3 : 0x50, 0, 7.0f); goto finish;
        }
        hero_005003D0.substate = 0;
        hero_005003D0.run_turning = 0; hero_005003D0.run_start_blending = 0;
        if (!animate) goto finish;
        selected_18 = 7;
        if (hero_low_health()) selected_18 = 10;
        if (hero_005003D0.prev_state2 == 0x22 || hero_005003D0.prev_state == 0x22) selected_18 = 12;
        if (hero_005003D0.prev_state2 == 0x88 || hero_005003D0.prev_state == 0x88) selected_18 = 12;
        if (hero_005003D0.prev_state == 0x13) selected_18 = 11;
        if (hero_005003D0.prev_state2 == 0x6 || hero_005003D0.prev_state2 == 0x2c) selected_18 = 15;
        if (hero_005003D0.prev_state_type2 == 0x4 && hero_005003D0.landed_frames > 4) selected_18 = 11;
        hero_anim_set(hero_005003D0.substate + 3, hero_run_start_keyframes[hero_005003D0.substate], (f32)selected_18); goto finish;
    case 0x80: {
        s32 n;
        hero_005003D0.state_type = 28; hero_005003D0.blink_delay_range = 0x68; (*(vu0_q *)&hero_005003D0.intended_vel = *(vu0_q *)&hero_005003D0.vel); hero_005003D0.camera_request = 0;
        hero_005003D0.unk_984 = 0;
        if (hero_005003D0.item_slots[1].item != 0x1d) { hero_005003D0.saved_item_1 = hero_005003D0.item_slots[1].item; hero_005003D0.pending_item_1 = 0x1d; }
        n = -2;
        if (!animate) goto finish;
        hero_anim_set(0x69, 0, n); goto finish; }
    case 0x66:
        hero_005003D0.state_type = 1; hero_005003D0.camera_request = 0; hero_005003D0.speed = vec_length_xy((&hero_005003D0.resolved_velocity));
        hero_005003D0.no_firing = 1;
        if (!hero_005003D0.body_kind) hero_fire_stop();
        if (!animate) goto finish;
        if (hero_005003D0.body_kind == 3) { hero_anim_set(5, 0, 7.0f); goto finish; }
        if (hero_005003D0.body_kind == 1) { hero_anim_set(0x19, 0, 7.0f); goto finish; }
        if (hero_005003D0.body_kind != 0) goto finish;
        hero_anim_set(hero_005003D0.substate + 3, hero_run_start_keyframes[hero_005003D0.substate], 7.0f); goto finish;
    case 0x30:
        hero_005003D0.state_type = 16; hero_005003D0.camera_request = 3; hero_005003D0.item_select_blocked = 1;
        fill_words((unsigned int *)(&hero_005003D0.move_angle2), 0, 0x20);
        (*(vu0_q *)&hero_005003D0.momentum = *(vu0_q *)&hero_005003D0.vel);
        if (!animate) goto finish;
        hero_anim_set(0x51, 0, 12.0f); goto finish;
    case 0x3:
        hero_005003D0.state_type = 1; hero_005003D0.camera_request = 0;
        (*(vu0_q *)&hero_005003D0.momentum = *(vu0_q *)&hero_005003D0.resolved_velocity);
        if (hero_005003D0.strafe_flag_wade) { hero_change_state(0x2e, 1); return 0; }
        if (hero_005003D0.on_no_jump_ground && hero_005003D0.frames_off_any == 0) { hero_change_state(0x7b, 1); return 0; }
        if (hero_skid_exit()) return 0;
        if (hero_idle_sequence(0) == 0x4a) {
            if (!animate) goto finish;
            if (hero_change_state(0x0, 0)) hero_anim_set(hero_idle_sequence(0), 0, 15.0f);
            return 0;
        }
        if (!animate) goto finish;
        animation_21 = ratchet_moby[0x42];
        {
            value_21 = hero_005003D0.anim_frame; selected_21 = 6;
            if (hero_sequence_passthrough(animation_21) == 4 && value_21 > 3.0f && value_21 < 16.0f) selected_21 = 5;
            hero_anim_set(selected_21, 4, 7.0f);
            goto finish;
        }
    case 0x67:
        hero_005003D0.state_type = 1; hero_005003D0.camera_request = 0;
        hero_005003D0.speed = hero_frame_length_xy((char *)&hero_005003D0.resolved_velocity); (*(vu0_q *)&hero_005003D0.momentum = *(vu0_q *)&hero_005003D0.resolved_velocity);
        if (!animate) goto finish;
        animation_22 = ratchet_moby[0x42]; {
            value_22 = hero_005003D0.anim_frame; selected_22 = 6;
            if (hero_sequence_passthrough(animation_22) == 4 && value_22 > 3.0f && value_22 < 16.0f) selected_22 = 5;
            hero_anim_set(selected_22, 4, 7.0f);
            goto finish;
        }
    case 0x4:
        hero_005003D0.state_type = 12; hero_005003D0.camera_request = 0;
        hero_005003D0.speed = vec_length_xy((&hero_005003D0.resolved_velocity));
        if (hero_005003D0.speed > 0.14000002f) hero_005003D0.speed = 0.14000002f;
        if (hero_005003D0.on_no_jump_ground && hero_005003D0.frames_off_any == 0) { hero_change_state(0x7b, 1); return 0; }
        hero_005003D0.blink_delay_range = 0x68;
        (*(vu0_q *)&hero_005003D0.momentum = *(vu0_q *)&hero_005003D0.resolved_velocity);
        vec_clamp_length((float *)&hero_005003D0.momentum, 0.14000002f);
        if (hero_005003D0.forward_speed > 0.07000001f) hero_play_sound(9, 0);
        if (animate) {
            if (hero_005003D0.body_moby->prev_seq == hero_idle_sequence(0)) hero_anim_set(13, 2, 7.0f);
            else hero_anim_set(13, 2, 12.0f);
            hero_queue_sequence(3, 18);
        }
        goto finish;
    case 0x8f:
        hero_005003D0.state_type = 33; hero_005003D0.camera_request = 0;
        
        hero_005003D0.move_angle = fast_atan2(hero_005003D0.second_target->position.x - hero_005003D0.pos.x,
                                    hero_005003D0.second_target->position.y - hero_005003D0.pos.y);
        hero_005003D0.unk_A9C = 0; { if (animate) { hero_anim_set(0x2a, 2, 4.0f); hero_queue_sequence(10, 14); } goto finish; }
    case 0x90:
        hero_005003D0.state_type = 33; hero_005003D0.no_firing = 1; hero_005003D0.camera_request = 0;
        goto finish;
    case 0x23:
        hero_005003D0.state_type = 13; hero_005003D0.camera_request = 7;
        
        hero_005003D0.move_angle = fast_atan2(hero_005003D0.grapple_target->position.x - hero_005003D0.pos.x,
                                    hero_005003D0.grapple_target->position.y - hero_005003D0.pos.y);
        if (hero_005003D0.prev_state == 0x28) (*(vu0_q *)&hero_005003D0.momentum = *(vu0_q *)&hero_005003D0.intended_vel);
        { if (animate) { hero_anim_set(0x2a, 2, 4.0f); hero_queue_sequence(10, 14); } goto finish; }
    case 0x24:
        hero_005003D0.state_type = 13;
        hero_005003D0.camera_request = 7;
        *(s32 *)&hero_005003D0.grapple_pull_speed = 0;
        hero_005003D0.grapple_pull_ending = 0;
        hero_005003D0.no_firing = 1;
        if (!animate) goto finish;
        hero_anim_set(0x2b, 0, 8.0f); goto finish;
    case 0x25:
        hero_005003D0.state_type = 13; hero_005003D0.camera_request = 7; hero_005003D0.no_firing = 1; *(s32 *)&hero_005003D0.grapple_pull_speed = 0; hero_005003D0.grapple_pull_ending = 0;
        hero_005003D0.tether_radius = vec_distance(&hero_005003D0.pos, &hero_005003D0.grapple_target->position);
        if (!animate) goto finish;
        hero_anim_set(0x2b, 1, 4.0f); goto finish;
    case 0x2b: {
        struct Moby *p = (struct Moby *)hero_005003D0.swing_target;
        struct HeroChangeRecord *q; f32 t;
        *(u32 *)&hero_005003D0.swing_length_vel = 0; hero_005003D0.state_type = 14; hero_005003D0.camera_request = 7; hero_005003D0.swing_target_moby = p; hero_005003D0.swing_hooked = 0;
        hero_005003D0.swing_anim_dir = 0; hero_005003D0.swing_entry_push = 1; hero_005003D0.no_firing = 1; *(u32 *)&hero_005003D0.swing_push_speed = 0; *(u32 *)&hero_005003D0.swing_yaw_vel = 0;
        q = p->pvar;
        hero_005003D0.swing_rest_length = q->swing_rest_length;
        if (q->unk_10 == hero_005003D0.swing_length_vel) q->unk_14 = q->unk_0C; else q->unk_14 = q->unk_10;
        hero_005003D0.swing_rope_spring_k = 0.036000002f; hero_005003D0.swing_rope_damping = 0.47520003f; qzero(&hero_005003D0.rot_spring_velocity); hero_005003D0.swing_rope_max_speed = 0.22000001f;
        hero_005003D0.grapple_lockout_timer = 0x21;
        if (q->swing_rope_spring_k != 0.0f) hero_005003D0.swing_rope_spring_k = q->swing_rope_spring_k;
        if (q->damping != 0.0f) hero_005003D0.swing_rope_damping = q->damping;
        if (q->damage != 0.0f) hero_005003D0.swing_rope_max_speed = q->damage;
        hero_005003D0.swing_yaw = fast_atan2(hero_005003D0.swing_target_moby->position.x - hero_005003D0.pos.x, hero_005003D0.swing_target_moby->position.y - hero_005003D0.pos.y);
        hero_005003D0.swing_length = vec_distance(&hero_005003D0.pos, &hero_005003D0.swing_target_moby->position);
        hero_005003D0.swing_gravity = 0.0108f;
        if (hero_005003D0.prev_state_type == 4) hero_005003D0.swing_gravity = hero_005003D0.air_gravity;
        else if (hero_005003D0.prev_state_type == 2) hero_005003D0.swing_gravity = hero_005003D0.fall_gravity;
        if (!animate) goto finish;
        hero_anim_set(0x2f, 0, 9.0f); hero_005003D0.anim_rate = 0.7f;
        goto finish; }
    case 0x2c:
        hero_005003D0.state_type = 2; qzero(&hero_005003D0.rot_spring_velocity); hero_005003D0.camera_request = 7; (*(vu0_q *)&hero_005003D0.intended_vel = *(vu0_q *)&hero_005003D0.resolved_velocity);
        if (!animate) goto finish;
        hero_anim_set(0xb, 0, 12.0f); goto finish;
    case 0x27: {
        s32 count;
        f32 value;
        f32 start;
        hero_005003D0.state_type = 15; hero_005003D0.camera_request = 3; hero_005003D0.blink_delay_range = 0x68; hero_005003D0.delta = 1; hero_005003D0.grind_yaw_offset = -1.5707964f; hero_005003D0.rail_off_frames = 0; hero_005003D0.grind_high_frames = 0; hero_005003D0.grind_anim_variant = 0;
        if (hero_005003D0.prev_state_type != 0xf) { *(s32 *)&hero_005003D0.grind_slope_term = 0; hero_005003D0.grind_pose = -1; hero_005003D0.grind_base_speed = 0.0f; }
        start = hero_005003D0.rail_segment_distance; *(s32 *)&hero_005003D0.unk_650 = 0; hero_005003D0.unk_654 = 0; hero_005003D0.unk_65E = 0; hero_005003D0.unk_624 = 0; hero_005003D0.rail_gap_ahead = 0; hero_005003D0.grind_auto_a = 0; hero_005003D0.grind_auto_b = 0; count = hero_005003D0.rail_segment; value = start;
        spline_advance(hero_005003D0.rail_spline, pos, &count, &value, hero_005003D0.rail_spline_loops, 1.0f);
        vec_sub_ab(dir, pos, &hero_005003D0.pos);
        if (vec_length(dir) > 0.001f) {
            vec_set_length(dir, dir, 1.0f);
            if (hero_005003D0.prev_state_type != 0xf) hero_005003D0.grind_base_speed = vec3_dot((&hero_005003D0.vel), dir);
        }
        if (hero_005003D0.grind_look_moby) {
            f32 toward = fast_atan2(((struct HeroChangeStateThranGrindStanceObject *)hero_005003D0.grind_look_moby)->unk_10 - hero_005003D0.pos.x, ((struct HeroChangeStateThranGrindStanceObject *)hero_005003D0.grind_look_moby)->unk_14 - hero_005003D0.pos.y);
            if (angle_between(toward, angle_add(hero_005003D0.grind_yaw_offset, fast_atan2(dir[0], dir[1]))) > 1.5707964f) {
                hero_005003D0.grind_yaw_offset = 1.5707964f; hero_005003D0.grind_anim_variant = 1;
            }
        }
        if (!animate) goto finish;
        hero_anim_set(hero_005003D0.grind_anim_variant + 0x2c, 0, 5.0f); goto finish; }
    case 0x76: {
        s32 count;
        f32 value;
        f32 start;
        hero_005003D0.state_type = 26; hero_005003D0.camera_request = 3; hero_005003D0.item_select_blocked = 1; hero_005003D0.blink_delay_range = 0x68; hero_005003D0.zipline_end_frames = 0; *(s32 *)&hero_005003D0.zip_hand_dist = 0;
        start = hero_005003D0.zip_position; count = hero_005003D0.zip_segment; value = start;
        spline_advance(hero_005003D0.zip_spline, pos, &count, &value, hero_005003D0.zip_rail_flags, 1.0f);
        vec_sub_ab(dir, pos, &hero_005003D0.pos);
        if (vec_length(dir) > 0.001f) {
            vec_set_length(dir, dir, 1.0f);
            hero_005003D0.zipline_speed = vec3_dot((&hero_005003D0.vel), dir);
        }
        hero_005003D0.zipline_speed = hero_005003D0.zipline_speed * 0.5f;
        if (hero_005003D0.zipline_speed < 0.0f) hero_005003D0.zipline_speed = 0.0f;
        hero_anim_set(0x5a, 0, 7.0f); goto finish; }
    case 0x17:
        hero_005003D0.state_type = 3; hero_005003D0.camera_request = 13;
        hero_005003D0.ledge_pull_gravity = 0.0088f; hero_005003D0.ledge_smoothed_z = hero_005003D0.pos.z;
        if (hero_005003D0.prev_state_type == 0x4) { hero_005003D0.ledge_pull_gravity = hero_005003D0.air_gravity; hero_005003D0.ledge_smoothed_z = hero_005003D0.smoothed_ground_z; }
        hero_005003D0.no_hold = 1; hero_005003D0.no_firing = 1;
        if (!animate) goto finish;
        if (hero_005003D0.speed_own_b > 0.07000001f) hero_anim_set(0x20, 0, 7.0f);
        else hero_anim_set(0x20, 1, 9.0f);
        goto finish;
    case 0x18:
        hero_005003D0.state_type = 3; hero_005003D0.no_hold = 1; hero_005003D0.camera_request = 13;
        hero_005003D0.no_firing = 1; hero_005003D0.blink_delay_range = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x21, 0, 5.0f); goto finish;
    case 0x19:
        hero_005003D0.state_type = 3; hero_005003D0.camera_request = 13; hero_005003D0.no_hold = 1; hero_005003D0.no_firing = 1;
        if (!animate) goto finish;
        hero_anim_set(0x24, 0, 5.0f); goto finish;
    case 0x1a:
        hero_005003D0.state_type = 3; hero_005003D0.camera_request = 13; hero_005003D0.no_hold = 1; hero_005003D0.no_firing = 1;
        if (!animate) goto finish;
        hero_anim_set(0x25, 0, 5.0f); goto finish;
    case 0x7b:
        hero_005003D0.state_type = 2; (*(vu0_q *)&hero_005003D0.intended_vel = *(vu0_q *)&hero_005003D0.resolved_velocity); hero_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(11, 0, 10.0f); goto finish;
    case 0x6: case 0x79:
        hero_005003D0.state_type = 2; hero_005003D0.camera_request = 0;
        if (hero_005003D0.state == 0x79) hero_005003D0.state_type = 0x14;
        hero_005003D0.fall_gravity = 0.0088f;
        hero_005003D0.fall_stickless_decel = 0.0028000001f;
        if (hero_005003D0.state == 0x79) {
            if (!hero_005003D0.body_kind) hero_005003D0.unk_285A = hero_play_sound(14, 0x20);
            hero_005003D0.fatal_fall_roll_target = rand_range_signed(0.06283186f, 0.08726647f);
            hero_005003D0.fatal_fall_pitch_target = rand_range_signed(0.06283186f, 0.08726647f);
        }
        hero_005003D0.blink_delay_range = 0x68; hero_005003D0.substate = 0;
        (*(vu0_q *)&hero_005003D0.intended_vel = *(vu0_q *)&hero_005003D0.resolved_velocity);
        if (!animate) goto finish;
        if (hero_005003D0.body_kind == 1) { hero_anim_set(4, 0, 7.0f); return 1; }
        if (hero_005003D0.body_kind == 3) { hero_anim_set(0x15, 0, 7.0f); return 1; }
        if (hero_005003D0.ground_clearance > 1.75f) { hero_anim_set(11, 0, 10.0f); hero_005003D0.substate = 1; goto finish; }
        hero_anim_set(10, 0, 8.0f); goto finish;
    case 0xb0:
        hero_005003D0.state_type = 0x25; qzero(&hero_005003D0.intended_vel); hero_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x7a, 0, 6.0f); goto finish;
    case 0x8: {
        s32 n = -2;
        hero_005003D0.state_type = 5; hero_005003D0.blink_delay_range = 0x68; hero_005003D0.camera_request = 0;
        if (hero_005003D0.speed_own_a > 0.09f) hero_scale_velocity(0.09f / hero_005003D0.speed_own_a);
        *(s32 *)&hero_005003D0.sink_override = 0; (*(vu0_q *)&hero_005003D0.intended_vel = *(vu0_q *)&hero_005003D0.vel);
        if (!animate) goto finish;
        hero_anim_set(0x13, 0, n); goto finish; }
    case 0x7: case 0x9: case 0xa: case 0xb: case 0xc: case 0xd: case 0xe: case 0xf: case 0x10: case 0x11: case 0x12: case 0x1b: case 0x28: case 0x29: case 0x38: case 0x45: case 0x48: case 0x54: case 0x5f: case 0x69: case 0x6b: case 0x73: case 0x86: case 0xa2: case 0xa7: case 0xac:
        if (hero_005003D0.state != 0x86 && hero_005003D0.ground_moby &&
            (hero_005003D0.ground_moby->oclass == 0x9B9 || hero_005003D0.ground_moby->oclass == 0xF05)) {
            hero_change_state(0x86, 1); return 0;
        }
        if (hero_005003D0.on_no_jump_ground && hero_005003D0.stuck_frames < 12) {
            if (hero_005003D0.frames_off_any == 0 || hero_005003D0.ground_clearance < 1.0f) { hero_change_state(0x7b, 1); return 0; }
        }
        if (hero_005003D0.state != 0x73 && hero_005003D0.gravity_boots_on == 1 && action != 0xe &&
            action != 0x38 && !gravity_cylinder_mode) { hero_change_state(0x73, 1); return 0; }
        if (hero_005003D0.prev_state == 0x11 && !hero_005003D0.unk_285E) hero_005003D0.unk_285F++;
        else hero_005003D0.unk_285F = 0;
        if (hero_005003D0.unk_212) {
            hero_005003D0.state = hero_005003D0.prev_state; hero_005003D0.substate = old_state_type; hero_005003D0.state_timer = hero_005003D0.prev_state_timer;
            return 0;
        }
        hero_005003D0.state_type = 4;
        if ((u32)(action - 0x28) < 2) hero_005003D0.camera_request = 3; else hero_005003D0.camera_request = 0x50;
        if (hero_005003D0.state == 0x7 || hero_005003D0.state == 0xf || hero_005003D0.state == 0xd ||
            (hero_005003D0.state == 0xb && hero_005003D0.prev_state_type != 0x4) || hero_005003D0.state == 0x69) {
            oldWeapon = hero_005003D0.ground_sound_class;
            hero_footstep_sound(oldWeapon, 0, 0, 30);
            hero_footstep_sound(oldWeapon, 1, 0, 30);
        }
        (*(vu0_q *)&hero_005003D0.intended_vel = *(vu0_q *)&hero_005003D0.resolved_velocity);
        if (hero_005003D0.state != 0x12 && hero_005003D0.in_puddle && hero_005003D0.pos.z < hero_005003D0.water_height + 0.5f)
            hero_water_splash(3, 0x10, 0);
        if (hero_005003D0.state == 0x6b) hero_play_sound(8, 0);
        hero_005003D0.smoothed_ground_z = hero_005003D0.pos.z; hero_005003D0.air_gravity = 0.011880001f; hero_005003D0.velocity_key = -1; hero_005003D0.jump_air_accel = 0.008f; hero_005003D0.past_jump_apex = 0; hero_005003D0.landed_frames = 0; *(u32 *)&hero_005003D0.jump_pending = 0; *(u32 *)&hero_005003D0.jump_given = 0; hero_005003D0.velocity_keys_active = 0; hero_005003D0.jump_air_decel = 0.0044f; hero_005003D0.fall_start_distance = 2.5f; hero_005003D0.strafe_flag_wade2 = hero_005003D0.strafe_flag_wade; hero_005003D0.jump_max_frames = 0x43; hero_005003D0.jump_blocked_ahead = 0; hero_005003D0.jump_allows_items = 0; hero_005003D0.can_chain_flip = 0; hero_005003D0.can_double_jump = 0; hero_005003D0.fall_delay_frames = 0x3a; hero_005003D0.glide_min_frames = 0; hero_005003D0.jump_anim_retime_scale = 0.5f; hero_005003D0.jump_air_max = 0.12340001f; hero_005003D0.jump_air_turn_cap = 0.30019665f; hero_005003D0.jump_max_fall = 1.0000001f; hero_005003D0.jump_apex_gravity = 0.0f; hero_005003D0.unk_46F[0] = 0; hero_005003D0.unk_285C = 0;
        if (hero_005003D0.state == 0x7 || hero_005003D0.state == 0x69) {
            hero_005003D0.jump_height = 1.42f; hero_005003D0.jump_capsule_bottom = 0.6f; hero_005003D0.jump_peak_frame = 18.0f; hero_005003D0.jump_land_frame = 30.0f;
            hero_005003D0.jump_land_key = 12.0f; hero_005003D0.jump_max_height = 2.7f; hero_005003D0.jump_min_height = 1.42f; hero_005003D0.jump_up_frames = 14; hero_005003D0.jump_push_frames = 1;
            hero_005003D0.jump_allows_items = 1; hero_005003D0.can_chain_flip = 1; hero_005003D0.can_double_jump = 1;
            if (level_current_005003D0 == 0) {
                hero_005003D0.jump_min_height = first_level_jump_apex; hero_005003D0.glide_min_frames = 0x8e; hero_005003D0.fall_delay_frames = 0x8e; hero_005003D0.jump_max_height = D_L01_001DBCF4;
                hero_005003D0.jump_height = first_level_jump_apex; hero_005003D0.air_gravity = first_level_jump_gravity * 0.00040000002f; hero_005003D0.camera_request = 0;
            }
            hero_005003D0.jump_apex_gravity = hero_005003D0.air_gravity * 1.17f;
        }
        else if (hero_005003D0.state == 0x86) {
            hero_005003D0.jump_height = hero_state86_jump_apex; hero_005003D0.jump_push_frames = 1; hero_005003D0.jump_capsule_bottom = 0.6f; hero_005003D0.jump_peak_frame = 18.0f;
            hero_005003D0.jump_land_frame = 30.0f; hero_005003D0.jump_land_key = 12.0f; hero_005003D0.jump_max_height = hero_state86_jump_apex + 0.5f;
            hero_005003D0.jump_min_height = hero_state86_jump_apex; hero_005003D0.jump_up_frames = 14; hero_005003D0.jump_max_frames = 333; hero_005003D0.fall_start_distance = 300.0f;
            hero_005003D0.air_gravity = hero_state86_jump_gravity * 0.00040000002f; hero_005003D0.glide_min_frames = 1000; hero_005003D0.fall_delay_frames = 1000;
            hero_005003D0.jump_air_max = 0.14000002f;
            if (camera_setting_005003D0 != 2) {
                initialize_moby_transform_history(hero_005003D0.body_moby, (char *)&hero_005003D0.unk_1B74[28]);
                moby_trail_add((MobyTransformTrail *)&hero_005003D0.unk_1B74[28], 70, 2, 0.0f);
                moby_trail_add((MobyTransformTrail *)&hero_005003D0.unk_1B74[28], 35, 4, 0.0f);
                moby_trail_add((MobyTransformTrail *)&hero_005003D0.unk_1B74[28], 17, 6, 0.0f);
            }
        }
        else if (hero_005003D0.state == 0x12) {
            hero_005003D0.jump_height = 0.1f; hero_005003D0.jump_push_frames = 2; hero_005003D0.jump_capsule_bottom = 0.6f; hero_005003D0.jump_peak_frame = 18.0f; hero_005003D0.jump_land_frame = 28.0f;
            hero_005003D0.jump_land_key = 14.0f; hero_005003D0.jump_max_height = 0.2f; hero_005003D0.jump_min_height = 0.1f; hero_005003D0.jump_up_frames = 8; hero_005003D0.can_double_jump = 1;
            if (hero_005003D0.water_depth < 1.25f) {
                hero_005003D0.jump_min_height = 1.95f; hero_005003D0.jump_push_frames = 4; hero_005003D0.jump_max_height = 1.98f; hero_005003D0.jump_height = hero_005003D0.jump_min_height;
            } else {
                hero_set_up_component((HeroVecQword *)&hero_005003D0.intended_vel, (HeroVecQword *)&hero_005003D0.intended_vel, hero_005003D0.jump_pending);
                hero_005003D0.jump_min_height = 1.95f; hero_005003D0.jump_push_frames = 4; hero_005003D0.jump_max_height = 1.98f; hero_005003D0.jump_height = hero_005003D0.jump_min_height;
            }
            hero_005003D0.item_select_blocked = 1;
        }
        else if (hero_005003D0.state == 0x38) {
            hero_005003D0.jump_height = 5.5f; hero_005003D0.jump_push_frames = 4; hero_005003D0.jump_capsule_bottom = 0.6f; hero_005003D0.jump_peak_frame = 18.0f;
            hero_005003D0.jump_land_frame = 26.0f; hero_005003D0.jump_land_key = 13.0f; hero_005003D0.jump_max_height = 5.55f; hero_005003D0.jump_min_height = 5.5f;
            hero_005003D0.jump_up_frames = 2; hero_005003D0.jump_max_frames = 100; hero_005003D0.unk_46F[0] = 1;
            hero_damage(1);
            player_bolts_005003D0[0x5a] = 0; player_bolts_005003D0[0x5b] = 0;
            if (hero_was_in_state_within(0x38, 100) || hero_005003D0.health == 0) {
                hero_005003D0.sink_jump_count++;
                if (hero_005003D0.sink_jump_count > 2 || hero_005003D0.health == 0) {
                    if ((s32)hero_005003D0.body_moby->pclass->sequences[88]) hero_change_state(0x7e, 1);
                    else hero_change_state(0x39, 1);
                    return 0;
                }
            } else hero_005003D0.sink_jump_count = 0;
            hero_005003D0.fall_delay_frames = 125; hero_005003D0.air_gravity = 0.006f; hero_005003D0.foot_smoke_timer = 4; hero_005003D0.foot_spark_timer = 3;
        }
        else if (hero_005003D0.state == 0x6b) {
            f32 height;
            hero_005003D0.state_type = 25;
            if (hero_005003D0.pos.z < hero_005003D0.quicksand_height) height = hero_005003D0.quicksand_height - hero_005003D0.pos.z; else height = hero_005003D0.jump_pending;
            hero_005003D0.jump_height = height + 1.7f; hero_005003D0.jump_push_frames = 4; hero_005003D0.jump_capsule_bottom = 0.6f; hero_005003D0.jump_peak_frame = 18.0f; hero_005003D0.jump_land_frame = 30.0f;
            hero_005003D0.jump_land_key = 12.0f; hero_005003D0.jump_max_height = height + 1.75f; hero_005003D0.jump_min_height = height + 1.7f; hero_005003D0.jump_up_frames = 16; hero_005003D0.unk_46F[0] = 1;
        }
        else if (hero_005003D0.state == 0x28) {
            hero_005003D0.jump_height = 2.4f; hero_005003D0.jump_push_frames = 4; hero_005003D0.jump_capsule_bottom = 0.8f; hero_005003D0.jump_peak_frame = 18.0f;
            hero_005003D0.jump_land_frame = 28.0f; hero_005003D0.jump_land_key = 14.0f; hero_005003D0.jump_max_height = 2.45f; hero_005003D0.jump_min_height = 2.4f;
            hero_005003D0.jump_up_frames = 14; hero_005003D0.state_type = 15; hero_005003D0.air_gravity = 0.0108f; hero_005003D0.grind_search_flag = 0;
        }
        else if (hero_005003D0.state == 0x29) {
            hero_005003D0.jump_height = 2.5f; hero_005003D0.jump_push_frames = 2; hero_005003D0.jump_capsule_bottom = 0.8f; hero_005003D0.jump_peak_frame = 18.0f;
            hero_005003D0.jump_land_frame = 31.0f; hero_005003D0.jump_land_key = 14.0f; hero_005003D0.jump_max_height = 2.55f; hero_005003D0.jump_min_height = 2.5f;
            hero_005003D0.jump_up_frames = 8; hero_005003D0.state_type = 15; hero_005003D0.air_gravity = 0.0096f; hero_005003D0.grind_search_flag = 0;
        }
        else if (hero_005003D0.state == 0x9) {
            hero_005003D0.jump_height = 1.42f; hero_005003D0.jump_push_frames = 1; hero_005003D0.jump_capsule_bottom = 0.6f; hero_005003D0.jump_peak_frame = 18.0f;
            hero_005003D0.jump_land_frame = 29.0f; hero_005003D0.jump_land_key = 11.0f; hero_005003D0.jump_max_height = 2.7f; hero_005003D0.jump_min_height = 1.42f;
            hero_005003D0.jump_up_frames = 14; hero_005003D0.jump_air_max = 0.12340001f;
            if (level_current_005003D0 == 0) {
                hero_005003D0.jump_min_height = first_level_jump_apex; hero_005003D0.glide_min_frames = 0x8e; hero_005003D0.fall_delay_frames = 0x8e; hero_005003D0.jump_max_height = D_L01_001DBCF4;
                hero_005003D0.jump_height = first_level_jump_apex; hero_005003D0.air_gravity = first_level_jump_gravity * 0.00040000002f;
            }
            hero_005003D0.jump_allows_items = 1;
            hero_005003D0.can_chain_flip = 1;
            hero_005003D0.can_double_jump = 1;
        }
        else if (hero_005003D0.state == 0x73) {
            hero_005003D0.jump_capsule_bottom = 0.6f; hero_005003D0.jump_peak_frame = 18.0f; hero_005003D0.jump_land_frame = 30.0f; hero_005003D0.jump_land_key = 12.0f; hero_005003D0.jump_max_height = 2.75f; hero_005003D0.jump_height = 2.7f; hero_005003D0.jump_push_frames = 4; hero_005003D0.jump_min_height = 2.7f; hero_005003D0.jump_up_frames = 4; hero_005003D0.jump_allows_items = 1; hero_005003D0.unk_46F[0] = 1; hero_005003D0.can_chain_flip = 0; hero_005003D0.can_double_jump = 0;
            if (level_current_005003D0 == 0x15) {
                hero_005003D0.jump_air_max = 0.070338f;
                if (hero_005003D0.speed > 0.070338f) hero_005003D0.speed = 0.070338f;
            }
        }
        else if (hero_005003D0.state == 0x45) {
            hero_005003D0.jump_height = 1.8f; hero_005003D0.jump_push_frames = 1; hero_005003D0.jump_capsule_bottom = 0.6f; hero_005003D0.jump_peak_frame = 15.0f; hero_005003D0.jump_land_frame = 22.0f;
            hero_005003D0.jump_land_key = 12.0f; hero_005003D0.jump_max_height = 1.85f; hero_005003D0.jump_min_height = 1.8f; hero_005003D0.jump_up_frames = 12;
            hero_005003D0.air_gravity = 0.0076f;
            pad_history_clear(0);
            hero_005003D0.jump_air_decel = 0.020000001f; hero_005003D0.jump_air_max = 0.06600001f;
        }
        else if (hero_005003D0.state == 0x54) {
            hero_005003D0.jump_height = 2.7f; hero_005003D0.jump_land_frame = 20.0f; hero_005003D0.jump_push_frames = 1; hero_005003D0.jump_capsule_bottom = 0.5f; hero_005003D0.jump_peak_frame = 15.5f;
            hero_005003D0.jump_land_key = 20.0f; hero_005003D0.jump_max_height = 2.75f; hero_005003D0.jump_min_height = 2.7f; hero_005003D0.jump_up_frames = 8;
            hero_005003D0.air_gravity = 0.010000001f; hero_005003D0.jump_anim_retime_scale = 1.0f; hero_005003D0.jump_air_decel = 0.020000001f; hero_005003D0.jump_air_max = 0.10000001f;
        }
        else if (hero_005003D0.state == 0xa) {
            hero_005003D0.jump_height = 1.9f; hero_005003D0.jump_push_frames = 4; hero_005003D0.jump_capsule_bottom = 0.6f; hero_005003D0.jump_peak_frame = 18.0f; hero_005003D0.jump_land_frame = 29.0f;
            hero_005003D0.jump_land_key = 10.0f; hero_005003D0.jump_max_height = 1.95f; hero_005003D0.jump_min_height = 1.9f; hero_005003D0.jump_up_frames = 12;
            hero_005003D0.air_gravity = 0.0044f; hero_005003D0.can_chain_flip = 1; hero_005003D0.jump_max_frames = 100; hero_005003D0.fall_delay_frames = 75;
            hero_005003D0.glide_min_frames = 0x3a;
        }
        else if (hero_005003D0.state == 0x10) {
            hero_005003D0.jump_push_frames = 4; hero_005003D0.jump_height = 1.5f; hero_005003D0.jump_capsule_bottom = 0.8f; hero_005003D0.jump_peak_frame = 18.0f; hero_005003D0.jump_land_frame = 30.0f;
            hero_005003D0.jump_land_key = 11.0f; hero_005003D0.jump_max_height = 1.55f; hero_005003D0.jump_min_height = 1.5f; hero_005003D0.jump_up_frames = 1;
            rumble_start_id(20, 0);
            hero_005003D0.jump_max_height = 0.9f; hero_005003D0.jump_height = 0.4f; hero_005003D0.jump_min_height = 0.4f;
            if (hero_005003D0.carried_distance < 0.40000004f && camera_setting_005003D0 != 2) {
                initialize_moby_transform_history(hero_005003D0.body_moby, (char *)&hero_005003D0.unk_1B74[28]);
                moby_trail_add((MobyTransformTrail *)&hero_005003D0.unk_1B74[28], 40, 2, 0.0f);
                moby_trail_add((MobyTransformTrail *)&hero_005003D0.unk_1B74[28], 20, 4, 0.0f);
                moby_trail_add((MobyTransformTrail *)&hero_005003D0.unk_1B74[28], 10, 6, 0.0f);
            }
            hero_005003D0.can_chain_flip = 1; hero_005003D0.speed_target2 = 0.23000002f; hero_005003D0.air_gravity = 0.0034000003f; hero_005003D0.jump_air_accel = 0.0176f;
            hero_005003D0.jump_air_decel = 0.020000001f;
        }
        else if (hero_005003D0.state == 0x1b) {
            hero_005003D0.jump_height = 2.0f; hero_005003D0.jump_push_frames = 3; hero_005003D0.jump_capsule_bottom = 0.85f; hero_005003D0.jump_peak_frame = 20.0f;
            hero_005003D0.jump_land_frame = 29.0f; hero_005003D0.jump_land_key = 19.0f; hero_005003D0.jump_max_height = 2.05f; hero_005003D0.jump_min_height = 2.0f;
            hero_005003D0.jump_anim_retime_scale = 1.0f; hero_005003D0.air_gravity = 0.010000001f; hero_005003D0.jump_up_frames = 1; *(s32 *)&hero_005003D0.jump_forward_step = 0;
            hero_005003D0.unk_46F[0] = 1; hero_005003D0.no_hold = 1; hero_005003D0.no_firing = 1; hero_005003D0.can_chain_flip = 1;
        }
        else if (hero_005003D0.state == 0x48) {
            hero_005003D0.jump_height = 1.55f; hero_005003D0.jump_land_frame = 14.0f; hero_005003D0.jump_push_frames = 11; hero_005003D0.jump_capsule_bottom = 0.85f;
            hero_005003D0.jump_peak_frame = 8.0f; hero_005003D0.jump_land_key = 14.0f; hero_005003D0.jump_max_height = 1.59f; hero_005003D0.jump_min_height = 1.55f;
            hero_005003D0.jump_up_frames = 1; *(s32 *)&hero_005003D0.jump_forward_step = 0; hero_005003D0.air_gravity = 0.0112000005f;
        }
        else if (hero_005003D0.state == 0x11) {
            hero_005003D0.jump_push_frames = 7; hero_005003D0.jump_capsule_bottom = 0.6f; hero_005003D0.jump_peak_frame = 12.0f; hero_005003D0.jump_land_frame = 20.0f;
            hero_005003D0.jump_land_key = 10.0f; hero_005003D0.jump_up_frames = 10;
            if (hero_005003D0.unk_285E) {
                f32 lim = 7.0f, w = hero_005003D0.unk_2860;
                hero_005003D0.boost_jump_speed = 0.09800001f; hero_005003D0.jump_max_height = 3.35f; hero_005003D0.jump_min_height = 3.3f;
                if (w > lim) {
                    f32 t = (w - lim) / 4.2f;
                    if (t > 0.7f) t = 0.7f;
                    t += 1.0f;
                    hero_005003D0.boost_jump_speed = t * 0.09800001f;
                }
            } else {
                hero_005003D0.boost_jump_speed = 0.034f; hero_005003D0.jump_max_height = 1.85f; hero_005003D0.jump_min_height = 1.8f;
            }
            hero_005003D0.unk_46F[0] = 1; hero_005003D0.jump_height = hero_005003D0.jump_min_height;
            rumble_start_id(0x1b, 0);
            hero_005003D0.fall_delay_frames = 0x43; hero_005003D0.air_gravity = 0.011600001f; (*(vu0_q *)&hero_005003D0.wall_jump_normal = *(vu0_q *)&hero_005003D0.wall_normal);
            hero_005003D0.unk_285C = 1; hero_005003D0.item_select_blocked = 1; hero_005003D0.jump_allows_items = 1;
        }
        else if (hero_005003D0.state == 0xd) {
            hero_005003D0.jump_push_frames = 7; hero_005003D0.jump_capsule_bottom = 0.6f; hero_005003D0.jump_peak_frame = 26.0f; hero_005003D0.jump_land_frame = 38.0f;
            hero_005003D0.jump_land_key = 18.0f; hero_005003D0.jump_max_height = 4.07f; hero_005003D0.jump_up_frames = 12; hero_005003D0.jump_height = 4.0f;
            hero_005003D0.jump_min_height = 4.0f;
            rumble_start_id(20, 0);
            hero_005003D0.fall_start_distance = 4.5f; hero_005003D0.jump_max_frames = 100; hero_005003D0.jump_air_max = 0.038000003f; hero_005003D0.glide_min_frames = 31;
            if (hero_005003D0.carried_distance < 0.40000004f && camera_setting_005003D0 != 2) {
                initialize_moby_transform_history(hero_005003D0.body_moby, (char *)&hero_005003D0.unk_1B74[28]);
                moby_trail_add((MobyTransformTrail *)&hero_005003D0.unk_1B74[28], 40, 3, 0.0f);
                moby_trail_add((MobyTransformTrail *)&hero_005003D0.unk_1B74[28], 20, 5, 0.0f);
            }
            hero_005003D0.can_chain_flip = 1;
        }
        else if (hero_005003D0.state == 0xf) {
            hero_005003D0.jump_height = 1.65f; hero_005003D0.jump_push_frames = 7; hero_005003D0.jump_capsule_bottom = 0.6f; hero_005003D0.jump_peak_frame = 50.0f;
            hero_005003D0.jump_land_frame = 64.0f; hero_005003D0.jump_land_key = 28.0f; hero_005003D0.jump_max_height = 1.7f; hero_005003D0.jump_min_height = 1.65f;
            hero_005003D0.jump_up_frames = 4; hero_005003D0.fall_start_distance = 4.5f; hero_005003D0.jump_max_frames = 0x6c; hero_005003D0.jump_air_max = 0.06600001f;
            hero_005003D0.glide_min_frames = 0x47; hero_005003D0.no_grab_timer = 0x3a; hero_005003D0.velocity_keys_active = 1;
            if (display_is_50hz) hero_005003D0.velocity_keys_start_frame = 0x1c; else hero_005003D0.velocity_keys_start_frame = 0x1d;
            hero_005003D0.velocity_keys_end_frame = hero_005003D0.velocity_keys_start_frame + 0x1e;
            hero_005003D0.keyed_move_target_frame = 29.0f;
            hero_005003D0.keyed_apex_anim_frame = 50.0f;
            hero_005003D0.keyed_anim_target_frame = 0x48;
            hero_005003D0.velocity_keys = D_L01_001DBE58;
            hero_005003D0.can_chain_flip = 1;

        }
        else if (hero_005003D0.state == 0xe) {
            f32 h = hero_005003D0.ground_clearance, v = 0.7f;
            if (h < 2.0f) v = (2.5f - h) * 0.5f + v;
            hero_005003D0.jump_height = v; hero_005003D0.jump_push_frames = -1; hero_005003D0.jump_capsule_bottom = 0.6f; hero_005003D0.jump_peak_frame = 32.0f; hero_005003D0.jump_land_frame = 43.0f; hero_005003D0.jump_land_key = 19.0f; hero_005003D0.jump_max_height = v + 0.05f; hero_005003D0.jump_min_height = v; hero_005003D0.jump_up_frames = 12; hero_005003D0.jump_anim_retime_scale = 1.0f; hero_005003D0.jump_air_max = 0.095000006f; hero_005003D0.glide_min_frames = 0x19;
        }
        else if (hero_005003D0.state == 0xb) {
            hero_005003D0.jump_height = 3.2f; hero_005003D0.jump_push_frames = 1; hero_005003D0.jump_capsule_bottom = 0.6f; hero_005003D0.jump_peak_frame = 18.0f; hero_005003D0.jump_land_frame = 31.0f; hero_005003D0.jump_land_key = 24.0f; hero_005003D0.jump_max_height = 3.25f; hero_005003D0.jump_min_height = 3.2f; hero_005003D0.jump_up_frames = 12; hero_005003D0.fall_start_distance = 4.5f; hero_005003D0.fall_delay_frames = 0x2a; hero_005003D0.jump_anim_retime_scale = 1.0f; hero_005003D0.unk_46F[0] = 1;
            hero_005003D0.flip_yaw = hero_yaw_back(8);
            (*(vu0_q *)&hero_005003D0.flip_facing_vec = *(vu0_q *)&hero_005003D0.facing_dir);
            hero_005003D0.flip_direction = hero_strafe_side();
            hero_005003D0.flip_drift_yaw = hero_005003D0.move_angle;
            (*(vu0_q *)&hero_005003D0.flip_move_dir = *(vu0_q *)&hero_005003D0.move_dir);
            if (hero_005003D0.speed_own_b > 0.030000001f) hero_005003D0.flip_target_speed = hero_005003D0.speed_own_b;
            else hero_005003D0.flip_target_speed = 0.0f;
            ((HeroChangeStateHolostarClankHero *)&(*(struct Hero *)&hero_005003D0))->u[0x12b] = 0;
            hero_005003D0.jump_allows_items = 1;
            if ((hero_005003D0.lockon_strafing || (hero_005003D0.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0))) && hero_005003D0.stick_mag > 0.3f) {
                hero_stick_move(0, hero_005003D0.speed_target);

                hero_005003D0.flip_drift_yaw = hero_005003D0.move_angle;
                (*(vu0_q *)&hero_005003D0.flip_move_dir = *(vu0_q *)&hero_005003D0.lockon_strafe_heading_vec);
                hero_005003D0.flip_drift_speed = 0.10000001f;
                hero_005003D0.is_strafe_flip = 1;
            } else hero_005003D0.is_strafe_flip = 0;
            hero_005003D0.can_chain_flip = 1;
        }
        if (hero_005003D0.fall_start_distance == 0.0f) hero_005003D0.fall_start_distance = hero_005003D0.jump_height * 1.5f;
        if (!animate) goto finish;
        if (hero_005003D0.state == 0x7 || hero_005003D0.state == 0x69) hero_anim_set(7, 1, -4.0f);
        else if (hero_005003D0.state == 0x73) hero_anim_set(7, 0, 4.0f);
        else if (hero_005003D0.state == 0x86) hero_anim_set(7, 0, 4.0f);
        else if (hero_005003D0.state == 0x12) hero_anim_set(0x59, 1, -4.0f);
        else if (hero_005003D0.state == 0x38) hero_anim_set(0x3e, 0, 3.0f);
        else if (hero_005003D0.state == 0x6b) hero_anim_set(7, 0, 4.0f);
        else if (hero_005003D0.state == 0x28) hero_anim_set(0x48, 4, 4.0f);
        else if (hero_005003D0.state == 0x29) {
            s32 turn = 0x1e;
            if (angle_between(hero_005003D0.rot.z, fast_atan2(hero_005003D0.rail_point.x - hero_005003D0.prev_rail_point.x, hero_005003D0.rail_point.y - hero_005003D0.prev_rail_point.y)) > 1.5707964f) turn = 0x1f;
            hero_anim_set(turn, 0, 4.0f);
        }
        else if (hero_005003D0.state == 0x9) {
            index = (s32)hero_005003D0.anim_frame;
            animation_41 = 8;
            if (hero_sequence_passthrough(ratchet_moby[0x42]) == 4) animation_41 = D_L01_001DBE38[index];
            hero_anim_set(animation_41, 0, 4.0f);
        }
        else if (hero_005003D0.state == 0x45) hero_anim_set(0x16, 5, 4.0f);
        else if (hero_005003D0.state == 0x54) hero_anim_set(3, 5, 2.0f);
        else if (hero_005003D0.state == 0xa) hero_anim_set(0x12, 0, 4.0f);
        else if (hero_005003D0.state == 0x10) {
            if (hero_005003D0.prev_state_type == 4 || (hero_005003D0.prev_state == 4 && hero_005003D0.state_timer < 6)) {
                hero_anim_set(0x26, 0, 7.0f);
                (u16)hero_005003D0.jump_push_frames += 2;
            } else hero_anim_set(0x26, 0, 4.0f);
        }
        else if (hero_005003D0.state == 0x1b) hero_anim_set(0x22, 2, 2.0f);
        else if (hero_005003D0.state == 0x48) hero_anim_set(9, 0, 3.0f);
        else if (hero_005003D0.state == 0x11) hero_anim_set(0x23, 2, 6.0f);
        else if (hero_005003D0.state == 0xd) hero_anim_set(0x11, 0, 4.0f);
        else if (hero_005003D0.state == 0xe) { hero_anim_set(0x16, 3, 6.0f); hero_005003D0.anim_rate = 0.96000004f; }
        else if (hero_005003D0.state == 0xf) hero_anim_set(0x15, 0, 4.0f);
        else if (hero_005003D0.state == 0xb) {
            s32 a = hero_005003D0.flip_direction + 0x1c;
            if (level_current_b[0xd]) {
                if (a == 0x1c) a = 0x1d;
                else if (a == 0x1d) a = 0x1c;
            }
            if (hero_005003D0.prev_state_type == 4) { hero_anim_set(a, 1, 3.0f); hero_005003D0.jump_push_frames = 1; }
            else hero_anim_set(a, 0, 4.0f);
        }
        goto finish;
    case 0x13: case 0x14: case 0x15: case 0x22: case 0x4d: case 0x88:
        if (hero_005003D0.scale_step && hero_005003D0.state == 0x15) {
            hero_005003D0.state = hero_005003D0.prev_state; hero_005003D0.substate = old_state_type; hero_005003D0.state_timer = hero_005003D0.prev_state_timer;
            return 0;
        }
        hero_005003D0.state_type = 6;
        if (hero_005003D0.look_cam_mode == 2 && (u32)(hero_005003D0.state - 0x13) < 3) {
            if (usage_records[1].count < 0xFFFF) usage_records[1].count++;
            if (usage_records[1].maximum < (play_time_ticks * 5 + 2) / 6) usage_records[1].maximum = (play_time_ticks * 5 + 2) / 6;
            usage_records[1].levels = (usage_records[1].levels | (1u << level_current_005003D0)) | 0x80000000u;
            if (hero_005003D0.item_slots[0].item == 0x7f && ammo_get(-1)) whip_throw();
            else wrench_throw();
            hero_005003D0.state = hero_005003D0.prev_state; hero_005003D0.state_type = hero_005003D0.prev_state_type;
            return 0;
        }
        if (hero_005003D0.item_slots[0].item == 0x7f && !ammo_get(-1)) {
            hero_005003D0.state = hero_005003D0.prev_state; hero_005003D0.state_type = hero_005003D0.prev_state_type;
            return 0;
        }
        if (action != 0x88) hero_005003D0.camera_request = 0;
        hero_005003D0.attack_speed_scale = 1.0f; hero_005003D0.heading_locked = 0; hero_005003D0.melee_target = 0; hero_005003D0.wrench_hit_latch = 0;
        switch (hero_005003D0.state) {
        case 0x14:
            if (usage_records[0].count < 0xFFFF) usage_records[0].count++;
            if (usage_records[0].maximum < (play_time_ticks * 5 + 2) / 6) usage_records[0].maximum = (play_time_ticks * 5 + 2) / 6;
            usage_records[0].levels = (usage_records[0].levels | (1u << level_current_005003D0)) | 0x80000000u;
            hero_005003D0.camera_request = 0x50; hero_005003D0.attack_record = 4; hero_005003D0.remembered_gun = 0;
            hero_auto_aim(8.0f, 1.0471976f, -1.0f); *(u32 *)&hero_005003D0.unk_BE0 = 0;
            if (animate) {
                selected_14 = hero_005003D0.prev_state == 0xb && hero_005003D0.prev_state_timer < 35 ? 14 : 9;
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
            hero_005003D0.attack_record = 3; hero_005003D0.remembered_gun = 0;
            hero_auto_aim(14.0f, 0.5235988f, -1.0f);
            hero_005003D0.wrench_throw_flip = hero_005003D0.wrench_throw_flip == 0;
            if (hero_005003D0.lockon_strafing || (hero_005003D0.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0))) {
                hero_005003D0.heading_locked = 1; hero_005003D0.attack_target_yaw = hero_005003D0.rot.z;
            }
            if (animate) {
                selected_15 = hero_005003D0.body_moby->cur_seq == 0x1A ? 2 : 4;
                if (hero_005003D0.prev_state == 0x1) selected_15 = 14;
                hero_anim_set(0x1A, 0, (f32)selected_15); hero_queue_sequence(6, 21);
            }
            goto finish;
        case 0x88:
            hero_005003D0.attack_record = 3;
            if (animate) {
                selected_83 = hero_005003D0.body_moby->cur_seq == 0x1A ? 2 : 8;
                if (hero_005003D0.prev_state == 0x1) selected_83 = 14;
                hero_anim_set(0x1A, 0, (f32)selected_83);
            }
            goto finish;
        case 0x13:
        {
        s32 *entry = hero_melee_attack_table[hero_005003D0.attack_record];
        hero_005003D0.remembered_gun = 0; mode = 0;
        if ((hero_005003D0.prev_state == 0x13 && (f32)entry[2] > hero_005003D0.anim_frame) ||
            (hero_005003D0.prev_state2 == 0x13 && hero_005003D0.state_timer + hero_005003D0.prev_state_timer < 22)) mode = (entry[1] + 1) % 3;
        }
        hero_005003D0.attack_record = mode;
        hero_auto_aim(5.0f, 0.7853982f, 0.7853982f);
        if (animate) {
            current = 0;
            if (mode == 0) { ammo_use(-1, 1); selected_13 = 4; D_L01_001DD67C = 1; }
            else if (mode == 1) { ammo_use(-1, 1); current = 2; D_L01_001DD67C = 1; selected_13 = 6; }
            else { ammo_use(-1, 1); current = 4; D_L01_001DD67C = 1; selected_13 = 6; }
            if (hero_005003D0.heading_locked && mode < 2) {
                if (hero_005003D0.gravity_mode) angle_13 = hero_frame_yaw((&hero_005003D0.attack_dir), 0);
                else angle_13 = angle_between(hero_005003D0.attack_target_yaw, hero_005003D0.rot.z);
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
            struct HeroChangeRow *row = hero_melee_attack_table[hero_005003D0.attack_record];
            m4d = 0;
            if ((hero_005003D0.prev_state_type == 0x6 || (hero_005003D0.prev_state_type2 == 0x6 && (u32)(hero_005003D0.body_moby->cur_seq - 15) < 2)) &&
                row->unk_00 == 0 && (f32)row->unk_08 > hero_005003D0.anim_frame) m4d = (row->unk_04 + 1) % 2;
            hero_005003D0.attack_record = m4d + 7;
            hero_auto_aim(5.0f, 0.7853982f, 0.7853982f);
            if (animate) hero_anim_set(m4d + 0xF, 2, 3.0f);
            goto finish; }
        case 0x22:
            if (animate) hero_anim_set(0x29, 7, 7.0f);
            goto finish;
        }
        goto finish;
    case 0x72:
        hero_005003D0.state_type = 6; hero_005003D0.wrench_hit_latch = 0;
        if (hero_005003D0.prev_state == 0x72) hero_005003D0.attack_record = hero_melee_attack_table[hero_005003D0.attack_record][1] == 0 ? 6 : 5;
        else hero_005003D0.attack_record = 5;
        {
            s32 kind = hero_melee_attack_table[hero_005003D0.attack_record][1];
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
        hero_005003D0.state_type = 15; hero_005003D0.wrench_hit_latch = 0;
        if (hero_005003D0.prev_state == 0x2a) hero_005003D0.attack_record = hero_005003D0.attack_record == 0; else hero_005003D0.attack_record = 0;
        if (!animate) goto finish;
        hero_anim_set(hero_005003D0.attack_record + 0x46, 0, 3.0f);
        {
            u32 object = hero_item_moby_in_slot(0);
            if (moby_is_wrench((u8 *)object)) moby_anim_blend((u8 *)object, hero_005003D0.attack_record + 0xC, 0, 3);
        }
        goto finish;
    case 0x7c:
        hero_005003D0.state_type = 10; hero_005003D0.camera_request = 0;
        hero_005003D0.pushback_yaw = angle_add(hero_005003D0.rot.z, 3.1415927f);
        vec_scale((&hero_005003D0.unk_BB0[0]), (&hero_005003D0.facing_dir), -1.0f); hero_005003D0.speed = 0.18f;
        if (!animate) goto finish;
        hero_anim_set(0x27, 5, 7.0f); goto finish;
    case 0x16:
        hero_005003D0.camera_request = 0; hero_005003D0.state_type = 7;
        hero_scale_velocity(0.5f); rumble_start_id(18, 0);
        hero_005003D0.unk_20E = 0x25; (*(vu0_q *)&hero_005003D0.intended_vel = *(vu0_q *)&hero_005003D0.resolved_velocity); vec_clamp_length((f32 *)&hero_005003D0.intended_vel, 0.14000002f);
        hit_44 = damage_queue_get(hero_005003D0.body_moby, 1, 0);
        if (hit_44) hero_damage((s32)(hit_44->scale));
        else hero_damage(1);
        hero_005003D0.invulnerable_frames = 64;
        if (!animate) goto finish;
        hero_anim_set(0x10, 3, -3.0f);
        hero_005003D0.body_moby->anim_time = hero_anim_blend_curves[hero_005003D0.anim_blend_curve][hero_005003D0.anim_blend_step++];
        goto finish;
    case 0x91:
        hero_005003D0.state_type = 7; hero_005003D0.camera_request = 0; hero_scale_velocity(0.5f);
        hero_005003D0.no_firing = 1; rumble_start_id(18, 0);
        hit_45 = damage_queue_get(hero_005003D0.body_moby, 8, 0);
        if (hit_45) hero_damage((s32)(hit_45->scale));
        else hero_damage(1);
        hero_005003D0.invulnerable_frames = 64;
        if (!animate) goto finish;
        hero_anim_set(0x74, 1, -3.0f);
        hero_005003D0.body_moby->anim_time = hero_anim_blend_curves[hero_005003D0.anim_blend_curve][hero_005003D0.anim_blend_step++];
        goto finish;
    case 0x6a:
        hero_005003D0.state_type = 0x19; hero_005003D0.camera_request = 0; hero_005003D0.sink_jump_count++;
        hero_play_sound(7, 0);
        hero_005003D0.platform = 0; *(u32 *)&hero_005003D0.speed_target = 0; *(u32 *)&hero_005003D0.speed = 0; hero_005003D0.blink_delay_range = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x58, 0, 7.0f); goto finish;
    case 0x7d:
        hero_005003D0.state_type = 0x19; hero_005003D0.no_cap_timer = 10000; hero_005003D0.camera_request = 0;
        hero_play_sound(7, 0);
        hero_005003D0.blink_delay_range = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x58, 0, 7.0f); goto finish;
    case 0x7e:
        hero_005003D0.state_type = 20; hero_005003D0.quicksand_height = hero_005003D0.ground_z; hero_005003D0.no_cap_timer = 10000;
        hero_005003D0.health = 0; hero_005003D0.camera_request = 0; hero_play_sound(7, 0);
        if (!animate) goto finish;
        hero_anim_set(0x58, 0, 7.0f); goto finish;
    case 0x7f:
        hero_005003D0.state_type = 20; hero_005003D0.no_cap_timer = 10000; hero_005003D0.quicksand_height = hero_005003D0.ground_z;
        hero_005003D0.camera_request = 0; hero_005003D0.health = 0;
        *(vu0_q *)&hero_005003D0.own_moby->position = *(vu0_q *)&hero_005003D0.pos;
        moby_play_sound(7, 0, hero_005003D0.own_moby);
        if (!animate) goto finish;
        hero_anim_set(0x11, 0, 7.0f); goto finish;
    case 0x3f:
        hero_005003D0.state_type = 0; hero_005003D0.camera_request = 0;
        if (hero_005003D0.on_no_jump_ground && hero_005003D0.frames_off_any == 0) { hero_change_state(0x4e, 1); return 0; }
        if (!animate) goto finish;
        hero_anim_set(hero_idle_sequence(0), 0, 7.0f); goto finish;
    case 0x4b:
        hero_005003D0.state_type = 5; hero_005003D0.camera_request = 0;
        if (hero_005003D0.speed_own_a > 0.09f) hero_scale_velocity(0.09f / hero_005003D0.speed_own_a);
        (*(vu0_q *)&hero_005003D0.intended_vel = *(vu0_q *)&hero_005003D0.vel);
        if (!animate) goto finish;
        hero_anim_set(14, 0, 10.0f); goto finish;
    case 0x4f:
        hero_005003D0.state_type = 0; hero_005003D0.camera_request = 0; qzero(&hero_005003D0.intended_vel);
        if (!animate) goto finish;
        hero_anim_set(0x20, 2, 3.0f); goto finish;
    case 0x41:
        hero_005003D0.state_type = 2; (*(vu0_q *)&hero_005003D0.intended_vel = *(vu0_q *)&hero_005003D0.resolved_velocity); hero_005003D0.fall_stickless_decel = 0.0028000001f; hero_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(4, 0, 7.0f); goto finish;
    case 0x44:
        hero_005003D0.state_type = 2; hero_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(4, 0, 7.0f); goto finish;
    case 0x4e:
        hero_005003D0.state_type = 2; (*(vu0_q *)&hero_005003D0.intended_vel = *(vu0_q *)&hero_005003D0.resolved_velocity); hero_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(4, 0, 10.0f); goto finish;
    case 0x42:
        hero_005003D0.state_type = 7; hero_005003D0.camera_request = 0;
        hero_scale_velocity(0.5f);
        (*(vu0_q *)&hero_005003D0.intended_vel = *(vu0_q *)&hero_005003D0.resolved_velocity); vec_clamp_length((f32 *)&hero_005003D0.intended_vel, 0.10000001f);
        damage_launch = damage_queue_get(hero_005003D0.body_moby, 1, 0);
        if (damage_launch) hero_damage((s32)(damage_launch->scale));
        else hero_damage(1);
        hero_005003D0.unk_20E = 0x25;
        if (hero_005003D0.health <= 0) { hero_change_state(0x43, 1); rumble_start_id(18, 0); return 0; }
        rumble_start_id(18, 0);
        hero_005003D0.invulnerable_frames = 0x2a;
        if (!animate) goto finish;
        hero_anim_set(6, 3, -3.0f);
        hero_005003D0.body_moby->anim_time = hero_anim_blend_curves[hero_005003D0.anim_blend_curve][hero_005003D0.anim_blend_step++];
        goto finish;
    case 0x40:
        if (hero_005003D0.on_no_jump_ground && hero_005003D0.frames_off_any == 0) { hero_change_state(0x4e, 1); return 0; }
        hero_005003D0.state_type = 1; hero_005003D0.camera_request = 0;
        hero_005003D0.speed = vec_length_xy((&hero_005003D0.resolved_velocity));
        if (hero_005003D0.prev_state == 0x3) *(u32 *)&hero_005003D0.speed = 0;
        if (hero_005003D0.prev_state_type == 0x0) hero_005003D0.speed = vec_length_xy((&hero_005003D0.momentum));
        hero_005003D0.run_turning = 0; hero_005003D0.skid = 0;
        if (!animate) goto finish;
        hero_anim_set(0x19, 0, 7.0f); goto finish;
    case 0x43:
        hero_005003D0.state_type = 20; (*(vu0_q *)&hero_005003D0.momentum = *(vu0_q *)&hero_005003D0.resolved_velocity); hero_005003D0.health = 0; hero_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(5, 2, 3.0f); goto finish;
    case 0x46:
        hero_005003D0.state_type = 3; hero_005003D0.camera_request = 13;
        hero_005003D0.ledge_pull_gravity = 0.0048f; hero_005003D0.ledge_smoothed_z = hero_005003D0.pos.z;
        if (hero_005003D0.prev_state_type == 0x4) { hero_005003D0.ledge_pull_gravity = hero_005003D0.air_gravity; hero_005003D0.ledge_smoothed_z = hero_005003D0.smoothed_ground_z; }
        if (!animate) goto finish;
        hero_anim_set(8, 14, 6.0f); goto finish;
    case 0x47:
        hero_005003D0.state_type = 3; hero_005003D0.camera_request = 13;
        if (!animate) goto finish;
        hero_anim_set(10, 0, 5.0f); goto finish;
    case 0x49:
        hero_005003D0.state_type = 3; hero_005003D0.camera_request = 13;
        if (!animate) goto finish;
        hero_anim_set(11, 0, 5.0f); goto finish;
    case 0x4a:
        hero_005003D0.state_type = 3; hero_005003D0.camera_request = 13;
        if (!animate) goto finish;
        hero_anim_set(12, 0, 5.0f); goto finish;
    case 0x51:
        hero_005003D0.state_type = 0; hero_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(1, 0, 12.0f); goto finish;
    case 0x59:
        hero_005003D0.state_type = 0; hero_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x12, 0, 6.0f); hero_queue_sequence(12, 19); goto finish;
    case 0x57:
        hero_005003D0.state_type = 2; (*(vu0_q *)&hero_005003D0.intended_vel = *(vu0_q *)&hero_005003D0.resolved_velocity); hero_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x15, 0, 10.0f); goto finish;
    case 0x58:
        hero_005003D0.state_type = 9; qzero(&hero_005003D0.intended_vel); hero_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(1, 0, 6.0f); goto finish;
    case 0x53:
        hero_005003D0.state_type = 2; hero_005003D0.camera_request = 0; hero_005003D0.fall_gravity = 0.0088f; hero_005003D0.fall_stickless_decel = 0.0028000001f;
        (*(vu0_q *)&hero_005003D0.intended_vel = *(vu0_q *)&hero_005003D0.resolved_velocity);
        if (!animate) goto finish;
        hero_anim_set(0x15, 0, 6.0f); goto finish;
    case 0x52:
        hero_005003D0.state_type = 1; hero_005003D0.camera_request = 0;
        hero_005003D0.speed = vec_length_xy((&hero_005003D0.resolved_velocity));
        if (hero_005003D0.speed > 0.10000001f) hero_005003D0.speed = 0.10000001f;
        hero_005003D0.run_turning = 0;
        if (!animate) goto finish;
        hero_anim_set(5, 0, 7.0f); goto finish;
    case 0x56:
        hero_005003D0.state_type = 20; (*(vu0_q *)&hero_005003D0.momentum = *(vu0_q *)&hero_005003D0.resolved_velocity); hero_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x14, 0, 10.0f); goto finish;
    case 0x55:
        hero_005003D0.state_type = 7; hero_005003D0.camera_request = 0;
        hero_scale_velocity(0.5f);
        (*(vu0_q *)&hero_005003D0.intended_vel = *(vu0_q *)&hero_005003D0.resolved_velocity); vec_clamp_length((f32 *)&hero_005003D0.intended_vel, 0.10000001f);
        damage_knock = damage_queue_get(hero_005003D0.body_moby, 1, 0);
        if (damage_knock) hero_damage((s32)(damage_knock->scale));
        else hero_damage(1);
        hero_005003D0.invulnerable_frames = 64;
        if (!animate) goto finish;
        hero_anim_set(0x13, 3, -3.0f);
        hero_005003D0.body_moby->anim_time = hero_anim_blend_curves[hero_005003D0.anim_blend_curve][hero_005003D0.anim_blend_step++];
        goto finish;
    case 0x3e:
        hero_005003D0.state_type = 15; hero_005003D0.camera_request = 0;
        if (!hero_005003D0.rail_off_frames) {
            if (hero_005003D0.pending_hit) { hero_damage((s32)(hero_005003D0.pending_hit->scale)); hero_005003D0.pending_hit = 0; }
            else hero_damage(1);
        }
        hero_play_sound(20, 0);
        if (hero_005003D0.health < 1) {
            knock_yaw = angle_add(fast_atan2(hero_005003D0.intended_vel.x, hero_005003D0.intended_vel.y), 3.1415927f);
            knock_yaw = angle_add(knock_yaw, rand_range_signed(0.5235988f, 0.61086524f));
            hero_005003D0.resolved_velocity.x = fast_cos(knock_yaw) * (hero_005003D0.grind_rail_speed * 0.7f);
            hero_005003D0.resolved_velocity.y = fast_sin(knock_yaw) * (hero_005003D0.grind_rail_speed * 0.7f); hero_005003D0.resolved_velocity.z = 0.09f;
            if (hero_005003D0.rail_off_frames > 12 && hero_005003D0.health < 2) hero_005003D0.health = 2;
            hero_005003D0.body_moby->hit = 255; hero_change_state(0x16, 1); hero_005003D0.unk_1F4 = 0x7d; hero_005003D0.no_grab_timer = 0x3a;
            return 0;
        }
        hero_005003D0.invulnerable_frames = 64; hero_005003D0.grind_recoil_speed = 0.050000004f;
        if (hero_005003D0.grind_base_speed > 0.050000004f) hero_005003D0.grind_base_speed = 0.050000004f;
        qzero(&hero_005003D0.intended_vel); *(u32 *)&hero_005003D0.grind_slope_term = 0; qzero(&hero_005003D0.vel);
        hero_005003D0.intended_vel.z = 0.22000001f; hero_005003D0.resolved_velocity.z = 0.22000001f;
        if (!animate) goto finish;
        hero_anim_set(0x10, 2, -3.0f); goto finish;
    case 0x1c:
        hero_005003D0.state_type = 9; hero_005003D0.no_firing = 1; hero_005003D0.camera_request = 0;
        hero_anim_set(hero_idle_sequence(0), 0, 8.0f); goto finish;
    case 0x1d:
        hero_005003D0.camera_request = 0x51; hero_005003D0.state_type = 0;
        if (hero_sequence_passthrough(hero_005003D0.body_moby->prev_seq) == hero_idle_sequence(0)) goto finish;
        hero_anim_set(hero_idle_sequence(0), 0, 4.0f); goto finish;
    case 0x1e:
        hero_005003D0.state_type = 9; hero_005003D0.camera_request = 0;
        hero_anim_set(hero_idle_sequence(0), 0, 8.0f); goto finish;
    case 0x74:
        hero_005003D0.state_type = 9; hero_005003D0.no_firing = 1; hero_005003D0.camera_request = 0;
        hero_fire_stop();
        if (!animate) goto finish;
        hero_anim_set(hero_idle_sequence(0), 0, 8.0f); goto finish;
    case 0x31:
        hero_005003D0.state_type = 9; hero_005003D0.camera_request = 0; hero_005003D0.item_select_blocked = 1;
        hero_005003D0.tilt_disabled = 1; hero_005003D0.no_firing = 1; clear_moby_transform_history((void *)&hero_005003D0.unk_1B74[364]);
        if (!animate) goto finish;
        hero_anim_set(hero_idle_sequence(0), 0, -1.0f); goto finish;
    case 0x7a:
        hero_005003D0.state_type = 9; hero_005003D0.camera_request = 0; hero_005003D0.item_select_blocked = 1; hero_005003D0.no_firing = 1; qzero(&hero_005003D0.intended_vel);
        if (!animate) goto finish;
        hero_anim_set(11, 0, -1.0f); goto finish;
    case 0x37:
        hero_005003D0.state_type = 9; hero_005003D0.item_select_blocked = 1; hero_005003D0.no_firing = 1;
        hero_anim_set(0x3f, 2, 7.0f);
        { u8 *a = hero_005003D0.item_slots[0].moby; if (moby_is_wrench(a)) moby_anim_blend(a, 11, 2, 11); }
        goto finish;
    case 0x64: case 0x65:
        hero_005003D0.state_type = 24; hero_005003D0.no_firing = 1;
        clear_moby_transform_history((void *)&hero_005003D0.unk_1B74[364]); hero_fire_stop();
        if (animate) hero_anim_set(hero_idle_sequence(0), 0, -1.0f);
        goto finish;
    default:
        goto finish;
    }
finish:
    if (wasGliding && !hero_005003D0.item_select_blocked) hero_005003D0.restore_item_0 = 1;
    if (wasFlag && !hero_005003D0.was_flag) hero_005003D0.restore_item_0 = 1;
    if (hero_005003D0.prev_state_type == 0x1A && hero_005003D0.state_type != hero_005003D0.prev_state_type && hero_005003D0.saved_item_1) hero_005003D0.restore_item_0 = 1;
    if (hero_005003D0.gravity_boots_on == 0 && hero_005003D0.item_slots[1].item == 0xD && hero_005003D0.saved_item_1) hero_005003D0.restore_item_1 = 1;
    if ((u32)(hero_005003D0.state_type - 13) > 2 && (hero_005003D0.state != 6 || hero_005003D0.prev_state != 0x24) &&
        hero_005003D0.item_slots[1].item == 0xE && hero_005003D0.saved_item_1) hero_005003D0.restore_item_1 = 1;
    if (hero_005003D0.state_type == 20) { hero_fire_stop(); hero_005003D0.no_firing = 1; }
    if ((!hero_hand_blocks_firing() || hero_005003D0.state_type == 18) &&
        (hero_005003D0.water_height < camera_transform_005003D0.z || hero_005003D0.state_type == 0)) camera_transform_005003D0.unk_450 = 0;
    if (hero_005003D0.state_type != hero_005003D0.prev_state_type) hero_sounds_stop();
    hero_005003D0.state_timer = 0;
    hero_005003D0.substate_frames = 0;
    if (hero_005003D0.state_type != hero_005003D0.prev_state_type) hero_005003D0.state_type_frames = 0;
    hero_005003D0.anim_frames_played = 0;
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

/*
 * From state types 0, 2 and 3, with the stick below 0.7 and the flag freshly set, stops firing and
 * changes the hero to state 0x22 (the glove throw). Returns 1 when it did.
 */
s32 hero_glove_throw_check(void) {
    struct Hero *ratchet = ((u8 *)&hero);
    s32 state_type = ratchet->state;

    if (state_type != 2 && state_type != 3 && state_type != 0) {
        return 0;
    }
    if (ratchet->firing == 0) {
        return 0;
    }
    if (*(s32 *)&ratchet->firing_count >= 5) {
        return 0;
    }
    if (ratchet->stick_mag < 0.7f) {
        if (ratchet->hold_type != 0) {
            return 0;
        }
        hero_fire_stop();
        ratchet->fire_layers_fade = 2;
        hero_change_state_00504E38(0x22, 1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00504EC0 */

/* localdecomp:start func_L01_00504F70 */
extern s32 underwater_loop_sound_on[];
extern void hero_change_state_00504E38(s32 a0, s32 a1);

/* When the hero is in the underwater state type (17) but more than 0.4 above the water surface,
   changes him to state 6 and returns 1. */
s32 hero_leave_water(void) {
    struct Hero *ratchet = ((u8 *)&hero);
    if (ratchet->state_type != 17) {
        return 0;
    }
    if (!(ratchet->water_height + 0.4f < ratchet->pos.z)) {
        return 0;
    }
    underwater_loop_sound_on[0] = 0;
    hero_change_state_00504E38(6, 1);
    return 1;
}
/* localdecomp:end func_L01_00504F70 */

/* localdecomp:start func_L01_00504FE0 */
extern s32 frame_counter; /* the frame counter */
extern f32 coll_hit_point_l01[]; /* the last probe's hit point */
extern void hero_vertical_probe_points(Vec4f *from, Vec4f *to, s32 a2, f32 length, f32 height);
extern s32 collision_hit_material(void);
extern s32 hero_play_sound(s32 a0, s32 a1);
extern s32 hero_change_state(s32, s32);

/* from rac2-decomp's func_L00_002C8E10 */
/*
 * Puts a hero in water into surface idle (54), or surfaces one rising under it; every 16 frames, a
 * hero over ground he can't stand on under the water sinks (51).
 */
s32 hero_enter_water(void) {
    s32 gets_in;
    f32 slack;
    Vec4f from;
    Vec4f to;
    f32 length;

    if (hero.state == 121 || hero.state == 108) {
        return 0;
    }
    gets_in = 0;
    if (hero.in_puddle != 0) {
        if (hero.state_type == 17) {
            /* under water: surfaces rising within 0.4 u of the top */
            if (hero.substate != 1 && hero.vel.z > 0.0f &&
                hero.water_height - 0.4f < hero.pos.z) {
                gets_in = 1;
            }
        } else if (hero.state_type != 18 && hero.state_type != 3) {
            /* 0.2 u of slack, or this frame's fall and 0.07 u */
            slack = 0.2f;
            if (slack < __builtin_fabsf(hero.intended_vel.z) + 0.07f) {
                slack = __builtin_fabsf(hero.intended_vel.z) + 0.07f;
            }
            /* falling with his feet about 0.45 u under in water over 0.8 u deep */
            if (__builtin_fabsf(hero.water_height - (hero.pos.z + 0.45f)) < slack &&
                (hero.state_type != 4 || hero.past_jump_apex != 0) &&
                hero.water_depth > 0.8f && hero.vel.z < 0.0f) {
                gets_in = 1;
            }
            /* or more than 0.8 u under */
            if (hero.pos.z < hero.water_height - 0.8f &&
                (hero.state_type != 4 || hero.past_jump_apex != 0)) {
                gets_in = 1;
            }
        }
    }
    /* a clamp whose result nothing reads (rac2's func_L00_002C8E10 has it too, with a call) */
    slack = 0.27f;
    if (slack < __builtin_fabsf(hero.intended_vel.z) + 0.07f) {
        slack = __builtin_fabsf(hero.intended_vel.z) + 0.07f;
    }
    /* a water jump back down, 0.7 u under */
    if (hero.state == 18 && hero.past_jump_apex != 0 &&
        hero.pos.z < hero.water_height - 0.7f) {
        gets_in = 1;
    }
    if (hero.state_type != 17 && hero.state_type != 18 &&
        hero.state_type != 7 && hero.state != 18 &&
        (frame_counter & 0xF) == 0) {
        length = 4.0f;
        if (frame_counter % 63 == 0) {
            length = 16.0f;
        }
        hero_vertical_probe_points(&from, &to, 0, length, 1.3f);
        if (coll_line(&from, &to, 2, (s32)hero.body_moby, 0) != 0 && collision_hit_material() == 0) {
            from.z = coll_hit_point_l01[2] - 0.01f;
            if (coll_line(&from, &to, 2, (s32)hero.body_moby, 0) == 0) {
                if (hero.state_type == 20 || hero.health == 0) {
                    hero_change_state_00504E38(108, 1);
                } else {
                    hero_change_state_00504E38(51, 1);
                }
                return 1;
            }
        }
    }
    if (gets_in != 0) {
        if (hero.state_type == 20 || hero.health == 0) {
            if (((s32 (*)(s32, s32))hero_change_state)(108, 3) != 0) {
                (*(HeroWaterEntryView *)&(*(struct Hero *)&hero)).drown_counter = 58;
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
extern f32 approach_float(f32 *value, f32 target, f32 step);

/*
 * Sets the hero's height on the surface: a tracked surface height (spring 0.0389, 0.432) less
 * 0.12, plus a bobbing offset with its own rate.
 */
void hero_surface_float(void) {
    if (hero.state_timer > 8 || (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero)).bob < 0.0f ||
        hero.prev_state_type == 17 || hero.prev_state_type2 == 17) {
        if (hero.state == 53) {
            /* the surface swim springs the bob to 0 */
            game_spring(&hero.surface_bob, 0.0f, &hero.swim_bob_rate,
                              0.0432000011f, 0.432000041f, 0.0300000012f);
            (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero)).bob_rate = 0.0f;
        } else {
            /* a damped spring: stiffness 0.0072, damping 0.054 */
            f32 rate = (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero)).bob_rate;
            f32 bob = (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero)).bob;
            rate -= bob * 0.00720000034f + rate * 0.0540000051f;
            (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero)).bob_rate = rate;
            if (fabs_asm(bob) < 0.00100000005f && rate < 9.99999975e-05f) {
                (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero)).bob_rate = 0.0f;
            }
        }
    }
    (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero)).bob += (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero)).bob_rate;
    if (hero.state == 53 && (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero)).bob > 0.0f) {
        if ((*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero)).bob_rate > 0.0f) {
            (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero)).bob_rate = 0.0f;
        }
        approach_float(&hero.surface_bob, 0.0f, 0.0140000004f); /* sinks 0.014 a tick */
    }
    if (hero.state != 0x81 && hero.state != 0x50) {
        game_spring(&hero.float_height, hero.water_height,
                          &hero.float_rate, 0.0388800018f, 0.432000041f, 0.0f);
    }
    /* the feet rest 0.12 u under the surface (0.05 as Clank) */
    if (hero.body_kind == 0) {
        hero.pos.z = (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero)).float_height + -0.119999997f + (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero)).bob;
    } else {
        hero.pos.z = (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero)).float_height + -0.0500000007f + (*(HeroSurfaceFloatView *)&(*(struct Hero *)&hero)).bob;
    }
}
/* localdecomp:end func_L01_00505380 */

/* localdecomp:start func_L01_005055A0 */
/*
 * `equipped_gun` is a two-word pair: [1] is read through the symbol+4 macro load (lui form). The
 * `hero_005055A0`.234 test's empty-looking else (k = 0, dead) is what keeps cse's path from
 * running past it into the switch, so the hero base is rebuilt before `old` as in retail.
 */
extern struct Hero hero_005055A0;
extern struct Pad *hero_pad_005055A0;
extern s32 equipped_gun[2];
extern s32 hero_attack_buffer_ticks;
__asm__(".extern D_L01_001DBCFC, 4");
extern u8 item_owned_1d[];
extern u8 hero_melee_attack_table_005055A0[];

s32 pad_button_for(s32 a0, s32 a1);
s32 moby_is_wrench(void *object);
void wrench_throw(void);
void whip_throw(void);
s32 hero_can_enable_item_30(void);


extern void hero_fire_anim(s32);

/*
 * Hero button checks for the aquatos levels (08, 27). Checks the attack button against the held
 * item and starts the matching attack state or throw: the wrench (9), the Plasma Whip (0x7F),
 * items 0xB and 0x1E. Returns 1 when the state timer dropped, which means a new state began.
 */
s32 hero_attack_start(void) {
    s32 sp0;
    s32 sp4;
    s32 item_in_hand;
    s32 attack_button;
    s32 old_state_timer;
    struct Moby *weapon_moby;
    struct HeroTransitionsAquatosRec *attack_data;
    struct HeroTransitionsAquatosRec *whip_attack_data;
    s32 whip_press_window;
    s32 whip_clamped_window;
    s32 press_window;
    s32 held_buttons;
    s32 clamped_window;
    s32 z;
    s32 z2;
    s32 k;
    f32 lim;

    if (hero_005055A0.no_firing != 0) {
        if (hero_005055A0.item_slots[0].item != 9) {
            return 0;
        }
        if (hero_005055A0.gravity_boots_on != 1) {
            return 0;
        }
    }
    if (hero_005055A0.body_kind != 0) {
        return 0;
    }
    if (hero_005055A0.item_slots[0].moby == 0) {
        return 0;
    }
    if (hero_005055A0.item_slots[0].thrown != 0) {
        return 0;
    }
    if (hero_005055A0.item_slots[0].state != 2) {
        return 0;
    }
    item_in_hand = hero_005055A0.item_slots[0].item;
    attack_button = hero_005055A0.item_slots[0].fire_button;
    if (camera_setting[0] != 0 && (attack_button & 0x20)) {
        attack_button |= 8;
    }
    if (hero_005055A0.giant_clank != 0) {
        if (attack_button & 0x80) {
            attack_button |= 0x20;
        }
    } else {
        k = 0;
    }
    old_state_timer = hero_005055A0.state_timer;
    switch (item_in_hand) {
    case 9:
        if (hero_005055A0.on_no_jump_ground != 0) {
            break;
        }
        if (hero_005055A0.land_lockout != 0) {
            break;
        }
        if ((u32)hero_005055A0.state_type < 2 || (hero_005055A0.state_type == 4 && hero_005055A0.landed_frames != 0)) {
            if (pad_pressed_within(attack_button, 8, (s32)&sp0, 0) == 0) {
                break;
            }
            weapon_moby = hero_005055A0.item_slots[0].moby;
            if (weapon_moby == 0) {
                break;
            }
            if (moby_is_wrench(weapon_moby) == 0) {
                break;
            }
            if (weapon_moby->state != 0) {
                break;
            }
            if ((held_buttons = hero_pad_005055A0->held, hero_005055A0.look_cam_mode == 0 ? held_buttons & pad_button_for(8, 0) : held_buttons & 0xA) == 0) {
                if ((hero_005055A0.state != 1 && hero_005055A0.state != 0x1D) || hero_005055A0.state_timer < 0x12) {
                    hero_change_state(0x13, 1);
                    break;
                }
            }
            if ((hero_005055A0.state != 1 && hero_005055A0.state != 0x1D) || hero_005055A0.state_timer < 0x12) {
                hero_change_state(0x15, 1);
                break;
            }
            wrench_throw();
            break;
        }
        if ((hero_005055A0.state == 7 || hero_005055A0.state == 9 || hero_005055A0.state == 0xF || hero_005055A0.state == 0xA
             || hero_005055A0.state == 0xD || hero_005055A0.state == 8 || hero_005055A0.state == 6
             || (hero_005055A0.state == 0xE && 32.0f < hero_005055A0.anim_frame)
             || (hero_005055A0.state == 0xB && ((hero_005055A0.flip_direction != 3 && 18.0f < hero_005055A0.anim_frame)
                                             || (*(s32 *)&hero_005055A0.flip_direction == 3 && 20.0f < hero_005055A0.anim_frame)))
             || hero_005055A0.state == 0x2C || hero_005055A0.state == 0x11)
            && hero_005055A0.state_timer >= 9) {
            k = 0xC;
            if (hero_005055A0.state == 0xB || hero_005055A0.state == 0xE) {
                k = 0xF;
            }
            if (pad_pressed_within(attack_button, k, 0, 0) == 0) {
                break;
            }
            if ((hero_005055A0.past_jump_apex == 0 ? 0.1f < hero_005055A0.ground_clearance : 0.57f < hero_005055A0.ground_clearance)
                || (hero_005055A0.state == 8 && 0.57f < hero_005055A0.ground_clearance)) {
                if (hero_005055A0.zipline_found == 0) {
                    hero_change_state(0x14, 1);
                }
            } else {
                hero_change_state(0x13, 1);
            }
            break;
        }
        if (hero_005055A0.state_type != 6) {
            break;
        }
        attack_data = (struct HeroTransitionsAquatosRec *)(hero_melee_attack_table_005055A0 + hero_005055A0.attack_record * 0x2C);
        if (hero_005055A0.state == 0x15 && hero_005055A0.state_timer >= 0x1A && hero_005055A0.item_slots[0].thrown == 0) {
            if (hero_005055A0.anim_changing != 0) {
                break;
            }
            if ((f32)(attack_data)->unk_10 <= hero_005055A0.anim_frame
                && (held_buttons = hero_pad_005055A0->held, hero_005055A0.look_cam_mode == 0 ? held_buttons & pad_button_for(8, 0) : held_buttons & 0xA)
                && pad_pressed_within(attack_button, 0xC, 0, 0) != 0) {
                hero_change_state(0x15, 1);
                break;
            }
        }
        if (hero_005055A0.anim_changing != 0) {
            break;
        }
        if ((z = hero_005055A0.item_slots[0].thrown) != 0) {
            break;
        }
        if (!((f32)(attack_data)->unk_10 <= hero_005055A0.anim_frame)) {
            break;
        }
        press_window = ((s32)hero_005055A0.anim_frame - attack_data->unk_0C) * 2;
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
        hero_change_state((held_buttons = hero_pad_005055A0->held, hero_005055A0.look_cam_mode == 0 ? held_buttons & pad_button_for(8, 0) : held_buttons & 0xA) ? 0x15 : 0x13, 1);
        break;
    case 0x7F:
        if (hero_005055A0.on_no_jump_ground != 0) {
            break;
        }
        if ((u32)hero_005055A0.state_type < 2 || (hero_005055A0.state_type == 4 && hero_005055A0.landed_frames != 0)) {
            if (pad_pressed_within(attack_button, 8, (s32)&sp4, 0) == 0) {
                break;
            }
            weapon_moby = hero_005055A0.item_slots[0].moby;
            if (weapon_moby == 0) {
                break;
            }
            if (moby_is_wrench(weapon_moby) == 0) {
                break;
            }
            if (weapon_moby->state != 0) {
                break;
            }
            if ((hero_pad_005055A0->held & pad_button_for(8, 0)) == 0) {
                if ((hero_005055A0.state != 1 && hero_005055A0.state != 0x1D) || hero_005055A0.state_timer < 0x12) {
                    hero_change_state(0x13, 1);
                    break;
                }
            }
            if ((hero_005055A0.state != 1 && hero_005055A0.state != 0x1D) || hero_005055A0.state_timer < 0x12) {
                hero_change_state(0x15, 1);
                break;
            }
            whip_throw();
            break;
        }
        if ((hero_005055A0.state == 7 || hero_005055A0.state == 9 || hero_005055A0.state == 8 || hero_005055A0.state == 6
             || (hero_005055A0.state == 0xE && 32.0f < hero_005055A0.anim_frame)
             || (hero_005055A0.state == 0xB && ((hero_005055A0.flip_direction != 3 && 18.0f < hero_005055A0.anim_frame)
                                             || (*(s32 *)&hero_005055A0.flip_direction == 3 && 20.0f < hero_005055A0.anim_frame)))
             || hero_005055A0.state == 0x2C || hero_005055A0.state == 0x11)
            && hero_005055A0.state_timer >= 9) {
            k = 0xC;
            if (hero_005055A0.state == 0xB || hero_005055A0.state == 0xE) {
                k = 0xF;
            }
            if (pad_pressed_within(attack_button, k, 0, 0) == 0) {
                break;
            }
            if ((hero_005055A0.past_jump_apex == 0 ? 0.1f < hero_005055A0.ground_clearance : 0.57f < hero_005055A0.ground_clearance)
                || (hero_005055A0.state == 8 && 0.57f < hero_005055A0.ground_clearance)) {
                if (hero_005055A0.zipline_found == 0) {
                    hero_change_state(0x14, 1);
                }
            } else {
                hero_change_state(0x13, 1);
            }
            break;
        }
        if (hero_005055A0.state_type != 6) {
            break;
        }
        whip_attack_data = (struct HeroTransitionsAquatosRec *)(hero_melee_attack_table_005055A0 + hero_005055A0.attack_record * 0x2C);
        if (hero_005055A0.state == 0x15 && hero_005055A0.state_timer >= 0x1A && hero_005055A0.item_slots[0].thrown == 0) {
            if (hero_005055A0.anim_changing != 0) {
                break;
            }
            if ((f32)(whip_attack_data)->unk_10 <= hero_005055A0.anim_frame
                && (hero_pad_005055A0->held & pad_button_for(8, 0))
                && pad_pressed_within(attack_button, 0xC, 0, 0) != 0) {
                hero_change_state(0x15, 1);
                break;
            }
        }
        if (hero_005055A0.anim_changing != 0) {
            break;
        }
        if ((z2 = hero_005055A0.item_slots[0].thrown) != 0) {
            break;
        }
        if (!((f32)(whip_attack_data)->unk_10 <= hero_005055A0.anim_frame)) {
            break;
        }
        whip_press_window = ((s32)hero_005055A0.anim_frame - whip_attack_data->unk_0C) * 2;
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
        if (hero_pad_005055A0->held & pad_button_for(8, 0)) {
            hero_change_state(0x15, 1);
        } else {
            hero_change_state(0x13, 1);
        }
        break;
    case 0xB: {
        s32 state_type;
        s32 press_frames;
        /* BUG: both branches do the same. */
        if (attack_button != 0) {
            press_frames = 0xE;
        } else {
            press_frames = 0xE;
        }
        if (hero_005055A0.state == 0x27 && (hero_005055A0.swing_target_in_sight != 0 || hero_005055A0.grapple_target_in_sight != 0)) {
            if (pad_pressed_within(attack_button, press_frames, 0, 0) != 0 || ((hero_pad_005055A0->held & attack_button) && hero_005055A0.item_slots[0].ticks >= 0xD)) {
                hero_change_state(0x28, 1);
                break;
            }
        }
        state_type = hero_005055A0.state_type;
        if ((u32)state_type < 2 || state_type == 0xC || state_type == 4 || state_type == 2 || state_type == 0x1E || state_type == 5
            || (hero_005055A0.state == 0x28 && hero_005055A0.state_timer >= 5) || hero_005055A0.state == 0x1D) {
            if (pad_pressed_within(attack_button, press_frames, 0, 0) == 0 && ((hero_pad_005055A0->pressed & attack_button) == 0 || hero_005055A0.item_slots[0].ticks < 0xD)) {
                break;
            }
            if (hero_005055A0.swing_target_in_sight != 0) {
                if (hero_005055A0.grapple_target_in_sight != 0) {
                    if (hero_005055A0.swing_target_dist < hero_005055A0.grapple_target_dist) {
                        hero_005055A0.grapple_target_in_sight = 0;
                    } else {
                        hero_005055A0.swing_target_in_sight = 0;
                    }
                }
                if (hero_005055A0.swing_target_in_sight != 0 && hero_005055A0.grapple_lockout_timer == 0 && hero_005055A0.state != 0x2B) {
                    hero_change_state(0x2B, 1);
                    break;
                }
            }
            if (hero_005055A0.grapple_target_in_sight != 0 && hero_005055A0.grapple_lockout_timer == 0) {
                hero_change_state(0x23, 1);
                break;
            }
            if (hero_005055A0.unk_A94 != 0) {
                hero_change_state(0x8F, 1);
                break;
            }
            if (hero_005055A0.unk_AC4 != 0) {
                hero_005055A0.unk_ACC = 1;
                hero_fire_anim(0x12);
            }
        }
        break;
    }
    case 0x1E:
        if (hero_005055A0.body_kind != 0) {
            break;
        }
        if (hero_can_enable_item_30() == 0) {
            break;
        }
        if (pad_pressed_within(attack_button, 6, 0, 0) == 0) {
            break;
        }
        if (equipped_gun[0] != 0x1E) {
            break;
        }
        if (hero_005055A0.item_slots[0].moby->oclass != 0x1D7E) {
            break;
        }
        if (hero_005055A0.guise_timer != 0) {
            break;
        }
        hero_005055A0.unk_2888 = 1;
        hero_005055A0.guise_timer = 0x12;
        hero_005055A0.scale_step = 1;
        break;
    }
    if (hero_005055A0.state_timer == old_state_timer && item_owned_1d[0] != 0 && equipped_gun[1] == 0x1D
        && hero_005055A0.state != 0x1D && hero_005055A0.state != 1
        && (*(unsigned long *)&hero_005055A0.unk_210 & 0xFFFFFFFF00000000UL) == 0) {
        timer_tick(&hero_attack_buffer_ticks);
        if (hero_attack_buffer_ticks != 0) {
            if ((u32)hero_005055A0.state_type < 2 || hero_005055A0.state_type == 0xC
                || ((hero_005055A0.state_type == 2 || hero_005055A0.state_type == 4) && hero_005055A0.ground_frames != 0)) {
                if ((hero_pad_005055A0->held & pad_button_for(8, 0)) && (hero_pad_005055A0->pressed & pad_button_for(8, 0))) {
                    hero_change_state(0x80, 1);
                }
            }
        }
        if (hero_pad_005055A0->pressed & pad_button_for(8, 0)) {
            hero_attack_buffer_ticks = 0xC;
        }
    }
    return hero_005055A0.state_timer < old_state_timer;
}
/* localdecomp:end func_L01_005055A0 */

/* localdecomp:start func_L01_00506298 */


extern s32 pad_button_for(s32, s32);
extern s32 hero_flip_window(void);
extern s32 pad_pressed_together(s32, s32, s32, s32, s32);
extern struct Pad *hero_pad;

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
    if ((hero_pad->held & pad_button_for(8, 0)) && flip_window > 0
        && pad_pressed_together(pad_button_for(64, 0), 0x1F000, press_frames + flip_window, flip_window, 0) != 0) {
        hero_change_state_00504E38(11, 1);
        return 1;
    }
    if ((hero.lockon_strafing != 0 || (hero.look_cam_mode == 1 && ((s32 (*)(s32, s32, void *, s32))pad_pressed_within)(40, 2, 0, 0) != 0))
        && hero.stick_mag > 0.9f && hero_strafe_side() != 2) {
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
