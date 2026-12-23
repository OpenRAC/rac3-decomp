#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/ring_game_update.h"
#include "vu0.h"

/* localdecomp:start func_L03_003AAD60 */
typedef struct RingGameRound {
    f32 speed;
    s32 seed_offset;
    s32 interval_now;
    f32 speed_now;
    s32 interval;
    u8 pickup_percent;
    u8 hazard_percent;
    u8 blocker_percent;
    u8 ramp_mode;
    u8 max_per_wave;
    u8 min_per_wave;
    u8 hits_needed;
    u8 pad1B;
    s32 ramp_period;
} RingGameRound;


typedef struct RingGameMoby {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 x20;
    u8 pad21[0x30 - 0x21];
    u8 x30;
    u8 x31;
    u8 pad32[0x34 - 0x32];
    u16 x34;
    u8 pad36[0x68 - 0x36];
    void *x68;
    u8 pad6C[0x78 - 0x6C];
    s32 x78;
    u8 pad7C[0x96 - 0x7C];
    u16 x96;
    u8 pad98[0xAA - 0x98];
    s16 xAA;
    u8 padAC[0xB2 - 0xAC];
    u16 xB2;
    u8 padB4[0xC0 - 0xB4];
    u8 xC0[0x30];
    u8 padF0[0xF8 - 0xF0];
    f32 xF8;
} RingGameMoby;

typedef struct W_003AAD60 {
    s32 x0;
    s32 x4;
    s32 x8;
} W_003AAD60;

typedef struct RingGameHeroView {
    u8 pad0[0x40];
    u8 x40[0x40];
    vu0_v4 pos;
    u8 pad90[0x98 - 0x90];
    u8 x98[0x100 - 0x98];
    vu0_v4 x100;
    u8 pad110[0x222 - 0x110];
    u16 x222;
    u8 pad224[0x238 - 0x224];
    s32 x238;
    u8 pad23C[0xC08 - 0x23C];
    s32 xC08;
    u8 padC0C[0x1228 - 0xC0C];
    s32 x1228;
    u8 pad122C[0x25C0 - 0x122C];
    u8 *x25C0;
    s32 x25C4;
    u8 pad25C8[0x25F8 - 0x25C8];
    s32 x25F8;
} RingGameHeroView;

typedef struct G_003AAD60 {
    u8 pad0[0x14];
    u8 x14;
} G_003AAD60;

typedef struct T_003AAD60 {
    u8 pad0[0x10];
    s32 x10;
    u8 pad14[0xF0 - 0x14];
} T_003AAD60;

typedef struct C_003AAD60 {
    u8 pad0[0x3C];
    s16 x3C;
    u8 pad3E[0x48 - 0x3E];
    s16 x48;
    u8 pad4A[0x76 - 0x4A];
    u16 x76;
    u8 pad78[0x9E - 0x78];
    u16 x9E;
} C_003AAD60;

typedef struct K_003AAD60 {
    u8 pad0[0xE04];
    u16 xE04;
    u8 padE06[0x10608 - 0xE06];
    u16 x10608;
} K_003AAD60;

typedef struct E_003AAD60 {
    s32 x0;
    u8 pad4[0x24 - 0x4];
    s32 x24;
} E_003AAD60;

typedef struct RingGameVars {
    RingGameMoby *ring;
    s32 aim_joint;
    u8 pad8[0x14 - 0x8];
    f32 dim;
    s32 sound_slot;
    RingGameMoby *pointer;
    u8 pad20[4];
    s32 seed;
    s32 round_count;
    s32 round_index;
    RingGameMoby *cover;
    RingGameMoby *tuning_panel;
    RingGameMoby *next_ring;
    RingGameMoby *next_pointer;
    RingGameMoby *next_cover;
    s32 x44;
    s32 x48;
    s32 x4C;
    s32 hits;
    s32 round_frames;
    f32 x58;
    f32 x5C;
    u8 x60;
    u8 x61;
    u8 x62;
    u8 pad63;
    s32 x64;
    s32 x68;
    u8 pad6C[0x70 - 0x6C];
    u8 x70[0xD0 - 0x70];
    f32 xD0;
    u8 padD4[0x1F0 - 0xD4];
    RingGameRound rec[4];
    u8 pad270[0x830 - 0x270];
    s32 help_wait_frames;
    s32 assist_percent;
    s32 assist_on;
    u8 pad83C[4];
    s32 x840;
    s32 x844;
    s32 x848;
} RingGameVars;

typedef struct { u8 pad[0x464]; u8 spent[1]; } S_003AAD60;
extern S_003AAD60 D_L03_00235A00;
extern u8 moby_kill_counts[];
extern s32 level_current;
extern u8 *hero_pad;
extern RingGameHeroView hero;
extern G_003AAD60 item_weapon_rows;
extern u8 D_00142CB4[];
extern u16 D_00143954[];
extern u8 sound_slots_base[];
extern C_003AAD60 sound_stream_state;
extern K_003AAD60 help_slots;
extern T_003AAD60 weapon_table_l03[];
extern E_003AAD60 help_state;
extern f32 coll_hit_point_starship_phoenix[];
extern f32 D_L03_001E28E4[];
extern u8 game_camera_position[];
extern u8 ring_game_label_seed[];
extern u8 ring_game_label_round_count[];
extern u8 ring_game_label_round_heading[];
extern u8 ring_game_label_speed[];
extern u8 ring_game_label_seed_offset[];
extern u8 ring_game_label_interval[];
extern u8 ring_game_label_pickup_percent[];
extern u8 ring_game_label_hazard_percent[];
extern u8 ring_game_label_blocker_percent[];
extern u8 ring_game_label_ramp_mode[];
extern u8 ring_game_label_max_per_wave[];
extern u8 ring_game_label_min_per_wave[];
extern u8 ring_game_label_hits_needed[];
extern u8 ring_game_label_ramp_period[];
__asm__(".extern D_L03_001DE5C0, 4");
extern s32 ring_game_blocker_shot_count;
__asm__(".extern D_L03_001DE5C4, 4");
extern s32 ring_game_pickup_shot_count;
__asm__(".extern D_L03_001DE5D4, 4");
extern s32 ring_game_spawn_distance;
__asm__(".extern D_L03_001DE5DC, 4");
extern f32 ring_game_ring_speed;
__asm__(".extern D_L03_001DE600, 4");
extern f32 ring_game_dim_rate;
__asm__(".extern D_L03_001DE610, 8");
extern vu0_v4 ring_game_hero_offset __attribute__((section(".sdata")));
__asm__(".extern D_L03_001DE620, 8");
extern vu0_v4 ring_game_camera_offset __attribute__((section(".sdata")));
extern f32 screen_dim_level_l03[1];
extern f32 phoenix_saved_fog_near_intensity;
extern f32 phoenix_saved_fog_far_intensity;
extern u8 phoenix_saved_fog_red;
extern u8 phoenix_saved_fog_green;
extern u8 phoenix_saved_fog_blue;
extern s32 level_frame_count;

extern void ring_game_draw_prompt(void);
extern void ring_game_draw_beams(void);
extern void ring_game_draw_fail_tint(void);

extern void snd_queue_command_16(s32);
extern void snd_queue_command_17(s32);
extern void rand_seed_set(s32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);
extern f32 vec_distance(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_between(f32, f32);
extern void gadget_prefetch(s32);
extern s32 gadget_is_ready(s32);
extern s32 game_mode_push(s32, s32, void *, s32, s32);
extern void game_mode_pop(s32, s32);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_remove(void *);
extern void moby_point_position(void *, s32, void *);
extern f32 approach_float(f32 *, f32, f32);
extern void vec_clamp_length(void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_end_current(s32, s32);
extern void split_screen_setup_view0(void *);
extern void draw_callback2_add(void *, void *);
extern void draw_callback3_add(void *, void *);
extern s32 help_show(s32, s32);
extern void help_reset(void);
extern void moby_set_state(u8 *, s32, s32);
extern void StepAngleTowardTarget(void *, void *, f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern void moby_set_triggered(void *, s32);
extern void music_request_track(s32, s32);
extern void pad_history_clear(void *);
extern s32 hud_bolts_dismiss(void);
extern void hud_bolts_resume(void);
extern s32 hud_health_dismiss(void);
extern s32 hud_health_resume(void);
extern s32 hud_weapon_dismiss(void);
extern void hud_weapon_resume(void);
extern void hero_change_state(s32, s32);
extern void hero_change_to_idle(s32);
extern void hero_anim_set(s32, s32, f32);
extern void hero_move_to(void *, s32, f32);
extern s32 hero_move_to_status(void);
extern u8 *tweak_menu_create(void *);
extern void MuseumTweakMenuAddItem(void *, void *, void *, s32, s32, s32);
extern u8 *ring_game_spawn_ring(u8 *, f32);
extern u8 *ring_game_spawn_pointer(u8 *, void *, s32);
extern u8 *ring_game_spawn_cover(u8 *, u8 *);
extern void ring_game_handle_input(u8 *);
extern s32 ring_game_step_turn_003AAD60(u8 *);
extern void ring_game_update_mobys(void);
extern void ring_game_remove_mobys(s32);
extern void ring_game_tint_round(void *, s32);
extern s32 ring_game_spawn_wave(u8 *, s32, s32, s32, s32);
extern void ring_game_signal_won(u8 *);
extern void ring_game_reset_aim(u8 *);
extern void ring_game_restart_round(u8 *);
extern void ring_game_reset(void *);
extern void ring_game_freeze_projectiles(void);
extern void ring_game_pause(u8 *);
extern void ring_game_resume(u8 *);
extern void ring_game_pulse_ring(u8 *, s32, s32);
extern void ring_game_hud_create(u8 *);
extern void ring_game_hud_show(s32);
extern void ring_game_hud_show_fail_prompt(s32);
extern void ring_game_hud_swap_prompt(s32);
extern void ring_game_update_hit_text(u8 *);
extern void ring_game_update_round_text(void *);
extern void ring_game_draw_hits_gauge(u8 *);
extern void ring_game_init_beams(u8 *);
extern void ring_game_init_beam_params(u8 *);
extern s32 PulseColor(s32, s32, f32);

/* Update of the controller of the ring minigame: waits for the hero, runs the intro, plays each
   round (spawning hazards and pickups around the ring), and handles round changes, pausing,
   winning, failing and teardown. */
void ring_game_update(RingGameMoby *moby) {
    RingGameVars *vars = moby->x68;
    vu0_v4 b;
    vu0_v4 a;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 e;
    RingGameRound *round;
    s32 i;
    s32 k;

    switch (moby->x20) {
    case 0: {
        s32 id; s32 bits;
        vars->x48 = 0;
        ring_game_reset(moby);
        id = moby->xB2;
        if (D_L03_00235A00.spent[(s16)id] != 0
            || (bits = moby_kill_counts[((s16)id >> 1) + (level_current << 10)],
                (id & 1) ? (bits >> 4) & 7 : bits & 7)) {
            ring_game_signal_won((u8 *)moby);
        }
        ring_game_init_beam_params((u8 *)moby);
        *(vu0_q *)&a = *(vu0_q *)&b = *(vu0_q *)&moby->pos;
        a.z += 1.0f;
        b.z -= 1.0f;
        if (coll_line(&a, &b, 2, moby, 0) != 0) {
            moby->pos.z = coll_hit_point_starship_phoenix[2];
        }
        vars->round_index = 0;
        vars->sound_slot = -1;
        if (vars->seed == -1) {
            vars->seed = rand_below(1000);
        }
        vars->assist_percent = 0;
        moby_set_state((u8 *)moby, 1, -1);
        break;
    }
    case 1: {
        s32 bits; T_003AAD60 *tab;
        if (vec_distance_xy(&hero.pos, &moby->pos) <= 2.5f
            && angle_between(moby->xF8, fast_atan2(hero.pos.x - moby->pos.x, hero.pos.y - moby->pos.y)) < 1.5707964f
            && D_00142CB4[0] != 0) {
            if (!(D_L03_00235A00.spent[(s16)moby->xB2] != 0
                  || (bits = moby_kill_counts[((s16)moby->xB2 >> 1) + (level_current << 10)],
                      (moby->xB2 & 1) ? (bits >> 4) & 7 : bits & 7))
                || ((D_L03_00235A00.spent[(s16)moby->xB2] != 0
                     || (bits = moby_kill_counts[((s16)moby->xB2 >> 1) + (level_current << 10)],
                         (moby->xB2 & 1) ? (bits >> 4) & 7 : bits & 7))
                    && (*(s32 *)(hero_pad + 0x1A0) & 8))
                || (level_current == 0x18 && vars->x68 == 1)) {
                message_slot_show(0, 0xD, 0x87A, 1, 0, 0, 0);
                if (level_current == 0x18 && vars->x64 == 1) {
                    draw_callback3_add(ring_game_draw_prompt, moby);
                }
                tab = weapon_table_l03;
                if (gadget_is_ready(tab[item_weapon_rows.x14].x10) == 0) {
                    gadget_prefetch(tab[item_weapon_rows.x14].x10);
                    hud_weapon_dismiss();
                    break;
                }
                if (*(s32 *)(hero_pad + 0x1A4) & 0x10) {
                    if (level_current == 0x18 || (*(s32 *)(hero_pad + 0x1A0) & 8)) {
                        vars->assist_on = 0;
                    } else {
                        vars->assist_on = 1;
                    }
                    vars->x4C = hero.x1228;
                    hero.x25F8 = 0x14;
                    hud_weapon_dismiss();
                    hero.x238 = 0x25;
                    moby_set_state((u8 *)moby, 0xD, -1);
                    break;
                }
                if (level_current == 0x18) {
                    if (*(s32 *)(hero_pad + 0x1A0) & 1) {
                        if (*(s32 *)(hero_pad + 0x1A0) & 2) {
                            if (vars->x64 == 1) {
                                moby_set_state((u8 *)moby, 0xA, -1);
                            }
                        }
                    }
                }
            }
        }
        break;
    }
    /* Playing a round. */
    case 4: {
        s32 n;
        round = &vars->rec[vars->round_index];
        if (moby_state_entered(moby)) {
            round->interval_now = round->interval;
            round->speed_now = round->speed;
        }
        if (*(s32 *)(hero_pad + 0x1A4) & 0x800) {
            ring_game_pause((u8 *)moby);
            break;
        }
        n = vars->seed + vars->round_index + vars->round_frames * vars->seed;
        if (round->seed_offset != -1) {
            n += round->seed_offset;
        }
        rand_seed_set(n);
        vars->ring->x34 &= 0xFF7F;
        if (*(s32 *)(hero_pad + 0x1A4) & 0x10) {
            moby_set_state((u8 *)moby, 9, -1);
            break;
        }
        switch (round->ramp_mode) {
        case 1:
            if (vars->round_frames % round->interval == 1) {
                s32 cnt = vars->round_frames / round->ramp_period;
                if (round->max_per_wave < cnt) {
                    cnt = round->max_per_wave;
                } else if (cnt < round->min_per_wave) {
                    cnt = round->min_per_wave;
                }
                ring_game_spawn_wave((u8 *)moby, rand_int(cnt - 1, cnt), round->pickup_percent, round->hazard_percent, round->blocker_percent);
            }
            break;
        case 0:
        default:
            if (vars->round_frames % round->interval_now == 1) {
                ring_game_spawn_wave((u8 *)moby, rand_int(round->min_per_wave, round->max_per_wave), round->pickup_percent, round->hazard_percent, round->blocker_percent);
            }
            if (vars->round_frames % round->ramp_period == 1) {
                round->interval_now -= 20;
                if (round->interval_now < 60) {
                    round->interval_now = 60;
                }
            }
            break;
        }
        if (((W_003AAD60 *)vars->ring->x68)->x8 == 4 || ring_game_step_turn_003AAD60((u8 *)moby)) {
            ring_game_handle_input((u8 *)moby);
        }
        ring_game_tint_round(vars->pointer, vars->round_index);
        ring_game_update_mobys();
        ring_game_pulse_ring((u8 *)moby, 0x604040, 0x403030);
        vars->round_frames++;
        ring_game_draw_hits_gauge((u8 *)moby);
        if (vars->hits >= round->hits_needed) {
            moby_set_state((u8 *)moby, 5, -1);
        }
        break;
    }
    case 16: {
        if (moby_state_entered(moby)) {
            ring_game_hud_show(0);
            vars->next_ring = (RingGameMoby *)ring_game_spawn_ring((u8 *)moby, ring_game_spawn_distance * 2);
            vars->next_cover = (RingGameMoby *)ring_game_spawn_cover((u8 *)moby, (u8 *)vars->next_ring);
            vars->next_pointer = (RingGameMoby *)ring_game_spawn_pointer((u8 *)moby, vars->next_ring, vars->aim_joint);
            vars->x44 = 0x55200000;
            vars->aim_joint = 0x20;
            ring_game_remove_mobys(0);
        }
        moby_point_position(vars->next_ring, 0x42, &a);
        *(vu0_q *)&b = *(vu0_q *)game_camera_position;
        vec_set_length(&c, vars->next_ring->xC0, ring_game_spawn_distance);
        vec_add_ab(&b, &c, &b);
        if (vec_distance(&a, &b) <= 0.5f) {
            moby_remove(vars->ring);
            moby_remove(vars->cover);
            moby_remove(vars->pointer);
            vars->ring = vars->next_ring;
            vars->cover = vars->next_cover;
            vars->pointer = vars->next_pointer;
            vars->next_ring = 0;
            vars->next_cover = 0;
            vars->next_pointer = 0;
            vars->round_frames = 0;
            vars->hits = 0;
            ring_game_update_hit_text((u8 *)moby);
            ring_game_hud_show(1);
            moby_set_state((u8 *)moby, 4, -1);
            break;
        }
        vec_sub_ab(&d, &b, &a);
        vec_set_length(&d, &d, ring_game_ring_speed * (1.0f / 60.0f * 1.2f));
        vec_set_length(&e, &d, (ring_game_ring_speed + 2.0f) * (1.0f / 60.0f * 1.2f));
        vec_add_ab(&vars->ring->pos, &vars->ring->pos, &e);
        vec_add_ab(&vars->next_ring->pos, &vars->next_ring->pos, &d);
        vec_add_ab(&vars->cover->pos, &vars->cover->pos, &e);
        vec_add_ab(&vars->next_cover->pos, &vars->next_cover->pos, &d);
        vec_add_ab(&vars->pointer->pos, &vars->pointer->pos, &e);
        vec_add_ab(&vars->next_pointer->pos, &vars->next_pointer->pos, &d);
        ring_game_tint_round(vars->pointer, vars->round_index - 1);
        ring_game_tint_round(vars->next_pointer, vars->round_index);
        ring_game_update_mobys();
        break;
    }
    case 5: {
        s32 id;
        if (moby_state_entered(moby)) {
            moby_play_sound(8, 0, moby);
            moby_set_triggered(vars->cover, 1);
            ring_game_freeze_projectiles();
            vars->round_index++;
            ring_game_update_round_text(moby);
            if (vars->round_index >= vars->round_count) {
                id = moby->xB2;
                if (id & 1) {
                    if (((moby_kill_counts[((s16)id >> 1) + (level_current << 10)] >> 4) & 7) != 7)
                        moby_kill_counts[((s16)id >> 1) + (level_current << 10)] += 0x10;
                } else {
                    if ((moby_kill_counts[((s16)id >> 1) + (level_current << 10)] & 7) != 7)
                        moby_kill_counts[((s16)id >> 1) + (level_current << 10)] += 1;
                }
                ring_game_signal_won((u8 *)moby);
                moby_set_state((u8 *)moby, 6, -1);
            } else {
                if (vars->assist_on == 1) {
                    vars->assist_percent = 0;
                }
                moby_set_state((u8 *)moby, 0x10, -1);
            }
            return;
        }
        if (*(s32 *)(hero_pad + 0x1A4) & 0x10) {
            moby_set_state((u8 *)moby, 9, -1);
            break;
        }
        ring_game_tint_round(vars->pointer, vars->round_index);
        ring_game_update_mobys();
        ring_game_pulse_ring((u8 *)moby, 0x406040, 0x304030);
        break;
    }
    case 6: {
        if (moby_state_entered(moby)) {
            ring_game_hud_show(0);
            ring_game_remove_mobys(0);
        }
        moby_point_position(vars->ring, 0x40, &a);
        *(vu0_q *)&b = *(vu0_q *)game_camera_position;
        if (vec_distance(&a, &b) <= 0.5f) {
            moby_set_state((u8 *)moby, 9, -1);
        } else {
            vec_sub_ab(&c, &b, &a);
            vec_set_length(&c, &c, (ring_game_ring_speed + ring_game_ring_speed) * (1.0f / 60.0f * 1.2f));
            vec_add_ab(&vars->ring->pos, &vars->ring->pos, &c);
            vec_add_ab(&vars->cover->pos, &vars->cover->pos, &c);
            vec_add_ab(&vars->pointer->pos, &vars->pointer->pos, &c);
            ring_game_update_mobys();
        }
        ring_game_pulse_ring((u8 *)moby, 0x406040, 0x304030);
        break;
    }
    case 19: {
        if (moby_state_entered(moby)) {
            ring_game_init_beams((u8 *)moby);
        }
        moby_point_position(vars->ring, 0x41, &b);
        draw_callback2_add(ring_game_draw_beams, moby);
        break;
    }
    case 7: {
        if (moby_state_entered(moby)) {
            moby_play_sound(9, 0, moby);
            ring_game_hud_show_fail_prompt(1);
            if (vars->assist_on == 1) {
                vars->assist_percent += 10;
                if (vars->assist_percent > 50) {
                    vars->assist_percent = 50;
                } else if (vars->assist_percent < 0) {
                    vars->assist_percent = 0;
                }
            }
            if (level_current == 3) {
                if (ring_game_pickup_shot_count >= 3) {
                    help_show(0x10A9, 0xE6);
                    screen_dim_level_l03[0] = 0.5f;
                    ring_game_hud_swap_prompt(1);
                    ring_game_pickup_shot_count = 0;
                } else if (ring_game_blocker_shot_count >= 3) {
                    help_show(0x10A8, 0xE5);
                    screen_dim_level_l03[0] = 0.5f;
                    ring_game_hud_swap_prompt(1);
                    ring_game_blocker_shot_count = 0;
                }
            }
        }
        if (*(s32 *)(hero_pad + 0x1A4) & 0x10) {
            help_reset();
            moby_set_state((u8 *)moby, 9, -1);
            break;
        }
        if (*(s32 *)(hero_pad + 0x1A4) & 0x40) {
            W_003AAD60 *w;
            help_reset();
            ring_game_hud_swap_prompt(0);
            screen_dim_level_l03[0] = 0.0f;
            ring_game_remove_mobys(0);
            ring_game_reset_aim((u8 *)moby);
            w = vars->ring->x68;
            w->x8 = rand_below(2);
            pad_history_clear(hero_pad);
            ring_game_hud_show_fail_prompt(0);
            moby_set_state((u8 *)moby, 8, -1);
            break;
        }
        ring_game_tint_round(vars->pointer, vars->round_index);
        ring_game_update_mobys();
        draw_callback2_add(ring_game_draw_fail_tint, moby);
        ring_game_pulse_ring((u8 *)moby, 0x202060, 0x202040);
        break;
    }
    case 8: {
        if (ring_game_step_turn_003AAD60((u8 *)moby)) {
            approach_float(&vars->dim, 1.0f, ring_game_dim_rate * (1.0f / 60.0f * 1.2f));
            screen_dim_level_l03[0] = vars->dim;
            if (1.0f <= vars->dim) {
                ring_game_restart_round((u8 *)moby);
                moby_set_state((u8 *)moby, 3, -1);
            }
        }
        ring_game_tint_round(vars->pointer, vars->round_index);
        ring_game_update_mobys();
        ring_game_pulse_ring((u8 *)moby, 0x604040, 0x403030);
        break;
    }
    case 9: {
        s32 t;
        ring_game_reset(moby);
        moby->x30 = 0x40;
        phoenix_saved_fog_near_intensity = vars->x58;
        phoenix_saved_fog_far_intensity = vars->x5C;
        phoenix_saved_fog_red = vars->x60;
        phoenix_saved_fog_green = vars->x61;
        phoenix_saved_fog_blue = vars->x62;
        vars->round_index = 0;
        ring_game_update_round_text(moby);
        ring_game_remove_mobys(1);
        hero_change_to_idle(0);
        moby_point_position(moby, 0, &hero.pos);
        if (vars->sound_slot >= 0x34) {
            vars->sound_slot = -1;
        }
        t = vars->sound_slot;
        if (t != -1) {
            u8 *s = sound_slots_base + t * 0x80;
            if (*(RingGameMoby **)(s + 0xDC) == moby && s[0xD0] != 0) {
                sound_stop(t);
            }
        }
        vars->sound_slot = -1;
        moby_remove(vars->ring);
        moby_remove(vars->pointer);
        moby_remove(vars->cover);
        ring_game_pickup_shot_count = 0;
        hero.x25F8 = vars->x4C;
        ring_game_blocker_shot_count = 0;
        split_screen_setup_view0(moby);
        music_request_track(vars->x848, vars->x844);
        snd_queue_command_17(0x4D);
        moby_set_state((u8 *)moby, 0xB, -1);
        break;
    }
    case 11: {
        game_mode_pop(0, 0);
        hud_health_resume();
        hud_weapon_resume();
        hud_bolts_resume();
        moby_set_state((u8 *)moby, 1, -1);
        break;
    }
    case 13: {
        s32 r;
        hero.x238 = 0x25;
        if (moby_state_entered(moby)) {
            vec_rotate_by_matrix(&b, &ring_game_hero_offset, moby->xC0);
            vec_add_ab(&b, &b, &moby->pos);
            hero_move_to(&b, 0, angle_add(moby->xF8, 3.1415927f));
        }
        r = hero_move_to_status();
        if (r == 2 && hero.x25C0[0x42] == hero.x25C0[0x43]) {
            T_003AAD60 *tab = weapon_table_l03;

            if (gadget_is_ready(tab[item_weapon_rows.x14].x10) == 0) {
                gadget_prefetch(tab[item_weapon_rows.x14].x10);
            }
            hero.x25F8 = 0x14;
            hud_weapon_dismiss();
            moby_set_state((u8 *)moby, 0xE, -1);
            break;
        }
        if (moby->x96++ >= 0xFB) {
            hero_change_to_idle(0);
            hero.x25F8 = vars->x4C;
            moby_set_state((u8 *)moby, 1, -1);
            break;
        }
        if (r == 0) {
            hero.x25F8 = vars->x4C;
            moby_set_state((u8 *)moby, 1, -1);
        }
        break;
    }
    case 14: {
        hero.x238 = 0x25;
        if (moby_state_entered(moby)) {
            hud_bolts_dismiss();
            hud_weapon_dismiss();
            hud_health_dismiss();
            hero_change_state(0x74, 1);
            hero_anim_set(0x4B, 0, 0.0f);
            vec_sub_ab(&b, game_camera_position, &hero.pos);
            vec_rotate_by_matrix(&b, &b, hero.x40);
            camera_scripted_set(0, game_camera_position, game_camera_position, 3, 100, 0);
            moby_play_sound(0xC, 0, moby);
            vars->dim = 0.0f;
        }
        vec_rotate_by_matrix(&b, &ring_game_hero_offset, moby->xC0);
        vec_add_ab(&b, &b, &moby->pos);
        vec_sub_ab(&hero.x100, &b, &hero.pos);
        hero.x100.z = 0.0f;
        vec_clamp_length(&hero.x100, 0.0125f * 1.2f);
        StepAngleTowardTarget(hero.x98, 0, angle_add(moby->xF8, 3.1415927f), 0.020943953f);
        hero.x222 = 3;
        if (hero.xC08 & 2) {
            hero_anim_set(0x4C, 0, 6.0f);
        }
        if (hero.x25C4 != 0x74) {
            camera_end_current(0, 3);
            hero.x25F8 = vars->x4C;
            moby_set_state((u8 *)moby, 1, -1);
        }
        vec_rotate_by_matrix(&a, &ring_game_camera_offset, &hero);
        vec_add_ab(&a, &a, &hero.pos);
        qzero(&c);
        moby_point_position(moby, 1, &d);
        c.z = fast_atan2(d.x - a.x, d.y - a.y);
        c.y = -fast_atan2(vec_distance_xy(&a, &d), d.z - a.z);
        camera_scripted_set_position(0, &a);
        camera_scripted_set_angles(0, &c);
        if (moby->x96++ >= 0x33) {
            moby_set_state((u8 *)moby, 0xF, -1);
        }
        break;
    }
    case 15: {
        hero.x238 = 0x25;
        moby_point_position(moby, 0, &b);
        if (hero.xC08 & 2) {
            hero_anim_set(0x4C, 0, 0.0f);
        }
        if (moby_state_entered(moby)) {
            D_L03_001E28E4[0] = 0.017453292f;
            camera_fov_set(0, 0x21, 1, 0.017453292f, 0.005f, 0.2f, 0.0f);
        }
        hero.x222 = 3;
        if (moby->x96++ < 0x12) break;
        approach_float(&vars->dim, 1.0f, 0.14000001f);
        screen_dim_level_l03[0] = vars->dim;
        if (moby->x96 < 0x22) break;
        D_L03_001E28E4[0] = 1.1100293f;
        camera_fov_set(0, 1, 0, 1.1100293f, 0.005f, 0.2f, 0.0f);
        camera_end_current(0, 3);
        moby_set_state((u8 *)moby, 2, -1);
        break;
    }
    case 3: {
        if (moby_state_entered(moby)) {
            vars->help_wait_frames = 0;
            if (sound_stream_state.x76 != 6 && sound_stream_state.x76 != 7) {
                sound_stream_state.x76 = 5;
            }
            if (sound_stream_state.x9E != 6 && sound_stream_state.x9E != 7) {
                sound_stream_state.x9E = 5;
            }
            help_reset();
        }
        vars->ring->x34 &= 0xFF7F;
        vars->pointer->x34 &= 0xFF7F;
        ring_game_pulse_ring((u8 *)moby, 0x604040, 0x403030);
        ring_game_tint_round(vars->pointer, vars->round_index);
        ring_game_update_mobys();
        approach_float(&vars->dim, 0.0f, ring_game_dim_rate * (1.0f / 60.0f * 1.2f));
        screen_dim_level_l03[0] = vars->dim;
        if (vars->dim == 0.0f) {
            if (level_current == 3 && help_slots.xE04 == 0 && D_00143954[0] != 0) {
                if (help_show(0x15D6, 0x12B)) {
                    if (help_slots.x10608 == 0) {
                        help_slots.x10608 = 1;
                    }
                    ring_game_hud_swap_prompt(1);
                    moby_set_state((u8 *)moby, 0x11, -1);
                } else if (++vars->help_wait_frames >= 0x1A) {
                    moby_set_state((u8 *)moby, 4, -1);
                }
            } else {
                moby_set_state((u8 *)moby, 4, -1);
            }
        }
        break;
    }
    case 17: {
        if ((help_state.x0 == 0 && help_state.x24 == -1)
            || (*(unsigned long *)(hero_pad + 0x1A0) & 0xF000000000)) {
            help_reset();
            pad_history_clear(hero_pad);
            ring_game_hud_swap_prompt(0);
            screen_dim_level_l03[0] = 0.0f;
            moby_set_state((u8 *)moby, 4, -1);
        }
        break;
    }
    case 2: {
        if (game_mode_push(7, 1, moby, 4, 0) == 0) {
            moby->x30 = 0xFF;
            moby->x34 &= 0xFF7F;
            vars->ring = (RingGameMoby *)ring_game_spawn_ring((u8 *)moby, ring_game_spawn_distance);
            vars->cover = (RingGameMoby *)ring_game_spawn_cover((u8 *)moby, (u8 *)vars->ring);
            vars->aim_joint = 0x20;
            vars->pointer = (RingGameMoby *)ring_game_spawn_pointer((u8 *)moby, vars->ring, 0x20);
            vars->x58 = phoenix_saved_fog_near_intensity;
            vars->x5C = phoenix_saved_fog_far_intensity;
            phoenix_saved_fog_near_intensity = 100.0f;
            phoenix_saved_fog_far_intensity = 255.0f;
            vars->x60 = phoenix_saved_fog_red;
            vars->x61 = phoenix_saved_fog_green;
            vars->x62 = phoenix_saved_fog_blue;
            phoenix_saved_fog_red = 0x3C;
            phoenix_saved_fog_green = 0x3F;
            phoenix_saved_fog_blue = 0x41;
            ring_game_hud_create((u8 *)moby);
            vars->x848 = sound_stream_state.x3C == -1 ? sound_stream_state.x48 : sound_stream_state.x3C;
            music_request_track(vars->x840, vars->x844);
            snd_queue_command_16(0x4D);
            moby_set_state((u8 *)moby, 3, -1);
        } else {
            screen_dim_level_l03[0] = 0.0f;
            moby_set_state((u8 *)moby, 1, -1);
        }
        break;
    }
    case 18: {
        if (*(s32 *)(hero_pad + 0x1A4) & 0x800) {
            ring_game_resume((u8 *)moby);
        }
        break;
    }
    case 10: {
        RingGameMoby *m;
        if (moby_state_entered(moby)) {
            vars->tuning_panel = (RingGameMoby *)tweak_menu_create(moby);
            MuseumTweakMenuAddItem(vars->tuning_panel, &vars->seed, ring_game_label_seed, 0, 1, 1000000);
            MuseumTweakMenuAddItem(vars->tuning_panel, &vars->round_count, ring_game_label_round_count, 0, 1, 4);
            for (i = 0; i < 4; i++) {
                s32 *p = &vars->rec[i].interval;
                MuseumTweakMenuAddItem(vars->tuning_panel, p, ring_game_label_round_heading, 4, *p, *p);
                MuseumTweakMenuAddItem(vars->tuning_panel, &vars->rec[i].speed, ring_game_label_speed, 1, 1, 4);
                MuseumTweakMenuAddItem(vars->tuning_panel, &vars->rec[i].seed_offset, ring_game_label_seed_offset, 0, -1, 1000000);
                MuseumTweakMenuAddItem(vars->tuning_panel, &vars->rec[i].interval, ring_game_label_interval, 0, 1, 1000);
                MuseumTweakMenuAddItem(vars->tuning_panel, &vars->rec[i].pickup_percent, ring_game_label_pickup_percent, 2, 0, 100);
                MuseumTweakMenuAddItem(vars->tuning_panel, &vars->rec[i].hazard_percent, ring_game_label_hazard_percent, 2, 10, 100);
                MuseumTweakMenuAddItem(vars->tuning_panel, &vars->rec[i].blocker_percent, ring_game_label_blocker_percent, 2, 0, 100);
                MuseumTweakMenuAddItem(vars->tuning_panel, &vars->rec[i].ramp_mode, ring_game_label_ramp_mode, 2, 0, 1);
                MuseumTweakMenuAddItem(vars->tuning_panel, &vars->rec[i].max_per_wave, ring_game_label_max_per_wave, 2, 1, 8);
                MuseumTweakMenuAddItem(vars->tuning_panel, &vars->rec[i].min_per_wave, ring_game_label_min_per_wave, 2, 0, 7);
                MuseumTweakMenuAddItem(vars->tuning_panel, &vars->rec[i].hits_needed, ring_game_label_hits_needed, 2, 0, 100);
                MuseumTweakMenuAddItem(vars->tuning_panel, &vars->rec[i].ramp_period, ring_game_label_ramp_period, 0, 0, 1000);
            }
        }
        message_slot_show(0, 1, 0, 1, 0, 0, 0);
        m = vars->tuning_panel;
        if (m == 0 || m->xAA != 0x118A || m->x20 == 0xFE || m->x20 == 0xFD) {
            moby_set_state((u8 *)moby, 1, -1);
        }
        break;
    }
    }
    vars->xD0 = (level_frame_count % 359) * 0.017453292f;
    joint_layer_drive(moby, vars->x70, 3, 0.036f * 1.2f, 0.36f * 1.2f);
    if (moby->x31 != 0) {
        s32 period = 100;
        k = level_frame_count % period;
        moby->x78 = PulseColor(0x404040, 0x202020, k * 6.2831855f / period - 3.1415927f);
    }
    moby->x96++;
}
/* localdecomp:end func_L03_003AAD60 */

/* localdecomp:start func_L03_003AC868 */
extern u8 *moby_spawn(s32, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void moby_pack_render_fields(void *, s32, s32, s32, s32);
extern void moby_update_bounds(void *);
extern u8 game_camera_position[];
__asm__(".extern D_L03_001DE5E0, 8");
extern u8 D_L03_001DE5E0[8];
__asm__(".extern D_L03_001DE5F0, 8");
extern u8 D_L03_001DE5F0[8];
extern u8 D_L03_001F02C0[];

/* Spawns the minigame's ring (class 0x1C01) at the fixed point `game_camera_position`, moved along its
   own axis by the given distance, sets up its turn state and two light records, and returns it
   (0 if no moby is free). */
u8 *ring_game_spawn_ring(u8 *owner, f32 distance) {
    u8 *ring = moby_spawn(0x1C01, 0x80);
    u8 *ring_vars;
    vu0_v4 offset;
    u8 *matrix;
    if (ring != 0) {
        ring[0x30] = 0xFF;
        *(s16 *)(ring + 0x32) = 0xFF;
        ring[0x31] = 1;
        ring_vars = *(u8 **)(ring + 0x68);
        matrix = ring + 0xC0;
        *(long *)(ring + 0x38) = *(long *)(owner + 0x38);
        *(vu0_q *)(ring + 0x10) = *(vu0_q *)(game_camera_position + 0x00);
        *(vu0_q *)(ring + 0xF0) = *(vu0_q *)(game_camera_position + 0x10);
        *(s32 *)(ring + 0xF0) = 0;
        *(f32 *)(ring_vars + 4) = *(f32 *)(ring_vars + 0) = *(f32 *)(ring + 0xF0);
        *(s32 *)(ring_vars + 8) = 4;
        mat3_from_euler_vu0(matrix, ring + 0xF0);
        vec_set_length(&offset, matrix, distance);
        vec_add_ba(ring + 0x10, &offset, ring + 0x10);
        *(vu0_q *)(D_L03_001F02C0 + 0x10) = *(vu0_q *)D_L03_001DE5E0;
        qzero(D_L03_001F02C0 + 0x30);
        *(vu0_q *)(D_L03_001F02C0 + 0x00) = *(vu0_q *)D_L03_001DE5F0;
        qzero(D_L03_001F02C0 + 0x20);
        moby_pack_render_fields(ring, 0x604040, 0xE, 0xE, 0xE);
        *(u16 *)(ring + 0x34) &= 0xFF7F;
        moby_update_bounds(ring);
    }
    return ring;
}
/* localdecomp:end func_L03_003AC868 */

/* localdecomp:start func_L03_003AC998 */
extern u8 *moby_spawn(s32, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void moby_point_position(void *, s32, void *);
extern void moby_pack_render_fields(void *, s32, s32, s32, s32);
extern void moby_update_bounds(void *);
extern u8 game_camera_position[];

/* Spawns the ring's pointer moby (class 0x1C40), places it three quarters of the way from the
   ring joint 32 below the given one to the given joint, and returns it. */
u8 *ring_game_spawn_pointer(u8 *owner, void *ring, s32 joint) {
    u8 *pointer = moby_spawn(0x1C40, 0x80);
    vu0_v4 inner;
    vu0_v4 outer;
    vu0_v4 offset;
    if (pointer != 0) {
        if (ring != 0) {
            moby_point_position(ring, 0x20, pointer + 0x10);
        }
        *(vu0_q *)(pointer + 0xF0) = *(vu0_q *)(game_camera_position + 0x10);
        mat3_from_euler_vu0(pointer + 0xC0, pointer + 0xF0);
        pointer[0x30] = 0xFF;
        *(s16 *)(pointer + 0x32) = 0xFF;
        pointer[0x31] = 1;
        *(u8 **)(pointer + 0xB8) = owner;
        *(long *)(pointer + 0x38) = *(long *)(owner + 0x38);
        *(u16 *)(pointer + 0x34) &= 0xFF7F;
        moby_pack_render_fields(pointer, 0x505050, 0xE, 0xE, 0xE);
        moby_point_position(ring, joint - 0x20, &inner);
        moby_point_position(ring, joint, &outer);
        vec_sub_ba(&offset, &outer, &inner);
        vec_set_length(&offset, &offset, 0.75f);
        vec_add_ab(pointer + 0x10, pointer + 0x10, &offset);
        moby_update_bounds(pointer);
    }
    return pointer;
}
/* localdecomp:end func_L03_003AC998 */

/* localdecomp:start func_L03_003ACAD0 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *moby_spawn(s32, s32);
extern void mat3_from_euler_vu0(void *, void *);

/* Spawns the cover moby (class 0x1C4F) on top of the ring, with the ring's position and
   rotation, and remembers the ring in its pvars. */
u8 *ring_game_spawn_cover(u8 *owner, u8 *ring) {
    u8 *cover = moby_spawn(0x1C4F, 0x80);
    if (cover != 0) {
        *(u8 **)(cover + 0xB8) = owner;
        cover[0x30] = 0xFF;
        *(s16 *)(cover + 0x32) = 0xFF;
        cover[0x31] = 1;
        cover[0x20] = 0;
        *(long *)(cover + 0x38) = *(long *)(ring + 0x38);
        *(u8 **)(*(u8 **)(cover + 0x68) + 0x20) = ring;
        *(u128_t *)(cover + 0x10) = *(u128_t *)(ring + 0x10);
        *(u128_t *)(cover + 0xF0) = *(u128_t *)(ring + 0xF0);
        mat3_from_euler_vu0(cover + 0xC0, cover + 0xF0);
    }
    return cover;
}
/* localdecomp:end func_L03_003ACAD0 */

/* localdecomp:start func_L03_003ACB68 */
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void class_sound_play(s32, s32, s32, s32);
extern void ring_shot_spawn(u8 *, s32, f32);
extern void ring_grabber_spawn(u8 *, s32, f32);
extern void pad_history_clear_003ACB68(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern u8 sound_slots_base_short[];
extern u8 *hero_pad;
__asm__(".extern D_L03_001DE608_003ACB68, 4");
extern f32 D_L03_001DE608_003ACB68;
__asm__(".extern D_L03_001DE60C_003ACB68, 4");
extern f32 D_L03_001DE60C_003ACB68;

static inline void sel_sound(s32 *s, u8 *a0, s32 dir) {
    s32 h = s[6];
    u8 *e;
    if (h == -1 || (e = sound_slots_base_short + h * 0x80, *(u8 **)(e + 0xDC) != a0) || e[0xD0] == 0) {
        s[6] = moby_play_sound(dir, 4, a0);
    }
}

/* Reads the pad during a round: fires a shot (circle or cross) or the grabber (square) down the
   aimed lane, and turns the ring by one, two or four lanes from the stick or the d-pad and
   shoulder buttons, keeping the turning sound playing. */
void ring_game_handle_input(u8 *moby) {
    s32 *vars = *(s32 **)(moby + 0x68);
    u8 *pad;
    s32 *ring_vars;
    f32 stick_x;
    s32 flags;
    s32 slot;

    if (pad_pressed_within(0x60, 0x3C, 0, 0)) {
        class_sound_play(3, 0, vars[0], 0x1AE0);
        ring_shot_spawn(moby, vars[1], D_L03_001DE608_003ACB68);
        pad_history_clear_003ACB68((s32)hero_pad);
    } else if (pad_pressed_within(0x80, 0x3C, 0, 0)) {
        class_sound_play(5, 0, vars[0], 0x1AE0);
        ring_grabber_spawn(moby, vars[1], D_L03_001DE60C_003ACB68);
        pad_history_clear_003ACB68((s32)hero_pad);
    }
    pad = hero_pad;
    ring_vars = *(s32 **)(vars[0] + 0x68);
    stick_x = *(f32 *)(pad + 0x148);
    if (*(s32 *)(pad + 0x1D8) != 0) {
        /* vars[1] is the aimed lane's joint, 0x20 to 0x3C in steps of 4; each lane is 45
           degrees. */
        if (stick_x < -0.699999988f) {
            sel_sound(vars, moby, 0);
            vars[1] += 4;
            if (vars[1] >= 0x40) vars[1] -= 0x20;
            *(f32 *)ring_vars = ((vars[1] - 0x20) / 4) * 0x2D;
            ring_vars[2] = 1;
        } else if (0.699999988f < stick_x) {
            sel_sound(vars, moby, 1);
            vars[1] -= 4;
            if (vars[1] < 0x20) vars[1] += 0x20;
            *(f32 *)ring_vars = ((vars[1] - 0x20) / 4) * 0x2D;
            ring_vars[2] = 0;
        }
    } else {
        flags = *(s32 *)(pad + 0x1A0);
        if (flags & 0x2000) {
            sel_sound(vars, moby, 1);
            vars[1] -= 4;
            if (vars[1] < 0x20) vars[1] += 0x20;
            *(f32 *)ring_vars = ((vars[1] - 0x20) / 4) * 0x2D;
            ring_vars[2] = 0;
        } else if (flags & 0x8000) {
            sel_sound(vars, moby, 0);
            vars[1] += 4;
            if (vars[1] >= 0x40) vars[1] -= 0x20;
            *(f32 *)ring_vars = ((vars[1] - 0x20) / 4) * 0x2D;
            ring_vars[2] = 1;
        } else if (flags & 8) {
            sel_sound(vars, moby, 1);
            vars[1] -= 0x10;
            if (vars[1] < 0x20) vars[1] += 0x20;
            *(f32 *)ring_vars = ((vars[1] - 0x20) / 4) * 0x2D;
            ring_vars[2] = 2;
        } else if (flags & 4) {
            sel_sound(vars, moby, 0);
            vars[1] += 0x10;
            if (vars[1] >= 0x40) vars[1] -= 0x20;
            *(f32 *)ring_vars = ((vars[1] - 0x20) / 4) * 0x2D;
            ring_vars[2] = 3;
        } else {
            if (vars[6] >= 0x34) vars[6] = -1;
            slot = vars[6];
            if (slot != -1) {
                u8 *e = sound_slots_base_short + slot * 0x80;
                if (*(u8 **)(e + 0xDC) == moby && e[0xD0] != 0) {
                    sound_stop(slot);
                }
            }
            vars[6] = -1;
        }
    }
}
/* localdecomp:end func_L03_003ACB68 */

/* localdecomp:start func_L03_003AD030 */
/* Adds two angles in degrees and wraps the sum by one turn. */
f32 angle_add_degrees(f32 angle, f32 step) {
    angle = angle + step;
    if (angle < 0.0f) {
        angle += 360.0f;
    } else if (359.0f < angle) {
        angle -= 360.0f;
    }
    return angle;
}
/* localdecomp:end func_L03_003AD030 */

/* localdecomp:start func_L03_003AD098 */
typedef struct RingGameRingMoby {
    u8 pad0[0xC0];
    u8 xC0[0x30];
    f32 fF0;
} RingGameRingMoby;

typedef struct A_003AD098 {
    RingGameRingMoby *x0;
    u8 pad4[0x14];
    s32 x18;
    void *x1C;
    u8 pad20[0x48 - 0x20];
    f32 f48;
    u8 pad4C[0x150 - 0x4C];
    f32 f150;
    u8 pad154[0x1D0 - 0x154];
    f32 f1D0;
} A_003AD098;

typedef struct RingTurnState {
    f32 f0;
    f32 f4;
    s32 x8;
} RingTurnState;

typedef struct RingGameSoundSlot {
    u8 pad0[0xD0];
    u8 bD0;
    u8 padD1[0xDC - 0xD1];
    void *xDC;
} RingGameSoundSlot;

typedef struct O_003AD098 {
    u8 pad0[0x68];
    A_003AD098 *x68;
} O_003AD098;

extern u8 sound_slots_base_short[];
extern f32 D_L03_001DE5C8_003AD098;
__asm__(".extern D_L03_001DE5C8_003AD098, 4");
extern f32 angle_add_degrees_003AD098(f32, f32);
extern f32 angle_add(f32, f32);
extern void joint_layer_drive_003AD098(void *, void *, s32, f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern s32 moby_play_sound(s32, s32, void *);

/* Steps the ring's turn toward its target angle (the mode picks direction and single or double
   speed), spinning the pointer's two joint layers with it. Returns 1 and plays a sound on
   arrival. */
s32 ring_game_step_turn(O_003AD098 *moby) {
    A_003AD098 *vars = moby->x68;
    RingTurnState *ring_vars = *(RingTurnState **)((u8 *)vars->x0 + 0x68);

    switch (ring_vars->x8) {
    case 0:
        if (vars->x18 == -1 || ((RingGameSoundSlot *)(sound_slots_base_short + (vars->x18 << 7)))->xDC != moby || ((RingGameSoundSlot *)(sound_slots_base_short + (vars->x18 << 7)))->bD0 == 0) {
            vars->x18 = moby_play_sound(1, 4, moby);
        }
        vars->f48 = angle_add_degrees_003AD098(vars->f48, 10.0f) ;
        vars->f150 = angle_add(0.0f, vars->f48 * 0.017453292f);
        joint_layer_drive_003AD098(vars->x1C, (u8 *)vars + 0xF0, 0, 2.88f, 2.88f);
        vars->f1D0 = angle_add(0.0f, vars->f48 * 0.017453292f);
        joint_layer_drive_003AD098(vars->x1C, (u8 *)vars + 0x170, 1, 2.88f, 2.88f);
        ring_vars->f4 = angle_add_degrees_003AD098(ring_vars->f4, -D_L03_001DE5C8_003AD098);
        break;
    case 1:
        if (vars->x18 == -1 || ((RingGameSoundSlot *)(sound_slots_base_short + (vars->x18 << 7)))->xDC != moby || ((RingGameSoundSlot *)(sound_slots_base_short + (vars->x18 << 7)))->bD0 == 0) {
            vars->x18 = moby_play_sound(0, 4, moby);
        }
        vars->f48 = angle_add_degrees_003AD098(vars->f48, -10.0f) ;
        vars->f150 = angle_add(0.0f, vars->f48 * 0.017453292f);
        joint_layer_drive_003AD098(vars->x1C, (u8 *)vars + 0xF0, 0, 2.88f, 2.88f);
        vars->f1D0 = angle_add(0.0f, vars->f48 * 0.017453292f);
        joint_layer_drive_003AD098(vars->x1C, (u8 *)vars + 0x170, 1, 2.88f, 2.88f);
        ring_vars->f4 = angle_add_degrees_003AD098(ring_vars->f4, D_L03_001DE5C8_003AD098);
        break;
    case 2:
        if (vars->x18 == -1 || ((RingGameSoundSlot *)(sound_slots_base_short + (vars->x18 << 7)))->xDC != moby || ((RingGameSoundSlot *)(sound_slots_base_short + (vars->x18 << 7)))->bD0 == 0) {
            vars->x18 = moby_play_sound(1, 4, moby);
        }
        vars->f48 = angle_add_degrees_003AD098(vars->f48, 20.0f) ;
        vars->f150 = angle_add(0.0f, vars->f48 * 0.017453292f);
        joint_layer_drive_003AD098(vars->x1C, (u8 *)vars + 0xF0, 0, 2.88f, 2.88f);
        vars->f1D0 = angle_add(0.0f, vars->f48 * 0.017453292f);
        joint_layer_drive_003AD098(vars->x1C, (u8 *)vars + 0x170, 1, 2.88f, 2.88f);
        ring_vars->f4 = angle_add_degrees_003AD098(ring_vars->f4, -D_L03_001DE5C8_003AD098 * 2.0f);
        break;
    case 3:
        if (vars->x18 == -1 || ((RingGameSoundSlot *)(sound_slots_base_short + (vars->x18 << 7)))->xDC != moby || ((RingGameSoundSlot *)(sound_slots_base_short + (vars->x18 << 7)))->bD0 == 0) {
            vars->x18 = moby_play_sound(0, 4, moby);
        }
        vars->f48 = angle_add_degrees_003AD098(vars->f48, -20.0f) ;
        vars->f150 = angle_add(0.0f, vars->f48 * 0.017453292f);
        joint_layer_drive_003AD098(vars->x1C, (u8 *)vars + 0xF0, 0, 2.88f, 2.88f);
        vars->f1D0 = angle_add(0.0f, vars->f48 * 0.017453292f);
        joint_layer_drive_003AD098(vars->x1C, (u8 *)vars + 0x170, 1, 2.88f, 2.88f);
        ring_vars->f4 = angle_add_degrees_003AD098(ring_vars->f4, D_L03_001DE5C8_003AD098 * 2.0f);
        break;
    default:
        break;
    }
    vars->x0->fF0 = angle_add(0.0f, ring_vars->f4 * 0.017453292f);
    mat3_from_euler_vu0((u8 *)vars->x0 + 0xC0, (u8 *)vars->x0 + 0xF0);
    if (ring_vars->f4 == ring_vars->f0) {
        ring_vars->x8 = 4;
        moby_play_sound(2, 0, moby);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L03_003AD098 */

/* localdecomp:start func_L03_003AD510 */
extern void ring_game_freeze_projectiles(void);
extern void moby_set_state(u8 *o, s32 a, s32 b);

/* Fails the round: unless the hit target is already met, stops all projectiles and puts the
   controller (class 0x1AE0) into state 7. Returns 1 if it did. */
s32 ring_game_fail(u8 *moby) {
    u8 *vars;
    if (*(s16 *)(moby + 170) != 6880) {
        return 0;
    }
    vars = *(u8 **)(moby + 104);
    if (*(s32 *)(vars + 80) >= vars[*(s32 *)(vars + 44) * 32 + 522]) {
        return 0;
    }
    ring_game_freeze_projectiles();
    moby_set_state(moby, 7, -1);
    return 1;
}
/* localdecomp:end func_L03_003AD510 */

/* localdecomp:start func_L03_003AD580 */
extern void moby_update_bounds(void *);
extern u8 *D_L03_001DF9A0;
extern u8 *D_L03_001DF9A4;
typedef struct { void (*a)(void); void (*b)(void); } MinigameCallbackPair;
typedef struct { u8 pad[0x24E10]; MinigameCallbackPair cb[3]; } MinigameCallbackTable;
extern MinigameCallbackTable *D_001D67C8;

/* Calls the update function of every live minigame moby, followed by `moby_update_bounds` when the moby
   has a class, then calls the three callback pairs held at +0x24E10 of D_001D67C8. */
void ring_game_update_mobys(void) {
    u8 *moby;
    s32 i;
    u16 class_id;
    for (moby = D_L03_001DF9A0; moby <= D_L03_001DF9A4; moby += 0x100) {
        if (moby != 0 && moby[0x20] != 0xFE && moby[0x20] != 0xFF) {
            class_id = *(u16 *)(moby + 0xAA);
            if ((u32)(class_id - 0x1C04) < 3 || (s16)class_id == 0x1C16 || (s16)class_id == 0x1C19 || (s16)class_id == 0x1C01 || (s16)class_id == 0x1C40 || (s16)class_id == 0x1C3F || (s16)class_id == 0x1C3E || (s16)class_id == 0x1C4F) {
                (*(void (**)(u8 *))(moby + 0x64))(moby);
                if (*(s32 *)(moby + 0x24) != 0) {
                    moby_update_bounds(moby);
                }
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (D_001D67C8->cb[i].a != 0) {
            (&D_001D67C8->cb[i])->a();
        }
        if (D_001D67C8->cb[i].b != 0) {
            (&D_001D67C8->cb[i])->b();
        }
    }
}
/* localdecomp:end func_L03_003AD580 */

/* localdecomp:start func_L03_003AD740 */
extern u8 *D_L03_001DF9A0_003AD740;
extern u8 *D_L03_001DF9A4_003AD740;
extern void moby_remove(void *);

/* Clears the minigame's mobys: removes the projectiles and shots, sets grabbers to state 1 and
   keeps the ring, pointer and cover pieces; class 0x1C3E is removed only when the argument is 1. */
void ring_game_remove_mobys(s32 remove_segments) {
    u8 *moby;
    for (moby = D_L03_001DF9A0_003AD740; moby <= D_L03_001DF9A4_003AD740; moby += 0x100) {
        if (moby != 0 && moby[0x20] != 0xFE && moby[0x20] != 0xFF) {
            if (*(s16 *)(moby + 0xAA) == 0x1C04 || *(s16 *)(moby + 0xAA) == 0x1C05 || *(s16 *)(moby + 0xAA) == 0x1C06 || *(s16 *)(moby + 0xAA) == 0x1C16 || *(s16 *)(moby + 0xAA) == 0x1C19 || *(s16 *)(moby + 0xAA) == 0x1C01 || *(s16 *)(moby + 0xAA) == 0x1C40 || *(s16 *)(moby + 0xAA) == 0x1C3F || *(s16 *)(moby + 0xAA) == 0x1C3E || *(s16 *)(moby + 0xAA) == 0x1C4F) {
                if (*(s16 *)(moby + 0xAA) == 0x1C19) {
                    moby[0x20] = 1;
                } else if (*(s16 *)(moby + 0xAA) != 0x1C01 && *(s16 *)(moby + 0xAA) != 0x1C40 && *(s16 *)(moby + 0xAA) != 0x1C3F && *(s16 *)(moby + 0xAA) != 0x1C4F && (*(s16 *)(moby + 0xAA) != 0x1C3E || remove_segments == 1)) {
                    moby_remove(moby);
                }
            }
        }
    }
}
/* localdecomp:end func_L03_003AD740 */
