#include "common.h"

/* localdecomp:start func_L39_00621388 */
/* log: MATCH only with --as ps2as (file is not @ps2as): retail reads D_L39_00241128 via lui/lw after the jal and via $gp in
   branch delay slots (wiki "Mixed access in one function"); default assembler gives $gp everywhere (38 diff).
   Dec as static inline like func_L39_00621600. */
typedef struct Obj_00621388 {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x34 - 0x21];
    u16 h34;
    u8 pad36[0x98 - 0x36];
    s32 x98;
} Obj_00621388;

typedef struct Ent_00621388 {
    Obj_00621388 *a;
    Obj_00621388 *b;
    u8 pad8[0x20];
    s32 x28;
    u8 pad2C[0x50 - 0x2C];
} Ent_00621388;

typedef struct S_00621388 {
    u8 pad0[0x424];
    Obj_00621388 *x424;
    u8 pad428[0x450 - 0x428];
    Ent_00621388 ent[6];
    u8 pad630[0x19E4 - 0x630];
    u8 b19E4;
} S_00621388;

typedef struct Aj_00621388 {
    u8 pad0[0xAA];
    s16 hAA;
} Aj_00621388;

typedef struct G_00621388 {
    u8 pad0[0x44];
    s16 h44;
    u8 pad46[0x1A0 - 0x46];
    Aj_00621388 *arr[1];
} G_00621388;

extern u8 D_L39_004997E0[];
extern G_00621388 D_L39_0025CEC0;
extern s32 D_L39_00241128;
extern s32 func_L39_00639D90(void *);

/* Hides the hero's body and item mobys (sets mode bit 0 of +0x34, probably "hidden"). The first
   item is left when func_L39_00639D90 returns 2; in mode 2 all items are left while some entry
   of D_L39_0025CEC0 has +0xAA at 0. Also restores the drawing of the item moby held in slot 0
   for item 10. */
void func_L39_00621388(S_00621388 *hero) {
    s32 i;
    s32 j;
    s32 found;
    S_00621388 *slot_hero;
    Obj_00621388 *item_moby;
    s32 state;
    u32 raw[2];

    hero->x424->h34 |= 1;
    {
        u8 *slot;
        s32 index;
        s32 phase;
        s32 column;
        s32 t;
        u8 *dst;

        slot = &hero->b19E4;
        if (*slot == 0) {
            state = 0;
            goto d1;
        }
            index = *slot;
            phase = ((u32)slot - index) & 7;
            column = index + 1;
            dst = (u8 *)raw;
            for (t = 0; t < 40; t += 5) {
                *dst++ = D_L39_004997E0[column + ((phase + t) & 7) * 255];
            }
            raw[0] ^= (u32)slot;
            raw[1] ^= raw[0];
            state = raw[1];
    }
    d1:;
    if ((state ^ 0x1D) != 0) {
        {
        u8 *slot;
        s32 index;
        s32 phase;
        s32 column;
        s32 t;
        u8 *dst;

        slot = &hero->b19E4;
        if (*slot == 0) {
            state = 0;
            goto d2;
        }
            index = *slot;
            phase = ((u32)slot - index) & 7;
            column = index + 1;
            dst = (u8 *)raw;
            for (t = 0; t < 40; t += 5) {
                *dst++ = D_L39_004997E0[column + ((phase + t) & 7) * 255];
            }
            raw[0] ^= (u32)slot;
            raw[1] ^= raw[0];
            state = raw[1];
        }
    d2:;
        if ((state ^ 1) != 0 && func_L39_00639D90(hero) == 0) {
            hero->x424->x98 = 0;
        }
    }
    for (i = 0; i < 6; i++) {
        if (i == 0 && func_L39_00639D90(hero) == 2) {
            continue;
        }
        if (D_L39_00241128 == 2) {
            found = 0;
            for (j = 0; j < D_L39_0025CEC0.h44; j++) {
                if (D_L39_0025CEC0.arr[j]->hAA == 0) {
                    found = 1;
                }
            }
            if (found) {
                continue;
            }
        }
        slot_hero = (S_00621388 *)((u8 *)hero + i * 0x50);
        if (slot_hero->ent[0].a) slot_hero->ent[0].a->h34 |= 1;
        if (slot_hero->ent[0].b) slot_hero->ent[0].b->h34 |= 1;
    }
    if (hero->ent[0].x28 == 10) {
        item_moby = hero->ent[0].a;
        if (item_moby && D_L39_00241128 == 0 && item_moby->b20) {
            item_moby->h34 &= 0xFFBE;
        }
    }
}
/* localdecomp:end func_L39_00621388 */
