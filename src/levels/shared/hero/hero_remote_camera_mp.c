#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/mp_core_records.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_hero_records.h"

typedef void (*Fn_6600D8)(void *, void *);

/* localdecomp:start func_L39_00663950 */
#include "vu0.h"
extern s32 D_001D5A1C_sda;
extern u8 hero_value_decode_table[];
extern void unpack_angles_mp(void *, void *);
extern void mat3_from_euler_vu0(f32 *, f32 *);
extern void vec_set_length(void *, void *, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ u32 unk_14;
} HeroRemoteCameraMpPacket;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} MpHeroUnk2530;


/* Updates a remote player's camera from his current network packet: takes the frame's packed aim
   when the packet carries one, then places the pivot above the hero, at a height that depends on
   his state and state type, and behind him along the aim in some states. */
void hero_remote_camera_mp(struct MpHero *ratchet) {
    struct NetRecord *net_data = ratchet->net_data;
    u8 *q = net_data->unk_C44;
    HeroRemoteCameraMpPacket *packet = 0;
    s32 x1, x2, x3;
    f32 height, back_offset;

    if (q != 0 && (net_data->unk_C42 == 0 || D_001D5A1C_sda - net_data->unk_C3C >= net_data->unk_C41)) {
        packet = q;
    }
    if (packet == 0) {
        return;
    }
    {
        u8 frame = (ratchet->net_data)[0xC31];
        if ((packet->unk_14 & 0xC000000) != 0x4000000) {
            unpack_angles_mp(&ratchet->look_angles, (s32 *)packet + frame);
        }
    }
    *(s32 *)&ratchet->look_angles.w = 0;
    mat3_from_euler_vu0(&ratchet->forward_23C0.x, &ratchet->look_angles.x);
    if ((u32)ratchet->look_cam_mode < 2) {
        height = 2.0f;
        back_offset = -3.0f;
    } else {
        {
            u32 buf[4];
            u8 *p = &ratchet->state;
            u8 *b;
            s32 m;
            s32 k;
            s32 n;
            s32 i;

            if (*p == 0) {
                x1 = 0;
            } else {
                n = *p;
                m = n + 1;
                k = ((s32)p - n) & 7;
                b = (u8 *)buf;
                for (i = 0; i < 40; i += 5) {
                    *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                buf[0] ^= (u32)p;
                buf[1] ^= buf[0];
                x1 = buf[1];
            }
        }
        if ((x1 ^ 4) == 0) {
            goto chk;
        }
        {
            u32 buf[4];
            u8 *p = &ratchet->state;
            u8 *b;
            s32 m;
            s32 k;
            s32 n;
            s32 i;

            if (*p == 0) {
                x2 = 0;
            } else {
                n = *p;
                m = n + 1;
                k = ((s32)p - n) & 7;
                b = (u8 *)buf;
                for (i = 0; i < 40; i += 5) {
                    *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                buf[0] ^= (u32)p;
                buf[1] ^= buf[0];
                x2 = buf[1];
            }
        }
        if ((x2 ^ 0x15) == 0) {
chk:
            if (ratchet->look_cam_mode == 2) {
                goto small;
            }
        }
        if (ratchet->unk_24FD != 0) {
small:
            height = 0.6f;
        } else {
            height = 1.15f;
        }
        {
            u32 buf[4];
            u8 *p = ratchet->state_type;
            u8 *b;
            s32 m;
            s32 k;
            s32 n;
            s32 i;

            if (*p == 0) {
                x3 = 0;
            } else {
                n = *p;
                m = n + 1;
                k = ((s32)p - n) & 7;
                b = (u8 *)buf;
                for (i = 0; i < 40; i += 5) {
                    *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                buf[0] ^= (u32)p;
                buf[1] ^= buf[0];
                x3 = buf[1];
            }
        }
        if ((x3 ^ 3) == 0) {
            height = 1.75f;
        }
        back_offset = 0.0f;
    }
    vec_set_length(&ratchet->camera_pos, &ratchet->matrix_z, height);
    vec_add_ab(&ratchet->camera_pos, &ratchet->camera_pos, &ratchet->position);
    if (back_offset != 0.0f) {
        vu0_v4 v;
        vec_set_length(&v, &ratchet->forward_23C0, back_offset);
        vec_add_ab(&ratchet->camera_pos, &ratchet->camera_pos, &v);
    }
    ((MpHeroUnk2530 *)ratchet->own_camera)->unk_10 = *(vu0_q *)&ratchet->look_angles;
    *(vu0_q *)((u8 *)ratchet->own_camera) = *(vu0_q *)&ratchet->camera_pos;
}
/* localdecomp:end func_L39_00663950 */

/* localdecomp:start func_L39_00663C80 */
#include "vu0.h"

typedef union HeroRemoteStateDecodeBuf {
    u8 b[8];
    u32 w[2];
} HeroRemoteStateDecodeBuf;

extern void hero_update_state_mp(void *);
extern f32 vec_length(void *);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);

/*
 * Runs a method of the hero, adds the pending correction vector to the vector and clears it. In
 * state type 14, halves the vector when it points strongly against the one.
 */
void hero_remote_update_state_mp(struct MpHero *ratchet) {
    HeroRemoteStateDecodeBuf work;
    u8 *scrambled;
    u32 state_type;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;
    u32 a;
    f32 length;

    hero_update_state_mp(ratchet);
    vec_add_ab(&ratchet->velocity, &ratchet->velocity, &ratchet->unk_4D90);
    scrambled = ratchet->state_type;
    qzero(&ratchet->unk_4D90);
    if (*scrambled == 0) {
        state_type = 0;
    } else {
        n = *scrambled;
        k = ((u32)scrambled - n) & 7;
        m = n + 1;
        d = work.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        a = work.w[0] ^ (u32)scrambled;
        state_type = work.w[1] ^ a;
        work.w[0] = a;
        work.w[1] = state_type;
    }
    if ((state_type ^ 14) == 0) {
        length = vec_length(&ratchet->velocity);
        if (vec3_dot(&ratchet->unk_15A0, &ratchet->velocity) < length * length * -0.6f) {
            vec_scale(&ratchet->unk_15A0, &ratchet->unk_15A0, 0.5f);
        }
    }
}
/* localdecomp:end func_L39_00663C80 */

/* localdecomp:start func_L39_00663DA8 */
typedef struct HeroRemoteMethods {
    u8 pad0[0x28];
    void (*unk_28)(void *);
    u8 pad2C[8];
    void (*unk_34)(void *, s32, s32, s32, s32);
} HeroRemoteMethods;

typedef struct Cam_00663DA8 {
    u8 pad0[0x44];
    f32 unk_44;
} Cam_00663DA8;

typedef struct Lnk_00663DA8 {
    u8 pad0[4];
    Cam_00663DA8 *unk_04;
} Lnk_00663DA8;

typedef union HeroRemoteUpdateDecodeBuf {
    u8 b[16];
    u32 w[4];
    f32 f[2];
} HeroRemoteUpdateDecodeBuf;

extern u8 hero_value_spare_handle[];
extern u32 mp_menu_frame_count;
extern void moby_hit_flash_start_front(void *, void *);
extern void hero_remote_apply_weapons_mp(struct MpHero *);
extern void hero_remote_camera_mp(struct MpHero *);
extern void hero_anim_advance_mp(struct MpHero *);
extern void hero_update_mp(struct MpHero *);
extern void hero_surface_update_mp(struct MpHero *);
extern void hero_ledge_search_mp(struct MpHero *, void *, void *, void *);
extern void hero_find_aim_target_mp(struct MpHero *, s32);
extern void hero_l39_update_state_mp(struct MpHero *);
extern void func_L39_0063EE68_00663DA8(struct MpHero *);
extern void hero_queued_sounds_update_mp(struct MpHero *);
extern void hero_offset_joint_targets_mp(struct MpHero *);
extern s32 hero_camera_option_active_mp(void *);
extern void hero_aim_pitch_update_mp(struct MpHero *);
extern void hero_idle_look_mp(struct MpHero *);
extern void hero_look_at_target_mp(struct MpHero *);
extern void func_L39_0063EE70_00663DA8(struct MpHero *);
extern void hero_joint_springs_update_mp(struct MpHero *);
extern void hero_joint_springs_reset_mp(struct MpHero *);
extern void vidcomic_rocket_trail_effects(s32);
extern void hero_moby_sync_mp(struct MpHero *);
extern void hero_update_joints_mp(struct MpHero *, s32);
extern void hero_items_update_mp(struct MpHero *);
extern void hero_mobys_hide_mp(struct MpHero *);
extern void hero_mobys_show_mp(struct MpHero *);
extern void hero_squash_stretch_mp(struct MpHero *);
extern void hero_footsteps_update_mp(struct MpHero *);
extern void hero_camera_update_mp(struct MpHero *);
extern void moby_colour_pulse_update(void *, void *);
extern void moby_env_transition_apply(void *);
extern void hero_shadow_update_mp(struct MpHero *);
extern void hero_camera_publish_mp(struct MpHero *);
extern s32 hero_recent_state_mp(struct MpHero *, s32, s32);
extern void hero_remote_sync_mp(struct MpHero *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} HeroRemoteVehicleUnk2D0;


/* Decodes the scrambled 32-bit value kept at scrambled: the byte there and its address select
   eight table bytes, gathered into work and unmasked with XOR. Returns 0 when the byte is 0. */
static __inline__ u32 Dec_00663DA8(u8 *scrambled) {
    HeroRemoteUpdateDecodeBuf work;
    u32 r;
    s32 index;
    s32 m;
    s32 k;
    s32 i;
    u8 *out_byte;

    if (*scrambled == 0) {
        r = 0;
    } else {
        index = *scrambled;
        m = index + 1;
        k = ((s32)scrambled - index) & 7;
        out_byte = work.b;
        for (i = 0; i < 40; i += 5) {
            *out_byte++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        work.w[0] ^= (u32)scrambled;
        work.w[1] ^= work.w[0];
        r = work.w[1];
    }
    return r;
}

/* Returns 1 when the hero has a camera whose byte is set and his state is st. */
static __inline__ s32 IsState_00663DA8(struct MpHero *ratchet, u32 state) {
    u8 matches;

    if ((u8 *)ratchet->own_camera != 0) {
        matches = 0;
        if (((u8 *)ratchet->own_camera)[0x27B] != 0 && (Dec_00663DA8(&ratchet->state) ^ state) == 0) {
            matches |= 1;
        }
    } else {
        matches = 0;
    }
    return matches;
}

/* Picks the table slot for a new write of the scrambled value at scrambled: a first write takes
   the next slot number, a later one trades its slot for the spare one, so the bytes move on
   every write. */
static __inline__ void Prep_00663DA8(u8 *scrambled) {
    s32 old_index;
    if (*scrambled == 0) {
        *scrambled = ++hero_value_decode_table[0];
    } else {
        old_index = *scrambled;
        *scrambled = hero_value_spare_handle[0];
        hero_value_spare_handle[0] = old_index;
    }
}

/* Stores value as a scrambled float at scrambled: moves it to another table slot, masks it with
   a key picked by the address and scatters the eight bytes through the table. */
static __inline__ void SetF_00663DA8(u8 *scrambled, f32 value) {
    u8 *address = scrambled;
    HeroRemoteUpdateDecodeBuf work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *in_byte;

    Prep_00663DA8(scrambled);
    key = ((u32 *)hero_value_decode_table)[((u32)address * mp_menu_frame_count) % 510];
    k = ((u32)scrambled - *scrambled) & 7;
    work.w[0] = (u32)scrambled ^ key;
    work.f[1] = value;
    work.w[1] ^= key;
    m = *scrambled + 1;
    in_byte = work.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table[m + ((k + i) & 7) * 255] = *in_byte++;
    }
}

/* Per-frame update of a remote player's hero: applies a pending knockback or hit event, applies
   his packet's weapons and camera, runs movement, collision, weapons and animation, rolls him
   back to an earlier position if he leaves the world bounds, and applies the received position
   and health. */
void hero_update_remote_mp(struct MpHero *ratchet) {
    struct HeroRemoteVehicle *q;
    s32 airborne;

    if (ratchet->unk_24FC != 0) {
        if (ratchet->unk_24FA & 0x40) {
            ((struct HeroRemoteMethods *)ratchet->vtable)->unk_34(ratchet, 0x8E, 1, 0, 1);
            ratchet->unk_24FC = 0;
        } else {
            s8 b = ratchet->unk_24F9;

            if (b & 0xF0) {
                if (ratchet->unk_24D0 == 4 || ratchet->team_2502 == (b >> 4) - 1) {
                    f32 *impulse;
                    u8 found;

                    found = IsState_00663DA8(ratchet, 0x31);
                    impulse = &ratchet->unk_24EC;
                    if (!found) {
                        moby_hit_flash_start_front((void *)ratchet->body_moby, &ratchet->unk_2504);
                        ((struct HeroRemoteMethods *)ratchet->vtable)->unk_34(ratchet, 0x16, 1, 0, 1);
                    }
                    {
                        vu0_v4 push;

                        push.x = impulse[0];
                        push.y = impulse[1];
                        push.z = impulse[2];
                        push.w = 0.0f;
                        vec_add_ba(&ratchet->velocity, &ratchet->velocity, &push);
                        vec_add_ab(&ratchet->outside_push, &ratchet->outside_push, &push);
                    }
                    ratchet->team_2502 = -1;
                    ratchet->unk_24FC = 0;
                }
            } else if (ratchet->unk_24FA & 0x20) {
                ratchet->unk_24FC = 0;
            } else {
                f32 *impulse;
                u8 found;

                found = IsState_00663DA8(ratchet, 0x31);
                impulse = &ratchet->unk_24EC;
                if (!found) {
                    ((struct HeroRemoteMethods *)ratchet->vtable)->unk_34(ratchet, 0x16, 1, 0, 1);
                }
                {
                    vu0_v4 push;

                    push.x = impulse[0];
                    push.y = impulse[1];
                    push.z = impulse[2];
                    push.w = 0.0f;
                    vec_add_ba(&ratchet->velocity, &ratchet->velocity, &push);
                    vec_add_ab(&ratchet->outside_push, &ratchet->outside_push, &push);
                }
                ratchet->unk_24FC = 0;
            }
        }
    }
    ratchet->unk_19E2 = 0;
    ratchet->unk_19E0 = 0;
    hero_remote_apply_weapons_mp(ratchet);
    hero_remote_camera_mp(ratchet);
    hero_anim_advance_mp(ratchet);
    ((struct HeroRemoteMethods *)ratchet->vtable)->unk_28(ratchet);
    hero_update_mp(ratchet);
    if (ratchet->position.x < 2.0f || 1021.0f < ratchet->position.x ||
        ratchet->position.y < 2.0f || 1021.0f < ratchet->position.y ||
        ratchet->position.z < 2.0f || 1021.0f < ratchet->position.z) {
        if (ratchet->unk_234C >= 2) {
            ratchet->unk_234C -= 1;
            ratchet->pos_history_next = (ratchet->pos_history_next + 31) % 32;
        }
        *(vu0_q *)&ratchet->position = ((vu0_q *)(&ratchet->unk_1DB4[12]))[ratchet->pos_history_next];
    }
    hero_surface_update_mp(ratchet);
    airborne = 0;
    hero_ledge_search_mp(ratchet, &ratchet->position, &ratchet->rotation, &ratchet->ledge_hang);
    if (ratchet->ground_z == 0.0f || ratchet->ground_type != -1 || 10.0f < ratchet->ground_distance) {
        airborne = 1;
    }
    if (ratchet->item_in_hand == 0xB || airborne) {
        hero_find_aim_target_mp(ratchet, airborne);
        if (airborne && (ratchet->no_hold == 0 || ratchet->unk_251C != 0) && ratchet->no_firing == 0 && ratchet->swing_target_in_sight != 0) {
            ratchet->unk_1A13 = 1;
        }
    }
    hero_l39_update_state_mp(ratchet);
    func_L39_0063EE68_00663DA8(ratchet);
    hero_queued_sounds_update_mp(ratchet);
    if ((u8 *)ratchet->body_moby != 0 && ((u8 *)ratchet->body_moby)[0x31] != 0 && ratchet->player_index == (D_001D5A1C_sda & 7)) {
        hero_offset_joint_targets_mp(ratchet);
    } else if (ratchet->item_moby_4A0 != 0) {
        ratchet->unk_ACC = 0.01f;
        ratchet->unk_B7C = 0.01f;
    }
    if (ratchet->wading != 0 || hero_camera_option_active_mp(ratchet) != 0 || (Dec_00663DA8(&ratchet->state) ^ 1) == 0 ||
        (Dec_00663DA8(&ratchet->state) ^ 0x1D) == 0 || ratchet->player_index == (D_001D5A1C_sda & 7)) {
        hero_aim_pitch_update_mp(ratchet);
    }
    if ((u8 *)ratchet->body_moby != 0 && (((u8 *)ratchet->body_moby)[0x31] != 0 || ratchet->hand_gun_target != 0)) {
        hero_idle_look_mp(ratchet);
        hero_look_at_target_mp(ratchet);
    }
    func_L39_0063EE70_00663DA8(ratchet);
    if ((u8 *)ratchet->body_moby != 0 && (((u8 *)ratchet->body_moby)[0x31] != 0 || ratchet->hand_gun_target != 0)) {
        hero_joint_springs_update_mp(ratchet);
    } else {
        hero_joint_springs_reset_mp(ratchet);
    }
    vidcomic_rocket_trail_effects((s32)ratchet);
    hero_moby_sync_mp(ratchet);
    hero_update_joints_mp(ratchet, 0);
    hero_items_update_mp(ratchet);
    if (ratchet->can_look != 0) {
        hero_mobys_hide_mp(ratchet);
    } else {
        hero_mobys_show_mp(ratchet);
    }
    if ((u8 *)ratchet->body_moby != 0 && ((u8 *)ratchet->body_moby)[0x31] != 0) {
        hero_squash_stretch_mp(ratchet);
    }
    hero_footsteps_update_mp(ratchet);
    hero_camera_update_mp(ratchet);
    if (ratchet->unk_2504 != 0) {
        moby_colour_pulse_update((void *)ratchet->body_moby, &ratchet->unk_2504);
    }
    if ((u8 *)ratchet->body_moby != 0 && ((u8 *)ratchet->body_moby)[0x31] != 0) {
        moby_env_transition_apply((void *)ratchet->body_moby);
    }
    if ((u8 *)ratchet->body_moby != 0 && ((u8 *)ratchet->body_moby)[0x31] != 0) {
        hero_shadow_update_mp(ratchet);
    }
    if (hero_camera_option_active_mp(ratchet) != 0) {
        ratchet->camera_request = 0x20;
    }
    hero_camera_publish_mp(ratchet);
    q = ratchet->vehicle;
    if (q != 0 && ((u8 *)q->unk_2D8 == ratchet || (u8 *)q->unk_2DC == ratchet)) {
        *(vu0_q *)&ratchet->position = ((HeroRemoteVehicleUnk2D0 *)q->unk_2D0)->unk_10;
    }
    if ((Dec_00663DA8(&ratchet->state) ^ 0x90) != 0 && hero_recent_state_mp(ratchet, 0x90, 10) == 0) {
        Lnk_00663DA8 *link = (struct Lnk_00663DA8 *)ratchet->net_data;
        if (link != 0 && link->unk_04 != 0) {
            SetF_00663DA8(ratchet->health, link->unk_04->unk_44);
        }
    }
    hero_remote_sync_mp(ratchet);
}
/* localdecomp:end func_L39_00663DA8 */

/* localdecomp:start func_L39_00664760 */
#include "vu0.h"


extern void copy_memory_aligned(void *, void *, s32);
extern f32 angle_between(f32, f32);
extern void hero_turn_towards_mp(void *, s32, f32, f32, f32);
extern s32 points_within_radius(f32, void *, void *);
extern void hero_place_mp(void *, void *, void *, s32, s32, s32, s32);
extern void net_advance_player_state(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x98];
    /* 0x98 */ u8 *next_packet;
} HeroRemoteCameraMpData;


/* Decodes the scrambled 32-bit value kept at scrambled: the byte there and its address select
   eight table bytes, gathered into work and unmasked with XOR. Returns 0 when the byte is 0. */
static __inline__ u32 decode_00664760(u8 *scrambled) {
    HeroRemoteStateDecodeBuf work;
    s32 index;
    s32 k;
    s32 m;
    s32 i;
    u8 *out_byte;

    if (*scrambled == 0) {
        return 0;
    }
    index = *scrambled;
    k = ((u32)scrambled - index) & 7;
    m = index + 1;
    out_byte = work.b;
    for (i = 0; i < 40; i += 5) {
        *out_byte++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    work.w[0] ^= (u32)scrambled;
    work.w[1] ^= work.w[0];
    return work.w[1];
}

/* Copies the three floats at s into d and zeroes the fourth word. */
static __inline__ void set_00664760(vu0_v4 *dest, f32 *source) {
    dest->x = source[0];
    dest->y = source[1];
    dest->z = source[2];
    ((s32 *)dest)[3] = 0;
}

/* Returns 1 when the hero has a camera whose byte is set and his state is st. */
static __inline__ s32 flag_00664760(struct MpHero *ratchet, u32 state) {
    u8 matches;

    if ((u8 *)ratchet->own_camera != 0) {
        matches = 0;
        if (((u8 *)ratchet->own_camera)[0x27B] != 0 && (decode_00664760(&ratchet->state) ^ state) == 0) {
            matches |= 1;
        }
    } else {
        matches = 0;
    }
    return matches;
}

/* Keeps a remote player in step with his network packets: notes where he was, reads the next
   packet's position and state, changes his state or facing to match, sets up the position
   correction, fires any queued placement event and advances the packet frame. */
void hero_remote_sync_mp(struct MpHero *ratchet) {
    struct NetRecord *net_data = ratchet->net_data;
    u8 *q = net_data->unk_C44;
    u8 *packet;
    struct HeroRemoteSyncNextPacket *next_packet;
    s32 frame;

    if (q != 0 && (net_data->unk_C42 == 0 || D_001D5A1C_sda - net_data->unk_C3C >= net_data->unk_C41)) {
        packet = q;
    } else {
        packet = 0;
    }
    if (packet == 0) {
        return;
    }
    frame = (ratchet->net_data)[0xC31];
    if (frame == 2) {
        *(vu0_q *)&ratchet->unk_4D40 = *(vu0_q *)&ratchet->position;
        *(vu0_q *)&ratchet->unk_4D70 = *(vu0_q *)&ratchet->rotation;
        ratchet->recorded_state = decode_00664760(&ratchet->state);
        ratchet->unk_4D88 = packet[0x16];
        {
            HeroRemoteCameraMpData *c = ((struct NetRecord *)ratchet->net_data)->unk_C44;

            next_packet = 0;
            if (c != 0) {
                next_packet = c->next_packet;
            }
        }
        if (next_packet == 0) {
            goto end;
        }
        if (((u8 *)next_packet)[0x16] != (packet[0x16] + 1) % 256) {
            goto end;
        }
        {
            vu0_v4 next_position __attribute__((aligned(16)));
            f32 correction_range;

            ((s32 *)&next_position)[3] = 0;
            if (next_packet->unk_14 & 0x1000000) {
                u8 next_state = next_packet->next_state;

                copy_memory_aligned(&next_position, (u8 *)next_packet + 0x6D, 12);
                if (decode_00664760(&ratchet->state) == next_state) {
                    goto copy;
                }
                if (next_state != 0) {
                    if ((decode_00664760(ratchet->state_type) ^ 0x14) != 0) {
                        goto copy;
                    }
                    if (next_state == 0x76) {
                        goto copy;
                    }
                }
                if ((decode_00664760(&ratchet->state) ^ 0x37) == 0) {
                    goto copy;
                }
                if (next_state == 0x37) {
                    goto copy;
                }
                if ((decode_00664760(&ratchet->state) ^ 0x66) == 0) {
                    goto copy;
                }
                if (next_state == 0x16) {
                    goto copy;
                }
                if (next_state == 0x2B) {
                    goto copy;
                }
                if ((decode_00664760(&ratchet->state) ^ 0x8F) == 0) {
                    goto copy;
                }
                if ((decode_00664760(&ratchet->state) ^ 0x8E) == 0) {
                    goto copy;
                }
                if ((decode_00664760(&ratchet->state) ^ 0x22) == 0) {
                    goto copy;
                }
                if ((decode_00664760(&ratchet->state) ^ 0x31) == 0 && ratchet->state_timer < 501) {
                    goto copy;
                }
                {
                    u8 found = flag_00664760(ratchet, 0x31);
                    if (found) {
                        goto copy;
                    }
                }
                if (hero_recent_state_mp(ratchet, 0x8F, 10)) {
                    goto copy;
                }
                if ((decode_00664760(&ratchet->state) ^ 0x16) == 0 && ratchet->state_timer < 33) {
                    goto copy;
                }
                if ((decode_00664760(ratchet->state_type) ^ 0x14) == 0 && ratchet->state_timer < 176) {
                    goto copy;
                }
                (*(void (**)(void *, s32, s32, s32, s32))((u8 *)ratchet->vtable + 0x34))(ratchet, next_state, 1, 1, 1);
copy:
                {
                vu0_v4 next_rotation __attribute__((aligned(16)));
                s32 b4;

                copy_memory_aligned(&b4, next_packet->unk_68, 4);
                unpack_angles_mp(&next_rotation, &b4);
                ((s32 *)&next_rotation)[3] = 0;
                if ((decode_00664760(ratchet->state_type) ^ 0xE) != 0 &&
                    angle_between(ratchet->rotation.z, ((f32 *)&next_rotation)[2]) > 229.18311f) {
                    vu0_v4 n[3];

                    ratchet->move_yaw = ((f32 *)&next_rotation)[2];
                    mat3_from_euler_vu0((f32 *)n, (f32 *)&next_rotation);
                    *(vu0_q *)&ratchet->move_dir = *(vu0_q *)&n[0];
                    hero_turn_towards_mp(ratchet, 0, 0.288000017f, 0.648f, 0.488692194f);
                }
                }
            } else {
                ((f32 *)&next_position)[0] = next_packet->unk_10 * 0.015625f;
                ((f32 *)&next_position)[1] = next_packet->unk_12 * 0.015625f;
                ((f32 *)&next_position)[2] = (u16)next_packet->unk_14 * 0.015625f;
            }
            correction_range = 0.3f;
            if (next_packet->unk_14 & 0x1000000) {
                correction_range = 0.2f;
            }
            vec_sub_ab(&ratchet->unk_4D50, &ratchet->received_position, &next_position);
            if ((decode_00664760(ratchet->state_type) ^ 0xE) != 0) {
                if (points_within_radius(correction_range, &ratchet->position, &next_position) == 0) {
                    ratchet->unk_4D23 = 4;
                    vec_sub_ab(&ratchet->unk_4D50, &ratchet->received_position, &ratchet->unk_4D40);
                    goto end;
                }
            }
            if ((decode_00664760(ratchet->state_type) ^ 0xE) != 0) {
                ratchet->unk_4D23 = 0;
            }
        }
    }
end:
    if (frame >= ratchet->unk_255F && ratchet->unk_255E == packet[0x16]) {
        if (decode_00664760(&ratchet->state) != ratchet->unk_255D) {
            vu0_v4 v0 __attribute__((aligned(16)));
            vu0_v4 v1 __attribute__((aligned(16)));

            set_00664760(&v0, (f32 *)ratchet->unk_2560);
            set_00664760(&v1, (f32 *)ratchet->unk_256C);
            if (ratchet->unk_255D != 0x76) {
                if (ratchet->unk_255D != 0x39 ||
                    ((decode_00664760(&ratchet->state) ^ 0x8F) != 0 && (decode_00664760(&ratchet->state) ^ 0x39) != 0 &&
                     (decode_00664760(ratchet->prev_state) ^ 0x8F) != 0)) {
                    hero_place_mp(ratchet, &v0, &v1, ratchet->unk_255D, 0, 0, 0);
                }
            }
        }
        ratchet->unk_255D = 0;
        ratchet->unk_255F = 0xFF;
    }
    (ratchet->net_data)[0xC31]++;
    if ((ratchet->net_data)[0xC31] == 4) {
        net_advance_player_state(ratchet->net_data);
        if (++ratchet->unk_4D22 >= 11) {
            ratchet->unk_4D20 = 1;
        }
    }
}
/* localdecomp:end func_L39_00664760 */

/* localdecomp:start func_L39_00665568 */
typedef union HeroRemoteWeaponDecodeBuf {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} HeroRemoteWeaponDecodeBuf;

typedef struct HeroRemotePlayerData {
    u8 pad0[0x48];
    u32 unk_48;
    u8 pad4C[0x80 - 0x4C];
    u16 unk_80;
    u16 unk_82;
    u16 unk_84;
} HeroRemotePlayerData;

typedef struct HeroRemoteNetData {
    u32 pad0;
    HeroRemotePlayerData *unk_04;
} HeroRemoteNetData;

typedef struct HeroRemoteWeaponView {
    u8 pad0[0x478];
    u32 unk_478;
    u8 pad47C[0x1A19 - 0x47C];
    u8 unk_1A19;
    u8 pad1A1A[0x1A40 - 0x1A1A];
    u8 owned_weapons;
    u8 unk_1A41;
    u8 pad1A42[0x1A52 - 0x1A42];
    u8 weapon_ammo[16];
    u8 pad1A62[0x2558 - 0x1A62];
    HeroRemoteNetData *net_data;
} HeroRemoteWeaponView;

extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_weapon_bits_spare_handle[];
extern u8 hero_value16_decode_table[];
extern u8 hero_value16_spare_handle[];
extern void mp_weapon_give(void *, s32, s32);

/* Picks the table slot for a new write of the scrambled value at scrambled: a first write takes
   the next slot number, a later one trades its slot for the spare one, so the bytes move on
   every write. */
static __inline__ void PrepC_00665568(u8 *scrambled) {
    s32 old_index;
    if (*scrambled == 0) {
        *scrambled = ++hero_weapon_bits_decode_table[0];
    } else {
        old_index = *scrambled;
        *scrambled = hero_weapon_bits_spare_handle[0];
        hero_weapon_bits_spare_handle[0] = old_index;
    }
}

/* Picks the table slot for a new write of the scrambled value at scrambled: a first write takes
   the next slot number, a later one trades its slot for the spare one, so the bytes move on
   every write. Uses the second 16-bit table's counters. */
static __inline__ void PrepE_00665568(u8 *scrambled) {
    s32 old_index;
    if (*scrambled == 0) {
        *scrambled = ++hero_value16_decode_table[0];
    } else {
        old_index = *scrambled;
        *scrambled = hero_value16_spare_handle[0];
        hero_value16_spare_handle[0] = old_index;
    }
}

/* Decodes the scrambled 16-bit value kept at scrambled: the byte there and its address select
   eight table bytes, gathered into work and unmasked with XOR. Returns 0 when the byte is 0. */
static __inline__ s16 Dec16C_00665568(void *address) {
    u8 *scrambled = address;
    HeroRemoteWeaponDecodeBuf work;
    u32 a;
    u32 b;
    s32 index;
    s32 k;
    s32 m;
    s32 i;
    u8 *out_byte;

    if (*scrambled == 0) {
        return 0;
    }
    index = *scrambled;
    k = ((u32)scrambled - index) & 7;
    m = index + 1;
    out_byte = work.b;
    for (i = 0; i < 24; i += 3) {
        s32 x = ((k + i) & 7) * 209 + m;
        *out_byte++ = hero_weapon_bits_decode_table[x];
    }
    a = work.w[0] ^ (u32)scrambled;
    b = work.w[1] ^ a;
    work.w[0] = a;
    work.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return work.h[2];
}

/* Stores value as a scrambled 16-bit value at scrambled: moves it to another table slot, masks
   it with a key picked by the address and scatters the eight bytes through the table. */
static __inline__ void Set16C_00665568(u8 *scrambled, s16 value) {
    u8 *address = scrambled;
    HeroRemoteWeaponDecodeBuf work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *in_byte;

    PrepC_00665568(scrambled);
    key = ((u32 *)hero_weapon_bits_decode_table)[((u32)address * mp_menu_frame_count) % 418];
    k = ((u32)scrambled - *scrambled) & 7;
    work.h[2] = value;
    work.w[0] = (u32)scrambled ^ key;
    work.w[1] = ((work.w[1] & 0xFFFF) | (work.w[1] << 16)) ^ key;
    m = *scrambled + 1;
    in_byte = work.b;
    for (i = 0; i < 24; i += 3) {
        s32 x = ((k + i) & 7) * 209 + m;
        hero_weapon_bits_decode_table[x] = *in_byte++;
    }
}

/* Stores value as a scrambled 32-bit value at scrambled: moves it to another table slot, masks
   it with a key picked by the address and scatters the eight bytes through the table. */
static __inline__ void Set32E_00665568(u8 *scrambled, u32 value) {
    HeroRemoteWeaponDecodeBuf work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *in_byte;

    PrepE_00665568(scrambled);
    key = ((u32 *)hero_value16_decode_table)[((u32)scrambled * mp_menu_frame_count) % 386];
    k = ((u32)scrambled - *scrambled) & 7;
    work.w[0] = (u32)scrambled ^ key;
    work.w[1] = ((value & 0xFFFF) | (value << 16)) ^ key;
    m = *scrambled + 1;
    in_byte = work.b;
    for (i = 0; i < 24; i += 3) {
        s32 x = ((k + i) & 7) * 193 + m;
        hero_value16_decode_table[x] = *in_byte++;
    }
}

/*
 * Applies the weapon data in a remote player's packet: selects weapons newly added to the owned
 * mask, stores both weapon masks, updates the per-weapon ammo flags and stores the received value
 * when it differs.
 */
void hero_remote_apply_weapons_mp(struct MpHero *ratchet) {
    HeroRemoteWeaponView *self = (HeroRemoteWeaponView *)ratchet;
    s32 weapon;
    s32 added;
    s32 i;

    added = self->net_data->unk_04->unk_80 & (((s16)Dec16C_00665568(&self->owned_weapons) ^ self->net_data->unk_04->unk_80));
    if (added != 0) {
        for (i = 0; i < 16; i++) {
            if ((added >> i) & 1) {
                mp_weapon_give(&self->owned_weapons, i, 0);
            }
        }
    }
    Set16C_00665568(&self->owned_weapons, self->net_data->unk_04->unk_80);
    Set16C_00665568(&self->unk_1A41, self->net_data->unk_04->unk_82);
    for (weapon = 0; weapon < 16; weapon++) {
        if ((u16)Dec16C_00665568(&self->weapon_ammo[weapon]) != 0) {
            if ((1 << weapon) == 0) {
                if (self->net_data->unk_04->unk_84 & 1) {
                    Set16C_00665568(&self->weapon_ammo[weapon], 0);
                }
            }
        } else {
            if ((self->net_data->unk_04->unk_84 >> weapon) & 1) {
                Set16C_00665568(&self->weapon_ammo[weapon], 1);
            }
        }
    }
    if (self->net_data->unk_04->unk_48 != self->unk_478) {
        Set32E_00665568(&self->unk_1A19, self->net_data->unk_04->unk_48);
    }
}
/* localdecomp:end func_L39_00665568 */
