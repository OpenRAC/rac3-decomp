#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/levels_records.h"
#include "structs/mp_hero.h"
#include "structs/shared_hero_records.h"
#include "structs/shared_audio_records.h"
#include "structs/hero.h"
#include "structs/hero_types.h"
#include "structs/globals_weapons.h"
#include "structs/globals_movie.h"
#include "structs/mp_match.h"
#include "structs/globals_vehicles.h"


/* localdecomp:start func_L39_00654650 */


extern u8 hero_value_decode_table_us[];
extern u8 hero_value_spare_handle_us[];
extern u8 hero_value16_decode_table_us[];
extern u8 hero_value16_spare_handle_us[];
extern u32 mp_menu_frame_count_us;
extern f32 level_death_height_l39_us;
extern u8 mp_request_slots_us[];
extern struct MpWeaponTable mp_weapon_table_us[];
extern struct MpPlayerSettings mp_player_settings_us;
extern s32 D_L39_00242B40;

extern s32 front_hud_widget_set_us(s32, s32, void *, void *, void *, s32, s32);
extern void mp_quick_select_open_us(void);
extern void quick_select_update_mp_us(void);
extern void quick_select_draw_mp_us(void);
extern s32 hero_take_hit_mp_us(void *, s32);
extern void func_L32_004F4E40_00654650(void *);
extern s32 hero_attack_input_mp_us(void *);
extern s32 hero_pending_state_22_start_mp_us(void *);
extern void hero_weapon_tap_check_mp_us(void *);
extern void hero_weapon_swap_mp(void *);
extern void hero_loop_sounds_stop_mp(void *);
extern s32 hero_pad_button_for_mp_us(s32, s32);
extern void hero_anim_clear_loop_mp(void *);
extern s32 hero_body_anim_id_mp(void *, s32);
extern s32 hero_fire_sequence_mp(void *, s32);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern void hero_fire_anim_stop_mp(void *);
extern s32 hero_weapon_upgraded_mp_us(void *, s32);
extern void hero_stick_move_mp(void *, s32, f32);
extern s32 hero_try_jump_mp_us(void *, s32, s32);
extern u32 pad_pressed_within(u32, s32, s32 *, void *);
extern s32 pad_buttons_latest_mp(void *);
extern s32 hero_strafe_facing_away_mp(void *, f32);
extern void hero_footstep_sound_mp(void *, s32, s32, s32, s32);
extern s32 timer_tick_short_us(void *);
extern void hero_die_mp_us(void *, s32);

/* Returns 0 for an empty handle. */
static __inline__ u32 Dec_00656F28(u8 *q) {
    MpProtectedBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Returns 1 when the protected value at handle equals value. */
static __inline__ s32 DecEq_00656F28(u8 *q, s32 v) {
    return Dec_00656F28(q) == v;
}

/* Reads a protected float: the same scheme as Dec_00656F28, returning the second word as a float.
   Returns 0 for an empty handle. */
static __inline__ f32 DecF_00656F28(u8 *q) {
    MpProtectedBuf buf;
    u32 a;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0.0f;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.f[1];
}

/* s16 value: step 3 over the 255-stride table, the high half divides the low one */
static __inline__ s16 Dec16_00656F28(u8 *q) {
    MpProtectedBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Picks the slot for the next write of a protected value: an empty handle takes a new number from
   the pool's counter, a used one is exchanged with the pool's spare slot. */
static __inline__ void Prep_00656F28(u8 *q) {
    s32 t;
    if (*q == 0) {
        *q = ++hero_value_decode_table_us[0];
    } else {
        t = *q;
        *q = hero_value_spare_handle_us[0];
        hero_value_spare_handle_us[0] = t;
    }
}

/* Writes a protected 16-bit value to the main pool, in a fresh slot. */
static __inline__ void Set16_00656F28(u8 *q, s16 v) {
    u8 *hk = q;
    MpProtectedBuf buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_00656F28(q);
    buf.h[2] = v;
    key = ((u32 *)hero_value_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 510];
    k = ((u32)q - *q) & 7;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    buf.w[0] = (u32)q ^ key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value_decode_table_us[m + ((k + i) & 7) * 255] = *d++;
    }
}

/* Returns 1 when the protected float at handle is at most limit. */
static __inline__ s32 LeF_00656F28(u8 *q, f32 v) {
    return DecF_00656F28(q) <= v;
}

static __inline__ s32 Busy_00656F28(u8 *s) {
    return DecEq_00656F28(s + 0x19E4, 1) || DecEq_00656F28(s + 0x19E4, 0x1D) ||
           s[0x24FE] != 0 || s[0x2500] != 0;
}

/* Changes the hero to the given state through his virtual change-state method, with arguments 1,
   0, 1. */
static __inline__ void SetState_00656F28(struct MpHero *s, s32 st) {
    (*(MpHeroMethods **)&s->vtable)->unk_34(s, st, 1, 0, 1);
}

#include "vu0.h"


__asm__(".extern D_001D5F30_sda_00654650, 4");
__asm__(".extern D_001D5BCC_sda_00654650, 4");
__asm__(".extern D_001D6D98_sda_00654650, 1");
__asm__(".extern D_L39_0024BC44, 4");
__asm__(".extern D_001DAA80_sda_00654650, 8");
__asm__(".extern D_001DAA90_sda_00654650, 8");
extern struct MpMatchSettings *D_001D5F30_sda_00654650;
extern s32 D_001D5BCC_sda_00654650;
extern s8 D_001D6D98_sda_00654650;
extern s32 mp_menu_frame_count_l39_us __attribute__((section(".sdata")));
extern u8 D_001DAA80_sda_00654650[8];
extern u8 D_001DAA90_sda_00654650[8];
extern struct HeroAttackRow hero_attack_table_l39_us[];
extern HeroL39UpdateStateMpHeroStateTuning mp_hero_state_tuning_us __attribute__((section(".sdata")));

extern s32 mp_profile_flag_test_us(void *, s32);
extern void help_show_mp_us(void *, s32);
extern void hero_help_tips_mp(void *);
extern void hero_respawn_mp(void *);
extern f32 hero_ticks_to_land_mp(void *, f32, f32, f32);
extern void hero_anim_speed_to_frame_mp(void *, f32, f32, f32, f32);
extern s32 hero_crouch_jump_check_mp_us(void *);
extern void hero_anim_exit_loop_mp_us(void *, s32);
extern s32 hero_ground_ahead_mp_us(void *);
extern s32 hero_held_item_mp(void *);
extern s32 hero_stand_fire_anim_start_mp_us(void *);
extern void vec_clamp_length_us(void *, f32);
extern void hero_walk_anim_update_mp_us(void *);
extern f32 vec_length_us(void *);
extern s32 hero_probe_forward_mp(void *, f32, f32, f32 *);
extern void vec_set_length_us(void *, void *, f32);
extern void fps_cam_reset(void *, void *, f32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern void *particle_spawn_jet_mp_us(void *, void *, void *, void *, s32);
extern void hero_play_sound_mp(void *, s32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 angle_between_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 hero_ledge_search_mp_us(void *, void *, void *, s32);
extern void hero_take_damage_mp_us(void *, s32);
extern void mp_srand_us(s32);
extern f32 func_L39_005B25C8_00654650(void);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern void hero_landing_sound_mp_us(void *);
extern void func_L32_004F9470_00654650(void *, s32, s32, s32, s32, f32, f32);
extern void hero_set_up_component_mp(void *, void *, void *, f32);
extern s32 hero_flip_window_us(void *);
extern f32 hero_jump_apex_mp(void *, void *, void *, s32 *, f32);
extern void hero_water_splash_mp_us(void *, s32, s32, s32);
extern f32 approach_float_us(void *, f32, f32);
extern s32 hero_push_direction_mp(void *);
extern void hero_ground_state_choose_mp_us(void *);
extern f32 hero_up_component_mp(void *, void *);
extern void hero_count_crouch_near_players_mp(HeroL39UpdateStateView *o);
extern s32 hero_anim_passed_frame_mp(void *, f32);
extern void hero_throw_item_mp_us(void *);
extern void hero_drop_flag_mp_us(void *, s32);


static __inline__ void Set_00656F28(u8 *q, u32 v) {
    u8 *hk = q;
    MpProtectedBuf buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_00656F28(q);
    key = ((u32 *)hero_value_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 510];
    k = ((u32)q - *q) & 7;
    buf.w[0] = (u32)q ^ key;
    buf.w[1] = v ^ key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table_us[m + ((k + i) & 7) * 255] = *d++;
    }
}

/* 16-bit flag in the 193-stride table, tested as a word */
static __inline__ s32 Dec3_00656F28(u8 *q) {
    MpProtectedBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_value16_decode_table_us[((k + i) & 7) * 193 + m];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.w[1];
}

/* Like Prep_00656F28, for the second pool (stride 193). */
static __inline__ void Prep3_00656F28(u8 *q) {
    s32 t;
    if (*q == 0) {
        *q = ++hero_value16_decode_table_us[0];
    } else {
        t = *q;
        *q = hero_value16_spare_handle_us[0];
        hero_value16_spare_handle_us[0] = t;
    }
}

/* Writes a protected 16-bit value to the second pool (stride 193), in a fresh slot. */
static __inline__ void Set3_00656F28(u8 *q, u32 v) {
    u8 *hk = q;
    MpProtectedBuf buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep3_00656F28(q);
    key = ((u32 *)hero_value16_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 386];
    k = ((u32)q - *q) & 7;
    buf.w[1] = ((v << 16) | v) ^ key;
    buf.w[0] = (u32)q ^ key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value16_decode_table_us[((k + i) & 7) * 193 + m] = *d++;
    }
}

/* 16-bit flag in the 255-stride table, tested as a word */
static __inline__ s32 DecB_00656F28(u8 *q) {
    MpProtectedBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.w[1];
}


/*
 * Resets the first-person camera at a point ahead of the hero, at the distance held, facing his
 * yaw.
 */
static __inline__ void Push_00656F28(struct MpHero *s) {
    vu0_v4 p;

    vec_set_length_us(&p, &s->matrix_z, s->look_eye_height);
    vec_add_ab(&p, &p, &s->position);
    fps_cam_reset(&s->look_cam_matrix, &p, s->rotation.z, 0.0f);
}

/* Tests the ledge 0.3 units to the side of the hero, in the direction of his yaw plus side_angle;
   non-zero when the test there succeeds. */
static __inline__ s32 Step_00656F28(struct MpHero *s, f32 a) {
    vu0_v4 v;

    v = s->position;
    v.x += fast_cos_us(angle_add_us(s->rotation.z, a)) * 0.3f;
    v.y += fast_sin_us(angle_add_us(s->rotation.z, a)) * 0.3f;
    return hero_ledge_search_mp_us(s, &v, &s->rotation, 0);
}

/* Per-frame logic for states 0x19 and 0x1A (probably shimmying left and right along a ledge):
   returns to hanging (0x18) at the end of an animation loop if the stick is released or turned
   away or the ledge ends, drops (6) on a jump press with the stick pulled back, and otherwise
   climbs (0x1B) on a jump press. */
static __inline__ void St19_00656F28(struct MpHero *s) {
    vu0_v4 v;
    f32 x;

    x = DEG_TO_RAD(90.0f);
    v = s->position;
    if (DecEq_00656F28(&s->state, 0x1A)) {
        x = -DEG_TO_RAD(90.0f);
    }
    v.x += fast_cos_us(angle_add_us(s->rotation.z, x)) * 0.3f;
    v.y += fast_sin_us(angle_add_us(s->rotation.z, x)) * 0.3f;
    hero_stick_move_mp(s, 0, 1.0f);
    if ((s->stick_mag < 0.5f ||
         angle_between_us(s->move_yaw, angle_add_us(s->rotation.z, x)) > DEG_TO_RAD(45.0f) ||
         hero_ledge_search_mp_us(s, &v, &s->rotation, 0) == 0) &&
        (s->anim_flags & 2)) {
        SetState_00656F28(s, 0x18);
        return;
    }
    if (s->stick_mag > 0.5f &&
        pad_pressed_within(hero_pad_button_for_mp_us(0x40, s->player_index), 9, 0,
                          s->pad) != 0 &&
        angle_between_us(s->move_yaw, s->rotation.z) > DEG_TO_RAD(135.0f)) {
        SetState_00656F28(s, 6);
        s->no_firing = 1;
        s->timer_308 = 0x28;
        return;
    }
    if (pad_pressed_within(hero_pad_button_for_mp_us(0x40, s->player_index), 9, 0,
                          s->pad) != 0) {
        SetState_00656F28(s, 0x1B);
    }
}

/* Per-frame state update of a multiplayer hero: handles death, falling below the level and
   opening the quick-select menu, then switches on the current state and changes it according to
   the pad, the time in the state and the surroundings. Finally clears per-state fields if the
   state type, substate or animation changed. */
void hero_l39_update_state_mp_us(struct MpHero *s) {
    u32 a;
    u32 b;
    struct CameraVehicleRecord *s23;
    u8 fp;
    s32 n30;
    s32 n34;

    s23 = (struct CameraVehicleRecord *)s->body_moby;
    a = Dec_00656F28(s->state_type);
    b = Dec_00656F28(s->substate);
    fp = s23->sequence;
    if (hero_take_hit_mp_us(s, 1) == 0) {
        func_L32_004F4E40_00654650(s);
        if ((u8)LeF_00656F28(s->health, 0.0f) &&
            (Dec_00656F28(&s->state) == 0 || DecEq_00656F28(&s->state, 2) ||
             DecEq_00656F28(&s->state, 0x7D))) {
            SetState_00656F28(s, 0x39);
        } else if (hero_attack_input_mp_us(s) == 0 && hero_pending_state_22_start_mp_us(s) == 0) {
            if ((((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A4 & 0x10) || (((struct MenuReadButtonsRepeatRecord *)s->pad)->pressed & 0x10)) {
                if (s->unk_46C != 2 && ((struct MpRequestSlots *)mp_request_slots_us)[s->player_index].unk_00 == 0 &&
                    mp_menu_frame_count_l39_us >= 8) {
                    u8 f = Busy_00656F28(s);
                    if (f == 0) {
                        if (!DecEq_00656F28(s->state_type, 0x14) && s->unk_1A13 == 0 &&
                            !(s->tilt_disabled != 0 && s->timer_30A == 0) &&
                            !(s->no_hold != 0 && s->timer_30A == 0)) {
                            if (s->timer_24A8 != 0) {
                                s->unk_24A4 = 0x1B;
                            } else {
                                s->unk_24A4 = 0xF;
                            }
                            front_hud_widget_set_us((s->local_player + 8) | 0x20, 0, mp_quick_select_open_us,
                                          quick_select_update_mp_us, quick_select_draw_mp_us, 0, 0);
                            s->unk_2514 = 360;
                        }
                    }
                }
            }
            hero_weapon_tap_check_mp_us(s);
            hero_weapon_swap_mp(s);
            if (s->position.z < level_death_height_l39_us && s->ground_distance > 2.0f && s->unk_1A15 == 0 &&
                !DecEq_00656F28(&s->state, 0x76) && !DecEq_00656F28(&s->state, 0x90)) {
                SetState_00656F28(s, 0x76);
            } else {
                switch (Dec_00656F28(&s->state)) {
                case 0x0: {
                    u8 f;
                    s32 v;
                    s32 t;
                    s16 h;
                    if ((((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A0 & hero_pad_button_for_mp_us(4, s->player_index)) &&
                        s->state_timer > 0 &&
                        (mp_player_settings_us.time[s->player_index] != 2 || s->item_in_hand == 3)) {
                        if (!DecEq_00656F28(s->state_type, 0x14) &&
                            ((MpHeroMethods *)s->vtable)->unk_44(s) == 0) {
                            SetState_00656F28(s, 1);
                            break;
                        }
                    }
                    hero_anim_clear_loop_mp(s);
                    s->lockon_strafe_back = 0;
                    if (hero_body_anim_id_mp(s, s23->sequence) != hero_fire_sequence_mp(s, 0)) {
                        if (s->anim_flags & 2) {
                            u8 k = 0;

                            if (s->firing != 0 && s->unk_1A05 != 0 &&
                                (((u8 *)s->body_moby)[0x43] == s->unk_2448 ||
                                 s->fire_layers != 0)) {
                                k = 1;
                            }
                            if (k == 0) {
                                s->firing = 0;
                                hero_anim_set_mp(s, hero_fire_sequence_mp(s, 0), 0, 0, -2.0f);
                            }
                        }
                    }
                    if (s->firing != 0 && s->anim_changing == 0 && s->unk_1A05 != 0 && s->wading == 0) {
                        t = -1;
                        if (s->unk_474 == 2) {
                            t = s->item_in_hand;
                        }
                        if (t != s->unk_244C) {
                            hero_fire_anim_stop_mp(s);
                        } else {
                            struct MpWeaponTable *e;

                            if (hero_weapon_upgraded_mp_us(s, t) != 0) {
                                e = &mp_weapon_table_us[mp_weapon_table_us[t].mp_weapon_index2];
                            } else {
                                e = &mp_weapon_table_us[t];
                            }
                            h = e->unk_0C;
                            if (((u8 *)s->body_moby)[0x43] != h) {
                                if (s->fire_layers != 0) {
                                    s->fire_layers_fade = 1;
                                }
                                s->unk_2448 = h;
                                hero_anim_set_mp(s, h, 0, 0, -4.0f);
                            }
                        }
                    }
                    hero_stick_move_mp(s, 0, 1.0f);
                    if (s->unk_378 != 0 && s->frames_off_ground == 0) {
                        SetState_00656F28(s, 0x78);
                    } else if (s->air_frames >= 5 && s->ground_distance > 0.4f) {
                        if (!DecEq_00656F28(s->prev_state, 8) || s->state_timer >= 0xF) {
                            SetState_00656F28(s, 6);
                        }
                    } else if (s->timer_320 == 0) {
                        v = 1;
                        if (DecEq_00656F28(s->prev_state, 1) || DecEq_00656F28(s->prev_state, 0x1D)) {
                            if (!(s->state_timer > 4)) {
                                v = 0;
                            }
                        }
                        if (v != 0 && s->magnet_mode != 1) {
                            if (hero_try_jump_mp_us(s, s->timer_32C ? 1 : 7, 0) != 0) {
                                break;
                            }
                        }
                        if (s->magnet_mode == 1 && D_L39_00242B40 == 0 &&
                            pad_pressed_within(hero_pad_button_for_mp_us(0x40, s->player_index), 7, 0,
                                              s->pad) != 0) {
                            SetState_00656F28(s, 0x70);
                            break;
                        }
                        if ((((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A0 & hero_pad_button_for_mp_us(8, s->player_index)) &&
                            !(pad_buttons_latest_mp(s->pad) & 0x10) && s->ground_frames != 0 &&
                            (((u8 *)s->body_moby)[0x43] != 0x1A || !(s->anim_frame < 108.0f))) {
                            SetState_00656F28(s, 4);
                            break;
                        }
                        if (DecEq_00656F28(s->prev_state, 1) || DecEq_00656F28(s->prev_state, 0x1D)) {
                            if (s->state_timer < 0x18 && s->magnet_mode != 1) {
                                hero_stick_move_mp(s, 0, 1.0f);
                            }
                        }
                        if (hero_strafe_facing_away_mp(s, DEG_TO_RAD(10.0f)) != 0 || s->stick_mag > 0.22f) {
                            f = s->ground_sound_class;
                            hero_footstep_sound_mp(s, f, 0, 0, 0x1E);
                            hero_footstep_sound_mp(s, f, 1, 0, 0x1E);
                            SetState_00656F28(s, 2);
                        }
                    }
                }
                    break;
                case 0x39:
                case 0x69:
                case 0x7F:
                case 0x81:
                    if ((s->anim_flags & 2) || s->anim_done != 0) {
                        if (s->timer_344 != 0) {
                            s->anim_speed = 0.0f;
                            s->anim_done = 1;
                            timer_tick_short_us(&s->timer_344);
                        } else {
                            hero_die_mp_us(s, 0);
                        }
                        return;
                    }
                    break;
                case 0x7E:
                    if (s->state_timer >= 0xDD) {
                        hero_die_mp_us(s, 1);
                        return;
                    }
                    break;
                case 0x90: {
                    if (s->is_local != 0) {
                        if (D_001D5F30_sda_00654650 != 0 && D_001D5F30_sda_00654650->options.nodes != 0 && D_001D5BCC_sda_00654650 % 10 < 6) {
                            if (mp_profile_flag_test_us(s, 0x24) == 0) {
                                help_show_mp_us(s, 0x24);
                            }
                        }
                        if (Dec16_00656F28(s->unk_31C) != 0) {
                            if (Dec16_00656F28(s->unk_31C) > 0) {
                                u8 *q = s->unk_31C;

                                s16 c = Dec16_00656F28(q);

                                Set16_00656F28(q, c - 1);
                            } else {
                                Set16_00656F28(s->unk_31C, 0);
                            }
                        } else if (((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A4 & 0x40) {
                            hero_help_tips_mp(s);
                            hero_respawn_mp(s);
                        }
                    }
                }
                    return;
                case 0x14: {
                    s32 t;
                    struct HeroStateRecord *r;
                    s32 k;
                    if (DecEq_00656F28(&s->state, 0x14)) {
                        s32 n = hero_ticks_to_land_mp(s, 60.0f, 0.036111112f, -1.0f);

                        k = 0x1A;
                        if (s->air_frames != 0 && n >= 0x10) {
                            s->anim_speed = 0.01f;
                        } else {
                            if (s->unk_1080 == 0.0f) {
                                s->anim_speed = 0.33f;
                            } else if (s->unk_1080 != 0.0f && s->air_frames != 0 && n != 0 &&
                                       (f32)k - s->anim_frame > 1.0f) {
                                hero_anim_speed_to_frame_mp(s, (f32)k, (f32)n, 0.5f, -1.0f);
                                if (s->ground_distance < 0.7f && s->anim_speed < 0.75f) {
                                    s->anim_speed = 0.75f;
                                }
                            } else if (s->air_frames == 0 && s->anim_frame < (f32)k) {
                                s->anim_speed = 2.0f;
                            } else {
                                s->anim_speed = 1.0f;
                            }
                        }
                    }
                    r = (struct HeroStateRecord *)&hero_attack_table_l39_us[s->attack_record];
                    t = ((s32)s->anim_frame - r->unk_0C) * 2;
                    if ((f32)r->unk_14 < s->anim_frame) {
                        if (s->anim_changing != 0) {
                            break;
                        }
                        if (pad_pressed_within(hero_pad_button_for_mp_us(0x40, s->player_index), t, 0,
                                              s->pad) != 0) {
                            if (!(((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A0 &
                                  hero_pad_button_for_mp_us(8, s->player_index))) {
                                SetState_00656F28(s, 7);
                                break;
                            }
                            if (hero_crouch_jump_check_mp_us(s) != 0) {
                                break;
                            }
                        }
                    }
                    if (s->anim_changing == 0 && (f32)r->unk_18 < s->anim_frame) {
                        ((MpHeroMethods *)s->vtable)->unk_34(s, 0, 0, 0, 1);
                    }
                }
                    break;
                case 0x13:
                case 0x15: {
                    s32 t;
                    struct HeroStateRecord *r;
                    r = (struct HeroStateRecord *)&hero_attack_table_l39_us[s->attack_record];
                    t = ((s32)s->anim_frame - r->unk_0C) * 2;
                    if (DecEq_00656F28(&s->state, 0x15)) {
                        t = 8;
                    }
                    if (s->unk_24FE == 0 && (f32)r->unk_14 < s->anim_frame &&
                        s->anim_changing == 0) {
                        if ((!DecEq_00656F28(&s->state, 0x15) || s->magnet_mode != 1) &&
                            pad_pressed_within(hero_pad_button_for_mp_us(0x40, s->player_index), t, 0,
                                              s->pad) != 0) {
                            if (!(((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A0 &
                                  hero_pad_button_for_mp_us(8, s->player_index))) {
                                SetState_00656F28(s, 7);
                                break;
                            }
                            if (hero_crouch_jump_check_mp_us(s) != 0) {
                                break;
                            }
                        }
                    }
                    if (s->anim_changing == 0 && s->anim_frame > 34.0f) {
                        if (s->unk_24FE != 0) {
                            SetState_00656F28(s, 1);
                            break;
                        }
                        if (s->stick_mag > 0.9f) {
                            ((MpHeroMethods *)s->vtable)->unk_34(s, 2, 0, 0, 1);
                            hero_anim_set_mp(s, 3, mp_hero_state_tuning_us.unk_18[Dec_00656F28(s->substate)], 0, 13.0f);
                            break;
                        }
                    }
                    if (s->anim_changing == 0 && (f32)r->unk_18 < s->anim_frame) {
                        if (s->stick_mag > 0.8f) {
                            SetState_00656F28(s, 2);
                            break;
                        }
                        if ((f32)(r->unk_18 + 5) < s->anim_frame || (s->anim_flags & 2)) {
                            ((MpHeroMethods *)s->vtable)->unk_34(s, 0, 0, 0, 1);
                        }
                        break;
                    }
                    if (DecEq_00656F28(&s->state, 0x15) && s->item_in_hand != 0xA) {
                        SetState_00656F28(s, 0);
                        break;
                    }
                    if (DecEq_00656F28(&s->state, 0x15) && s->state_timer >= 0x65 &&
                        s->queued_anim_frame < 0xD) {
                        hero_anim_exit_loop_mp_us(s, 2);
                        s->queued_anim_frame = 0xD;
                    }
                }
                    break;
                case 0x85:
                    if (s->anim_frame > 37.0f && s->anim_changing == 0) {
                        if (pad_pressed_within(hero_pad_button_for_mp_us(0x40, s->player_index), 7, 0,
                                              s->pad) != 0) {
                            if (!(((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A0 &
                                  hero_pad_button_for_mp_us(8, s->player_index))) {
                                SetState_00656F28(s, 7);
                                break;
                            }
                            if (hero_crouch_jump_check_mp_us(s) != 0) {
                                break;
                            }
                        }
                    }
                    if (s->anim_changing == 0 && s->anim_frame > 37.0f) {
                        ((MpHeroMethods *)s->vtable)->unk_34(s, 0, 0, 0, 1);
                        hero_anim_set_mp(s, hero_fire_sequence_mp(s, 0), 0, 0, 15.0f);
                        break;
                    }
                    if (DecEq_00656F28(&s->state, 0x15) && s->state_timer >= 0x65 &&
                        s->queued_anim_frame < 0xD) {
                        hero_anim_exit_loop_mp_us(s, 2);
                        s->queued_anim_frame = 0xD;
                    }
                    break;
                case 0x79:
                    if (s->anim_flags & 2) {
                        SetState_00656F28(s, 0);
                    }
                    break;
                case 0x2:
                case 0x2E:
                case 0x72: {
                    s32 t;
                    if (s->run_start_blending != 0 && (s23->unk_44 > 0.9f || s23->unk_42 != 0xFF)) {
                        s->run_start_blending = 0;
                    }
                    if (s->unk_378 != 0 && s->frames_off_ground == 0) {
                        SetState_00656F28(s, 0x78);
                        break;
                    }
                    if (s->air_frames >= 7) {
                        if ((!DecEq_00656F28(s->prev_state_type, 0x12) || s->firing_held == 0) &&
                            s->ground_distance > 1.35f && hero_ground_ahead_mp_us(s) == 0) {
                            SetState_00656F28(s, 6);
                            break;
                        }
                    }
                    t = s->timer_32C ? 1 : 9;
                    if (pad_pressed_within(hero_pad_button_for_mp_us(0x40, s->player_index), t, 0,
                                          s->pad) != 0 &&
                        !(s->air_frames >= 8 && (s16)s->stuck_frames == 0)) {
                        hero_stick_move_mp(s, 0, 1.0f);
                        if (hero_try_jump_mp_us(s, t, 1) == 0) {
                            if (s->stick_mag > 0.85f) {
                                if (s->lockon_strafing != 0 ||
                                    (s->look_cam_mode == 1 &&
                                     pad_pressed_within(0x28, 2, 0, s->pad) != 0 &&
                                     hero_held_item_mp(s) != 0xA)) {
                                    if (!DecEq_00656F28(&s->state, 0x10)) {
                                        SetState_00656F28(s, 7);
                                        break;
                                    }
                                }
                                SetState_00656F28(s, 9);
                            } else {
                                SetState_00656F28(s, 7);
                            }
                        }
                        break;
                    }
                    if (s->air_frames == 0) {
                        s32 n;

                        if (s->on_ice_ground == 0 ||
                            (s->flat_speed < 0.033333335f && s->ground_slope < DEG_TO_RAD(5.0f))) {
                            if ((((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A0 & hero_pad_button_for_mp_us(4, s->player_index)) &&
                                s->state_timer > 0 &&
                                (mp_player_settings_us.time[s->player_index] != 2 || s->item_in_hand == 3)) {
                                if (!DecEq_00656F28(s->state_type, 0x14) &&
                                    ((MpHeroMethods *)s->vtable)->unk_44(s) == 0) {
                                    SetState_00656F28(s, 1);
                                    break;
                                }
                            }
                        }
                        if ((((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A0 & hero_pad_button_for_mp_us(8, s->player_index)) &&
                            !(pad_buttons_latest_mp(s->pad) & 0x10)) {
                            SetState_00656F28(s, 4);
                            break;
                        }
                        n = hero_strafe_facing_away_mp(s, DEG_TO_RAD(2.0f));
                        if (DecEq_00656F28(&s->state, 2)) {
                            if ((s->stick_mag < 0.17f || s->timer_320 != 0) && n == 0 &&
                                (s->release_flag == 0 || fabs_asm(s->yaw_error) < DEG_TO_RAD(1.0f))) {
                                if (hero_stand_fire_anim_start_mp_us(s) == 0) {
                                    if (s->firing == 0 || s->unk_3FC >= 3) {
                                        if (((MpHeroMethods *)s->vtable)->unk_34(s, 0, 0, 0, 1) != 0) {
                                            vec_clamp_length_us(&s->momentum, 0.025000002f);
                                            if (s->ground_speed > 0.025000002f) {
                                                s->ground_speed = 0.025000002f;
                                            }
                                            hero_anim_set_mp(s, hero_fire_sequence_mp(s, 1), 0, 0, -1.0f);
                                        }
                                    } else {
                                        hero_walk_anim_update_mp_us(s);
                                    }
                                }
                            } else {
                                hero_walk_anim_update_mp_us(s);
                            }
                        }
                    }
                }
                    break;
                case 0x7D: {
                    u8 f;
                    f32 x;
                    f = 0;
                    if (s->magnet_mode != 0) {
                        f = 1;
                    }
                    if (s->state_timer >= 0x3D) {
                        f = 1;
                    }
                    if (s->firing != 0) {
                        f = 1;
                    }
                    if (f != 0) {
                        if (Dec3_00656F28(s->unk_1A26) != 0) {
                            s32 st = 1;

                            Set3_00656F28(s->unk_1A2C, st);
                        }
                        if (mp_player_settings_us.time[s->player_index] == 1) {
                            Push_00656F28(s);
                        }
                        /* returns func_L39_005F33E0's s32 (a tail call); retail's registers after it show it */
                ((s32 (*)(void *, s32, s32))hero_play_sound_mp)(s, 9, 0);
                        s->timer_320 = 0x1E;
                        ((MpHeroMethods *)s->vtable)->unk_34(s, 3, 0, 0, 1);
                        hero_anim_set_mp(s, 6, 4, 0, 11.0f);
                    } else {
                        vu0_v4 p0;
                        vu0_v4 p1;
                        vu0_v4 c;

                        if (s->wall_hit != 0) {
                            x = vec_length_us(&s->outside_push);
                            if (x < vec_length_us(&s->velocity) * 0.75f || hero_probe_forward_mp(s, 1.0f, 1.25f, 0) != 0) {
                                if (mp_player_settings_us.time[s->player_index] == 1) {
                                    vec_set_length_us(&p0, &s->matrix_z, s->look_eye_height);
                                    vec_add_ab(&p0, &p0, &s->position);
                                    fps_cam_reset(&s->look_cam_matrix, &p0, s->rotation.z, 0.0f);
                                }
                                SetState_00656F28(s, 0x79);
                                break;
                            }
                        }
                        *(vu0_q *)&c = 0;
                        c.x = -0.083333336f;
                        moby_point_position_us((void *)s->body_moby, 0x16, &p0);
                        moby_point_position_us((void *)s->body_moby, 0x17, &p1);
                        particle_spawn_jet_mp_us((void *)s->body_moby, &p0, &c, &D_001DAA80_sda_00654650, 1);
                        particle_spawn_jet_mp_us((void *)s->body_moby, &p0, &c, &D_001DAA90_sda_00654650, 1);
                        particle_spawn_jet_mp_us((void *)s->body_moby, &p1, &c, &D_001DAA80_sda_00654650, 1);
                        particle_spawn_jet_mp_us((void *)s->body_moby, &p1, &c, &D_001DAA90_sda_00654650, 1);
                    }
                    }
                    break;
                case 0x64:
                    if (vec_distance_xy_us(&s->position, &s->target_pose) < 0.2f) {
                        if (s->full_speed < 0.045f &&
                            angle_between_us(s->rotation.z, s->target_pose.w) < DEG_TO_RAD(2.0f)) {
                            SetState_00656F28(s, 0x66);
                        }
                    } else {
                        hero_walk_anim_update_mp_us(s);
                    }
                    break;
                case 0x65:
                    if (s->anim_flags & 2) {
                        SetState_00656F28(s, 0x64);
                    }
                    break;
                case 0x66:
                    if (s->unk_13D4 == 0) {
                        if ((s->anim_flags & 2) || s->unk_13D0 != 0) {
                            ((MpHeroMethods *)s->vtable)->unk_34(s, 0, 1, 0, 1);
                        }
                        if (s->unk_13D4 == 0 && vec_distance_xy_us(&s->position, &s->target_pose) > 0.2f) {
                            SetState_00656F28(s, 0x64);
                        }
                    }
                    break;
                case 0x7A:
                    if (s->position.z < s->quicksand_height - 1.2f || s->state_timer >= 0x97) {
                        hero_die_mp_us(s, 1);
                        return;
                    }
                    break;
                case 0x6F:
                    if ((f32)hero_attack_table_l39_us[s->attack_record].end < s->anim_frame) {
                        SetState_00656F28(s, 0);
                    }
                    break;
                case 0x3: {
                    f32 x;
                    if ((((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A0 & hero_pad_button_for_mp_us(4, s->player_index)) &&
                        s->state_timer > 0 &&
                        (mp_player_settings_us.time[s->player_index] != 2 || s->item_in_hand == 3)) {
                        if (!DecEq_00656F28(s->state_type, 0x14) &&
                            ((MpHeroMethods *)s->vtable)->unk_44(s) == 0) {
                            SetState_00656F28(s, 1);
                            break;
                        }
                    }
                    if (s->timer_320 == 0 &&
                        (((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A4 & hero_pad_button_for_mp_us(0x40, s->player_index))) {
                        SetState_00656F28(s, 7);
                        break;
                    }
                    if (s->timer_320 == 0 && (((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A0 & hero_pad_button_for_mp_us(8, s->player_index)) &&
                        !(pad_buttons_latest_mp(s->pad) & 0x10)) {
                        SetState_00656F28(s, 4);
                        break;
                    }
                    if (s->air_frames >= 9 && s->ground_distance > 0.3f) {
                        SetState_00656F28(s, 6);
                        break;
                    }
                    if (s->anim_flags & 2) {
                        SetState_00656F28(s, 0);
                        break;
                    }
                    x = s->stick_mag;
                    if (x > 0.2f && s->timer_320 == 0) {
                        if (s->ground_speed == 0.0f) {
                            ((MpHeroMethods *)s->vtable)->unk_34(s, 0, 0, 0, 1);
                        } else if (x > 0.5f) {
                            SetState_00656F28(s, 2);
                        }
                    }
                }
                    break;
                case 0x4: {
                    if ((((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A0 & hero_pad_button_for_mp_us(4, s->player_index)) &&
                        s->state_timer > 0 &&
                        (mp_player_settings_us.time[s->player_index] != 2 || s->item_in_hand == 3)) {
                        if (!DecEq_00656F28(s->state_type, 0x14) &&
                            ((MpHeroMethods *)s->vtable)->unk_44(s) == 0) {
                            ((MpHeroMethods *)s->vtable)->unk_34(s, 1, 0, 0, 1);
                            break;
                        }
                    }
                    if (s->state_timer >= 0xC &&
                        (!(((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A0 & hero_pad_button_for_mp_us(8, s->player_index)) ||
                         s->timer_320 != 0)) {
                        ((MpHeroMethods *)s->vtable)->unk_34(s, 0, 0, 0, 1);
                        hero_anim_set_mp(s, hero_fire_sequence_mp(s, 0), 0, 0, -2.0f);
                    } else {
                        if (s->unk_378 != 0 && s->frames_off_ground == 0) {
                            SetState_00656F28(s, 0x78);
                            break;
                        }
                        if (hero_crouch_jump_check_mp_us(s) == 0) {
                            if (pad_pressed_within(0x80, 0xF, 0, s->pad) != 0 && s->thrown == 0 &&
                                s->item_in_hand == 0xA) {
                                if (s->unk_251C != 0) {
                                    hero_drop_flag_mp_us(s, 0);
                                } else {
                                    SetState_00656F28(s, 0x15);
                                }
                            }
                            if (s->air_frames >= 9 &&
                                (!DecEq_00656F28(s->prev_state, 8) || s->state_timer >= 0xF)) {
                                SetState_00656F28(s, 6);
                            }
                        }
                    }
                }
                    break;
                case 0x2B:
                    if (!(((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A0 & s->fire_button) &&
                        s->state_timer >= 0xB) {
                        SetState_00656F28(s, 0x2C);
                        s->unk_15C4 = 0.0019444445f;
                        s->gravity_15C0 = 0.0075000003f;
                    }
                    break;
                case 0x17:
                    if (s->anim_frame > 13.5f) {
                        ((MpHeroMethods *)s->vtable)->unk_34(s, 0x18, 0, 0, 1);
                    }
                    break;
                case 0x18:
                    if ((s->anim_flags & 2) && ((u8 *)s->body_moby)[0x43] == 0x20) {
                        hero_anim_set_mp(s, 0x21, 0, 0, 6.0f);
                    }
                    hero_stick_move_mp(s, 0, 1.0f);
                    if (hero_ledge_search_mp_us(s, &s->position, &s->rotation, 0) == 0) {
                        SetState_00656F28(s, 6);
                        s->timer_308 = 0xA;
                        break;
                    }
                    if ((s->stick_mag > 0.5f &&
                         pad_pressed_within(hero_pad_button_for_mp_us(0x40, s->player_index), 9, 0,
                                           s->pad) != 0 &&
                         angle_between_us(s->move_yaw, s->rotation.z) > DEG_TO_RAD(135.0f)) ||
                        (((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A4 & hero_pad_button_for_mp_us(8, s->player_index))) {
                        SetState_00656F28(s, 6);
                        s->no_firing = 1;
                        s->timer_308 = 0xA;
                        break;
                    }
                    if (pad_pressed_within(hero_pad_button_for_mp_us(0x40, s->player_index), 0x11, 0,
                                          s->pad) != 0) {
                        SetState_00656F28(s, 0x1B);
                        break;
                    }
                    if (s->stick_mag > 0.5f &&
                        angle_between_us(s->move_yaw,
                                      angle_add_us(s->rotation.z, DEG_TO_RAD(90.0f))) < DEG_TO_RAD(45.0f)) {
                        if (Step_00656F28(s, DEG_TO_RAD(90.0f)) != 0) {
                            SetState_00656F28(s, 0x19);
                            break;
                        }
                    } else if (s->stick_mag > 0.5f &&
                               angle_between_us(s->move_yaw,
                                             angle_add_us(s->rotation.z, -DEG_TO_RAD(90.0f))) < DEG_TO_RAD(45.0f)) {
                        if (Step_00656F28(s, -DEG_TO_RAD(90.0f)) != 0) {
                            SetState_00656F28(s, 0x1A);
                            break;
                        }
                    }
                    break;
                case 0x19:
                case 0x1A:
                    St19_00656F28(s);
                    break;
                case 0x78:
                    if (s->is_local != 0 && s->state_timer >= 0x12D) {
                        hero_take_damage_mp_us(s, 0xF);
                        ((MpHeroMethods *)s->vtable)->unk_34(s, 0x76, 0, 0, 0);
                        hero_die_mp_us(s, 1);
                    }
                    if (s->unk_378 == 0) {
                        if (s->air_frames != 0) {
                            SetState_00656F28(s, 6);
                        } else {
                            SetState_00656F28(s, 0);
                        }
                    }
                    break;
                case 0x6:
                case 0x2C: {
                    s32 v;
                    if (Dec_00656F28(s->substate) == 0 &&
                        (s->state_timer >= 0x12 || s->ground_distance > 1.75f)) {
                        hero_anim_set_mp(s, 0xB, 0, 0, 16.0f);
                        Set_00656F28(s->substate, 1);
                        if (DecEq_00656F28(&s->state, 0x2C)) {
                            s->camera_request = 7;
                        } else {
                            s->camera_request = 0;
                        }
                    }
                    if (s->air_frames == 0) {
                        hero_landing_sound_mp_us(s);
                        if (s->outside_push.z < -0.15f) {
                            s->outside_push.z = -0.15f;
                        }
                        if (s->velocity.z < -0.15f) {
                            s->velocity.z = -0.15f;
                        }
                        if ((u8)LeF_00656F28(s->health, 0.0f)) {
                            SetState_00656F28(s, 0x39);
                            break;
                        }
                        v = s->unk_2CC == 0;
                        if (s->state_timer >= 0x5A) {
                            if (((MpHeroMethods *)s->vtable)->unk_34(s, 0, 0, 0, 1) != 0) {
                                hero_anim_set_mp(s, 0xC, 4, 0, 6.0f);
                            }
                            if (v != 0) {
                                s->timer_320 = 0x16;
                            }
                            func_L32_004F9470_00654650(s, 0xA, 4, 0, 1, 0.022f, 0.004f);
                        } else if (DecEq_00656F28(s->substate, 1)) {
                            if (((MpHeroMethods *)s->vtable)->unk_34(s, 0, 0, 0, 1) != 0) {
                                hero_anim_set_mp(s, 0xC, 9, 0, -1.0f);
                            }
                            hero_set_up_component_mp(s, &s->momentum, &s->momentum, 0.0f);
                            vec_clamp_length_us(&s->momentum, 0.116666675f);
                            s->timer_320 = 7;
                            if (DecEq_00656F28(s->prev_state, 0x2C)) {
                                s->timer_320 = 0xA;
                            }
                            if (v != 0 && s->state_timer >= 0x33) {
                                s->timer_320 = 0x12;
                            }
                            func_L32_004F9470_00654650(s, 0xA, 2, 0, 1, 0.019f, 0.002f);
                        } else {
                            if (s->stick_mag > 0.5f && s->timer_320 == 0) {
                                ((MpHeroMethods *)s->vtable)->unk_34(s, 2, 1, 0, 1);
                                func_L32_004F9470_00654650(s, 7, 2, 0, 1, 0.016f, 0.002f);
                            } else if (s->flat_speed > 0.050000004f) {
                                if (((MpHeroMethods *)s->vtable)->unk_34(s, 3, 0, 0, 1) != 0) {
                                    hero_anim_set_mp(s, 6, 0, 0, 12.0f);
                                    vec_clamp_length_us(&s->momentum, 0.12833333f);
                                }
                            } else {
                                ((MpHeroMethods *)s->vtable)->unk_34(s, 0, 1, 0, 1);
                                func_L32_004F9470_00654650(s, 5, 2, 0, 1, 0.016f, 0.002f);
                            }
                        }
                    } else {
                        if (!(u8)LeF_00656F28(s->health, 0.0f)) {
                            if ((s16)s->stuck_frames >= 0x15) {
                                if (hero_try_jump_mp_us(s, s->timer_32C ? 1 : 6, 0) != 0) {
                                    break;
                                }
                                if (s->is_local != 0) {
                                    vu0_v4 v0;
                                    vu0_v4 v1;
                                    s32 i;
                                    f32 x;

                                    for (i = 0; i < 10; i++) {
                                        mp_srand_us(s->unk_44ED);
                                        if (i < 4) {
                                            x = (f32)i * 1.5707964f;
                                        } else {
                                            x = func_L39_005B25C8_00654650();
                                        }
                                        vec_rotate_axis_us(&v0, &s->matrix_x, &s->matrix_z, x);
                                        vec_set_length_us(&v0, &v0, 0.3f);
                                        vec_set_length_us(&v1, &v0, 0.75f);
                                        vec_add_ab(&v1, &v1, &s->body_center);
                                        if (coll_line_us(&s->body_center, &v1, 2, 0, 0) == 0) {
                                            vec_scale_us(&v0, &v0, -1.0f);
                                            s->unk_15A0 = v0;
                                            break;
                                        }
                                    }
                                }
                            }
                            if (s->ledge_found != 0) {
                                SetState_00656F28(s, 0x17);
                            }
                        }
                    }
                }
                    break;
                case 0x76:
                    if (s->state_timer >= 0x79) {
                        hero_die_mp_us(s, 1);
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
                    if (s->can_chain_flip != 0) {
                        s32 n = hero_flip_window_us(s);

                        if (n > 0 && (s->state_timer < n || s->landed_frames != 0) && s->ground_frames != 0) {
                            if (!DecEq_00656F28(&s->state, 0xB) ||
                                pad_pressed_within(hero_pad_button_for_mp_us(0x40, s->player_index), 7, 0,
                                                  s->pad) != 0) {
                                v = 1;
                                if (DecEq_00656F28(&s->state, 0x1B) || s->landed_frames != 0) {
                                    if (pad_pressed_within(hero_pad_button_for_mp_us(0x40, s->player_index), 7, 0,
                                                          s->pad) == 0) {
                                        v = 0;
                                    }
                                }
                                if (mp_player_settings_us.time[s->player_index] == 2) {
                                    if (s->lockon_strafe_dir == 3) {
                                        v = 0;
                                    }
                                }
                                if (DecEq_00656F28(&s->state, 0xB)) {
                                    if (s->landed_frames == 0) {
                                        v = 0;
                                    }
                                }
                                if (v != 0 && pad_pressed_within(0x1F000, 5, 0, s->pad) != 0 &&
                                    (((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A0 & hero_pad_button_for_mp_us(8, s->player_index))) {
                                    SetState_00656F28(s, 0xB);
                                    break;
                                }
                            }
                        }
                    }
                    if (DecEq_00656F28(&s->state, 0x1B) && s->state_timer >= 0x15 && s->wall_probe_distance > 0.7f) {
                        s->no_firing = 0;
                        s->tilt_disabled = 0;
                    }
                    if (s->jump_max_frames < s->state_timer) {
                        if (s->landed_frames == 0) {
                            SetState_00656F28(s, 6);
                            break;
                        }
                    } else if (s->landed_frames == 0 && (DecEq_00656F28(&s->state, 0xA) || DecEq_00656F28(&s->state, 0x10))) {
                        if (s->wall_probe_distance < 0.9f && s->wall_hit != 0 && vec_length_us(&s->velocity) > 0.116666675f) {
                            f32 x = vec_length_us(&s->outside_push);

                            if (x < vec_length_us(&s->velocity) * 0.5f && s->ledge_found == 0 &&
                                s->ground_distance < 2.0f) {
                                SetState_00656F28(s, 0x79);
                                break;
                            }
                        }
                    }
                    w = 0;
                    if (DecEq_00656F28(&s->state, 0xE) && s->anim_frame < 35.0f) {
                        w = 1;
                    }
                    h = s->jump_push_frames;
                    t = s->state_timer;
                    if (h < t) {
                        if (t == h + 1) {
                            if (s->velocity_keys_active != 0) {
                                f32 x = (f32)(s->velocity_keys_start_frame - t);

                                if (x > 0.0f) {
                                    hero_anim_speed_to_frame_mp(s, s->keyed_move_target_frame, x, s->jump_anim_retime_scale, -1.0f);
                                }
                            } else if (!DecEq_00656F28(&s->state, 0xE)) {
                                hero_jump_apex_mp(s, &s->position, &s->velocity, &n30, s->air_gravity);
                                hero_anim_speed_to_frame_mp(s, s->jump_peak_frame, (f32)n30, s->jump_anim_retime_scale, -1.0f);
                                if (s->anim_speed > 1.5f) {
                                    s->anim_speed = 1.5f;
                                }
                            }
                            break;
                        }
                        if (s->velocity_keys_active != 0 && t >= s->velocity_keys_start_frame && t < s->velocity_keys_end_frame) {
                            f32 x = (f32)(s->keyed_anim_target_frame - s->velocity_keys_start_frame);
                            if (x > 0.0f) {
                                hero_anim_speed_to_frame_mp(s, s->jump_peak_frame, x, s->jump_anim_retime_scale, -1.0f);
                            }
                            break;
                        }
                        if (s->in_water_frames == 1) {
                            hero_water_splash_mp_us(s, 3, 0x18, 1);
                        }
                        if (s->landed_frames != 0) {
                            s->landed_frames++;
                        } else if (s->air_frames == 0 && s->past_jump_apex != 0 && w == 0) {
                            hero_landing_sound_mp_us(s);
                            s->landed_frames = 1;
                            if (s->stick_mag < 0.2f && s->ground_speed > 0.041666668f) {
                                s->ground_speed = 0.041666668f;
                            }
                            func_L32_004F9470_00654650(s, 5, 2, 0, 1, 0.016f, 0.002f);
                            if (w == 0) {
                                s32 k = (s32)s->jump_land_key + 2;

                                if (s->anim_frame < s->jump_land_frame - 1.5f) {
                                    hero_anim_set_mp(s, hero_body_anim_id_mp(s, s23->sequence), k, 0, 7.0f);
                                }
                            }
                        }
                        if (s->landed_frames != 0) {
                            s->anim_speed = 1.0f;
                        } else if (s->past_jump_apex != 0) {
                            if (s23->unk_41 < (s32)s->jump_land_key) {
                                if (DecEq_00656F28(&s->state, 0xE) && s->anim_frame < 37.0f) {
                                    approach_float_us(&s->anim_speed, 1.0f, 0.15f);
                                } else {
                                    s->frames_to_land = hero_ticks_to_land_mp(s, 60.0f, s->air_gravity, -1.0f);
                                    hero_anim_speed_to_frame_mp(s, s->jump_land_frame, (f32)s->frames_to_land,
                                                      s->jump_anim_retime_scale, 0.2f);
                                }
                                if (w == 0) {
                                    s32 k = (s32)s->jump_land_key + 2;

                                    if (s->anim_speed > 1.8f) {
                                        hero_anim_set_mp(s, hero_body_anim_id_mp(s, s23->sequence), k, 0,
                                                          (f32)(s->frames_to_land + 3));
                                    }
                                }
                                if (s->anim_speed < 0.2f) {
                                    s->anim_speed = 0.2f;
                                }
                                if (s->anim_speed > 2.7f) {
                                    s->anim_speed = 2.7f;
                                }
                            }
                            if (DecEq_00656F28(&s->state, 9) && s->jump_land_frame - s->anim_frame > 6.0f &&
                                (hero_body_anim_id_mp(s, s23->unk_42) == 8 || hero_body_anim_id_mp(s, s23->unk_42) == 9) &&
                                s23->unk_42 == s23->sequence &&
                                s->target_speed < mp_hero_state_tuning_us.unk_10[0] * NTSC_FRAME_TIME * 0.1f &&
                                s->flat_speed < 0.041666668f) {
                                f32 x = 9.0f / s->anim_speed;

                                if (x > 10.0f) {
                                    x = 10.0f;
                                }
                                hero_anim_set_mp(s, 7, ((s32)s->anim_frame + 4) / 2, 0, x);
                                Set_00656F28(&s->state, 7);
                            }
                            if ((s32)s->anim_frame == (s32)s->jump_land_frame) {
                                s->anim_speed = 0.0f;
                            }
                        }
                        if (s->landed_frames != 0 && DecEq_00656F28(&s->state, 0xA)) {
                            if (((MpHeroMethods *)s->vtable)->unk_34(s, 3, 0, 0, 1) != 0) {
                                hero_anim_set_mp(s, 5, 0, 0, -2.0f);
                                vec_scale_us(&s->momentum, &s->momentum, 0.8f);
                            }
                        } else if (s->landed_frames != 0 && s->unk_378 == 0 && s->timer_320 == 0 &&
                                   pad_pressed_within(hero_pad_button_for_mp_us(0x40, s->player_index), 8, 0,
                                                     s->pad) != 0 &&
                                   s->air_frames < 4) {
                            if (s->lockon_strafing != 0 ||
                                (s->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, s->pad) != 0 &&
                                 hero_held_item_mp(s) != 0xA)) {
                                if (!DecEq_00656F28(&s->state, 0x10) && s->stick_mag > 0.9f &&
                                    hero_push_direction_mp(s) != 2 &&
                                    (mp_player_settings_us.time[s->player_index] != 2 || s->lockon_strafe_dir != 3)) {
                                    SetState_00656F28(s, 0xB);
                                    break;
                                }
                            }
                            if (s->target_speed > mp_hero_state_tuning_us.unk_04[0] &&
                                angle_between_us(s->move_yaw, s->rotation.z) < 1.0471976f &&
                                mp_hero_state_tuning_us.unk_10[0] * NTSC_FRAME_TIME * 0.85f < s->flat_speed) {
                                SetState_00656F28(s, 9);
                            } else {
                                SetState_00656F28(s, 7);
                            }
                        } else {
                            if (s->landed_frames >= 2 && !DecEq_00656F28(&s->state, 0xA)) {
                                hero_ground_state_choose_mp_us(s);
                            } else if (s->past_jump_apex != 0 && s->state_timer >= ((HeroL39UpdateStateMpRatchet *)s)->unk_153A &&
                                       s->ground_distance > s->fall_start_distance) {
                                SetState_00656F28(s, 6);
                            }
                            if (DecEq_00656F28(&s->state, 0x10) && s->state_timer >= 0x3D &&
                                s->ground_distance > 1.5f) {
                                SetState_00656F28(s, 6);
                                break;
                            }
                            e = 0;
                            if (DecEq_00656F28(&s->state, 7) || DecEq_00656F28(&s->state, 9) ||
                                DecEq_00656F28(&s->state, 0x11)) {
                                e = 1;
                            }
                            if (DecB_00656F28(s->unk_310) && s->landed_frames == 0 && e != 0 &&
                                (!DecEq_00656F28(&s->state, 0x11) || s->state_timer >= 0x1A)) {
                                u = 7;
                                /* the same value in both cases, on both discs (retail's movz) */
                                if (DecEq_00656F28(&s->state, 0x11)) {
                                    u = 7;
                                }
                                if (pad_pressed_within(hero_pad_button_for_mp_us(0x40, s->player_index), u, &n34,
                                                      s->pad) != 0 &&
                                    n34 < s->state_timer) {
                                    SetState_00656F28(s, 0x11);
                                    break;
                                }
                            }
                            if (DecEq_00656F28(&s->state, 0xA) || DecEq_00656F28(&s->state, 0x10)) {
                                if (s->state_timer >= 0x1A && s->on_no_walk_moby != 0) {
                                    ((HeroL39UpdateStateMpRatchet *)s)->unk_1536 = 0x14;
                                }
                            }
                            /* retail evaluates a state test here whose body has no effect */
                            if (DecEq_00656F28(&s->state, 0xD)) {
                                c = 0;
                            }
                            if (DecEq_00656F28(&s->state, 0xE) && s->ground_distance > 4.0f) {
                                if (s->past_jump_apex == 0 && s->anim_speed < 1.3f) {
                                    approach_float_us(&s->anim_speed, 1.3f, 0.1f);
                                }
                                ((HeroL39UpdateStateMpRatchet *)s)->unk_1536 = 0x11;
                            }
                            c = s->state_timer - 4;
                            if (c <= 1) {
                                c = 2;
                            }
                            if (c >= 0x1F) {
                                c = 0x1E;
                            }
                            if (!(*(unsigned long *)&s->boost_jump_speed & ((unsigned long)0xFF0000FF << 32))) {
                                if (pad_pressed_within(hero_pad_button_for_mp_us(0x40, s->player_index), c, 0,
                                                      s->pad) != 0 ||
                                    DecEq_00656F28(&s->state, 0xE) || DecEq_00656F28(&s->state, 0xF) ||
                                    DecEq_00656F28(&s->state, 0xD)) {
                                    if (!DecEq_00656F28(&s->state, 0xE) && s->firing == 0 &&
                                        (s->unk_378 == 0 || !(s->ground_distance < 0.4f)) && s->can_double_jump != 0 &&
                                        s->state_timer >= 0xF &&
                                        (s->past_jump_apex == 0 ||
                                         (s->ground_distance > 0.7f &&
                                          fabs_asm(hero_up_component_mp(s, &s->velocity)) < 0.0966666713f))) {
                                        SetState_00656F28(s, 0xE);
                                    }
                                }
                            }
                            if (s->ledge_found != 0 && !DecEq_00656F28(&s->state, 0xB)) {
                                SetState_00656F28(s, 0x17);
                            }
                        }
                    }
                }
                    break;
                case 0x16:
                    if (s->anim_frame > 12.5f && s->air_frames != 0 && s->ground_distance > 1.0f) {
                        SetState_00656F28(s, 6);
                        break;
                    }
                    if (s->state_timer >= 0x1C) {
                        if ((u8)LeF_00656F28(s->health, 0.0f)) {
                            SetState_00656F28(s, 0x39);
                        } else if (s->unk_2500 != 0) {
                            SetState_00656F28(s, 0x1D);
                        } else {
                            ((MpHeroMethods *)s->vtable)->unk_34(s, 0, 0, 0, 1);
                        }
                    }
                    break;
                case 0x8E:
                    if (s->anim_flags & 2) {
                        hero_anim_set_mp(s, 0x41, 0, 0, 2.0f);
                    }
                    if (s->state_timer >= 0x3D) {
                        hero_die_mp_us(s, 0);
                    }
                    break;
                case 0x1:
                case 0x1D: {
                    u8 f;
                    u8 g;
                    u8 h;
                    s32 t;
                    if (s->unk_24FE != 0) {
                        if (s->anim_frame > 34.0f) {
                            s->unk_24FE = 0;
                        }
                        if (s->is_local != 0 && hero_anim_passed_frame_mp(s, 32.0f) != 0) {
                            hero_throw_item_mp_us(s);
                        }
                    } else {
                        if (hero_body_anim_id_mp(s, s23->sequence) != hero_fire_sequence_mp(s, 0) && (s->anim_flags & 2)) {
                            f = 0;
                            if (s->firing != 0 && s->unk_1A05 != 0 &&
                                (((u8 *)s->body_moby)[0x43] == s->unk_2448 || s->fire_layers != 0)) {
                                f = 1;
                            }
                            if (f == 0) {
                                s->firing = 0;
                                if (s->unk_24FD != 0) {
                                    hero_anim_set_mp(s, 0xD, 0, 0, 8.0f);
                                } else {
                                    hero_anim_set_mp(s, hero_fire_sequence_mp(s, 0), 0, 0, -2.0f);
                                }
                            }
                        }
                        if (s->unk_1A05 == 0 || s->can_look != 0) {
                            if (s->unk_24FD == 0 &&
                                (((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A0 & hero_pad_button_for_mp_us(8, s->player_index)) &&
                                s->timer_320 == 0) {
                                hero_anim_set_mp(s, 0xD, 0, 0, 8.0f);
                                s->unk_24FD = 1;
                                hero_count_crouch_near_players_mp((HeroL39UpdateStateView *)s);
                            } else if (!(((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A0 &
                                         hero_pad_button_for_mp_us(8, s->player_index))) {
                                g = ((u8 *)s->body_moby)[0x43];
                                if (g != 0 && g != 3) {
                                    s->unk_24FD = 0;
                                }
                            }
                        }
                        if (!(((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A0 & hero_pad_button_for_mp_us(4, s->player_index))) {
                            if ((((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A0 & hero_pad_button_for_mp_us(8, s->player_index)) &&
                                !(pad_buttons_latest_mp(s->pad) & 0x10) && s->timer_320 == 0) {
                                SetState_00656F28(s, 4);
                            } else {
                                ((MpHeroMethods *)s->vtable)->unk_34(s, 0, 0, 0, 1);
                                if (s->firing == 0 || (hero_held_item_mp(s) != 6 && hero_held_item_mp(s) != 0xC)) {
                                    s32 k;

                                    t = hero_fire_sequence_mp(s, 1);
                                    k = ((u8 *)s->body_moby)[0x43] == 0x1A ? 12 : 8;
                                    if (((u8 *)s->body_moby)[0x43] != t) {
                                        hero_anim_set_mp(s, t, 0, 0, (f32)k);
                                    }
                                }
                            }
                            D_001D6D98_sda_00654650 = 0;
                        }
                    }
                }
                    break;
                case 0x1F:
                    if ((s32)s->item_moby != 0 && s->anim_changing == 0 && s->anim_frame > 20.0f) {
                        ((MpHeroMethods *)s->vtable)->unk_34(s, 0, 0, 0, 1);
                    }
                    break;
                case 0x22:
                    if (s->anim_frame > 19.0f &&
                        pad_pressed_within(hero_pad_button_for_mp_us(0x40, s->player_index), 0xB, 0, s->pad) != 0) {
                        if (((struct MenuReadButtonsRepeatRecord *)s->pad)->unk_1A0 & hero_pad_button_for_mp_us(8, s->player_index)) {
                            hero_crouch_jump_check_mp_us(s);
                        } else {
                            SetState_00656F28(s, 7);
                        }
                    } else if (s->anim_frame >= 21.0f) {
                        ((MpHeroMethods *)s->vtable)->unk_34(s, 0, 0, 0, 1);
                    }
                    break;
                }
            }
        }
    }
    if (a != Dec_00656F28(s->state_type)) {
        hero_loop_sounds_stop_mp(s);
    }
    if (b != Dec_00656F28(s->substate)) {
        s->substate_frames = 0;
    }
    if (fp != s23->sequence) {
        s->anim_frames_played = 0;
    }
}
/* localdecomp:end func_L39_00654650 */
