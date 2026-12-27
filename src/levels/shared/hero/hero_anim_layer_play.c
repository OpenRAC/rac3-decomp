#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_hero_records.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L30_004B7BC8 */


extern struct Hero hero;
extern s32 D_001DBED8_sda[2];
extern s32 D_001DBEE8_sda[2];
extern s32 D_001DBC40_sda[2];
extern struct HeroAnimLayerRecord *moby_anim_layer_new(void *, s32, s32, s32);
extern void moby_anim_layer_set(void *, struct HeroAnimLayerRecord *, s32, s32, s32, s32);
extern void moby_anim_layer_update(u8 *, struct HeroAnimLayerRecord *);

/* Plays a sequence on one of the hero's two animation layers, making the layer first if the slot
   has none; an existing layer is blended over 3 ticks, a new one starts at the given keyframe. */
void hero_anim_layer_play(s32 slot, s32 sequence, s32 keyframe, s32 owner) {
    HeroAnimLayerOwner *hero_data = &(*(HeroAnimLayerOwner *)&hero);
    struct HeroAnimLayerRecord *layer = hero_data->slots[slot].anim;
    s32 reused = 0;

    if (layer == 0) {
        layer = moby_anim_layer_new(hero_data->body_moby, D_001DBED8_sda[slot], D_001DBC40_sda[slot], D_001DBEE8_sda[slot]);
        hero_data->slots[slot].anim = layer;
    } else {
        reused = 1;
    }
    if (layer != 0) {
        (*(HeroAnimLayerOwner *)&hero).slots[slot].anim = layer;
        (*(HeroAnimLayerOwner *)&hero).slots[slot].scale = 1.0f;
        (*(HeroAnimLayerOwner *)&hero).slots[slot].owner = owner;
        if (!reused) {
            layer->unk_08 = 0;
        }
        layer->unk_34 = 0;
        if (reused) {
            moby_anim_layer_set(hero.body_moby, layer, sequence, 0, 3, 1);
            return;
        }
        layer->sequence_22 = sequence;
        layer->sequence_23 = sequence;
        layer->keyframe = keyframe;
        layer->unk_21 = keyframe + 1;
        layer->unk_28 = 1.0f;
        layer->unk_2C = 0.5f;
        layer->unk_24 = 0;
        moby_anim_layer_update(hero.body_moby, layer);
    }
}
/* localdecomp:end func_L30_004B7BC8 */
