#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_change_state_mp.h"
#include "structs/mp_hero.h"
#include "structs/shared_hero_records.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/globals_movie.h"
#include "structs/globals_network.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_0064EA40 */
#include "vu0.h"


extern u8 hero_value_decode_table[];
extern u8 hero_value_spare_handle[];
extern u8 hero_value16_decode_table[];
extern u8 hero_value16_spare_handle[];
extern u32 mp_menu_frame_count;
extern struct MpPlayerSettings mp_player_settings;
extern struct MpNetworkState mp_network_state;

extern s32 hero_can_change_state_mp(void);
extern void hero_state_history_push_mp(struct MpHero *);
extern void clear_moby_transform_history(void *);
extern void rumble_stop_all(s32);
extern void hero_weapon_layers_create_mp(struct MpHero *, u32, u32);
extern void hero_fire_anim_stop_mp(void *);
extern s32 rand_int_mp(s32, s32);
extern void hero_fire_anim_pairs_clear_mp(void *);
extern s32 hero_fire_sequence_mp(void *, s32);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern void hero_camera_set_mp(void *, s32);
extern void hero_eye_height_set_mp(void *);
extern s32 hero_moby_is_wrench_mp(void *, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void hero_play_skin_sound_mp(void *);
extern void hero_loop_sounds_stop_mp(void *);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern u32 hero_walk_anim_start_keyframes[2];
extern f32 hero_flat_length_mp(void *, void *);
extern f32 vec_length_xy(void *);
extern f32 angle_between(f32, f32);
extern void hero_stick_move_mp(void *, s32, f32);
extern s32 hero_stand_fire_anim_start_mp(void *);
extern s32 hero_body_anim_id_mp(void *, s32);
extern void vec_clamp_length(void *, f32);
extern s32 hero_play_sound_mp(void *, s32, s32);
extern void hero_anim_set_loop_mp(void *, s32, s32);
extern void hero_count_crouch_near_players_mp(void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance(void *, void *);
extern f32 rand_range_signed_mp(f32, f32);
extern s32 rumble_start_id(s32, s32);
extern void initialize_moby_transform_history(s32, void *);
extern void moby_trail_add(void *, s32, s32, f32);
extern void hero_footstep_sound_mp(void *, s32, s32, s32, s32);
extern void hero_water_splash_mp(void *, s32, s32, s32);
extern f32 hero_yaw_history_get_mp(void *, s32);
extern s32 hero_push_direction_mp(void *);
extern s32 pad_pressed_within(s32, s32, void *, s32);
extern s32 hero_held_item_mp(void *);
extern u8 hero_jump_anim_by_frame[];
__asm__(".extern D_001D72B0_sda, 4");
extern s32 D_001D72B0_sda;
extern s32 level_frame_counter_mp __attribute__((section(".sdata")));
extern s32 D_001D5BCC_sda __attribute__((section(".sdata")));
extern s32 net_app_channel_0 __attribute__((section(".sdata")));
extern HeroAttackUseStat hero_attack_use_stats[];
extern struct HeroAttackRow hero_attack_table[];
extern void hero_auto_aim_mp(void *, f32, f32, f32);
extern void hero_take_damage_mp(void *, s32);
extern f32 angle_add(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void hero_scale_velocity_mp(void *, f32);
extern struct HeroChangeRecord *damage_queue_get(s32, s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 hero_anim_blend_curves[][25];
extern f32 hero_local_heading_mp(void *, void *, s32);


/* Reads the protected 32-bit value that the one-byte handle refers to: gathers eight bytes from
   the table pool and removes the XOR mask made from the handle's address. Returns 0 for an empty
   handle. */
static __inline__ u32 Dec_0064EA40(u8 *handle) {
    HeroChangeStateProtectedValueBuf work;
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
static __inline__ s32 DecEq_0064EA40(u8 *handle, s32 value) {
    return Dec_0064EA40(handle) == value;
}

/* Returns 1 when the protected value at handle, read as signed, is less than value. */
static __inline__ s32 DecLt_0064EA40(u8 *handle, s32 value) {
    return (s32)Dec_0064EA40(handle) < value;
}

/* Picks the slot for the next write of a protected value: an empty handle takes a new number
   from the pool's counter, a used one is exchanged with the pool's spare slot. */
static __inline__ void Prep_0064EA40(u8 *handle) {
    s32 old_handle;
    if (*handle == 0) {
        *handle = ++hero_value_decode_table[0];
    } else {
        old_handle = *handle;
        *handle = hero_value_spare_handle[0];
        hero_value_spare_handle[0] = old_handle;
    }
}

/* Writes a protected 32-bit value: moves the handle to a fresh slot, masks the value with a key
   taken from the pool and scatters the eight bytes over it. */
static __inline__ void Set_0064EA40(u8 *handle, u32 value) {
    u8 *handle_copy = handle;
    HeroChangeStateProtectedValueBuf work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_0064EA40(handle);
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

/* The same write as Set_0064EA40, without keeping a separate copy of the handle for the key
   lookup. */
static __inline__ void SetNK_0064EA40(u8 *handle, u32 value) {
    HeroChangeStateProtectedValueBuf work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_0064EA40(handle);
    key = ((u32 *)hero_value_decode_table)[((u32)handle * mp_menu_frame_count) % 510];
    k = ((u32)handle - *handle) & 7;
    work.w[0] = (u32)handle ^ key;
    work.w[1] = value ^ key;
    m = *handle + 1;
    d = work.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table[m + ((k + i) & 7) * 255] = *d++;
    }
}

/* zero store: no separate key copy (retail) */
static __inline__ void ClrSet_0064EA40(u8 *handle) {
    HeroChangeStateProtectedValueBuf work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_0064EA40(handle);
    key = ((u32 *)hero_value_decode_table)[((u32)handle * mp_menu_frame_count) % 510];
    k = ((u32)handle - *handle) & 7;
    work.w[0] = (u32)handle ^ key;
    work.w[1] = key;
    m = *handle + 1;
    d = work.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table[m + ((k + i) & 7) * 255] = *d++;
    }
}

/* byte value, step 3 over the 255-stride table */
static __inline__ void SetB_0064EA40(u8 *handle, u8 value) {
    u8 *handle_copy = handle;
    HeroChangeStateProtectedValueBuf work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_0064EA40(handle);
    work.b[4] = value;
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

/* 16-bit value, step 3 over the 255-stride table */
static __inline__ void Set16_0064EA40(u8 *handle, s16 value) {
    u8 *handle_copy = handle;
    HeroChangeStateProtectedValueBuf work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_0064EA40(handle);
    key = ((u32 *)hero_value_decode_table)[((u32)handle_copy * mp_menu_frame_count) % 510];
    k = ((u32)handle - *handle) & 7;
    work.h[2] = value;
    work.w[0] = (u32)handle ^ key;
    work.w[1] = ((work.w[1] & 0xFFFF) | (work.w[1] << 16)) ^ key;
    m = *handle + 1;
    d = work.b;
    for (i = 0; i < 24; i += 3) {
        hero_value_decode_table[m + ((k + i) & 7) * 255] = *d++;
    }
}

/* Reads a protected 16-bit value from the second pool (stride 193). Returns 0 for an empty
   handle. */
static __inline__ s32 Dec3_0064EA40(u8 *handle) {
    HeroChangeStateProtectedValueBuf work;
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

/* Like Prep_0064EA40, for the second pool (stride 193). */
static __inline__ void Prep3_0064EA40(u8 *handle) {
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
static __inline__ void Set3_0064EA40(u8 *handle, u32 value) {
    u8 *handle_copy = handle;
    HeroChangeStateProtectedValueBuf work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep3_0064EA40(handle);
    key = ((u32 *)hero_value16_decode_table)[((u32)handle_copy * mp_menu_frame_count) % 386];
    k = ((u32)handle - *handle) & 7;
    work.w[1] = ((value & 0xFFFF) | (value << 16)) ^ key;
    work.w[0] = (u32)handle ^ key;
    m = *handle + 1;
    d = work.b;
    for (i = 0; i < 24; i += 3) {
        hero_value16_decode_table[((k + i) & 7) * 193 + m] = *d++;
    }
}

/* zero store: no separate key copy (retail) */
static __inline__ void ClrSet3_0064EA40(u8 *handle) {
    HeroChangeStateProtectedValueBuf work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep3_0064EA40(handle);
    key = ((u32 *)hero_value16_decode_table)[((u32)handle * mp_menu_frame_count) % 386];
    k = ((u32)handle - *handle) & 7;
    work.w[1] = key;
    work.w[0] = (u32)handle ^ key;
    m = *handle + 1;
    d = work.b;
    for (i = 0; i < 24; i += 3) {
        hero_value16_decode_table[((k + i) & 7) * 193 + m] = *d++;
    }
}

/* Returns 1 when the hero is in state 1 or 0x1D, or has either of the bytes set. */
static __inline__ s32 Busy_0064EA40(struct MpHero *ratchet) {
    return DecEq_0064EA40(&ratchet->state, 1) || DecEq_0064EA40(&ratchet->state, 0x1D) ||
           ratchet->unk_24FE != 0 || ratchet->unk_2500 != 0;
}

/* Reads a protected signed 16-bit value from the main pool. Returns 0 for an empty handle. */
static __inline__ s16 Dec16_0064EA40(u8 *handle) {
    HeroChangeStateProtectedValueBuf work;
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

/* Reads a protected float: the same scheme as Dec_0064EA40, returning the second word as a
   float. Returns 0 for an empty handle. */
static __inline__ f32 DecF_0064EA40(u8 *handle) {
    HeroChangeStateProtectedValueBuf work;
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

/* Changes the hero to the given state through his virtual change-state method, with arguments 1,
   0, 1. */
static __inline__ void SetState_0064EA40(struct MpHero *ratchet, s32 state) {
    ((HeroVtable *)ratchet->vtable)->unk_34(ratchet, state, 1, 0, 1);
}

/* Copies three floats from src to dst. */
static __inline__ void Copy3_0064EA40(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

/*
 * Sends the other players a 0x1C message with this hero's player number, the given state, the two
 * bytes, his position and his rotation; sends nothing when the word of the network state is set.
 */
static __inline__ void Send_0064EA40(struct MpHero *ratchet, s32 state) {
    HeroChangeStateHeroStatePacket packet;

    packet.player_index = (u8)ratchet->player_index;
    packet.state = state;
    packet.unk_02 = ratchet->unk_44ED;
    packet.unk_03 = ratchet->unk_44EE;
    Copy3_0064EA40(&packet.unk_04, &ratchet->position.x);
    Copy3_0064EA40(&packet.unk_10, &ratchet->rotation.x);
    if (mp_network_state.offline == 0) {
        dme_send_app(mp_network_state.reliable | 0x80, mp_network_state.connection, -1, net_app_channel_0, 0x1C, &packet);
    }
}

/* the packet of Send for the current command, decoded inside */
static __inline__ void SendCur_0064EA40(struct MpHero *ratchet) {
    HeroChangeStateHeroStatePacket packet;

    packet.player_index = (u8)ratchet->player_index;
    packet.state = Dec_0064EA40(&ratchet->state);
    packet.unk_02 = ratchet->unk_44ED;
    packet.unk_03 = ratchet->unk_44EE;
    Copy3_0064EA40(&packet.unk_04, &ratchet->position.x);
    Copy3_0064EA40(&packet.unk_10, &ratchet->rotation.x);
    if (mp_network_state.offline == 0) {
        dme_send_app(mp_network_state.reliable | 0x80, mp_network_state.connection, -1, net_app_channel_0, 0x1C, &packet);
    }
}

/* Changes a multiplayer hero's state: unless skip_check is set, first asks whether the change is
   allowed, then records the old state in the history, stores the new one and sets up its state
   type, movement values, sounds and (when mode is non-zero) animation. Returns 1 if the state
   was entered and 0 if it was refused or redirected to another state. */
s32 hero_change_state_mp(struct MpHero *ratchet, u32 new_state, s32 mode, s32 skip_check, s32 play_effects) {
    s32 moby;
    s32 old_substate;
    s32 had_flag_1a0e;
    s32 had_flag_1a13;

    if (skip_check == 0 && hero_can_change_state_mp() == 0) {
        return 0;
    }
    moby = (s32)ratchet->body_moby;
    hero_state_history_push_mp(ratchet);
    SetNK_0064EA40(&ratchet->state, new_state);
    old_substate = Dec_0064EA40(ratchet->substate);
    ClrSet_0064EA40(ratchet->substate);
    had_flag_1a0e = ratchet->no_hold;
    had_flag_1a13 = ratchet->unk_1A13;
    if (ratchet->can_look == 1) {
        ratchet->can_look = 0;
    }
    ratchet->tilt_disabled = 0;
    ratchet->unk_24FE = 0;
    ratchet->unk_24FF = 0;
    ratchet->unk_2500 = 0;
    ratchet->body_moby->ray_coll = 0;
    SetB_0064EA40(ratchet->unk_1A18, 0);
    ratchet->no_hold = 0;
    ratchet->no_firing = 0;
    if (ratchet->unk_2D0 != 0) {
        ratchet->unk_1A13 = 0;
    }
    clear_moby_transform_history(ratchet->hero_trail);
    if (DecEq_0064EA40(&ratchet->state, 0x66)) {
        ratchet->unk_13D4 = 0;
    }
    if ((u8)Busy_0064EA40(ratchet) == 0) {
        ratchet->unk_24FD = 0;
    }
    if (ratchet->timer_32E == 0) {
        rumble_stop_all((s32)ratchet->pad);
    }
    hero_weapon_layers_create_mp(ratchet, Dec_0064EA40(ratchet->prev_state), Dec_0064EA40(&ratchet->state));

    /* The state type written to +0x19E6 groups states; +0x2450 is set per state as well. */
    switch (new_state) {
    case 0x0:
        ClrSet_0064EA40(ratchet->state_type);
        ratchet->camera_request = 0;
        if (ratchet->item_in_hand == 2) {
            hero_fire_anim_stop_mp(ratchet);
        }
        ratchet->idle_look_timer = rand_int_mp(0x2A, 0x53);
        hero_fire_anim_pairs_clear_mp(ratchet);
        ratchet->momentum = ratchet->resolved_velocity;
        if (ratchet->unk_378 != 0 && ratchet->frames_off_ground == 0) {
            SetState_0064EA40(ratchet, 0x78);
            return 0;
        }
        if (mode != 0) {
            hero_anim_set_mp(ratchet, hero_fire_sequence_mp(ratchet, 0), 0, 0, -1.0f);
        }
        break;
    case 0x66:
        ClrSet_0064EA40(ratchet->state_type);
        ratchet->camera_request = 0;
        qzero(&ratchet->momentum);
        if (mode != 0) {
            hero_anim_set_mp(ratchet, hero_fire_sequence_mp(ratchet, 0), 0, 0, -1.0f);
        }
        break;
    case 0x39:
        Set_0064EA40(ratchet->state_type, 0x14);
        ratchet->momentum = ratchet->resolved_velocity;
        ratchet->camera_request = 0;
        if (mode != 0) {
            hero_anim_set_mp(ratchet, 0x34, 0, 0x18, 10.0f);
            hero_play_skin_sound_mp(ratchet);
        }
        break;
    case 0x90:
        Set_0064EA40(ratchet->state_type, 0x14);
        ratchet->camera_request = 0;
        if (mp_player_settings.time[ratchet->player_index] == 2) {
            hero_camera_set_mp(ratchet, 1);
        }
        if (ratchet->position.x < 2.0f || 1021.0f < ratchet->position.x ||
            ratchet->position.y < 2.0f || 1021.0f < ratchet->position.y ||
            ratchet->position.z < 2.0f || 1021.0f < ratchet->position.z) {
            if (ratchet->position.x < 2.0f) {
                ratchet->position.x = 2.0f;
            }
            if (1021.0f < ratchet->position.x) {
                ratchet->position.x = 1021.0f;
            }
            if (ratchet->position.y < 2.0f) {
                ratchet->position.y = 2.0f;
            }
            if (1021.0f < ratchet->position.y) {
                ratchet->position.y = 1021.0f;
            }
            if (ratchet->position.z < 2.0f) {
                ratchet->position.z = 2.0f;
            }
            if (1021.0f < ratchet->position.z) {
                ratchet->position.z = 1021.0f;
            }
        }
        break;
    case 0x1:
        ClrSet_0064EA40(ratchet->state_type);
        ratchet->camera_request = 4;
        if (DecEq_0064EA40(ratchet->prev_state_type, 0xC)) {
            ratchet->unk_24FD = 1;
        }
        hero_eye_height_set_mp(ratchet);
        if (ratchet->unk_1A05 == 0) {
            s32 st = hero_fire_sequence_mp(ratchet, 1);
            if (ratchet->body_moby->cur_seq != st && mode != 0) {
                hero_anim_set_mp(ratchet, st, 0, 0, 15.0f);
            }
        }
        break;
    case 0x2:
    case 0x72:
        Set_0064EA40(ratchet->state_type, 1);
        ratchet->camera_request = 0;
        if (!DecEq_0064EA40(ratchet->prev_state_type, 4) && !DecEq_0064EA40(ratchet->prev_state_type2, 4)) {
            ratchet->ground_speed = hero_flat_length_mp(ratchet, &ratchet->resolved_velocity);
        }
        ratchet->run_dir = ratchet->matrix_x;
        ratchet->run_yaw = ratchet->rotation.z;
        ratchet->release_flag = 0;
        if (0.14000002f < ratchet->ground_speed) {
            ratchet->ground_speed = 0.14000002f;
        }
        ratchet->skid = 0;
        hero_stick_move_mp(ratchet, 0, 1.0f);
        if (angle_between(ratchet->rotation.z, ratchet->move_yaw) > 1.5707964f) {
            if (DecEq_0064EA40(ratchet->prev_state_type, 4) || DecEq_0064EA40(ratchet->prev_state, 3) ||
                DecEq_0064EA40(ratchet->prev_state2, 3)) {
                *(s32 *)&ratchet->ground_speed = 0;
            }
        }
        if (ratchet->unk_378 != 0 && (ratchet->frames_off_ground == 0 || ratchet->ground_distance < 0.3f)) {
            SetState_0064EA40(ratchet, 0x78);
            return 0;
        }
        ClrSet_0064EA40(ratchet->substate);
        ratchet->unk_142C = 0;
        ratchet->unk_142E = 0;
        if (mode != 0) {
            s32 n;
            s32 t;
            n = 7;
            t = DecF_0064EA40(ratchet->health) == 1.0f;
            if (t) {
                n = 10;
            }
            if (DecEq_0064EA40(ratchet->prev_state2, 0x22) || DecEq_0064EA40(ratchet->prev_state, 0x22)) {
                n = 0xC;
            }
            if (DecEq_0064EA40(ratchet->prev_state2, 0x85) || DecEq_0064EA40(ratchet->prev_state, 0x85)) {
                n = 0xC;
            }
            if (DecEq_0064EA40(ratchet->prev_state, 0x13)) {
                n = 0xB;
            }
            if (DecEq_0064EA40(ratchet->prev_state2, 6) || DecEq_0064EA40(ratchet->prev_state2, 0x2C)) {
                n = 0xF;
            }
            if (DecEq_0064EA40(ratchet->prev_state_type2, 4) && ratchet->landed_frames >= 5) {
                n = 0xB;
            }
            hero_anim_set_mp(ratchet, Dec_0064EA40(ratchet->substate) + 3, hero_walk_anim_start_keyframes[Dec_0064EA40(ratchet->substate)], 0, n);
        }
        break;
    case 0x7D:
        {
        s32 n7D;
        Set_0064EA40(ratchet->state_type, 0x1C);
        n7D = -2;
        ratchet->velocity = ratchet->outside_push;
        ratchet->camera_request = 0;
        if (ratchet->item_on_feet != 0xF) {
            Set3_0064EA40(ratchet->unk_1A26, ratchet->item_on_feet);
            { s32 st = 0xF; Set3_0064EA40(ratchet->unk_1A1A, st); }
        }
        if (mode != 0) {
            hero_anim_set_mp(ratchet, 0x3A, 0, 0, n7D);
        }
        }
        break;
    case 0x64:
        Set_0064EA40(ratchet->state_type, 1);
        ratchet->camera_request = 0;
        ratchet->ground_speed = vec_length_xy(&ratchet->resolved_velocity);
        ratchet->tilt_disabled = 1;
        hero_fire_anim_stop_mp(ratchet);
        if (mode != 0) {
            hero_anim_set_mp(ratchet, Dec_0064EA40(ratchet->substate) + 3, hero_walk_anim_start_keyframes[Dec_0064EA40(ratchet->substate)], 0, 7.0f);
        }
        break;
    case 0x3:
        Set_0064EA40(ratchet->state_type, 1);
        ratchet->momentum = ratchet->resolved_velocity;
        ratchet->camera_request = 0;
        if (ratchet->unk_378 != 0 && ratchet->frames_off_ground == 0) {
            SetState_0064EA40(ratchet, 0x78);
            return 0;
        }
        if (hero_stand_fire_anim_start_mp(ratchet) != 0) {
            return 0;
        }
        if (mode != 0) {
            f32 f;
            s32 n;
            f = ratchet->anim_frame;
            n = 6;
            if (hero_body_anim_id_mp(ratchet, ((struct Moby *)moby)->prev_seq) == 4 && 3.0f < f && f < 16.0f) {
                n = 5;
            }
            hero_anim_set_mp(ratchet, n, 4, 0, 7.0f);
        }
        break;
    case 0x65:
        Set_0064EA40(ratchet->state_type, 1);
        ratchet->camera_request = 0;
        ratchet->ground_speed = hero_flat_length_mp(ratchet, &ratchet->resolved_velocity);
        ratchet->momentum = ratchet->resolved_velocity;
        if (mode != 0) {
            f32 f;
            s32 n;
            f = ratchet->anim_frame;
            n = 6;
            if (hero_body_anim_id_mp(ratchet, ((struct Moby *)moby)->prev_seq) == 4 && 3.0f < f && f < 16.0f) {
                n = 5;
            }
            hero_anim_set_mp(ratchet, n, 4, 0, 7.0f);
        }
        break;
    case 0x4:
        Set_0064EA40(ratchet->state_type, 0xC);
        ratchet->camera_request = 0;
        ratchet->ground_speed = vec_length_xy(&ratchet->resolved_velocity);
        if (0.14000002f < ratchet->ground_speed) {
            ratchet->ground_speed = 0.14000002f;
        }
        if (ratchet->unk_378 != 0 && ratchet->frames_off_ground == 0) {
            SetState_0064EA40(ratchet, 0x78);
            return 0;
        }
        ratchet->momentum = ratchet->resolved_velocity;
        vec_clamp_length(&ratchet->momentum, 0.14000002f);
        if (0.07000001f < ratchet->unk_1A8) {
            hero_play_sound_mp(ratchet, 9, 0);
        }
        if (mode != 0) {
            if (ratchet->body_moby->prev_seq == hero_fire_sequence_mp(ratchet, 0)) {
                hero_anim_set_mp(ratchet, 0xD, 2, 0, 7.0f);
            } else {
                hero_anim_set_mp(ratchet, 0xD, 2, 0, 12.0f);
            }
            hero_anim_set_loop_mp(ratchet, 3, 0x12);
        }
        hero_count_crouch_near_players_mp(ratchet);
        break;
    /* Probably the swing states: the moby at +0x15E0 gives the point and, through its pvars, the
       constants. */
    case 0x2B:
        Set_0064EA40(ratchet->state_type, 0xE);
        {
            struct Moby *o = ratchet->best_target;
            qzero(&ratchet->direction_C0);
            ratchet->camera_request = 7;
            ratchet->swing_target_moby = o;
            ratchet->swing_hooked = 0;
            ratchet->swing_length_vel = 0;
            ratchet->swing_anim_dir = 0;
            ratchet->swing_entry_push = 1;
            ratchet->tilt_disabled = 1;
            ratchet->swing_rope_spring_k = 0.036000002f;
            ratchet->swing_rope_damping = 0.47520003f;
            ratchet->damage = 0.22000001f;
            ratchet->timer_332 = 0x21;
            ratchet->swing_push_speed = 0;
            ratchet->swing_yaw_vel = 0;
            if (o != 0) {
                struct HeroChangeRecord *p = o->pvar;
                ratchet->swing_rest_length = p->swing_rest_length;
                if (p->unk_10 == *(f32 *)&ratchet->swing_length_vel) {
                    p->unk_14 = p->unk_0C;
                } else {
                    p->unk_14 = p->unk_10;
                }
                if (p->swing_rope_spring_k != 0.0f) {
                    ratchet->swing_rope_spring_k = p->swing_rope_spring_k;
                }
                if (p->damping != 0.0f) {
                    ratchet->swing_rope_damping = p->damping;
                }
                if (p->damage != 0.0f) {
                    ratchet->damage = p->damage;
                }
                ratchet->swing_yaw = fast_atan2(((struct HeroChangeStateRecord2 *)ratchet->swing_target_moby)->unk_10 - ratchet->position.x,
                                                     ((struct HeroChangeStateRecord2 *)ratchet->swing_target_moby)->unk_14 - ratchet->position.y);
                ratchet->swing_length = vec_distance(&ratchet->position, (u8 *)ratchet->swing_target_moby + 0x10);
            }
        }
        ratchet->swing_gravity = 0.0108f;
        if (DecEq_0064EA40(ratchet->prev_state_type, 4)) {
            ratchet->swing_gravity = ratchet->gravity_1530.x;
        } else if (DecEq_0064EA40(ratchet->prev_state_type, 2)) {
            ratchet->swing_gravity = ratchet->gravity_15C0;
        }
        if (mode != 0) {
            hero_anim_set_mp(ratchet, 0x2C, 0, 0, 9.0f);
            ratchet->anim_speed = 0.7f;
        }
        break;
    case 0x2C:
        Set_0064EA40(ratchet->state_type, 2);
        ratchet->camera_request = 7;
        qzero(&ratchet->direction_C0);
        ratchet->velocity = ratchet->resolved_velocity;
        if (mode != 0) {
            hero_anim_set_mp(ratchet, 0xB, 0, 0, 12.0f);
        }
        break;
    case 0x17:
        Set_0064EA40(ratchet->state_type, 3);
        ratchet->camera_request = 0xD;
        ratchet->ledge_pull_gravity = 0.0088f;
        ratchet->ledge_smoothed_z = ratchet->position.z;
        if (DecEq_0064EA40(ratchet->prev_state_type, 4)) {
            ratchet->ledge_pull_gravity = ratchet->gravity_1530.x;
            ratchet->ledge_smoothed_z = ratchet->smoothed_ground_z;
        }
        ratchet->no_firing = 1;
        ratchet->tilt_disabled = 1;
        if (ratchet->item_in_hand == 2) {
            hero_fire_anim_stop_mp(ratchet);
        }
        if (mode != 0) {
            if (0.07000001f < ratchet->flat_speed) {
                hero_anim_set_mp(ratchet, 0x20, 0, 0, 7.0f);
            } else {
                hero_anim_set_mp(ratchet, 0x20, 1, 0, 9.0f);
            }
        }
        if (ratchet->is_local != 0) {
            Send_0064EA40(ratchet, 0x17);
        }
        break;
    case 0x18:
        Set_0064EA40(ratchet->state_type, 3);
        ratchet->camera_request = 0xD;
        ratchet->no_firing = 1;
        ratchet->tilt_disabled = 1;
        if (mode != 0) {
            hero_anim_set_mp(ratchet, 0x21, 0, 0, 5.0f);
        }
        break;
    case 0x19:
        Set_0064EA40(ratchet->state_type, 3);
        ratchet->camera_request = 0xD;
        ratchet->no_firing = 1;
        ratchet->tilt_disabled = 1;
        if (mode != 0) {
            hero_anim_set_mp(ratchet, 0x23, 0, 0, 5.0f);
        }
        break;
    case 0x1A:
        Set_0064EA40(ratchet->state_type, 3);
        ratchet->camera_request = 0xD;
        ratchet->no_firing = 1;
        ratchet->tilt_disabled = 1;
        if (mode != 0) {
            hero_anim_set_mp(ratchet, 0x24, 0, 0, 5.0f);
        }
        break;
    /* 0x78 is entered instead of other states while the byte at +0x378 is set and the timer at
       +0x2DC is zero. */
    case 0x78:
        Set_0064EA40(ratchet->state_type, 2);
        ratchet->camera_request = 0;
        ratchet->velocity = ratchet->resolved_velocity;
        if (mode != 0) {
            hero_anim_set_mp(ratchet, 0xB, 0, 0, 10.0f);
        }
        break;
    case 0x6:
    case 0x76:
        Set_0064EA40(ratchet->state_type, 2);
        ratchet->camera_request = 0;
        if (DecEq_0064EA40(&ratchet->state, 0x76)) {
            Set_0064EA40(ratchet->state_type, 0x14);
        }
        ratchet->gravity_15C0 = 0.0088f;
        ratchet->unk_15C4 = 0.0028000001f;
        ClrSet_0064EA40(ratchet->substate);
        if (DecEq_0064EA40(&ratchet->state, 0x76)) {
            if (play_effects != 0) {
                ratchet->unk_2490 = hero_play_sound_mp(ratchet, 0xE, 0x20);
                ratchet->unk_15D0 = rand_range_signed_mp(0.06283186f, 0.08726647f);
                ratchet->unk_15D4 = rand_range_signed_mp(0.06283186f, 0.08726647f);
            } else {
                Set_0064EA40(ratchet->substate, 8);
                *(s32 *)&ratchet->gravity_15C0 = 0;
                ratchet->unk_15C4 = 0.0028000001f;
                *(s32 *)&ratchet->unk_15D0 = 0;
                *(s32 *)&ratchet->unk_15D4 = 0;
            }
        }
        ratchet->velocity = ratchet->resolved_velocity;
        if (mode != 0) {
            if (1.75f < ratchet->ground_distance) {
                hero_anim_set_mp(ratchet, 0xB, 0, 0, 10.0f);
                Set_0064EA40(ratchet->substate, 1);
            } else {
                hero_anim_set_mp(ratchet, 0xA, 0, 0, 8.0f);
            }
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
    case 0x28:
    case 0x29:
    case 0x38:
    case 0x68:
    case 0x70:
    case 0x83:
        if (!DecEq_0064EA40(&ratchet->state, 0x83) && ratchet->unk_2CC != 0 && ratchet->unk_2D0 != 0 &&
            ((struct Moby *)ratchet->unk_2CC)->oclass == 0x10C4) {
            SetState_0064EA40(ratchet, 0x83);
            return 0;
        }
        if (!DecEq_0064EA40(&ratchet->state, 0x70) && ratchet->magnet_mode == 1 && new_state != 0xE && new_state != 0x38 &&
            D_001D72B0_sda == 0) {
            SetState_0064EA40(ratchet, 0x70);
            return 0;
        }
        if (Dec16_0064EA40(ratchet->unk_318) != 0) {
            { u8 *q = &ratchet->state; Set_0064EA40(q, Dec_0064EA40(ratchet->prev_state)); }
            Set_0064EA40(ratchet->substate, old_substate);
            ratchet->state_timer = Dec_0064EA40(ratchet->prev_state_timer);
            return 0;
        }
        Set_0064EA40(ratchet->state_type, 4);
        if (new_state == 0x28 || new_state == 0x29) {
            ratchet->camera_request = 3;
        } else {
            ratchet->camera_request = 0x50;
        }
        if (DecEq_0064EA40(&ratchet->state, 7) || DecEq_0064EA40(&ratchet->state, 0xF) || DecEq_0064EA40(&ratchet->state, 0xD) ||
            (DecEq_0064EA40(&ratchet->state, 0xB) && !DecEq_0064EA40(ratchet->prev_state_type, 4))) {
            s32 n;
            n = ratchet->ground_sound_class;
            hero_footstep_sound_mp(ratchet, n, 0, 0, 0x1E);
            hero_footstep_sound_mp(ratchet, n, 1, 0, 0x1E);
        }
        ratchet->velocity = ratchet->resolved_velocity;
        if (ratchet->unk_2C8 != 0 && ratchet->position.z < ratchet->ground_z_2C0 + 0.5f) {
            hero_water_splash_mp(ratchet, 3, 0x10, 0);
        }
        ratchet->smoothed_ground_z = ratchet->position.z;
        ratchet->gravity_1530.x = 0.011880001f;
        ratchet->velocity_key = -1;
        ratchet->jump_air_accel = 0.008f;
        ratchet->jump_air_decel = 0.0044f;
        ratchet->fall_start_distance = 2.5f;
        *(s16 *)&ratchet->gravity_1530.z = ratchet->on_ice_ground;
        ratchet->jump_max_frames = 0x43;
        ((HeroChangeStateMpRatchet *)ratchet)->unk_153A = 0x3A;
        ratchet->jump_anim_retime_scale = 0.5f;
        ratchet->jump_air_max = 0.14500001f;
        ratchet->jump_air_turn_cap = 0.30019665f;
        ratchet->jump_max_fall = 1.0000001f;
        ratchet->past_jump_apex = 0;
        ratchet->landed_frames = 0;
        ratchet->jump_pending = 0;
        ratchet->jump_given = 0;
        ratchet->unk_14AD = 0;
        *(s16 *)&ratchet->gravity_1530.y = 0;
        *(u8 *)&ratchet->gravity_1530.w = 0;
        ((u8 *)ratchet)[0x153E] = 0;
        ((u8 *)ratchet)[0x153F] = 0;
        ((HeroChangeStateMpRatchet *)ratchet)->unk_1536 = 0;
        *(s32 *)&ratchet->jump_apex_gravity = 0;
        ratchet->unk_14AF = 0;
        ratchet->unk_2492 = 0;
        if (DecEq_0064EA40(&ratchet->state, 7)) {
            ratchet->jump_capsule_bottom = 0.6f;
            ratchet->jump_peak_frame = 18.0f;
            ratchet->jump_land_frame = 30.0f;
            ratchet->jump_land_key = 12.0f;
            ratchet->jump_max_height = 2.7f;
            ratchet->jump_height = 1.42f;
            ratchet->jump_push_frames = 1;
            *(u8 *)&ratchet->gravity_1530.w = 1;
            ((u8 *)ratchet)[0x153E] = 1;
            ratchet->jump_min_height = 1.42f;
            ratchet->jump_up_frames = 0xE;
            ((u8 *)ratchet)[0x153F] = 1;
            ratchet->jump_apex_gravity = ratchet->gravity_1530.x * 1.17f;
        } else if (DecEq_0064EA40(&ratchet->state, 0x83)) {
            ratchet->jump_push_frames = 1;
            ratchet->jump_capsule_bottom = 0.6f;
            ratchet->jump_peak_frame = 18.0f;
            ratchet->jump_land_frame = 30.0f;
            ratchet->jump_land_key = 12.0f;
            ratchet->jump_max_height = ratchet->jump_height_override + 0.5f;
            ratchet->jump_min_height = ratchet->jump_height = ratchet->jump_height_override;
            ratchet->jump_up_frames = 0xE;
            ratchet->jump_max_frames = 0x14D;
            ratchet->fall_start_distance = 300.0f;
            ratchet->gravity_1530.x = ratchet->pull_length * 0.00040000002f;
            ((HeroChangeStateMpRatchet *)ratchet)->unk_153A = ((HeroChangeStateMpRatchet *)ratchet)->unk_1536 = 0x3E8;
            ratchet->jump_air_max = 0.14000002f;
            if (ratchet->is_local == 0 || ratchet->look_cam_mode != 2) {
                initialize_moby_transform_history((s32)ratchet->body_moby, ratchet->hero_trail);
                moby_trail_add(ratchet->hero_trail, 0x46, 2, 0.0f);
                moby_trail_add(ratchet->hero_trail, 0x23, 4, 0.0f);
                moby_trail_add(ratchet->hero_trail, 0x11, 6, 0.0f);
            }
        } else if (DecEq_0064EA40(&ratchet->state, 9)) {
            ratchet->jump_capsule_bottom = 0.6f;
            ratchet->jump_peak_frame = 18.0f;
            ratchet->jump_land_frame = 29.0f;
            ratchet->jump_land_key = 10.0f;
            ratchet->jump_max_height = 2.7f;
            ratchet->jump_min_height = ratchet->jump_height = 1.42f;
            ratchet->jump_up_frames = 0xE;
            ratchet->jump_air_max = 0.14500001f;
            ratchet->jump_push_frames = 1;
            *(u8 *)&ratchet->gravity_1530.w = 1;
            ((u8 *)ratchet)[0x153E] = 1;
            ((u8 *)ratchet)[0x153F] = 1;
        } else if (DecEq_0064EA40(&ratchet->state, 0x70)) {
            ratchet->jump_capsule_bottom = 0.6f;
            ratchet->jump_peak_frame = 18.0f;
            ratchet->jump_land_frame = 30.0f;
            ratchet->jump_land_key = 12.0f;
            ratchet->jump_max_height = 2.75f;
            ratchet->jump_min_height = ratchet->jump_height = 2.7f;
            ratchet->jump_up_frames = ratchet->jump_push_frames = 4;
            ratchet->unk_14AF = *(u8 *)&ratchet->gravity_1530.w = 1;
            ratchet->jump_air_max = ratchet->jump_air_max * 1.17f;
            ((u8 *)ratchet)[0x153E] = 0;
            ((u8 *)ratchet)[0x153F] = 0;
        } else if (DecEq_0064EA40(&ratchet->state, 0xA)) {
            ratchet->jump_push_frames = 4;
            ratchet->jump_capsule_bottom = 0.6f;
            ratchet->jump_peak_frame = 18.0f;
            ratchet->jump_land_frame = 29.0f;
            ratchet->jump_land_key = 10.0f;
            ratchet->jump_max_height = 1.95f;
            ratchet->jump_min_height = ratchet->jump_height = 1.9f;
            ratchet->jump_up_frames = 0xC;
            ratchet->gravity_1530.x = 0.0044f;
            ((u8 *)ratchet)[0x153E] = 1;
            ratchet->jump_max_frames = 0x64;
            ((HeroChangeStateMpRatchet *)ratchet)->unk_153A = 0x4B;
            ((HeroChangeStateMpRatchet *)ratchet)->unk_1536 = 0x3A;
        } else if (DecEq_0064EA40(&ratchet->state, 0x10)) {
            ratchet->jump_push_frames = 4;
            ratchet->jump_capsule_bottom = 0.8f;
            ratchet->jump_peak_frame = 18.0f;
            ratchet->jump_land_frame = 30.0f;
            ratchet->jump_land_key = 11.0f;
            ratchet->jump_max_height = 1.55f;
            ratchet->jump_min_height = ratchet->jump_height = 1.5f;
            ratchet->jump_up_frames = 1;
            rumble_start_id(0x14, (s32)ratchet->pad);
            ratchet->jump_min_height = ratchet->jump_height = 0.4f;
            ratchet->jump_max_height = 0.9f;
            if ((ratchet->is_local == 0 || ratchet->look_cam_mode != 2) && ratchet->unk_1B4 < 0.40000004f) {
                initialize_moby_transform_history((s32)ratchet->body_moby, ratchet->hero_trail);
                moby_trail_add(ratchet->hero_trail, 0x28, 2, 0.0f);
                moby_trail_add(ratchet->hero_trail, 0x14, 4, 0.0f);
                moby_trail_add(ratchet->hero_trail, 0xA, 6, 0.0f);
            }
            ((u8 *)ratchet)[0x153E] = 1;
            ratchet->speed_target2 = 0.23000002f;
            if (1.4f < ratchet->ground_distance) {
                ratchet->speed_target2 = 0.11400001f;
            }
            ratchet->gravity_1530.x = 0.0034000003f;
            ratchet->jump_air_accel = 0.0176f;
            ratchet->jump_air_decel = 0.020000001f;
        } else if (DecEq_0064EA40(&ratchet->state, 0x1B)) {
            ratchet->jump_push_frames = 8;
            ratchet->jump_capsule_bottom = 0.85f;
            ratchet->jump_peak_frame = 20.0f;
            ratchet->jump_land_frame = 29.0f;
            ratchet->jump_land_key = 10.0f;
            ratchet->jump_max_height = 2.05f;
            ratchet->jump_min_height = ratchet->jump_height = 2.0f;
            ratchet->jump_anim_retime_scale = 1.0f;
            ratchet->gravity_1530.x = 0.010000001f;
            ratchet->jump_up_frames = 1;
            ratchet->jump_forward_step = 0;
            ratchet->unk_14AF = 1;
            ratchet->no_firing = 1;
            ratchet->tilt_disabled = 1;
            ((u8 *)ratchet)[0x153E] = 1;
        } else if (DecEq_0064EA40(&ratchet->state, 0x11)) {
            ratchet->jump_push_frames = 7;
            ratchet->jump_capsule_bottom = 0.6f;
            ratchet->jump_peak_frame = 12.0f;
            ratchet->jump_land_frame = 20.0f;
            ratchet->jump_land_key = 10.0f;
            ratchet->jump_up_frames = 0xA;
            if (ratchet->unk_2494 != 0) {
                ratchet->boost_jump_speed = 0.09800001f;
                ratchet->jump_max_height = 3.35f;
                ratchet->jump_min_height = 3.3f;
            } else {
                ratchet->boost_jump_speed = 0.034f;
                ratchet->jump_max_height = 1.85f;
                ratchet->jump_min_height = 1.8f;
            }
            ratchet->jump_height = ratchet->jump_min_height;
            ratchet->unk_14AF = 1;
            rumble_start_id(0x1B, (s32)ratchet->pad);
            ((HeroChangeStateMpRatchet *)ratchet)->unk_153A = 0x43;
            ratchet->gravity_1530.x = 0.011600001f;
            ratchet->wall_jump_normal = ratchet->wall_normal;
            ratchet->unk_2492 = 1;
            ratchet->no_hold = 1;
            *(u8 *)&ratchet->gravity_1530.w = 1;
        } else if (DecEq_0064EA40(&ratchet->state, 0xD)) {
            ratchet->jump_push_frames = 7;
            ratchet->jump_capsule_bottom = 0.6f;
            ratchet->jump_peak_frame = 26.0f;
            ratchet->jump_land_frame = 38.0f;
            ratchet->jump_land_key = 18.0f;
            ratchet->jump_max_height = 4.07f;
            ratchet->jump_up_frames = 0xC;
            ratchet->jump_min_height = ratchet->jump_height = 4.0f;
            rumble_start_id(0x14, (s32)ratchet->pad);
            ratchet->fall_start_distance = 4.5f;
            ratchet->jump_max_frames = 0x64;
            ratchet->jump_air_max = 0.038000003f;
            ((HeroChangeStateMpRatchet *)ratchet)->unk_1536 = 0x1F;
            if ((ratchet->is_local == 0 || ratchet->look_cam_mode != 2) && ratchet->unk_1B4 < 0.40000004f) {
                initialize_moby_transform_history((s32)ratchet->body_moby, ratchet->hero_trail);
                moby_trail_add(ratchet->hero_trail, 0x28, 3, 0.0f);
                moby_trail_add(ratchet->hero_trail, 0x14, 5, 0.0f);
            }
            ((u8 *)ratchet)[0x153E] = 1;
        } else if (DecEq_0064EA40(&ratchet->state, 0xE)) {
            f32 f;
            f = 0.7f;
            if (ratchet->ground_distance < 2.0f) {
                f = (2.5f - ratchet->ground_distance) * 0.5f + f;
            }
            ratchet->jump_push_frames = -1;
            ratchet->jump_capsule_bottom = 0.6f;
            ratchet->jump_peak_frame = 32.0f;
            ratchet->jump_land_frame = 43.0f;
            ratchet->jump_land_key = 19.0f;
            ratchet->jump_max_height = f + 0.05f;
            ratchet->jump_min_height = ratchet->jump_height = f;
            ratchet->jump_up_frames = 0xC;
            ratchet->jump_anim_retime_scale = 1.0f;
            ratchet->jump_air_max = 0.095000006f;
            ((HeroChangeStateMpRatchet *)ratchet)->unk_1536 = 0x19;
        } else if (DecEq_0064EA40(&ratchet->state, 0xB)) {
            ratchet->jump_capsule_bottom = 0.6f;
            ratchet->jump_peak_frame = 18.0f;
            ratchet->jump_land_frame = 31.0f;
            ratchet->jump_max_height = 3.25f;
            ratchet->jump_min_height = ratchet->jump_height = 3.2f;
            ratchet->jump_land_key = 24.0f;
            ratchet->jump_push_frames = 1;
            ratchet->jump_up_frames = 0xC;
            ratchet->fall_start_distance = 4.5f;
            ((HeroChangeStateMpRatchet *)ratchet)->unk_153A = 0x2A;
            ratchet->jump_anim_retime_scale = 1.0f;
            ratchet->unk_14AF = 1;
            ratchet->flip_yaw = hero_yaw_history_get_mp(ratchet, 8);
            ratchet->flip_facing_vec = ratchet->matrix_x;
            ratchet->flip_direction = hero_push_direction_mp(ratchet);
            ratchet->flip_drift_yaw = ratchet->move_yaw;
            ratchet->flip_move_dir = ratchet->move_dir;
            if (0.030000001f < ratchet->flat_speed) {
                ratchet->flip_target_speed = ratchet->flat_speed;
            } else {
                *(s32 *)&ratchet->flip_target_speed = 0;
            }
            *(u8 *)&ratchet->gravity_1530.w = 1;
            ratchet->flip_drift_speed = 0;
            if ((ratchet->lockon_strafing == 0 &&
                 (ratchet->look_cam_mode != 1 || pad_pressed_within(0x28, 2, 0, (s32)ratchet->pad) == 0 ||
                  hero_held_item_mp(ratchet) == 10)) ||
                DecEq_0064EA40(&ratchet->state, 0x10)) {
                ((u8 *)ratchet)[0x153D] = 0;
            } else if (0.3f < ratchet->stick_mag) {
                hero_stick_move_mp(ratchet, 0, ratchet->target_speed);
                ratchet->flip_drift_yaw = ratchet->move_yaw;
                ratchet->flip_move_dir = ratchet->flip_move_dir2;
                *(f32 *)&ratchet->flip_drift_speed = 0.10000001f;
                ((u8 *)ratchet)[0x153D] = 1;
            } else {
                ((u8 *)ratchet)[0x153D] = 0;
            }
            ((u8 *)ratchet)[0x153E] = 1;
        }
        if (ratchet->fall_start_distance == 0.0f) {
            ratchet->fall_start_distance = ratchet->jump_height * 1.5f;
        }
        if (mode == 0) {
            break;
        }
        if (DecEq_0064EA40(&ratchet->state, 7)) {
            hero_anim_set_mp(ratchet, 7, 1, 0, -4.0f);
        } else if (DecEq_0064EA40(&ratchet->state, 0x70)) {
            hero_anim_set_mp(ratchet, 7, 0, 0, 4.0f);
        } else if (DecEq_0064EA40(&ratchet->state, 0x83)) {
            hero_anim_set_mp(ratchet, 7, 0, 0, 4.0f);
        } else if (DecEq_0064EA40(&ratchet->state, 9)) {
            s32 n;
            s32 t;
            n = 8;
            t = ratchet->anim_frame;
            if (hero_body_anim_id_mp(ratchet, ((struct Moby *)moby)->prev_seq) == 4) {
                n = hero_jump_anim_by_frame[t];
            }
            hero_anim_set_mp(ratchet, n, 0, 0, 4.0f);
        } else if (DecEq_0064EA40(&ratchet->state, 0xA)) {
            hero_anim_set_mp(ratchet, 0x12, 0, 0, 4.0f);
        } else if (DecEq_0064EA40(&ratchet->state, 0x10)) {
            if (DecEq_0064EA40(ratchet->prev_state_type, 4) || (DecEq_0064EA40(ratchet->prev_state, 4) && ratchet->state_timer < 6)) {
                hero_anim_set_mp(ratchet, 0x25, 0, 0, 7.0f);
                ratchet->jump_push_frames += 2;
            } else {
                hero_anim_set_mp(ratchet, 0x25, 0, 0, 4.0f);
            }
        } else if (DecEq_0064EA40(&ratchet->state, 0x1B)) {
            hero_anim_set_mp(ratchet, 0x22, 0, 0, 3.0f);
        } else if (DecEq_0064EA40(&ratchet->state, 0xD)) {
            hero_anim_set_mp(ratchet, 0x11, 0, 0, 4.0f);
        } else if (DecEq_0064EA40(&ratchet->state, 0xE)) {
            hero_anim_set_mp(ratchet, 0x16, 3, 0, 6.0f);
            ratchet->anim_speed = 0.96000004f;
        } else if (DecEq_0064EA40(&ratchet->state, 0xF)) {
            hero_anim_set_mp(ratchet, 0x15, 0, 0, 4.0f);
        } else if (DecEq_0064EA40(&ratchet->state, 0xB)) {
            s32 n;
            n = ratchet->flip_direction + 0x1C;
            if (DecEq_0064EA40(ratchet->prev_state_type, 4)) {
                hero_anim_set_mp(ratchet, n, 1, 0, 3.0f);
                ratchet->jump_push_frames = 1;
            } else {
                hero_anim_set_mp(ratchet, n, 0, 0, 4.0f);
            }
        }
        break;
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x1F:
    case 0x22:
    case 0x85:
        Set_0064EA40(ratchet->state_type, 6);
        if (new_state != 0x85) {
            ratchet->camera_request = 0;
        }
        ratchet->attack_speed_scale = 1.0f;
        ratchet->heading_locked = 0;
        ratchet->unk_1064 = 0;
        ratchet->wrench_hit_latch = 0;
        switch ((s32)Dec_0064EA40(&ratchet->state)) {
        case 0x14:
            if (hero_attack_use_stats[0].counter < 0xFFFF) {
                hero_attack_use_stats[0].counter++;
            }
            {
                s32 lim = (level_frame_counter_mp * 5 + 2) / 6;
                if (hero_attack_use_stats[0].unk_04 < (u32)lim) {
                    hero_attack_use_stats[0].unk_04 = lim;
                }
            }
            hero_attack_use_stats[0].unk_08 = hero_attack_use_stats[0].unk_08 | (1 << D_001D5BCC_sda) | 0x80000000;
            ratchet->camera_request = 0x50;
            ClrSet3_0064EA40(ratchet->unk_1A25);
            ratchet->attack_record = 4;
            hero_auto_aim_mp(ratchet, 8.0f, 1.0471976f, -1.0f);
            *(s32 *)&ratchet->unk_1080 = 0;
            if (mode != 0) {
                void *o;
                s32 n;
                n = 9;
                if (DecEq_0064EA40(ratchet->prev_state, 0xB) && DecLt_0064EA40(ratchet->prev_state_timer, 0x23)) {
                    n = 0xE;
                }
                hero_anim_set_mp(ratchet, 0x27, 4, 0, n);
                o = 0;
                if (ratchet->unk_474 == 2) {
                    o = (void *)ratchet->item_moby;
                }
                if (hero_moby_is_wrench_mp(ratchet, o)) {
                    moby_anim_blend(o, 0xA, 4, n + 2);
                }
            }
            break;
        case 0x15:
            if (hero_attack_use_stats[1].counter < 0xFFFF) {
                hero_attack_use_stats[1].counter++;
            }
            {
                s32 lim = (level_frame_counter_mp * 5 + 2) / 6;
                if (hero_attack_use_stats[1].unk_04 < (u32)lim) {
                    hero_attack_use_stats[1].unk_04 = lim;
                }
            }
            hero_attack_use_stats[1].unk_08 = hero_attack_use_stats[1].unk_08 | (1 << D_001D5BCC_sda) | 0x80000000;
            ClrSet3_0064EA40(ratchet->unk_1A25);
            ratchet->attack_record = 3;
            hero_auto_aim_mp(ratchet, 14.0f, 0.5235988f, -1.0f);
            ratchet->wrench_throw_flip = ratchet->wrench_throw_flip == 0;
            if ((ratchet->lockon_strafing != 0 ||
                 (ratchet->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, (s32)ratchet->pad) != 0 &&
                  hero_held_item_mp(ratchet) != 10)) &&
                !DecEq_0064EA40(&ratchet->state, 0x10)) {
                ratchet->heading_locked = 1;
                ratchet->attack_target_yaw = ratchet->rotation.z;
            }
            if (mode != 0) {
                s32 n;
                n = 4;
                if (ratchet->body_moby->cur_seq == 0x1A) {
                    n = 2;
                }
                if (DecEq_0064EA40(ratchet->prev_state, 1) && ratchet->unk_24FE == 0) {
                    n = 0xE;
                }
                hero_anim_set_mp(ratchet, 0x1A, 0, 0, n);
                hero_anim_set_loop_mp(ratchet, 6, 0x15);
            }
            break;
        case 0x13: {
            struct HeroAttackRow *e;
            s32 k;
            s32 m;
            s32 c;
            void *o;

            ClrSet3_0064EA40(ratchet->unk_1A25);
            e = &hero_attack_table[ratchet->attack_record];
            k = 0;
            if ((DecEq_0064EA40(ratchet->prev_state, 0x13) && ratchet->anim_frame < (f32)e->chain_before) ||
                (DecEq_0064EA40(ratchet->prev_state2, 0x13) && ratchet->state_timer + (s32)Dec_0064EA40(ratchet->prev_state_timer) < 0x16)) {
                k = (e->step + 1) % 3;
            }
            ratchet->attack_record = k;
            hero_auto_aim_mp(ratchet, 5.0f, 0.7853982f, 0.7853982f);
            if (mode != 0) {
                m = 0;
                if (k == 0) {
                    c = 4;
                } else if (k == 1) {
                    m = 2;
                    c = 6;
                } else {
                    m = 4;
                    c = 6;
                }
                if (ratchet->heading_locked != 0 && k < 2) {
                    f32 f;
                    if (ratchet->gravity_mode != 0) {
                        f = hero_local_heading_mp(ratchet, &ratchet->attack_dir, 0);
                    } else {
                        f = angle_between(ratchet->attack_target_yaw, ratchet->rotation.z);
                    }
                    c += (s32)(f * 1.5f);
                }
                m = m / 2;
                hero_anim_set_mp(ratchet, k + 0x17, m, 0, c);
                o = 0;
                if (ratchet->unk_474 == 2) {
                    o = (void *)ratchet->item_moby;
                }
                if (hero_moby_is_wrench_mp(ratchet, o)) {
                    moby_anim_blend(o, k + 3, m, c);
                }
            }
            break;
        }
        case 0x22:
            ((VT30 *)ratchet->vtable)->unk_30(ratchet);
            if (mode != 0) {
                hero_anim_set_mp(ratchet, 0x28, 7, 0, 7.0f);
                ratchet->firing = 1;
                ratchet->unk_2448 = 0x28;
                ratchet->unk_244C = hero_held_item_mp(ratchet);
                ratchet->fire_layers_fade = 1;
                ratchet->unk_1A05 = 0;
            }
            break;
        }
        break;
    case 0x6F: {
        s32 k;
        s32 b;
        void *o;

        Set_0064EA40(ratchet->state_type, 6);
        ratchet->wrench_hit_latch = 0;
        if (DecEq_0064EA40(ratchet->prev_state, 0x6F)) {
            ratchet->attack_record = hero_attack_table[ratchet->attack_record].step == 0 ? 6 : 5;
        } else {
            ratchet->attack_record = 5;
        }
        k = hero_attack_table[ratchet->attack_record].step;
        if (mode != 0) {
            b = k == 0;
            hero_anim_set_mp(ratchet, k + 0x17, b, 0, 4.0f);
            o = 0;
            if (ratchet->unk_474 == 2) {
                o = (void *)ratchet->item_moby;
            }
            if (hero_moby_is_wrench_mp(ratchet, o)) {
                moby_anim_blend(o, k + 0xC, b, 4);
            }
        }
        break;
    }
    case 0x7E:
        Set_0064EA40(ratchet->state_type, 0x14);
        ratchet->camera_request = 0;
        hero_take_damage_mp(ratchet, 0xF);
        ratchet->unk_13E4 = ratchet->outside_push.z * 0.2f;
        ratchet->unk_13EC = ratchet->ground_z_2C0 - 0.37f;
        if (ratchet->unk_13E4 < -0.14000002f) {
            ratchet->unk_13E4 = -0.14000002f;
        }
        ratchet->no_hold = 1;
        ratchet->unk_13F0 = 0;
        ratchet->unk_13E0 = ratchet->position.z - ratchet->unk_13EC;
        if (mode != 0) {
            hero_anim_set_mp(ratchet, 0x37, 0, 0, 9.0f);
        }
        break;
    case 0x7A:
        Set_0064EA40(ratchet->state_type, 0x19);
        ratchet->camera_request = 0;
        Set16_0064EA40(ratchet->unk_313, 0x2710);
        if (play_effects != 0) {
            hero_play_sound_mp(ratchet, 7, 0);
        }
        if (mode != 0) {
            hero_anim_set_mp(ratchet, 0x36, 0, 0, 7.0f);
        }
        break;
    case 0x79:
        Set_0064EA40(ratchet->state_type, 0xA);
        ratchet->camera_request = 0;
        ratchet->pushback_yaw = angle_add(ratchet->rotation.z, 3.1415927f);
        vec_scale(&ratchet->unk_1050, &ratchet->matrix_x, -1.0f);
        rumble_start_id(0x1B, (s32)ratchet->pad);
        ratchet->ground_speed = 0.18f;
        if (mode != 0) {
            hero_anim_set_mp(ratchet, 0x26, 5, 8, 7.0f);
            hero_play_skin_sound_mp(ratchet);
        }
        break;
    case 0x16: {
        s32 prev = ratchet->camera_request;
        struct HeroChangeRecord *p;

        Set_0064EA40(ratchet->state_type, 7);
        ratchet->camera_request = 0;
        hero_scale_velocity_mp(ratchet, 0.5f);
        rumble_start_id(0x12, (s32)ratchet->pad);
        if (DecEq_0064EA40(ratchet->prev_state, 0x1D) || DecEq_0064EA40(ratchet->prev_state, 1) || ratchet->look_cam_mode == 2) {
            if (ratchet->timer_342 == 0) {
                ratchet->timer_342 = 0xF;
            }
            if (DecEq_0064EA40(ratchet->prev_state, 0x1D) || DecEq_0064EA40(ratchet->prev_state, 1)) {
                ratchet->camera_request = prev;
                ratchet->unk_2500 = 1;
            }
        }
        ratchet->velocity = ratchet->resolved_velocity;
        vec_clamp_length(&ratchet->velocity, 0.14000002f);
        p = damage_queue_get((s32)ratchet->body_moby, 1, 0);
        if (p != 0) {
            hero_take_damage_mp(ratchet, p->damage);
        } else {
            hero_take_damage_mp(ratchet, 1);
        }
        Set16_0064EA40(ratchet->unk_311, 0x27);
        if (mode != 0) {
            hero_anim_set_mp(ratchet, 0x10, 3, 0x18, -3.0f);
            hero_play_skin_sound_mp(ratchet);
            ratchet->body_moby->anim_time = hero_anim_blend_curves[ratchet->anim_blend_curve][(ratchet->anim_blend_step)++];
        }
        break;
    }
    case 0x8E:
        ratchet->position.z = raycast_down_height_front(&ratchet->position, 0, 0, 0.5f) + 0.005f;
        Set_0064EA40(ratchet->state_type, 0x14);
        ratchet->camera_request = 0;
        hero_scale_velocity_mp(ratchet, 0.5f);
        Set16_0064EA40(ratchet->unk_313, 0x2710);
        ratchet->tilt_disabled = 1;
        rumble_start_id(0x12, (s32)ratchet->pad);
        hero_take_damage_mp(ratchet, 0xF);
        Set16_0064EA40(ratchet->unk_311, 0x27);
        if (mode != 0) {
            hero_anim_set_mp(ratchet, 0x40, 1, 0, -3.0f);
            ratchet->body_moby->anim_time = hero_anim_blend_curves[ratchet->anim_blend_curve][(ratchet->anim_blend_step)++];
        }
        break;
    case 0x1C:
        Set_0064EA40(ratchet->state_type, 9);
        ratchet->camera_request = 0;
        ratchet->tilt_disabled = 1;
        hero_anim_set_mp(ratchet, hero_fire_sequence_mp(ratchet, 0), 0, 0, 8.0f);
        break;
    case 0x1D:
        ClrSet_0064EA40(ratchet->state_type);
        ratchet->camera_request = 0x51;
        if (DecEq_0064EA40(ratchet->prev_state_type, 0xC)) {
            ratchet->unk_24FD = 1;
        }
        if (ratchet->unk_24FD == 0 &&
            hero_body_anim_id_mp(ratchet, ratchet->body_moby->prev_seq) != hero_fire_sequence_mp(ratchet, 0)) {
            hero_anim_set_mp(ratchet, hero_fire_sequence_mp(ratchet, 0), 0, 0, 4.0f);
        }
        break;
    case 0x1E:
        Set_0064EA40(ratchet->state_type, 9);
        ratchet->camera_request = 0;
        hero_anim_set_mp(ratchet, hero_fire_sequence_mp(ratchet, 0), 0, 0, 8.0f);
        break;
    case 0x71:
        Set_0064EA40(ratchet->state_type, 9);
        ratchet->camera_request = 0;
        ratchet->tilt_disabled = 1;
        hero_fire_anim_stop_mp(ratchet);
        if (mode != 0) {
            hero_anim_set_mp(ratchet, hero_fire_sequence_mp(ratchet, 0), 0, 0, 8.0f);
        }
        break;
    case 0x26:
        Set_0064EA40(ratchet->state_type, 8);
        ratchet->camera_request = 0;
        hero_anim_set_mp(ratchet, hero_fire_sequence_mp(ratchet, 0), 0, 0, 8.0f);
        break;
    case 0x31:
        Set_0064EA40(ratchet->state_type, 9);
        ratchet->no_hold = 1;
        SetB_0064EA40(ratchet->unk_1A18, 1);
        ratchet->wall_hit = 0;
        ratchet->ground_moby = 0;
        ratchet->tilt_disabled = 1;
        clear_moby_transform_history(ratchet->item_trail);
        if (mode != 0) {
            hero_anim_set_mp(ratchet, hero_fire_sequence_mp(ratchet, 0), 0, 0, -1.0f);
        }
        break;
    case 0x8F:
        Set_0064EA40(ratchet->state_type, 9);
        ratchet->no_hold = 1;
        SetB_0064EA40(ratchet->unk_1A18, 1);
        ratchet->tilt_disabled = 1;
        clear_moby_transform_history(ratchet->item_trail);
        if (mode != 0) {
            hero_anim_set_mp(ratchet, 0x43, 0, 0, 9.0f);
        }
        break;
    case 0x37:
        Set_0064EA40(ratchet->state_type, 9);
        ratchet->no_hold = 1;
        ratchet->tilt_disabled = 1;
        hero_anim_set_mp(ratchet, 0x33, 2, 0, 7.0f);
        {
            void *o = (void *)ratchet->item_moby;

            if (hero_moby_is_wrench_mp(ratchet, o)) {
                moby_anim_blend(o, 0xB, 2, 0xB);
            }
        }
        break;
    case 0x62:
    case 0x63:
        Set_0064EA40(ratchet->state_type, 0x18);
        ratchet->tilt_disabled = 1;
        clear_moby_transform_history(ratchet->item_trail);
        hero_fire_anim_stop_mp(ratchet);
        if (mode != 0) {
            hero_anim_set_mp(ratchet, hero_fire_sequence_mp(ratchet, 0), 0, 0, -1.0f);
        }
        break;
    default:
        break;
    }

    if (mp_player_settings.time[ratchet->player_index] == 2) {
        if (DecEq_0064EA40(ratchet->state_type, 0x14)) {
            if (ratchet->look_cam_mode == 2) {
                if (1.5f < ratchet->look_cam_offset_len) {
                    ratchet->look_cam_offset_len = 1.5f;
                }
                hero_camera_set_mp(ratchet, 1);
            }
        } else if (ratchet->look_cam_mode != 2) {
            hero_camera_set_mp(ratchet, 2);
        }
    }
    if (had_flag_1a0e != 0 && ratchet->no_hold == 0) {
        { s32 st = 1; Set3_0064EA40(ratchet->unk_1A2B, st); }
    }
    if (had_flag_1a13 != 0 && ratchet->unk_1A13 == 0) {
        { s32 st = 1; Set3_0064EA40(ratchet->unk_1A2B, st); }
    }
    if (ratchet->unk_251C != 0) {
        ClrSet3_0064EA40(ratchet->unk_1A2B);
    }
    if (ratchet->magnet_mode == 0 && ratchet->item_on_feet == 0xE && Dec3_0064EA40(ratchet->unk_1A26) != 0) {
        { s32 st = 1; Set3_0064EA40(ratchet->unk_1A2C, st); }
    }
    if (DecEq_0064EA40(ratchet->state_type, 0x14) || DecEq_0064EA40(&ratchet->state, 0x7A)) {
        ratchet->unk_1A13 = 0;
        if (ratchet->is_local != 0 && !DecEq_0064EA40(&ratchet->state, 0x90)) {
            SendCur_0064EA40(ratchet);
        }
        do {
            hero_fire_anim_stop_mp(ratchet);
            ratchet->tilt_disabled = 1;
        } while (0);
    }
    if (ratchet->camera_pos.z > ratchet->ground_z_2C0 || Dec_0064EA40(ratchet->state_type) == 0) {
        ((struct HeroCameraRecord *)ratchet->own_camera)->unk_450 = 0;
    }
    if (!DecEq_0064EA40(ratchet->state_type, Dec_0064EA40(ratchet->prev_state_type))) {
        hero_loop_sounds_stop_mp(ratchet);
    }
    ratchet->state_timer = 0;
    ratchet->substate_frames = 0;
    if (!DecEq_0064EA40(ratchet->state_type, Dec_0064EA40(ratchet->prev_state_type))) {
        ratchet->state_type_frames = 0;
    }
    ratchet->anim_frames_played = 0;
    return 1;
}
/* localdecomp:end func_L39_0064EA40 */
