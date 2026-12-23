#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_fire_anim_start_mp.h"

/* declared by functions of L39_00621600.c, which this file was cut from */
extern u8 hero_value_decode_table[];

/* localdecomp:start func_L39_00621D30 */
/* Clears the two words at +0x1094 and the four pairs at +0x10B4 (16 bytes apart) of the hero. */
void func_L39_00621D30(void *ratchet) {
    s32 remaining;
    void *entry;

    *(s32 *)((u8 *)ratchet + 0x1094) = 0;
    remaining = 3;
    *(s32 *)((u8 *)ratchet + 0x1098) = 0;
    entry = ratchet;
    do {
        *(s32 *)((u8 *)entry + 0x10B4) = 0;
        remaining -= 1;
        *(s32 *)((u8 *)entry + 0x10B8) = 0;
        entry += 0x10;
    } while (remaining >= 0);
}
/* localdecomp:end func_L39_00621D30 */

/* localdecomp:start func_L39_00621D60 */
typedef struct {
    u8 pad0[0xB];
    s8 bB;
    s16 h0C;
    s16 h0E;
    s16 h10;
    u8 pad12[0x20 - 0x12];
    u8 b20;
    s8 b21;
    u8 pad22[0x80 - 0x22];
} HeroFireWeaponRow;

typedef struct {
    u8 pad0[8];
    f32 f8;
} HeroFireLayer;

typedef struct {
    u8 pad0[0x474];
    s32 f474;
    s32 f478;
    u8 pad47C[0x748 - 0x47C];
    HeroFireLayer *f748[2];
    s32 f750;
    s32 f754;
    u8 pad758[0x10A0 - 0x758];
    s32 f10A0;
    u8 pad10A4[0x19E6 - 0x10A4];
    u8 b19E6;
    u8 pad19E7[0x1A05 - 0x19E7];
    u8 b1A05;
    u8 pad1A06;
    u8 b1A07;
    u8 b1A08;
    u8 pad1A09[0x1A17 - 0x1A09];
    u8 b1A17;
    u8 pad1A18[0x2448 - 0x1A18];
    s32 f2448;
    s32 f244C;
    u8 pad2450[0x24FD - 0x2450];
    u8 b24FD;
    u8 pad24FE[0x2524 - 0x24FE];
    s32 f2524;
    u8 pad2528[0x2580 - 0x2528];
    u8 b2580[1];
} HeroFireStartState;

typedef union {
    u32 w[2];
    u8 b[8];
} B_00621D60;

extern HeroFireWeaponRow mp_weapon_table_00621D60[];
extern u8 hero_value_decode_table[];
extern s32 hero_anim_layer_points[] __attribute__((section(".sdata")));

extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void func_L39_00621D30(void *);
extern s32 rand_int_mp(s32, s32);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern void moby_anim_layer_free(s32, void *);
extern HeroFireLayer *moby_anim_layer_add_mp(s32, s32, void *, s32);
extern void moby_anim_layer_set(s32, void *, s32, s32, s32, s32);

/* the weapon table entry of idx (its upgraded row when `hero_weapon_upgraded_mp` says so) */
static __inline__ HeroFireWeaponRow *ent_00621D60(HeroFireStartState *ratchet, s32 item) {
    if (hero_weapon_upgraded_mp((u8 *)ratchet, item)) {
        return &mp_weapon_table_00621D60[((HeroFireWeaponRow *)((u8 *)mp_weapon_table_00621D60 + (item << 7)))->b21];
    }
    return (HeroFireWeaponRow *)((u8 *)mp_weapon_table_00621D60 + (item << 7));
}

/* Reads a protected 32-bit value: the byte at `slot` picks a slot in the scattered table
   `hero_value_decode_table`, whose bytes are gathered and unscrambled with a key made from the byte's
   address. A slot of 0 reads as 0. */
static __inline__ u32 Dec_00621D60(u8 *slot) {
    B_00621D60 raw;
    u8 *dst;
    s32 value;
    long t;
    s32 i;

    t = *slot;
    if (t == 0) {
        value = 0;
    } else {
        s32 column;
        s32 phase;
        s32 index = *slot;
        column = index + 1;
        phase = ((s32)slot - index) & 7;
        dst = raw.b;
        for (i = 0; i < 40; i += 5) {
            *dst++ = hero_value_decode_table[column + ((phase + i) & 7) * 255];
        }
        raw.w[0] ^= (u32)slot;
        raw.w[1] ^= raw.w[0];
        value = raw.w[1];
    }
    return value;
}

/* Reads a protected 32-bit value: the byte at `slot` picks a slot in the scattered table
   `hero_value_decode_table`, whose bytes are gathered and unscrambled with a key made from the byte's
   address. A slot of 0 reads as 0. */
static __inline__ u32 DecB_00621D60(u8 *slot) {
    B_00621D60 raw;
    u32 value;

    if (*slot == 0) {
        value = 0;
    } else {
        s32 index = *slot;
        s32 column = index + 1;
        s32 phase = ((s32)slot - index) & 7;
        u8 *dst = raw.b;
        s32 i;
        for (i = 0; i < 40; i += 5) {
            *dst++ = hero_value_decode_table[column + ((phase + i) & 7) * 255];
        }
        raw.w[0] ^= (u32)slot;
        raw.w[1] ^= raw.w[0];
        value = raw.w[1];
    }
    return value;
}

/* Reads a protected byte: the byte at `slot` picks a slot in the scattered table `hero_value_decode_table`,
   whose bytes are gathered and unscrambled with a key made from the byte's address. A slot of 0
   reads as 0. */
static __inline__ u32 DecC_00621D60(u8 *slot) {
    B_00621D60 raw;
    u32 value;

    if (*slot == 0) {
        value = 0;
    } else {
        u32 aa;
        u32 bb;
        s32 index = *slot;
        s32 column = index + 1;
        s32 phase = ((u32)slot - index) & 7;
        u8 *dst = raw.b;
        s32 i;
        for (i = 0; i < 24; i += 3) {
            *dst++ = hero_value_decode_table[column + ((phase + i) & 7) * 255];
        }
        aa = raw.w[0] ^ (u32)slot;
        bb = raw.w[1] ^ aa;
        raw.w[0] = aa;
        raw.w[1] = (bb >> 16) / (((bb ^ (bb >> 16)) << 16) + 1);
        value = raw.b[4];
    }
    return value;
}

/* Starts the firing animation of an item (-1 means the held one) from its weapon table row: on
   the whole body when the hero is standing freely, otherwise layered on the upper body, on a
   second layer too for one item kind. */
void hero_fire_anim_start_mp(void *self, s32 item) {
    HeroFireStartState *ratchet = self;
    s32 start_frame;
    s32 state2;
    s32 state;
    s32 blend;
    s32 layer_blend;
    s32 body_sequence;
    s32 layer_sequence;
    s32 i;

    if (item == -1) {
        s32 r;
        if (ratchet->f474 == 2) {
            r = ratchet->f478;
        } else {
            r = -1;
        }
        item = r;
    }
    if (item == -1 || item == 0) {
        return;
    }
    ratchet->f244C = item;
    body_sequence = ent_00621D60(ratchet, item)->h0C;
    layer_sequence = ent_00621D60(ratchet, item)->h0E;
    state2 = Dec_00621D60((u8 *)ratchet + 0x19E6);
    if ((state2 ^ 0xC) == 0 || ratchet->b24FD != 0) {
        layer_sequence = ent_00621D60(ratchet, item)->h10;
    }
    ratchet->b1A05 = ent_00621D60(ratchet, item)->b20;
    ratchet->b1A07 = 1;
    start_frame = 0;
    blend = -1;
    if (ent_00621D60(ratchet, item)->bB == 0) {
        blend = 7;
        start_frame = 7;
    } else if (body_sequence == 0x2E || item == 2) {
        blend = 2;
    } else if (item == 1) {
        blend = 4;
    }
    layer_blend = blend;
    if (blend < 0) {
        layer_blend = 9;
    }
    func_L39_00621D30(ratchet);
    ratchet->f10A0 = rand_int_mp(0x4B, 0x64);
    state = DecB_00621D60((u8 *)ratchet + 0x19E6);
    if (state == 0 && ratchet->b1A08 == 0 && ratchet->b24FD == 0) {
        ratchet->f2448 = body_sequence;
        hero_anim_set_mp(ratchet, body_sequence, start_frame, 0, (f32)blend);
        ratchet->f754 = 1;
        return;
    }
    if (layer_sequence == -1) {
        for (i = 0; i < 2; i++) {
            if (ratchet->f748[i] != 0) {
                moby_anim_layer_free(ratchet->f2524, &ratchet->f748[i]);
            }
        }
        return;
    }
    for (i = 0; i < 2; i++) {
        HeroFireLayer *layer;
        if (i == 1) {
            if ((DecC_00621D60(&ratchet->b1A17) ^ 2) != 0) {
                return;
            }
        }
        if (ratchet->f748[i] != 0) {
            moby_anim_layer_free(ratchet->f2524, &ratchet->f748[i]);
        }
        layer = moby_anim_layer_add_mp(ratchet->f2524, hero_anim_layer_points[i], &ratchet->b2580[i * 0x3C0], 0x3C0);
        ratchet->f748[i] = layer;
        if (layer != 0) {
            ratchet->f2448 = layer_sequence;
            ratchet->f754 = 0;
            layer->f8 = 1.0f;
            moby_anim_layer_set(ratchet->f2524, layer, ratchet->f2448, 0, layer_blend, 1);
        }
    }
}
/* localdecomp:end func_L39_00621D60 */

/* localdecomp:start func_L39_00622288 */
typedef struct {
    u8 pad0[0x43];
    u8 b43;
} Obj2524_00622288;

typedef struct {
    u8 pad0[0x748];
    s32 s748;
    u8 pad74C[8];
    s32 s754;
    u8 pad758[0x19E4 - 0x758];
    u8 b19E4;
    u8 pad19E5[0x1A05 - 0x19E5];
    u8 b1A05;
    u8 pad1A06;
    u8 b1A07;
    u8 pad1A08[0x2448 - 0x1A08];
    s32 s2448;
    u8 pad244C[0x2524 - 0x244C];
    Obj2524_00622288 *p2524;
} HeroFireStopState;

extern u8 hero_value_decode_table[];
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern s32 hero_fire_sequence_mp(u8 *, s32);

/* Ends a firing animation: clears its flags, marks the layer (+0x754) when one is playing, and
   otherwise, if the body is still in the firing sequence and in state 0, returns it to its idle
   sequence. */
void hero_fire_anim_stop_mp(HeroFireStopState *ratchet) {
    u32 raw[2];
    u8 *slot;
    u8 *dst;
    u32 state;
    s32 index, phase, column, i;
    long t;

    if (ratchet->b1A07 != 0) {
        if (ratchet->s2448 == 0x32 && ratchet->s748 != 0) {
            return;
        }
        ratchet->b1A07 = 0;
        ratchet->b1A05 = 0;
        if (ratchet->s748 != 0) {
            ratchet->s754 = 1;
        } else {
            slot = &ratchet->b19E4;
            state = 0;
            t = *slot;
            if (t != 0) {
                index = *slot;
                phase = ((u32)slot - index) & 7;
                column = index + 1;
                dst = (u8 *)raw;
                for (i = 0; i < 40; i += 5) {
                    *dst++ = hero_value_decode_table[column + ((phase + i) & 7) * 255];
                }
                raw[0] ^= (u32)slot;
                raw[1] ^= raw[0];
                state = raw[1];
            }
            if (state == 0 && ratchet->p2524->b43 == ratchet->s2448) {
                hero_anim_set_mp(ratchet, hero_fire_sequence_mp((u8 *)ratchet, 0), 0, 0, -2.0f);
            }
        }
        ratchet->b1A07 = 0;
        ratchet->b1A05 = 0;
    }
}
/* localdecomp:end func_L39_00622288 */

/* localdecomp:start func_L39_006223B0 */
typedef struct {
    u8 pad0[12];
    s16 h12;
    u8 pad1[33 - 14];
    s8 b33;
    u8 pad2[128 - 34];
} Ent_0061FC10;
extern Ent_0061FC10 mp_weapon_table[];
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
/* When `active` is set and a firing animation is on the body, returns the held item's body
   sequence from its weapon table row; otherwise 0. */
s32 hero_fire_sequence_mp(u8 *ratchet, s32 active) {
    s32 item;
    Ent_0061FC10 *row;
    if (active != 0) {
        if (ratchet[6661] == 0) return 0;
        if (ratchet[6664] != 0) return 0;
        item = -1;
        if (*(s32 *)(ratchet + 1140) == 2) item = *(s32 *)(ratchet + 1144);
        if (item == -1) return 0;
        if (hero_weapon_upgraded_mp(ratchet, item)) {
            row = &mp_weapon_table[mp_weapon_table[item].b33];
        } else {
            row = &mp_weapon_table[item];
        }
        return row->h12;
    }
    return 0;
}
/* localdecomp:end func_L39_006223B0 */
