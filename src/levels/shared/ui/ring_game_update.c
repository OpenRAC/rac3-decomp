#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/ring_game_update.h"
#include "pvars/shared_ui.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_ui_records.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_ui.h"
#include "structs/weapon.h"
#include "structs/ui_types.h"
#include "structs/stream.h"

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


typedef struct K_003AAD60 {
    u8 pad0[0xE04];
    u16 unk_E04;
    u8 padE06[0x10608 - 0xE06];
    u16 unk_10608;
} K_003AAD60;


typedef struct RingGameVarsLocal {
    struct Moby *ring;
    s32 aim_joint;
    u8 pad8[0x14 - 0x8];
    f32 dim;
    s32 sound_slot;
    struct Moby *pointer;
    u8 pad20[4];
    s32 seed;
    s32 round_count;
    s32 round_index;
    struct Moby *cover;
    struct Moby *tuning_panel;
    struct Moby *next_ring;
    struct Moby *next_pointer;
    struct Moby *next_cover;
    s32 unk_44;
    s32 unk_48;
    s32 hand_item_request_;
    s32 hits;
    s32 round_frames;
    f32 unk_58;
    f32 unk_5C;
    u8 unk_60;
    u8 unk_61;
    u8 unk_62;
    u8 pad63;
    s32 unk_64;
    s32 unk_68;
    u8 pad6C[0x70 - 0x6C];
    u8 unk_70[0xD0 - 0x70];
    f32 unk_D0;
    u8 padD4[0x1F0 - 0xD4];
    RingGameRound rec[4];
    u8 pad270[0x830 - 0x270];
    s32 help_wait_frames;
    s32 assist_percent;
    s32 assist_on;
    u8 pad83C[4];
    s32 unk_840;
    s32 unk_844;
    s32 unk_848;
} RingGameVars;

typedef struct {
    /* 0x000 */ u8 pad[0x464];
    /* 0x464 */ u8 spent[1];
} S_003AAD60;
extern S_003AAD60 D_L03_00235A00;
extern u8 moby_kill_counts[];
extern s32 level_current;
extern struct Pad *hero_pad;
extern struct Hero hero;
extern struct ItemWeaponRows item_weapon_rows;
extern u8 D_00142CB4[];
extern u16 D_00143954[];
extern u8 sound_slots_base[];
extern StreamState sound_stream_state;
extern K_003AAD60 help_slots;
extern struct WeaponRow weapon_table_l03[];
extern struct HelpState help_state;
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
extern void moby_set_state(struct Moby *, s32, s32);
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
extern struct Moby *ring_game_spawn_ring(struct Moby *, f32);
extern struct RingGameSpawnRecord *ring_game_spawn_pointer(struct Moby *, void *, s32);
extern struct RingGameSpawnRecord *ring_game_spawn_cover(u8 *, struct RingGameSpawnRecord3 *);
extern void ring_game_handle_input(struct Moby *);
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
void ring_game_update(struct Moby *moby) {
    RingGameVars *vars = moby->pvar;
    vu0_v4 b;
    vu0_v4 a;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 e;
    RingGameRound *round;
    s32 i;
    s32 k;

    switch (moby->state) {
    case 0: {
        s32 id; s32 bits;
        vars->unk_48 = 0;
        ring_game_reset(moby);
        id = moby->uid;
        if (D_L03_00235A00.spent[(s16)id] != 0
            || (bits = moby_kill_counts[((s16)id >> 1) + (level_current << 10)],
                (id & 1) ? (bits >> 4) & 7 : bits & 7)) {
            ring_game_signal_won((u8 *)moby);
        }
        ring_game_init_beam_params((u8 *)moby);
        *(vu0_q *)&a = *(vu0_q *)&b = *(vu0_q *)&moby->position;
        a.z += 1.0f;
        b.z -= 1.0f;
        if (coll_line(&a, &b, 2, moby, 0) != 0) {
            moby->position.z = coll_hit_point_starship_phoenix[2];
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
        s32 bits; struct WeaponRow *tab;
        if (vec_distance_xy(&hero.pos, &moby->position) <= 2.5f
            && angle_between(moby->rotation.z, fast_atan2(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y)) < 1.5707964f
            && D_00142CB4[0] != 0) {
            if (!(D_L03_00235A00.spent[(s16)moby->uid] != 0
                  || (bits = moby_kill_counts[((s16)moby->uid >> 1) + (level_current << 10)],
                      (moby->uid & 1) ? (bits >> 4) & 7 : bits & 7))
                || ((D_L03_00235A00.spent[(s16)moby->uid] != 0
                     || (bits = moby_kill_counts[((s16)moby->uid >> 1) + (level_current << 10)],
                         (moby->uid & 1) ? (bits >> 4) & 7 : bits & 7))
                    && (hero_pad->held & 8))
                || (level_current == 0x18 && vars->unk_68 == 1)) {
                message_slot_show(0, 0xD, 0x87A, 1, 0, 0, 0);
                if (level_current == 0x18 && vars->unk_64 == 1) {
                    draw_callback3_add(ring_game_draw_prompt, moby);
                }
                tab = weapon_table_l03;
                if (gadget_is_ready(tab[item_weapon_rows.unk_11[3]].moby_class[0]) == 0) {
                    gadget_prefetch(tab[item_weapon_rows.unk_11[3]].moby_class[0]);
                    hud_weapon_dismiss();
                    break;
                }
                if (hero_pad->pressed & 0x10) {
                    if (level_current == 0x18 || (hero_pad->held & 8)) {
                        vars->assist_on = 0;
                    } else {
                        vars->assist_on = 1;
                    }
                    vars->hand_item_request_ = hero.item_slots[0].item;
                    hero.pending_item_0 = 0x14;
                    hud_weapon_dismiss();
                    hero.look_lockout = 0x25;
                    moby_set_state((u8 *)moby, 0xD, -1);
                    break;
                }
                if (level_current == 0x18) {
                    if (hero_pad->held & 1) {
                        if (hero_pad->held & 2) {
                            if (vars->unk_64 == 1) {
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
        if (hero_pad->pressed & 0x800) {
            ring_game_pause((u8 *)moby);
            break;
        }
        n = vars->seed + vars->round_index + vars->round_frames * vars->seed;
        if (round->seed_offset != -1) {
            n += round->seed_offset;
        }
        rand_seed_set(n);
        vars->ring->mode_flags &= 0xFF7F;
        if (hero_pad->pressed & 0x10) {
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
        if (((RingGameUpdateView *)vars->ring->pvar)->unk_08 == 4 || ring_game_step_turn_003AAD60((u8 *)moby)) {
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
            vars->next_ring = (struct Moby *)ring_game_spawn_ring((u8 *)moby, ring_game_spawn_distance * 2);
            vars->next_cover = (struct Moby *)ring_game_spawn_cover((u8 *)moby, (u8 *)vars->next_ring);
            vars->next_pointer = (struct Moby *)ring_game_spawn_pointer((u8 *)moby, vars->next_ring, vars->aim_joint);
            vars->unk_44 = 0x55200000;
            vars->aim_joint = 0x20;
            ring_game_remove_mobys(0);
        }
        moby_point_position(vars->next_ring, 0x42, &a);
        *(vu0_q *)&b = *(vu0_q *)game_camera_position;
        vec_set_length(&c, vars->next_ring->matrix, ring_game_spawn_distance);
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
        vec_add_ab(&vars->ring->position, &vars->ring->position, &e);
        vec_add_ab(&vars->next_ring->position, &vars->next_ring->position, &d);
        vec_add_ab(&vars->cover->position, &vars->cover->position, &e);
        vec_add_ab(&vars->next_cover->position, &vars->next_cover->position, &d);
        vec_add_ab(&vars->pointer->position, &vars->pointer->position, &e);
        vec_add_ab(&vars->next_pointer->position, &vars->next_pointer->position, &d);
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
                id = moby->uid;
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
        if (hero_pad->pressed & 0x10) {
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
            vec_add_ab(&vars->ring->position, &vars->ring->position, &c);
            vec_add_ab(&vars->cover->position, &vars->cover->position, &c);
            vec_add_ab(&vars->pointer->position, &vars->pointer->position, &c);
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
        if (hero_pad->pressed & 0x10) {
            help_reset();
            moby_set_state((u8 *)moby, 9, -1);
            break;
        }
        if (hero_pad->pressed & 0x40) {
            RingGameUpdateView *w;
            help_reset();
            ring_game_hud_swap_prompt(0);
            screen_dim_level_l03[0] = 0.0f;
            ring_game_remove_mobys(0);
            ring_game_reset_aim((u8 *)moby);
            w = vars->ring->pvar;
            w->unk_08 = rand_below(2);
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
        moby->update_dist = 0x40;
        phoenix_saved_fog_near_intensity = vars->unk_58;
        phoenix_saved_fog_far_intensity = vars->unk_5C;
        phoenix_saved_fog_red = vars->unk_60;
        phoenix_saved_fog_green = vars->unk_61;
        phoenix_saved_fog_blue = vars->unk_62;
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
            struct SoundSlot *s = sound_slots_base + t * 0x80;
            if (s->owner == moby && s->state != 0) {
                sound_stop(t);
            }
        }
        vars->sound_slot = -1;
        moby_remove(vars->ring);
        moby_remove(vars->pointer);
        moby_remove(vars->cover);
        ring_game_pickup_shot_count = 0;
        hero.pending_item_0 = vars->hand_item_request_;
        ring_game_blocker_shot_count = 0;
        split_screen_setup_view0(moby);
        music_request_track(vars->unk_848, vars->unk_844);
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
        hero.look_lockout = 0x25;
        if (moby_state_entered(moby)) {
            vec_rotate_by_matrix(&b, &ring_game_hero_offset, moby->matrix);
            vec_add_ab(&b, &b, &moby->position);
            hero_move_to(&b, 0, angle_add(moby->rotation.z, 3.1415927f));
        }
        r = hero_move_to_status();
        if (r == 2 && hero.body_moby->prev_seq == hero.body_moby->cur_seq) {
            struct WeaponRow *tab = weapon_table_l03;

            if (gadget_is_ready(tab[item_weapon_rows.unk_11[3]].moby_class[0]) == 0) {
                gadget_prefetch(tab[item_weapon_rows.unk_11[3]].moby_class[0]);
            }
            hero.pending_item_0 = 0x14;
            hud_weapon_dismiss();
            moby_set_state((u8 *)moby, 0xE, -1);
            break;
        }
        if (moby->state_time++ >= 0xFB) {
            hero_change_to_idle(0);
            hero.pending_item_0 = vars->hand_item_request_;
            moby_set_state((u8 *)moby, 1, -1);
            break;
        }
        if (r == 0) {
            hero.pending_item_0 = vars->hand_item_request_;
            moby_set_state((u8 *)moby, 1, -1);
        }
        break;
    }
    case 14: {
        hero.look_lockout = 0x25;
        if (moby_state_entered(moby)) {
            hud_bolts_dismiss();
            hud_weapon_dismiss();
            hud_health_dismiss();
            hero_change_state(0x74, 1);
            hero_anim_set(0x4B, 0, 0.0f);
            vec_sub_ab(&b, game_camera_position, &hero.pos);
            vec_rotate_by_matrix(&b, &b, &hero.unk_10[48]);
            camera_scripted_set(0, game_camera_position, game_camera_position, 3, 100, 0);
            moby_play_sound(0xC, 0, moby);
            vars->dim = 0.0f;
        }
        vec_rotate_by_matrix(&b, &ring_game_hero_offset, moby->matrix);
        vec_add_ab(&b, &b, &moby->position);
        vec_sub_ab(&hero.carry_accum, &b, &hero.pos);
        hero.carry_accum.z = 0.0f;
        vec_clamp_length(&hero.carry_accum, 0.0125f * 1.2f);
        StepAngleTowardTarget(&hero.rot.z, 0, angle_add(moby->rotation.z, 3.1415927f), 0.020943953f);
        hero.unk_222 = 3;
        if (hero.anim_flags & 2) {
            hero_anim_set(0x4C, 0, 6.0f);
        }
        if (hero.state != 0x74) {
            camera_end_current(0, 3);
            hero.pending_item_0 = vars->hand_item_request_;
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
        if (moby->state_time++ >= 0x33) {
            moby_set_state((u8 *)moby, 0xF, -1);
        }
        break;
    }
    case 15: {
        hero.look_lockout = 0x25;
        moby_point_position(moby, 0, &b);
        if (hero.anim_flags & 2) {
            hero_anim_set(0x4C, 0, 0.0f);
        }
        if (moby_state_entered(moby)) {
            D_L03_001E28E4[0] = 0.017453292f;
            camera_fov_set(0, 0x21, 1, 0.017453292f, 0.005f, 0.2f, 0.0f);
        }
        hero.unk_222 = 3;
        if (moby->state_time++ < 0x12) break;
        approach_float(&vars->dim, 1.0f, 0.14000001f);
        screen_dim_level_l03[0] = vars->dim;
        if (moby->state_time < 0x22) break;
        D_L03_001E28E4[0] = 1.1100293f;
        camera_fov_set(0, 1, 0, 1.1100293f, 0.005f, 0.2f, 0.0f);
        camera_end_current(0, 3);
        moby_set_state((u8 *)moby, 2, -1);
        break;
    }
    case 3: {
        if (moby_state_entered(moby)) {
            vars->help_wait_frames = 0;
            if (sound_stream_state.channels[1].state != 6 && sound_stream_state.channels[1].state != 7) {
                sound_stream_state.channels[1].state = 5;
            }
            if (sound_stream_state.channels[2].state != 6 && sound_stream_state.channels[2].state != 7) {
                sound_stream_state.channels[2].state = 5;
            }
            help_reset();
        }
        vars->ring->mode_flags &= 0xFF7F;
        vars->pointer->mode_flags &= 0xFF7F;
        ring_game_pulse_ring((u8 *)moby, 0x604040, 0x403030);
        ring_game_tint_round(vars->pointer, vars->round_index);
        ring_game_update_mobys();
        approach_float(&vars->dim, 0.0f, ring_game_dim_rate * (1.0f / 60.0f * 1.2f));
        screen_dim_level_l03[0] = vars->dim;
        if (vars->dim == 0.0f) {
            if (level_current == 3 && help_slots.unk_E04 == 0 && D_00143954[0] != 0) {
                if (help_show(0x15D6, 0x12B)) {
                    if (help_slots.unk_10608 == 0) {
                        help_slots.unk_10608 = 1;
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
        if ((help_state.state == 0 && help_state.request == -1)
            || (*(unsigned long *)&hero_pad->held & 0xF000000000)) {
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
            moby->update_dist = 0xFF;
            moby->mode_flags &= 0xFF7F;
            vars->ring = (struct Moby *)ring_game_spawn_ring((u8 *)moby, ring_game_spawn_distance);
            vars->cover = (struct Moby *)ring_game_spawn_cover((u8 *)moby, (u8 *)vars->ring);
            vars->aim_joint = 0x20;
            vars->pointer = (struct Moby *)ring_game_spawn_pointer((u8 *)moby, vars->ring, 0x20);
            vars->unk_58 = phoenix_saved_fog_near_intensity;
            vars->unk_5C = phoenix_saved_fog_far_intensity;
            phoenix_saved_fog_near_intensity = 100.0f;
            phoenix_saved_fog_far_intensity = 255.0f;
            vars->unk_60 = phoenix_saved_fog_red;
            vars->unk_61 = phoenix_saved_fog_green;
            vars->unk_62 = phoenix_saved_fog_blue;
            phoenix_saved_fog_red = 0x3C;
            phoenix_saved_fog_green = 0x3F;
            phoenix_saved_fog_blue = 0x41;
            ring_game_hud_create((u8 *)moby);
            vars->unk_848 = sound_stream_state.queued_track == -1 ? sound_stream_state.channels[0].track : sound_stream_state.queued_track;
            music_request_track(vars->unk_840, vars->unk_844);
            snd_queue_command_16(0x4D);
            moby_set_state((u8 *)moby, 3, -1);
        } else {
            screen_dim_level_l03[0] = 0.0f;
            moby_set_state((u8 *)moby, 1, -1);
        }
        break;
    }
    case 18: {
        if (hero_pad->pressed & 0x800) {
            ring_game_resume((u8 *)moby);
        }
        break;
    }
    case 10: {
        struct Moby *m;
        if (moby_state_entered(moby)) {
            vars->tuning_panel = (struct Moby *)tweak_menu_create(moby);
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
        if (m == 0 || m->oclass != 0x118A || m->state == 0xFE || m->state == 0xFD) {
            moby_set_state((u8 *)moby, 1, -1);
        }
        break;
    }
    }
    vars->unk_D0 = (level_frame_count % 359) * 0.017453292f;
    joint_layer_drive(moby, vars->unk_70, 3, 0.036f * 1.2f, 0.36f * 1.2f);
    if (moby->in_view != 0) {
        s32 period = 100;
        k = level_frame_count % period;
        moby->glow_color = PulseColor(0x404040, 0x202020, k * 6.2831855f / period - 3.1415927f);
    }
    moby->state_time++;
}
/* localdecomp:end func_L03_003AAD60 */

/* localdecomp:start func_L03_003AC868 */
extern struct Moby *moby_spawn(s32, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_pack_render_fields(void *, s32, s32, s32, s32);
extern void moby_update_bounds(void *);
__asm__(".extern D_L03_001DE5E0, 8");
extern u8 D_L03_001DE5E0[8];
__asm__(".extern D_L03_001DE5F0, 8");
extern u8 D_L03_001DE5F0[8];
extern u8 D_L03_001F02C0[];

typedef struct {
    /* 0x00 */ vu0_q unk_00;
    /* 0x10 */ vu0_q unk_10;
} DataView2View;

typedef struct {
    /* 0x00 */ vu0_q unk_00;
    /* 0x10 */ vu0_q unk_10;
} GameCameraPositionData;


/* Spawns the minigame's ring (class 0x1C01) at the fixed point `game_camera_position`, moved along its
   own axis by the given distance, sets up its turn state and two light records, and returns it
   (0 if no moby is free). */
struct Moby *ring_game_spawn_ring(struct Moby *owner, f32 distance) {
    struct Moby *ring = moby_spawn(0x1C01, 0x80);
    struct RingGameSpawnRingVars *ring_vars;
    vu0_v4 offset;
    u8 *matrix;
    if (ring != 0) {
        ring->update_dist = 0xFF;
        ring->draw_dist = 0xFF;
        ring->in_view = 1;
        ring_vars = ring->pvar;
        matrix = ring->matrix;
        ring->light = owner->light;
        *(vu0_q *)&ring->position = ((GameCameraPositionData *)game_camera_position)->unk_00;
        *(vu0_q *)&ring->rotation = ((GameCameraPositionData *)game_camera_position)->unk_10;
        *(s32 *)&ring->rotation.x = 0;
        ring_vars->unk_04 = ring_vars->rotation_x = ring->rotation.x;
        ring_vars->unk_08 = 4;
        mat3_from_euler_vu0(matrix, &ring->rotation);
        vec_set_length(&offset, matrix, distance);
        vec_add_ba(&ring->position, &offset, &ring->position);
        *(vu0_q *)&((DataView2View *)D_L03_001F02C0)->unk_10 = *(vu0_q *)D_L03_001DE5E0;
        qzero(D_L03_001F02C0 + 0x30);
        ((DataView2View *)D_L03_001F02C0)->unk_00 = *(vu0_q *)D_L03_001DE5F0;
        qzero(D_L03_001F02C0 + 0x20);
        moby_pack_render_fields(ring, 0x604040, 0xE, 0xE, 0xE);
        ring->mode_flags &= 0xFF7F;
        moby_update_bounds(ring);
    }
    return ring;
}
/* localdecomp:end func_L03_003AC868 */

/* localdecomp:start func_L03_003AC998 */

/* Spawns the ring's pointer moby (class 0x1C40), places it three quarters of the way from the
   ring joint 32 below the given one to the given joint, and returns it. */
struct RingGameSpawnRecord *ring_game_spawn_pointer(struct Moby *owner, void *ring, s32 joint) {
    struct Moby *pointer = moby_spawn(0x1C40, 0x80);
    vu0_v4 inner;
    vu0_v4 outer;
    vu0_v4 offset;
    if (pointer != 0) {
        if (ring != 0) {
            moby_point_position(ring, 0x20, &pointer->position);
        }
        *(vu0_q *)&pointer->rotation = *(vu0_q *)&((GameCameraPositionData *)game_camera_position)->unk_10;
        mat3_from_euler_vu0(&pointer->matrix[0], &pointer->rotation);
        pointer->update_dist = 0xFF;
        pointer->draw_dist = 0xFF;
        pointer->in_view = 1;
        pointer->parent = owner;
        pointer->light = owner->light;
        pointer->mode_flags &= 0xFF7F;
        moby_pack_render_fields(pointer, 0x505050, 0xE, 0xE, 0xE);
        moby_point_position(ring, joint - 0x20, &inner);
        moby_point_position(ring, joint, &outer);
        vec_sub_ba(&offset, &outer, &inner);
        vec_set_length(&offset, &offset, 0.75f);
        vec_add_ab(&pointer->position, &pointer->position, &offset);
        moby_update_bounds(pointer);
    }
    return pointer;
}
/* localdecomp:end func_L03_003AC998 */

/* localdecomp:start func_L03_003ACAD0 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ u8 *ring;
} RingGameSpawnRecordUnk68;


/* Spawns the cover moby (class 0x1C4F) on top of the ring, with the ring's position and
   rotation, and remembers the ring in its pvars. */
struct RingGameSpawnRecord *ring_game_spawn_cover(u8 *owner, struct RingGameSpawnRecord3 *ring) {
    struct Moby *cover = moby_spawn(0x1C4F, 0x80);
    if (cover != 0) {
        cover->parent = owner;
        cover->update_dist = 0xFF;
        cover->draw_dist = 0xFF;
        cover->in_view = 1;
        cover->state = 0;
        cover->light = ring->light;
        ((RingGameSpawnRecordUnk68 *)cover->pvar)->ring = ring;
        *(vu0_q *)&cover->position = *(vu0_q *)&ring->unk_10;
        *(vu0_q *)&cover->rotation = *(vu0_q *)&ring->unk_F0;
        mat3_from_euler_vu0(&cover->matrix[0], &cover->rotation);
    }
    return cover;
}
/* localdecomp:end func_L03_003ACAD0 */

/* localdecomp:start func_L03_003ACB68 */
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void class_sound_play(s32, s32, s32, s32);
extern void ring_shot_spawn(struct Moby *, s32, f32);
extern void ring_grabber_spawn(struct Moby *, s32, f32);
extern void pad_history_clear_003ACB68(s32);
extern u8 sound_slots_base_short[];
__asm__(".extern D_L03_001DE608_003ACB68, 4");
extern f32 D_L03_001DE608_003ACB68;
__asm__(".extern D_L03_001DE60C_003ACB68, 4");
extern f32 D_L03_001DE60C_003ACB68;

static inline void sel_sound(struct RingVars *s, u8 *a0, s32 dir) {
    s32 h = s->unk_18;
    struct SoundSlot *e;
    if (h == -1 || (e = sound_slots_base_short + h * 0x80, e->owner != a0) || e->state == 0) {
        s->unk_18 = moby_play_sound(dir, 4, a0);
    }
}

/* Reads the pad during a round: fires a shot (circle or cross) or the grabber (square) down the
   aimed lane, and turns the ring by one, two or four lanes from the stick or the d-pad and
   shoulder buttons, keeping the turning sound playing. */
void ring_game_handle_input(struct Moby *moby) {
    struct RingVars *vars = moby->pvar;
    struct Pad *pad;
    s32 *ring_vars;
    f32 stick_x;
    s32 flags;
    s32 slot;

    if (pad_pressed_within(0x60, 0x3C, 0, 0)) {
        class_sound_play(3, 0, vars->owner, 0x1AE0);
        ring_shot_spawn(moby, vars->joint, D_L03_001DE608_003ACB68);
        pad_history_clear_003ACB68((s32)hero_pad);
    } else if (pad_pressed_within(0x80, 0x3C, 0, 0)) {
        class_sound_play(5, 0, vars->owner, 0x1AE0);
        ring_grabber_spawn(moby, vars->joint, D_L03_001DE60C_003ACB68);
        pad_history_clear_003ACB68((s32)hero_pad);
    }
    pad = hero_pad;
    ring_vars = ((struct Moby *)vars->owner)->pvar;
    stick_x = pad->analog_unblocked[2];
    if (pad->stick_moved != 0) {
        /* vars[1] is the aimed lane's joint, 0x20 to 0x3C in steps of 4; each lane is 45
           degrees. */
        if (stick_x < -0.699999988f) {
            sel_sound(vars, moby, 0);
            vars->joint += 4;
            if (vars->joint >= 0x40) vars->joint -= 0x20;
            *(f32 *)ring_vars = ((vars->joint - 0x20) / 4) * 0x2D;
            ring_vars[2] = 1;
        } else if (0.699999988f < stick_x) {
            sel_sound(vars, moby, 1);
            vars->joint -= 4;
            if (vars->joint < 0x20) vars->joint += 0x20;
            *(f32 *)ring_vars = ((vars->joint - 0x20) / 4) * 0x2D;
            ring_vars[2] = 0;
        }
    } else {
        flags = pad->held;
        if (flags & 0x2000) {
            sel_sound(vars, moby, 1);
            vars->joint -= 4;
            if (vars->joint < 0x20) vars->joint += 0x20;
            *(f32 *)ring_vars = ((vars->joint - 0x20) / 4) * 0x2D;
            ring_vars[2] = 0;
        } else if (flags & 0x8000) {
            sel_sound(vars, moby, 0);
            vars->joint += 4;
            if (vars->joint >= 0x40) vars->joint -= 0x20;
            *(f32 *)ring_vars = ((vars->joint - 0x20) / 4) * 0x2D;
            ring_vars[2] = 1;
        } else if (flags & 8) {
            sel_sound(vars, moby, 1);
            vars->joint -= 0x10;
            if (vars->joint < 0x20) vars->joint += 0x20;
            *(f32 *)ring_vars = ((vars->joint - 0x20) / 4) * 0x2D;
            ring_vars[2] = 2;
        } else if (flags & 4) {
            sel_sound(vars, moby, 0);
            vars->joint += 0x10;
            if (vars->joint >= 0x40) vars->joint -= 0x20;
            *(f32 *)ring_vars = ((vars->joint - 0x20) / 4) * 0x2D;
            ring_vars[2] = 3;
        } else {
            if (vars->unk_18 >= 0x34) vars->unk_18 = -1;
            slot = vars->unk_18;
            if (slot != -1) {
                struct SoundSlot *e = sound_slots_base_short + slot * 0x80;
                if (e->owner == moby && e->state != 0) {
                    sound_stop(slot);
                }
            }
            vars->unk_18 = -1;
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

typedef struct A_003AD098 {
    /* 0x00 */ struct Moby *unk_00;
    /* 0x04 */ u8 pad4[0x14];
    /* 0x18 */ s32 sound;
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ u8 pad20[0x48 - 0x20];
    /* 0x48 */ f32 angle;
    /* 0x4C */ u8 unk_4C[0xA4];
    /* 0xF0 */ u8 unk_F0[0x60];
    /* 0x150 */ f32 angle2;
    /* 0x154 */ u8 unk_154[0x1C];
    /* 0x170 */ u8 unk_170[0x60];
    /* 0x1D0 */ f32 angle3;
} A_003AD098;



extern f32 D_L03_001DE5C8_003AD098;
__asm__(".extern D_L03_001DE5C8_003AD098, 4");
extern f32 angle_add_degrees_003AD098(f32, f32);
extern void joint_layer_drive_003AD098(void *, void *, s32, f32, f32);

/* Steps the ring's turn toward its target angle (the mode picks direction and single or double
   speed), spinning the pointer's two joint layers with it. Returns 1 and plays a sound on
   arrival. */
s32 ring_game_step_turn(struct Moby *moby) {
    A_003AD098 *vars = moby->pvar;
    RingTurnState *ring_vars = vars->unk_00->pvar;

    switch (ring_vars->state) {
    case 0:
        if (vars->sound == -1 || ((struct SoundSlot *)(sound_slots_base_short + (vars->sound << 7)))->owner != moby || ((struct SoundSlot *)(sound_slots_base_short + (vars->sound << 7)))->state == 0) {
            vars->sound = moby_play_sound(1, 4, moby);
        }
        vars->angle = angle_add_degrees_003AD098(vars->angle, 10.0f) ;
        vars->angle2 = angle_add(0.0f, vars->angle * 0.017453292f);
        joint_layer_drive_003AD098(vars->unk_1C, vars->unk_F0, 0, 2.88f, 2.88f);
        vars->angle3 = angle_add(0.0f, vars->angle * 0.017453292f);
        joint_layer_drive_003AD098(vars->unk_1C, vars->unk_170, 1, 2.88f, 2.88f);
        ring_vars->angle = angle_add_degrees_003AD098(ring_vars->angle, -D_L03_001DE5C8_003AD098);
        break;
    case 1:
        if (vars->sound == -1 || ((struct SoundSlot *)(sound_slots_base_short + (vars->sound << 7)))->owner != moby || ((struct SoundSlot *)(sound_slots_base_short + (vars->sound << 7)))->state == 0) {
            vars->sound = moby_play_sound(0, 4, moby);
        }
        vars->angle = angle_add_degrees_003AD098(vars->angle, -10.0f) ;
        vars->angle2 = angle_add(0.0f, vars->angle * 0.017453292f);
        joint_layer_drive_003AD098(vars->unk_1C, vars->unk_F0, 0, 2.88f, 2.88f);
        vars->angle3 = angle_add(0.0f, vars->angle * 0.017453292f);
        joint_layer_drive_003AD098(vars->unk_1C, vars->unk_170, 1, 2.88f, 2.88f);
        ring_vars->angle = angle_add_degrees_003AD098(ring_vars->angle, D_L03_001DE5C8_003AD098);
        break;
    case 2:
        if (vars->sound == -1 || ((struct SoundSlot *)(sound_slots_base_short + (vars->sound << 7)))->owner != moby || ((struct SoundSlot *)(sound_slots_base_short + (vars->sound << 7)))->state == 0) {
            vars->sound = moby_play_sound(1, 4, moby);
        }
        vars->angle = angle_add_degrees_003AD098(vars->angle, 20.0f) ;
        vars->angle2 = angle_add(0.0f, vars->angle * 0.017453292f);
        joint_layer_drive_003AD098(vars->unk_1C, vars->unk_F0, 0, 2.88f, 2.88f);
        vars->angle3 = angle_add(0.0f, vars->angle * 0.017453292f);
        joint_layer_drive_003AD098(vars->unk_1C, vars->unk_170, 1, 2.88f, 2.88f);
        ring_vars->angle = angle_add_degrees_003AD098(ring_vars->angle, -D_L03_001DE5C8_003AD098 * 2.0f);
        break;
    case 3:
        if (vars->sound == -1 || ((struct SoundSlot *)(sound_slots_base_short + (vars->sound << 7)))->owner != moby || ((struct SoundSlot *)(sound_slots_base_short + (vars->sound << 7)))->state == 0) {
            vars->sound = moby_play_sound(0, 4, moby);
        }
        vars->angle = angle_add_degrees_003AD098(vars->angle, -20.0f) ;
        vars->angle2 = angle_add(0.0f, vars->angle * 0.017453292f);
        joint_layer_drive_003AD098(vars->unk_1C, vars->unk_F0, 0, 2.88f, 2.88f);
        vars->angle3 = angle_add(0.0f, vars->angle * 0.017453292f);
        joint_layer_drive_003AD098(vars->unk_1C, vars->unk_170, 1, 2.88f, 2.88f);
        ring_vars->angle = angle_add_degrees_003AD098(ring_vars->angle, D_L03_001DE5C8_003AD098 * 2.0f);
        break;
    default:
        break;
    }
    vars->unk_00->rotation.x = angle_add(0.0f, ring_vars->angle * 0.017453292f);
    mat3_from_euler_vu0(vars->unk_00->matrix, &vars->unk_00->rotation);
    if (ring_vars->angle == ring_vars->unk_00) {
        ring_vars->state = 4;
        moby_play_sound(2, 0, moby);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L03_003AD098 */

/* localdecomp:start func_L03_003AD510 */
extern void moby_set_state(struct Moby *o, s32 a, s32 b);

/* Fails the round: unless the hit target is already met, stops all projectiles and puts the
   controller (class 0x1AE0) into state 7. Returns 1 if it did. */
s32 ring_game_fail(struct Moby *moby) {
    struct RingGameVars *vars;
    if (moby->oclass != 6880) {
        return 0;
    }
    vars = moby->pvar;
    if (vars->hits >= ((u8 *)vars)[vars->unk_2C * 32 + 522]) {
        return 0;
    }
    ring_game_freeze_projectiles();
    moby_set_state(moby, 7, -1);
    return 1;
}
/* localdecomp:end func_L03_003AD510 */

/* localdecomp:start func_L03_003AD580 */
extern u8 *D_L03_001DF9A0;
extern u8 *D_L03_001DF9A4;
typedef struct {
    /* 0x00 */ void (*a)(void);
    /* 0x04 */ void (*b)(void);
} MinigameCallbackPair;
typedef struct {
    /* 0x0000 */ u8 pad[0x24E10];
    /* 0x24E10 */ MinigameCallbackPair cb[3];
} MinigameCallbackTable;
extern MinigameCallbackTable *D_001D67C8;

/*
 * Calls the update function of every live minigame moby, followed by `moby_update_bounds` when the
 * moby has a class, then calls the three callback pairs held of D_001D67C8.
 */
void ring_game_update_mobys(void) {
    struct Moby *moby;
    s32 i;
    u16 class_id;
    for (moby = D_L03_001DF9A0; moby <= D_L03_001DF9A4; moby++) {
        if (moby != 0 && moby->state != 0xFE && moby->state != 0xFF) {
            class_id = (u16)moby->oclass;
            if ((u32)(class_id - 0x1C04) < 3 || (s16)class_id == 0x1C16 || (s16)class_id == 0x1C19 || (s16)class_id == 0x1C01 || (s16)class_id == 0x1C40 || (s16)class_id == 0x1C3F || (s16)class_id == 0x1C3E || (s16)class_id == 0x1C4F) {
                (*(void (**)(u8 *))(&moby->update))(moby);
                if (moby->pclass != 0) {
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

/* Clears the minigame's mobys: removes the projectiles and shots, sets grabbers to state 1 and
   keeps the ring, pointer and cover pieces; class 0x1C3E is removed only when the argument is 1. */
void ring_game_remove_mobys(s32 remove_segments) {
    struct Moby *moby;
    for (moby = D_L03_001DF9A0_003AD740; moby <= D_L03_001DF9A4_003AD740; moby++) {
        if (moby != 0 && moby->state != 0xFE && moby->state != 0xFF) {
            if (moby->oclass == 0x1C04 || moby->oclass == 0x1C05 || moby->oclass == 0x1C06 || moby->oclass == 0x1C16 || moby->oclass == 0x1C19 || moby->oclass == 0x1C01 || moby->oclass == 0x1C40 || moby->oclass == 0x1C3F || moby->oclass == 0x1C3E || moby->oclass == 0x1C4F) {
                if (moby->oclass == 0x1C19) {
                    moby->state = 1;
                } else if (moby->oclass != 0x1C01 && moby->oclass != 0x1C40 && moby->oclass != 0x1C3F && moby->oclass != 0x1C4F && (moby->oclass != 0x1C3E || remove_segments == 1)) {
                    moby_remove(moby);
                }
            }
        }
    }
}
/* localdecomp:end func_L03_003AD740 */
