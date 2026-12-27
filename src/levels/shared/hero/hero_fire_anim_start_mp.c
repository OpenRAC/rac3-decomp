#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_fire_anim_start_mp.h"
#include "structs/mp_hero.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_weapons.h"
#include "structs/hero_types.h"

/* declared by functions of L39_00621600.c, which this file was cut from */
extern u8 hero_value_decode_table[];

/* localdecomp:start func_L39_00621D30 */
/* Clears the two words and the four pairs (16 bytes apart) of the hero. */
void hero_fire_anim_pairs_clear_mp(struct HeroFireAnimPairsClearRatchet *ratchet) {
    s32 remaining;
    struct HeroFireAnimPairsClearRatchet *entry;

    ratchet->unk_1094 = 0;
    remaining = 3;
    ratchet->unk_1098 = 0;
    entry = ratchet;
    do {
        entry->unk_10B4 = 0;
        remaining -= 1;
        entry->unk_10B8 = 0;
        entry = (struct HeroFireAnimPairsClearRatchet *)(entry->unk_10);
    } while (remaining >= 0);
}
/* localdecomp:end func_L39_00621D30 */

/* localdecomp:start func_L39_00621D60 */


extern struct MpWeaponTable mp_weapon_table_00621D60[];
extern s32 hero_anim_layer_points[] __attribute__((section(".sdata")));

extern s32 hero_weapon_upgraded_mp(struct MpHero *, s32);
extern void hero_fire_anim_pairs_clear_mp(struct HeroFireAnimPairsClearRatchet *);
extern s32 rand_int_mp(s32, s32);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern void moby_anim_layer_free(s32, void *);
extern HeroFireLayer *moby_anim_layer_add_mp(s32, s32, void *, s32);
extern void moby_anim_layer_set(s32, void *, s32, s32, s32, s32);

/* the weapon table entry of idx (its upgraded row when `hero_weapon_upgraded_mp` says so) */
static __inline__ struct MpWeaponTable *ent_00621D60(HeroFireStartState *ratchet, s32 item) {
    if (hero_weapon_upgraded_mp(ratchet, item)) {
        return &mp_weapon_table_00621D60[((struct MpWeaponTable *)((u8 *)mp_weapon_table_00621D60 + (item << 7)))->mp_weapon_index2];
    }
    return (struct MpWeaponTable *)((u8 *)mp_weapon_table_00621D60 + (item << 7));
}

/* Reads a protected 32-bit value: the byte at `slot` picks a slot in the scattered table
   `hero_value_decode_table`, whose bytes are gathered and unscrambled with a key made from the byte's
   address. A slot of 0 reads as 0. */
static __inline__ u32 Dec_00621D60(u8 *slot) {
    HeroFireAnimStartView raw;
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
    HeroFireAnimStartView raw;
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
    HeroFireAnimStartView raw;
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
void hero_fire_anim_start_mp(struct GetStateRecord *self, s32 item) {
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
        if (ratchet->unk_474 == 2) {
            r = ratchet->item_in_hand;
        } else {
            r = -1;
        }
        item = r;
    }
    if (item == -1 || item == 0) {
        return;
    }
    ratchet->unk_244C = item;
    body_sequence = ent_00621D60(ratchet, item)->unk_0C;
    layer_sequence = ent_00621D60(ratchet, item)->animation;
    state2 = Dec_00621D60(&ratchet->unk_19E6);
    if ((state2 ^ 0xC) == 0 || ratchet->unk_24FD != 0) {
        layer_sequence = ent_00621D60(ratchet, item)->unk_10;
    }
    ratchet->unk_1A05 = ent_00621D60(ratchet, item)->unk_20;
    ratchet->firing = 1;
    start_frame = 0;
    blend = -1;
    if (ent_00621D60(ratchet, item)->tag == 0) {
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
    hero_fire_anim_pairs_clear_mp(ratchet);
    ratchet->idle_look_timer = rand_int_mp(0x4B, 0x64);
    state = DecB_00621D60(&ratchet->unk_19E6);
    if (state == 0 && ratchet->wading == 0 && ratchet->unk_24FD == 0) {
        ratchet->unk_2448 = body_sequence;
        hero_anim_set_mp(ratchet, body_sequence, start_frame, 0, (f32)blend);
        ratchet->fire_layers_fade = 1;
        return;
    }
    if (layer_sequence == -1) {
        for (i = 0; i < 2; i++) {
            if (ratchet->unk_748[i] != 0) {
                moby_anim_layer_free(ratchet->body_moby, &ratchet->unk_748[i]);
            }
        }
        return;
    }
    for (i = 0; i < 2; i++) {
        HeroFireLayer *layer;
        if (i == 1) {
            if ((DecC_00621D60(&ratchet->unk_1A17) ^ 2) != 0) {
                return;
            }
        }
        if (ratchet->unk_748[i] != 0) {
            moby_anim_layer_free(ratchet->body_moby, &ratchet->unk_748[i]);
        }
        layer = moby_anim_layer_add_mp(ratchet->body_moby, hero_anim_layer_points[i], &ratchet->unk_2580[i * 0x3C0], 0x3C0);
        ratchet->unk_748[i] = layer;
        if (layer != 0) {
            ratchet->unk_2448 = layer_sequence;
            ratchet->fire_layers_fade = 0;
            layer->unk_08 = 1.0f;
            moby_anim_layer_set(ratchet->body_moby, layer, ratchet->unk_2448, 0, layer_blend, 1);
        }
    }
}
/* localdecomp:end func_L39_00621D60 */

/* localdecomp:start func_L39_00622288 */
typedef struct {
    u8 pad0[0x43];
    u8 unk_43;
} Obj2524;


extern s32 hero_fire_sequence_mp(struct MpHero *, s32);

/*
 * Ends a firing animation: clears its flags, marks the layer when one is playing, and otherwise,
 * if the body is still in the firing sequence and in state 0, returns it to its idle sequence.
 */
void hero_fire_anim_stop_mp(struct MpHero *ratchet) {
    u32 raw[2];
    u8 *slot;
    u8 *dst;
    u32 state;
    s32 index, phase, column, i;
    long t;

    if (ratchet->firing != 0) {
        if (ratchet->unk_2448 == 0x32 && ratchet->fire_layers != 0) {
            return;
        }
        ratchet->firing = 0;
        ratchet->unk_1A05 = 0;
        if (ratchet->fire_layers != 0) {
            ratchet->fire_layers_fade = 1;
        } else {
            slot = &ratchet->state;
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
            if (state == 0 && ((Obj2524 *)ratchet->body_moby)->unk_43 == ratchet->unk_2448) {
                hero_anim_set_mp(ratchet, hero_fire_sequence_mp((u8 *)ratchet, 0), 0, 0, -2.0f);
            }
        }
        ratchet->firing = 0;
        ratchet->unk_1A05 = 0;
    }
}
/* localdecomp:end func_L39_00622288 */

/* localdecomp:start func_L39_006223B0 */
extern struct MpWeaponTable mp_weapon_table[];
/* When `active` is set and a firing animation is on the body, returns the held item's body
   sequence from its weapon table row; otherwise 0. */
s32 hero_fire_sequence_mp(struct MpHero *ratchet, s32 active) {
    s32 item;
    struct MpWeaponTable *row;
    if (active != 0) {
        if (ratchet->unk_1A05 == 0) return 0;
        if (ratchet->wading != 0) return 0;
        item = -1;
        if (ratchet->unk_474 == 2) item = ratchet->item_in_hand;
        if (item == -1) return 0;
        if (hero_weapon_upgraded_mp(ratchet, item)) {
            row = &mp_weapon_table[mp_weapon_table[item].mp_weapon_index2];
        } else {
            row = &mp_weapon_table[item];
        }
        return row->unk_0C;
    }
    return 0;
}
/* localdecomp:end func_L39_006223B0 */
