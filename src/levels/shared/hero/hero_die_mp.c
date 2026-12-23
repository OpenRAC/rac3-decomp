#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_die_mp.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 b0;
    u8 b1;
    u8 b2;
} S_00627EF8;

/* declared by functions of L39_00622990.c, which this file was cut from */
extern u8 hero_value_decode_table[];
extern void hero_collision_size_update_mp(void *);
extern void hero_ground_probe_mp(u8 *);

/* declared by functions of L39_00623FB8.c, which this file was cut from */
extern u8 hero_value_decode_table[];

/* localdecomp:start func_L39_00627EF8 */
extern void dme_send_app_short(s32, s32, s32, s32, s32, void *);
extern u8 mp_network_state[];

/* Sends a 16-byte network message holding the vector v, the hero's player index and two bytes of
   the record at +0x2558; with flag, bit 0x40 of the last byte is set. Nothing is sent while the
   network state's +0x170 word is set. */
void hero_push_send_mp(u8 *ratchet, f32 *push, s32 set_bit_40) {
    S_00627EF8 message;
    u8 *record;
    u8 *network;

    message.b1 = ratchet[0x2544];
    record = *(u8 **)(ratchet + 0x2558);
    message.b0 = record[0xC34];
    message.b2 = record[0xC31];
    if (set_bit_40 != 0) {
        message.b2 |= 0x40;
    }
    network = mp_network_state;
    message.x = push[0];
    message.y = push[1];
    message.z = push[2];
    if (*(s32 *)(network + 0x170) == 0) {
        s32 net_id = *(s32 *)(network + 4);
        u8 client_index = network[0x7D4];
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
void hero_push_receive_mp(u8 *ratchet, HeroPushMessage *message) {
    if (ratchet[6676] != 0) {
        return;
    }
    if (ratchet[9468] == 0) {
        ratchet[9468] = 1;
        copy_memory_aligned(ratchet + 9452, message, 16);
    } else {
        ratchet[9466] |= message->flags;
        *(f32 *)(ratchet + 9452) += message->x;
        *(f32 *)(ratchet + 9456) += message->y;
        *(f32 *)(ratchet + 9460) += message->z;
    }
    if ((*(s8 *)(ratchet + 9465) & 0xF0) == 0) {
        moby_hit_flash_start_front(*(s32 *)(ratchet + 9508), ratchet + 9476);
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

typedef struct HeroDeathMessage {
    s8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 pad5[3];
    s32 w8;
} HeroDeathMessage;

typedef struct VT_00628038 {
    u8 pad0[0x1C];
    s32 (*f1C)(void *, s32);
    u8 pad20[0x34 - 0x20];
    s32 (*f34)(void *, s32, s32, s32, s32);
} VT_00628038;

typedef struct Sub_00628038 {
    u8 pad0[0xAA];
    s16 hAA;
} Sub_00628038;

typedef struct Obj_00628038 {
    u8 pad0[3];
    u8 b3;
    u8 pad4[0x14 - 4];
    VT_00628038 *vt;
    u8 pad18[0x1C - 0x18];
    Sub_00628038 *p1C;
    u8 pad20[0x2544 - 0x20];
    u8 b2544;
} Obj_00628038;

typedef struct Net_00628038 {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x170 - 8];
    s32 w170;
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;
} Net_00628038;

extern s32 mp_app_channel_4;
extern Obj_00628038 *guber_find(s32);
extern s32 kill_source_code_from_class(s32);
extern s32 rand_below_mp(s32);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern void mp_kill_record(void *);
extern s32 mp_node_team_value(void *);

/* Kills the hero: does nothing if he is already in state 0x90, otherwise (on his own console)
   tells the other machines who killed him and how, starts the respawn timer and enters state
   0x90. keep_weapons is stored at +0x2501 and stops the respawn from leaving his weapons behind. */
void hero_die_mp(u8 *ratchet, s32 keep_weapons) {
    s32 already_dead;

    if (DecEq_00628038(ratchet + 0x19E4, 0x90)) {
        return;
    }
    if (keep_weapons != 0) {
        ratchet[0x2501] = 1;
    } else {
        ratchet[0x2501] = 0;
    }
    already_dead = DecEq_00628038(ratchet + 0x19E8, 0x14);
    if (ratchet[0x1A14] != 0) {
        if (!already_dead) {
            HeroDeathMessage message;
            Obj_00628038 *killer;

            killer = guber_find(*(s32 *)(ratchet + 0x24CC));
            if (killer != 0 && (killer->b3 & 0xF) == 0 && killer->vt->f1C(killer, *(s32 *)(ratchet + 0x2548)) == 0) {
                message.b0 = killer->b2544;
            } else if (killer != 0 && (killer->b3 & 0xF) == 2 && killer->p1C != 0) {
                message.b0 = kill_source_code_from_class(killer->p1C->hAA);
            } else {
                message.b0 = -1;
            }
            message.b2 = ratchet[0x2544];
            message.b1 = Dec_00628038(ratchet + 0x19E4);
            message.b3 = ratchet[0x24D0];
            message.w8 = *(s32 *)(ratchet + 0x24CC);
            message.b4 = rand_below_mp(0x10);
            if (((Net_00628038 *)mp_network_state)->w170 == 0) {
                dme_send_app(((Net_00628038 *)mp_network_state)->b7D4 | 0x40, ((Net_00628038 *)mp_network_state)->w4, -1, mp_app_channel_4, 0xC, &message);
            }
            mp_kill_record(&message);
        }
    }
    Set16_00628038(ratchet + 0x31C, mp_node_team_value(ratchet));
    *(s32 *)(ratchet + 0x610) = 0;
    ratchet[0x1A13] = 0;
    (*(VT_00628038 **)(ratchet + 0x14))->f34(ratchet, 0x90, 0, 1, 1);
}
/* localdecomp:end func_L39_00628038 */

/* localdecomp:start func_L39_00628428 */
typedef union HeroHealthDecodeBuf {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} HeroHealthDecodeBuf;

extern u8 hero_value_decode_table[];
extern u8 hero_value_spare_handle[];
extern u32 mp_menu_frame_count;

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

typedef struct Mp_00628428 {
    u8 pad0[0x19A];
    s8 b19A;
    u8 pad19B;
    s8 b19C;
} Mp_00628428;

typedef struct Obj_00628428 {
    u8 pad0[0x34];
    u16 h34;
} Obj_00628428;

typedef struct MpPlayerHealthSync {
    u8 pad0[0x44];
    f32 f44;
} MpPlayerHealthSync;

typedef struct Lnk_00628428 {
    u8 pad0[4];
    MpPlayerHealthSync *p4;
} Lnk_00628428;

typedef struct Ret_00628428 {
    u8 pad0[0xE];
    u8 bE;
} Ret_00628428;

extern Mp_00628428 *mp_match_settings_ptr;
extern void hero_drop_weapons_mp();
extern void hero_clear_weapons_mp(void *);
extern void hero_give_random_weapons_mp(void *, s32);
extern s32 first_allowed_weapon_mp(void *);
extern void mp_weapon_give(void *, s32, s32);
extern void mp_weapon_request_if_owned(void *, s32);
extern void hero_reset_collision_mp(u8 *);
extern Ret_00628428 *moby_damage_record(void *);
extern void mp_spawn_point_choose(void *, void *, void *, s32);
extern void hero_place_mp(void *, void *, void *, s32, s32, s32, s32);
extern void hero_teleport_particles_mp(void *, void *);
extern void hero_play_sound_mp(void *, s32, s32);

/* Respawns the hero: drops what he carried, empties his inventory, gives him new starting
   weapons, sets health to 15 and, on his own console, puts him at a spawn point. */
void hero_respawn_mp(u8 *ratchet) {
    u8 spawn_pos[16];
    u8 spawn_rot[16];
    s32 weapon;
    Ret_00628428 *damage_record;

    if (ratchet[0x1A14] != 0 && ratchet[0x2501] == 0) {
        hero_drop_weapons_mp();
    }
    *(s8 *)(ratchet + 0x2502) = -1;
    hero_clear_weapons_mp(ratchet);
    if (mp_match_settings_ptr->b19C != 0) {
        hero_give_random_weapons_mp(ratchet, 3);
    } else {
        weapon = first_allowed_weapon_mp(ratchet);
        mp_weapon_give(ratchet + 0x1A40, weapon, 1);
        mp_weapon_request_if_owned(ratchet + 0x1A40, weapon);
    }
    if (mp_match_settings_ptr->b19A != 0) {
        mp_weapon_give(ratchet + 0x1A40, 0xF, 0);
    }
    ratchet[0x1A0A] = 0;
    (*(Obj_00628428 **)(ratchet + 0x2524))->h34 &= 0x7FFF;
    ratchet[0x1A15] = 0;
    hero_reset_collision_mp(ratchet);
    *(s32 *)(ratchet + 0x2458) = 0;
    SetF_00628428(ratchet + 0x2476, 15.0f);
    if (*(Lnk_00628428 **)(ratchet + 0x2558) != 0 && (*(Lnk_00628428 **)(ratchet + 0x2558))->p4 != 0 &&
        (ratchet[0x1A14] != 0 || (*(Lnk_00628428 **)(ratchet + 0x2558))->p4->f44 == 0.0f)) {
        (*(Lnk_00628428 **)(ratchet + 0x2558))->p4->f44 = DecF_00628428(ratchet + 0x2476);
    }
    damage_record = moby_damage_record(*(void **)(ratchet + 0x2524));
    if (damage_record != 0) {
        damage_record->bE = 1;
    }
    if (ratchet[0x1A14] != 0) {
        mp_spawn_point_choose(ratchet, spawn_pos, spawn_rot, 0);
        hero_place_mp(ratchet, spawn_pos, spawn_rot, 0, 1, 1, 1);
        hero_teleport_particles_mp(ratchet, spawn_pos);
        *(s32 *)(ratchet + 0xF0) = 0;
        *(s32 *)(ratchet + 0xF4) = 0;
        *(s16 *)(ratchet + 0x2488) = 1;
        *(f32 *)(ratchet + 0xF8) = 2.0f;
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
extern u32 mp_menu_frame_count;
extern void hero_remove_items_mp(void *);
extern void mp_weapon_give(void *, s32, s32);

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
    s32 f478;
    u8 pad47C[0x18D0 - 0x47C];
    s32 f18D0[6];
    u8 pad18E8[0x1A13 - 0x18E8];
    u8 b1A13;
    u8 pad1A14[0x1A19 - 0x1A14];
    u8 a1A19[6];
    u8 a1A1F[6];
    u8 a1A25[6];
    u8 a1A2B[6];
    u8 pad1A31;
    u8 a1A32[8];
    u8 pad1A3A[0x1A40 - 0x1A3A];
    u8 b1A40;
    u8 b1A41;
    u8 pad1A42[0x1A52 - 0x1A42];
    u8 a1A52[16];
    u8 a1A62[16];
    u8 a1A72[8];
} MpHeroInventory;

/* Empties the hero's inventory: zeroes the owned and upgraded weapon masks, the per-weapon ammo
   and kill counts and the other protected slots, then gives items 0xB and 0xE. */
void hero_clear_weapons_mp(void *hero_arg) {
    MpHeroInventory *ratchet = hero_arg;
    s32 i;
    s32 j;
    s32 k;

    Set16C_00628760(&ratchet->b1A40, 0);
    Set16C_00628760(&ratchet->b1A41, 0);
    hero_remove_items_mp(ratchet);
    for (i = 0; i < 6; i++) {
        *(s32 *)((u8 *)ratchet + i * 0x50 + 0x478) = 0;
        ratchet->f18D0[i] = 0;
        ClrA_00628760(&ratchet->a1A1F[i]);
        ClrA_00628760(&ratchet->a1A25[i]);
        ClrA_00628760(&ratchet->a1A2B[i]);
        ClrA_00628760(&ratchet->a1A19[i]);
    }
    for (j = 0; j < 8; j++) {
        SetBC_00628760(&ratchet->a1A32[j], 0);
        SetBB_00628760(&ratchet->a1A72[j], 0);
    }
    for (k = 0; k < 16; k++) {
        Set16C_00628760(&ratchet->a1A52[k], 0);
        Set16D_00628760(&ratchet->a1A62[k], 0);
    }
    ratchet->b1A13 = 0;
    mp_weapon_give(&ratchet->b1A40, 0xB, 0);
    mp_weapon_give(&ratchet->b1A40, 0xE, 0);
}
/* localdecomp:end func_L39_00628760 */

/* localdecomp:start func_L39_00629098 */
typedef union Buf_00629098 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} Buf_00629098;

extern u8 hero_value_decode_table[];
extern u8 hero_value_spare_handle[];
extern u32 mp_menu_frame_count;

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

/* Removes the moby held at +0x13F4, clears the timer at +0x313 and restores the hero's standard
   collision heights (0.8 and 0.7) and radius (0.45). */
void hero_reset_collision_mp(u8 *ratchet) {
    if (*(s32 *)(ratchet + 0x13F4) != 0) {
        moby_remove(*(s32 *)(ratchet + 0x13F4));
        *(s32 *)(ratchet + 0x13F4) = 0;
    }
    if (Dec16_00629098(ratchet + 0x313) != 0) {
        Set16_00629098(ratchet + 0x313, 0);
    }
    *(f32 *)(ratchet + 0x1E0) = 0.8f;
    *(f32 *)(ratchet + 0x1E4) = 0.7f;
    *(f32 *)(ratchet + 0x1F4) = 0.45f;
    *(f32 *)(ratchet + 0x1E8) = *(f32 *)(ratchet + 0x1E0);
    *(f32 *)(ratchet + 0x1EC) = *(f32 *)(ratchet + 0x1E4);
}
/* localdecomp:end func_L39_00629098 */

/* localdecomp:start func_L39_00629290 */
typedef union Buf_00629290 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[4];
} Buf_00629290;

typedef struct V3_00629290 {
    f32 x, y, z;
} V3_00629290;

extern struct Mp_00628428 *mp_match_settings_ptr;
extern u8 hero_weapon_bits_decode_table[];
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
static __inline__ void Copy_00629290(V3_00629290 *dst, V3_00629290 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* Appends a 16-bit value to a network event's data. */
static __inline__ void Send16_00629290(s32 event, u16 value) {
    u16 data = value;
    guber_event_write(event, &data, 2);
}

/* Creates a class 0x1AFC network event with the hero's position, the vector at +0x250 and his
   owned and upgraded weapon masks, if either mask has anything to give; probably the weapon pack
   a dead player leaves. */
void hero_drop_weapons_mp(u8 *ratchet) {
    s32 event;
    u16 weapons;

    weapons = Dec16_00629290(ratchet + 0x1A40);
    if (((s8 *)mp_match_settings_ptr)[0x19C] == 0) {
        weapons &= 0xFFFD;
    }
    weapons &= 0x33FF;
    if (weapons == 0 && Dec16_00629290(ratchet + 0x1A41) == 0) {
        return;
    }
    event = 0;
    guber_type7_spawn_event(0x1AFC, &event, ratchet);
    {
        V3_00629290 position;
        V3_00629290 second_vector;
        Copy_00629290(&position, (V3_00629290 *)(ratchet + 0xA0));
        Copy_00629290(&second_vector, (V3_00629290 *)(ratchet + 0x250));
        guber_event_write(event, &position, 12);
        guber_event_write(event, &second_vector, 12);
    }
    Send16_00629290(event, weapons);
    {
        s32 event_copy = event;
        Send16_00629290(event_copy, Dec16_00629290(ratchet + 0x1A41));
    }
}
/* localdecomp:end func_L39_00629290 */

/* localdecomp:start func_L39_00629550 */
typedef union KillCountDecodeBuf {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} KillCountDecodeBuf;

typedef struct Rec_00629550 {
    u8 b0;
    u8 b1;
    u8 pad2[0x10];
    u8 a12[0x10];
    u8 a22[0x10];
} Rec_00629550;

typedef struct Msg_00629550 {
    u8 pad0[2];
    s8 victim_player;
    s8 weapon;
} Msg_00629550;

extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_weapon_bits_spare_handle[];
extern u8 hero_weapon_kills_decode_table[];
extern u8 hero_weapon_kills_spare_handle[];
extern u32 mp_menu_frame_count;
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
void hero_count_weapon_kill_mp(u8 *ratchet, Msg_00629550 *message) {
    s32 weapon = message->weapon;
    s32 enemy_kill;
    s32 weapon_again;
    u8 *count_handle;
    s32 kills;
    u8 *count_handle_2;

    if (weapon == -1 || weapon == 10) {
        return;
    }
    if ((Dec16C_00629550(ratchet + 0x1A41) >> weapon) & 1) {
        return;
    }
    enemy_kill = 1;
    if (message->victim_player >= 0 && *(s32 *)(mp_player_objects[message->victim_player] + 0x2548) == *(s32 *)(ratchet + 0x2548)) {
        enemy_kill = 0;
    }
    if (!enemy_kill) {
        return;
    }
    weapon_again = message->weapon;
    if ((Dec16C_00629550(ratchet + 0x1A41) >> weapon_again) & 1) {
        return;
    }
    count_handle = (u8 *)(message->weapon + (s32)ratchet);
    count_handle += 0x1A62;
    kills = Dec16D_00629550(count_handle);
    Set16D_00629550(count_handle, kills + 1);
    count_handle_2 = (u8 *)(message->weapon + (s32)ratchet);
    count_handle_2 += 0x1A62;
    if (DecEq16D_00629550(count_handle_2, 3)) {
        mp_weapon_upgrade(ratchet + 0x1A40, message->weapon);
    }
}
/* localdecomp:end func_L39_00629550 */

/* localdecomp:start func_L39_00629958 */
typedef union HeroStateDecodeBuf {
    u8 b[8];
    u32 w[2];
    f32 f[2];
} HeroStateDecodeBuf;

extern u8 hero_value_decode_table[];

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

/* When a slow, grounded hero stands close to the point he is touching, pushes him away from it
   horizontally with a spring for a few ticks (the timer at +0x336); probably to get him off a
   ledge edge. */
void hero_push_off_point_mp(u8 *ratchet) {
    f32 distance;
    f32 min_distance;
    f32 away_angle;
    f32 overlap;

    if (ratchet[0x216] != 0 && *(f32 *)(ratchet + 0x2AC) > 0.0f && *(f32 *)(ratchet + 0x1A0) < 0.060000002f &&
        vec_length(ratchet + 0x120) < 0.060000002f && *(f32 *)(ratchet + 0x2468) < 0.2f) {
        if (DecEq_00629958(ratchet + 0x19E6, 0) || DecEq_00629958(ratchet + 0x19E6, 2) || DecEq_00629958(ratchet + 0x19E6, 4) ||
            DecEq_00629958(ratchet + 0x19E6, 0xA) || DecEq_00629958(ratchet + 0x19E6, 1)) {
            *(s16 *)(ratchet + 0x336) = 4;
        }
    }
    if (*(s16 *)(ratchet + 0x336) != 0) {
        distance = vec_distance_xy(ratchet + 0xA0, ratchet + 0x1D0);
        min_distance = *(f32 *)(ratchet + 0x1F4) * 0.9f;
        if (distance < min_distance) {
            away_angle = fast_atan2(*(f32 *)(ratchet + 0xA0) - *(f32 *)(ratchet + 0x1D0),
                                *(f32 *)(ratchet + 0xA4) - *(f32 *)(ratchet + 0x1D4));
            if (distance < *(f32 *)(ratchet + 0x1F4) * 0.05f) {
                away_angle = *(f32 *)(ratchet + 0xB8);
            }
            overlap = distance - min_distance;
            game_spring(&overlap, (f32 *)(ratchet + 0x204), 0.0f, 0.0432f, 0.43200004f, 0.056f);
            *(f32 *)(ratchet + 0x130) = fast_cos(away_angle) * *(f32 *)(ratchet + 0x204);
            *(f32 *)(ratchet + 0x134) = fast_sin(away_angle) * *(f32 *)(ratchet + 0x204);
            *(f32 *)(ratchet + 0x138) = 0.0f;
        }
    } else {
        *(s32 *)(ratchet + 0x204) = 0;
    }
}
/* localdecomp:end func_L39_00629958 */
