#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00621600 */
typedef struct HeroShowMobyClass {
    u8 pad0[0x10];
    s32 x10;
} HeroShowMobyClass;

typedef struct HeroShowMoby {
    u8 pad0[0x24];
    HeroShowMobyClass *x24;
    u8 pad28[0x34 - 0x28];
    u16 h34;
    u8 pad36[0x98 - 0x36];
    s32 x98;
} HeroShowMoby;

typedef struct HeroShowItemSlot {
    HeroShowMoby *a;
    HeroShowMoby *b;
    u8 pad8[0x20];
    s32 x28;
    u8 pad2C[0x50 - 0x2C];
} HeroShowItemSlot;

typedef struct HeroShowMobysView {
    u8 pad0[0x424];
    HeroShowMoby *x424;
    u8 pad428[0x450 - 0x428];
    HeroShowItemSlot slot[6];
    u8 pad630[0x19E4 - 0x630];
    u8 b19E4;
    u8 pad19E5[0x1A0B - 0x19E5];
    u8 b1A0B;
    u8 pad1A0C[0x1A10 - 0x1A0C];
    u8 b1A10;
    u8 pad1A11[0x2480 - 0x1A11];
    s16 h2480;
    u8 pad2482[0x251C - 0x2482];
    s32 x251C;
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

    hero->x424->h34 &= 0xFFFE;
    slot = &hero->b19E4;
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
        hero->x424->x98 = 0;
    } else {
        hero->x424->x98 = hero->x424->x24->x10;
    }
    for (i = 0; i < 0x1E0; i += 0x50) {
        HeroShowMobysView *slot_hero = (HeroShowMobysView *)((u8 *)hero + i);
        if (slot_hero->slot[0].a) slot_hero->slot[0].a->h34 &= 0xFFFE;
        if (slot_hero->slot[0].b) slot_hero->slot[0].b->h34 &= 0xFFFE;
    }
    if (hero->x251C != 0) {
        if (hero->slot[0].x28 == 10) {
            if (hero->slot[0].a) hero->slot[0].a->h34 |= 1;
            if (hero->slot[0].b) hero->slot[0].b->h34 |= 1;
        }
    }
    if (hero->h2480 != 0) {
        if (hero->slot[3].a) hero->slot[3].a->h34 |= 0x41;
        if (hero->slot[3].b) hero->slot[3].b->h34 |= 0x41;
    }
    if ((hero->b1A10 != 0 && hero->slot[0].x28 == 10) || hero->b1A0B != 0) {
        if (hero->slot[0].a) hero->slot[0].a->h34 |= 0x41;
    }
}
/* localdecomp:end func_L39_00621600 */
