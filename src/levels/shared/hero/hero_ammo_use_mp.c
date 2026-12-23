#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00620E28 */
/* `hero_ammo_use_mp`: log. MATCH only with --as ps2as (`mp_menu_frame_count` and `mp_match_settings_ptr` are read by lui/lw macros, as in `hero_mobys_hide_mp`).
   Draft's gaps closed by: n as s32 passed to inline helpers Less/Sub taking s16 n (the (s16)n sll is shared, the sra repeated),
   Dec16C returning s16, Sub computing `s32 t = Dec16C(q) - n` before Set16C, g as a struct so &g->a1A52[w] adds w + g, and FindE
   written as `p = &D[i]; return &D[p->b21];` (the other arm `&D[i]`). Uses n units of the protected ammo count of weapon w. */
typedef union Buf_00620E28 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_00620E28;

typedef struct MpAmmoWeaponRow {
    u8 pad0[0x1E];
    s16 max_ammo;
    u8 pad20;
    s8 upgraded_index;
    u8 pad22[0x80 - 0x22];
} MpAmmoWeaponRow;

typedef struct MpAmmoGameOptions {
    u8 pad0[0x19B];
    s8 b19B;
} MpAmmoGameOptions;

typedef struct MpAmmoHero {
    u8 pad0[0x478];
    s32 item_in_hand;
    u8 pad47C[0x1A14 - 0x47C];
    u8 is_local;
    u8 pad1A15[0x1A52 - 0x1A15];
    u8 ammo_slots[1];
} MpAmmoHero;

extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_weapon_bits_spare_handle[];
extern u32 mp_menu_frame_count;
extern MpAmmoWeaponRow mp_weapon_table[];
extern MpAmmoGameOptions *mp_match_settings_ptr;
extern s32 hero_weapon_upgraded_mp(u8 *, s32);

/* Gives the slot byte at `slot` a new table slot before a write: the next unused one when it has
   none, else the spare one, which the old slot replaces. */
static __inline__ void PrepC_00620E28(u8 *slot) {
    s32 old_slot;
    if (*slot == 0) {
        *slot = ++hero_weapon_bits_decode_table[0];
    } else {
        old_slot = *slot;
        *slot = hero_weapon_bits_spare_handle[0];
        hero_weapon_bits_spare_handle[0] = old_slot;
    }
}

/* Reads a protected 16-bit value: the byte at `slot` picks a slot in the scattered table
   `hero_weapon_bits_decode_table`, whose bytes are gathered and unscrambled with a key made from the byte's
   address. A slot of 0 reads as 0. */
static __inline__ s16 Dec16C_00620E28(u8 *slot) {
    Buf_00620E28 raw;
    u32 a;
    u32 b;
    s32 index;
    s32 phase;
    s32 column;
    s32 i;
    u8 *dst;

    if (*slot == 0) {
        return 0;
    }
    index = *slot;
    phase = ((u32)slot - index) & 7;
    column = index + 1;
    dst = raw.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = hero_weapon_bits_decode_table[((phase + i) & 7) * 209 + column];
    }
    a = raw.w[0] ^ (u32)slot;
    b = raw.w[1] ^ a;
    raw.w[0] = a;
    raw.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return raw.h[2];
}

/* Writes a protected 16-bit value: moves `slot` to a fresh table slot, scrambles the value with
   a key from a lookup on the address and scatters the bytes into the table. */
static __inline__ void Set16C_00620E28(u8 *slot, s16 value) {
    u8 *address = slot;
    Buf_00620E28 raw;
    u32 key;
    s32 phase;
    s32 column;
    s32 i;
    u8 *src;

    PrepC_00620E28(slot);
    key = ((u32 *)hero_weapon_bits_decode_table)[((u32)address * mp_menu_frame_count) % 418];
    phase = ((u32)slot - *slot) & 7;
    raw.h[2] = value;
    raw.w[0] = (u32)slot ^ key;
    raw.w[1] = ((raw.w[1] & 0xFFFF) | (raw.w[1] << 16)) ^ key;
    column = *slot + 1;
    src = raw.b;
    for (i = 0; i < 24; i += 3) {
        hero_weapon_bits_decode_table[((phase + i) & 7) * 209 + column] = *src++;
    }
}

/* Returns the weapon table row of an item, taking the upgraded row when the hero owns the
   upgrade. */
static __inline__ MpAmmoWeaponRow *FindE_00620E28(u8 *ratchet, s32 item) {
    MpAmmoWeaponRow *row;
    if (hero_weapon_upgraded_mp(ratchet, item)) {
        row = &mp_weapon_table[item];
        return &mp_weapon_table[row->upgraded_index];
    }
    return &mp_weapon_table[item];
}

/* Returns whether the protected value at `slot` is below `amount`. */
static __inline__ s32 Less_00620E28(u8 *slot, s16 amount) {
    return Dec16C_00620E28(slot) < amount;
}

/* Subtracts `amount` from the protected value at `slot`. */
static __inline__ void Sub_00620E28(u8 *slot, s16 amount) {
    s32 result = Dec16C_00620E28(slot) - amount;
    Set16C_00620E28(slot, result);
}

/* Spends `amount` ammo of an item (-1 means the held item) on a local hero. Returns 0 when there
   is not enough, else 1; items without ammo and other consoles' heroes always return 1. Under
   the option at +0x19B an emptied item is refilled. */
s32 hero_ammo_use_mp(MpAmmoHero *ratchet, s32 item, s32 amount) {
    if (ratchet->is_local != 0) {
        if (item == -1) {
            item = ratchet->item_in_hand;
        }
        if (FindE_00620E28((u8 *)ratchet, item)->max_ammo != 0) {
            if (Less_00620E28(&ratchet->ammo_slots[item], amount)) {
                return 0;
            }
            Sub_00620E28(&ratchet->ammo_slots[item], amount);
            if (mp_match_settings_ptr->b19B != 0 && Dec16C_00620E28(&ratchet->ammo_slots[item]) <= 0) {
                Set16C_00620E28(&ratchet->ammo_slots[item], FindE_00620E28((u8 *)ratchet, item)->max_ammo);
            }
        }
    }
    return 1;
}
/* localdecomp:end func_L39_00620E28 */
