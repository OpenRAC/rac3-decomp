#include "common.h"

/* localdecomp:start func_L39_00620E28 */
/* func_L39_00620E28: log. MATCH only with --as ps2as (D_L39_0024B9C8 and D_L39_00241640 are read by lui/lw macros, as in func_L39_00621388).
   Draft's gaps closed by: n as s32 passed to inline helpers Less/Sub taking s16 n (the (s16)n sll is shared, the sra repeated),
   Dec16C returning s16, Sub computing `s32 t = Dec16C(q) - n` before Set16C, g as a struct so &g->a1A52[w] adds w + g, and FindE
   written as `p = &D[i]; return &D[p->b21];` (the other arm `&D[i]`). Uses n units of the protected ammo count of weapon w. */
typedef union Buf_00620E28 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_00620E28;

typedef struct Ent_00620E28 {
    u8 pad0[0x1E];
    s16 max_ammo;
    u8 pad20;
    s8 upgraded_index;
    u8 pad22[0x80 - 0x22];
} Ent_00620E28;

typedef struct Mp_00620E28 {
    u8 pad0[0x19B];
    s8 b19B;
} Mp_00620E28;

typedef struct S_00620E28 {
    u8 pad0[0x478];
    s32 held_item;
    u8 pad47C[0x1A14 - 0x47C];
    u8 is_local;
    u8 pad1A15[0x1A52 - 0x1A15];
    u8 ammo_slots[1];
} S_00620E28;

extern u8 D_L39_00483A00[];
extern u8 D_L39_00483A01[];
extern u32 D_L39_0024B9C8;
extern Ent_00620E28 D_L39_0049C890[];
extern Mp_00620E28 *D_L39_00241640;
extern s32 func_L39_00648AE0(u8 *, s32);

/* Gives the slot byte at `slot` a new table slot before a write: the next unused one when it has
   none, else the spare one, which the old slot replaces. */
static __inline__ void PrepC_00620E28(u8 *slot) {
    s32 old_slot;
    if (*slot == 0) {
        *slot = ++D_L39_00483A00[0];
    } else {
        old_slot = *slot;
        *slot = D_L39_00483A01[0];
        D_L39_00483A01[0] = old_slot;
    }
}

/* Reads a protected 16-bit value: the byte at `slot` picks a slot in the scattered table
   D_L39_00483A00, whose bytes are gathered and unscrambled with a key made from the byte's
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
        *dst++ = D_L39_00483A00[((phase + i) & 7) * 209 + column];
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
    key = ((u32 *)D_L39_00483A00)[((u32)address * D_L39_0024B9C8) % 418];
    phase = ((u32)slot - *slot) & 7;
    raw.h[2] = value;
    raw.w[0] = (u32)slot ^ key;
    raw.w[1] = ((raw.w[1] & 0xFFFF) | (raw.w[1] << 16)) ^ key;
    column = *slot + 1;
    src = raw.b;
    for (i = 0; i < 24; i += 3) {
        D_L39_00483A00[((phase + i) & 7) * 209 + column] = *src++;
    }
}

/* Returns the weapon table row of an item, taking the upgraded row when the hero owns the
   upgrade. */
static __inline__ Ent_00620E28 *FindE_00620E28(u8 *hero, s32 item) {
    Ent_00620E28 *row;
    if (func_L39_00648AE0(hero, item)) {
        row = &D_L39_0049C890[item];
        return &D_L39_0049C890[row->upgraded_index];
    }
    return &D_L39_0049C890[item];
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
s32 func_L39_00620E28(S_00620E28 *hero, s32 item, s32 amount) {
    if (hero->is_local != 0) {
        if (item == -1) {
            item = hero->held_item;
        }
        if (FindE_00620E28((u8 *)hero, item)->max_ammo != 0) {
            if (Less_00620E28(&hero->ammo_slots[item], amount)) {
                return 0;
            }
            Sub_00620E28(&hero->ammo_slots[item], amount);
            if (D_L39_00241640->b19B != 0 && Dec16C_00620E28(&hero->ammo_slots[item]) <= 0) {
                Set16C_00620E28(&hero->ammo_slots[item], FindE_00620E28((u8 *)hero, item)->max_ammo);
            }
        }
    }
    return 1;
}
/* localdecomp:end func_L39_00620E28 */
