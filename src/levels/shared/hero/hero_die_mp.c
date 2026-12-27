#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_die_mp.h"
#include "structs/mp_core_records.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/vector.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_ui.h"
#include "structs/hero_types.h"
#include "structs/mp_match.h"
#include "structs/globals_network.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 b0;
    u8 player_index;
    u8 b2;
} S_00627EF8;

/* declared by functions of L39_00622990.c, which this file was cut from */
extern u8 hero_value_decode_table[];

/* declared by functions of L39_00623FB8.c, which this file was cut from */

/* localdecomp:start func_L39_00627EF8 */
extern void dme_send_app_short(s32, s32, s32, s32, s32, void *);
extern struct MpNetworkState mp_network_state[];

/*
 * Sends a 16-byte network message holding the vector v, the hero's player index and two bytes of
 * the record; with flag, bit 0x40 of the last byte is set. Nothing is sent while the network
 * state's +0x170 word is set.
 */
void hero_push_send_mp(struct MpHero *ratchet, f32 *push, s32 set_bit_40) {
    S_00627EF8 message;
    struct NetRecord *record;
    struct MpNetworkState *network;

    message.player_index = ratchet->player_index;
    record = ratchet->net_data;
    message.b0 = record->unk_C34;
    message.b2 = record->unk_C31;
    if (set_bit_40 != 0) {
        message.b2 |= 0x40;
    }
    network = mp_network_state;
    message.x = push[0];
    message.y = push[1];
    message.z = push[2];
    if (network->offline == 0) {
        s32 net_id = network->connection;
        u8 client_index = network->reliable;
        dme_send_app_short(client_index | 0x80, net_id, -1, *(s32 *)0x2405E4, 16, &message);
    }
}
/* localdecomp:end func_L39_00627EF8 */

/* localdecomp:start func_L39_00627F88 */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 pad0[2];
    u8 flags;
} HeroPushMessage;

extern void copy_memory_aligned(void *, void *, s32);
extern void moby_hit_flash_start_front(s32, void *);

/* Takes in the message `hero_push_send_mp` sends, for a hero on another console: the first one is
   copied to +0x24EC, later ones add their vector and flags to it. */
void hero_push_receive_mp(struct MpHero *ratchet, HeroPushMessage *message) {
    if (ratchet->is_local != 0) {
        return;
    }
    if (ratchet->unk_24FC == 0) {
        ratchet->unk_24FC = 1;
        copy_memory_aligned(&ratchet->unk_24EC, message, 16);
    } else {
        ratchet->unk_24FA |= message->flags;
        ratchet->unk_24EC += message->x;
        ratchet->unk_24F0 += message->y;
        ratchet->unk_24F4 += message->z;
    }
    if ((ratchet->unk_24F9 & 0xF0) == 0) {
        moby_hit_flash_start_front((s32)ratchet->body_moby, &ratchet->unk_2504);
    }
}
/* localdecomp:end func_L39_00627F88 */

/* localdecomp:start func_L39_00628038 */
typedef union Buf_00628038 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} Buf_00628038;

extern u8 hero_value_spare_handle[];
extern u32 mp_menu_frame_count;

/* Reads a protected 32-bit value: gathers its bytes from the pool column the handle selects and
   unmasks them with the handle's address. An unused handle reads as 0. */
static inline u32 Dec_00628038(u8 *handle) {
    Buf_00628038 buf;
    u32 key;
    u32 word;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = hero_value_decode_table[column + ((rotation + i) & 7) * 255];
    }
    key = buf.w[0] ^ (u32)handle;
    word = buf.w[1] ^ key;
    buf.w[0] = key;
    buf.w[1] = word;
    return word;
}

/* Tests whether a protected 32-bit value equals v. */
static inline s32 DecEq_00628038(u8 *handle, s32 value) {
    return Dec_00628038(handle) == value;
}

/* Gives a protected value's handle a new slot before a write: an unused handle (0) takes the
   next number from byte 0 of the pool, otherwise it swaps with the pool's spare slot. */
static inline void Prep_00628038(u8 *handle) {
    s32 old_slot;
    if (*handle == 0) {
        *handle = ++hero_value_decode_table[0];
    } else {
        old_slot = *handle;
        *handle = hero_value_spare_handle[0];
        hero_value_spare_handle[0] = old_slot;
    }
}

/* Writes a protected 16-bit value: moves the handle to a new slot, then scatters the masked
   bytes over the pool. */
static inline void Set16_00628038(u8 *handle, s16 value) {
    u8 *hash_handle = handle;
    Buf_00628038 buf;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *in;

    Prep_00628038(handle);
    key = ((u32 *)hero_value_decode_table)[((u32)hash_handle * mp_menu_frame_count) % 510];
    rotation = ((u32)handle - *handle) & 7;
    buf.h[2] = value;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value_decode_table[column + ((rotation + i) & 7) * 255] = *in++;
    }
}


typedef struct VT_00628038 {
    u8 pad0[0x1C];
    s32 (*unk_1C)(void *, s32);
    u8 pad20[0x34 - 0x20];
    s32 (*unk_34)(void *, s32, s32, s32, s32);
} VT_00628038;

typedef struct Sub_00628038 {
    u8 pad0[0xAA];
    s16 moby_class;
} Sub_00628038;

typedef struct Obj_00628038 {
    u8 pad0[3];
    u8 unk_03;
    u8 pad4[0x14 - 4];
    VT_00628038 *vt;
    u8 pad18[0x1C - 0x18];
    Sub_00628038 *unk_1C;
    u8 pad20[0x2544 - 0x20];
    u8 unk_2544;
} Obj_00628038;

extern s32 mp_app_channel_4;
extern Obj_00628038 *guber_find(s32);
extern s32 kill_source_code_from_class(s32);
extern s32 rand_below_mp(s32);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern void mp_kill_record(void *);
extern s32 mp_node_team_value(void *);

/*
 * Kills the hero: does nothing if he is already in state 0x90, otherwise (on his own console)
 * tells the other machines who killed him and how, starts the respawn timer and enters state 0x90.
 * keep_weapons is stored and stops the respawn from leaving his weapons behind.
 */
void hero_die_mp(struct MpHero *ratchet, s32 keep_weapons) {
    s32 already_dead;

    if (DecEq_00628038(&ratchet->state, 0x90)) {
        return;
    }
    if (keep_weapons != 0) {
        ratchet->unk_2501 = 1;
    } else {
        ratchet->unk_2501 = 0;
    }
    already_dead = DecEq_00628038(ratchet->prev_state_type, 0x14);
    if (ratchet->is_local != 0) {
        if (!already_dead) {
            HeroDeathMessage message;
            Obj_00628038 *killer;

            killer = guber_find(ratchet->killer_uid);
            if (killer != 0 && (killer->unk_03 & 0xF) == 0 && killer->vt->unk_1C(killer, ratchet->team) == 0) {
                message.unk_00 = killer->unk_2544;
            } else if (killer != 0 && (killer->unk_03 & 0xF) == 2 && killer->unk_1C != 0) {
                message.unk_00 = kill_source_code_from_class(killer->unk_1C->moby_class);
            } else {
                message.unk_00 = -1;
            }
            message.player_index = ratchet->player_index;
            message.unk_01 = Dec_00628038(&ratchet->state);
            message.unk_03 = ratchet->unk_24D0;
            message.killer_uid = ratchet->killer_uid;
            message.unk_04 = rand_below_mp(0x10);
            if (mp_network_state->offline == 0) {
                dme_send_app(mp_network_state->reliable | 0x40, mp_network_state->connection, -1, mp_app_channel_4, 0xC, &message);
            }
            mp_kill_record(&message);
        }
    }
    Set16_00628038(ratchet->unk_31C, mp_node_team_value(ratchet));
    *(s32 *)&ratchet->anim_speed = 0;
    ratchet->unk_1A13 = 0;
    ((struct VT_00628038 *)ratchet->vtable)->unk_34(ratchet, 0x90, 0, 1, 1);
}
/* localdecomp:end func_L39_00628038 */

/* localdecomp:start func_L39_00628428 */


/* Gives a protected value's handle a new slot before a write: an unused handle (0) takes the
   next number from byte 0 of the pool, otherwise it swaps with the pool's spare slot. */
static inline void Prep_00628428(u8 *handle) {
    s32 old_slot;
    if (*handle == 0) {
        *handle = ++hero_value_decode_table[0];
    } else {
        old_slot = *handle;
        *handle = hero_value_spare_handle[0];
        hero_value_spare_handle[0] = old_slot;
    }
}

/* Reads a protected float from the pool. An unused handle reads as 0. */
static inline f32 DecF_00628428(u8 *handle) {
    HeroHealthDecodeBuf buf;
    u32 key;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0.0f;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = hero_value_decode_table[column + ((rotation + i) & 7) * 255];
    }
    key = buf.w[0] ^ (u32)handle;
    buf.w[0] = key;
    buf.w[1] ^= key;
    return buf.f[1];
}

/* Writes a protected float: moves the handle to a new slot, then scatters the masked bytes over
   the pool. */
static inline void SetF_00628428(u8 *handle, f32 value) {
    u8 *hash_handle = handle;
    HeroHealthDecodeBuf buf;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *in;

    Prep_00628428(handle);
    key = ((u32 *)hero_value_decode_table)[((u32)hash_handle * mp_menu_frame_count) % 510];
    rotation = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ key;
    buf.f[1] = value;
    buf.w[1] ^= key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table[column + ((rotation + i) & 7) * 255] = *in++;
    }
}


typedef struct Obj_00628428 {
    u8 pad0[0x34];
    u16 unk_34;
} Obj_00628428;

typedef struct MpPlayerHealthSync {
    u8 pad0[0x44];
    f32 unk_44;
} MpPlayerHealthSync;

typedef struct Lnk_00628428 {
    u8 pad0[4];
    MpPlayerHealthSync *unk_04;
} Lnk_00628428;

typedef struct Ret_00628428 {
    u8 pad0[0xE];
    u8 unk_0E;
} Ret_00628428;

extern struct MpMatchSettings *mp_match_settings_ptr;
extern void hero_drop_weapons_mp();
extern void hero_clear_weapons_mp(void *);
extern void hero_give_random_weapons_mp(void *, s32);
extern s32 first_allowed_weapon_mp(void *);
extern void mp_weapon_give(void *, s32, s32);
extern void mp_weapon_request_if_owned(void *, s32);
extern void hero_reset_collision_mp(struct MpHero *);
extern Ret_00628428 *moby_damage_record(void *);
extern void mp_spawn_point_choose(void *, void *, void *, s32);
extern void hero_place_mp(void *, void *, void *, s32, s32, s32, s32);
extern void hero_teleport_particles_mp(void *, void *);
extern void hero_play_sound_mp(void *, s32, s32);

/* Respawns the hero: drops what he carried, empties his inventory, gives him new starting
   weapons, sets health to 15 and, on his own console, puts him at a spawn point. */
void hero_respawn_mp(struct MpHero *ratchet) {
    u8 spawn_pos[16];
    u8 spawn_rot[16];
    s32 weapon;
    Ret_00628428 *damage_record;

    if (ratchet->is_local != 0 && ratchet->unk_2501 == 0) {
        hero_drop_weapons_mp();
    }
    ratchet->team_2502 = -1;
    hero_clear_weapons_mp(ratchet);
    if (mp_match_settings_ptr->options.spawn_with_weapons != 0) {
        hero_give_random_weapons_mp(ratchet, 3);
    } else {
        weapon = first_allowed_weapon_mp(ratchet);
        mp_weapon_give(ratchet->owned_items, weapon, 1);
        mp_weapon_request_if_owned(ratchet->owned_items, weapon);
    }
    if (mp_match_settings_ptr->options.charge_boots != 0) {
        mp_weapon_give(ratchet->owned_items, 0xF, 0);
    }
    ratchet->can_look = 0;
    ((struct Obj_00628428 *)ratchet->body_moby)->unk_34 &= 0x7FFF;
    ratchet->unk_1A15 = 0;
    hero_reset_collision_mp(ratchet);
    ratchet->unk_2458 = 0;
    SetF_00628428(ratchet->health, 15.0f);
    if ((struct Lnk_00628428 *)ratchet->net_data != 0 && ((struct Lnk_00628428 *)ratchet->net_data)->unk_04 != 0 &&
        (ratchet->is_local != 0 || ((struct Lnk_00628428 *)ratchet->net_data)->unk_04->unk_44 == 0.0f)) {
        ((struct Lnk_00628428 *)ratchet->net_data)->unk_04->unk_44 = DecF_00628428(ratchet->health);
    }
    damage_record = moby_damage_record((void *)ratchet->body_moby);
    if (damage_record != 0) {
        damage_record->unk_0E = 1;
    }
    if (ratchet->is_local != 0) {
        mp_spawn_point_choose(ratchet, spawn_pos, spawn_rot, 0);
        hero_place_mp(ratchet, spawn_pos, spawn_rot, 0, 1, 1, 1);
        hero_teleport_particles_mp(ratchet, spawn_pos);
        *(s32 *)&ratchet->unk_F0.x = 0;
        *(s32 *)&ratchet->unk_F0.y = 0;
        ratchet->unk_2488 = 1;
        ratchet->unk_F0.z = 2.0f;
        hero_play_sound_mp(ratchet, 0x1A, 0x10);
    }
}
/* localdecomp:end func_L39_00628428 */

/* localdecomp:start func_L39_00628760 */
typedef union InventoryDecodeBuf {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} InventoryDecodeBuf;

extern u8 hero_value16_decode_table[];
extern u8 hero_value16_spare_handle[];
extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_weapon_bits_spare_handle[];
extern u8 hero_fire_frame_decode_table[];
extern u8 hero_fire_frame_spare_handle[];
extern u8 hero_weapon_kills_decode_table[];
extern u8 hero_weapon_kills_spare_handle[];
extern void hero_remove_items_mp(void *);

/* Gives a protected value's handle a new slot before a write, in the first of the four inventory
   pools. */
static inline void PrepA_00628760(u8 *handle) {
    s32 old_slot;
    if (*handle == 0) {
        *handle = ++hero_value16_decode_table[0];
    } else {
        old_slot = *handle;
        *handle = hero_value16_spare_handle[0];
        hero_value16_spare_handle[0] = old_slot;
    }
}

/* Gives a protected value's handle a new slot before a write, in the second of the four
   inventory pools. */
static inline void PrepB_00628760(u8 *handle) {
    s32 old_slot;
    if (*handle == 0) {
        *handle = ++hero_fire_frame_decode_table[0];
    } else {
        old_slot = *handle;
        *handle = hero_fire_frame_spare_handle[0];
        hero_fire_frame_spare_handle[0] = old_slot;
    }
}

/* Gives a protected value's handle a new slot before a write, in the third of the four inventory
   pools. */
static inline void PrepC_00628760(u8 *handle) {
    s32 old_slot;
    if (*handle == 0) {
        *handle = ++hero_weapon_bits_decode_table[0];
    } else {
        old_slot = *handle;
        *handle = hero_weapon_bits_spare_handle[0];
        hero_weapon_bits_spare_handle[0] = old_slot;
    }
}

/* Gives a protected value's handle a new slot before a write, in the fourth of the four
   inventory pools. */
static inline void PrepD_00628760(u8 *handle) {
    s32 old_slot;
    if (*handle == 0) {
        *handle = ++hero_weapon_kills_decode_table[0];
    } else {
        old_slot = *handle;
        *handle = hero_weapon_kills_spare_handle[0];
        hero_weapon_kills_spare_handle[0] = old_slot;
    }
}

/* Writes 0 to a protected value of the first inventory pool. */
static inline void ClrA_00628760(void *value_handle) {
    u8 *handle = value_handle;
    InventoryDecodeBuf buf;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *in;

    PrepA_00628760(handle);
    key = ((u32 *)hero_value16_decode_table)[((u32)handle * mp_menu_frame_count) % 386];
    rotation = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 index = ((rotation + i) & 7) * 193 + column;
        hero_value16_decode_table[index] = *in++;
    }
}

/* Writes a protected 16-bit value in the third inventory pool. */
static inline void Set16C_00628760(u8 *handle, s16 value) {
    u8 *hash_handle = handle;
    InventoryDecodeBuf buf;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *in;

    PrepC_00628760(handle);
    key = ((u32 *)hero_weapon_bits_decode_table)[((u32)hash_handle * mp_menu_frame_count) % 418];
    rotation = ((u32)handle - *handle) & 7;
    buf.h[2] = value;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 index = ((rotation + i) & 7) * 209 + column;
        hero_weapon_bits_decode_table[index] = *in++;
    }
}

/* Writes a protected byte in the third inventory pool. */
static inline void SetBC_00628760(u8 *handle, u8 value) {
    u8 *hash_handle = handle;
    InventoryDecodeBuf buf;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *in;

    PrepC_00628760(handle);
    key = ((u32 *)hero_weapon_bits_decode_table)[((u32)hash_handle * mp_menu_frame_count) % 418];
    rotation = ((u32)handle - *handle) & 7;
    buf.b[4] = value;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 index = ((rotation + i) & 7) * 209 + column;
        hero_weapon_bits_decode_table[index] = *in++;
    }
}

/* Writes a protected byte in the second inventory pool. */
static inline void SetBB_00628760(u8 *handle, u8 value) {
    u8 *hash_handle = handle;
    InventoryDecodeBuf buf;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *in;

    PrepB_00628760(handle);
    key = ((u32 *)hero_fire_frame_decode_table)[((u32)hash_handle * mp_menu_frame_count) % 386];
    rotation = ((u32)handle - *handle) & 7;
    buf.b[4] = value;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 index = column + ((rotation + i) & 7) * 193;
        hero_fire_frame_decode_table[index] = *in++;
    }
}

/* Writes a protected 16-bit value in the fourth inventory pool. */
static inline void Set16D_00628760(u8 *handle, s16 value) {
    u8 *hash_handle = handle;
    InventoryDecodeBuf buf;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *in;

    PrepD_00628760(handle);
    key = ((u32 *)hero_weapon_kills_decode_table)[((u32)hash_handle * mp_menu_frame_count) % 258];
    rotation = ((u32)handle - *handle) & 7;
    buf.h[2] = value;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_weapon_kills_decode_table[column + ((rotation + i) & 7) * 129] = *in++;
    }
}

typedef struct MpHeroInventory {
    u8 pad0[0x478];
    s32 item_in_hand;
    u8 pad47C[0x18D0 - 0x47C];
    s32 unk_18D0[6];
    u8 pad18E8[0x1A13 - 0x18E8];
    u8 unk_1A13;
    u8 pad1A14[0x1A19 - 0x1A14];
    u8 unk_1A19[6];
    u8 unk_1A1F[6];
    u8 unk_1A25[6];
    u8 unk_1A2B[6];
    u8 pad1A31;
    u8 unk_1A32[8];
    u8 pad1A3A[0x1A40 - 0x1A3A];
    u8 unk_1A40;
    u8 unk_1A41;
    u8 pad1A42[0x1A52 - 0x1A42];
    u8 unk_1A52[16];
    u8 unk_1A62[16];
    u8 unk_1A72[8];
} MpHeroInventory;


/* Empties the hero's inventory: zeroes the owned and upgraded weapon masks, the per-weapon ammo
   and kill counts and the other protected slots, then gives items 0xB and 0xE. */
void hero_clear_weapons_mp(void *hero_arg) {
    MpHeroInventory *ratchet = hero_arg;
    s32 i;
    s32 j;
    s32 k;

    Set16C_00628760(&ratchet->unk_1A40, 0);
    Set16C_00628760(&ratchet->unk_1A41, 0);
    hero_remove_items_mp(ratchet);
    for (i = 0; i < 6; i++) {
        ((struct MpHero *)((u8 *)ratchet + i * 0x50))->item_in_hand = 0;
        ratchet->unk_18D0[i] = 0;
        ClrA_00628760(&ratchet->unk_1A1F[i]);
        ClrA_00628760(&ratchet->unk_1A25[i]);
        ClrA_00628760(&ratchet->unk_1A2B[i]);
        ClrA_00628760(&ratchet->unk_1A19[i]);
    }
    for (j = 0; j < 8; j++) {
        SetBC_00628760(&ratchet->unk_1A32[j], 0);
        SetBB_00628760(&ratchet->unk_1A72[j], 0);
    }
    for (k = 0; k < 16; k++) {
        Set16C_00628760(&ratchet->unk_1A52[k], 0);
        Set16D_00628760(&ratchet->unk_1A62[k], 0);
    }
    ratchet->unk_1A13 = 0;
    mp_weapon_give(&ratchet->unk_1A40, 0xB, 0);
    mp_weapon_give(&ratchet->unk_1A40, 0xE, 0);
}
/* localdecomp:end func_L39_00628760 */

/* localdecomp:start func_L39_00629098 */
typedef union Buf_00629098 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} Buf_00629098;


/* Gives a protected value's handle a new slot before a write: an unused handle (0) takes the
   next number from byte 0 of the pool, otherwise it swaps with the pool's spare slot. */
static inline void Prep_00629098(u8 *handle) {
    s32 old_slot;
    if (*handle == 0) {
        *handle = ++hero_value_decode_table[0];
    } else {
        old_slot = *handle;
        *handle = hero_value_spare_handle[0];
        hero_value_spare_handle[0] = old_slot;
    }
}

/* Writes a protected 16-bit value: moves the handle to a new slot, then scatters the masked
   bytes over the pool. */
static inline void Set16_00629098(u8 *handle, s16 value) {
    u8 *hash_handle = handle;
    Buf_00629098 buf;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *in;

    Prep_00629098(handle);
    buf.h[2] = value;
    key = ((u32 *)hero_value_decode_table)[((u32)hash_handle * mp_menu_frame_count) % 510];
    rotation = ((u32)handle - *handle) & 7;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    buf.w[0] = (u32)handle ^ key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value_decode_table[column + ((rotation + i) & 7) * 255] = *in++;
    }
}

/* Reads a protected 16-bit value from the pool; the value is stored twice and copies that
   disagree are divided away. An unused handle reads as 0. */
static inline s16 Dec16_00629098(u8 *handle) {
    Buf_00629098 buf;
    u32 key;
    u32 word;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 24; i += 3) {
        *out++ = hero_value_decode_table[column + ((rotation + i) & 7) * 255];
    }
    key = buf.w[0] ^ (u32)handle;
    word = buf.w[1] ^ key;
    buf.w[0] = key;
    buf.w[1] = (word >> 16) / (((word ^ (word >> 16)) << 16) + 1);
    return buf.h[2];
}

extern void moby_remove(s32);

/*
 * Removes the moby held, clears the timer and restores the hero's standard collision heights (0.8
 * and 0.7) and radius (0.45).
 */
void hero_reset_collision_mp(struct MpHero *ratchet) {
    if (ratchet->unk_13F4 != 0) {
        moby_remove(ratchet->unk_13F4);
        ratchet->unk_13F4 = 0;
    }
    if (Dec16_00629098(ratchet->unk_313) != 0) {
        Set16_00629098(ratchet->unk_313, 0);
    }
    ratchet->capsule_top = 0.8f;
    ratchet->capsule_bottom = 0.7f;
    ratchet->radius = 0.45f;
    ratchet->capsule_top_target = ratchet->capsule_top;
    ratchet->capsule_bottom_target = ratchet->capsule_bottom;
}
/* localdecomp:end func_L39_00629098 */

/* localdecomp:start func_L39_00629290 */
typedef union Buf_00629290 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[4];
} Buf_00629290;


extern void guber_type7_spawn_event(s32, s32 *, void *);
extern void guber_event_write(s32, void *, s32);

/* Reads a protected 16-bit value from the pool; the value is stored twice and copies that
   disagree are divided away. An unused handle reads as 0. */
static __inline__ s16 Dec16_00629290(u8 *handle) {
    Buf_00629290 buf;
    u32 key;
    u32 word;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 24; i += 3) {
        *out++ = hero_weapon_bits_decode_table[((rotation + i) & 7) * 209 + column];
    }
    key = buf.w[0] ^ (u32)handle;
    word = buf.w[1] ^ key;
    buf.w[0] = key;
    buf.w[1] = (word >> 16) / (((word ^ (word >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Copies three floats. */
static __inline__ void Copy_00629290(Vec3f *dst, Vec3f *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* Appends a 16-bit value to a network event's data. */
static __inline__ void Send16_00629290(s32 event, u16 value) {
    u16 data = value;
    guber_event_write(event, &data, 2);
}

/*
 * Creates a class 0x1AFC network event with the hero's position, the vector and his owned and
 * upgraded weapon masks, if either mask has anything to give; probably the weapon pack a dead
 * player leaves.
 */
void hero_drop_weapons_mp(struct MpHero *ratchet) {
    s32 event;
    u16 weapons;

    weapons = Dec16_00629290(ratchet->owned_items);
    if (mp_match_settings_ptr->options.spawn_with_weapons == 0) {
        weapons &= 0xFFFD;
    }
    weapons &= 0x33FF;
    if (weapons == 0 && Dec16_00629290(&ratchet->unk_1A41) == 0) {
        return;
    }
    event = 0;
    guber_type7_spawn_event(0x1AFC, &event, ratchet);
    {
        Vec3f position;
        Vec3f second_vector;
        Copy_00629290(&position, &ratchet->position);
        Copy_00629290(&second_vector, &ratchet->gravity_dir);
        guber_event_write(event, &position, 12);
        guber_event_write(event, &second_vector, 12);
    }
    Send16_00629290(event, weapons);
    {
        s32 event_copy = event;
        Send16_00629290(event_copy, Dec16_00629290(&ratchet->unk_1A41));
    }
}
/* localdecomp:end func_L39_00629290 */

/* localdecomp:start func_L39_00629550 */
typedef union KillCountDecodeBuf {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} KillCountDecodeBuf;


typedef struct Msg_00629550 {
    u8 pad0[2];
    s8 victim_player;
    s8 weapon;
} Msg_00629550;

extern u8 *mp_player_objects[8] __attribute__((section(".sdata")));
extern void mp_weapon_upgrade(void *, s32);

/* Reads a protected 16-bit value from the pool; the value is stored twice and copies that
   disagree are divided away. An unused handle reads as 0. */
static __inline__ s16 Dec16C_00629550(u8 *handle) {
    KillCountDecodeBuf buf;
    u32 key;
    u32 word;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 24; i += 3) {
        *out++ = hero_weapon_bits_decode_table[((rotation + i) & 7) * 209 + column];
    }
    key = buf.w[0] ^ (u32)handle;
    word = buf.w[1] ^ key;
    buf.w[0] = key;
    buf.w[1] = (word >> 16) / (((word ^ (word >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Reads a protected 16-bit value from the per-weapon kill-count pool. An unused handle reads as
   0. */
static __inline__ s16 Dec16D_00629550(u8 *handle) {
    KillCountDecodeBuf buf;
    u32 key;
    u32 word;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 24; i += 3) {
        *out++ = hero_weapon_kills_decode_table[column + ((rotation + i) & 7) * 129];
    }
    key = buf.w[0] ^ (u32)handle;
    word = buf.w[1] ^ key;
    buf.w[0] = key;
    buf.w[1] = (word >> 16) / (((word ^ (word >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Tests whether a protected 16-bit value of the kill-count pool equals v. */
static __inline__ s32 DecEq16D_00629550(u8 *handle, s32 value) {
    u8 *handle_copy = handle;
    return Dec16D_00629550(handle_copy) == value;
}

/* Gives a protected value's handle a new slot before a write: an unused handle (0) takes the
   next number from byte 0 of the pool, otherwise it swaps with the pool's spare slot. */
static __inline__ void PrepD_00629550(u8 *handle) {
    s32 old_slot;
    if (*handle == 0) {
        *handle = ++hero_weapon_kills_decode_table[0];
    } else {
        old_slot = *handle;
        *handle = hero_weapon_kills_spare_handle[0];
        hero_weapon_kills_spare_handle[0] = old_slot;
    }
}

/* Writes a protected 16-bit value in the kill-count pool. */
static __inline__ void Set16D_00629550(u8 *handle, s16 value) {
    u8 *hash_handle = handle;
    KillCountDecodeBuf buf;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *in;

    PrepD_00629550(handle);
    key = ((u32 *)hero_weapon_kills_decode_table)[((u32)hash_handle * mp_menu_frame_count) % 258];
    rotation = ((u32)handle - *handle) & 7;
    buf.h[2] = value;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_weapon_kills_decode_table[column + ((rotation + i) & 7) * 129] = *in++;
    }
}

/* Counts a kill toward upgrading the weapon named in the message: skips weapons already upgraded
   and victims on the hero's own team, and upgrades the weapon at the third kill. */
void hero_count_weapon_kill_mp(struct MpHero *ratchet, Msg_00629550 *message) {
    s32 weapon = message->weapon;
    s32 enemy_kill;
    s32 weapon_again;
    u8 *count_handle;
    s32 kills;
    u8 *count_handle_2;

    if (weapon == -1 || weapon == 10) {
        return;
    }
    if ((Dec16C_00629550(&ratchet->unk_1A41) >> weapon) & 1) {
        return;
    }
    enemy_kill = 1;
    if (message->victim_player >= 0 && ((struct HeroCountWeaponKillMpPlayerObjects *)mp_player_objects[message->victim_player])->unk_2548 == ratchet->team) {
        enemy_kill = 0;
    }
    if (!enemy_kill) {
        return;
    }
    weapon_again = message->weapon;
    if ((Dec16C_00629550(&ratchet->unk_1A41) >> weapon_again) & 1) {
        return;
    }
    count_handle = (u8 *)(message->weapon + (s32)ratchet);
    count_handle += 0x1A62;
    kills = Dec16D_00629550(count_handle);
    Set16D_00629550(count_handle, kills + 1);
    count_handle_2 = (u8 *)(message->weapon + (s32)ratchet);
    count_handle_2 += 0x1A62;
    if (DecEq16D_00629550(count_handle_2, 3)) {
        mp_weapon_upgrade(ratchet->owned_items, message->weapon);
    }
}
/* localdecomp:end func_L39_00629550 */

/* localdecomp:start func_L39_00629958 */
typedef union HeroStateDecodeBuf {
    u8 b[8];
    u32 w[2];
    f32 f[2];
} HeroStateDecodeBuf;


extern f32 vec_length(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);

/* Reads a protected 32-bit value: gathers its bytes from the pool column the handle selects and
   unmasks them with the handle's address. An unused handle reads as 0. */
static inline s32 Dec_00629958(u8 *handle) {
    HeroStateDecodeBuf buf;
    u32 key;
    s32 word;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = hero_value_decode_table[column + ((rotation + i) & 7) * 255];
    }
    key = buf.w[0] ^ (u32)handle;
    word = buf.w[1] ^ key;
    buf.w[0] = key;
    buf.w[1] = word;
    return word;
}

/* Tests whether a protected 32-bit value equals v. */
static inline s32 DecEq_00629958(u8 *handle, s32 value) {
    return Dec_00629958(handle) == value;
}

/*
 * When a slow, grounded hero stands close to the point he is touching, pushes him away from it
 * horizontally with a spring for a few ticks (the timer); probably to get him off a ledge edge.
 */
void hero_push_off_point_mp(struct MpHero *ratchet) {
    f32 distance;
    f32 min_distance;
    f32 away_angle;
    f32 overlap;

    if (ratchet->wall_hit != 0 && ratchet->ground_distance > 0.0f && ratchet->full_speed < 0.060000002f &&
        vec_length(&ratchet->velocity) < 0.060000002f && ratchet->stick_mag < 0.2f) {
        if (DecEq_00629958(ratchet->state_type, 0) || DecEq_00629958(ratchet->state_type, 2) || DecEq_00629958(ratchet->state_type, 4) ||
            DecEq_00629958(ratchet->state_type, 0xA) || DecEq_00629958(ratchet->state_type, 1)) {
            ratchet->timer_336 = 4;
        }
    }
    if (ratchet->timer_336 != 0) {
        distance = vec_distance_xy(&ratchet->position, &ratchet->wall_contact_point);
        min_distance = ratchet->radius * 0.9f;
        if (distance < min_distance) {
            away_angle = fast_atan2(ratchet->position.x - ratchet->wall_contact_point.x,
                                ratchet->position.y - ratchet->wall_contact_point.y);
            if (distance < ratchet->radius * 0.05f) {
                away_angle = ratchet->rotation.z;
            }
            overlap = distance - min_distance;
            game_spring(&overlap, &ratchet->wall_push_speed, 0.0f, 0.0432f, 0.43200004f, 0.056f);
            ratchet->push.x = fast_cos(away_angle) * ratchet->wall_push_speed;
            ratchet->push.y = fast_sin(away_angle) * ratchet->wall_push_speed;
            ratchet->push.z = 0.0f;
        }
    } else {
        *(s32 *)&ratchet->wall_push_speed = 0;
    }
}
/* localdecomp:end func_L39_00629958 */
