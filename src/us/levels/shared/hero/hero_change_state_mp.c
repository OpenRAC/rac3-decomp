#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/shared_hero_records.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/globals_movie.h"
#include "structs/globals_network.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_0064C198 */
#include "vu0.h"


extern u8 hero_value_decode_table_us[];
extern u8 hero_value_spare_handle_us[];
extern u8 hero_value16_decode_table_us[];
extern u8 hero_value16_spare_handle_us[];
extern u32 mp_menu_frame_count_us;
extern struct MpPlayerSettings mp_player_settings_us;
extern struct MpNetworkState mp_network_state_us;

extern s32 hero_can_change_state_mp(void);
extern void hero_state_history_push_mp(struct MpHero *);
extern void clear_moby_transform_history(void *);
extern void rumble_stop_all(s32);
extern void hero_weapon_layers_create_mp_us(struct MpHero *, u32, u32);
extern void hero_fire_anim_stop_mp(void *);
extern s32 rand_int_mp_us(s32, s32);
extern void hero_fire_anim_pairs_clear_mp(void *);
extern s32 hero_fire_sequence_mp(void *, s32);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern void hero_camera_set_mp_us(void *, s32);
extern void hero_eye_height_set_mp(void *);
extern s32 hero_moby_is_wrench_mp(void *, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void hero_play_skin_sound_mp(void *);
extern void hero_loop_sounds_stop_mp(void *);
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);
extern u32 hero_walk_anim_start_keyframes_us[2];
extern f32 hero_flat_length_mp(void *, void *);
extern f32 vec_length_xy_us(void *);
extern f32 angle_between_us(f32, f32);
extern void hero_stick_move_mp(void *, s32, f32);
extern s32 hero_stand_fire_anim_start_mp_us(void *);
extern s32 hero_body_anim_id_mp(void *, s32);
extern void vec_clamp_length_us(void *, f32);
extern s32 hero_play_sound_mp(void *, s32, s32);
extern void hero_anim_set_loop_mp(void *, s32, s32);
extern void hero_count_crouch_near_players_mp(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_distance_us(void *, void *);
extern f32 rand_range_signed_mp_us(f32, f32);
extern s32 rumble_start_id(s32, s32);
extern void initialize_moby_transform_history(s32, void *);
extern void moby_trail_add(void *, s32, s32, f32);
extern void hero_footstep_sound_mp(void *, s32, s32, s32, s32);
extern void hero_water_splash_mp_us(void *, s32, s32, s32);
extern f32 hero_yaw_history_get_mp(void *, s32);
extern s32 hero_push_direction_mp(void *);
extern s32 pad_pressed_within(s32, s32, void *, s32);
extern s32 hero_held_item_mp(void *);
extern u8 hero_jump_anim_by_frame_us[];
__asm__(".extern D_001D72B0_sda_0064C198, 4");
extern s32 D_001D72B0_sda_0064C198;
extern s32 D_001D4C78_sda_0064C198 __attribute__((section(".sdata")));
extern s32 D_001D5BCC_sda_0064C198 __attribute__((section(".sdata")));
extern s32 D_001D4E98_sda_0064C198 __attribute__((section(".sdata")));
extern HeroAttackUseStat D_L39_00200420[];
extern struct HeroAttackRow hero_attack_table_l39_us[];
extern void hero_auto_aim_mp(void *, f32, f32, f32);
extern void hero_take_damage_mp_us(void *, s32);
extern f32 angle_add_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void hero_scale_velocity_mp(void *, f32);
extern struct MobyHit *damage_queue_get(s32, s32, s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern f32 hero_anim_blend_curves_l39_us[][25];
extern f32 hero_local_heading_mp(void *, void *, s32);


typedef struct {
    /* 0x00 */ u8 pad_00[0x42];
    /* 0x42 */ u8 unk_42;
} HeroChangeStateMpObj;


/* Returns 0 for an empty handle. */
static __inline__ u32 Dec_0064EA40(u8 *q) {
    HeroChangeStateProtectedValueBuf buf;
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
static __inline__ s32 DecEq_0064EA40(u8 *q, s32 v) {
    return Dec_0064EA40(q) == v;
}

/* Returns 1 when the protected value at handle, read as signed, is less than value. */
static __inline__ s32 DecLt_0064EA40(u8 *q, s32 v) {
    return (s32)Dec_0064EA40(q) < v;
}

/* Picks the slot for the next write of a protected value: an empty handle takes a new number from
   the pool's counter, a used one is exchanged with the pool's spare slot. */
static __inline__ void Prep_0064EA40(u8 *q) {
    s32 t;
    if (*q == 0) {
        *q = ++hero_value_decode_table_us[0];
    } else {
        t = *q;
        *q = hero_value_spare_handle_us[0];
        hero_value_spare_handle_us[0] = t;
    }
}

static __inline__ void Set_0064EA40(u8 *q, u32 v) {
    u8 *hk = q;
    HeroChangeStateProtectedValueBuf buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_0064EA40(q);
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

static __inline__ void SetNK_0064EA40(u8 *q, u32 v) {
    HeroChangeStateProtectedValueBuf buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_0064EA40(q);
    key = ((u32 *)hero_value_decode_table_us)[((u32)q * mp_menu_frame_count_us) % 510];
    k = ((u32)q - *q) & 7;
    buf.w[0] = (u32)q ^ key;
    buf.w[1] = v ^ key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table_us[m + ((k + i) & 7) * 255] = *d++;
    }
}

/* zero store: no separate key copy (retail) */
static __inline__ void ClrSet_0064EA40(u8 *q) {
    HeroChangeStateProtectedValueBuf buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_0064EA40(q);
    key = ((u32 *)hero_value_decode_table_us)[((u32)q * mp_menu_frame_count_us) % 510];
    k = ((u32)q - *q) & 7;
    buf.w[0] = (u32)q ^ key;
    buf.w[1] = key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table_us[m + ((k + i) & 7) * 255] = *d++;
    }
}

/* byte value, step 3 over the 255-stride table */
static __inline__ void SetB_0064EA40(u8 *q, u8 v) {
    u8 *hk = q;
    HeroChangeStateProtectedValueBuf buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_0064EA40(q);
    buf.b[4] = v;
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

/* 16-bit value, step 3 over the 255-stride table */
static __inline__ void Set16_0064EA40(u8 *q, s16 v) {
    u8 *hk = q;
    HeroChangeStateProtectedValueBuf buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_0064EA40(q);
    key = ((u32 *)hero_value_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 510];
    k = ((u32)q - *q) & 7;
    buf.h[2] = v;
    buf.w[0] = (u32)q ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value_decode_table_us[m + ((k + i) & 7) * 255] = *d++;
    }
}

/* Reads a protected 16-bit value from the second pool (stride 193). Returns 0 for an empty
   handle. */
static __inline__ s32 Dec3_0064EA40(u8 *q) {
    HeroChangeStateProtectedValueBuf buf;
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

/* Like Prep_0064EA40, for the second pool (stride 193). */
static __inline__ void Prep3_0064EA40(u8 *q) {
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
static __inline__ void Set3_0064EA40(u8 *q, u32 v) {
    u8 *hk = q;
    HeroChangeStateProtectedValueBuf buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep3_0064EA40(q);
    key = ((u32 *)hero_value16_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 386];
    k = ((u32)q - *q) & 7;
    buf.w[1] = ((v & 0xFFFF) | (v << 16)) ^ key;
    buf.w[0] = (u32)q ^ key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value16_decode_table_us[((k + i) & 7) * 193 + m] = *d++;
    }
}

/* zero store: no separate key copy (retail) */
static __inline__ void ClrSet3_0064EA40(u8 *q) {
    HeroChangeStateProtectedValueBuf buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep3_0064EA40(q);
    key = ((u32 *)hero_value16_decode_table_us)[((u32)q * mp_menu_frame_count_us) % 386];
    k = ((u32)q - *q) & 7;
    buf.w[1] = key;
    buf.w[0] = (u32)q ^ key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value16_decode_table_us[((k + i) & 7) * 193 + m] = *d++;
    }
}

static __inline__ s32 Busy_0064EA40(u8 *g) {
    return DecEq_0064EA40(g + 0x19E4, 1) || DecEq_0064EA40(g + 0x19E4, 0x1D) ||
           g[0x24FE] != 0 || g[0x2500] != 0;
}

/* Reads a protected signed 16-bit value from the main pool. Returns 0 for an empty handle. */
static __inline__ s16 Dec16_0064EA40(u8 *q) {
    HeroChangeStateProtectedValueBuf buf;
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

/* Reads a protected float: the same scheme as Dec_0064EA40, returning the second word as a float.
   Returns 0 for an empty handle. */
static __inline__ f32 DecF_0064EA40(u8 *q) {
    HeroChangeStateProtectedValueBuf buf;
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

/* Changes the hero to the given state through his virtual change-state method, with arguments 1,
   0, 1. */
static __inline__ void SetState_0064EA40(struct MpHero *g, s32 st) {
    (*(HeroVtable **)&g->vtable)->unk_34(g, st, 1, 0, 1);
}

/* Copies three floats from src to dst. */
static __inline__ void Copy3_0064EA40(f32 *d, f32 *a) {
    d[0] = a[0];
    d[1] = a[1];
    d[2] = a[2];
}

static __inline__ void Send_0064EA40(struct MpHero *g, s32 c) {
    HeroChangeStateHeroStatePacket pk;

    pk.player_index = (u8)g->player_index;
    pk.state = c;
    pk.unk_02 = g->unk_44ED;
    pk.unk_03 = g->base_flag;
    Copy3_0064EA40(&pk.unk_04, &g->position.x);
    Copy3_0064EA40(&pk.unk_10, &g->rotation.x);
    if (mp_network_state_us.offline == 0) {
        dme_send_app_us(mp_network_state_us.reliable | 0x80, mp_network_state_us.connection, -1, D_001D4E98_sda_0064C198, 0x1C, &pk);
    }
}

/* the packet of Send for the current command, decoded inside */
static __inline__ void SendCur_0064EA40(struct MpHero *g) {
    HeroChangeStateHeroStatePacket pk;

    pk.player_index = (u8)g->player_index;
    pk.state = Dec_0064EA40(&g->state);
    pk.unk_02 = g->unk_44ED;
    pk.unk_03 = g->base_flag;
    Copy3_0064EA40(&pk.unk_04, &g->position.x);
    Copy3_0064EA40(&pk.unk_10, &g->rotation.x);
    if (mp_network_state_us.offline == 0) {
        dme_send_app_us(mp_network_state_us.reliable | 0x80, mp_network_state_us.connection, -1, D_001D4E98_sda_0064C198, 0x1C, &pk);
    }
}

/* Changes a multiplayer hero's state: unless skip_check is set, first asks whether the change is
   allowed, then records the old state in the history, stores the new one and sets up its state
   type, movement values, sounds and (when mode is non-zero) animation. Returns 1 if the state was
   entered and 0 if it was refused or redirected to another state. */
s32 hero_change_state_mp_us(struct MpHero *g, u32 cmd, s32 a2, s32 a3, s32 a4) {
    s32 obj;
    s32 old;
    s32 f4C;
    s32 f50;

    if (a3 == 0 && hero_can_change_state_mp() == 0) {
        return 0;
    }
    obj = (s32)g->body_moby;
    hero_state_history_push_mp(g);
    SetNK_0064EA40(&g->state, cmd);
    old = Dec_0064EA40(g->substate);
    ClrSet_0064EA40(g->substate);
    f4C = g->no_hold;
    f50 = g->unk_1A13;
    if (g->can_look == 1) {
        g->can_look = 0;
    }
    g->tilt_disabled = 0;
    g->unk_24FE = 0;
    g->unk_24FF = 0;
    g->unk_2500 = 0;
    g->body_moby->ray_coll = 0;
    SetB_0064EA40(g->unk_1A18, 0);
    g->no_hold = 0;
    g->no_firing = 0;
    if (g->ground_frames != 0) {
        g->unk_1A13 = 0;
    }
    clear_moby_transform_history(g->hero_trail);
    if (DecEq_0064EA40(&g->state, 0x66)) {
        g->unk_13D4 = 0;
    }
    if ((u8)Busy_0064EA40(g) == 0) {
        g->unk_24FD = 0;
    }
    if (g->timer_32E == 0) {
        rumble_stop_all((s32)g->pad);
    }
    hero_weapon_layers_create_mp_us(g, Dec_0064EA40(g->prev_state), Dec_0064EA40(&g->state));

    switch (cmd) {
    case 0x0:
        ClrSet_0064EA40(g->state_type);
        g->camera_request = 0;
        if (g->item_in_hand == 2) {
            hero_fire_anim_stop_mp(g);
        }
        g->idle_look_timer = rand_int_mp_us(0x32, 0x64);
        hero_fire_anim_pairs_clear_mp(g);
        g->momentum = g->resolved_velocity;
        if (g->unk_378 != 0 && g->frames_off_ground == 0) {
            SetState_0064EA40(g, 0x78);
            return 0;
        }
        if (a2 != 0) {
            hero_anim_set_mp(g, hero_fire_sequence_mp(g, 0), 0, 0, -1.0f);
        }
        break;
    case 0x66:
        ClrSet_0064EA40(g->state_type);
        g->camera_request = 0;
        qzero(&g->momentum);
        if (a2 != 0) {
            hero_anim_set_mp(g, hero_fire_sequence_mp(g, 0), 0, 0, -1.0f);
        }
        break;
    case 0x39:
        Set_0064EA40(g->state_type, 0x14);
        g->momentum = g->resolved_velocity;
        g->camera_request = 0;
        if (a2 != 0) {
            hero_anim_set_mp(g, 0x34, 0, 0x18, 12.0f);
            hero_play_skin_sound_mp(g);
        }
        break;
    case 0x90:
        Set_0064EA40(g->state_type, 0x14);
        g->camera_request = 0;
        if (mp_player_settings_us.time[g->player_index] == 2) {
            hero_camera_set_mp_us(g, 1);
        }
        if (g->position.x < 2.0f || 1021.0f < g->position.x ||
            g->position.y < 2.0f || 1021.0f < g->position.y ||
            g->position.z < 2.0f || 1021.0f < g->position.z) {
            if (g->position.x < 2.0f) {
                g->position.x = 2.0f;
            }
            if (1021.0f < g->position.x) {
                g->position.x = 1021.0f;
            }
            if (g->position.y < 2.0f) {
                g->position.y = 2.0f;
            }
            if (1021.0f < g->position.y) {
                g->position.y = 1021.0f;
            }
            if (g->position.z < 2.0f) {
                g->position.z = 2.0f;
            }
            if (1021.0f < g->position.z) {
                g->position.z = 1021.0f;
            }
        }
        break;
    case 0x1:
        ClrSet_0064EA40(g->state_type);
        g->camera_request = 4;
        if (DecEq_0064EA40(g->prev_state_type, 0xC)) {
            g->unk_24FD = 1;
        }
        hero_eye_height_set_mp(g);
        if (g->unk_1A05 == 0) {
            s32 st = hero_fire_sequence_mp(g, 1);
            if (g->body_moby->cur_seq != st && a2 != 0) {
                hero_anim_set_mp(g, st, 0, 0, 18.0f);
            }
        }
        break;
    case 0x2:
    case 0x72:
        Set_0064EA40(g->state_type, 1);
        g->camera_request = 0;
        if (!DecEq_0064EA40(g->prev_state_type, 4) && !DecEq_0064EA40(g->prev_state_type2, 4)) {
            g->ground_speed = hero_flat_length_mp(g, &g->resolved_velocity);
        }
        g->run_dir = g->matrix_x;
        g->run_yaw = g->rotation.z;
        g->release_flag = 0;
        if (0.116666675f < g->ground_speed) {
            g->ground_speed = 0.116666675f;
        }
        g->skid = 0;
        hero_stick_move_mp(g, 0, 1.0f);
        if (angle_between_us(g->rotation.z, g->move_yaw) > DEG_TO_RAD(90.0f)) {
            if (DecEq_0064EA40(g->prev_state_type, 4) || DecEq_0064EA40(g->prev_state, 3) ||
                DecEq_0064EA40(g->prev_state2, 3)) {
                *(s32 *)&g->ground_speed = 0;
            }
        }
        if (g->unk_378 != 0 && (g->frames_off_ground == 0 || g->ground_distance < 0.3f)) {
            SetState_0064EA40(g, 0x78);
            return 0;
        }
        ClrSet_0064EA40(g->substate);
        g->run_turning = 0;
        g->run_start_blending = 0;
        if (a2 != 0) {
            s32 n;
            s32 t;
            n = 8;
            t = DecF_0064EA40(g->health) == 1.0f;
            if (t) {
                n = 0xC;
            }
            if (DecEq_0064EA40(g->prev_state2, 0x22) || DecEq_0064EA40(g->prev_state, 0x22)) {
                n = 0xF;
            }
            if (DecEq_0064EA40(g->prev_state2, 0x85) || DecEq_0064EA40(g->prev_state, 0x85)) {
                n = 0xF;
            }
            if (DecEq_0064EA40(g->prev_state, 0x13)) {
                n = 0xD;
            }
            if (DecEq_0064EA40(g->prev_state2, 6) || DecEq_0064EA40(g->prev_state2, 0x2C)) {
                n = 0x12;
            }
            if (DecEq_0064EA40(g->prev_state_type2, 4) && g->landed_frames >= 6) {
                n = 0xD;
            }
            hero_anim_set_mp(g, Dec_0064EA40(g->substate) + 3, hero_walk_anim_start_keyframes_us[Dec_0064EA40(g->substate)], 0, n);
        }
        break;
    case 0x7D:
        {
        s32 n7D;
        Set_0064EA40(g->state_type, 0x1C);
        n7D = -2;
        g->velocity = g->outside_push;
        g->camera_request = 0;
        if (g->item_on_feet != 0xF) {
            Set3_0064EA40(g->unk_1A26, g->item_on_feet);
            { s32 st = 0xF; Set3_0064EA40(g->unk_1A1A, st); }
        }
        if (a2 != 0) {
            hero_anim_set_mp(g, 0x3A, 0, 0, n7D);
        }
        }
        break;
    case 0x64:
        Set_0064EA40(g->state_type, 1);
        g->camera_request = 0;
        g->ground_speed = vec_length_xy_us(&g->resolved_velocity);
        g->tilt_disabled = 1;
        hero_fire_anim_stop_mp(g);
        if (a2 != 0) {
            hero_anim_set_mp(g, Dec_0064EA40(g->substate) + 3, hero_walk_anim_start_keyframes_us[Dec_0064EA40(g->substate)], 0, 8.0f);
        }
        break;
    case 0x3:
        Set_0064EA40(g->state_type, 1);
        g->momentum = g->resolved_velocity;
        g->camera_request = 0;
        if (g->unk_378 != 0 && g->frames_off_ground == 0) {
            SetState_0064EA40(g, 0x78);
            return 0;
        }
        if (hero_stand_fire_anim_start_mp_us(g) != 0) {
            return 0;
        }
        if (a2 != 0) {
            f32 f;
            s32 n;
            f = g->anim_frame;
            n = 6;
            if (hero_body_anim_id_mp(g, ((HeroChangeStateMpObj *)obj)->unk_42) == 4 && 3.0f < f && f < 16.0f) {
                n = 5;
            }
            hero_anim_set_mp(g, n, 4, 0, 9.0f);
        }
        break;
    case 0x65:
        Set_0064EA40(g->state_type, 1);
        g->camera_request = 0;
        g->ground_speed = hero_flat_length_mp(g, &g->resolved_velocity);
        g->momentum = g->resolved_velocity;
        if (a2 != 0) {
            f32 f;
            s32 n;
            f = g->anim_frame;
            n = 6;
            if (hero_body_anim_id_mp(g, ((HeroChangeStateMpObj *)obj)->unk_42) == 4 && 3.0f < f && f < 16.0f) {
                n = 5;
            }
            hero_anim_set_mp(g, n, 4, 0, 9.0f);
        }
        break;
    case 0x4:
        Set_0064EA40(g->state_type, 0xC);
        g->camera_request = 0;
        g->ground_speed = vec_length_xy_us(&g->resolved_velocity);
        if (0.116666675f < g->ground_speed) {
            g->ground_speed = 0.116666675f;
        }
        if (g->unk_378 != 0 && g->frames_off_ground == 0) {
            SetState_0064EA40(g, 0x78);
            return 0;
        }
        g->momentum = g->resolved_velocity;
        vec_clamp_length_us(&g->momentum, 0.116666675f);
        if (0.058333337f < g->unk_1A8) {
            hero_play_sound_mp(g, 9, 0);
        }
        if (a2 != 0) {
            if (g->body_moby->prev_seq == hero_fire_sequence_mp(g, 0)) {
                hero_anim_set_mp(g, 0xD, 2, 0, 9.0f);
            } else {
                hero_anim_set_mp(g, 0xD, 2, 0, 14.0f);
            }
            hero_anim_set_loop_mp(g, 3, 0x12);
        }
        hero_count_crouch_near_players_mp(g);
        break;
    case 0x2B:
        Set_0064EA40(g->state_type, 0xE);
        {
            struct Moby *o = g->best_target;
            qzero(&g->direction_C0);
            g->camera_request = 7;
            g->swing_target_moby = o;
            g->swing_hooked = 0;
            g->swing_length_vel = 0;
            g->swing_anim_dir = 0;
            g->swing_entry_push = 1;
            g->tilt_disabled = 1;
            g->swing_rope_spring_k = 0.025f;
            g->swing_rope_damping = 0.33f;
            g->damage = 0.18333334f;
            g->timer_332 = 0x28;
            g->swing_push_speed = 0;
            g->swing_yaw_vel = 0;
            if (o != 0) {
                struct HeroChangeRecord *p = o->pvar;
                g->swing_rest_length = p->swing_rest_length;
                if (p->unk_10 == *(f32 *)&g->swing_length_vel) {
                    p->unk_14 = p->unk_0C;
                } else {
                    p->unk_14 = p->unk_10;
                }
                if (p->swing_rope_spring_k != 0.0f) {
                    g->swing_rope_spring_k = p->swing_rope_spring_k;
                }
                if (p->damping != 0.0f) {
                    g->swing_rope_damping = p->damping;
                }
                if (p->damage != 0.0f) {
                    g->damage = p->damage;
                }
                g->swing_yaw = fast_atan2_us(((struct HeroChangeStateRecord2 *)g->swing_target_moby)->unk_10 - g->position.x,
                                                     ((struct HeroChangeStateRecord2 *)g->swing_target_moby)->unk_14 - g->position.y);
                g->swing_length = vec_distance_us(&g->position, (u8 *)g->swing_target_moby + 0x10);
            }
        }
        g->swing_gravity = 0.0075000003f;
        if (DecEq_0064EA40(g->prev_state_type, 4)) {
            g->swing_gravity = g->air_gravity;
        } else if (DecEq_0064EA40(g->prev_state_type, 2)) {
            g->swing_gravity = g->gravity_15C0;
        }
        if (a2 != 0) {
            hero_anim_set_mp(g, 0x2C, 0, 0, 11.0f);
            g->anim_speed = 0.7f;
        }
        break;
    case 0x2C:
        Set_0064EA40(g->state_type, 2);
        g->camera_request = 7;
        qzero(&g->direction_C0);
        g->velocity = g->resolved_velocity;
        if (a2 != 0) {
            hero_anim_set_mp(g, 0xB, 0, 0, 15.0f);
        }
        break;
    case 0x17:
        Set_0064EA40(g->state_type, 3);
        g->camera_request = 0xD;
        g->ledge_pull_gravity = 0.0061111115f;
        g->ledge_smoothed_z = g->position.z;
        if (DecEq_0064EA40(g->prev_state_type, 4)) {
            g->ledge_pull_gravity = g->air_gravity;
            g->ledge_smoothed_z = g->smoothed_ground_z;
        }
        g->no_firing = 1;
        g->tilt_disabled = 1;
        if (g->item_in_hand == 2) {
            hero_fire_anim_stop_mp(g);
        }
        if (a2 != 0) {
            if (0.058333337f < g->flat_speed) {
                hero_anim_set_mp(g, 0x20, 0, 0, 9.0f);
            } else {
                hero_anim_set_mp(g, 0x20, 1, 0, 11.0f);
            }
        }
        if (g->is_local != 0) {
            Send_0064EA40(g, 0x17);
        }
        break;
    case 0x18:
        Set_0064EA40(g->state_type, 3);
        g->camera_request = 0xD;
        g->no_firing = 1;
        g->tilt_disabled = 1;
        if (a2 != 0) {
            hero_anim_set_mp(g, 0x21, 0, 0, 6.0f);
        }
        break;
    case 0x19:
        Set_0064EA40(g->state_type, 3);
        g->camera_request = 0xD;
        g->no_firing = 1;
        g->tilt_disabled = 1;
        if (a2 != 0) {
            hero_anim_set_mp(g, 0x23, 0, 0, 6.0f);
        }
        break;
    case 0x1A:
        Set_0064EA40(g->state_type, 3);
        g->camera_request = 0xD;
        g->no_firing = 1;
        g->tilt_disabled = 1;
        if (a2 != 0) {
            hero_anim_set_mp(g, 0x24, 0, 0, 6.0f);
        }
        break;
    case 0x78:
        Set_0064EA40(g->state_type, 2);
        g->camera_request = 0;
        g->velocity = g->resolved_velocity;
        if (a2 != 0) {
            hero_anim_set_mp(g, 0xB, 0, 0, 12.0f);
        }
        break;
    case 0x6:
    case 0x76:
        Set_0064EA40(g->state_type, 2);
        g->camera_request = 0;
        if (DecEq_0064EA40(&g->state, 0x76)) {
            Set_0064EA40(g->state_type, 0x14);
        }
        g->gravity_15C0 = 0.0061111115f;
        g->unk_15C4 = 0.0019444445f;
        ClrSet_0064EA40(g->substate);
        if (DecEq_0064EA40(&g->state, 0x76)) {
            if (a4 != 0) {
                g->unk_2490 = hero_play_sound_mp(g, 0xE, 0x20);
                g->unk_15D0 = rand_range_signed_mp_us(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(250.0f) * NTSC_FRAME_TIME);
                g->unk_15D4 = rand_range_signed_mp_us(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(250.0f) * NTSC_FRAME_TIME);
            } else {
                Set_0064EA40(g->substate, 8);
                *(s32 *)&g->gravity_15C0 = 0;
                g->unk_15C4 = 0.0019444445f;
                *(s32 *)&g->unk_15D0 = 0;
                *(s32 *)&g->unk_15D4 = 0;
            }
        }
        g->velocity = g->resolved_velocity;
        if (a2 != 0) {
            if (1.75f < g->ground_distance) {
                hero_anim_set_mp(g, 0xB, 0, 0, 12.0f);
                Set_0064EA40(g->substate, 1);
            } else {
                hero_anim_set_mp(g, 0xA, 0, 0, 10.0f);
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
        if (!DecEq_0064EA40(&g->state, 0x83) && g->unk_2CC != 0 && g->ground_frames != 0 &&
            ((struct Moby *)g->unk_2CC)->oclass == 0x10C4) {
            SetState_0064EA40(g, 0x83);
            return 0;
        }
        if (!DecEq_0064EA40(&g->state, 0x70) && g->magnet_mode == 1 && cmd != 0xE && cmd != 0x38 &&
            D_001D72B0_sda_0064C198 == 0) {
            SetState_0064EA40(g, 0x70);
            return 0;
        }
        if (Dec16_0064EA40(g->unk_318) != 0) {
            { u8 *q = &g->state; Set_0064EA40(q, Dec_0064EA40(g->prev_state)); }
            Set_0064EA40(g->substate, old);
            g->state_timer = Dec_0064EA40(g->prev_state_timer);
            return 0;
        }
        Set_0064EA40(g->state_type, 4);
        if (cmd == 0x28 || cmd == 0x29) {
            g->camera_request = 3;
        } else {
            g->camera_request = 0x50;
        }
        if (DecEq_0064EA40(&g->state, 7) || DecEq_0064EA40(&g->state, 0xF) || DecEq_0064EA40(&g->state, 0xD) ||
            (DecEq_0064EA40(&g->state, 0xB) && !DecEq_0064EA40(g->prev_state_type, 4))) {
            s32 n;
            n = g->ground_sound_class;
            hero_footstep_sound_mp(g, n, 0, 0, 0x1E);
            hero_footstep_sound_mp(g, n, 1, 0, 0x1E);
        }
        g->velocity = g->resolved_velocity;
        if (g->in_water_frames != 0 && g->position.z < g->water_height + 0.5f) {
            hero_water_splash_mp_us(g, 3, 0x10, 0);
        }
        g->smoothed_ground_z = g->position.z;
        g->air_gravity = 0.00825f;
        g->velocity_key = -1;
        g->jump_air_accel = 0.0055555557f;
        g->jump_air_decel = 0.0030555557f;
        g->fall_start_distance = 2.5f;
        g->strafe_flag_wade2 = g->on_ice_ground;
        g->jump_max_frames = 0x50;
        g->fall_delay_frames = 0x46;
        g->jump_anim_retime_scale = 0.5f;
        g->jump_air_max = 0.12083334f;
        g->jump_air_turn_cap = DEG_TO_RAD(860.0f) * NTSC_FRAME_TIME;
        g->jump_max_fall = 0.8333334f;
        g->past_jump_apex = 0;
        g->landed_frames = 0;
        g->jump_pending = 0;
        g->jump_given = 0;
        g->velocity_keys_active = 0;
        g->jump_blocked_ahead = 0;
        g->jump_allows_items = 0;
        g->can_chain_flip = 0;
        g->can_double_jump = 0;
        ((HeroChangeStateMpRatchet *)g)->unk_1536 = 0;
        *(s32 *)&g->jump_apex_gravity = 0;
        g->unk_14AF = 0;
        g->unk_2492 = 0;
        if (DecEq_0064EA40(&g->state, 7)) {
            g->jump_capsule_bottom = 0.6f;
            g->jump_peak_frame = 18.0f;
            g->jump_land_frame = 30.0f;
            g->jump_land_key = 12.0f;
            g->jump_max_height = 2.7f;
            g->jump_height = 1.42f;
            g->jump_push_frames = 1;
            g->jump_allows_items = 1;
            g->can_chain_flip = 1;
            g->jump_min_height = 1.42f;
            g->jump_up_frames = 0x11;
            g->can_double_jump = 1;
            g->jump_apex_gravity = g->air_gravity * 1.17f;
        } else if (DecEq_0064EA40(&g->state, 0x83)) {
            g->jump_push_frames = 1;
            g->jump_capsule_bottom = 0.6f;
            g->jump_peak_frame = 18.0f;
            g->jump_land_frame = 30.0f;
            g->jump_land_key = 12.0f;
            g->jump_max_height = g->jump_height_override + 0.5f;
            g->jump_min_height = g->jump_height = g->jump_height_override;
            g->jump_up_frames = 0x11;
            g->jump_max_frames = 0x190;
            g->fall_start_distance = 300.0f;
            g->air_gravity = g->pull_length * 0.00027777778f;
            g->fall_delay_frames = ((HeroChangeStateMpRatchet *)g)->unk_1536 = 0x4B0;
            g->jump_air_max = 0.116666675f;
            if (g->is_local == 0 || g->look_cam_mode != 2) {
                initialize_moby_transform_history((s32)g->body_moby, g->hero_trail);
                moby_trail_add(g->hero_trail, 0x46, 2, 0.0f);
                moby_trail_add(g->hero_trail, 0x23, 4, 0.0f);
                moby_trail_add(g->hero_trail, 0x11, 6, 0.0f);
            }
        } else if (DecEq_0064EA40(&g->state, 9)) {
            g->jump_capsule_bottom = 0.6f;
            g->jump_peak_frame = 18.0f;
            g->jump_land_frame = 29.0f;
            g->jump_land_key = 10.0f;
            g->jump_max_height = 2.7f;
            g->jump_min_height = g->jump_height = 1.42f;
            g->jump_up_frames = 0x11;
            g->jump_air_max = 0.12083334f;
            g->jump_push_frames = 1;
            g->jump_allows_items = 1;
            g->can_chain_flip = 1;
            g->can_double_jump = 1;
        } else if (DecEq_0064EA40(&g->state, 0x70)) {
            g->jump_capsule_bottom = 0.6f;
            g->jump_peak_frame = 18.0f;
            g->jump_land_frame = 30.0f;
            g->jump_land_key = 12.0f;
            g->jump_max_height = 2.75f;
            g->jump_min_height = g->jump_height = 2.7f;
            g->jump_up_frames = g->jump_push_frames = 5;
            g->unk_14AF = g->jump_allows_items = 1;
            g->jump_air_max = g->jump_air_max * 1.17f;
            g->can_chain_flip = 0;
            g->can_double_jump = 0;
        } else if (DecEq_0064EA40(&g->state, 0xA)) {
            g->jump_push_frames = 5;
            g->jump_capsule_bottom = 0.6f;
            g->jump_peak_frame = 18.0f;
            g->jump_land_frame = 29.0f;
            g->jump_land_key = 10.0f;
            g->jump_max_height = 1.95f;
            g->jump_min_height = g->jump_height = 1.9f;
            g->jump_up_frames = 0xE;
            g->air_gravity = 0.0030555557f;
            g->can_chain_flip = 1;
            g->jump_max_frames = 0x78;
            g->fall_delay_frames = 0x5A;
            ((HeroChangeStateMpRatchet *)g)->unk_1536 = 0x46;
        } else if (DecEq_0064EA40(&g->state, 0x10)) {
            g->jump_push_frames = 5;
            g->jump_capsule_bottom = 0.8f;
            g->jump_peak_frame = 18.0f;
            g->jump_land_frame = 30.0f;
            g->jump_land_key = 11.0f;
            g->jump_max_height = 1.55f;
            g->jump_min_height = g->jump_height = 1.5f;
            g->jump_up_frames = 1;
            rumble_start_id(0x14, (s32)g->pad);
            g->jump_min_height = g->jump_height = 0.4f;
            g->jump_max_height = 0.9f;
            if ((g->is_local == 0 || g->look_cam_mode != 2) && g->unk_1B4 < 0.33333334f) {
                initialize_moby_transform_history((s32)g->body_moby, g->hero_trail);
                moby_trail_add(g->hero_trail, 0x28, 2, 0.0f);
                moby_trail_add(g->hero_trail, 0x14, 4, 0.0f);
                moby_trail_add(g->hero_trail, 0xA, 6, 0.0f);
            }
            g->can_chain_flip = 1;
            g->speed_target2 = 0.19166668f;
            if (1.4f < g->ground_distance) {
                g->speed_target2 = 0.095f;
            }
            g->air_gravity = 0.002361111f;
            g->jump_air_accel = 0.012222223f;
            g->jump_air_decel = 0.013888889f;
        } else if (DecEq_0064EA40(&g->state, 0x1B)) {
            g->jump_push_frames = 0xA;
            g->jump_capsule_bottom = 0.85f;
            g->jump_peak_frame = 20.0f;
            g->jump_land_frame = 29.0f;
            g->jump_land_key = 10.0f;
            g->jump_max_height = 2.05f;
            g->jump_min_height = g->jump_height = 2.0f;
            g->jump_anim_retime_scale = 1.0f;
            g->air_gravity = 0.0069444445f;
            g->jump_up_frames = 1;
            g->jump_forward_step = 0;
            g->unk_14AF = 1;
            g->no_firing = 1;
            g->tilt_disabled = 1;
            g->can_chain_flip = 1;
        } else if (DecEq_0064EA40(&g->state, 0x11)) {
            g->jump_push_frames = 9;
            g->jump_capsule_bottom = 0.6f;
            g->jump_peak_frame = 12.0f;
            g->jump_land_frame = 20.0f;
            g->jump_land_key = 10.0f;
            g->jump_up_frames = 0xC;
            if (g->unk_2494 != 0) {
                g->boost_jump_speed = 0.08166667f;
                g->jump_max_height = 3.35f;
                g->jump_min_height = 3.3f;
            } else {
                g->boost_jump_speed = 0.028333336f;
                g->jump_max_height = 1.85f;
                g->jump_min_height = 1.8f;
            }
            g->jump_height = g->jump_min_height;
            g->unk_14AF = 1;
            rumble_start_id(0x1B, (s32)g->pad);
            g->fall_delay_frames = 0x50;
            g->air_gravity = 0.008055556f;
            g->wall_jump_normal = g->wall_normal;
            g->unk_2492 = 1;
            g->no_hold = 1;
            g->jump_allows_items = 1;
        } else if (DecEq_0064EA40(&g->state, 0xD)) {
            g->jump_push_frames = 9;
            g->jump_capsule_bottom = 0.6f;
            g->jump_peak_frame = 26.0f;
            g->jump_land_frame = 38.0f;
            g->jump_land_key = 18.0f;
            g->jump_max_height = 4.07f;
            g->jump_up_frames = 0xE;
            g->jump_min_height = g->jump_height = 4.0f;
            rumble_start_id(0x14, (s32)g->pad);
            g->fall_start_distance = 4.5f;
            g->jump_max_frames = 0x78;
            g->jump_air_max = 0.031666666f;
            ((HeroChangeStateMpRatchet *)g)->unk_1536 = 0x25;
            if ((g->is_local == 0 || g->look_cam_mode != 2) && g->unk_1B4 < 0.33333334f) {
                initialize_moby_transform_history((s32)g->body_moby, g->hero_trail);
                moby_trail_add(g->hero_trail, 0x28, 3, 0.0f);
                moby_trail_add(g->hero_trail, 0x14, 5, 0.0f);
            }
            g->can_chain_flip = 1;
        } else if (DecEq_0064EA40(&g->state, 0xE)) {
            f32 f;
            f = 0.7f;
            if (g->ground_distance < 2.0f) {
                f = (2.5f - g->ground_distance) * 0.5f + f;
            }
            g->jump_push_frames = -1;
            g->jump_capsule_bottom = 0.6f;
            g->jump_peak_frame = 32.0f;
            g->jump_land_frame = 43.0f;
            g->jump_land_key = 19.0f;
            g->jump_max_height = f + 0.05f;
            g->jump_min_height = g->jump_height = f;
            g->jump_up_frames = 0xE;
            g->jump_anim_retime_scale = 1.0f;
            g->jump_air_max = 0.07916667f;
            ((HeroChangeStateMpRatchet *)g)->unk_1536 = 0x1E;
        } else if (DecEq_0064EA40(&g->state, 0xB)) {
            g->jump_capsule_bottom = 0.6f;
            g->jump_peak_frame = 18.0f;
            g->jump_land_frame = 31.0f;
            g->jump_max_height = 3.25f;
            g->jump_min_height = g->jump_height = 3.2f;
            g->jump_land_key = 24.0f;
            g->jump_push_frames = 1;
            g->jump_up_frames = 0xE;
            g->fall_start_distance = 4.5f;
            g->fall_delay_frames = 0x32;
            g->jump_anim_retime_scale = 1.0f;
            g->unk_14AF = 1;
            g->flip_yaw = hero_yaw_history_get_mp(g, 10);
            g->flip_facing_vec = g->matrix_x;
            g->flip_direction = hero_push_direction_mp(g);
            g->flip_drift_yaw = g->move_yaw;
            g->flip_move_dir = g->move_dir;
            if (0.025000002f < g->flat_speed) {
                g->flip_target_speed = g->flat_speed;
            } else {
                *(s32 *)&g->flip_target_speed = 0;
            }
            g->jump_allows_items = 1;
            g->flip_drift_speed = 0;
            if ((g->lockon_strafing == 0 &&
                 (g->look_cam_mode != 1 || pad_pressed_within(0x28, 2, 0, (s32)g->pad) == 0 ||
                  hero_held_item_mp(g) == 10)) ||
                DecEq_0064EA40(&g->state, 0x10)) {
                g->is_strafe_flip = 0;
            } else if (0.3f < g->stick_mag) {
                hero_stick_move_mp(g, 0, g->target_speed);
                g->flip_drift_yaw = g->move_yaw;
                g->flip_move_dir = g->flip_move_dir2;
                *(f32 *)&g->flip_drift_speed = 0.083333336f;
                g->is_strafe_flip = 1;
            } else {
                g->is_strafe_flip = 0;
            }
            g->can_chain_flip = 1;
        }
        if (g->fall_start_distance == 0.0f) {
            g->fall_start_distance = g->jump_height * 1.5f;
        }
        if (a2 == 0) {
            break;
        }
        if (DecEq_0064EA40(&g->state, 7)) {
            hero_anim_set_mp(g, 7, 1, 0, -4.0f);
        } else if (DecEq_0064EA40(&g->state, 0x70)) {
            hero_anim_set_mp(g, 7, 0, 0, 5.0f);
        } else if (DecEq_0064EA40(&g->state, 0x83)) {
            hero_anim_set_mp(g, 7, 0, 0, 5.0f);
        } else if (DecEq_0064EA40(&g->state, 9)) {
            s32 n;
            s32 t;
            n = 8;
            t = g->anim_frame;
            if (hero_body_anim_id_mp(g, ((HeroChangeStateMpObj *)obj)->unk_42) == 4) {
                n = hero_jump_anim_by_frame_us[t];
            }
            hero_anim_set_mp(g, n, 0, 0, 5.0f);
        } else if (DecEq_0064EA40(&g->state, 0xA)) {
            hero_anim_set_mp(g, 0x12, 0, 0, 5.0f);
        } else if (DecEq_0064EA40(&g->state, 0x10)) {
            if (DecEq_0064EA40(g->prev_state_type, 4) || (DecEq_0064EA40(g->prev_state, 4) && g->state_timer < 7)) {
                hero_anim_set_mp(g, 0x25, 0, 0, 8.0f);
                g->jump_push_frames += 3;
            } else {
                hero_anim_set_mp(g, 0x25, 0, 0, 5.0f);
            }
        } else if (DecEq_0064EA40(&g->state, 0x1B)) {
            hero_anim_set_mp(g, 0x22, 0, 0, 4.0f);
        } else if (DecEq_0064EA40(&g->state, 0xD)) {
            hero_anim_set_mp(g, 0x11, 0, 0, 5.0f);
        } else if (DecEq_0064EA40(&g->state, 0xE)) {
            hero_anim_set_mp(g, 0x16, 3, 0, 7.0f);
            g->anim_speed = 0.8f;
        } else if (DecEq_0064EA40(&g->state, 0xF)) {
            hero_anim_set_mp(g, 0x15, 0, 0, 5.0f);
        } else if (DecEq_0064EA40(&g->state, 0xB)) {
            s32 n;
            n = g->flip_direction + 0x1C;
            if (DecEq_0064EA40(g->prev_state_type, 4)) {
                hero_anim_set_mp(g, n, 1, 0, 4.0f);
                g->jump_push_frames = 1;
            } else {
                hero_anim_set_mp(g, n, 0, 0, 5.0f);
            }
        }
        break;
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x1F:
    case 0x22:
    case 0x85:
        Set_0064EA40(g->state_type, 6);
        if (cmd != 0x85) {
            g->camera_request = 0;
        }
        g->attack_speed_scale = 1.0f;
        g->heading_locked = 0;
        g->melee_target = 0;
        g->wrench_hit_latch = 0;
        switch ((s32)Dec_0064EA40(&g->state)) {
        case 0x14:
            if (D_L39_00200420[0].counter < 0xFFFF) {
                D_L39_00200420[0].counter++;
            }
            {
                s32 lim = D_001D4C78_sda_0064C198;
                if (D_L39_00200420[0].unk_04 < (u32)lim) {
                    D_L39_00200420[0].unk_04 = lim;
                }
            }
            D_L39_00200420[0].unk_08 = D_L39_00200420[0].unk_08 | (1 << D_001D5BCC_sda_0064C198) | 0x80000000;
            g->camera_request = 0x50;
            ClrSet3_0064EA40(g->unk_1A25);
            g->attack_record = 4;
            hero_auto_aim_mp(g, 8.0f, DEG_TO_RAD(60.0f), -1.0f);
            *(s32 *)&g->unk_1080 = 0;
            if (a2 != 0) {
                void *o;
                s32 n;
                n = 0xB;
                if (DecEq_0064EA40(g->prev_state, 0xB) && DecLt_0064EA40(g->prev_state_timer, 0x2A)) {
                    n = 0x11;
                }
                hero_anim_set_mp(g, 0x27, 4, 0, n);
                o = 0;
                if (g->unk_474 == 2) {
                    o = (void *)g->item_moby;
                }
                if (hero_moby_is_wrench_mp(g, o)) {
                    moby_anim_blend_us(o, 0xA, 4, n + 2);
                }
            }
            break;
        case 0x15:
            if (D_L39_00200420[1].counter < 0xFFFF) {
                D_L39_00200420[1].counter++;
            }
            {
                s32 lim = D_001D4C78_sda_0064C198;
                if (D_L39_00200420[1].unk_04 < (u32)lim) {
                    D_L39_00200420[1].unk_04 = lim;
                }
            }
            D_L39_00200420[1].unk_08 = D_L39_00200420[1].unk_08 | (1 << D_001D5BCC_sda_0064C198) | 0x80000000;
            ClrSet3_0064EA40(g->unk_1A25);
            g->attack_record = 3;
            hero_auto_aim_mp(g, 14.0f, DEG_TO_RAD(30.0f), -1.0f);
            g->wrench_throw_flip = g->wrench_throw_flip == 0;
            if ((g->lockon_strafing != 0 ||
                 (g->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, (s32)g->pad) != 0 &&
                  hero_held_item_mp(g) != 10)) &&
                !DecEq_0064EA40(&g->state, 0x10)) {
                g->heading_locked = 1;
                g->attack_target_yaw = g->rotation.z;
            }
            if (a2 != 0) {
                s32 n;
                n = 5;
                if (g->body_moby->cur_seq == 0x1A) {
                    n = 3;
                }
                if (DecEq_0064EA40(g->prev_state, 1) && g->unk_24FE == 0) {
                    n = 0x11;
                }
                hero_anim_set_mp(g, 0x1A, 0, 0, n);
                hero_anim_set_loop_mp(g, 6, 0x15);
            }
            break;
        case 0x13: {
            struct HeroAttackRow *e;
            s32 k;
            s32 m;
            s32 c;
            void *o;

            ClrSet3_0064EA40(g->unk_1A25);
            e = &hero_attack_table_l39_us[g->attack_record];
            k = 0;
            if ((DecEq_0064EA40(g->prev_state, 0x13) && g->anim_frame < (f32)e->chain_before) ||
                (DecEq_0064EA40(g->prev_state2, 0x13) && g->state_timer + (s32)Dec_0064EA40(g->prev_state_timer) < 0x1B)) {
                k = (e->step + 1) % 3;
            }
            g->attack_record = k;
            hero_auto_aim_mp(g, 5.0f, DEG_TO_RAD(45.0f), DEG_TO_RAD(45.0f));
            if (a2 != 0) {
                m = 0;
                if (k == 0) {
                    c = 5;
                } else if (k == 1) {
                    m = 2;
                    c = 7;
                } else {
                    m = 4;
                    c = 7;
                }
                if (g->heading_locked != 0 && k < 2) {
                    f32 f;
                    if (g->gravity_mode != 0) {
                        f = hero_local_heading_mp(g, &g->attack_dir, 0);
                    } else {
                        f = angle_between_us(g->attack_target_yaw, g->rotation.z);
                    }
                    c += (s32)(f * 1.5f);
                }
                m = m / 2;
                hero_anim_set_mp(g, k + 0x17, m, 0, c);
                o = 0;
                if (g->unk_474 == 2) {
                    o = (void *)g->item_moby;
                }
                if (hero_moby_is_wrench_mp(g, o)) {
                    moby_anim_blend_us(o, k + 3, m, c);
                }
            }
            break;
        }
        case 0x22:
            ((VT30 *)g->vtable)->unk_30(g);
            if (a2 != 0) {
                hero_anim_set_mp(g, 0x28, 7, 0, 9.0f);
                g->firing = 1;
                g->unk_2448 = 0x28;
                g->unk_244C = hero_held_item_mp(g);
                g->fire_layers_fade = 1;
                g->unk_1A05 = 0;
            }
            break;
        }
        break;
    case 0x6F: {
        s32 k;
        s32 b;
        void *o;

        Set_0064EA40(g->state_type, 6);
        g->wrench_hit_latch = 0;
        if (DecEq_0064EA40(g->prev_state, 0x6F)) {
            g->attack_record = hero_attack_table_l39_us[g->attack_record].step == 0 ? 6 : 5;
        } else {
            g->attack_record = 5;
        }
        k = hero_attack_table_l39_us[g->attack_record].step;
        if (a2 != 0) {
            b = k == 0;
            hero_anim_set_mp(g, k + 0x17, b, 0, 5.0f);
            o = 0;
            if (g->unk_474 == 2) {
                o = (void *)g->item_moby;
            }
            if (hero_moby_is_wrench_mp(g, o)) {
                moby_anim_blend_us(o, k + 0xC, b, 5);
            }
        }
        break;
    }
    case 0x7E:
        Set_0064EA40(g->state_type, 0x14);
        g->camera_request = 0;
        hero_take_damage_mp_us(g, 0xF);
        g->unk_13E4 = g->outside_push.z * 0.2f;
        g->unk_13EC = g->water_height - 0.37f;
        if (g->unk_13E4 < -0.116666675f) {
            g->unk_13E4 = -0.116666675f;
        }
        g->no_hold = 1;
        g->unk_13F0 = 0;
        g->unk_13E0 = g->position.z - g->unk_13EC;
        if (a2 != 0) {
            hero_anim_set_mp(g, 0x37, 0, 0, 11.0f);
        }
        break;
    case 0x7A:
        Set_0064EA40(g->state_type, 0x19);
        g->camera_request = 0;
        Set16_0064EA40(g->unk_313, 0x2710);
        if (a4 != 0) {
            hero_play_sound_mp(g, 7, 0);
        }
        if (a2 != 0) {
            hero_anim_set_mp(g, 0x36, 0, 0, 8.0f);
        }
        break;
    case 0x79:
        Set_0064EA40(g->state_type, 0xA);
        g->camera_request = 0;
        g->pushback_yaw = angle_add_us(g->rotation.z, DEG_TO_RAD(180.0f));
        vec_scale_us(&g->unk_1050, &g->matrix_x, -1.0f);
        rumble_start_id(0x1B, (s32)g->pad);
        g->ground_speed = 0.15f;
        if (a2 != 0) {
            hero_anim_set_mp(g, 0x26, 5, 8, 8.0f);
            hero_play_skin_sound_mp(g);
        }
        break;
    case 0x16: {
        s32 prev = g->camera_request;
        struct MobyHit *p;

        Set_0064EA40(g->state_type, 7);
        g->camera_request = 0;
        hero_scale_velocity_mp(g, 0.5f);
        rumble_start_id(0x12, (s32)g->pad);
        if (DecEq_0064EA40(g->prev_state, 0x1D) || DecEq_0064EA40(g->prev_state, 1) || g->look_cam_mode == 2) {
            if (g->timer_342 == 0) {
                g->timer_342 = 0x12;
            }
            if (DecEq_0064EA40(g->prev_state, 0x1D) || DecEq_0064EA40(g->prev_state, 1)) {
                g->camera_request = prev;
                g->unk_2500 = 1;
            }
        }
        g->velocity = g->resolved_velocity;
        vec_clamp_length_us(&g->velocity, 0.116666675f);
        p = damage_queue_get((s32)g->body_moby, 1, 0);
        if (p != 0) {
            hero_take_damage_mp_us(g, p->damage);
        } else {
            hero_take_damage_mp_us(g, 1);
        }
        Set16_0064EA40(g->unk_311, 0x2F);
        if (a2 != 0) {
            hero_anim_set_mp(g, 0x10, 3, 0x18, -3.0f);
            hero_play_skin_sound_mp(g);
            g->body_moby->anim_time = hero_anim_blend_curves_l39_us[g->anim_blend_curve][(g->anim_blend_step)++];
        }
        break;
    }
    case 0x8E:
        g->position.z = raycast_down_height_us(&g->position, 0, 0, 0.5f) + 0.005f;
        Set_0064EA40(g->state_type, 0x14);
        g->camera_request = 0;
        hero_scale_velocity_mp(g, 0.5f);
        Set16_0064EA40(g->unk_313, 0x2710);
        g->tilt_disabled = 1;
        rumble_start_id(0x12, (s32)g->pad);
        hero_take_damage_mp_us(g, 0xF);
        Set16_0064EA40(g->unk_311, 0x2F);
        if (a2 != 0) {
            hero_anim_set_mp(g, 0x40, 1, 0, -3.0f);
            g->body_moby->anim_time = hero_anim_blend_curves_l39_us[g->anim_blend_curve][(g->anim_blend_step)++];
        }
        break;
    case 0x1C:
        Set_0064EA40(g->state_type, 9);
        g->camera_request = 0;
        g->tilt_disabled = 1;
        hero_anim_set_mp(g, hero_fire_sequence_mp(g, 0), 0, 0, 10.0f);
        break;
    case 0x1D:
        ClrSet_0064EA40(g->state_type);
        g->camera_request = 0x51;
        if (DecEq_0064EA40(g->prev_state_type, 0xC)) {
            g->unk_24FD = 1;
        }
        if (g->unk_24FD == 0 &&
            hero_body_anim_id_mp(g, g->body_moby->prev_seq) != hero_fire_sequence_mp(g, 0)) {
            hero_anim_set_mp(g, hero_fire_sequence_mp(g, 0), 0, 0, 5.0f);
        }
        break;
    case 0x1E:
        Set_0064EA40(g->state_type, 9);
        g->camera_request = 0;
        hero_anim_set_mp(g, hero_fire_sequence_mp(g, 0), 0, 0, 10.0f);
        break;
    case 0x71:
        Set_0064EA40(g->state_type, 9);
        g->camera_request = 0;
        g->tilt_disabled = 1;
        hero_fire_anim_stop_mp(g);
        if (a2 != 0) {
            hero_anim_set_mp(g, hero_fire_sequence_mp(g, 0), 0, 0, 10.0f);
        }
        break;
    case 0x26:
        Set_0064EA40(g->state_type, 8);
        g->camera_request = 0;
        hero_anim_set_mp(g, hero_fire_sequence_mp(g, 0), 0, 0, 10.0f);
        break;
    case 0x31:
        Set_0064EA40(g->state_type, 9);
        g->no_hold = 1;
        SetB_0064EA40(g->unk_1A18, 1);
        g->wall_hit = 0;
        g->ground_moby = 0;
        g->tilt_disabled = 1;
        clear_moby_transform_history(g->item_trail);
        if (a2 != 0) {
            hero_anim_set_mp(g, hero_fire_sequence_mp(g, 0), 0, 0, -1.0f);
        }
        break;
    case 0x8F:
        Set_0064EA40(g->state_type, 9);
        g->no_hold = 1;
        SetB_0064EA40(g->unk_1A18, 1);
        g->tilt_disabled = 1;
        clear_moby_transform_history(g->item_trail);
        if (a2 != 0) {
            hero_anim_set_mp(g, 0x43, 0, 0, 11.0f);
        }
        break;
    case 0x37:
        Set_0064EA40(g->state_type, 9);
        g->no_hold = 1;
        g->tilt_disabled = 1;
        hero_anim_set_mp(g, 0x33, 2, 0, 8.0f);
        {
            void *o = (void *)g->item_moby;

            if (hero_moby_is_wrench_mp(g, o)) {
                moby_anim_blend_us(o, 0xB, 2, 0xD);
            }
        }
        break;
    case 0x62:
    case 0x63:
        Set_0064EA40(g->state_type, 0x18);
        g->tilt_disabled = 1;
        clear_moby_transform_history(g->item_trail);
        hero_fire_anim_stop_mp(g);
        if (a2 != 0) {
            hero_anim_set_mp(g, hero_fire_sequence_mp(g, 0), 0, 0, -1.0f);
        }
        break;
    default:
        break;
    }

    if (mp_player_settings_us.time[g->player_index] == 2) {
        if (DecEq_0064EA40(g->state_type, 0x14)) {
            if (g->look_cam_mode == 2) {
                if (1.5f < g->look_cam_offset_len) {
                    g->look_cam_offset_len = 1.5f;
                }
                hero_camera_set_mp_us(g, 1);
            }
        } else if (g->look_cam_mode != 2) {
            hero_camera_set_mp_us(g, 2);
        }
    }
    if (f4C != 0 && g->no_hold == 0) {
        { s32 st = 1; Set3_0064EA40(g->unk_1A2B, st); }
    }
    if (f50 != 0 && g->unk_1A13 == 0) {
        { s32 st = 1; Set3_0064EA40(g->unk_1A2B, st); }
    }
    if (g->unk_251C != 0) {
        ClrSet3_0064EA40(g->unk_1A2B);
    }
    if (g->magnet_mode == 0 && g->item_on_feet == 0xE && Dec3_0064EA40(g->unk_1A26) != 0) {
        { s32 st = 1; Set3_0064EA40(g->unk_1A2C, st); }
    }
    if (DecEq_0064EA40(g->state_type, 0x14) || DecEq_0064EA40(&g->state, 0x7A)) {
        g->unk_1A13 = 0;
        if (g->is_local != 0 && !DecEq_0064EA40(&g->state, 0x90)) {
            SendCur_0064EA40(g);
        }
        do {
            hero_fire_anim_stop_mp(g);
            g->tilt_disabled = 1;
        } while (0);
    }
    if (g->camera_pos.z > g->water_height || Dec_0064EA40(g->state_type) == 0) {
        ((struct HeroCameraRecord *)g->own_camera)->unk_450 = 0;
    }
    if (!DecEq_0064EA40(g->state_type, Dec_0064EA40(g->prev_state_type))) {
        hero_loop_sounds_stop_mp(g);
    }
    g->state_timer = 0;
    g->substate_frames = 0;
    if (!DecEq_0064EA40(g->state_type, Dec_0064EA40(g->prev_state_type))) {
        g->state_type_frames = 0;
    }
    g->anim_frames_played = 0;
    return 1;
}
/* localdecomp:end func_L39_0064C198 */
