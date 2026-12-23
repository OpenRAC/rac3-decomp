#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_l39_update_state_mp.h"

/* declared by functions of L39_00656DB0.c, which this file was cut from */
typedef struct {
    u8 p0[0xA0];
    u8 aA0[0x1A14 - 0xA0];
    u8 b1A14;
    u8 p1A15[0x24C9 - 0x1A15];
    u8 b24C9;
    u8 p24CA[0x2548 - 0x24CA];
    s32 w2548;
} O_00656DB0;

/* localdecomp:start func_L39_00656F28 */
typedef int u128_t __attribute__((mode(TI)));

typedef union MpProtectedBuf {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} MpProtectedBuf;

typedef struct MpHeroMethods {
    u8 pad0[0x34];
    s32 (*f34)(void *, s32, s32, s32, s32);
    u8 pad38[0x44 - 0x38];
    s32 (*f44)(void *);
} MpHeroMethods;

extern u8 hero_value_decode_table[];
extern u8 hero_value_spare_handle[];
extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_value16_decode_table[];
extern u8 hero_value16_spare_handle[];
extern u32 mp_menu_frame_count;
extern f32 level_death_height;
extern u8 mp_request_slots[];
typedef struct MpWeaponRow {
    u8 pad0[0xC];
    s16 hC;
    u8 padE[0x21 - 0xE];
    s8 b21;
    u8 pad22[0x80 - 0x22];
} MpWeaponRow;
extern MpWeaponRow mp_weapon_table[];
typedef struct MpPlayerCameraSettings {
    u8 pad0[0xA4];
    u8 bA4[4];
} MpPlayerCameraSettings;
extern MpPlayerCameraSettings mp_player_settings;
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

/* Returns 1 when the hero is in state 1 or 0x1D, or has either of the bytes at +0x24FE and
   +0x2500 set. */
static __inline__ s32 Busy_00656F28(u8 *ratchet) {
    return DecEq_00656F28(ratchet + 0x19E4, 1) || DecEq_00656F28(ratchet + 0x19E4, 0x1D) ||
           ratchet[0x24FE] != 0 || ratchet[0x2500] != 0;
}

/* Changes the hero to the given state through his virtual change-state method, with arguments 1,
   0, 1. */
static __inline__ void SetState_00656F28(u8 *ratchet, s32 state) {
    (*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, state, 1, 0, 1);
}

#include "vu0.h"

typedef struct V4_00656F28 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) V4_00656F28;

__asm__(".extern D_001D5F30_sda, 4");
__asm__(".extern D_001D5BCC_sda, 4");
__asm__(".extern D_001D6D98_sda, 1");
__asm__(".extern D_L39_0024BB44, 4");
__asm__(".extern D_001DAA80_sda, 8");
__asm__(".extern D_001DAA90_sda, 8");
extern u8 *mp_staging_match_roster;
extern s32 D_001D5BCC_sda;
extern s8 D_001D6D98_sda;
extern s32 mp_menu_frame_count_l39 __attribute__((section(".sdata")));
extern u8 D_001DAA80_sda[8];
extern u8 D_001DAA90_sda[8];
typedef struct MpHeroAttackRow {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x14 - 0x10];
    s32 f14;
    s32 f18;
    u8 pad1C[0x2C - 0x1C];
} MpHeroAttackRow;
extern MpHeroAttackRow hero_attack_table[];
/* lit.data 0x246000: tuning floats, then the s32 pair at 0x246018 */
typedef struct MpHeroStateTuning {
    f32 f0;
    f32 f4[3];
    f32 f10[2];
    s32 t18[2];
} MpHeroStateTuning;
extern MpHeroStateTuning mp_hero_state_tuning __attribute__((section(".sdata")));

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
extern void *func_L39_005CF720(void *, void *, void *, void *, s32);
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
extern void hero_count_crouch_near_players_mp(O_00656DB0 *o);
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


/* Resets the first-person camera at a point ahead of the hero, at the distance held at +0x132C,
   facing his yaw. */
static __inline__ void Push_00656F28(u8 *ratchet) {
    V4_00656F28 point;

    vec_set_length(&point, ratchet + 0x40, *(f32 *)(ratchet + 0x132C));
    vec_add_ab(&point, &point, ratchet + 0xA0);
    fps_cam_reset(ratchet + 0x11A0, &point, *(f32 *)(ratchet + 0xB8), 0.0f);
}

/* Tests the ledge 0.3 units to the side of the hero, in the direction of his yaw plus
   side_angle; non-zero when the test there succeeds. */
static __inline__ s32 Step_00656F28(u8 *ratchet, f32 side_angle) {
    V4_00656F28 probe_pos;

    *(u128_t *)&probe_pos = *(u128_t *)(ratchet + 0xA0);
    probe_pos.x += fast_cos(angle_add(*(f32 *)(ratchet + 0xB8), side_angle)) * 0.3f;
    probe_pos.y += fast_sin(angle_add(*(f32 *)(ratchet + 0xB8), side_angle)) * 0.3f;
    return hero_ledge_search_mp(ratchet, &probe_pos, ratchet + 0xB0, 0);
}

/* Per-frame logic for states 0x19 and 0x1A (probably shimmying left and right along a ledge):
   returns to hanging (0x18) at the end of an animation loop if the stick is released or turned
   away or the ledge ends, drops (6) on a jump press with the stick pulled back, and otherwise
   climbs (0x1B) on a jump press. */
static __inline__ void St19_00656F28(u8 *ratchet) {
    V4_00656F28 probe_pos;
    f32 side_angle;

    side_angle = 1.5707964f;
    *(u128_t *)&probe_pos = *(u128_t *)(ratchet + 0xA0);
    if (DecEq_00656F28(ratchet + 0x19E4, 0x1A)) {
        side_angle = -1.5707964f;
    }
    probe_pos.x += fast_cos(angle_add(*(f32 *)(ratchet + 0xB8), side_angle)) * 0.3f;
    probe_pos.y += fast_sin(angle_add(*(f32 *)(ratchet + 0xB8), side_angle)) * 0.3f;
    hero_stick_move_mp(ratchet, 0, 1.0f);
    if ((*(f32 *)(ratchet + 0x2468) < 0.5f ||
         angle_between(*(f32 *)(ratchet + 0xFD0), angle_add(*(f32 *)(ratchet + 0xB8), side_angle)) > 0.7853982f ||
         hero_ledge_search_mp(ratchet, &probe_pos, ratchet + 0xB0, 0) == 0) &&
        (*(s32 *)(ratchet + 0x618) & 2)) {
        SetState_00656F28(ratchet, 0x18);
        return;
    }
    if (*(f32 *)(ratchet + 0x2468) > 0.5f &&
        pad_pressed_within(hero_pad_button_for_mp(0x40, *(s32 *)(ratchet + 0x2544)), 7, 0,
                          *(void **)(ratchet + 0x2534)) != 0 &&
        angle_between(*(f32 *)(ratchet + 0xFD0), *(f32 *)(ratchet + 0xB8)) > 2.3561945f) {
        SetState_00656F28(ratchet, 6);
        ratchet[0x1A0B] = 1;
        *(s16 *)(ratchet + 0x308) = 0x21;
        return;
    }
    if (pad_pressed_within(hero_pad_button_for_mp(0x40, *(s32 *)(ratchet + 0x2544)), 7, 0,
                          *(void **)(ratchet + 0x2534)) != 0) {
        SetState_00656F28(ratchet, 0x1B);
    }
}

/* Per-frame state update of a multiplayer hero: handles death, falling below the level and
   opening the quick-select menu, then switches on the current state and changes it according to
   the pad, the time in the state and the surroundings. Finally clears per-state fields if the
   state type, substate or animation changed. */
void hero_l39_update_state_mp(u8 *ratchet) {
    u32 old_state_type;
    u32 old_substate;
    u8 *moby;
    u8 old_anim;
    s32 fall_ticks;
    s32 press_age;

    moby = *(u8 **)(ratchet + 0x2524);
    old_state_type = Dec_00656F28(ratchet + 0x19E6);
    old_substate = Dec_00656F28(ratchet + 0x19E5);
    old_anim = moby[0x43];
    if (hero_take_hit_mp(ratchet, 1) == 0) {
        func_L32_004F8B00_00656F28(ratchet);
        if ((u8)LeF_00656F28(ratchet + 0x2476, 0.0f) &&
            (Dec_00656F28(ratchet + 0x19E4) == 0 || DecEq_00656F28(ratchet + 0x19E4, 2) ||
             DecEq_00656F28(ratchet + 0x19E4, 0x7D))) {
            SetState_00656F28(ratchet, 0x39);
        } else if (hero_attack_input_mp(ratchet) == 0 && hero_pending_state_22_start_mp(ratchet) == 0) {
            if ((*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A4) & 0x10) || (*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1C4) & 0x10)) {
                if (ratchet[0x46C] != 2 && *(s32 *)(mp_request_slots + *(s32 *)(ratchet + 0x2544) * 0x1C) == 0 &&
                    mp_menu_frame_count_l39 >= 8) {
                    u8 f = Busy_00656F28(ratchet);
                    if (f == 0) {
                        if (!DecEq_00656F28(ratchet + 0x19E6, 0x14) && ratchet[0x1A13] == 0 &&
                            !(ratchet[0x1A0C] != 0 && *(s16 *)(ratchet + 0x30A) == 0) &&
                            !(ratchet[0x1A0E] != 0 && *(s16 *)(ratchet + 0x30A) == 0)) {
                            if (*(s16 *)(ratchet + 0x24A8) != 0) {
                                *(s16 *)(ratchet + 0x24A4) = 0x16;
                            } else {
                                *(s16 *)(ratchet + 0x24A4) = 0xC;
                            }
                            front_hud_widget_set((ratchet[0x24C9] + 8) | 0x20, 0, mp_quick_select_open,
                                          quick_select_update_mp, quick_select_draw_mp, 0, 0);
                            *(s32 *)(ratchet + 0x2514) = 300;
                        }
                    }
                }
            }
            hero_weapon_tap_check_mp(ratchet);
            hero_weapon_swap_mp(ratchet);
            if (*(f32 *)(ratchet + 0xA8) < level_death_height && *(f32 *)(ratchet + 0x2AC) > 2.0f && ratchet[0x1A15] == 0 &&
                !DecEq_00656F28(ratchet + 0x19E4, 0x76) && !DecEq_00656F28(ratchet + 0x19E4, 0x90)) {
                SetState_00656F28(ratchet, 0x76);
            } else {
                switch (Dec_00656F28(ratchet + 0x19E4)) {
                case 0x0: {
                    u8 f;
                    s32 v;
                    s32 t;
                    s16 h;
                    if ((*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A0) & hero_pad_button_for_mp(4, *(s32 *)(ratchet + 0x2544))) &&
                        *(s32 *)(ratchet + 0x2F0) > 0 &&
                        (mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] != 2 || *(s32 *)(ratchet + 0x478) == 3)) {
                        if (!DecEq_00656F28(ratchet + 0x19E6, 0x14) &&
                            (*(MpHeroMethods **)(ratchet + 0x14))->f44(ratchet) == 0) {
                            SetState_00656F28(ratchet, 1);
                            break;
                        }
                    }
                    hero_anim_clear_loop_mp(ratchet);
                    ratchet[0x3E6] = 0;
                    if (hero_body_anim_id_mp(ratchet, moby[0x43]) != hero_fire_sequence_mp(ratchet, 0)) {
                        if (*(s32 *)(ratchet + 0x618) & 2) {
                            u8 k = 0;

                            if (ratchet[0x1A07] != 0 && ratchet[0x1A05] != 0 &&
                                ((*(u8 **)(ratchet + 0x2524))[0x43] == *(s32 *)(ratchet + 0x2448) ||
                                 *(s32 *)(ratchet + 0x748) != 0)) {
                                k = 1;
                            }
                            if (k == 0) {
                                ratchet[0x1A07] = 0;
                                hero_anim_set_mp(ratchet, hero_fire_sequence_mp(ratchet, 0), 0, 0, -2.0f);
                            }
                        }
                    }
                    if (ratchet[0x1A07] != 0 && *(s32 *)(ratchet + 0x61C) == 0 && ratchet[0x1A05] != 0 && ratchet[0x1A08] == 0) {
                        t = -1;
                        if (*(s32 *)(ratchet + 0x474) == 2) {
                            t = *(s32 *)(ratchet + 0x478);
                        }
                        if (t != *(s32 *)(ratchet + 0x244C)) {
                            hero_fire_anim_stop_mp(ratchet);
                        } else {
                            MpWeaponRow *e;

                            if (hero_weapon_upgraded_mp(ratchet, t) != 0) {
                                e = &mp_weapon_table[mp_weapon_table[t].b21];
                            } else {
                                e = &mp_weapon_table[t];
                            }
                            h = e->hC;
                            if ((*(u8 **)(ratchet + 0x2524))[0x43] != h) {
                                if (*(s32 *)(ratchet + 0x748) != 0) {
                                    *(s32 *)(ratchet + 0x754) = 1;
                                }
                                *(s32 *)(ratchet + 0x2448) = h;
                                hero_anim_set_mp(ratchet, h, 0, 0, -4.0f);
                            }
                        }
                    }
                    hero_stick_move_mp(ratchet, 0, 1.0f);
                    if (ratchet[0x378] != 0 && *(s16 *)(ratchet + 0x2DC) == 0) {
                        SetState_00656F28(ratchet, 0x78);
                    } else if (*(s16 *)(ratchet + 0x2DE) >= 4 && *(f32 *)(ratchet + 0x2AC) > 0.4f) {
                        if (!DecEq_00656F28(ratchet + 0x19E7, 8) || *(s32 *)(ratchet + 0x2F0) >= 0xC) {
                            SetState_00656F28(ratchet, 6);
                        }
                    } else if (*(s16 *)(ratchet + 0x320) == 0) {
                        v = 1;
                        if (DecEq_00656F28(ratchet + 0x19E7, 1) || DecEq_00656F28(ratchet + 0x19E7, 0x1D)) {
                            if (!(*(s32 *)(ratchet + 0x2F0) > 3)) {
                                v = 0;
                            }
                        }
                        if (v != 0 && *(s16 *)(ratchet + 0x2D8) != 1) {
                            if (hero_try_jump_mp(ratchet, *(s16 *)(ratchet + 0x32C) ? 1 : 6, 0) != 0) {
                                break;
                            }
                        }
                        if (*(s16 *)(ratchet + 0x2D8) == 1 && D_L39_002429C0 == 0 &&
                            pad_pressed_within(hero_pad_button_for_mp(0x40, *(s32 *)(ratchet + 0x2544)), 6, 0,
                                              *(void **)(ratchet + 0x2534)) != 0) {
                            SetState_00656F28(ratchet, 0x70);
                            break;
                        }
                        if ((*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A0) & hero_pad_button_for_mp(8, *(s32 *)(ratchet + 0x2544))) &&
                            !(pad_buttons_latest_mp(*(u8 **)(ratchet + 0x2534)) & 0x10) && *(s32 *)(ratchet + 0x2D0) != 0 &&
                            ((*(u8 **)(ratchet + 0x2524))[0x43] != 0x1A || !(*(f32 *)(ratchet + 0x628) < 108.0f))) {
                            SetState_00656F28(ratchet, 4);
                            break;
                        }
                        if (DecEq_00656F28(ratchet + 0x19E7, 1) || DecEq_00656F28(ratchet + 0x19E7, 0x1D)) {
                            if (*(s32 *)(ratchet + 0x2F0) < 0x14 && *(s16 *)(ratchet + 0x2D8) != 1) {
                                hero_stick_move_mp(ratchet, 0, 1.0f);
                            }
                        }
                        if (hero_strafe_facing_away_mp(ratchet, 0.17453292f) != 0 || *(f32 *)(ratchet + 0x2468) > 0.22f) {
                            f = ratchet[0x37B];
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
                    if ((*(s32 *)(ratchet + 0x618) & 2) || ratchet[0x1A0F] != 0) {
                        if (*(s16 *)(ratchet + 0x344) != 0) {
                            *(f32 *)(ratchet + 0x610) = 0.0f;
                            ratchet[0x1A0F] = 1;
                            timer_tick_short(ratchet + 0x344);
                        } else {
                            hero_die_mp(ratchet, 0);
                        }
                        return;
                    }
                    break;
                case 0x7E:
                    if (*(s32 *)(ratchet + 0x2F0) >= 0xB8) {
                        hero_die_mp(ratchet, 1);
                        return;
                    }
                    break;
                /* Probably waiting to respawn after death. */
                case 0x90: {
                    if (ratchet[0x1A14] != 0) {
                        if (mp_staging_match_roster != 0 && *(s8 *)(mp_staging_match_roster + 0x18F) != 0 && D_001D5BCC_sda % 10 < 6) {
                            if (mp_profile_flag_test(ratchet, 0x24) == 0) {
                                help_show_mp(ratchet, 0x24);
                            }
                        }
                        if (Dec16_00656F28(ratchet + 0x31C) != 0) {
                            if (Dec16_00656F28(ratchet + 0x31C) > 0) {
                                u8 *q = ratchet + 0x31C;

                                s16 c = Dec16_00656F28(q);

                                Set16_00656F28(q, c - 1);
                            } else {
                                Set16_00656F28(ratchet + 0x31C, 0);
                            }
                        } else if (*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A4) & 0x40) {
                            hero_help_tips_mp(ratchet);
                            hero_respawn_mp(ratchet);
                        }
                    }
                }
                    return;
                case 0x14: {
                    s32 t;
                    u8 *r;
                    s32 k;
                    if (DecEq_00656F28(ratchet + 0x19E4, 0x14)) {
                        s32 n = hero_ticks_to_land_mp(ratchet, 60.0f, 0.052f, -1.0f);

                        k = 0x1A;
                        if (*(s16 *)(ratchet + 0x2DE) != 0 && n >= 0x10) {
                            *(f32 *)(ratchet + 0x610) = 0.01f;
                        } else {
                            if (*(f32 *)(ratchet + 0x1080) == 0.0f) {
                                *(f32 *)(ratchet + 0x610) = 0.33f;
                            } else if (*(f32 *)(ratchet + 0x1080) != 0.0f && *(s16 *)(ratchet + 0x2DE) != 0 && n != 0 &&
                                       (f32)k - *(f32 *)(ratchet + 0x628) > 1.0f) {
                                hero_anim_speed_to_frame_mp(ratchet, (f32)k, (f32)n, 0.5f, -1.0f);
                                if (*(f32 *)(ratchet + 0x2AC) < 0.7f && *(f32 *)(ratchet + 0x610) < 0.75f) {
                                    *(f32 *)(ratchet + 0x610) = 0.75f;
                                }
                            } else if (*(s16 *)(ratchet + 0x2DE) == 0 && *(f32 *)(ratchet + 0x628) < (f32)k) {
                                *(f32 *)(ratchet + 0x610) = 2.0f;
                            } else {
                                *(f32 *)(ratchet + 0x610) = 1.0f;
                            }
                        }
                    }
                    r = (u8 *)&hero_attack_table[*(s16 *)(ratchet + 0x107C)];
                    t = ((s32)*(f32 *)(ratchet + 0x628) - *(s32 *)(r + 0xC)) * 2;
                    if ((f32)*(s32 *)(r + 0x14) < *(f32 *)(ratchet + 0x628)) {
                        if (*(s32 *)(ratchet + 0x61C) != 0) {
                            break;
                        }
                        if (pad_pressed_within(hero_pad_button_for_mp(0x40, *(s32 *)(ratchet + 0x2544)), t, 0,
                                              *(void **)(ratchet + 0x2534)) != 0) {
                            if (!(*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A0) &
                                  hero_pad_button_for_mp(8, *(s32 *)(ratchet + 0x2544)))) {
                                SetState_00656F28(ratchet, 7);
                                break;
                            }
                            if (hero_crouch_jump_check_mp(ratchet) != 0) {
                                break;
                            }
                        }
                    }
                    if (*(s32 *)(ratchet + 0x61C) == 0 && (f32)*(s32 *)(r + 0x18) < *(f32 *)(ratchet + 0x628)) {
                        (*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 0, 0, 0, 1);
                    }
                }
                    break;
                case 0x13:
                case 0x15: {
                    s32 t;
                    u8 *r;
                    r = (u8 *)&hero_attack_table[*(s16 *)(ratchet + 0x107C)];
                    t = ((s32)*(f32 *)(ratchet + 0x628) - *(s32 *)(r + 0xC)) * 2;
                    if (DecEq_00656F28(ratchet + 0x19E4, 0x15)) {
                        t = 7;
                    }
                    if (ratchet[0x24FE] == 0 && (f32)*(s32 *)(r + 0x14) < *(f32 *)(ratchet + 0x628) &&
                        *(s32 *)(ratchet + 0x61C) == 0) {
                        if ((!DecEq_00656F28(ratchet + 0x19E4, 0x15) || *(s16 *)(ratchet + 0x2D8) != 1) &&
                            pad_pressed_within(hero_pad_button_for_mp(0x40, *(s32 *)(ratchet + 0x2544)), t, 0,
                                              *(void **)(ratchet + 0x2534)) != 0) {
                            if (!(*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A0) &
                                  hero_pad_button_for_mp(8, *(s32 *)(ratchet + 0x2544)))) {
                                SetState_00656F28(ratchet, 7);
                                break;
                            }
                            if (hero_crouch_jump_check_mp(ratchet) != 0) {
                                break;
                            }
                        }
                    }
                    if (*(s32 *)(ratchet + 0x61C) == 0 && *(f32 *)(ratchet + 0x628) > 34.0f) {
                        if (ratchet[0x24FE] != 0) {
                            SetState_00656F28(ratchet, 1);
                            break;
                        }
                        if (*(f32 *)(ratchet + 0x2468) > 0.9f) {
                            (*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 2, 0, 0, 1);
                            hero_anim_set_mp(ratchet, 3, mp_hero_state_tuning.t18[Dec_00656F28(ratchet + 0x19E5)], 0, 11.0f);
                            break;
                        }
                    }
                    if (*(s32 *)(ratchet + 0x61C) == 0 && (f32)*(s32 *)(r + 0x18) < *(f32 *)(ratchet + 0x628)) {
                        if (*(f32 *)(ratchet + 0x2468) > 0.8f) {
                            SetState_00656F28(ratchet, 2);
                            break;
                        }
                        if ((f32)(*(s32 *)(r + 0x18) + 5) < *(f32 *)(ratchet + 0x628) || (*(s32 *)(ratchet + 0x618) & 2)) {
                            (*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 0, 0, 0, 1);
                        }
                        break;
                    }
                    if (DecEq_00656F28(ratchet + 0x19E4, 0x15) && *(s32 *)(ratchet + 0x478) != 0xA) {
                        SetState_00656F28(ratchet, 0);
                        break;
                    }
                    if (DecEq_00656F28(ratchet + 0x19E4, 0x15) && *(s32 *)(ratchet + 0x2F0) >= 0x54 &&
                        *(s32 *)(ratchet + 0x634) < 0xD) {
                        hero_anim_exit_loop_mp(ratchet, 2);
                        *(s32 *)(ratchet + 0x634) = 0xD;
                    }
                }
                    break;
                case 0x85:
                    if (*(f32 *)(ratchet + 0x628) > 37.0f && *(s32 *)(ratchet + 0x61C) == 0) {
                        if (pad_pressed_within(hero_pad_button_for_mp(0x40, *(s32 *)(ratchet + 0x2544)), 6, 0,
                                              *(void **)(ratchet + 0x2534)) != 0) {
                            if (!(*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A0) &
                                  hero_pad_button_for_mp(8, *(s32 *)(ratchet + 0x2544)))) {
                                SetState_00656F28(ratchet, 7);
                                break;
                            }
                            if (hero_crouch_jump_check_mp(ratchet) != 0) {
                                break;
                            }
                        }
                    }
                    if (*(s32 *)(ratchet + 0x61C) == 0 && *(f32 *)(ratchet + 0x628) > 37.0f) {
                        (*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 0, 0, 0, 1);
                        hero_anim_set_mp(ratchet, hero_fire_sequence_mp(ratchet, 0), 0, 0, 12.0f);
                        break;
                    }
                    if (DecEq_00656F28(ratchet + 0x19E4, 0x15) && *(s32 *)(ratchet + 0x2F0) >= 0x54 &&
                        *(s32 *)(ratchet + 0x634) < 0xD) {
                        hero_anim_exit_loop_mp(ratchet, 2);
                        *(s32 *)(ratchet + 0x634) = 0xD;
                    }
                    break;
                case 0x79:
                    if (*(s32 *)(ratchet + 0x618) & 2) {
                        SetState_00656F28(ratchet, 0);
                    }
                    break;
                case 0x2:
                case 0x2E:
                case 0x72: {
                    s32 t;
                    if (ratchet[0x142E] != 0 && (*(f32 *)(moby + 0x44) > 0.9f || moby[0x42] != 0xFF)) {
                        ratchet[0x142E] = 0;
                    }
                    if (ratchet[0x378] != 0 && *(s16 *)(ratchet + 0x2DC) == 0) {
                        SetState_00656F28(ratchet, 0x78);
                        break;
                    }
                    if (*(s16 *)(ratchet + 0x2DE) >= 6) {
                        if ((!DecEq_00656F28(ratchet + 0x19E8, 0x12) || ratchet[0x1A09] == 0) &&
                            *(f32 *)(ratchet + 0x2AC) > 1.35f && hero_ground_ahead_mp(ratchet) == 0) {
                            SetState_00656F28(ratchet, 6);
                            break;
                        }
                    }
                    t = *(s16 *)(ratchet + 0x32C) ? 1 : 7;
                    if (pad_pressed_within(hero_pad_button_for_mp(0x40, *(s32 *)(ratchet + 0x2544)), t, 0,
                                          *(void **)(ratchet + 0x2534)) != 0 &&
                        !(*(s16 *)(ratchet + 0x2DE) >= 7 && *(s16 *)(ratchet + 0x330) == 0)) {
                        hero_stick_move_mp(ratchet, 0, 1.0f);
                        if (hero_try_jump_mp(ratchet, t, 1) == 0) {
                            if (*(f32 *)(ratchet + 0x2468) > 0.85f) {
                                if (*(s16 *)(ratchet + 0x3E4) != 0 ||
                                    (*(s32 *)(ratchet + 0x1310) == 1 &&
                                     pad_pressed_within(0x28, 2, 0, *(void **)(ratchet + 0x2534)) != 0 &&
                                     hero_held_item_mp(ratchet) != 0xA)) {
                                    if (!DecEq_00656F28(ratchet + 0x19E4, 0x10)) {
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
                    if (*(s16 *)(ratchet + 0x2DE) == 0) {
                        s32 n;

                        if (ratchet[0x372] == 0 ||
                            (*(f32 *)(ratchet + 0x1A4) < 0.040000003f && *(f32 *)(ratchet + 0x2B0) < 0.08726646f)) {
                            if ((*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A0) & hero_pad_button_for_mp(4, *(s32 *)(ratchet + 0x2544))) &&
                                *(s32 *)(ratchet + 0x2F0) > 0 &&
                                (mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] != 2 || *(s32 *)(ratchet + 0x478) == 3)) {
                                if (!DecEq_00656F28(ratchet + 0x19E6, 0x14) &&
                                    (*(MpHeroMethods **)(ratchet + 0x14))->f44(ratchet) == 0) {
                                    SetState_00656F28(ratchet, 1);
                                    break;
                                }
                            }
                        }
                        if ((*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A0) & hero_pad_button_for_mp(8, *(s32 *)(ratchet + 0x2544))) &&
                            !(pad_buttons_latest_mp(*(u8 **)(ratchet + 0x2534)) & 0x10)) {
                            SetState_00656F28(ratchet, 4);
                            break;
                        }
                        n = hero_strafe_facing_away_mp(ratchet, 0.034906585f);
                        if (DecEq_00656F28(ratchet + 0x19E4, 2)) {
                            if ((*(f32 *)(ratchet + 0x2468) < 0.17f || *(s16 *)(ratchet + 0x320) != 0) && n == 0 &&
                                (*(s32 *)(ratchet + 0x1430) == 0 || fabs_asm(*(f32 *)(ratchet + 0xFD8)) < 0.017453292f)) {
                                if (hero_stand_fire_anim_start_mp(ratchet) == 0) {
                                    if (ratchet[0x1A07] == 0 || *(s32 *)(ratchet + 0x3FC) >= 3) {
                                        if ((*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 0, 0, 0, 1) != 0) {
                                            vec_clamp_length(ratchet + 0x190, 0.030000001f);
                                            if (*(f32 *)(ratchet + 0xFB4) > 0.030000001f) {
                                                *(f32 *)(ratchet + 0xFB4) = 0.030000001f;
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
                    if (*(s16 *)(ratchet + 0x2D8) != 0) {
                        f = 1;
                    }
                    if (*(s32 *)(ratchet + 0x2F0) >= 0x33) {
                        f = 1;
                    }
                    if (ratchet[0x1A07] != 0) {
                        f = 1;
                    }
                    if (f != 0) {
                        if (Dec3_00656F28(ratchet + 0x1A26) != 0) {
                            s32 st = 1;

                            Set3_00656F28(ratchet + 0x1A2C, st);
                        }
                        if (mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] == 1) {
                            Push_00656F28(ratchet);
                        }
                        /* returns `moby_play_sound_mp`'s s32 (a tail call); retail's registers after it show it */
                ((s32 (*)(void *, s32, s32))hero_play_sound_mp)(ratchet, 9, 0);
                        *(s16 *)(ratchet + 0x320) = 0x19;
                        (*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 3, 0, 0, 1);
                        hero_anim_set_mp(ratchet, 6, 4, 0, 9.0f);
                    } else {
                        V4_00656F28 point_a;
                        V4_00656F28 point_b;
                        V4_00656F28 c;

                        if (ratchet[0x216] != 0) {
                            x = vec_length(ratchet + 0x140);
                            if (x < vec_length(ratchet + 0x120) * 0.75f || hero_probe_forward_mp(ratchet, 1.0f, 1.25f, 0) != 0) {
                                if (mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] == 1) {
                                    vec_set_length(&point_a, ratchet + 0x40, *(f32 *)(ratchet + 0x132C));
                                    vec_add_ab(&point_a, &point_a, ratchet + 0xA0);
                                    fps_cam_reset(ratchet + 0x11A0, &point_a, *(f32 *)(ratchet + 0xB8), 0.0f);
                                }
                                SetState_00656F28(ratchet, 0x79);
                                break;
                            }
                        }
                        *(u128_t *)&c = 0;
                        c.x = -0.10000001f;
                        moby_point_position(*(void **)(ratchet + 0x2524), 0x16, &point_a);
                        moby_point_position(*(void **)(ratchet + 0x2524), 0x17, &point_b);
                        func_L39_005CF720(*(void **)(ratchet + 0x2524), &point_a, &c, &D_001DAA80_sda, 1);
                        func_L39_005CF720(*(void **)(ratchet + 0x2524), &point_a, &c, &D_001DAA90_sda, 1);
                        func_L39_005CF720(*(void **)(ratchet + 0x2524), &point_b, &c, &D_001DAA80_sda, 1);
                        func_L39_005CF720(*(void **)(ratchet + 0x2524), &point_b, &c, &D_001DAA90_sda, 1);
                    }
                    }
                    break;
                case 0x64:
                    if (vec_distance_xy(ratchet + 0xA0, ratchet + 0x13C0) < 0.2f) {
                        if (*(f32 *)(ratchet + 0x1A0) < 0.054000005f &&
                            angle_between(*(f32 *)(ratchet + 0xB8), *(f32 *)(ratchet + 0x13CC)) < 0.034906585f) {
                            SetState_00656F28(ratchet, 0x66);
                        }
                    } else {
                        hero_walk_anim_update_mp(ratchet);
                    }
                    break;
                case 0x65:
                    if (*(s32 *)(ratchet + 0x618) & 2) {
                        SetState_00656F28(ratchet, 0x64);
                    }
                    break;
                case 0x66:
                    if (*(s32 *)(ratchet + 0x13D4) == 0) {
                        if ((*(s32 *)(ratchet + 0x618) & 2) || *(s32 *)(ratchet + 0x13D0) != 0) {
                            (*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 0, 1, 0, 1);
                        }
                        if (*(s32 *)(ratchet + 0x13D4) == 0 && vec_distance_xy(ratchet + 0xA0, ratchet + 0x13C0) > 0.2f) {
                            SetState_00656F28(ratchet, 0x64);
                        }
                    }
                    break;
                case 0x7A:
                    if (*(f32 *)(ratchet + 0xA8) < *(f32 *)(ratchet + 0x2C4) - 1.2f || *(s32 *)(ratchet + 0x2F0) >= 0x7E) {
                        hero_die_mp(ratchet, 1);
                        return;
                    }
                    break;
                case 0x6F:
                    if ((f32)hero_attack_table[*(s16 *)(ratchet + 0x107C)].f18 < *(f32 *)(ratchet + 0x628)) {
                        SetState_00656F28(ratchet, 0);
                    }
                    break;
                case 0x3: {
                    f32 x;
                    if ((*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A0) & hero_pad_button_for_mp(4, *(s32 *)(ratchet + 0x2544))) &&
                        *(s32 *)(ratchet + 0x2F0) > 0 &&
                        (mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] != 2 || *(s32 *)(ratchet + 0x478) == 3)) {
                        if (!DecEq_00656F28(ratchet + 0x19E6, 0x14) &&
                            (*(MpHeroMethods **)(ratchet + 0x14))->f44(ratchet) == 0) {
                            SetState_00656F28(ratchet, 1);
                            break;
                        }
                    }
                    if (*(s16 *)(ratchet + 0x320) == 0 &&
                        (*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A4) & hero_pad_button_for_mp(0x40, *(s32 *)(ratchet + 0x2544)))) {
                        SetState_00656F28(ratchet, 7);
                        break;
                    }
                    if (*(s16 *)(ratchet + 0x320) == 0 && (*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A0) & hero_pad_button_for_mp(8, *(s32 *)(ratchet + 0x2544))) &&
                        !(pad_buttons_latest_mp(*(u8 **)(ratchet + 0x2534)) & 0x10)) {
                        SetState_00656F28(ratchet, 4);
                        break;
                    }
                    if (*(s16 *)(ratchet + 0x2DE) >= 8 && *(f32 *)(ratchet + 0x2AC) > 0.3f) {
                        SetState_00656F28(ratchet, 6);
                        break;
                    }
                    if (*(s32 *)(ratchet + 0x618) & 2) {
                        SetState_00656F28(ratchet, 0);
                        break;
                    }
                    x = *(f32 *)(ratchet + 0x2468);
                    if (x > 0.2f && *(s16 *)(ratchet + 0x320) == 0) {
                        if (*(f32 *)(ratchet + 0xFB4) == 0.0f) {
                            (*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 0, 0, 0, 1);
                        } else if (x > 0.5f) {
                            SetState_00656F28(ratchet, 2);
                        }
                    }
                }
                    break;
                case 0x4: {
                    if ((*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A0) & hero_pad_button_for_mp(4, *(s32 *)(ratchet + 0x2544))) &&
                        *(s32 *)(ratchet + 0x2F0) > 0 &&
                        (mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] != 2 || *(s32 *)(ratchet + 0x478) == 3)) {
                        if (!DecEq_00656F28(ratchet + 0x19E6, 0x14) &&
                            (*(MpHeroMethods **)(ratchet + 0x14))->f44(ratchet) == 0) {
                            (*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 1, 0, 0, 1);
                            break;
                        }
                    }
                    if (*(s32 *)(ratchet + 0x2F0) >= 0xA &&
                        (!(*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A0) & hero_pad_button_for_mp(8, *(s32 *)(ratchet + 0x2544))) ||
                         *(s16 *)(ratchet + 0x320) != 0)) {
                        (*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 0, 0, 0, 1);
                        hero_anim_set_mp(ratchet, hero_fire_sequence_mp(ratchet, 0), 0, 0, -2.0f);
                    } else {
                        if (ratchet[0x378] != 0 && *(s16 *)(ratchet + 0x2DC) == 0) {
                            SetState_00656F28(ratchet, 0x78);
                            break;
                        }
                        if (hero_crouch_jump_check_mp(ratchet) == 0) {
                            if (pad_pressed_within(0x80, 0xC, 0, *(void **)(ratchet + 0x2534)) != 0 && ratchet[0x46A] == 0 &&
                                *(s32 *)(ratchet + 0x478) == 0xA) {
                                if (*(s32 *)(ratchet + 0x251C) != 0) {
                                    hero_drop_flag_mp(ratchet, 0);
                                } else {
                                    SetState_00656F28(ratchet, 0x15);
                                }
                            }
                            if (*(s16 *)(ratchet + 0x2DE) >= 8 &&
                                (!DecEq_00656F28(ratchet + 0x19E7, 8) || *(s32 *)(ratchet + 0x2F0) >= 0xC)) {
                                SetState_00656F28(ratchet, 6);
                            }
                        }
                    }
                }
                    break;
                case 0x2B:
                    if (!(*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A0) & *(s32 *)(ratchet + 0x460)) &&
                        *(s32 *)(ratchet + 0x2F0) >= 9) {
                        SetState_00656F28(ratchet, 0x2C);
                        *(f32 *)(ratchet + 0x15C4) = 0.0028000001f;
                        *(f32 *)(ratchet + 0x15C0) = 0.0108f;
                    }
                    break;
                case 0x17:
                    if (*(f32 *)(ratchet + 0x628) > 13.5f) {
                        (*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 0x18, 0, 0, 1);
                    }
                    break;
                case 0x18:
                    if ((*(s32 *)(ratchet + 0x618) & 2) && (*(u8 **)(ratchet + 0x2524))[0x43] == 0x20) {
                        hero_anim_set_mp(ratchet, 0x21, 0, 0, 5.0f);
                    }
                    hero_stick_move_mp(ratchet, 0, 1.0f);
                    if (hero_ledge_search_mp(ratchet, ratchet + 0xA0, ratchet + 0xB0, 0) == 0) {
                        SetState_00656F28(ratchet, 6);
                        *(s16 *)(ratchet + 0x308) = 8;
                        break;
                    }
                    if ((*(f32 *)(ratchet + 0x2468) > 0.5f &&
                         pad_pressed_within(hero_pad_button_for_mp(0x40, *(s32 *)(ratchet + 0x2544)), 7, 0,
                                           *(void **)(ratchet + 0x2534)) != 0 &&
                         angle_between(*(f32 *)(ratchet + 0xFD0), *(f32 *)(ratchet + 0xB8)) > 2.3561945f) ||
                        (*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A4) & hero_pad_button_for_mp(8, *(s32 *)(ratchet + 0x2544)))) {
                        SetState_00656F28(ratchet, 6);
                        ratchet[0x1A0B] = 1;
                        *(s16 *)(ratchet + 0x308) = 8;
                        break;
                    }
                    if (pad_pressed_within(hero_pad_button_for_mp(0x40, *(s32 *)(ratchet + 0x2544)), 0xE, 0,
                                          *(void **)(ratchet + 0x2534)) != 0) {
                        SetState_00656F28(ratchet, 0x1B);
                        break;
                    }
                    if (*(f32 *)(ratchet + 0x2468) > 0.5f &&
                        angle_between(*(f32 *)(ratchet + 0xFD0),
                                      angle_add(*(f32 *)(ratchet + 0xB8), 1.5707964f)) < 0.7853982f) {
                        if (Step_00656F28(ratchet, 1.5707964f) != 0) {
                            SetState_00656F28(ratchet, 0x19);
                            break;
                        }
                    } else if (*(f32 *)(ratchet + 0x2468) > 0.5f &&
                               angle_between(*(f32 *)(ratchet + 0xFD0),
                                             angle_add(*(f32 *)(ratchet + 0xB8), -1.5707964f)) < 0.7853982f) {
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
                    if (ratchet[0x1A14] != 0 && *(s32 *)(ratchet + 0x2F0) >= 0xFB) {
                        hero_take_damage_mp(ratchet, 0xF);
                        (*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 0x76, 0, 0, 0);
                        hero_die_mp(ratchet, 1);
                    }
                    if (ratchet[0x378] == 0) {
                        if (*(s16 *)(ratchet + 0x2DE) != 0) {
                            SetState_00656F28(ratchet, 6);
                        } else {
                            SetState_00656F28(ratchet, 0);
                        }
                    }
                    break;
                case 0x6:
                case 0x2C: {
                    s32 v;
                    if (Dec_00656F28(ratchet + 0x19E5) == 0 &&
                        (*(s32 *)(ratchet + 0x2F0) >= 0xF || *(f32 *)(ratchet + 0x2AC) > 1.75f)) {
                        hero_anim_set_mp(ratchet, 0xB, 0, 0, 13.0f);
                        Set_00656F28(ratchet + 0x19E5, 1);
                        if (DecEq_00656F28(ratchet + 0x19E4, 0x2C)) {
                            *(s32 *)(ratchet + 0x2450) = 7;
                        } else {
                            *(s32 *)(ratchet + 0x2450) = 0;
                        }
                    }
                    if (*(s16 *)(ratchet + 0x2DE) == 0) {
                        hero_landing_sound_mp(ratchet);
                        if (*(f32 *)(ratchet + 0x148) < -0.18f) {
                            *(f32 *)(ratchet + 0x148) = -0.18f;
                        }
                        if (*(f32 *)(ratchet + 0x128) < -0.18f) {
                            *(f32 *)(ratchet + 0x128) = -0.18f;
                        }
                        if ((u8)LeF_00656F28(ratchet + 0x2476, 0.0f)) {
                            SetState_00656F28(ratchet, 0x39);
                            break;
                        }
                        v = *(s32 *)(ratchet + 0x2CC) == 0;
                        if (*(s32 *)(ratchet + 0x2F0) >= 0x4B) {
                            if ((*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 0, 0, 0, 1) != 0) {
                                hero_anim_set_mp(ratchet, 0xC, 4, 0, 5.0f);
                            }
                            if (v != 0) {
                                *(s16 *)(ratchet + 0x320) = 0x12;
                            }
                            func_L32_004FD190_00656F28(ratchet, 0xA, 4, 0, 1, 0.022f, 0.004f);
                        } else if (DecEq_00656F28(ratchet + 0x19E5, 1)) {
                            if ((*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 0, 0, 0, 1) != 0) {
                                hero_anim_set_mp(ratchet, 0xC, 9, 0, -1.0f);
                            }
                            hero_set_up_component_mp(ratchet, ratchet + 0x190, ratchet + 0x190, 0.0f);
                            vec_clamp_length(ratchet + 0x190, 0.14000002f);
                            *(s16 *)(ratchet + 0x320) = 6;
                            if (DecEq_00656F28(ratchet + 0x19E7, 0x2C)) {
                                *(s16 *)(ratchet + 0x320) = 8;
                            }
                            if (v != 0 && *(s32 *)(ratchet + 0x2F0) >= 0x2B) {
                                *(s16 *)(ratchet + 0x320) = 0xF;
                            }
                            func_L32_004FD190_00656F28(ratchet, 0xA, 2, 0, 1, 0.019f, 0.002f);
                        } else {
                            if (*(f32 *)(ratchet + 0x2468) > 0.5f && *(s16 *)(ratchet + 0x320) == 0) {
                                (*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 2, 1, 0, 1);
                                func_L32_004FD190_00656F28(ratchet, 7, 2, 0, 1, 0.016f, 0.002f);
                            } else if (*(f32 *)(ratchet + 0x1A4) > 0.060000002f) {
                                if ((*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 3, 0, 0, 1) != 0) {
                                    hero_anim_set_mp(ratchet, 6, 0, 0, 10.0f);
                                    vec_clamp_length(ratchet + 0x190, 0.15400001f);
                                }
                            } else {
                                (*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 0, 1, 0, 1);
                                func_L32_004FD190_00656F28(ratchet, 5, 2, 0, 1, 0.016f, 0.002f);
                            }
                        }
                    } else {
                        if (!(u8)LeF_00656F28(ratchet + 0x2476, 0.0f)) {
                            if (*(s16 *)(ratchet + 0x330) >= 0x12) {
                                if (hero_try_jump_mp(ratchet, *(s16 *)(ratchet + 0x32C) ? 1 : 5, 0) != 0) {
                                    break;
                                }
                                if (ratchet[0x1A14] != 0) {
                                    V4_00656F28 dir;
                                    V4_00656F28 probe_end;
                                    s32 i;
                                    f32 x;

                                    for (i = 0; i < 10; i++) {
                                        mp_srand(ratchet[0x44ED]);
                                        if (i < 4) {
                                            x = (f32)i * 1.5707964f;
                                        } else {
                                            x = rand_angle_mp();
                                        }
                                        vec_rotate_axis(&dir, ratchet + 0x20, ratchet + 0x40, x);
                                        vec_set_length(&dir, &dir, 0.3f);
                                        vec_set_length(&probe_end, &dir, 0.75f);
                                        vec_add_ab(&probe_end, &probe_end, ratchet + 0xE0);
                                        if (coll_line(ratchet + 0xE0, &probe_end, 2, 0, 0) == 0) {
                                            vec_scale(&dir, &dir, -1.0f);
                                            *(u128_t *)(ratchet + 0x15A0) = *(u128_t *)&dir;
                                            break;
                                        }
                                    }
                                }
                            }
                            if (*(s32 *)(ratchet + 0x1568) != 0) {
                                SetState_00656F28(ratchet, 0x17);
                            }
                        }
                    }
                }
                    break;
                case 0x76:
                    if (*(s32 *)(ratchet + 0x2F0) >= 0x65) {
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
                    if (ratchet[0x153E] != 0) {
                        s32 n = hero_flip_window(ratchet);

                        if (n > 0 && (*(s32 *)(ratchet + 0x2F0) < n || ratchet[0x14AC] != 0) && *(s32 *)(ratchet + 0x2D0) != 0) {
                            if (!DecEq_00656F28(ratchet + 0x19E4, 0xB) ||
                                pad_pressed_within(hero_pad_button_for_mp(0x40, *(s32 *)(ratchet + 0x2544)), 6, 0,
                                                  *(void **)(ratchet + 0x2534)) != 0) {
                                v = 1;
                                if (DecEq_00656F28(ratchet + 0x19E4, 0x1B) || ratchet[0x14AC] != 0) {
                                    if (pad_pressed_within(hero_pad_button_for_mp(0x40, *(s32 *)(ratchet + 0x2544)), 6, 0,
                                                          *(void **)(ratchet + 0x2534)) == 0) {
                                        v = 0;
                                    }
                                }
                                if (mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] == 2) {
                                    if (ratchet[0x3E7] == 3) {
                                        v = 0;
                                    }
                                }
                                if (DecEq_00656F28(ratchet + 0x19E4, 0xB)) {
                                    if (ratchet[0x14AC] == 0) {
                                        v = 0;
                                    }
                                }
                                if (v != 0 && pad_pressed_within(0x1F000, 4, 0, *(void **)(ratchet + 0x2534)) != 0 &&
                                    (*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A0) & hero_pad_button_for_mp(8, *(s32 *)(ratchet + 0x2544)))) {
                                    SetState_00656F28(ratchet, 0xB);
                                    break;
                                }
                            }
                        }
                    }
                    if (DecEq_00656F28(ratchet + 0x19E4, 0x1B) && *(s32 *)(ratchet + 0x2F0) >= 0x12 && *(f32 *)(ratchet + 0x208) > 0.7f) {
                        ratchet[0x1A0B] = 0;
                        ratchet[0x1A0C] = 0;
                    }
                    if (*(s16 *)(ratchet + 0x152A) < *(s32 *)(ratchet + 0x2F0)) {
                        if (ratchet[0x14AC] == 0) {
                            SetState_00656F28(ratchet, 6);
                            break;
                        }
                    } else if (ratchet[0x14AC] == 0 && (DecEq_00656F28(ratchet + 0x19E4, 0xA) || DecEq_00656F28(ratchet + 0x19E4, 0x10))) {
                        if (*(f32 *)(ratchet + 0x208) < 0.9f && ratchet[0x216] != 0 && vec_length(ratchet + 0x120) > 0.14000002f) {
                            f32 x = vec_length(ratchet + 0x140);

                            if (x < vec_length(ratchet + 0x120) * 0.5f && *(s32 *)(ratchet + 0x1568) == 0 &&
                                *(f32 *)(ratchet + 0x2AC) < 2.0f) {
                                SetState_00656F28(ratchet, 0x79);
                                break;
                            }
                        }
                    }
                    w = 0;
                    if (DecEq_00656F28(ratchet + 0x19E4, 0xE) && *(f32 *)(ratchet + 0x628) < 35.0f) {
                        w = 1;
                    }
                    h = *(s16 *)(ratchet + 0x14BC);
                    t = *(s32 *)(ratchet + 0x2F0);
                    if (h < t) {
                        if (t == h + 1) {
                            if (ratchet[0x14AD] != 0) {
                                f32 x = (f32)(*(s32 *)(ratchet + 0x1440) - t);

                                if (x > 0.0f) {
                                    hero_anim_speed_to_frame_mp(ratchet, *(f32 *)(ratchet + 0x1448), x, *(f32 *)(ratchet + 0x1524), -1.0f);
                                }
                            } else if (!DecEq_00656F28(ratchet + 0x19E4, 0xE)) {
                                hero_jump_apex_mp(ratchet, ratchet + 0xA0, ratchet + 0x120, &fall_ticks, *(f32 *)(ratchet + 0x1530));
                                hero_anim_speed_to_frame_mp(ratchet, *(f32 *)(ratchet + 0x14D8), (f32)fall_ticks, *(f32 *)(ratchet + 0x1524), -1.0f);
                                if (*(f32 *)(ratchet + 0x610) > 1.5f) {
                                    *(f32 *)(ratchet + 0x610) = 1.5f;
                                }
                            }
                            break;
                        }
                        if (ratchet[0x14AD] != 0 && t >= *(s32 *)(ratchet + 0x1440) && t < *(s32 *)(ratchet + 0x1444)) {
                            f32 x = (f32)(*(s32 *)(ratchet + 0x1450) - *(s32 *)(ratchet + 0x1440));
                            if (x > 0.0f) {
                                hero_anim_speed_to_frame_mp(ratchet, *(f32 *)(ratchet + 0x14D8), x, *(f32 *)(ratchet + 0x1524), -1.0f);
                            }
                            break;
                        }
                        if (*(s32 *)(ratchet + 0x2C8) == 1) {
                            hero_water_splash_mp(ratchet, 3, 0x18, 1);
                        }
                        if (ratchet[0x14AC] != 0) {
                            ratchet[0x14AC]++;
                        } else if (*(s16 *)(ratchet + 0x2DE) == 0 && ratchet[0x14AE] != 0 && w == 0) {
                            hero_landing_sound_mp(ratchet);
                            ratchet[0x14AC] = 1;
                            if (*(f32 *)(ratchet + 0x2468) < 0.2f && *(f32 *)(ratchet + 0xFB4) > 0.050000004f) {
                                *(f32 *)(ratchet + 0xFB4) = 0.050000004f;
                            }
                            func_L32_004FD190_00656F28(ratchet, 5, 2, 0, 1, 0.016f, 0.002f);
                            if (w == 0) {
                                s32 k = (s32)*(f32 *)(ratchet + 0x14E0) + 2;

                                if (*(f32 *)(ratchet + 0x628) < *(f32 *)(ratchet + 0x14DC) - 1.5f) {
                                    hero_anim_set_mp(ratchet, hero_body_anim_id_mp(ratchet, moby[0x43]), k, 0, 6.0f);
                                }
                            }
                        }
                        if (ratchet[0x14AC] != 0) {
                            *(f32 *)(ratchet + 0x610) = 1.0f;
                        } else if (ratchet[0x14AE] != 0) {
                            if (moby[0x41] < (s32)*(f32 *)(ratchet + 0x14E0)) {
                                if (DecEq_00656F28(ratchet + 0x19E4, 0xE) && *(f32 *)(ratchet + 0x628) < 37.0f) {
                                    approach_float(ratchet + 0x610, 1.0f, 0.21600002f);
                                } else {
                                    *(s16 *)(ratchet + 0x14BE) = hero_ticks_to_land_mp(ratchet, 60.0f, *(f32 *)(ratchet + 0x1530), -1.0f);
                                    hero_anim_speed_to_frame_mp(ratchet, *(f32 *)(ratchet + 0x14DC), (f32)*(s16 *)(ratchet + 0x14BE),
                                                      *(f32 *)(ratchet + 0x1524), 0.28800002f);
                                }
                                if (w == 0) {
                                    s32 k = (s32)*(f32 *)(ratchet + 0x14E0) + 2;

                                    if (*(f32 *)(ratchet + 0x610) > 1.8f) {
                                        hero_anim_set_mp(ratchet, hero_body_anim_id_mp(ratchet, moby[0x43]), k, 0,
                                                          (f32)(*(s16 *)(ratchet + 0x14BE) + 3));
                                    }
                                }
                                if (*(f32 *)(ratchet + 0x610) < 0.2f) {
                                    *(f32 *)(ratchet + 0x610) = 0.2f;
                                }
                                if (*(f32 *)(ratchet + 0x610) > 2.7f) {
                                    *(f32 *)(ratchet + 0x610) = 2.7f;
                                }
                            }
                            if (DecEq_00656F28(ratchet + 0x19E4, 9) && *(f32 *)(ratchet + 0x14DC) - *(f32 *)(ratchet + 0x628) > 6.0f &&
                                (hero_body_anim_id_mp(ratchet, moby[0x42]) == 8 || hero_body_anim_id_mp(ratchet, moby[0x42]) == 9) &&
                                moby[0x42] == moby[0x43] &&
                                *(f32 *)(ratchet + 0xFB0) < mp_hero_state_tuning.f10[0] * 0.020000001f * 0.1f &&
                                *(f32 *)(ratchet + 0x1A4) < 0.050000004f) {
                                f32 x = 7.0f / *(f32 *)(ratchet + 0x610);

                                if (x > 8.0f) {
                                    x = 8.0f;
                                }
                                hero_anim_set_mp(ratchet, 7, ((s32)*(f32 *)(ratchet + 0x628) + 4) / 2, 0, x);
                                Set_00656F28(ratchet + 0x19E4, 7);
                            }
                            if ((s32)*(f32 *)(ratchet + 0x628) == (s32)*(f32 *)(ratchet + 0x14DC)) {
                                *(f32 *)(ratchet + 0x610) = 0.0f;
                            }
                        }
                        if (ratchet[0x14AC] != 0 && DecEq_00656F28(ratchet + 0x19E4, 0xA)) {
                            if ((*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 3, 0, 0, 1) != 0) {
                                hero_anim_set_mp(ratchet, 5, 0, 0, -2.0f);
                                vec_scale(ratchet + 0x190, ratchet + 0x190, 0.8f);
                            }
                        } else if (ratchet[0x14AC] != 0 && ratchet[0x378] == 0 && *(s16 *)(ratchet + 0x320) == 0 &&
                                   pad_pressed_within(hero_pad_button_for_mp(0x40, *(s32 *)(ratchet + 0x2544)), 7, 0,
                                                     *(void **)(ratchet + 0x2534)) != 0 &&
                                   *(s16 *)(ratchet + 0x2DE) < 3) {
                            if (*(s16 *)(ratchet + 0x3E4) != 0 ||
                                (*(s32 *)(ratchet + 0x1310) == 1 && pad_pressed_within(0x28, 2, 0, *(void **)(ratchet + 0x2534)) != 0 &&
                                 hero_held_item_mp(ratchet) != 0xA)) {
                                if (!DecEq_00656F28(ratchet + 0x19E4, 0x10) && *(f32 *)(ratchet + 0x2468) > 0.9f &&
                                    hero_push_direction_mp(ratchet) != 2 &&
                                    (mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] != 2 || ratchet[0x3E7] != 3)) {
                                    SetState_00656F28(ratchet, 0xB);
                                    break;
                                }
                            }
                            if (*(f32 *)(ratchet + 0xFB0) > mp_hero_state_tuning.f4[0] &&
                                angle_between(*(f32 *)(ratchet + 0xFD0), *(f32 *)(ratchet + 0xB8)) < 1.0471976f &&
                                mp_hero_state_tuning.f10[0] * 0.020000001f * 0.85f < *(f32 *)(ratchet + 0x1A4)) {
                                SetState_00656F28(ratchet, 9);
                            } else {
                                SetState_00656F28(ratchet, 7);
                            }
                        } else {
                            if (ratchet[0x14AC] >= 2 && !DecEq_00656F28(ratchet + 0x19E4, 0xA)) {
                                hero_ground_state_choose_mp(ratchet);
                            } else if (ratchet[0x14AE] != 0 && *(s32 *)(ratchet + 0x2F0) >= *(s16 *)(ratchet + 0x153A) &&
                                       *(f32 *)(ratchet + 0x2AC) > *(f32 *)(ratchet + 0x1520)) {
                                SetState_00656F28(ratchet, 6);
                            }
                            if (DecEq_00656F28(ratchet + 0x19E4, 0x10) && *(s32 *)(ratchet + 0x2F0) >= 0x33 &&
                                *(f32 *)(ratchet + 0x2AC) > 1.5f) {
                                SetState_00656F28(ratchet, 6);
                                break;
                            }
                            e = 0;
                            if (DecEq_00656F28(ratchet + 0x19E4, 7) || DecEq_00656F28(ratchet + 0x19E4, 9) ||
                                DecEq_00656F28(ratchet + 0x19E4, 0x11)) {
                                e = 1;
                            }
                            if (DecB_00656F28(ratchet + 0x310) && ratchet[0x14AC] == 0 && e != 0 &&
                                (!DecEq_00656F28(ratchet + 0x19E4, 0x11) || *(s32 *)(ratchet + 0x2F0) >= 0x16)) {
                                u = 6;
                                /* the same value in both cases, on both discs (retail's movz) */
                                if (DecEq_00656F28(ratchet + 0x19E4, 0x11)) {
                                    u = 6;
                                }
                                if (pad_pressed_within(hero_pad_button_for_mp(0x40, *(s32 *)(ratchet + 0x2544)), u, &press_age,
                                                      *(void **)(ratchet + 0x2534)) != 0 &&
                                    press_age < *(s32 *)(ratchet + 0x2F0)) {
                                    SetState_00656F28(ratchet, 0x11);
                                    break;
                                }
                            }
                            if (DecEq_00656F28(ratchet + 0x19E4, 0xA) || DecEq_00656F28(ratchet + 0x19E4, 0x10)) {
                                if (*(s32 *)(ratchet + 0x2F0) >= 0x16 && *(s16 *)(ratchet + 0x2DA) != 0) {
                                    *(s16 *)(ratchet + 0x1536) = 0x11;
                                }
                            }
                            /* retail evaluates a state test here whose body has no effect */
                            if (DecEq_00656F28(ratchet + 0x19E4, 0xD)) {
                                c = 0;
                            }
                            if (DecEq_00656F28(ratchet + 0x19E4, 0xE) && *(f32 *)(ratchet + 0x2AC) > 4.0f) {
                                if (ratchet[0x14AE] == 0 && *(f32 *)(ratchet + 0x610) < 1.3f) {
                                    approach_float(ratchet + 0x610, 1.3f, 0.120000005f);
                                }
                                *(s16 *)(ratchet + 0x1536) = 0xE;
                            }
                            c = *(s32 *)(ratchet + 0x2F0) - 4;
                            if (c <= 1) {
                                c = 2;
                            }
                            if (c >= 0x1A) {
                                c = 0x19;
                            }
                            if (!(*(unsigned long *)(ratchet + 0x14A8) & ((unsigned long)0xFF0000FF << 32))) {
                                if (pad_pressed_within(hero_pad_button_for_mp(0x40, *(s32 *)(ratchet + 0x2544)), c, 0,
                                                      *(void **)(ratchet + 0x2534)) != 0 ||
                                    DecEq_00656F28(ratchet + 0x19E4, 0xE) || DecEq_00656F28(ratchet + 0x19E4, 0xF) ||
                                    DecEq_00656F28(ratchet + 0x19E4, 0xD)) {
                                    if (!DecEq_00656F28(ratchet + 0x19E4, 0xE) && ratchet[0x1A07] == 0 &&
                                        (ratchet[0x378] == 0 || !(*(f32 *)(ratchet + 0x2AC) < 0.4f)) && ratchet[0x153F] != 0 &&
                                        *(s32 *)(ratchet + 0x2F0) >= 0xD &&
                                        (ratchet[0x14AE] == 0 ||
                                         (*(f32 *)(ratchet + 0x2AC) > 0.7f &&
                                          fabs_asm(hero_up_component_mp(ratchet, ratchet + 0x120)) < 0.11600001f))) {
                                        SetState_00656F28(ratchet, 0xE);
                                    }
                                }
                            }
                            if (*(s32 *)(ratchet + 0x1568) != 0 && !DecEq_00656F28(ratchet + 0x19E4, 0xB)) {
                                SetState_00656F28(ratchet, 0x17);
                            }
                        }
                    }
                }
                    break;
                case 0x16:
                    if (*(f32 *)(ratchet + 0x628) > 12.5f && *(s16 *)(ratchet + 0x2DE) != 0 && *(f32 *)(ratchet + 0x2AC) > 1.0f) {
                        SetState_00656F28(ratchet, 6);
                        break;
                    }
                    if (*(s32 *)(ratchet + 0x2F0) >= 0x17) {
                        if ((u8)LeF_00656F28(ratchet + 0x2476, 0.0f)) {
                            SetState_00656F28(ratchet, 0x39);
                        } else if (ratchet[0x2500] != 0) {
                            SetState_00656F28(ratchet, 0x1D);
                        } else {
                            (*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 0, 0, 0, 1);
                        }
                    }
                    break;
                case 0x8E:
                    if (*(s32 *)(ratchet + 0x618) & 2) {
                        hero_anim_set_mp(ratchet, 0x41, 0, 0, 2.0f);
                    }
                    if (*(s32 *)(ratchet + 0x2F0) >= 0x33) {
                        hero_die_mp(ratchet, 0);
                    }
                    break;
                case 0x1:
                case 0x1D: {
                    u8 f;
                    u8 g;
                    u8 h;
                    s32 t;
                    if (ratchet[0x24FE] != 0) {
                        if (*(f32 *)(ratchet + 0x628) > 34.0f) {
                            ratchet[0x24FE] = 0;
                        }
                        if (ratchet[0x1A14] != 0 && hero_anim_passed_frame_mp(ratchet, 32.0f) != 0) {
                            hero_throw_item_mp(ratchet);
                        }
                    } else {
                        if (hero_body_anim_id_mp(ratchet, moby[0x43]) != hero_fire_sequence_mp(ratchet, 0) && (*(s32 *)(ratchet + 0x618) & 2)) {
                            f = 0;
                            if (ratchet[0x1A07] != 0 && ratchet[0x1A05] != 0 &&
                                ((*(u8 **)(ratchet + 0x2524))[0x43] == *(s32 *)(ratchet + 0x2448) || *(s32 *)(ratchet + 0x748) != 0)) {
                                f = 1;
                            }
                            if (f == 0) {
                                ratchet[0x1A07] = 0;
                                if (ratchet[0x24FD] != 0) {
                                    hero_anim_set_mp(ratchet, 0xD, 0, 0, 7.0f);
                                } else {
                                    hero_anim_set_mp(ratchet, hero_fire_sequence_mp(ratchet, 0), 0, 0, -2.0f);
                                }
                            }
                        }
                        if (ratchet[0x1A05] == 0 || ratchet[0x1A0A] != 0) {
                            if (ratchet[0x24FD] == 0 &&
                                (*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A0) & hero_pad_button_for_mp(8, *(s32 *)(ratchet + 0x2544))) &&
                                *(s16 *)(ratchet + 0x320) == 0) {
                                hero_anim_set_mp(ratchet, 0xD, 0, 0, 7.0f);
                                ratchet[0x24FD] = 1;
                                hero_count_crouch_near_players_mp((O_00656DB0 *)ratchet);
                            } else if (!(*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A0) &
                                         hero_pad_button_for_mp(8, *(s32 *)(ratchet + 0x2544)))) {
                                g = (*(u8 **)(ratchet + 0x2524))[0x43];
                                if (g != 0 && g != 3) {
                                    ratchet[0x24FD] = 0;
                                }
                            }
                        }
                        if (!(*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A0) & hero_pad_button_for_mp(4, *(s32 *)(ratchet + 0x2544)))) {
                            if ((*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A0) & hero_pad_button_for_mp(8, *(s32 *)(ratchet + 0x2544))) &&
                                !(pad_buttons_latest_mp(*(u8 **)(ratchet + 0x2534)) & 0x10) && *(s16 *)(ratchet + 0x320) == 0) {
                                SetState_00656F28(ratchet, 4);
                            } else {
                                (*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 0, 0, 0, 1);
                                if (ratchet[0x1A07] == 0 || (hero_held_item_mp(ratchet) != 6 && hero_held_item_mp(ratchet) != 0xC)) {
                                    s32 k;

                                    t = hero_fire_sequence_mp(ratchet, 1);
                                    k = (*(u8 **)(ratchet + 0x2524))[0x43] == 0x1A ? 10 : 7;
                                    if ((*(u8 **)(ratchet + 0x2524))[0x43] != t) {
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
                    if (*(s32 *)(ratchet + 0x450) != 0 && *(s32 *)(ratchet + 0x61C) == 0 && *(f32 *)(ratchet + 0x628) > 20.0f) {
                        (*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 0, 0, 0, 1);
                    }
                    break;
                case 0x22:
                    if (*(f32 *)(ratchet + 0x628) > 19.0f &&
                        pad_pressed_within(hero_pad_button_for_mp(0x40, *(s32 *)(ratchet + 0x2544)), 9, 0, *(void **)(ratchet + 0x2534)) != 0) {
                        if (*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A0) & hero_pad_button_for_mp(8, *(s32 *)(ratchet + 0x2544))) {
                            hero_crouch_jump_check_mp(ratchet);
                        } else {
                            SetState_00656F28(ratchet, 7);
                        }
                    } else if (*(f32 *)(ratchet + 0x628) >= 21.0f) {
                        (*(MpHeroMethods **)(ratchet + 0x14))->f34(ratchet, 0, 0, 0, 1);
                    }
                    break;
                }
            }
        }
    }
    if (old_state_type != Dec_00656F28(ratchet + 0x19E6)) {
        hero_loop_sounds_stop_mp(ratchet);
    }
    if (old_substate != Dec_00656F28(ratchet + 0x19E5)) {
        *(s32 *)(ratchet + 0x2F8) = 0;
    }
    if (old_anim != moby[0x43]) {
        *(s32 *)(ratchet + 0x2FC) = 0;
    }
}
/* localdecomp:end func_L39_00656F28 */
