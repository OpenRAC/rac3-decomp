#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_l39_update_state_mp.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_hero_records.h"
#include "structs/shared_audio_records.h"
#include "structs/hero.h"
#include "structs/hero_types.h"
#include "structs/globals_vehicles.h"
#include "structs/globals_weapons.h"
#include "structs/globals_movie.h"
#include "structs/mp_match.h"


/* localdecomp:start func_L39_00656F28 */


extern u8 hero_value_decode_table[];
extern u8 hero_value_spare_handle[];
extern u8 hero_value16_decode_table[];
extern u8 hero_value16_spare_handle[];
extern u32 mp_menu_frame_count;
extern f32 level_death_height;
extern u8 mp_request_slots[];
extern struct MpWeaponTable mp_weapon_table[];
extern struct MpPlayerSettings mp_player_settings;
extern s32 D_L39_002429C0;

extern s32 front_hud_widget_set(s32, s32, void *, void *, void *, s32, s32);
extern void mp_quick_select_open(void);
extern void quick_select_update_mp(void);
extern void quick_select_draw_mp(void);
extern s32 hero_take_hit_mp(void *, s32);
extern void func_L32_004F8B00_00656F28(void *);
extern s32 hero_attack_input_mp(void *);
extern s32 hero_pending_state_22_start_mp(void *);
extern void hero_weapon_tap_check_mp(void *);
extern void hero_weapon_swap_mp(void *);
extern void hero_loop_sounds_stop_mp(void *);
extern s32 hero_pad_button_for_mp(s32, s32);
extern void hero_anim_clear_loop_mp(void *);
extern s32 hero_body_anim_id_mp(void *, s32);
extern s32 hero_fire_sequence_mp(void *, s32);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern void hero_fire_anim_stop_mp(void *);
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern void hero_stick_move_mp(void *, s32, f32);
extern s32 hero_try_jump_mp(void *, s32, s32);
extern u32 pad_pressed_within(u32, s32, s32 *, void *);
extern s32 pad_buttons_latest_mp(void *);
extern s32 hero_strafe_facing_away_mp(void *, f32);
extern void hero_footstep_sound_mp(void *, s32, s32, s32, s32);
extern s32 timer_tick_short(void *);
extern void hero_die_mp(void *, s32);

/* Reads the protected 32-bit value that the one-byte handle refers to: gathers eight bytes from
   the table pool and removes the XOR mask made from the handle's address. Returns 0 for an empty
   handle. */
static __inline__ u32 Dec_00656F28(u8 *handle) {
    MpProtectedBuf work;
    u32 low;
    u32 high;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = work.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    low = work.w[0] ^ (u32)handle;
    high = work.w[1] ^ low;
    work.w[0] = low;
    work.w[1] = high;
    return high;
}

/* Returns 1 when the protected value at handle equals value. */
static __inline__ s32 DecEq_00656F28(u8 *handle, s32 value) {
    return Dec_00656F28(handle) == value;
}

/* Reads a protected float: the same scheme as Dec_00656F28, returning the second word as a
   float. Returns 0 for an empty handle. */
static __inline__ f32 DecF_00656F28(u8 *handle) {
    MpProtectedBuf work;
    u32 low;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0.0f;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = work.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    low = work.w[0] ^ (u32)handle;
    work.w[0] = low;
    work.w[1] ^= low;
    return work.f[1];
}

/* s16 value: step 3 over the 255-stride table, the high half divides the low one */
static __inline__ s16 Dec16_00656F28(u8 *handle) {
    MpProtectedBuf work;
    u32 low;
    u32 high;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = work.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    low = work.w[0] ^ (u32)handle;
    high = work.w[1] ^ low;
    work.w[0] = low;
    work.w[1] = (high >> 16) / (((high ^ (high >> 16)) << 16) + 1);
    return work.h[2];
}

/* Picks the slot for the next write of a protected value: an empty handle takes a new number
   from the pool's counter, a used one is exchanged with the pool's spare slot. */
static __inline__ void Prep_00656F28(u8 *handle) {
    s32 old_handle;
    if (*handle == 0) {
        *handle = ++hero_value_decode_table[0];
    } else {
        old_handle = *handle;
        *handle = hero_value_spare_handle[0];
        hero_value_spare_handle[0] = old_handle;
    }
}

/* Writes a protected 16-bit value to the main pool, in a fresh slot. */
static __inline__ void Set16_00656F28(u8 *handle, s16 value) {
    u8 *handle_copy = handle;
    MpProtectedBuf work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_00656F28(handle);
    work.h[2] = value;
    key = ((u32 *)hero_value_decode_table)[((u32)handle_copy * mp_menu_frame_count) % 510];
    k = ((u32)handle - *handle) & 7;
    work.w[1] = ((work.w[1] & 0xFFFF) | (work.w[1] << 16)) ^ key;
    work.w[0] = (u32)handle ^ key;
    m = *handle + 1;
    d = work.b;
    for (i = 0; i < 24; i += 3) {
        hero_value_decode_table[m + ((k + i) & 7) * 255] = *d++;
    }
}

/* Returns 1 when the protected float at handle is at most limit. */
static __inline__ s32 LeF_00656F28(u8 *handle, f32 limit) {
    return DecF_00656F28(handle) <= limit;
}

/* Returns 1 when the hero is in state 1 or 0x1D, or has either of the bytes set. */
static __inline__ s32 Busy_00656F28(struct MpHero *ratchet) {
    return DecEq_00656F28(&ratchet->state, 1) || DecEq_00656F28(&ratchet->state, 0x1D) ||
           ratchet->unk_24FE != 0 || ratchet->unk_2500 != 0;
}

/* Changes the hero to the given state through his virtual change-state method, with arguments 1,
   0, 1. */
static __inline__ void SetState_00656F28(struct MpHero *ratchet, s32 state) {
    ((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, state, 1, 0, 1);
}

#include "vu0.h"


__asm__(".extern D_001D5F30_sda, 4");
__asm__(".extern D_001D5BCC_sda, 4");
__asm__(".extern D_001D6D98_sda, 1");
__asm__(".extern D_L39_0024BB44, 4");
__asm__(".extern D_001DAA80_sda, 8");
__asm__(".extern D_001DAA90_sda, 8");
extern struct MpMatchSettings *mp_staging_match_settings;
extern s32 D_001D5BCC_sda;
extern s8 D_001D6D98_sda;
extern s32 mp_menu_frame_count_l39 __attribute__((section(".sdata")));
extern u8 D_001DAA80_sda[8];
extern u8 D_001DAA90_sda[8];
extern struct HeroAttackRow hero_attack_table[];
extern HeroL39UpdateStateMpHeroStateTuning mp_hero_state_tuning __attribute__((section(".sdata")));

extern s32 mp_profile_flag_test(void *, s32);
extern void help_show_mp(void *, s32);
extern void hero_help_tips_mp(void *);
extern void hero_respawn_mp(void *);
extern f32 hero_ticks_to_land_mp(void *, f32, f32, f32);
extern void hero_anim_speed_to_frame_mp(void *, f32, f32, f32, f32);
extern s32 hero_crouch_jump_check_mp(void *);
extern void hero_anim_exit_loop_mp(void *, s32);
extern s32 hero_ground_ahead_mp(void *);
extern s32 hero_held_item_mp(void *);
extern s32 hero_stand_fire_anim_start_mp(void *);
extern void vec_clamp_length(void *, f32);
extern void hero_walk_anim_update_mp(void *);
extern f32 vec_length(void *);
extern s32 hero_probe_forward_mp(void *, f32, f32, f32 *);
extern void vec_set_length(void *, void *, f32);
extern void fps_cam_reset(void *, void *, f32, f32);
extern void moby_point_position(void *, s32, void *);
extern void *particle_spawn_jet_mp(void *, void *, void *, void *, s32);
extern void hero_play_sound_mp(void *, s32, s32);
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_between(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 hero_ledge_search_mp(void *, void *, void *, s32);
extern void hero_take_damage_mp(void *, s32);
extern void mp_srand(s32);
extern f32 rand_angle_mp(void);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void hero_landing_sound_mp(void *);
extern void func_L32_004FD190_00656F28(void *, s32, s32, s32, s32, f32, f32);
extern void hero_set_up_component_mp(void *, void *, void *, f32);
extern s32 hero_flip_window(void *);
extern f32 hero_jump_apex_mp(void *, void *, void *, s32 *, f32);
extern void hero_water_splash_mp(void *, s32, s32, s32);
extern f32 approach_float(void *, f32, f32);
extern s32 hero_push_direction_mp(void *);
extern void hero_ground_state_choose_mp(void *);
extern f32 hero_up_component_mp(void *, void *);
extern void hero_count_crouch_near_players_mp(HeroL39UpdateStateView *o);
extern s32 hero_anim_passed_frame_mp(void *, f32);
extern void hero_throw_item_mp(void *);
extern void hero_drop_flag_mp(void *, s32);


/* Writes a protected 32-bit value: moves the handle to a fresh slot, masks the value and
   scatters the bytes over the pool. */
static __inline__ void Set_00656F28(u8 *handle, u32 value) {
    u8 *handle_copy = handle;
    MpProtectedBuf work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_00656F28(handle);
    key = ((u32 *)hero_value_decode_table)[((u32)handle_copy * mp_menu_frame_count) % 510];
    k = ((u32)handle - *handle) & 7;
    work.w[0] = (u32)handle ^ key;
    work.w[1] = value ^ key;
    m = *handle + 1;
    d = work.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table[m + ((k + i) & 7) * 255] = *d++;
    }
}

/* 16-bit flag in the 193-stride table, tested as a word */
static __inline__ s32 Dec3_00656F28(u8 *handle) {
    MpProtectedBuf work;
    u32 low;
    u32 high;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = work.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_value16_decode_table[((k + i) & 7) * 193 + m];
    }
    low = work.w[0] ^ (u32)handle;
    high = work.w[1] ^ low;
    work.w[0] = low;
    work.w[1] = (high >> 16) / (((high ^ (high >> 16)) << 16) + 1);
    return work.w[1];
}

/* Like Prep_00656F28, for the second pool (stride 193). */
static __inline__ void Prep3_00656F28(u8 *handle) {
    s32 old_handle;
    if (*handle == 0) {
        *handle = ++hero_value16_decode_table[0];
    } else {
        old_handle = *handle;
        *handle = hero_value16_spare_handle[0];
        hero_value16_spare_handle[0] = old_handle;
    }
}

/* Writes a protected 16-bit value to the second pool (stride 193), in a fresh slot. */
static __inline__ void Set3_00656F28(u8 *handle, u32 value) {
    u8 *handle_copy = handle;
    MpProtectedBuf work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep3_00656F28(handle);
    key = ((u32 *)hero_value16_decode_table)[((u32)handle_copy * mp_menu_frame_count) % 386];
    k = ((u32)handle - *handle) & 7;
    work.w[1] = ((value << 16) | value) ^ key;
    work.w[0] = (u32)handle ^ key;
    m = *handle + 1;
    d = work.b;
    for (i = 0; i < 24; i += 3) {
        hero_value16_decode_table[((k + i) & 7) * 193 + m] = *d++;
    }
}

/* 16-bit flag in the 255-stride table, tested as a word */
static __inline__ s32 DecB_00656F28(u8 *handle) {
    MpProtectedBuf work;
    u32 low;
    u32 high;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = work.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    low = work.w[0] ^ (u32)handle;
    high = work.w[1] ^ low;
    work.w[0] = low;
    work.w[1] = (high >> 16) / (((high ^ (high >> 16)) << 16) + 1);
    return work.w[1];
}


/*
 * Resets the first-person camera at a point ahead of the hero, at the distance held, facing his
 * yaw.
 */
static __inline__ void Push_00656F28(struct MpHero *ratchet) {
    vu0_v4 point;

    vec_set_length(&point, &ratchet->matrix_z, ratchet->look_eye_height);
    vec_add_ab(&point, &point, &ratchet->position);
    fps_cam_reset(&ratchet->look_cam_matrix, &point, ratchet->rotation.z, 0.0f);
}

/* Tests the ledge 0.3 units to the side of the hero, in the direction of his yaw plus
   side_angle; non-zero when the test there succeeds. */
static __inline__ s32 Step_00656F28(struct MpHero *ratchet, f32 side_angle) {
    vu0_v4 probe_pos;

    probe_pos = ratchet->position;
    probe_pos.x += fast_cos(angle_add(ratchet->rotation.z, side_angle)) * 0.3f;
    probe_pos.y += fast_sin(angle_add(ratchet->rotation.z, side_angle)) * 0.3f;
    return hero_ledge_search_mp(ratchet, &probe_pos, &ratchet->rotation, 0);
}

/* Per-frame logic for states 0x19 and 0x1A (probably shimmying left and right along a ledge):
   returns to hanging (0x18) at the end of an animation loop if the stick is released or turned
   away or the ledge ends, drops (6) on a jump press with the stick pulled back, and otherwise
   climbs (0x1B) on a jump press. */
static __inline__ void St19_00656F28(struct MpHero *ratchet) {
    vu0_v4 probe_pos;
    f32 side_angle;

    side_angle = 1.5707964f;
    probe_pos = ratchet->position;
    if (DecEq_00656F28(&ratchet->state, 0x1A)) {
        side_angle = -1.5707964f;
    }
    probe_pos.x += fast_cos(angle_add(ratchet->rotation.z, side_angle)) * 0.3f;
    probe_pos.y += fast_sin(angle_add(ratchet->rotation.z, side_angle)) * 0.3f;
    hero_stick_move_mp(ratchet, 0, 1.0f);
    if ((ratchet->stick_mag < 0.5f ||
         angle_between(ratchet->move_yaw, angle_add(ratchet->rotation.z, side_angle)) > 0.7853982f ||
         hero_ledge_search_mp(ratchet, &probe_pos, &ratchet->rotation, 0) == 0) &&
        (ratchet->anim_flags & 2)) {
        SetState_00656F28(ratchet, 0x18);
        return;
    }
    if (ratchet->stick_mag > 0.5f &&
        pad_pressed_within(hero_pad_button_for_mp(0x40, ratchet->player_index), 7, 0,
                          ratchet->pad) != 0 &&
        angle_between(ratchet->move_yaw, ratchet->rotation.z) > 2.3561945f) {
        SetState_00656F28(ratchet, 6);
        ratchet->no_firing = 1;
        ratchet->timer_308 = 0x21;
        return;
    }
    if (pad_pressed_within(hero_pad_button_for_mp(0x40, ratchet->player_index), 7, 0,
                          ratchet->pad) != 0) {
        SetState_00656F28(ratchet, 0x1B);
    }
}

/* Per-frame state update of a multiplayer hero: handles death, falling below the level and
   opening the quick-select menu, then switches on the current state and changes it according to
   the pad, the time in the state and the surroundings. Finally clears per-state fields if the
   state type, substate or animation changed. */
void hero_l39_update_state_mp(struct MpHero *ratchet) {
    u32 old_state_type;
    u32 old_substate;
    struct Moby *moby;
    u8 old_anim;
    s32 fall_ticks;
    s32 press_age;

    moby = (u8 *)ratchet->body_moby;
    old_state_type = Dec_00656F28(ratchet->state_type);
    old_substate = Dec_00656F28(ratchet->substate);
    old_anim = moby->cur_seq;
    if (hero_take_hit_mp(ratchet, 1) == 0) {
        func_L32_004F8B00_00656F28(ratchet);
        if ((u8)LeF_00656F28(ratchet->health, 0.0f) &&
            (Dec_00656F28(&ratchet->state) == 0 || DecEq_00656F28(&ratchet->state, 2) ||
             DecEq_00656F28(&ratchet->state, 0x7D))) {
            SetState_00656F28(ratchet, 0x39);
        } else if (hero_attack_input_mp(ratchet) == 0 && hero_pending_state_22_start_mp(ratchet) == 0) {
            if ((((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A4 & 0x10) || (((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->pressed & 0x10)) {
                if (ratchet->unk_46C != 2 && ((struct MpRequestSlots *)mp_request_slots)[ratchet->player_index].unk_00 == 0 &&
                    mp_menu_frame_count_l39 >= 8) {
                    u8 f = Busy_00656F28(ratchet);
                    if (f == 0) {
                        if (!DecEq_00656F28(ratchet->state_type, 0x14) && ratchet->unk_1A13 == 0 &&
                            !(ratchet->tilt_disabled != 0 && ratchet->timer_30A == 0) &&
                            !(ratchet->no_hold != 0 && ratchet->timer_30A == 0)) {
                            if (ratchet->timer_24A8 != 0) {
                                ratchet->unk_24A4 = 0x16;
                            } else {
                                ratchet->unk_24A4 = 0xC;
                            }
                            front_hud_widget_set((ratchet->local_player + 8) | 0x20, 0, mp_quick_select_open,
                                          quick_select_update_mp, quick_select_draw_mp, 0, 0);
                            ratchet->unk_2514 = 300;
                        }
                    }
                }
            }
            hero_weapon_tap_check_mp(ratchet);
            hero_weapon_swap_mp(ratchet);
            if (ratchet->position.z < level_death_height && ratchet->ground_distance > 2.0f && ratchet->unk_1A15 == 0 &&
                !DecEq_00656F28(&ratchet->state, 0x76) && !DecEq_00656F28(&ratchet->state, 0x90)) {
                SetState_00656F28(ratchet, 0x76);
            } else {
                switch (Dec_00656F28(&ratchet->state)) {
                case 0x0: {
                    u8 f;
                    s32 v;
                    s32 t;
                    s16 h;
                    if ((((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 & hero_pad_button_for_mp(4, ratchet->player_index)) &&
                        ratchet->state_timer > 0 &&
                        (mp_player_settings.time[ratchet->player_index] != 2 || ratchet->item_in_hand == 3)) {
                        if (!DecEq_00656F28(ratchet->state_type, 0x14) &&
                            ((MpHeroMethods *)ratchet->vtable)->unk_44(ratchet) == 0) {
                            SetState_00656F28(ratchet, 1);
                            break;
                        }
                    }
                    hero_anim_clear_loop_mp(ratchet);
                    ratchet->lockon_strafe_back = 0;
                    if (hero_body_anim_id_mp(ratchet, moby->cur_seq) != hero_fire_sequence_mp(ratchet, 0)) {
                        if (ratchet->anim_flags & 2) {
                            u8 k = 0;

                            if (ratchet->firing != 0 && ratchet->unk_1A05 != 0 &&
                                (ratchet->body_moby->cur_seq == ratchet->unk_2448 ||
                                 ratchet->fire_layers != 0)) {
                                k = 1;
                            }
                            if (k == 0) {
                                ratchet->firing = 0;
                                hero_anim_set_mp(ratchet, hero_fire_sequence_mp(ratchet, 0), 0, 0, -2.0f);
                            }
                        }
                    }
                    if (ratchet->firing != 0 && ratchet->anim_changing == 0 && ratchet->unk_1A05 != 0 && ratchet->wading == 0) {
                        t = -1;
                        if (ratchet->unk_474 == 2) {
                            t = ratchet->item_in_hand;
                        }
                        if (t != ratchet->unk_244C) {
                            hero_fire_anim_stop_mp(ratchet);
                        } else {
                            struct MpWeaponTable *e;

                            if (hero_weapon_upgraded_mp(ratchet, t) != 0) {
                                e = &mp_weapon_table[mp_weapon_table[t].mp_weapon_index2];
                            } else {
                                e = &mp_weapon_table[t];
                            }
                            h = e->unk_0C;
                            if (ratchet->body_moby->cur_seq != h) {
                                if (ratchet->fire_layers != 0) {
                                    ratchet->fire_layers_fade = 1;
                                }
                                ratchet->unk_2448 = h;
                                hero_anim_set_mp(ratchet, h, 0, 0, -4.0f);
                            }
                        }
                    }
                    hero_stick_move_mp(ratchet, 0, 1.0f);
                    if (ratchet->unk_378 != 0 && ratchet->frames_off_ground == 0) {
                        SetState_00656F28(ratchet, 0x78);
                    } else if (ratchet->air_frames >= 4 && ratchet->ground_distance > 0.4f) {
                        if (!DecEq_00656F28(ratchet->prev_state, 8) || ratchet->state_timer >= 0xC) {
                            SetState_00656F28(ratchet, 6);
                        }
                    } else if (ratchet->timer_320 == 0) {
                        v = 1;
                        if (DecEq_00656F28(ratchet->prev_state, 1) || DecEq_00656F28(ratchet->prev_state, 0x1D)) {
                            if (!(ratchet->state_timer > 3)) {
                                v = 0;
                            }
                        }
                        if (v != 0 && ratchet->magnet_mode != 1) {
                            if (hero_try_jump_mp(ratchet, ratchet->timer_32C ? 1 : 6, 0) != 0) {
                                break;
                            }
                        }
                        if (ratchet->magnet_mode == 1 && D_L39_002429C0 == 0 &&
                            pad_pressed_within(hero_pad_button_for_mp(0x40, ratchet->player_index), 6, 0,
                                              ratchet->pad) != 0) {
                            SetState_00656F28(ratchet, 0x70);
                            break;
                        }
                        if ((((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 & hero_pad_button_for_mp(8, ratchet->player_index)) &&
                            !(pad_buttons_latest_mp(ratchet->pad) & 0x10) && ratchet->ground_frames != 0 &&
                            (ratchet->body_moby->cur_seq != 0x1A || !(ratchet->anim_frame < 108.0f))) {
                            SetState_00656F28(ratchet, 4);
                            break;
                        }
                        if (DecEq_00656F28(ratchet->prev_state, 1) || DecEq_00656F28(ratchet->prev_state, 0x1D)) {
                            if (ratchet->state_timer < 0x14 && ratchet->magnet_mode != 1) {
                                hero_stick_move_mp(ratchet, 0, 1.0f);
                            }
                        }
                        if (hero_strafe_facing_away_mp(ratchet, 0.17453292f) != 0 || ratchet->stick_mag > 0.22f) {
                            f = ratchet->ground_sound_class;
                            hero_footstep_sound_mp(ratchet, f, 0, 0, 0x1E);
                            hero_footstep_sound_mp(ratchet, f, 1, 0, 0x1E);
                            SetState_00656F28(ratchet, 2);
                        }
                    }
                }
                    break;
                case 0x39:
                case 0x69:
                case 0x7F:
                case 0x81:
                    if ((ratchet->anim_flags & 2) || ratchet->anim_done != 0) {
                        if (ratchet->timer_344 != 0) {
                            ratchet->anim_speed = 0.0f;
                            ratchet->anim_done = 1;
                            timer_tick_short(&ratchet->timer_344);
                        } else {
                            hero_die_mp(ratchet, 0);
                        }
                        return;
                    }
                    break;
                case 0x7E:
                    if (ratchet->state_timer >= 0xB8) {
                        hero_die_mp(ratchet, 1);
                        return;
                    }
                    break;
                /* Probably waiting to respawn after death. */
                case 0x90: {
                    if (ratchet->is_local != 0) {
                        if (mp_staging_match_settings != 0 && mp_staging_match_settings->options.nodes != 0 && D_001D5BCC_sda % 10 < 6) {
                            if (mp_profile_flag_test(ratchet, 0x24) == 0) {
                                help_show_mp(ratchet, 0x24);
                            }
                        }
                        if (Dec16_00656F28(ratchet->unk_31C) != 0) {
                            if (Dec16_00656F28(ratchet->unk_31C) > 0) {
                                u8 *q = ratchet->unk_31C;

                                s16 c = Dec16_00656F28(q);

                                Set16_00656F28(q, c - 1);
                            } else {
                                Set16_00656F28(ratchet->unk_31C, 0);
                            }
                        } else if (((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A4 & 0x40) {
                            hero_help_tips_mp(ratchet);
                            hero_respawn_mp(ratchet);
                        }
                    }
                }
                    return;
                case 0x14: {
                    s32 t;
                    struct HeroStateRecord *r;
                    s32 k;
                    if (DecEq_00656F28(&ratchet->state, 0x14)) {
                        s32 n = hero_ticks_to_land_mp(ratchet, 60.0f, 0.052f, -1.0f);

                        k = 0x1A;
                        if (ratchet->air_frames != 0 && n >= 0x10) {
                            ratchet->anim_speed = 0.01f;
                        } else {
                            if (ratchet->unk_1080 == 0.0f) {
                                ratchet->anim_speed = 0.33f;
                            } else if (ratchet->unk_1080 != 0.0f && ratchet->air_frames != 0 && n != 0 &&
                                       (f32)k - ratchet->anim_frame > 1.0f) {
                                hero_anim_speed_to_frame_mp(ratchet, (f32)k, (f32)n, 0.5f, -1.0f);
                                if (ratchet->ground_distance < 0.7f && ratchet->anim_speed < 0.75f) {
                                    ratchet->anim_speed = 0.75f;
                                }
                            } else if (ratchet->air_frames == 0 && ratchet->anim_frame < (f32)k) {
                                ratchet->anim_speed = 2.0f;
                            } else {
                                ratchet->anim_speed = 1.0f;
                            }
                        }
                    }
                    r = (struct HeroStateRecord *)&hero_attack_table[ratchet->attack_record];
                    t = ((s32)ratchet->anim_frame - r->unk_0C) * 2;
                    if ((f32)r->unk_14 < ratchet->anim_frame) {
                        if (ratchet->anim_changing != 0) {
                            break;
                        }
                        if (pad_pressed_within(hero_pad_button_for_mp(0x40, ratchet->player_index), t, 0,
                                              ratchet->pad) != 0) {
                            if (!(((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 &
                                  hero_pad_button_for_mp(8, ratchet->player_index))) {
                                SetState_00656F28(ratchet, 7);
                                break;
                            }
                            if (hero_crouch_jump_check_mp(ratchet) != 0) {
                                break;
                            }
                        }
                    }
                    if (ratchet->anim_changing == 0 && (f32)r->unk_18 < ratchet->anim_frame) {
                        ((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 0, 0, 0, 1);
                    }
                }
                    break;
                case 0x13:
                case 0x15: {
                    s32 t;
                    struct HeroStateRecord *r;
                    r = (struct HeroStateRecord *)&hero_attack_table[ratchet->attack_record];
                    t = ((s32)ratchet->anim_frame - r->unk_0C) * 2;
                    if (DecEq_00656F28(&ratchet->state, 0x15)) {
                        t = 7;
                    }
                    if (ratchet->unk_24FE == 0 && (f32)r->unk_14 < ratchet->anim_frame &&
                        ratchet->anim_changing == 0) {
                        if ((!DecEq_00656F28(&ratchet->state, 0x15) || ratchet->magnet_mode != 1) &&
                            pad_pressed_within(hero_pad_button_for_mp(0x40, ratchet->player_index), t, 0,
                                              ratchet->pad) != 0) {
                            if (!(((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 &
                                  hero_pad_button_for_mp(8, ratchet->player_index))) {
                                SetState_00656F28(ratchet, 7);
                                break;
                            }
                            if (hero_crouch_jump_check_mp(ratchet) != 0) {
                                break;
                            }
                        }
                    }
                    if (ratchet->anim_changing == 0 && ratchet->anim_frame > 34.0f) {
                        if (ratchet->unk_24FE != 0) {
                            SetState_00656F28(ratchet, 1);
                            break;
                        }
                        if (ratchet->stick_mag > 0.9f) {
                            ((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 2, 0, 0, 1);
                            hero_anim_set_mp(ratchet, 3, mp_hero_state_tuning.unk_18[Dec_00656F28(ratchet->substate)], 0, 11.0f);
                            break;
                        }
                    }
                    if (ratchet->anim_changing == 0 && (f32)r->unk_18 < ratchet->anim_frame) {
                        if (ratchet->stick_mag > 0.8f) {
                            SetState_00656F28(ratchet, 2);
                            break;
                        }
                        if ((f32)(r->unk_18 + 5) < ratchet->anim_frame || (ratchet->anim_flags & 2)) {
                            ((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 0, 0, 0, 1);
                        }
                        break;
                    }
                    if (DecEq_00656F28(&ratchet->state, 0x15) && ratchet->item_in_hand != 0xA) {
                        SetState_00656F28(ratchet, 0);
                        break;
                    }
                    if (DecEq_00656F28(&ratchet->state, 0x15) && ratchet->state_timer >= 0x54 &&
                        ratchet->queued_anim_frame < 0xD) {
                        hero_anim_exit_loop_mp(ratchet, 2);
                        ratchet->queued_anim_frame = 0xD;
                    }
                }
                    break;
                case 0x85:
                    if (ratchet->anim_frame > 37.0f && ratchet->anim_changing == 0) {
                        if (pad_pressed_within(hero_pad_button_for_mp(0x40, ratchet->player_index), 6, 0,
                                              ratchet->pad) != 0) {
                            if (!(((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 &
                                  hero_pad_button_for_mp(8, ratchet->player_index))) {
                                SetState_00656F28(ratchet, 7);
                                break;
                            }
                            if (hero_crouch_jump_check_mp(ratchet) != 0) {
                                break;
                            }
                        }
                    }
                    if (ratchet->anim_changing == 0 && ratchet->anim_frame > 37.0f) {
                        ((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 0, 0, 0, 1);
                        hero_anim_set_mp(ratchet, hero_fire_sequence_mp(ratchet, 0), 0, 0, 12.0f);
                        break;
                    }
                    if (DecEq_00656F28(&ratchet->state, 0x15) && ratchet->state_timer >= 0x54 &&
                        ratchet->queued_anim_frame < 0xD) {
                        hero_anim_exit_loop_mp(ratchet, 2);
                        ratchet->queued_anim_frame = 0xD;
                    }
                    break;
                case 0x79:
                    if (ratchet->anim_flags & 2) {
                        SetState_00656F28(ratchet, 0);
                    }
                    break;
                case 0x2:
                case 0x2E:
                case 0x72: {
                    s32 t;
                    if (ratchet->run_start_blending != 0 && (moby->anim_time > 0.9f || moby->prev_seq != 0xFF)) {
                        ratchet->run_start_blending = 0;
                    }
                    if (ratchet->unk_378 != 0 && ratchet->frames_off_ground == 0) {
                        SetState_00656F28(ratchet, 0x78);
                        break;
                    }
                    if (ratchet->air_frames >= 6) {
                        if ((!DecEq_00656F28(ratchet->prev_state_type, 0x12) || ratchet->firing_held == 0) &&
                            ratchet->ground_distance > 1.35f && hero_ground_ahead_mp(ratchet) == 0) {
                            SetState_00656F28(ratchet, 6);
                            break;
                        }
                    }
                    t = ratchet->timer_32C ? 1 : 7;
                    if (pad_pressed_within(hero_pad_button_for_mp(0x40, ratchet->player_index), t, 0,
                                          ratchet->pad) != 0 &&
                        !(ratchet->air_frames >= 7 && (s16)ratchet->stuck_frames == 0)) {
                        hero_stick_move_mp(ratchet, 0, 1.0f);
                        if (hero_try_jump_mp(ratchet, t, 1) == 0) {
                            if (ratchet->stick_mag > 0.85f) {
                                if (ratchet->lockon_strafing != 0 ||
                                    (ratchet->look_cam_mode == 1 &&
                                     pad_pressed_within(0x28, 2, 0, ratchet->pad) != 0 &&
                                     hero_held_item_mp(ratchet) != 0xA)) {
                                    if (!DecEq_00656F28(&ratchet->state, 0x10)) {
                                        SetState_00656F28(ratchet, 7);
                                        break;
                                    }
                                }
                                SetState_00656F28(ratchet, 9);
                            } else {
                                SetState_00656F28(ratchet, 7);
                            }
                        }
                        break;
                    }
                    if (ratchet->air_frames == 0) {
                        s32 n;

                        if (ratchet->on_ice_ground == 0 ||
                            (ratchet->flat_speed < 0.040000003f && ratchet->ground_slope < 0.08726646f)) {
                            if ((((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 & hero_pad_button_for_mp(4, ratchet->player_index)) &&
                                ratchet->state_timer > 0 &&
                                (mp_player_settings.time[ratchet->player_index] != 2 || ratchet->item_in_hand == 3)) {
                                if (!DecEq_00656F28(ratchet->state_type, 0x14) &&
                                    ((MpHeroMethods *)ratchet->vtable)->unk_44(ratchet) == 0) {
                                    SetState_00656F28(ratchet, 1);
                                    break;
                                }
                            }
                        }
                        if ((((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 & hero_pad_button_for_mp(8, ratchet->player_index)) &&
                            !(pad_buttons_latest_mp(ratchet->pad) & 0x10)) {
                            SetState_00656F28(ratchet, 4);
                            break;
                        }
                        n = hero_strafe_facing_away_mp(ratchet, 0.034906585f);
                        if (DecEq_00656F28(&ratchet->state, 2)) {
                            if ((ratchet->stick_mag < 0.17f || ratchet->timer_320 != 0) && n == 0 &&
                                (ratchet->release_flag == 0 || fabs_asm(ratchet->yaw_error) < 0.017453292f)) {
                                if (hero_stand_fire_anim_start_mp(ratchet) == 0) {
                                    if (ratchet->firing == 0 || ratchet->unk_3FC >= 3) {
                                        if (((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 0, 0, 0, 1) != 0) {
                                            vec_clamp_length(&ratchet->momentum, 0.030000001f);
                                            if (ratchet->ground_speed > 0.030000001f) {
                                                ratchet->ground_speed = 0.030000001f;
                                            }
                                            hero_anim_set_mp(ratchet, hero_fire_sequence_mp(ratchet, 1), 0, 0, -1.0f);
                                        }
                                    } else {
                                        hero_walk_anim_update_mp(ratchet);
                                    }
                                }
                            } else {
                                hero_walk_anim_update_mp(ratchet);
                            }
                        }
                    }
                }
                    break;
                /* Probably the charge boots dash: effects at two points of the model, ending in
                   a skid or a bounce off a wall. */
                case 0x7D: {
                    u8 f;
                    f32 x;
                    f = 0;
                    if (ratchet->magnet_mode != 0) {
                        f = 1;
                    }
                    if (ratchet->state_timer >= 0x33) {
                        f = 1;
                    }
                    if (ratchet->firing != 0) {
                        f = 1;
                    }
                    if (f != 0) {
                        if (Dec3_00656F28(ratchet->unk_1A26) != 0) {
                            s32 st = 1;

                            Set3_00656F28(ratchet->unk_1A2C, st);
                        }
                        if (mp_player_settings.time[ratchet->player_index] == 1) {
                            Push_00656F28(ratchet);
                        }
                        /* returns `moby_play_sound_mp`'s s32 (a tail call); retail's registers after it show it */
                ((s32 (*)(void *, s32, s32))hero_play_sound_mp)(ratchet, 9, 0);
                        ratchet->timer_320 = 0x19;
                        ((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 3, 0, 0, 1);
                        hero_anim_set_mp(ratchet, 6, 4, 0, 9.0f);
                    } else {
                        vu0_v4 point_a;
                        vu0_v4 point_b;
                        vu0_v4 c;

                        if (ratchet->wall_hit != 0) {
                            x = vec_length(&ratchet->outside_push);
                            if (x < vec_length(&ratchet->velocity) * 0.75f || hero_probe_forward_mp(ratchet, 1.0f, 1.25f, 0) != 0) {
                                if (mp_player_settings.time[ratchet->player_index] == 1) {
                                    vec_set_length(&point_a, &ratchet->matrix_z, ratchet->look_eye_height);
                                    vec_add_ab(&point_a, &point_a, &ratchet->position);
                                    fps_cam_reset(&ratchet->look_cam_matrix, &point_a, ratchet->rotation.z, 0.0f);
                                }
                                SetState_00656F28(ratchet, 0x79);
                                break;
                            }
                        }
                        *(vu0_q *)&c = 0;
                        c.x = -0.10000001f;
                        moby_point_position((void *)ratchet->body_moby, 0x16, &point_a);
                        moby_point_position((void *)ratchet->body_moby, 0x17, &point_b);
                        particle_spawn_jet_mp((void *)ratchet->body_moby, &point_a, &c, &D_001DAA80_sda, 1);
                        particle_spawn_jet_mp((void *)ratchet->body_moby, &point_a, &c, &D_001DAA90_sda, 1);
                        particle_spawn_jet_mp((void *)ratchet->body_moby, &point_b, &c, &D_001DAA80_sda, 1);
                        particle_spawn_jet_mp((void *)ratchet->body_moby, &point_b, &c, &D_001DAA90_sda, 1);
                    }
                    }
                    break;
                case 0x64:
                    if (vec_distance_xy(&ratchet->position, &ratchet->target_pose) < 0.2f) {
                        if (ratchet->full_speed < 0.054000005f &&
                            angle_between(ratchet->rotation.z, ratchet->target_pose.w) < 0.034906585f) {
                            SetState_00656F28(ratchet, 0x66);
                        }
                    } else {
                        hero_walk_anim_update_mp(ratchet);
                    }
                    break;
                case 0x65:
                    if (ratchet->anim_flags & 2) {
                        SetState_00656F28(ratchet, 0x64);
                    }
                    break;
                case 0x66:
                    if (ratchet->unk_13D4 == 0) {
                        if ((ratchet->anim_flags & 2) || ratchet->unk_13D0 != 0) {
                            ((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 0, 1, 0, 1);
                        }
                        if (ratchet->unk_13D4 == 0 && vec_distance_xy(&ratchet->position, &ratchet->target_pose) > 0.2f) {
                            SetState_00656F28(ratchet, 0x64);
                        }
                    }
                    break;
                case 0x7A:
                    if (ratchet->position.z < ratchet->quicksand_height - 1.2f || ratchet->state_timer >= 0x7E) {
                        hero_die_mp(ratchet, 1);
                        return;
                    }
                    break;
                case 0x6F:
                    if ((f32)hero_attack_table[ratchet->attack_record].end < ratchet->anim_frame) {
                        SetState_00656F28(ratchet, 0);
                    }
                    break;
                case 0x3: {
                    f32 x;
                    if ((((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 & hero_pad_button_for_mp(4, ratchet->player_index)) &&
                        ratchet->state_timer > 0 &&
                        (mp_player_settings.time[ratchet->player_index] != 2 || ratchet->item_in_hand == 3)) {
                        if (!DecEq_00656F28(ratchet->state_type, 0x14) &&
                            ((MpHeroMethods *)ratchet->vtable)->unk_44(ratchet) == 0) {
                            SetState_00656F28(ratchet, 1);
                            break;
                        }
                    }
                    if (ratchet->timer_320 == 0 &&
                        (((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A4 & hero_pad_button_for_mp(0x40, ratchet->player_index))) {
                        SetState_00656F28(ratchet, 7);
                        break;
                    }
                    if (ratchet->timer_320 == 0 && (((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 & hero_pad_button_for_mp(8, ratchet->player_index)) &&
                        !(pad_buttons_latest_mp(ratchet->pad) & 0x10)) {
                        SetState_00656F28(ratchet, 4);
                        break;
                    }
                    if (ratchet->air_frames >= 8 && ratchet->ground_distance > 0.3f) {
                        SetState_00656F28(ratchet, 6);
                        break;
                    }
                    if (ratchet->anim_flags & 2) {
                        SetState_00656F28(ratchet, 0);
                        break;
                    }
                    x = ratchet->stick_mag;
                    if (x > 0.2f && ratchet->timer_320 == 0) {
                        if (ratchet->ground_speed == 0.0f) {
                            ((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 0, 0, 0, 1);
                        } else if (x > 0.5f) {
                            SetState_00656F28(ratchet, 2);
                        }
                    }
                }
                    break;
                case 0x4: {
                    if ((((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 & hero_pad_button_for_mp(4, ratchet->player_index)) &&
                        ratchet->state_timer > 0 &&
                        (mp_player_settings.time[ratchet->player_index] != 2 || ratchet->item_in_hand == 3)) {
                        if (!DecEq_00656F28(ratchet->state_type, 0x14) &&
                            ((MpHeroMethods *)ratchet->vtable)->unk_44(ratchet) == 0) {
                            ((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 1, 0, 0, 1);
                            break;
                        }
                    }
                    if (ratchet->state_timer >= 0xA &&
                        (!(((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 & hero_pad_button_for_mp(8, ratchet->player_index)) ||
                         ratchet->timer_320 != 0)) {
                        ((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 0, 0, 0, 1);
                        hero_anim_set_mp(ratchet, hero_fire_sequence_mp(ratchet, 0), 0, 0, -2.0f);
                    } else {
                        if (ratchet->unk_378 != 0 && ratchet->frames_off_ground == 0) {
                            SetState_00656F28(ratchet, 0x78);
                            break;
                        }
                        if (hero_crouch_jump_check_mp(ratchet) == 0) {
                            if (pad_pressed_within(0x80, 0xC, 0, ratchet->pad) != 0 && ratchet->thrown == 0 &&
                                ratchet->item_in_hand == 0xA) {
                                if (ratchet->unk_251C != 0) {
                                    hero_drop_flag_mp(ratchet, 0);
                                } else {
                                    SetState_00656F28(ratchet, 0x15);
                                }
                            }
                            if (ratchet->air_frames >= 8 &&
                                (!DecEq_00656F28(ratchet->prev_state, 8) || ratchet->state_timer >= 0xC)) {
                                SetState_00656F28(ratchet, 6);
                            }
                        }
                    }
                }
                    break;
                case 0x2B:
                    if (!(((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 & ratchet->fire_button) &&
                        ratchet->state_timer >= 9) {
                        SetState_00656F28(ratchet, 0x2C);
                        ratchet->unk_15C4 = 0.0028000001f;
                        ratchet->gravity_15C0 = 0.0108f;
                    }
                    break;
                case 0x17:
                    if (ratchet->anim_frame > 13.5f) {
                        ((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 0x18, 0, 0, 1);
                    }
                    break;
                case 0x18:
                    if ((ratchet->anim_flags & 2) && ratchet->body_moby->cur_seq == 0x20) {
                        hero_anim_set_mp(ratchet, 0x21, 0, 0, 5.0f);
                    }
                    hero_stick_move_mp(ratchet, 0, 1.0f);
                    if (hero_ledge_search_mp(ratchet, &ratchet->position, &ratchet->rotation, 0) == 0) {
                        SetState_00656F28(ratchet, 6);
                        ratchet->timer_308 = 8;
                        break;
                    }
                    if ((ratchet->stick_mag > 0.5f &&
                         pad_pressed_within(hero_pad_button_for_mp(0x40, ratchet->player_index), 7, 0,
                                           ratchet->pad) != 0 &&
                         angle_between(ratchet->move_yaw, ratchet->rotation.z) > 2.3561945f) ||
                        (((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A4 & hero_pad_button_for_mp(8, ratchet->player_index))) {
                        SetState_00656F28(ratchet, 6);
                        ratchet->no_firing = 1;
                        ratchet->timer_308 = 8;
                        break;
                    }
                    if (pad_pressed_within(hero_pad_button_for_mp(0x40, ratchet->player_index), 0xE, 0,
                                          ratchet->pad) != 0) {
                        SetState_00656F28(ratchet, 0x1B);
                        break;
                    }
                    if (ratchet->stick_mag > 0.5f &&
                        angle_between(ratchet->move_yaw,
                                      angle_add(ratchet->rotation.z, 1.5707964f)) < 0.7853982f) {
                        if (Step_00656F28(ratchet, 1.5707964f) != 0) {
                            SetState_00656F28(ratchet, 0x19);
                            break;
                        }
                    } else if (ratchet->stick_mag > 0.5f &&
                               angle_between(ratchet->move_yaw,
                                             angle_add(ratchet->rotation.z, -1.5707964f)) < 0.7853982f) {
                        if (Step_00656F28(ratchet, -1.5707964f) != 0) {
                            SetState_00656F28(ratchet, 0x1A);
                            break;
                        }
                    }
                    break;
                case 0x19:
                case 0x1A:
                    St19_00656F28(ratchet);
                    break;
                case 0x78:
                    if (ratchet->is_local != 0 && ratchet->state_timer >= 0xFB) {
                        hero_take_damage_mp(ratchet, 0xF);
                        ((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 0x76, 0, 0, 0);
                        hero_die_mp(ratchet, 1);
                    }
                    if (ratchet->unk_378 == 0) {
                        if (ratchet->air_frames != 0) {
                            SetState_00656F28(ratchet, 6);
                        } else {
                            SetState_00656F28(ratchet, 0);
                        }
                    }
                    break;
                case 0x6:
                case 0x2C: {
                    s32 v;
                    if (Dec_00656F28(ratchet->substate) == 0 &&
                        (ratchet->state_timer >= 0xF || ratchet->ground_distance > 1.75f)) {
                        hero_anim_set_mp(ratchet, 0xB, 0, 0, 13.0f);
                        Set_00656F28(ratchet->substate, 1);
                        if (DecEq_00656F28(&ratchet->state, 0x2C)) {
                            ratchet->camera_request = 7;
                        } else {
                            ratchet->camera_request = 0;
                        }
                    }
                    if (ratchet->air_frames == 0) {
                        hero_landing_sound_mp(ratchet);
                        if (ratchet->outside_push.z < -0.18f) {
                            ratchet->outside_push.z = -0.18f;
                        }
                        if (ratchet->velocity.z < -0.18f) {
                            ratchet->velocity.z = -0.18f;
                        }
                        if ((u8)LeF_00656F28(ratchet->health, 0.0f)) {
                            SetState_00656F28(ratchet, 0x39);
                            break;
                        }
                        v = ratchet->unk_2CC == 0;
                        if (ratchet->state_timer >= 0x4B) {
                            if (((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 0, 0, 0, 1) != 0) {
                                hero_anim_set_mp(ratchet, 0xC, 4, 0, 5.0f);
                            }
                            if (v != 0) {
                                ratchet->timer_320 = 0x12;
                            }
                            func_L32_004FD190_00656F28(ratchet, 0xA, 4, 0, 1, 0.022f, 0.004f);
                        } else if (DecEq_00656F28(ratchet->substate, 1)) {
                            if (((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 0, 0, 0, 1) != 0) {
                                hero_anim_set_mp(ratchet, 0xC, 9, 0, -1.0f);
                            }
                            hero_set_up_component_mp(ratchet, &ratchet->momentum, &ratchet->momentum, 0.0f);
                            vec_clamp_length(&ratchet->momentum, 0.14000002f);
                            ratchet->timer_320 = 6;
                            if (DecEq_00656F28(ratchet->prev_state, 0x2C)) {
                                ratchet->timer_320 = 8;
                            }
                            if (v != 0 && ratchet->state_timer >= 0x2B) {
                                ratchet->timer_320 = 0xF;
                            }
                            func_L32_004FD190_00656F28(ratchet, 0xA, 2, 0, 1, 0.019f, 0.002f);
                        } else {
                            if (ratchet->stick_mag > 0.5f && ratchet->timer_320 == 0) {
                                ((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 2, 1, 0, 1);
                                func_L32_004FD190_00656F28(ratchet, 7, 2, 0, 1, 0.016f, 0.002f);
                            } else if (ratchet->flat_speed > 0.060000002f) {
                                if (((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 3, 0, 0, 1) != 0) {
                                    hero_anim_set_mp(ratchet, 6, 0, 0, 10.0f);
                                    vec_clamp_length(&ratchet->momentum, 0.15400001f);
                                }
                            } else {
                                ((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 0, 1, 0, 1);
                                func_L32_004FD190_00656F28(ratchet, 5, 2, 0, 1, 0.016f, 0.002f);
                            }
                        }
                    } else {
                        if (!(u8)LeF_00656F28(ratchet->health, 0.0f)) {
                            if ((s16)ratchet->stuck_frames >= 0x12) {
                                if (hero_try_jump_mp(ratchet, ratchet->timer_32C ? 1 : 5, 0) != 0) {
                                    break;
                                }
                                if (ratchet->is_local != 0) {
                                    vu0_v4 dir;
                                    vu0_v4 probe_end;
                                    s32 i;
                                    f32 x;

                                    for (i = 0; i < 10; i++) {
                                        mp_srand(ratchet->unk_44ED);
                                        if (i < 4) {
                                            x = (f32)i * 1.5707964f;
                                        } else {
                                            x = rand_angle_mp();
                                        }
                                        vec_rotate_axis(&dir, &ratchet->matrix_x, &ratchet->matrix_z, x);
                                        vec_set_length(&dir, &dir, 0.3f);
                                        vec_set_length(&probe_end, &dir, 0.75f);
                                        vec_add_ab(&probe_end, &probe_end, &ratchet->body_center);
                                        if (coll_line(&ratchet->body_center, &probe_end, 2, 0, 0) == 0) {
                                            vec_scale(&dir, &dir, -1.0f);
                                            ratchet->unk_15A0 = dir;
                                            break;
                                        }
                                    }
                                }
                            }
                            if (ratchet->ledge_found != 0) {
                                SetState_00656F28(ratchet, 0x17);
                            }
                        }
                    }
                }
                    break;
                case 0x76:
                    if (ratchet->state_timer >= 0x65) {
                        hero_die_mp(ratchet, 1);
                        return;
                    }
                    break;
                case 0x7:
                case 0x9:
                case 0xA:
                case 0xB:
                case 0xC:
                case 0xD:
                case 0xE:
                case 0xF:
                case 0x10:
                case 0x11:
                case 0x12:
                case 0x1B:
                case 0x38:
                case 0x68:
                case 0x70:
                case 0x83: {
                    s32 v;
                    s32 t;
                    s16 h;
                    s32 u;
                    s32 c;
                    s32 e;
                    s32 w;
                    if (ratchet->can_chain_flip != 0) {
                        s32 n = hero_flip_window(ratchet);

                        if (n > 0 && (ratchet->state_timer < n || ratchet->landed_frames != 0) && ratchet->ground_frames != 0) {
                            if (!DecEq_00656F28(&ratchet->state, 0xB) ||
                                pad_pressed_within(hero_pad_button_for_mp(0x40, ratchet->player_index), 6, 0,
                                                  ratchet->pad) != 0) {
                                v = 1;
                                if (DecEq_00656F28(&ratchet->state, 0x1B) || ratchet->landed_frames != 0) {
                                    if (pad_pressed_within(hero_pad_button_for_mp(0x40, ratchet->player_index), 6, 0,
                                                          ratchet->pad) == 0) {
                                        v = 0;
                                    }
                                }
                                if (mp_player_settings.time[ratchet->player_index] == 2) {
                                    if (ratchet->lockon_strafe_dir == 3) {
                                        v = 0;
                                    }
                                }
                                if (DecEq_00656F28(&ratchet->state, 0xB)) {
                                    if (ratchet->landed_frames == 0) {
                                        v = 0;
                                    }
                                }
                                if (v != 0 && pad_pressed_within(0x1F000, 4, 0, ratchet->pad) != 0 &&
                                    (((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 & hero_pad_button_for_mp(8, ratchet->player_index))) {
                                    SetState_00656F28(ratchet, 0xB);
                                    break;
                                }
                            }
                        }
                    }
                    if (DecEq_00656F28(&ratchet->state, 0x1B) && ratchet->state_timer >= 0x12 && ratchet->wall_probe_distance > 0.7f) {
                        ratchet->no_firing = 0;
                        ratchet->tilt_disabled = 0;
                    }
                    if (ratchet->jump_max_frames < ratchet->state_timer) {
                        if (ratchet->landed_frames == 0) {
                            SetState_00656F28(ratchet, 6);
                            break;
                        }
                    } else if (ratchet->landed_frames == 0 && (DecEq_00656F28(&ratchet->state, 0xA) || DecEq_00656F28(&ratchet->state, 0x10))) {
                        if (ratchet->wall_probe_distance < 0.9f && ratchet->wall_hit != 0 && vec_length(&ratchet->velocity) > 0.14000002f) {
                            f32 x = vec_length(&ratchet->outside_push);

                            if (x < vec_length(&ratchet->velocity) * 0.5f && ratchet->ledge_found == 0 &&
                                ratchet->ground_distance < 2.0f) {
                                SetState_00656F28(ratchet, 0x79);
                                break;
                            }
                        }
                    }
                    w = 0;
                    if (DecEq_00656F28(&ratchet->state, 0xE) && ratchet->anim_frame < 35.0f) {
                        w = 1;
                    }
                    h = ratchet->jump_push_frames;
                    t = ratchet->state_timer;
                    if (h < t) {
                        if (t == h + 1) {
                            if (ratchet->velocity_keys_active != 0) {
                                f32 x = (f32)(ratchet->velocity_keys_start_frame - t);

                                if (x > 0.0f) {
                                    hero_anim_speed_to_frame_mp(ratchet, ratchet->keyed_move_target_frame, x, ratchet->jump_anim_retime_scale, -1.0f);
                                }
                            } else if (!DecEq_00656F28(&ratchet->state, 0xE)) {
                                hero_jump_apex_mp(ratchet, &ratchet->position, &ratchet->velocity, &fall_ticks, ratchet->air_gravity);
                                hero_anim_speed_to_frame_mp(ratchet, ratchet->jump_peak_frame, (f32)fall_ticks, ratchet->jump_anim_retime_scale, -1.0f);
                                if (ratchet->anim_speed > 1.5f) {
                                    ratchet->anim_speed = 1.5f;
                                }
                            }
                            break;
                        }
                        if (ratchet->velocity_keys_active != 0 && t >= ratchet->velocity_keys_start_frame && t < ratchet->velocity_keys_end_frame) {
                            f32 x = (f32)(ratchet->keyed_anim_target_frame - ratchet->velocity_keys_start_frame);
                            if (x > 0.0f) {
                                hero_anim_speed_to_frame_mp(ratchet, ratchet->jump_peak_frame, x, ratchet->jump_anim_retime_scale, -1.0f);
                            }
                            break;
                        }
                        if (ratchet->in_water_frames == 1) {
                            hero_water_splash_mp(ratchet, 3, 0x18, 1);
                        }
                        if (ratchet->landed_frames != 0) {
                            ratchet->landed_frames++;
                        } else if (ratchet->air_frames == 0 && ratchet->past_jump_apex != 0 && w == 0) {
                            hero_landing_sound_mp(ratchet);
                            ratchet->landed_frames = 1;
                            if (ratchet->stick_mag < 0.2f && ratchet->ground_speed > 0.050000004f) {
                                ratchet->ground_speed = 0.050000004f;
                            }
                            func_L32_004FD190_00656F28(ratchet, 5, 2, 0, 1, 0.016f, 0.002f);
                            if (w == 0) {
                                s32 k = (s32)ratchet->jump_land_key + 2;

                                if (ratchet->anim_frame < ratchet->jump_land_frame - 1.5f) {
                                    hero_anim_set_mp(ratchet, hero_body_anim_id_mp(ratchet, moby->cur_seq), k, 0, 6.0f);
                                }
                            }
                        }
                        if (ratchet->landed_frames != 0) {
                            ratchet->anim_speed = 1.0f;
                        } else if (ratchet->past_jump_apex != 0) {
                            if (moby->cur_key < (s32)ratchet->jump_land_key) {
                                if (DecEq_00656F28(&ratchet->state, 0xE) && ratchet->anim_frame < 37.0f) {
                                    approach_float(&ratchet->anim_speed, 1.0f, 0.21600002f);
                                } else {
                                    ratchet->frames_to_land = hero_ticks_to_land_mp(ratchet, 60.0f, ratchet->air_gravity, -1.0f);
                                    hero_anim_speed_to_frame_mp(ratchet, ratchet->jump_land_frame, (f32)ratchet->frames_to_land,
                                                      ratchet->jump_anim_retime_scale, 0.28800002f);
                                }
                                if (w == 0) {
                                    s32 k = (s32)ratchet->jump_land_key + 2;

                                    if (ratchet->anim_speed > 1.8f) {
                                        hero_anim_set_mp(ratchet, hero_body_anim_id_mp(ratchet, moby->cur_seq), k, 0,
                                                          (f32)(ratchet->frames_to_land + 3));
                                    }
                                }
                                if (ratchet->anim_speed < 0.2f) {
                                    ratchet->anim_speed = 0.2f;
                                }
                                if (ratchet->anim_speed > 2.7f) {
                                    ratchet->anim_speed = 2.7f;
                                }
                            }
                            if (DecEq_00656F28(&ratchet->state, 9) && ratchet->jump_land_frame - ratchet->anim_frame > 6.0f &&
                                (hero_body_anim_id_mp(ratchet, moby->prev_seq) == 8 || hero_body_anim_id_mp(ratchet, moby->prev_seq) == 9) &&
                                moby->prev_seq == moby->cur_seq &&
                                ratchet->target_speed < mp_hero_state_tuning.unk_10[0] * 0.020000001f * 0.1f &&
                                ratchet->flat_speed < 0.050000004f) {
                                f32 x = 7.0f / ratchet->anim_speed;

                                if (x > 8.0f) {
                                    x = 8.0f;
                                }
                                hero_anim_set_mp(ratchet, 7, ((s32)ratchet->anim_frame + 4) / 2, 0, x);
                                Set_00656F28(&ratchet->state, 7);
                            }
                            if ((s32)ratchet->anim_frame == (s32)ratchet->jump_land_frame) {
                                ratchet->anim_speed = 0.0f;
                            }
                        }
                        if (ratchet->landed_frames != 0 && DecEq_00656F28(&ratchet->state, 0xA)) {
                            if (((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 3, 0, 0, 1) != 0) {
                                hero_anim_set_mp(ratchet, 5, 0, 0, -2.0f);
                                vec_scale(&ratchet->momentum, &ratchet->momentum, 0.8f);
                            }
                        } else if (ratchet->landed_frames != 0 && ratchet->unk_378 == 0 && ratchet->timer_320 == 0 &&
                                   pad_pressed_within(hero_pad_button_for_mp(0x40, ratchet->player_index), 7, 0,
                                                     ratchet->pad) != 0 &&
                                   ratchet->air_frames < 3) {
                            if (ratchet->lockon_strafing != 0 ||
                                (ratchet->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, ratchet->pad) != 0 &&
                                 hero_held_item_mp(ratchet) != 0xA)) {
                                if (!DecEq_00656F28(&ratchet->state, 0x10) && ratchet->stick_mag > 0.9f &&
                                    hero_push_direction_mp(ratchet) != 2 &&
                                    (mp_player_settings.time[ratchet->player_index] != 2 || ratchet->lockon_strafe_dir != 3)) {
                                    SetState_00656F28(ratchet, 0xB);
                                    break;
                                }
                            }
                            if (ratchet->target_speed > mp_hero_state_tuning.unk_04[0] &&
                                angle_between(ratchet->move_yaw, ratchet->rotation.z) < 1.0471976f &&
                                mp_hero_state_tuning.unk_10[0] * 0.020000001f * 0.85f < ratchet->flat_speed) {
                                SetState_00656F28(ratchet, 9);
                            } else {
                                SetState_00656F28(ratchet, 7);
                            }
                        } else {
                            if (ratchet->landed_frames >= 2 && !DecEq_00656F28(&ratchet->state, 0xA)) {
                                hero_ground_state_choose_mp(ratchet);
                            } else if (ratchet->past_jump_apex != 0 && ratchet->state_timer >= ((HeroL39UpdateStateMpRatchet *)ratchet)->unk_153A &&
                                       ratchet->ground_distance > ratchet->fall_start_distance) {
                                SetState_00656F28(ratchet, 6);
                            }
                            if (DecEq_00656F28(&ratchet->state, 0x10) && ratchet->state_timer >= 0x33 &&
                                ratchet->ground_distance > 1.5f) {
                                SetState_00656F28(ratchet, 6);
                                break;
                            }
                            e = 0;
                            if (DecEq_00656F28(&ratchet->state, 7) || DecEq_00656F28(&ratchet->state, 9) ||
                                DecEq_00656F28(&ratchet->state, 0x11)) {
                                e = 1;
                            }
                            if (DecB_00656F28(ratchet->unk_310) && ratchet->landed_frames == 0 && e != 0 &&
                                (!DecEq_00656F28(&ratchet->state, 0x11) || ratchet->state_timer >= 0x16)) {
                                u = 6;
                                /* the same value in both cases, on both discs (retail's movz) */
                                if (DecEq_00656F28(&ratchet->state, 0x11)) {
                                    u = 6;
                                }
                                if (pad_pressed_within(hero_pad_button_for_mp(0x40, ratchet->player_index), u, &press_age,
                                                      ratchet->pad) != 0 &&
                                    press_age < ratchet->state_timer) {
                                    SetState_00656F28(ratchet, 0x11);
                                    break;
                                }
                            }
                            if (DecEq_00656F28(&ratchet->state, 0xA) || DecEq_00656F28(&ratchet->state, 0x10)) {
                                if (ratchet->state_timer >= 0x16 && ratchet->on_no_walk_moby != 0) {
                                    ((HeroL39UpdateStateMpRatchet *)ratchet)->unk_1536 = 0x11;
                                }
                            }
                            /* retail evaluates a state test here whose body has no effect */
                            if (DecEq_00656F28(&ratchet->state, 0xD)) {
                                c = 0;
                            }
                            if (DecEq_00656F28(&ratchet->state, 0xE) && ratchet->ground_distance > 4.0f) {
                                if (ratchet->past_jump_apex == 0 && ratchet->anim_speed < 1.3f) {
                                    approach_float(&ratchet->anim_speed, 1.3f, 0.120000005f);
                                }
                                ((HeroL39UpdateStateMpRatchet *)ratchet)->unk_1536 = 0xE;
                            }
                            c = ratchet->state_timer - 4;
                            if (c <= 1) {
                                c = 2;
                            }
                            if (c >= 0x1A) {
                                c = 0x19;
                            }
                            if (!(*(unsigned long *)&ratchet->boost_jump_speed & ((unsigned long)0xFF0000FF << 32))) {
                                if (pad_pressed_within(hero_pad_button_for_mp(0x40, ratchet->player_index), c, 0,
                                                      ratchet->pad) != 0 ||
                                    DecEq_00656F28(&ratchet->state, 0xE) || DecEq_00656F28(&ratchet->state, 0xF) ||
                                    DecEq_00656F28(&ratchet->state, 0xD)) {
                                    if (!DecEq_00656F28(&ratchet->state, 0xE) && ratchet->firing == 0 &&
                                        (ratchet->unk_378 == 0 || !(ratchet->ground_distance < 0.4f)) && ratchet->can_double_jump != 0 &&
                                        ratchet->state_timer >= 0xD &&
                                        (ratchet->past_jump_apex == 0 ||
                                         (ratchet->ground_distance > 0.7f &&
                                          fabs_asm(hero_up_component_mp(ratchet, &ratchet->velocity)) < 0.11600001f))) {
                                        SetState_00656F28(ratchet, 0xE);
                                    }
                                }
                            }
                            if (ratchet->ledge_found != 0 && !DecEq_00656F28(&ratchet->state, 0xB)) {
                                SetState_00656F28(ratchet, 0x17);
                            }
                        }
                    }
                }
                    break;
                case 0x16:
                    if (ratchet->anim_frame > 12.5f && ratchet->air_frames != 0 && ratchet->ground_distance > 1.0f) {
                        SetState_00656F28(ratchet, 6);
                        break;
                    }
                    if (ratchet->state_timer >= 0x17) {
                        if ((u8)LeF_00656F28(ratchet->health, 0.0f)) {
                            SetState_00656F28(ratchet, 0x39);
                        } else if (ratchet->unk_2500 != 0) {
                            SetState_00656F28(ratchet, 0x1D);
                        } else {
                            ((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 0, 0, 0, 1);
                        }
                    }
                    break;
                case 0x8E:
                    if (ratchet->anim_flags & 2) {
                        hero_anim_set_mp(ratchet, 0x41, 0, 0, 2.0f);
                    }
                    if (ratchet->state_timer >= 0x33) {
                        hero_die_mp(ratchet, 0);
                    }
                    break;
                case 0x1:
                case 0x1D: {
                    u8 f;
                    u8 g;
                    u8 h;
                    s32 t;
                    if (ratchet->unk_24FE != 0) {
                        if (ratchet->anim_frame > 34.0f) {
                            ratchet->unk_24FE = 0;
                        }
                        if (ratchet->is_local != 0 && hero_anim_passed_frame_mp(ratchet, 32.0f) != 0) {
                            hero_throw_item_mp(ratchet);
                        }
                    } else {
                        if (hero_body_anim_id_mp(ratchet, moby->cur_seq) != hero_fire_sequence_mp(ratchet, 0) && (ratchet->anim_flags & 2)) {
                            f = 0;
                            if (ratchet->firing != 0 && ratchet->unk_1A05 != 0 &&
                                (ratchet->body_moby->cur_seq == ratchet->unk_2448 || ratchet->fire_layers != 0)) {
                                f = 1;
                            }
                            if (f == 0) {
                                ratchet->firing = 0;
                                if (ratchet->unk_24FD != 0) {
                                    hero_anim_set_mp(ratchet, 0xD, 0, 0, 7.0f);
                                } else {
                                    hero_anim_set_mp(ratchet, hero_fire_sequence_mp(ratchet, 0), 0, 0, -2.0f);
                                }
                            }
                        }
                        if (ratchet->unk_1A05 == 0 || ratchet->can_look != 0) {
                            if (ratchet->unk_24FD == 0 &&
                                (((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 & hero_pad_button_for_mp(8, ratchet->player_index)) &&
                                ratchet->timer_320 == 0) {
                                hero_anim_set_mp(ratchet, 0xD, 0, 0, 7.0f);
                                ratchet->unk_24FD = 1;
                                hero_count_crouch_near_players_mp((HeroL39UpdateStateView *)ratchet);
                            } else if (!(((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 &
                                         hero_pad_button_for_mp(8, ratchet->player_index))) {
                                g = ratchet->body_moby->cur_seq;
                                if (g != 0 && g != 3) {
                                    ratchet->unk_24FD = 0;
                                }
                            }
                        }
                        if (!(((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 & hero_pad_button_for_mp(4, ratchet->player_index))) {
                            if ((((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 & hero_pad_button_for_mp(8, ratchet->player_index)) &&
                                !(pad_buttons_latest_mp(ratchet->pad) & 0x10) && ratchet->timer_320 == 0) {
                                SetState_00656F28(ratchet, 4);
                            } else {
                                ((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 0, 0, 0, 1);
                                if (ratchet->firing == 0 || (hero_held_item_mp(ratchet) != 6 && hero_held_item_mp(ratchet) != 0xC)) {
                                    s32 k;

                                    t = hero_fire_sequence_mp(ratchet, 1);
                                    k = ratchet->body_moby->cur_seq == 0x1A ? 10 : 7;
                                    if (ratchet->body_moby->cur_seq != t) {
                                        hero_anim_set_mp(ratchet, t, 0, 0, (f32)k);
                                    }
                                }
                            }
                            D_001D6D98_sda = 0;
                        }
                    }
                }
                    break;
                case 0x1F:
                    if ((s32)ratchet->item_moby != 0 && ratchet->anim_changing == 0 && ratchet->anim_frame > 20.0f) {
                        ((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 0, 0, 0, 1);
                    }
                    break;
                case 0x22:
                    if (ratchet->anim_frame > 19.0f &&
                        pad_pressed_within(hero_pad_button_for_mp(0x40, ratchet->player_index), 9, 0, ratchet->pad) != 0) {
                        if (((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 & hero_pad_button_for_mp(8, ratchet->player_index)) {
                            hero_crouch_jump_check_mp(ratchet);
                        } else {
                            SetState_00656F28(ratchet, 7);
                        }
                    } else if (ratchet->anim_frame >= 21.0f) {
                        ((MpHeroMethods *)ratchet->vtable)->unk_34(ratchet, 0, 0, 0, 1);
                    }
                    break;
                }
            }
        }
    }
    if (old_state_type != Dec_00656F28(ratchet->state_type)) {
        hero_loop_sounds_stop_mp(ratchet);
    }
    if (old_substate != Dec_00656F28(ratchet->substate)) {
        ratchet->substate_frames = 0;
    }
    if (old_anim != moby->cur_seq) {
        ratchet->anim_frames_played = 0;
    }
}
/* localdecomp:end func_L39_00656F28 */
