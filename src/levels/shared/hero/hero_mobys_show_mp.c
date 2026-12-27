#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_00621600 */
typedef struct HeroShowMobyClass {
    u8 pad0[0x10];
    s32 collision;
} HeroShowMobyClass;


typedef struct HeroShowItemSlot {
    struct Moby *a;
    struct Moby *b;
    u8 pad8[0x20];
    s32 unk_28;
    u8 pad2C[0x50 - 0x2C];
} HeroShowItemSlot;

typedef struct HeroShowMobysView {
    u8 pad0[0x424];
    struct Moby *unk_424;
    u8 pad428[0x450 - 0x428];
    HeroShowItemSlot slot[6];
    u8 pad630[0x19E4 - 0x630];
    u8 state;
    u8 pad19E5[0x1A0B - 0x19E5];
    u8 no_firing;
    u8 pad1A0C[0x1A10 - 0x1A0C];
    u8 fall_fade_pending;
    u8 pad1A11[0x2480 - 0x1A11];
    s16 unk_2480;
    u8 pad2482[0x251C - 0x2482];
    s32 unk_251C;
} HeroShowMobysView;

extern u8 hero_value_decode_table[];

/* Shows the hero's body and item mobys again (clears mode bit 0 of +0x34) and restores the
   body's +0x98 (cleared in state 0x90). Some item mobys stay hidden according to the hero's
   flags and held item. */
void hero_mobys_show_mp(HeroShowMobysView *hero) {
    s32 i;
    u32 raw[2];
    u8 *slot;
    s32 index;
    s32 phase;
    s32 column;
    s32 j;
    u8 *dst;
    s32 state;

    hero->unk_424->mode_flags &= 0xFFFE;
    slot = &hero->state;
    if (*slot == 0) {
        state = 0;
    } else {
        index = *slot;
        phase = ((u32)slot - index) & 7;
        column = index + 1;
        dst = (u8 *)raw;
        for (j = 0; j < 40; j += 5) {
            *dst++ = hero_value_decode_table[column + ((phase + j) & 7) * 255];
        }
        raw[0] ^= (u32)slot;
        raw[1] ^= raw[0];
        state = raw[1];
    }
    if ((state ^ 0x90) == 0) {
        hero->unk_424->collision = 0;
    } else {
        hero->unk_424->collision = ((struct HeroShowMobyClass *)hero->unk_424->pclass)->collision;
    }
    for (i = 0; i < 0x1E0; i += 0x50) {
        HeroShowMobysView *slot_hero = (HeroShowMobysView *)((u8 *)hero + i);
        if (slot_hero->slot[0].a) slot_hero->slot[0].a->mode_flags &= 0xFFFE;
        if (slot_hero->slot[0].b) slot_hero->slot[0].b->mode_flags &= 0xFFFE;
    }
    if (hero->unk_251C != 0) {
        if (hero->slot[0].unk_28 == 10) {
            if (hero->slot[0].a) hero->slot[0].a->mode_flags |= 1;
            if (hero->slot[0].b) hero->slot[0].b->mode_flags |= 1;
        }
    }
    if (hero->unk_2480 != 0) {
        if (hero->slot[3].a) hero->slot[3].a->mode_flags |= 0x41;
        if (hero->slot[3].b) hero->slot[3].b->mode_flags |= 0x41;
    }
    if ((hero->fall_fade_pending != 0 && hero->slot[0].unk_28 == 10) || hero->no_firing != 0) {
        if (hero->slot[0].a) hero->slot[0].a->mode_flags |= 0x41;
    }
}
/* localdecomp:end func_L39_00621600 */
