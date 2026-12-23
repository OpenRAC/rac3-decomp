#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_004B7BC8 */
typedef struct {
    u8 *anim;                      /* 0x0 */
    s32 owner;                     /* 0x4 */
    f32 scale;                     /* 0x8 */
    s32 padC;
} HeroAnimLayerSlot;

typedef struct {
    u8 pad0[0x1AB0];
    HeroAnimLayerSlot slots[2];        /* 0x1AB0 */
    u8 pad1AD0[0x25C0 - 0x1AD0];
    u8 *x25C0;                     /* 0x25C0 */
} HeroAnimLayerOwner;

extern HeroAnimLayerOwner hero;
extern s32 D_001DBED8_sda[2];
extern s32 D_001DBEE8_sda[2];
extern s32 D_001DBC40_sda[2];
extern u8 *moby_anim_layer_new(void *, s32, s32, s32);
extern void moby_anim_layer_set(void *, u8 *, s32, s32, s32, s32);
extern void moby_anim_layer_update(u8 *, u8 *);

/* Plays a sequence on one of the hero's two animation layers, making the layer first if the slot
   has none; an existing layer is blended over 3 ticks, a new one starts at the given keyframe. */
void hero_anim_layer_play(s32 slot, s32 sequence, s32 keyframe, s32 owner) {
    HeroAnimLayerOwner *hero_data = &hero;
    u8 *layer = hero_data->slots[slot].anim;
    s32 reused = 0;

    if (layer == 0) {
        layer = moby_anim_layer_new(hero_data->x25C0, D_001DBED8_sda[slot], D_001DBC40_sda[slot], D_001DBEE8_sda[slot]);
        hero_data->slots[slot].anim = layer;
    } else {
        reused = 1;
    }
    if (layer != 0) {
        hero.slots[slot].anim = layer;
        hero.slots[slot].scale = 1.0f;
        hero.slots[slot].owner = owner;
        if (!reused) {
            *(s32 *)(layer + 0x8) = 0;
        }
        *(s32 *)(layer + 0x34) = 0;
        if (reused) {
            moby_anim_layer_set(hero.x25C0, layer, sequence, 0, 3, 1);
            return;
        }
        layer[0x22] = sequence;
        layer[0x23] = sequence;
        layer[0x20] = keyframe;
        layer[0x21] = keyframe + 1;
        *(f32 *)(layer + 0x28) = 1.0f;
        *(f32 *)(layer + 0x2C) = 0.5f;
        *(s32 *)(layer + 0x24) = 0;
        moby_anim_layer_update(hero.x25C0, layer);
    }
}
/* localdecomp:end func_L30_004B7BC8 */
