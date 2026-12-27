#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/shared_ui_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_ui.h"
#include "structs/weapon.h"
#include "structs/ui_types.h"
#include "structs/stream.h"

/* localdecomp:start func_L03_003A9438 */
typedef struct RingGameRound {
    f32 unk_00;
    s32 unk_04;
    s32 unk_08;
    f32 unk_0C;
    s32 unk_10;
    u8 pickup_percent;
    u8 hazard_percent;
    u8 unk_16;
    u8 state;
    u8 unk_18;
    u8 unk_19;
    u8 unk_1A;
    u8 pad1B;
    s32 unk_1C;
} RingGameRound;


typedef struct K_003AAD60 {
    u8 pad0[0xE04];
    u16 unk_E04;
    u8 padE06[0x10608 - 0xE06];
    u16 unk_10608;
} K_003AAD60;


typedef struct RingGameVars {
    struct Moby *unk_00;
    s32 unk_04;
    u8 pad8[0x14 - 0x8];
    f32 unk_14;
    s32 unk_18;
    struct Moby *unk_1C;
    u8 pad20[4];
    s32 unk_24;
    s32 unk_28;
    s32 round_index;
    struct Moby *unk_30;
    struct Moby *menu;
    struct Moby *unk_38;
    struct Moby *unk_3C;
    struct Moby *unk_40;
    s32 unk_44;
    s32 unk_48;
    s32 hand_item_request_;
    s32 unk_50;
    s32 unk_54;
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
    s32 unk_830;
    s32 unk_834;
    s32 unk_838;
    u8 pad83C[4];
    s32 unk_840;
    s32 unk_844;
    s32 unk_848;
} RingGameVars;

typedef struct {
    /* 0x000 */ u8 pad[0x464];
    /* 0x464 */ u8 spent[1];
} S_003AAD60;
extern S_003AAD60 D_L03_00235A80;
extern u8 moby_kill_counts_us[];
extern s32 level_current_us;
extern struct Pad *hero_pad_us;
extern struct Hero hero_us;
extern struct ItemWeaponRows item_weapon_rows_us;
extern u8 D_00142CB4[];
extern u16 D_00143954[];
extern u8 sound_slots_base_us[];
extern StreamState sound_stream_state_us;
extern K_003AAD60 help_slots_us;
extern struct WeaponRow weapon_table_l03_us[];
extern struct HelpState help_state_phoenix_us;
extern f32 coll_hit_point_starship_phoenix_us[];
extern f32 D_L03_001E2964[];
extern u8 game_camera_position_us[];
extern u8 ring_game_label_seed_us[];
extern u8 ring_game_label_round_count_us[];
extern u8 ring_game_label_round_heading_us[];
extern u8 ring_game_label_speed_us[];
extern u8 ring_game_label_seed_offset_us[];
extern u8 ring_game_label_interval_us[];
extern u8 ring_game_label_pickup_percent_us[];
extern u8 ring_game_label_hazard_percent_us[];
extern u8 ring_game_label_blocker_percent_us[];
extern u8 ring_game_label_ramp_mode_us[];
extern u8 ring_game_label_max_per_wave_us[];
extern u8 ring_game_label_min_per_wave_us[];
extern u8 D_L03_001DE738_003A9438[];
extern u8 D_L03_001DE748_003A9438[];
__asm__(".extern D_L03_001DE600, 4");
extern s32 ring_game_blocker_shot_count_us;
__asm__(".extern D_L03_001DE604, 4");
extern s32 ring_game_pickup_shot_count_us;
__asm__(".extern D_L03_001DE614, 4");
extern s32 ring_game_spawn_distance_us;
__asm__(".extern D_L03_001DE61C, 4");
extern f32 ring_game_dim_rate_us;
__asm__(".extern D_L03_001DE640, 4");
extern f32 ring_game_label_round_count;
__asm__(".extern D_L03_001DE650, 8");
extern vu0_v4 ring_game_hero_offset_us __attribute__((section(".sdata")));
__asm__(".extern D_L03_001DE660, 8");
extern vu0_v4 ring_game_camera_offset_us __attribute__((section(".sdata")));
extern f32 screen_dim_level_l03_us[1];
extern f32 phoenix_saved_fog_near_intensity_us;
extern f32 phoenix_saved_fog_far_intensity_us;
extern u8 phoenix_saved_fog_red_us;
extern u8 phoenix_saved_fog_green_us;
extern u8 phoenix_saved_fog_blue_us;
extern s32 level_frame_count_us;

extern void ring_game_draw_prompt(void);
extern void ring_game_draw_beams(void);
extern void ring_game_draw_fail_tint(void);

extern void snd_queue_command_16(s32);
extern void snd_queue_command_17(s32);
extern void rand_seed_set(s32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern void camera_fov_set_us(s32, s32, s32, f32, f32, f32, f32);
extern f32 vec_distance_us(void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void gadget_prefetch_us(s32);
extern s32 gadget_is_ready_us(s32);
extern s32 func_0039BEC0_003A9438(s32, s32, void *, s32, s32);
extern void game_mode_pop_us(s32, s32);
extern void sound_stop_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_remove_us(void *);
extern void moby_point_position_us(void *, s32, void *);
extern f32 approach_float_us(f32 *, f32, f32);
extern void vec_clamp_length_us(void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_end_current(s32, s32);
extern void fx_frame_reset_thunk(void *);
extern void draw_callback2_add(void *, void *);
extern void draw_callback_add(void *, void *);
extern s32 help_show(s32, s32);
extern void pending_moby_request_clear_us(void);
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
extern void func_L03_004E9B18_003A9438(s32, s32);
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
extern s32 ring_game_step_turn_us(u8 *);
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
extern void ring_game_pulse_ring_us(u8 *, s32, s32);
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
void ring_game_update_us(struct Moby *a0) {
    RingGameVars *v = a0->pvar;
    vu0_v4 b;
    vu0_v4 a;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 e;
    RingGameRound *rec;
    s32 i;
    s32 k;

    switch (a0->state) {
    case 0: {
        s32 id; s32 bits;
        v->unk_48 = 0;
        ring_game_reset(a0);
        id = a0->uid;
        if (D_L03_00235A80.spent[(s16)id] != 0
            || (bits = moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)],
                (id & 1) ? (bits >> 4) & 7 : bits & 7)) {
            ring_game_signal_won((u8 *)a0);
        }
        ring_game_init_beam_params((u8 *)a0);
        *(vu0_q *)&a = *(vu0_q *)&b = *(vu0_q *)&a0->position;
        a.z += 1.0f;
        b.z -= 1.0f;
        if (coll_line_us(&a, &b, 2, a0, 0) != 0) {
            a0->position.z = coll_hit_point_starship_phoenix_us[2];
        }
        v->round_index = 0;
        v->unk_18 = -1;
        if (v->unk_24 == -1) {
            v->unk_24 = rand_below_us(1000);
        }
        v->unk_834 = 0;
        moby_set_state((u8 *)a0, 1, -1);
        break;
    }
    case 1: {
        s32 bits; struct WeaponRow *tab;
        if (vec_distance_xy_us(&hero_us.pos, &a0->position) <= 2.5f
            && angle_between_us(a0->rotation.z, fast_atan2_us(hero_us.pos.x - a0->position.x, hero_us.pos.y - a0->position.y)) < 1.5707964f
            && D_00142CB4[0] != 0) {
            if (!(D_L03_00235A80.spent[(s16)a0->uid] != 0
                  || (bits = moby_kill_counts_us[((s16)a0->uid >> 1) + (level_current_us << 10)],
                      (a0->uid & 1) ? (bits >> 4) & 7 : bits & 7))
                || ((D_L03_00235A80.spent[(s16)a0->uid] != 0
                     || (bits = moby_kill_counts_us[((s16)a0->uid >> 1) + (level_current_us << 10)],
                         (a0->uid & 1) ? (bits >> 4) & 7 : bits & 7))
                    && (hero_pad_us->held & 8))
                || (level_current_us == 0x18 && v->unk_68 == 1)) {
                message_slot_show(0, 0xD, 0x87A, 1, 0, 0, 0);
                if (level_current_us == 0x18 && v->unk_64 == 1) {
                    draw_callback_add(ring_game_draw_prompt, a0);
                }
                tab = weapon_table_l03_us;
                if (gadget_is_ready_us(tab[item_weapon_rows_us.unk_11[3]].moby_class[0]) == 0) {
                    gadget_prefetch_us(tab[item_weapon_rows_us.unk_11[3]].moby_class[0]);
                    hud_weapon_dismiss();
                    break;
                }
                if (hero_pad_us->pressed & 0x10) {
                    if (level_current_us == 0x18 || (hero_pad_us->held & 8)) {
                        v->unk_838 = 0;
                    } else {
                        v->unk_838 = 1;
                    }
                    v->hand_item_request_ = hero_us.item_slots[0].item;
                    hero_us.pending_item_0 = 0x14;
                    hud_weapon_dismiss();
                    hero_us.look_lockout = 0x25;
                    moby_set_state((u8 *)a0, 0xD, -1);
                    break;
                }
                if (level_current_us == 0x18) {
                    if (hero_pad_us->held & 1) {
                        if (hero_pad_us->held & 2) {
                            if (v->unk_64 == 1) {
                                moby_set_state((u8 *)a0, 0xA, -1);
                            }
                        }
                    }
                }
            }
        }
        break;
    }
    case 4: {
        s32 n;
        rec = &v->rec[v->round_index];
        if (moby_state_entered(a0)) {
            rec->unk_08 = rec->unk_10;
            rec->unk_0C = rec->unk_00;
        }
        if (hero_pad_us->pressed & 0x800) {
            ring_game_pause((u8 *)a0);
            break;
        }
        n = v->unk_24 + v->round_index + v->unk_54 * v->unk_24;
        if (rec->unk_04 != -1) {
            n += rec->unk_04;
        }
        rand_seed_set(n);
        v->unk_00->mode_flags &= 0xFF7F;
        if (hero_pad_us->pressed & 0x10) {
            moby_set_state((u8 *)a0, 9, -1);
            break;
        }
        switch (rec->state) {
        case 1:
            if (v->unk_54 % rec->unk_10 == 1) {
                s32 cnt = v->unk_54 / rec->unk_1C;
                if (rec->unk_18 < cnt) {
                    cnt = rec->unk_18;
                } else if (cnt < rec->unk_19) {
                    cnt = rec->unk_19;
                }
                ring_game_spawn_wave((u8 *)a0, rand_int_us(cnt - 1, cnt), rec->pickup_percent, rec->hazard_percent, rec->unk_16);
            }
            break;
        case 0:
        default:
            if (v->unk_54 % rec->unk_08 == 1) {
                ring_game_spawn_wave((u8 *)a0, rand_int_us(rec->unk_19, rec->unk_18), rec->pickup_percent, rec->hazard_percent, rec->unk_16);
            }
            if (v->unk_54 % rec->unk_1C == 1) {
                rec->unk_08 -= 20;
                if (rec->unk_08 < 60) {
                    rec->unk_08 = 60;
                }
            }
            break;
        }
        if (((RingGameUpdateView *)v->unk_00->pvar)->unk_08 == 4 || ring_game_step_turn_us((u8 *)a0)) {
            ring_game_handle_input((u8 *)a0);
        }
        ring_game_tint_round(v->unk_1C, v->round_index);
        ring_game_update_mobys();
        ring_game_pulse_ring_us((u8 *)a0, 0x604040, 0x403030);
        v->unk_54++;
        ring_game_draw_hits_gauge((u8 *)a0);
        if (v->unk_50 >= rec->unk_1A) {
            moby_set_state((u8 *)a0, 5, -1);
        }
        break;
    }
    case 16: {
        if (moby_state_entered(a0)) {
            ring_game_hud_show(0);
            v->unk_38 = (struct Moby *)ring_game_spawn_ring((u8 *)a0, ring_game_spawn_distance_us * 2);
            v->unk_40 = (struct Moby *)ring_game_spawn_cover((u8 *)a0, (u8 *)v->unk_38);
            v->unk_3C = (struct Moby *)ring_game_spawn_pointer((u8 *)a0, v->unk_38, v->unk_04);
            v->unk_44 = 0x55200000;
            v->unk_04 = 0x20;
            ring_game_remove_mobys(0);
        }
        moby_point_position_us(v->unk_38, 0x42, &a);
        *(vu0_q *)&b = *(vu0_q *)game_camera_position_us;
        vec_set_length_us(&c, v->unk_38->matrix, ring_game_spawn_distance_us);
        vec_add_ab(&b, &c, &b);
        if (vec_distance_us(&a, &b) <= 0.5f) {
            moby_remove_us(v->unk_00);
            moby_remove_us(v->unk_30);
            moby_remove_us(v->unk_1C);
            v->unk_00 = v->unk_38;
            v->unk_30 = v->unk_40;
            v->unk_1C = v->unk_3C;
            v->unk_38 = 0;
            v->unk_40 = 0;
            v->unk_3C = 0;
            v->unk_54 = 0;
            v->unk_50 = 0;
            ring_game_update_hit_text((u8 *)a0);
            ring_game_hud_show(1);
            moby_set_state((u8 *)a0, 4, -1);
            break;
        }
        vec_sub_ab(&d, &b, &a);
        vec_set_length_us(&d, &d, ring_game_dim_rate_us * (1.0f / 60.0f));
        vec_set_length_us(&e, &d, (ring_game_dim_rate_us + 2.0f) * (1.0f / 60.0f));
        vec_add_ab(&v->unk_00->position, &v->unk_00->position, &e);
        vec_add_ab(&v->unk_38->position, &v->unk_38->position, &d);
        vec_add_ab(&v->unk_30->position, &v->unk_30->position, &e);
        vec_add_ab(&v->unk_40->position, &v->unk_40->position, &d);
        vec_add_ab(&v->unk_1C->position, &v->unk_1C->position, &e);
        vec_add_ab(&v->unk_3C->position, &v->unk_3C->position, &d);
        ring_game_tint_round(v->unk_1C, v->round_index - 1);
        ring_game_tint_round(v->unk_3C, v->round_index);
        ring_game_update_mobys();
        break;
    }
    case 5: {
        s32 id;
        if (moby_state_entered(a0)) {
            moby_play_sound_us(8, 0, a0);
            moby_set_triggered(v->unk_30, 1);
            ring_game_freeze_projectiles();
            v->round_index++;
            ring_game_update_round_text(a0);
            if (v->round_index >= v->unk_28) {
                id = a0->uid;
                if (id & 1) {
                    if (((moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)] >> 4) & 7) != 7)
                        moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)] += 0x10;
                } else {
                    if ((moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)] & 7) != 7)
                        moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)] += 1;
                }
                ring_game_signal_won((u8 *)a0);
                moby_set_state((u8 *)a0, 6, -1);
            } else {
                if (v->unk_838 == 1) {
                    v->unk_834 = 0;
                }
                moby_set_state((u8 *)a0, 0x10, -1);
            }
            return;
        }
        if (hero_pad_us->pressed & 0x10) {
            moby_set_state((u8 *)a0, 9, -1);
            break;
        }
        ring_game_tint_round(v->unk_1C, v->round_index);
        ring_game_update_mobys();
        ring_game_pulse_ring_us((u8 *)a0, 0x406040, 0x304030);
        break;
    }
    case 6: {
        if (moby_state_entered(a0)) {
            ring_game_hud_show(0);
            ring_game_remove_mobys(0);
        }
        moby_point_position_us(v->unk_00, 0x40, &a);
        *(vu0_q *)&b = *(vu0_q *)game_camera_position_us;
        if (vec_distance_us(&a, &b) <= 0.5f) {
            moby_set_state((u8 *)a0, 9, -1);
        } else {
            vec_sub_ab(&c, &b, &a);
            vec_set_length_us(&c, &c, (ring_game_dim_rate_us + ring_game_dim_rate_us) * (1.0f / 60.0f));
            vec_add_ab(&v->unk_00->position, &v->unk_00->position, &c);
            vec_add_ab(&v->unk_30->position, &v->unk_30->position, &c);
            vec_add_ab(&v->unk_1C->position, &v->unk_1C->position, &c);
            ring_game_update_mobys();
        }
        ring_game_pulse_ring_us((u8 *)a0, 0x406040, 0x304030);
        break;
    }
    case 19: {
        if (moby_state_entered(a0)) {
            ring_game_init_beams((u8 *)a0);
        }
        moby_point_position_us(v->unk_00, 0x41, &b);
        draw_callback2_add(ring_game_draw_beams, a0);
        break;
    }
    case 7: {
        if (moby_state_entered(a0)) {
            moby_play_sound_us(9, 0, a0);
            ring_game_hud_show_fail_prompt(1);
            if (v->unk_838 == 1) {
                v->unk_834 += 10;
                if (v->unk_834 > 50) {
                    v->unk_834 = 50;
                } else if (v->unk_834 < 0) {
                    v->unk_834 = 0;
                }
            }
            if (level_current_us == 3) {
                if (ring_game_pickup_shot_count_us >= 3) {
                    help_show(0x10A9, 0xE6);
                    screen_dim_level_l03_us[0] = 0.5f;
                    ring_game_hud_swap_prompt(1);
                    ring_game_pickup_shot_count_us = 0;
                } else if (ring_game_blocker_shot_count_us >= 3) {
                    help_show(0x10A8, 0xE5);
                    screen_dim_level_l03_us[0] = 0.5f;
                    ring_game_hud_swap_prompt(1);
                    ring_game_blocker_shot_count_us = 0;
                }
            }
        }
        if (hero_pad_us->pressed & 0x10) {
            pending_moby_request_clear_us();
            moby_set_state((u8 *)a0, 9, -1);
            break;
        }
        if (hero_pad_us->pressed & 0x40) {
            RingGameUpdateView *w;
            pending_moby_request_clear_us();
            ring_game_hud_swap_prompt(0);
            screen_dim_level_l03_us[0] = 0.0f;
            ring_game_remove_mobys(0);
            ring_game_reset_aim((u8 *)a0);
            w = v->unk_00->pvar;
            w->unk_08 = rand_below_us(2);
            pad_history_clear(hero_pad_us);
            ring_game_hud_show_fail_prompt(0);
            moby_set_state((u8 *)a0, 8, -1);
            break;
        }
        ring_game_tint_round(v->unk_1C, v->round_index);
        ring_game_update_mobys();
        draw_callback2_add(ring_game_draw_fail_tint, a0);
        ring_game_pulse_ring_us((u8 *)a0, 0x202060, 0x202040);
        break;
    }
    case 8: {
        if (ring_game_step_turn_us((u8 *)a0)) {
            approach_float_us(&v->unk_14, 1.0f, ring_game_label_round_count * (1.0f / 60.0f));
            screen_dim_level_l03_us[0] = v->unk_14;
            if (1.0f <= v->unk_14) {
                ring_game_restart_round((u8 *)a0);
                moby_set_state((u8 *)a0, 3, -1);
            }
        }
        ring_game_tint_round(v->unk_1C, v->round_index);
        ring_game_update_mobys();
        ring_game_pulse_ring_us((u8 *)a0, 0x604040, 0x403030);
        break;
    }
    case 9: {
        s32 t;
        ring_game_reset(a0);
        a0->update_dist = 0x40;
        phoenix_saved_fog_near_intensity_us = v->unk_58;
        phoenix_saved_fog_far_intensity_us = v->unk_5C;
        phoenix_saved_fog_red_us = v->unk_60;
        phoenix_saved_fog_green_us = v->unk_61;
        phoenix_saved_fog_blue_us = v->unk_62;
        v->round_index = 0;
        ring_game_update_round_text(a0);
        ring_game_remove_mobys(1);
        hero_change_to_idle(0);
        moby_point_position_us(a0, 0, &hero_us.pos);
        if (v->unk_18 >= 0x34) {
            v->unk_18 = -1;
        }
        t = v->unk_18;
        if (t != -1) {
            struct SoundSlot *s = sound_slots_base_us + t * 0x80;
            if (s->owner == a0 && s->state != 0) {
                sound_stop_us(t);
            }
        }
        v->unk_18 = -1;
        moby_remove_us(v->unk_00);
        moby_remove_us(v->unk_1C);
        moby_remove_us(v->unk_30);
        ring_game_pickup_shot_count_us = 0;
        hero_us.pending_item_0 = v->hand_item_request_;
        ring_game_blocker_shot_count_us = 0;
        fx_frame_reset_thunk(a0);
        music_request_track(v->unk_848, v->unk_844);
        snd_queue_command_17(0x4D);
        moby_set_state((u8 *)a0, 0xB, -1);
        break;
    }
    case 11: {
        game_mode_pop_us(0, 0);
        hud_health_resume();
        hud_weapon_resume();
        hud_bolts_resume();
        moby_set_state((u8 *)a0, 1, -1);
        break;
    }
    case 13: {
        s32 r;
        hero_us.look_lockout = 0x25;
        if (moby_state_entered(a0)) {
            vec_rotate_by_matrix_us(&b, &ring_game_hero_offset_us, a0->matrix);
            vec_add_ab(&b, &b, &a0->position);
            hero_move_to(&b, 0, angle_add_us(a0->rotation.z, 3.1415927f));
        }
        r = hero_move_to_status();
        if (r == 2 && hero_us.body_moby->prev_seq == hero_us.body_moby->cur_seq) {
            struct WeaponRow *tab = weapon_table_l03_us;

            if (gadget_is_ready_us(tab[item_weapon_rows_us.unk_11[3]].moby_class[0]) == 0) {
                gadget_prefetch_us(tab[item_weapon_rows_us.unk_11[3]].moby_class[0]);
            }
            hero_us.pending_item_0 = 0x14;
            hud_weapon_dismiss();
            moby_set_state((u8 *)a0, 0xE, -1);
            break;
        }
        if (a0->state_time++ >= 0x12d) {
            hero_change_to_idle(0);
            hero_us.pending_item_0 = v->hand_item_request_;
            moby_set_state((u8 *)a0, 1, -1);
            break;
        }
        if (r == 0) {
            hero_us.pending_item_0 = v->hand_item_request_;
            moby_set_state((u8 *)a0, 1, -1);
        }
        break;
    }
    case 14: {
        hero_us.look_lockout = 0x25;
        if (moby_state_entered(a0)) {
            hud_bolts_dismiss();
            hud_weapon_dismiss();
            hud_health_dismiss();
            func_L03_004E9B18_003A9438(0x74, 1);
            hero_anim_set(0x4B, 0, 0.0f);
            vec_sub_ab(&b, game_camera_position_us, &hero_us.pos);
            vec_rotate_by_matrix_us(&b, &b, &hero_us.unk_10[48]);
            camera_scripted_set(0, game_camera_position_us, game_camera_position_us, 3, 120, 0);
            moby_play_sound_us(0xC, 0, a0);
            v->unk_14 = 0.0f;
        }
        vec_rotate_by_matrix_us(&b, &ring_game_hero_offset_us, a0->matrix);
        vec_add_ab(&b, &b, &a0->position);
        vec_sub_ab(&hero_us.carry_accum, &b, &hero_us.pos);
        hero_us.carry_accum.z = 0.0f;
        vec_clamp_length_us(&hero_us.carry_accum, 0.012500001f);
        StepAngleTowardTarget(&hero_us.rot.z, 0, angle_add_us(a0->rotation.z, 3.1415927f), 0.0174532942f);
        hero_us.unk_222 = 3;
        if (hero_us.anim_flags & 2) {
            hero_anim_set(0x4C, 0, 7.0f);
        }
        if (hero_us.state != 0x74) {
            camera_end_current(0, 3);
            hero_us.pending_item_0 = v->hand_item_request_;
            moby_set_state((u8 *)a0, 1, -1);
        }
        vec_rotate_by_matrix_us(&a, &ring_game_camera_offset_us, &hero_us);
        vec_add_ab(&a, &a, &hero_us.pos);
        qzero(&c);
        moby_point_position_us(a0, 1, &d);
        c.z = fast_atan2_us(d.x - a.x, d.y - a.y);
        c.y = -fast_atan2_us(vec_distance_xy_us(&a, &d), d.z - a.z);
        camera_scripted_set_position(0, &a);
        camera_scripted_set_angles(0, &c);
        if (a0->state_time++ >= 0x3d) {
            moby_set_state((u8 *)a0, 0xF, -1);
        }
        break;
    }
    case 15: {
        hero_us.look_lockout = 0x25;
        moby_point_position_us(a0, 0, &b);
        if (hero_us.anim_flags & 2) {
            hero_anim_set(0x4C, 0, 0.0f);
        }
        if (moby_state_entered(a0)) {
            D_L03_001E2964[0] = 0.017453292f;
            camera_fov_set_us(0, 0x28, 1, 0.017453292f, 0.005f, 0.2f, 0.0f);
        }
        hero_us.unk_222 = 3;
        if (a0->state_time++ < 0x15) break;
        approach_float_us(&v->unk_14, 1.0f, 0.116666675f);
        screen_dim_level_l03_us[0] = v->unk_14;
        if (a0->state_time < 0x29) break;
        D_L03_001E2964[0] = 1.1100293f;
        camera_fov_set_us(0, 1, 0, 1.1100293f, 0.005f, 0.2f, 0.0f);
        camera_end_current(0, 3);
        moby_set_state((u8 *)a0, 2, -1);
        break;
    }
    case 3: {
        if (moby_state_entered(a0)) {
            v->unk_830 = 0;
            if (sound_stream_state_us.channels[1].state != 6 && sound_stream_state_us.channels[1].state != 7) {
                sound_stream_state_us.channels[1].state = 5;
            }
            if (sound_stream_state_us.channels[2].state != 6 && sound_stream_state_us.channels[2].state != 7) {
                sound_stream_state_us.channels[2].state = 5;
            }
            pending_moby_request_clear_us();
        }
        v->unk_00->mode_flags &= 0xFF7F;
        v->unk_1C->mode_flags &= 0xFF7F;
        ring_game_pulse_ring_us((u8 *)a0, 0x604040, 0x403030);
        ring_game_tint_round(v->unk_1C, v->round_index);
        ring_game_update_mobys();
        approach_float_us(&v->unk_14, 0.0f, ring_game_label_round_count * (1.0f / 60.0f));
        screen_dim_level_l03_us[0] = v->unk_14;
        if (v->unk_14 == 0.0f) {
            if (level_current_us == 3 && help_slots_us.unk_E04 == 0 && D_00143954[0] != 0) {
                if (help_show(0x15D6, 0x12B)) {
                    if (help_slots_us.unk_10608 == 0) {
                        help_slots_us.unk_10608 = 1;
                    }
                    ring_game_hud_swap_prompt(1);
                    moby_set_state((u8 *)a0, 0x11, -1);
                } else if (++v->unk_830 >= 0x1f) {
                    moby_set_state((u8 *)a0, 4, -1);
                }
            } else {
                moby_set_state((u8 *)a0, 4, -1);
            }
        }
        break;
    }
    case 17: {
        if ((help_state_phoenix_us.state == 0 && help_state_phoenix_us.request == -1)
            || (*(unsigned long *)&hero_pad_us->held & 0xF000000000)) {
            pending_moby_request_clear_us();
            pad_history_clear(hero_pad_us);
            ring_game_hud_swap_prompt(0);
            screen_dim_level_l03_us[0] = 0.0f;
            moby_set_state((u8 *)a0, 4, -1);
        }
        break;
    }
    case 2: {
        if (func_0039BEC0_003A9438(7, 1, a0, 4, 0) == 0) {
            a0->update_dist = 0xFF;
            a0->mode_flags &= 0xFF7F;
            v->unk_00 = (struct Moby *)ring_game_spawn_ring((u8 *)a0, ring_game_spawn_distance_us);
            v->unk_30 = (struct Moby *)ring_game_spawn_cover((u8 *)a0, (u8 *)v->unk_00);
            v->unk_04 = 0x20;
            v->unk_1C = (struct Moby *)ring_game_spawn_pointer((u8 *)a0, v->unk_00, 0x20);
            v->unk_58 = phoenix_saved_fog_near_intensity_us;
            v->unk_5C = phoenix_saved_fog_far_intensity_us;
            phoenix_saved_fog_near_intensity_us = 100.0f;
            phoenix_saved_fog_far_intensity_us = 255.0f;
            v->unk_60 = phoenix_saved_fog_red_us;
            v->unk_61 = phoenix_saved_fog_green_us;
            v->unk_62 = phoenix_saved_fog_blue_us;
            phoenix_saved_fog_red_us = 0x3C;
            phoenix_saved_fog_green_us = 0x3F;
            phoenix_saved_fog_blue_us = 0x41;
            ring_game_hud_create((u8 *)a0);
            v->unk_848 = sound_stream_state_us.queued_track == -1 ? sound_stream_state_us.channels[0].track : sound_stream_state_us.queued_track;
            music_request_track(v->unk_840, v->unk_844);
            snd_queue_command_16(0x4D);
            moby_set_state((u8 *)a0, 3, -1);
        } else {
            screen_dim_level_l03_us[0] = 0.0f;
            moby_set_state((u8 *)a0, 1, -1);
        }
        break;
    }
    case 18: {
        if (hero_pad_us->pressed & 0x800) {
            ring_game_resume((u8 *)a0);
        }
        break;
    }
    case 10: {
        struct Moby *m;
        if (moby_state_entered(a0)) {
            v->menu = (struct Moby *)tweak_menu_create(a0);
            MuseumTweakMenuAddItem(v->menu, &v->unk_24, ring_game_label_seed_us, 0, 1, 1000000);
            MuseumTweakMenuAddItem(v->menu, &v->unk_28, ring_game_label_round_count_us, 0, 1, 4);
            for (i = 0; i < 4; i++) {
                s32 *p = &v->rec[i].unk_10;
                MuseumTweakMenuAddItem(v->menu, p, ring_game_label_round_heading_us, 4, *p, *p);
                MuseumTweakMenuAddItem(v->menu, &v->rec[i].unk_00, ring_game_label_speed_us, 1, 1, 4);
                MuseumTweakMenuAddItem(v->menu, &v->rec[i].unk_04, ring_game_label_seed_offset_us, 0, -1, 1000000);
                MuseumTweakMenuAddItem(v->menu, &v->rec[i].unk_10, ring_game_label_interval_us, 0, 1, 1000);
                MuseumTweakMenuAddItem(v->menu, &v->rec[i].pickup_percent, ring_game_label_pickup_percent_us, 2, 0, 100);
                MuseumTweakMenuAddItem(v->menu, &v->rec[i].hazard_percent, ring_game_label_hazard_percent_us, 2, 10, 100);
                MuseumTweakMenuAddItem(v->menu, &v->rec[i].unk_16, ring_game_label_blocker_percent_us, 2, 0, 100);
                MuseumTweakMenuAddItem(v->menu, &v->rec[i].state, ring_game_label_ramp_mode_us, 2, 0, 1);
                MuseumTweakMenuAddItem(v->menu, &v->rec[i].unk_18, ring_game_label_max_per_wave_us, 2, 1, 8);
                MuseumTweakMenuAddItem(v->menu, &v->rec[i].unk_19, ring_game_label_min_per_wave_us, 2, 0, 7);
                MuseumTweakMenuAddItem(v->menu, &v->rec[i].unk_1A, D_L03_001DE738_003A9438, 2, 0, 100);
                MuseumTweakMenuAddItem(v->menu, &v->rec[i].unk_1C, D_L03_001DE748_003A9438, 0, 0, 1000);
            }
        }
        message_slot_show(0, 1, 0, 1, 0, 0, 0);
        m = v->menu;
        if (m == 0 || m->oclass != 0x118A || m->state == 0xFE || m->state == 0xFD) {
            moby_set_state((u8 *)a0, 1, -1);
        }
        break;
    }
    }
    v->unk_D0 = (level_frame_count_us % 359) * 0.017453292f;
    joint_layer_drive(a0, v->unk_70, 3, 0.03f, 0.3f);
    if (a0->in_view != 0) {
        s32 period = 120;
        k = level_frame_count_us % period;
        a0->glow_color = PulseColor(0x404040, 0x202020, k * 6.2831855f / period - 3.1415927f);
    }
    a0->state_time++;
}
/* localdecomp:end func_L03_003A9438 */
