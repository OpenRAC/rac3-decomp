#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_00621388 */

typedef struct HeroHideItemSlot {
    struct Moby *a;
    struct Moby *b;
    u8 pad8[0x20];
    s32 unk_28;
    u8 pad2C[0x50 - 0x2C];
} HeroHideItemSlot;

typedef struct HeroHideMobysView {
    u8 pad0[0x424];
    struct Moby *unk_424;
    u8 pad428[0x450 - 0x428];
    HeroHideItemSlot ent[6];
    u8 pad630[0x19E4 - 0x630];
    u8 unk_19E4;
} HeroHideMobysView;


typedef struct HeroHideSceneView {
    u8 pad0[0x44];
    s16 unk_44;
    u8 pad46[0x1A0 - 0x46];
    struct Moby *arr[1];
} HeroHideSceneView;

extern u8 hero_value_decode_table[];
extern HeroHideSceneView scene_player_mp;
extern s32 mp_current_mode;
extern s32 hero_camera_option_active_mp(void *);

/* Hides the hero's body and item mobys (sets mode bit 0 of +0x34, probably "hidden"). The first
   item is left when `hero_camera_option_active_mp` returns 2; in mode 2 all items are left while some entry
   of `scene_player_mp` has +0xAA at 0. Also restores the drawing of the item moby held in slot 0
   for item 10. */
void hero_mobys_hide_mp(HeroHideMobysView *ratchet) {
    s32 i;
    s32 j;
    s32 found;
    HeroHideMobysView *slot_hero;
    struct Moby *item_moby;
    s32 state;
    u32 raw[2];

    ratchet->unk_424->mode_flags |= 1;
    {
        u8 *slot;
        s32 index;
        s32 phase;
        s32 column;
        s32 t;
        u8 *dst;

        slot = &ratchet->unk_19E4;
        if (*slot == 0) {
            state = 0;
            goto d1;
        }
            index = *slot;
            phase = ((u32)slot - index) & 7;
            column = index + 1;
            dst = (u8 *)raw;
            for (t = 0; t < 40; t += 5) {
                *dst++ = hero_value_decode_table[column + ((phase + t) & 7) * 255];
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

        slot = &ratchet->unk_19E4;
        if (*slot == 0) {
            state = 0;
            goto d2;
        }
            index = *slot;
            phase = ((u32)slot - index) & 7;
            column = index + 1;
            dst = (u8 *)raw;
            for (t = 0; t < 40; t += 5) {
                *dst++ = hero_value_decode_table[column + ((phase + t) & 7) * 255];
            }
            raw[0] ^= (u32)slot;
            raw[1] ^= raw[0];
            state = raw[1];
        }
    d2:;
        if ((state ^ 1) != 0 && hero_camera_option_active_mp(ratchet) == 0) {
            ratchet->unk_424->collision = 0;
        }
    }
    for (i = 0; i < 6; i++) {
        if (i == 0 && hero_camera_option_active_mp(ratchet) == 2) {
            continue;
        }
        if (mp_current_mode == 2) {
            found = 0;
            for (j = 0; j < scene_player_mp.unk_44; j++) {
                if (scene_player_mp.arr[j]->oclass == 0) {
                    found = 1;
                }
            }
            if (found) {
                continue;
            }
        }
        slot_hero = (HeroHideMobysView *)((u8 *)ratchet + i * 0x50);
        if (slot_hero->ent[0].a) slot_hero->ent[0].a->mode_flags |= 1;
        if (slot_hero->ent[0].b) slot_hero->ent[0].b->mode_flags |= 1;
    }
    if (ratchet->ent[0].unk_28 == 10) {
        item_moby = ratchet->ent[0].a;
        if (item_moby && mp_current_mode == 0 && item_moby->state) {
            item_moby->mode_flags &= 0xFFBE;
        }
    }
}
/* localdecomp:end func_L39_00621388 */
